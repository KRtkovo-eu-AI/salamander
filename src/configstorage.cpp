// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-06 | Track native configuration root handles. | Use the same handle tracker for opening and closing registry keys. | https://github.com/KRtkovo-eu-AI/salamander/issues/942 | GPT-6 |
// | 2026-12-05 | Add wide-path profile configuration I/O and guarded saves. | Prevent corrupt profiles and Unicode paths from being overwritten or truncated. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |

#include "precomp.h"
#include "configstorage.h"
#include "consts.h"
#include "cfgdlg.h"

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


BOOL CConfigurationStorage::CanSaveStorageTypeBootstrap()
{
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    DWORD attrs = GetFileAttributes(fileName);
    if (attrs != INVALID_FILE_ATTRIBUTES)
    {
        HANDLE file = HANDLES_Q(CreateFile(fileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                           FILE_ATTRIBUTE_NORMAL, NULL));
        if (file == INVALID_HANDLE_VALUE)
            return FALSE;
        HANDLES(CloseHandle(file));
        return TRUE;
    }

    char tmpPath[SAL_MAX_PATH];
    _snprintf_s(tmpPath, _TRUNCATE, "%s.%lu.test", fileName, GetCurrentProcessId());
    HANDLE file = HANDLES_Q(CreateFile(tmpPath, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, NULL));
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;

    HANDLES(CloseHandle(file));
    DeleteFile(tmpPath);
    return TRUE;
}

BOOL CConfigurationStorage::SaveStorageTypeBootstrap(CConfigurationStorageType type, const char* regFilePath)
{
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    if (type == cstRegFile && (regFilePath == NULL || regFilePath[0] == 0))
        return FALSE;

    BOOL ret = WritePrivateProfileString("Configuration", "StorageType",
                                          type == cstRegFile ? "RegFile" : "Registry", fileName);
    if (ret && type == cstRegFile)
    {
        // RegFilePath is meaningful only for file-backed configuration storage.
        ret = WritePrivateProfileString("Configuration", "RegFilePath", regFilePath, fileName);
        if (ret)
            ret = AddKnownFileStoragePath(regFilePath);
    }
    else if (ret)
    {
        // Registry storage must not keep a stale file target from a previous selection.
        ret = WritePrivateProfileString("Configuration", "RegFilePath", NULL, fileName);
    }
    return ret;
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
    BOOL dumped = FALSE;
    if (copied)
    {
        std::wstring targetPath(filePath);
        if (targetPath.size() >= MAX_PATH && targetPath.compare(0, 4, L"\\\\?\\") != 0)
        {
            if (targetPath.compare(0, 2, L"\\\\") == 0)
                targetPath = L"\\\\?\\UNC\\" + targetPath.substr(2);
            else
                targetPath = L"\\\\?\\" + targetPath;
        }
        const std::wstring tmpPath = targetPath + L".tmp";
        HANDLE file = HANDLES_Q(CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                                            FILE_ATTRIBUTE_NORMAL, NULL));
        if (file != INVALID_HANDLE_VALUE)
        {
            dumped = REG_MemRegistryDumpToHandle(target, file, fullKey);
            if (dumped)
                dumped = FlushFileBuffers(file);
            HANDLES(CloseHandle(file));
            if (dumped)
                dumped = MoveFileExW(tmpPath.c_str(), targetPath.c_str(),
                                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
            if (!dumped)
                DeleteFileW(tmpPath.c_str());
        }
    }
    LoadSaveToRegistryMutex.Leave();
    target->Release();
    if (releaseSource)
        source->Release();
    return copied && dumped;
}


