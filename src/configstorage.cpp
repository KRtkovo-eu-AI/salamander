// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Detect a configuration file that the broker must replace. | Welcome and Configuration can show the shield before the consent dialog. | | Grok 4.7 |
// | 2026-12-10 | Export config.reg through the same protected replacement. | Welcome was still writing the file directly and reporting a write error. | | Grok 4.7 |
// | 2026-12-10 | Save file storage through one UAC file replacement. | An unelevated Program Files install can keep configstorage.ini and config.reg. | | Grok 4.7 |
// | 2026-12-07 | Make profile snapshot exports exception-safe. | Keep Welcome imports from failing during temporary-path allocation. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-06 | Track native configuration root handles. | Use the same handle tracker for opening and closing registry keys. | https://github.com/KRtkovo-eu-AI/salamander/issues/942 | GPT-6 |
// | 2026-12-05 | Add wide-path profile configuration I/O and guarded saves. | Prevent corrupt profiles and Unicode paths from being overwritten or truncated. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |

#include "precomp.h"
#include "configstorage.h"
#include "consts.h"
#include "cfgdlg.h"
#include "pathops.h"
#include "uacbroker/uacoperations.h"

#include <vector>

CProfileCatalog ProfileCatalog;
CConfigurationStorage ConfigurationStorage;

CConfigurationStorage::CConfigurationStorage()
    : ActiveRegistryKeys(32, 16)
{
    StorageType = cstRegistry;
    Registry = NULL;
    FilePath[0] = 0;
    WideFilePath.clear();
    UsesWideFilePath = FALSE;
    SaveOnRelease = FALSE;
    DoNotDeleteHiddenKeysAndValues = TRUE;
}

CConfigurationStorage::~CConfigurationStorage()
{
    Release();
}

CSalamanderRegistryExAbstract* CConfigurationStorage::CreateRegistry(CConfigurationStorageType type)
{
    return type == cstRegistry ? REG_SysRegistryFactory() : REG_MemRegistryFactory();
}

BOOL CConfigurationStorage::BuildRootKeyName(char* keyName, int keyNameSize)
{
    if (SALAMANDER_ROOT_REG == NULL || keyName == NULL || keyNameSize <= 0)
        return FALSE;

    _snprintf_s(keyName, keyNameSize, _TRUNCATE, "HKEY_CURRENT_USER\\%s", SALAMANDER_ROOT_REG);
    return TRUE;
}


void CConfigurationStorage::DeleteStoredRegistryConfiguration(CSalamanderRegistryExAbstract* registry, const char* keyName)
{
    HKEY key;
    if (registry != NULL && keyName != NULL && registry->OpenKey(HKEY_CURRENT_USER, keyName, key))
    {
        registry->ClearKey(key);
        registry->CloseKey(key);
        registry->DeleteKey(HKEY_CURRENT_USER, keyName);
    }
}


static BOOL ProcessIsElevated()
{
    HANDLE token = NULL;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return FALSE;
    TOKEN_ELEVATION elevation;
    memset(&elevation, 0, sizeof(elevation));
    DWORD size = 0;
    const BOOL elevated = GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size) &&
                          elevation.TokenIsElevated != 0;
    CloseHandle(token);
    return elevated;
}

static BOOL ParentIsOrdinaryDirectory(const char* path)
{
    if (path == NULL)
        return FALSE;
    const char* slash = strrchr(path, '\\');
    if (slash == NULL || slash <= path)
        return FALSE;
    char parent[SAL_MAX_PATH];
    const size_t length = (size_t)(slash - path);
    if (length == 0 || length >= SAL_MAX_PATH)
        return FALSE;
    memcpy(parent, path, length);
    parent[length] = 0;
    if (length == 2 && parent[1] == ':')
    {
        parent[2] = '\\';
        parent[3] = 0;
    }
    const DWORD attributes = GetFileAttributes(parent);
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
           (attributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
}

static std::wstring AcpToWidePath(const char* text)
{
    if (text == NULL || text[0] == 0)
        return std::wstring();
    const int chars = MultiByteToWideChar(CP_ACP, 0, text, -1, NULL, 0);
    if (chars <= 1)
        return std::wstring();
    std::wstring wide((size_t)chars, L'\0');
    if (MultiByteToWideChar(CP_ACP, 0, text, -1, &wide[0], chars) != chars)
        return std::wstring();
    wide.resize((size_t)chars - 1);
    return wide;
}

static std::string WideToAcpPath(const std::wstring& text)
{
    if (text.empty())
        return std::string();
    BOOL usedDefault = FALSE;
    const int bytes = WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, text.c_str(), -1, NULL, 0, NULL, &usedDefault);
    if (bytes <= 1 || usedDefault)
        return std::string();
    std::string narrow((size_t)bytes, '\0');
    usedDefault = FALSE;
    if (WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, text.c_str(), -1, &narrow[0], bytes, NULL, &usedDefault) != bytes ||
        usedDefault)
        return std::string();
    narrow.resize((size_t)bytes - 1);
    return narrow;
}

static BOOL CreateUserTempFile(const wchar_t* extension, std::wstring& path)
{
    DWORD capacity = 261;
    std::wstring directory;
    for (;;)
    {
        std::vector<wchar_t> buffer(capacity, L'\0');
        const DWORD length = GetTempPathW(capacity, buffer.data());
        if (length == 0)
            return FALSE;
        if (length < capacity)
        {
            directory.assign(buffer.data(), length);
            break;
        }
        if (length > 32768)
            return FALSE;
        capacity = length + 1;
    }
    path = directory + L"samandarin-config-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
           std::to_wstring(GetTickCount64()) + (extension != NULL ? extension : L".tmp");
    return !path.empty();
}

static BOOL LoadKnownPathsFromFile(const char* fileName, char paths[][SAL_MAX_PATH], int* count, int maxCount)
{
    if (count == NULL)
        return FALSE;
    *count = 0;
    if (fileName == NULL || fileName[0] == 0 || paths == NULL || maxCount <= 0)
        return FALSE;
    for (int i = 0; i < maxCount; i++)
    {
        char key[20];
        _snprintf_s(key, _TRUNCATE, "Path%d", i);
        char path[SAL_MAX_PATH];
        path[0] = 0;
        GetPrivateProfileString("KnownFileStorage", key, "", path, SizeOf(path), fileName);
        if (path[0] == 0)
            break;
        strncpy_s(paths[*count], path, _TRUNCATE);
        (*count)++;
    }
    return *count > 0;
}

static BOOL AppendKnownToFile(const char* fileName, const char* path)
{
    if (fileName == NULL || fileName[0] == 0 || path == NULL || path[0] == 0)
        return FALSE;
    static char existingPaths[20][SAL_MAX_PATH];
    int existingCount = 0;
    LoadKnownPathsFromFile(fileName, existingPaths, &existingCount, 20);
    for (int i = 0; i < existingCount; i++)
    {
        if (_stricmp(existingPaths[i], path) == 0)
            return TRUE;
    }
    if (existingCount >= 20)
        return FALSE;
    char key[20];
    _snprintf_s(key, _TRUNCATE, "Path%d", existingCount);
    const BOOL wrote = WritePrivateProfileString("KnownFileStorage", key, path, fileName);
    if (wrote)
        WritePrivateProfileString(NULL, NULL, NULL, fileName);
    return wrote;
}

struct BootstrapWrite
{
    CConfigurationStorageType Type;
    const char* RegFilePath;
};

static BOOL ApplyBootstrapWrite(const char* fileName, void* context)
{
    BootstrapWrite* write = static_cast<BootstrapWrite*>(context);
    if (write == NULL || fileName == NULL || fileName[0] == 0)
        return FALSE;
    if (write->Type == cstRegFile && (write->RegFilePath == NULL || write->RegFilePath[0] == 0))
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    BOOL ret = WritePrivateProfileString("Configuration", "StorageType",
                                          write->Type == cstRegFile ? "RegFile" : "Registry", fileName);
    if (ret && write->Type == cstRegFile)
    {
        ret = WritePrivateProfileString("Configuration", "RegFilePath", write->RegFilePath, fileName);
        if (ret)
            ret = AppendKnownToFile(fileName, write->RegFilePath);
    }
    else if (ret)
        ret = WritePrivateProfileString("Configuration", "RegFilePath", NULL, fileName);
    if (ret)
        WritePrivateProfileString(NULL, NULL, NULL, fileName);
    return ret;
}

struct KnownPathContext
{
    const char* Path;
};

static BOOL ApplyAppendKnown(const char* fileName, void* context)
{
    KnownPathContext* known = static_cast<KnownPathContext*>(context);
    return known != NULL && AppendKnownToFile(fileName, known->Path);
}

static BOOL ApplyRemoveKnown(const char* fileName, void* context)
{
    KnownPathContext* known = static_cast<KnownPathContext*>(context);
    if (known == NULL || known->Path == NULL || known->Path[0] == 0)
        return FALSE;
    static char existingPaths[20][SAL_MAX_PATH];
    int existingCount = 0;
    LoadKnownPathsFromFile(fileName, existingPaths, &existingCount, 20);
    int found = -1;
    for (int i = 0; i < existingCount; i++)
    {
        if (_stricmp(existingPaths[i], known->Path) == 0)
        {
            found = i;
            break;
        }
    }
    if (found < 0)
        return TRUE;
    for (int i = found; i < existingCount - 1; i++)
        strncpy_s(existingPaths[i], existingPaths[i + 1], _TRUNCATE);
    existingCount--;
    BOOL ret = WritePrivateProfileString("KnownFileStorage", NULL, NULL, fileName);
    for (int i = 0; ret && i < existingCount; i++)
    {
        char key[20];
        _snprintf_s(key, _TRUNCATE, "Path%d", i);
        ret = WritePrivateProfileString("KnownFileStorage", key, existingPaths[i], fileName);
    }
    if (ret)
        WritePrivateProfileString(NULL, NULL, NULL, fileName);
    return ret;
}