BOOL CConfigurationStorage::CanWriteRegFile() const
{
    char path[SAL_MAX_PATH];
    if (!GetRegFilePath(path, SizeOf(path)) || path[0] == 0)
        return FALSE;

    DWORD attrs = GetFileAttributes(path);
    if (attrs != INVALID_FILE_ATTRIBUTES)
    {
        if ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0)
            return FALSE;

        HANDLE file = HANDLES_Q(CreateFile(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                           FILE_ATTRIBUTE_NORMAL, NULL));
        if (file == INVALID_HANDLE_VALUE)
            return FALSE;

        HANDLES(CloseHandle(file));
        return TRUE;
    }

    char tmpPath[SAL_MAX_PATH];
    _snprintf_s(tmpPath, _TRUNCATE, "%s.%lu.test", path, GetCurrentProcessId());
    HANDLE file = HANDLES_Q(CreateFile(tmpPath, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, NULL));
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;

    HANDLES(CloseHandle(file));
    DeleteFile(tmpPath);
    return TRUE;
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

    std::wstring filePath = WideFilePath;
    if (filePath.size() >= MAX_PATH && filePath.compare(0, 4, L"\\\\?\\") != 0)
    {
        if (filePath.compare(0, 2, L"\\\\") == 0)
            filePath = L"\\\\?\\UNC\\" + filePath.substr(2);
        else
            filePath = L"\\\\?\\" + filePath;
    }

    DWORD attrs = GetFileAttributesW(filePath.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES)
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
    if ((attrs & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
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

    HANDLE file = HANDLES_Q(CreateFileW(filePath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                                        OPEN_EXISTING, 0, 0));
    if (file == INVALID_HANDLE_VALUE)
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
    LoadSaveToRegistryMutex.Leave();

    if (!dumped)
    {
        DeleteFile(tmpFileName);
        TRACE_E("Unable to save portable configuration file: " << FilePath << ", error: " << err);
        if (showError)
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
    const std::wstring tmpFileName = filePath + L".tmp";

    char clearKeyName[MAX_PATH];
    const char* clearKeyNamePtr = BuildRootKeyName(clearKeyName, SizeOf(clearKeyName)) ? clearKeyName : NULL;

    LoadSaveToRegistryMutex.Enter();
    HANDLE file = HANDLES_Q(CreateFileW(tmpFileName.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                                        FILE_ATTRIBUTE_NORMAL, NULL));
    BOOL dumped = file != INVALID_HANDLE_VALUE && REG_MemRegistryDumpToHandle(Registry, file, clearKeyNamePtr);
    DWORD err = dumped ? ERROR_SUCCESS : GetLastError();
    if (file != INVALID_HANDLE_VALUE)
    {
        if (dumped && !FlushFileBuffers(file))
        {
            err = GetLastError();
            dumped = FALSE;
        }
        HANDLES(CloseHandle(file));
    }
    if (dumped && !MoveFileExW(tmpFileName.c_str(), filePath.c_str(),
                               MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        err = GetLastError();
        dumped = FALSE;
    }
    LoadSaveToRegistryMutex.Leave();

    if (!dumped)
    {
        DeleteFileW(tmpFileName.c_str());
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
    *count = 0;
    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    for (int i = 0; i < maxCount; i++)
    {
        char key[20];
        _snprintf_s(key, _TRUNCATE, "Path%d", i);
        char path[SAL_MAX_PATH];
        path[0] = 0;
        GetPrivateProfileString("KnownFileStorage", key, "", path, SizeOf(path), fileName);
        if (path[0] != 0)
        {
            strncpy_s(paths[*count], path, _TRUNCATE);
            (*count)++;
        }
        else
            break;
    }
    return *count > 0;
}

BOOL CConfigurationStorage::AddKnownFileStoragePath(const char* path)
{
    if (path == NULL || path[0] == 0)
        return FALSE;

    char fileName[SAL_MAX_PATH];
    if (!GetStorageTypeBootstrapFilePath(fileName, SizeOf(fileName)))
        return FALSE;

    // Nejprve zkontrolovat jestli cesta uz existuje
    static char existingPaths[20][SAL_MAX_PATH];
    int existingCount = 0;
    LoadKnownFileStoragePaths(existingPaths, &existingCount, 20);

    for (int i = 0; i < existingCount; i++)
    {
        if (_stricmp(existingPaths[i], path) == 0)
            return TRUE; // uz existuje
    }

    // Pridat na konec
    char key[20];
    _snprintf_s(key, _TRUNCATE, "Path%d", existingCount);
    return WritePrivateProfileString("KnownFileStorage", key, path, fileName);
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
    LoadKnownFileStoragePaths(existingPaths, &existingCount, 20);

    // Najit a odstranit
    int found = -1;
    for (int i = 0; i < existingCount; i++)
    {
        if (_stricmp(existingPaths[i], path) == 0)
        {
            found = i;
            break;
        }
    }
    if (found < 0)
        return FALSE;

    // Presunout zbyvajici cesty
    for (int i = found; i < existingCount - 1; i++)
    {
        strncpy_s(existingPaths[i], existingPaths[i + 1], _TRUNCATE);
    }
    existingCount--;

    // Prepsat vsechny klice
    WritePrivateProfileString("KnownFileStorage", NULL, NULL, fileName); // smazat celou sekci
    for (int i = 0; i < existingCount; i++)
    {
        char key[20];
        _snprintf_s(key, _TRUNCATE, "Path%d", i);
        WritePrivateProfileString("KnownFileStorage", key, existingPaths[i], fileName);
    }
    return TRUE;
}