static BOOL CommitProtectedFile(const char* targetPath, BOOL (*apply)(const char* fileName, void* context), void* context)
{
    if (targetPath == NULL || targetPath[0] == 0 || apply == NULL)
        return FALSE;
    if (apply(targetPath, context))
        return TRUE;
    const DWORD directError = GetLastError();
    if (ProcessIsElevated() || !ParentIsOrdinaryDirectory(targetPath) ||
        (directError != ERROR_ACCESS_DENIED && directError != ERROR_PRIVILEGE_NOT_HELD && directError != 0))
    {
        SetLastError(directError);
        return FALSE;
    }

    std::wstring temporary;
    try
    {
        if (!CreateUserTempFile(L".ini", temporary))
            return FALSE;
        const std::wstring target = AcpToWidePath(targetPath);
        if (target.empty())
            return FALSE;
        const DWORD attributes = GetFileAttributesW(target.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES)
        {
            if ((attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
                return FALSE;
            if (!CopyFileW(target.c_str(), temporary.c_str(), FALSE))
                return FALSE;
            SetFileAttributesW(temporary.c_str(), FILE_ATTRIBUTE_NORMAL);
        }
        const std::string temporaryAcp = WideToAcpPath(temporary);
        if (temporaryAcp.empty() || !apply(temporaryAcp.c_str(), context))
        {
            DeleteFileW(temporary.c_str());
            return FALSE;
        }
        const DWORD replaced = SalReplaceFileElevated(NULL, temporary.c_str(), target.c_str());
        DeleteFileW(temporary.c_str());
        if (replaced != ERROR_SUCCESS)
            SetLastError(replaced);
        return replaced == ERROR_SUCCESS;
    }
    catch (const std::bad_alloc&)
    {
        if (!temporary.empty())
            DeleteFileW(temporary.c_str());
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return FALSE;
    }
}

BOOL CConfigurationStorage::GetStorageTypeBootstrapFilePath(char* filePath, int filePathSize)
{
    if (filePath == NULL || filePathSize <= 0)
        return FALSE;

    DWORD len = GetModuleFileName(NULL, filePath, filePathSize);
    if (len == 0 || len >= (DWORD)filePathSize)
        return FALSE;

    char* slash = strrchr(filePath, '\\');
    if (slash != NULL)
        slash++;
    else
        slash = filePath;

    strcpy_s(slash, filePathSize - (int)(slash - filePath), "configstorage.ini");
    return TRUE;
}

BOOL CConfigurationStorage::LoadStorageTypeBootstrap(CConfigurationStorageType& type, char* regFilePath, int regFilePathSize)
{
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    char value[40];
    DWORD read = GetPrivateProfileString("Configuration", "StorageType", "", value, SizeOf(value), fileName);
    if (read == 0)
        return FALSE;

    if (_stricmp(value, "RegFile") == 0)
        type = cstRegFile;
    else
        type = cstRegistry;

    if (regFilePath != NULL && regFilePathSize > 0)
    {
        regFilePath[0] = 0;
        GetPrivateProfileString("Configuration", "RegFilePath", "", regFilePath, regFilePathSize, fileName);
        if (regFilePath[0] == 0)
            GetPortableConfigFilePath(regFilePath, regFilePathSize);
    }
    return TRUE;
}


BOOL CConfigurationStorage::CanUpdateConfigurationFile(const char* path) const
{
    if (path == NULL || path[0] == 0)
        return FALSE;

    const DWORD attributes = GetFileAttributes(path);
    if (attributes != INVALID_FILE_ATTRIBUTES)
    {
        if ((attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
            return FALSE;
        HANDLE file = HANDLES_Q(CreateFile(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                           FILE_ATTRIBUTE_NORMAL, NULL));
        if (file != INVALID_HANDLE_VALUE)
        {
            HANDLES(CloseHandle(file));
            return TRUE;
        }
        return GetLastError() == ERROR_ACCESS_DENIED && !ProcessIsElevated() && ParentIsOrdinaryDirectory(path);
    }

    const DWORD missing = GetLastError();
    if (missing != ERROR_FILE_NOT_FOUND && missing != ERROR_PATH_NOT_FOUND)
        return FALSE;
    char tmpPath[SAL_MAX_PATH];
    _snprintf_s(tmpPath, _TRUNCATE, "%s.%lu.test", path, GetCurrentProcessId());
    HANDLE file = HANDLES_Q(CreateFile(tmpPath, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, NULL));
    if (file != INVALID_HANDLE_VALUE)
    {
        HANDLES(CloseHandle(file));
        DeleteFile(tmpPath);
        return TRUE;
    }
    return GetLastError() == ERROR_ACCESS_DENIED && !ProcessIsElevated() && ParentIsOrdinaryDirectory(path);
}

BOOL CConfigurationStorage::ConfigurationFileNeedsElevation(const char* path) const
{
    if (path == NULL || path[0] == 0 || ProcessIsElevated() || !ParentIsOrdinaryDirectory(path) ||
        !Uac::CanOfferElevation())
        return FALSE;

    const DWORD attributes = GetFileAttributes(path);
    HANDLE file = INVALID_HANDLE_VALUE;
    std::string probe;
    if (attributes != INVALID_FILE_ATTRIBUTES)
    {
        if ((attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
            return FALSE;
        file = HANDLES_Q(CreateFile(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, NULL));
    }
    else
    {
        const DWORD missing = GetLastError();
        if (missing != ERROR_FILE_NOT_FOUND && missing != ERROR_PATH_NOT_FOUND)
            return FALSE;
        char suffix[48];
        _snprintf_s(suffix, _TRUNCATE, ".%lu.samandarin-elevation-probe", GetCurrentProcessId());
        probe = path;
        probe += suffix;
        file = HANDLES_Q(CreateFile(probe.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW,
                                    FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL));
    }
    if (file != INVALID_HANDLE_VALUE)
    {
        HANDLES(CloseHandle(file));
        return FALSE;
    }
    const DWORD error = GetLastError();
    return error == ERROR_ACCESS_DENIED || error == ERROR_PRIVILEGE_NOT_HELD;
}

BOOL CConfigurationStorage::CanSaveStorageTypeBootstrap()
{
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;
    return CanUpdateConfigurationFile(fileName);
}

BOOL CConfigurationStorage::SaveStorageTypeBootstrap(CConfigurationStorageType type, const char* regFilePath)
{
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;
    if (type == cstRegFile && (regFilePath == NULL || regFilePath[0] == 0))
        return FALSE;

    BootstrapWrite write;
    write.Type = type;
    write.RegFilePath = regFilePath;
    return CommitProtectedFile(fileName, ApplyBootstrapWrite, &write);
}


BOOL CConfigurationStorage::GetRegFilePath(char* filePath, int filePathSize) const
{
    if (filePath == NULL || filePathSize <= 0)
        return FALSE;

    if (FilePath[0] != 0)
    {
        strncpy_s(filePath, filePathSize, FilePath, _TRUNCATE);
        return TRUE;
    }

    return const_cast<CConfigurationStorage*>(this)->GetPortableConfigFilePath(filePath, filePathSize);
}

BOOL CConfigurationStorage::GetRegFilePathWide(std::wstring& filePath) const
{
    try
    {
        if (UsesWideFilePath)
        {
            filePath = WideFilePath;
            return !filePath.empty();
        }

        char path[SAL_MAX_PATH];
        if (!GetRegFilePath(path, SizeOf(path)) || path[0] == 0)
            return FALSE;
        int chars = MultiByteToWideChar(CP_ACP, 0, path, -1, NULL, 0);
        if (chars <= 1)
            return FALSE;
        filePath.resize((size_t)chars);
        if (MultiByteToWideChar(CP_ACP, 0, path, -1, &filePath[0], chars) != chars)
        {
            filePath.clear();
            return FALSE;
        }
        filePath.resize((size_t)chars - 1);
        return TRUE;
    }
    catch (...)
    {
        filePath.clear();
        return FALSE;
    }
}

BOOL CConfigurationStorage::ExportCurrentConfigurationToWideFile(const wchar_t* filePath, const char* sourceRoot)
{
    if (filePath == NULL || filePath[0] == 0 || sourceRoot == NULL || sourceRoot[0] == 0)
        return FALSE;

    // Before the active backend is initialized, a legacy portable configuration
    // is still an external .reg file.  Copy its exact snapshot rather than falling
    // back to an unrelated Registry branch.
    if (Registry == NULL)
    {
        CConfigurationStorageType legacyType = cstRegistry;
        char legacyPath[SAL_MAX_PATH];
        legacyPath[0] = 0;
        if (LoadStorageTypeBootstrap(legacyType, legacyPath, SizeOf(legacyPath)) &&
            legacyType == cstRegFile && legacyPath[0] != 0)
        {
            int wideChars = MultiByteToWideChar(CP_ACP, 0, legacyPath, -1, NULL, 0);
            if (wideChars <= 1)
                return FALSE;
            std::wstring sourcePath((size_t)wideChars, L'\0');
            if (MultiByteToWideChar(CP_ACP, 0, legacyPath, -1, &sourcePath[0], wideChars) != wideChars)
                return FALSE;
            sourcePath.resize((size_t)wideChars - 1);
            sourcePath = sourcePath.size() >= MAX_PATH && sourcePath.compare(0, 4, L"\\\\?\\") != 0
                ? (sourcePath.compare(0, 2, L"\\\\") == 0
                       ? L"\\\\?\\UNC\\" + sourcePath.substr(2)
                       : L"\\\\?\\" + sourcePath)
                : sourcePath;
            std::wstring targetPath(filePath);
            if (targetPath.size() >= MAX_PATH && targetPath.compare(0, 4, L"\\\\?\\") != 0)
                targetPath = targetPath.compare(0, 2, L"\\\\") == 0
                    ? L"\\\\?\\UNC\\" + targetPath.substr(2)
                    : L"\\\\?\\" + targetPath;
            const std::wstring tmpPath = targetPath + L".tmp";
            if (CopyFileW(sourcePath.c_str(), tmpPath.c_str(), FALSE) &&
                MoveFileExW(tmpPath.c_str(), targetPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
                return TRUE;
            DeleteFileW(tmpPath.c_str());
            return FALSE;
        }
    }

    CSalamanderRegistryExAbstract* source = Registry;
    BOOL releaseSource = FALSE;
    if (source == NULL)
    {
        source = REG_SysRegistryFactory();
        releaseSource = TRUE;
    }
    CSalamanderRegistryExAbstract* target = REG_MemRegistryFactory();
    if (source == NULL || target == NULL)
    {
        if (source != NULL && releaseSource)
            source->Release();
        if (target != NULL)
            target->Release();
        return FALSE;
    }

    LoadSaveToRegistryMutex.Enter();
    HKEY sourceKey;
    BOOL hasSource = source->OpenKey(HKEY_CURRENT_USER, sourceRoot, sourceKey);
    if (hasSource)
        source->CloseKey(sourceKey);

    char fullKey[MAX_PATH];
    _snprintf_s(fullKey, _TRUNCATE, "HKEY_CURRENT_USER\\%s", sourceRoot);
    BOOL copied = hasSource && CopyBranch(fullKey, source, target) == RPE_OK;
    BOOL dumped = copied && ExportRegistryToWideFile(target, filePath, fullKey);
    LoadSaveToRegistryMutex.Leave();
    target->Release();
    if (releaseSource)
        source->Release();
    return copied && dumped;
}

BOOL CConfigurationStorage::ExportRegistryToWideFile(CSalamanderRegistryExAbstract* registry,
                                                       const wchar_t* filePath,
                                                       const char* clearKeyName)
{
    if (registry == NULL || filePath == NULL || filePath[0] == 0)
        return FALSE;

    std::wstring targetPath;
    try
    {
        targetPath.assign(filePath);
        if (targetPath.size() >= MAX_PATH && targetPath.compare(0, 4, L"\\\\?\\") != 0)
        {
            if (targetPath.compare(0, 2, L"\\\\") == 0)
                targetPath = L"\\\\?\\UNC\\" + targetPath.substr(2);
            else
                targetPath = L"\\\\?\\" + targetPath;
        }
    }
    catch (...)
    {
        return FALSE;
    }

    wchar_t suffix[48];
    _snwprintf_s(suffix, _TRUNCATE, L".tmp.%08lX.%08lX", GetCurrentProcessId(), GetTickCount());
    std::wstring temporaryPath;
    try
    {
        temporaryPath = targetPath + suffix;
    }
    catch (...)
    {
        return FALSE;
    }
    HANDLE file = HANDLES_Q(CreateFileW(temporaryPath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW,
                                        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL));
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;

    BY_HANDLE_FILE_INFORMATION information;
    BOOL dumped = GetFileInformationByHandle(file, &information) &&
                  (information.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) == 0 &&
                  REG_MemRegistryDumpToHandle(registry, file, clearKeyName);
    if (dumped)
        dumped = FlushFileBuffers(file);
    HANDLES(CloseHandle(file));
    if (dumped)
        dumped = MoveFileExW(temporaryPath.c_str(), targetPath.c_str(),
                             MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    if (!dumped)
        DeleteFileW(temporaryPath.c_str());
    return dumped;
}

BOOL CConfigurationStorage::ExportRegistryFile(HWND owner, CSalamanderRegistryExAbstract* registry,
                                               const char* filePath, const char* clearKeyName, DWORD* error)
{
    if (error != NULL)
        *error = ERROR_INVALID_PARAMETER;
    if (registry == NULL || filePath == NULL || filePath[0] == 0)
        return FALSE;

    std::wstring target;
    std::wstring temporary;
    try
    {
        target = AcpToWidePath(filePath);
    }
    catch (const std::bad_alloc&)
    {
        if (error != NULL)
            *error = ERROR_NOT_ENOUGH_MEMORY;
        return FALSE;
    }
    if (target.empty())
    {
        if (error != NULL)
            *error = ERROR_INVALID_NAME;
        return FALSE;
    }
    if (ExportRegistryToWideFile(registry, target.c_str(), clearKeyName))
    {
        if (error != NULL)
            *error = ERROR_SUCCESS;
        return TRUE;
    }

    DWORD failure = GetLastError();
    if (failure == 0)
        failure = ERROR_ACCESS_DENIED;
    if (ProcessIsElevated() || !ParentIsOrdinaryDirectory(filePath))
    {
        if (error != NULL)
            *error = failure;
        return FALSE;
    }

    try
    {
        const std::wstring probe = target + L"." + std::to_wstring(GetCurrentProcessId()) + L"." +
                                   std::to_wstring(GetTickCount()) + L".samandarin-write-probe";
        HANDLE probeFile = HANDLES_Q(CreateFileW(probe.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW,
                                                 FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL));
        if (probeFile != INVALID_HANDLE_VALUE)
        {
            HANDLES(CloseHandle(probeFile));
            if (error != NULL)
                *error = failure;
            return FALSE;
        }
        const DWORD probeError = GetLastError();
        if (probeError != ERROR_ACCESS_DENIED && probeError != ERROR_PRIVILEGE_NOT_HELD)
        {
            if (error != NULL)
                *error = probeError != 0 ? probeError : failure;
            return FALSE;
        }
        if (!CreateUserTempFile(L".reg", temporary))
        {
            if (error != NULL)
                *error = ERROR_NOT_ENOUGH_MEMORY;
            return FALSE;
        }
    }
    catch (const std::bad_alloc&)
    {
        if (error != NULL)
            *error = ERROR_NOT_ENOUGH_MEMORY;
        return FALSE;
    }

    HANDLE elevatedSource = HANDLES_Q(CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                                                  FILE_ATTRIBUTE_NORMAL, NULL));
    if (elevatedSource == INVALID_HANDLE_VALUE)
    {
        if (error != NULL)
            *error = GetLastError();
        return FALSE;
    }
    const BOOL dumped = REG_MemRegistryDumpToHandle(registry, elevatedSource, clearKeyName);
    const DWORD dumpError = dumped ? ERROR_SUCCESS : GetLastError();
    if (dumped)
        FlushFileBuffers(elevatedSource);
    HANDLES(CloseHandle(elevatedSource));
    if (!dumped)
    {
        DeleteFileW(temporary.c_str());
        if (error != NULL)
            *error = dumpError != 0 ? dumpError : ERROR_WRITE_FAULT;
        return FALSE;
    }

    const DWORD replaced = SalReplaceFileElevated(owner, temporary.c_str(), target.c_str());
    DeleteFileW(temporary.c_str());
    if (replaced != ERROR_SUCCESS)
    {
        if (error != NULL)
            *error = replaced;
        return FALSE;
    }
    if (error != NULL)
        *error = ERROR_SUCCESS;
    return TRUE;
}


BOOL CConfigurationStorage::CanWriteRegFile() const
{
    char path[SAL_MAX_PATH];
    if (!GetRegFilePath(path, SizeOf(path)) || path[0] == 0)
        return FALSE;
    return CanUpdateConfigurationFile(path);
}

BOOL CConfigurationStorage::SetRegFilePath(const char* filePath)
{
    if (filePath == NULL || filePath[0] == 0)
        return FALSE;

    strncpy_s(FilePath, filePath, _TRUNCATE);
    return TRUE;
}

BOOL CConfigurationStorage::UseActiveRegistryForKey(HKEY key, const char* name)
{
    if (Registry == NULL || StorageType != cstRegFile)
        return FALSE;

    if (key == HKEY_CURRENT_USER)
        return SALAMANDER_ROOT_REG != NULL && name != NULL && strcmp(name, SALAMANDER_ROOT_REG) == 0;

    if (key == HKEY_LOCAL_MACHINE || key == HKEY_CLASSES_ROOT || key == HKEY_USERS || key == HKEY_CURRENT_CONFIG)
        return FALSE;

    for (int i = 0; i < ActiveRegistryKeys.Count; i++)
        if (ActiveRegistryKeys[i] == key)
            return TRUE;

    return FALSE;
}

BOOL CConfigurationStorage::OpenConfigurationRootKey(HKEY& key, BOOL createKey)
{
    if (SALAMANDER_ROOT_REG == NULL)
        return FALSE;

    CSalamanderRegistryExAbstract* registry = GetRegistry();
    if (registry != NULL)
    {
        // CloseKeyAux closes native keys through the debug handle tracker.
        if (StorageType == cstRegistry)
        {
            if (createKey)
            {
                char keyClass[] = "";
                return HANDLES_Q(RegCreateKeyEx(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, 0, keyClass,
                                                REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &key, NULL)) == ERROR_SUCCESS;
            }
            return HANDLES_Q(RegOpenKeyEx(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, 0, KEY_ALL_ACCESS, &key)) == ERROR_SUCCESS;
        }

        if (createKey)
        {
            if (registry->CreateKey(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, key))
            {
                RegisterActiveRegistryKey(key);
                return TRUE;
            }
            return FALSE;
        }
        if (registry->OpenKey(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, key))
        {
            RegisterActiveRegistryKey(key);
            return TRUE;
        }
        return FALSE;
    }

    if (createKey)
        return ::CreateKey(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, key);
    return ::OpenKey(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, key);
}

BOOL CConfigurationStorage::SaveUseWindowsDarkMode(BOOL useDark)
{
    if (ProfileCatalog.IsActiveProfileSelected() && !ProfileCatalog.IsActiveProfileLegacy() && Registry != NULL)
    {
        HKEY rootKey, configKey;
        if (!OpenConfigurationRootKey(rootKey, TRUE))
            return FALSE;
        BOOL ret = Registry->CreateKey(rootKey, SALAMANDER_CONFIG_REG, configKey);
        if (ret)
        {
            DWORD value = useDark ? 1 : 0;
            ret = Registry->SetValue(configKey, "UseWindowsDarkMode", REG_DWORD, &value, sizeof(value));
            Registry->CloseKey(configKey);
        }
        UnregisterActiveRegistryKey(rootKey);
        Registry->CloseKey(rootKey);
        return ret;
    }

    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    return WritePrivateProfileString("SplashScreen", "UseWindowsDarkMode",
                                     useDark ? "1" : "0", fileName);
}

BOOL CConfigurationStorage::LoadUseWindowsDarkMode(BOOL& useDark)
{
    useDark = FALSE;
    if (ProfileCatalog.IsActiveProfileSelected() && !ProfileCatalog.IsActiveProfileLegacy() && Registry != NULL)
    {
        HKEY rootKey, configKey;
        if (!OpenConfigurationRootKey(rootKey, FALSE))
            return FALSE;
        BOOL ret = Registry->OpenKey(rootKey, SALAMANDER_CONFIG_REG, configKey);
        if (ret)
        {
            DWORD value = 0;
            ret = Registry->GetValue(configKey, "UseWindowsDarkMode", REG_DWORD, &value, sizeof(value));
            if (ret)
                useDark = value != 0;
            Registry->CloseKey(configKey);
        }
        UnregisterActiveRegistryKey(rootKey);
        Registry->CloseKey(rootKey);
        return ret;
    }

    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    char value[4];
    DWORD read = GetPrivateProfileString("SplashScreen", "UseWindowsDarkMode", "", value, SizeOf(value), fileName);
    if (read == 0)
        return FALSE;

    useDark = (value[0] == '1');
    return TRUE;
}

BOOL CConfigurationStorage::GetPortableConfigFilePath(char* filePath, int filePathSize)
{
    if (filePath == NULL || filePathSize <= 0)
        return FALSE;

    DWORD len = GetModuleFileName(NULL, filePath, filePathSize);
    if (len == 0 || len >= (DWORD)filePathSize)
        return FALSE;

    char* slash = strrchr(filePath, '\\');
    if (slash != NULL)
        slash++;
    else
        slash = filePath;

    strcpy_s(slash, filePathSize - (int)(slash - filePath), "config.reg");
    return TRUE;
}

void CConfigurationStorage::ShowRegFileLoadError(const char* fileName, eRPE_ERROR err)
{
    char text[MAX_PATH + 300];
    _snprintf_s(text, _TRUNCATE,
                "Unable to load portable configuration file:\n\n%s\n\nThe file is not a valid Registry configuration file or contains unsupported data (parser error %d). The original file was left unchanged.",
                fileName != NULL ? fileName : "config.reg", err);
    SalMessageBox(NULL, text, LoadStr(IDS_ERRORLOADCONFIG), MB_OK | MB_ICONEXCLAMATION);
}

void CConfigurationStorage::ShowRegFileSaveError(HWND parent)
{
    SalMessageBox(parent, LoadStr(IDS_CFGSTORAGE_FILEWRITEERR), LoadStr(IDS_ERRORTITLE),
                  MB_OK | MB_ICONEXCLAMATION);
}

BOOL CConfigurationStorage::LoadRegFile(CSalamanderRegistryExAbstract* registry)
{
    if (UsesWideFilePath)
        return LoadRegFileWide(registry);

    if (registry == NULL)
        return FALSE;

    if (FilePath[0] == 0 && !GetPortableConfigFilePath(FilePath, SizeOf(FilePath)))
        return FALSE;

    DWORD attrs = GetFileAttributes(FilePath);
    if (attrs == INVALID_FILE_ATTRIBUTES)
    {
        DWORD err = GetLastError();
        return err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND;
    }
    if ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0)
    {
        ShowRegFileLoadError(FilePath, RPE_NOT_REG_FILE);
        return FALSE;
    }

    HANDLE file = HANDLES_Q(CreateFile(FilePath, GENERIC_READ, FILE_SHARE_READ, NULL,
                                       OPEN_EXISTING, 0, 0));
    if (file == INVALID_HANDLE_VALUE)
    {
        ShowRegFileLoadError(FilePath, RPE_KEY_OPEN);
        return FALSE;
    }

    BOOL ret = FALSE;
    LARGE_INTEGER size;
    size.QuadPart = 0;
    if (GetFileSizeEx(file, &size) && size.QuadPart == 0)
        ret = TRUE; // empty portable config means clean/default configuration, same as a missing Registry key
    else if (size.QuadPart > 0 && size.HighPart == 0)
    {
        LPTSTR buf = (LPTSTR)malloc(size.LowPart + sizeof(WCHAR));
        if (buf != NULL)
        {
            DWORD bytesRead;
            if (ReadFile(file, buf, size.LowPart, &bytesRead, NULL))
            {
                *(WCHAR*)((LPBYTE)buf + bytesRead) = 0;
                if (ConvertIfNeeded(&buf, bytesRead) != 0)
                {
                    eRPE_ERROR regerr = Parse(buf, registry, DoNotDeleteHiddenKeysAndValues);
                    ret = regerr == RPE_OK;
                    if (!ret)
                        ShowRegFileLoadError(FilePath, regerr);
                }
                else
                    ShowRegFileLoadError(FilePath, RPE_OUT_OF_MEMORY);
            }
            else
                ShowRegFileLoadError(FilePath, RPE_KEY_OPEN);
            free(buf);
        }
        else
            ShowRegFileLoadError(FilePath, RPE_OUT_OF_MEMORY);
    }
    else
        ShowRegFileLoadError(FilePath, RPE_INVALID_FORMAT);

    HANDLES(CloseHandle(file));
    return ret;
}

BOOL CConfigurationStorage::LoadRegFileWide(CSalamanderRegistryExAbstract* registry)
{
    if (registry == NULL || WideFilePath.empty())
        return FALSE;

    HANDLE file = INVALID_HANDLE_VALUE;
    if (!ProfileCatalog.OpenActiveProfileConfigurationForReading(file))
    {
        wchar_t message[1024];
        wchar_t caption[128];
        wchar_t localizedMessage[256];
        MultiByteToWideChar(CP_ACP, 0, LoadStr(IDS_ERRORLOADCONFIG), -1, caption, SizeOf(caption));
        MultiByteToWideChar(CP_ACP, 0, LoadStr(IDS_PROFILE_CONFIG_LOAD_ERROR), -1,
                            localizedMessage, SizeOf(localizedMessage));
        _snwprintf_s(message, _TRUNCATE, L"%ls\n\n%ls", localizedMessage, WideFilePath.c_str());
        MessageBoxW(NULL, message, caption, MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }

    BOOL ret = FALSE;
    LARGE_INTEGER size;
    size.QuadPart = 0;
    if (GetFileSizeEx(file, &size) && size.QuadPart == 0)
        ret = ProfileCatalog.IsActiveProfileUninitialized();
    else if (size.QuadPart > 0 && size.HighPart == 0 && size.LowPart <= 0x7fffffff)
    {
        LPTSTR buf = (LPTSTR)malloc((size_t)size.LowPart + sizeof(WCHAR));
        if (buf != NULL)
        {
            DWORD bytesRead = 0;
            if (ReadFile(file, buf, size.LowPart, &bytesRead, NULL) && bytesRead == size.LowPart)
            {
                *(WCHAR*)((LPBYTE)buf + bytesRead) = 0;
                if (ConvertIfNeeded(&buf, bytesRead) != 0)
                    ret = Parse(buf, registry, DoNotDeleteHiddenKeysAndValues) == RPE_OK;
            }
            free(buf);
        }
    }

    HANDLES(CloseHandle(file));
    if (!ret)
    {
        wchar_t message[1024];
        wchar_t caption[128];
        wchar_t localizedMessage[256];
        MultiByteToWideChar(CP_ACP, 0, LoadStr(IDS_ERRORLOADCONFIG), -1, caption, SizeOf(caption));
        MultiByteToWideChar(CP_ACP, 0, LoadStr(IDS_PROFILE_CONFIG_LOAD_ERROR), -1,
                            localizedMessage, SizeOf(localizedMessage));
        _snwprintf_s(message, _TRUNCATE, L"%ls\n\n%ls", localizedMessage, WideFilePath.c_str());
        MessageBoxW(NULL, message, caption, MB_OK | MB_ICONEXCLAMATION);
    }
    return ret;
}

BOOL CConfigurationStorage::SaveRegFile(BOOL showError)
{
    if (UsesWideFilePath)
        return SaveRegFileWide(showError);

    if (Registry == NULL)
        return FALSE;

    if (FilePath[0] == 0 && !GetPortableConfigFilePath(FilePath, SizeOf(FilePath)))
        return FALSE;

    char tmpFileName[SAL_MAX_PATH];
    _snprintf_s(tmpFileName, _TRUNCATE, "%s.tmp", FilePath);

    char clearKeyName[MAX_PATH];
    const char* clearKeyNamePtr = BuildRootKeyName(clearKeyName, SizeOf(clearKeyName)) ? clearKeyName : NULL;

    LoadSaveToRegistryMutex.Enter();
    DeleteFile(tmpFileName);
    // Portable config is the live configuration store, so preserve hidden entries.
    // ExportConfiguration() still removes hidden entries for user-visible exports.
    BOOL dumped = Registry->Dump(tmpFileName, clearKeyNamePtr);
    DWORD err = dumped ? ERROR_SUCCESS : GetLastError();
    if (dumped && !MoveFileEx(tmpFileName, FilePath, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        err = GetLastError();
        dumped = FALSE;
    }
    if (!dumped && !ProcessIsElevated() && ParentIsOrdinaryDirectory(FilePath))
    {
        HANDLE probe = HANDLES_Q(CreateFile(tmpFileName, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                                            FILE_ATTRIBUTE_TEMPORARY, NULL));
        if (probe != INVALID_HANDLE_VALUE)
        {
            HANDLES(CloseHandle(probe));
            DeleteFile(tmpFileName);
        }
        else if (GetLastError() == ERROR_ACCESS_DENIED)
        {
            std::wstring temporary;
            const std::wstring target = AcpToWidePath(FilePath);
            if (!target.empty() && CreateUserTempFile(L".reg", temporary))
            {
                HANDLE elevatedSource = HANDLES_Q(CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, NULL,
                                                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL));
                if (elevatedSource != INVALID_HANDLE_VALUE)
                {
                    dumped = REG_MemRegistryDumpToHandle(Registry, elevatedSource, clearKeyNamePtr);
                    HANDLES(CloseHandle(elevatedSource));
                    if (dumped)
                    {
                        const DWORD replaced = SalReplaceFileElevated(NULL, temporary.c_str(), target.c_str());
                        dumped = replaced == ERROR_SUCCESS;
                        err = dumped ? ERROR_SUCCESS : replaced;
                    }
                    DeleteFileW(temporary.c_str());
                }
            }
        }
    }
    LoadSaveToRegistryMutex.Leave();

    if (!dumped)
    {
        DeleteFile(tmpFileName);
        TRACE_E("Unable to save portable configuration file: " << FilePath << ", error: " << err);
        if (showError && err != ERROR_CANCELLED)
            ShowRegFileSaveError(NULL);
        return FALSE;
    }

    return TRUE;
}

BOOL CConfigurationStorage::SaveRegFileWide(BOOL showError)
{
    if (Registry == NULL || WideFilePath.empty())
        return FALSE;

    std::wstring filePath = WideFilePath;
    if (filePath.size() >= MAX_PATH && filePath.compare(0, 4, L"\\\\?\\") != 0)
    {
        if (filePath.compare(0, 2, L"\\\\") == 0)
            filePath = L"\\\\?\\UNC\\" + filePath.substr(2);
        else
            filePath = L"\\\\?\\" + filePath;
    }
    DWORD targetAttributes = GetFileAttributesW(filePath.c_str());
    if (targetAttributes != INVALID_FILE_ATTRIBUTES &&
        (targetAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
    {
        if (showError)
            ShowRegFileSaveError(NULL);
        return FALSE;
    }
    if (targetAttributes == INVALID_FILE_ATTRIBUTES &&
        GetLastError() != ERROR_FILE_NOT_FOUND && GetLastError() != ERROR_PATH_NOT_FOUND)
    {
        if (showError)
            ShowRegFileSaveError(NULL);
        return FALSE;
    }
    char clearKeyName[MAX_PATH];
    const char* clearKeyNamePtr = BuildRootKeyName(clearKeyName, SizeOf(clearKeyName)) ? clearKeyName : NULL;

    LoadSaveToRegistryMutex.Enter();
    BOOL dumped = ExportRegistryToWideFile(Registry, WideFilePath.c_str(), clearKeyNamePtr);
    DWORD err = dumped ? ERROR_SUCCESS : GetLastError();
    LoadSaveToRegistryMutex.Leave();

    if (!dumped)
    {
        TRACE_E("Unable to save named profile configuration, error: " << err);
        if (showError)
            ShowRegFileSaveError(NULL);
        return FALSE;
    }
    if (ProfileCatalog.IsActiveProfileUninitialized() && !ProfileCatalog.MarkActiveProfileInitialized())
        TRACE_E("SaveRegFileWide(): configuration was saved, but the profile catalog could not be marked initialized.");
    return TRUE;
}

BOOL CConfigurationStorage::Initialize(CConfigurationStorageType type, const char* filePath)
{
    Release();
    ActiveRegistryKeys.ResetState();

    StorageType = type;
    UsesWideFilePath = FALSE;
    WideFilePath.clear();
    SaveOnRelease = FALSE;
    if (filePath != NULL && filePath[0] != 0)
        strncpy_s(FilePath, filePath, _TRUNCATE);
    else
        FilePath[0] = 0;

    if (StorageType == cstRegFile && FilePath[0] == 0 && !GetPortableConfigFilePath(FilePath, SizeOf(FilePath)))
        return FALSE;

    Registry = CreateRegistry(StorageType);
    if (Registry == NULL)
        return FALSE;

    BOOL loaded = Load();
    SaveOnRelease = loaded;
    return loaded;
}

BOOL CConfigurationStorage::InitializeWideFile(const wchar_t* filePath)
{
    Release();
    ActiveRegistryKeys.ResetState();
    StorageType = cstRegFile;
    FilePath[0] = 0;
    UsesWideFilePath = TRUE;
    SaveOnRelease = FALSE;
    if (filePath == NULL || filePath[0] == 0)
        return FALSE;
    try
    {
        WideFilePath.assign(filePath);
    }
    catch (...)
    {
        WideFilePath.clear();
        return FALSE;
    }
    Registry = CreateRegistry(StorageType);
    if (Registry == NULL)
        return FALSE;
    BOOL loaded = Load();
    SaveOnRelease = loaded;
    return loaded;
}

CSalamanderRegistryExAbstract* CConfigurationStorage::GetRegistry()
{
    return Registry;
}

CConfigurationStorageType CConfigurationStorage::GetStorageType() const
{
    return StorageType;
}

BOOL CConfigurationStorage::SwitchStorageType(CConfigurationStorageType newType, BOOL migrateCurrentData, const char* filePath)
{
    if (newType == StorageType)
    {
        if (newType == cstRegFile && filePath != NULL && filePath[0] != 0 && strcmp(FilePath, filePath) != 0)
        {
            char oldFilePath[SAL_MAX_PATH];
            strcpy_s(oldFilePath, FilePath);
            BOOL movedFile = FALSE;
            DWORD oldAttrs = oldFilePath[0] != 0 ? GetFileAttributes(oldFilePath) : INVALID_FILE_ATTRIBUTES;
            if (oldAttrs != INVALID_FILE_ATTRIBUTES && (oldAttrs & FILE_ATTRIBUTE_DIRECTORY) == 0 &&
                _stricmp(oldFilePath, filePath) != 0)
            {
                if (!MoveFileEx(oldFilePath, filePath, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED | MOVEFILE_WRITE_THROUGH))
                    return FALSE;
                movedFile = TRUE;
            }
            if (!SetRegFilePath(filePath) || (!movedFile && !SaveRegFile()) || !SaveStorageTypeBootstrap(StorageType, FilePath))
            {
                if (movedFile)
                    MoveFileEx(filePath, oldFilePath, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED | MOVEFILE_WRITE_THROUGH);
                strcpy_s(FilePath, oldFilePath);
                return FALSE;
            }
            return TRUE;
        }
        return TRUE;
    }

    CSalamanderRegistryExAbstract* newRegistry = CreateRegistry(newType);
    if (newRegistry == NULL)
        return FALSE;

    BOOL ret = TRUE;
    if (migrateCurrentData && Registry != NULL)
    {
        char keyName[MAX_PATH];
        if (BuildRootKeyName(keyName, SizeOf(keyName)))
            ret = CopyBranch(keyName, Registry, newRegistry) == RPE_OK;
    }
    else if (newType == cstRegFile)
    {
        ret = LoadRegFile(newRegistry);
    }

    if (!ret)
    {
        newRegistry->Release();
        return FALSE;
    }

    char oldFilePath[SAL_MAX_PATH];
    strcpy_s(oldFilePath, FilePath);
    if (newType == cstRegFile && filePath != NULL && filePath[0] != 0)
        strncpy_s(FilePath, filePath, _TRUNCATE);
    else if (newType == cstRegFile && FilePath[0] == 0 && !GetPortableConfigFilePath(FilePath, SizeOf(FilePath)))
    {
        newRegistry->Release();
        return FALSE;
    }

    CSalamanderRegistryExAbstract* oldRegistry = Registry;
    CConfigurationStorageType oldType = StorageType;
    Registry = newRegistry;
    StorageType = newType;
    ActiveRegistryKeys.ResetState();

    if (StorageType == cstRegFile && migrateCurrentData && !SaveRegFile())
    {
        Registry = oldRegistry;
        StorageType = oldType;
        strcpy_s(FilePath, oldFilePath);
        newRegistry->Release();
        return FALSE;
    }
    if (StorageType == cstRegFile && oldType == cstRegFile && oldFilePath[0] != 0 &&
        _stricmp(oldFilePath, FilePath) != 0)
    {
        DeleteFile(oldFilePath);
    }

    if (oldType == cstRegistry && StorageType == cstRegFile && migrateCurrentData)
        DeleteStoredRegistryConfiguration(oldRegistry, SALAMANDER_ROOT_REG);

    if (oldRegistry != NULL)
        oldRegistry->Release();

    if (StorageType == cstRegistry)
    {
        if (oldType == cstRegFile && oldFilePath[0] != 0)
            DeleteFile(oldFilePath);
        else
        {
            char portablePath[SAL_MAX_PATH];
            if (GetPortableConfigFilePath(portablePath, SizeOf(portablePath)))
                DeleteFile(portablePath);
        }
    }

    SaveStorageTypeBootstrap(StorageType, StorageType == cstRegFile ? FilePath : NULL);
    return TRUE;
}

BOOL CConfigurationStorage::Load()
{
    if (Registry == NULL)
        return FALSE;

    if (StorageType == cstRegistry)
        return TRUE;

    return LoadRegFile(Registry);
}

BOOL CConfigurationStorage::Save(BOOL showError)
{
    if (Registry == NULL || !SaveOnRelease)
        return FALSE;

    if (StorageType == cstRegistry)
        return TRUE;

    return SaveRegFile(showError);
}

BOOL CConfigurationStorage::Flush(BOOL showError)
{
    return Save(showError);
}

void CConfigurationStorage::DiscardUnsavedChanges()
{
    SaveOnRelease = FALSE;
}

void CConfigurationStorage::Release()
{
    ActiveRegistryKeys.ResetState();
    BOOL releasedRegistry = Registry != NULL;
    if (Registry != NULL)
    {
        if (StorageType == cstRegFile && SaveOnRelease)
            Save(FALSE);
        Registry->Release();
        Registry = NULL;
    }
    SaveOnRelease = FALSE;
    UsesWideFilePath = FALSE;
    WideFilePath.clear();
    if (releasedRegistry)
        ProfileCatalog.ReleaseActiveProfileLock();
}

void CConfigurationStorage::RegisterActiveRegistryKey(HKEY key)
{
    if (key == NULL || StorageType != cstRegFile)
        return;

    // The in-memory registry returns the same CKey pointer when the same key is
    // opened more than once. Keep every open reference so closing one handle
    // does not accidentally route the remaining one to the Windows registry.
    ActiveRegistryKeys.Add(key);
}

void CConfigurationStorage::UnregisterActiveRegistryKey(HKEY key)
{
    for (int i = 0; i < ActiveRegistryKeys.Count; i++)
    {
        if (ActiveRegistryKeys[i] == key)
        {
            ActiveRegistryKeys.Delete(i);
            return;
        }
    }
}

BOOL CConfigurationStorage::LoadKnownFileStoragePaths(char paths[][SAL_MAX_PATH], int* count, int maxCount)
{
    if (count == NULL)
        return FALSE;
    *count = 0;
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;
    return LoadKnownPathsFromFile(fileName, paths, count, maxCount);
}

BOOL CConfigurationStorage::AddKnownFileStoragePath(const char* path)
{
    if (path == NULL || path[0] == 0)
        return FALSE;

    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    static char existingPaths[20][SAL_MAX_PATH];
    int existingCount = 0;
    LoadKnownPathsFromFile(fileName, existingPaths, &existingCount, 20);
    for (int i = 0; i < existingCount; i++)
    {
        if (_stricmp(existingPaths[i], path) == 0)
            return TRUE;
    }

    KnownPathContext context;
    context.Path = path;
    return CommitProtectedFile(fileName, ApplyAppendKnown, &context);
}

BOOL CConfigurationStorage::RemoveKnownFileStoragePath(const char* path)
{
    if (path == NULL || path[0] == 0)
        return FALSE;

    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;
    static char existingPaths[20][SAL_MAX_PATH];
    int existingCount = 0;
    LoadKnownPathsFromFile(fileName, existingPaths, &existingCount, 20);
    BOOL found = FALSE;
    for (int i = 0; i < existingCount; i++)
    {
        if (_stricmp(existingPaths[i], path) == 0)
        {
            found = TRUE;
            break;
        }
    }
    if (!found)
        return FALSE;

    KnownPathContext context;
    context.Path = path;
    return CommitProtectedFile(fileName, ApplyRemoveKnown, &context);
}
