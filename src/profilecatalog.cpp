// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-08 | Rebuild profile directory names from allow-listed GUID characters. | Stop catalog bytes from reaching CreateFileW as a path. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | Grok 4.7 |
// | 2026-12-08 | Lock and initialize explicit profile targets. | Keep menu imports isolated while preserving the profile already running. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-07 | Validate profile path components and safe reads. | Prevent catalog IDs and reparse points from redirecting profile-file access. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Implement durable named-profile catalog and single-writer activation. | Isolate configuration snapshots and route repeat starts only to their matching profile. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |

#include "precomp.h"
#include "configstorage.h"
#include "tasklist.h"
#include "mainwnd.h"
#include <shellapi.h>
#include <shlobj.h>
#include <knownfolders.h>
#include <vector>
#include <cwctype>

namespace
{
const char PROFILE_CATALOG_MAGIC[8] = {'S', 'A', 'M', 'P', 'R', 'F', '0', '1'};
const DWORD PROFILE_CATALOG_VERSION = 1;
const DWORD PROFILE_FLAG_LEGACY = 1;
const DWORD PROFILE_FLAG_UNINITIALIZED = 2;
const DWORD PROFILE_CATALOG_MAX_BYTES = 1024 * 1024;
const DWORD PROFILE_CATALOG_MAX_PROFILES = 256;
const DWORD PROFILE_ACTIVATION_TAG = 0x53414d50;
LONG ProfileActivationRequestUID = 0;

#pragma pack(push, 4)
struct CProfileActivationPayload
{
    DWORD Tag;
    DWORD Version;
    unsigned __int64 CatalogIdentity;
    GUID ProfileId;
    CCommandLineParams Params;
};
#pragma pack(pop)

unsigned __int64 GetPathIdentity(const std::wstring& path)
{
    unsigned __int64 hash = 1469598103934665603ui64;
    for (size_t i = 0; i < path.size(); ++i)
    {
        wchar_t ch = towlower(path[i]);
        hash ^= (unsigned short)ch;
        hash *= 1099511628211ui64;
    }
    return hash;
}

std::wstring AddExtendedPrefix(const std::wstring& path)
{
    if (path.size() < MAX_PATH || path.compare(0, 4, L"\\\\?\\") == 0)
        return path;
    if (path.compare(0, 2, L"\\\\") == 0)
        return L"\\\\?\\UNC\\" + path.substr(2);
    return L"\\\\?\\" + path;
}

BOOL GetExecutableDirectory(std::wstring& directory)
{
    try
    {
        std::vector<wchar_t> buffer(512);
        for (;;)
        {
            DWORD length = GetModuleFileNameW(NULL, &buffer[0], (DWORD)buffer.size());
            if (length == 0)
                return FALSE;
            if (length < buffer.size() - 1)
            {
                std::wstring path(&buffer[0], length);
                size_t slash = path.find_last_of(L"\\/");
                if (slash == std::wstring::npos)
                    return FALSE;
                directory.assign(path, 0, slash);
                return TRUE;
            }
            if (buffer.size() >= 32768)
                return FALSE;
            buffer.resize(buffer.size() * 2);
        }
    }
    catch (...)
    {
        directory.clear();
        return FALSE;
    }
}

std::wstring JoinPath(const std::wstring& base, const wchar_t* leaf)
{
    std::wstring path(base);
    if (!path.empty() && path.back() != L'\\')
        path.push_back(L'\\');
    path += leaf;
    return path;
}

BOOL EnsureDirectoryExists(const std::wstring& inputPath, BOOL* createdLeaf = NULL)
{
    if (createdLeaf != NULL)
        *createdLeaf = FALSE;
    if (inputPath.empty())
        return FALSE;
    std::wstring path(inputPath);
    for (size_t i = 0; i < path.size(); ++i)
        if (path[i] == L'/')
            path[i] = L'\\';

    // Parse the root before creating components. In particular, a UNC share is
    // an existing root, not a directory Salamander can create beneath the server.
    size_t rootLength = 0;
    if (path.compare(0, 4, L"\\\\?\\") == 0 && path.compare(0, 8, L"\\\\?\\UNC\\") != 0)
    {
        if (path.size() < 7 || path[5] != L':' || path[6] != L'\\')
            return FALSE;
        rootLength = 7;
    }
    else if (path.compare(0, 8, L"\\\\?\\UNC\\") == 0)
    {
        size_t serverEnd = path.find(L'\\', 8);
        size_t shareEnd = serverEnd == std::wstring::npos ? std::wstring::npos : path.find(L'\\', serverEnd + 1);
        if (serverEnd == std::wstring::npos || serverEnd == 8 || serverEnd + 1 == path.size() ||
            (shareEnd != std::wstring::npos && shareEnd == serverEnd + 1))
            return FALSE;
        rootLength = shareEnd == std::wstring::npos ? path.size() : shareEnd;
    }
    else if (path.compare(0, 2, L"\\\\") == 0)
    {
        size_t serverEnd = path.find(L'\\', 2);
        size_t shareEnd = serverEnd == std::wstring::npos ? std::wstring::npos : path.find(L'\\', serverEnd + 1);
        if (serverEnd == std::wstring::npos || serverEnd == 2 || serverEnd + 1 == path.size() ||
            (shareEnd != std::wstring::npos && shareEnd == serverEnd + 1))
            return FALSE;
        rootLength = shareEnd == std::wstring::npos ? path.size() : shareEnd;
    }
    else if (path.size() >= 3 && path[1] == L':' && path[2] == L'\\')
        rootLength = 3;
    else if (!path.empty() && path[0] == L'\\')
        rootLength = 1;
    else
        return FALSE;

    const std::wstring rootApiPath = AddExtendedPrefix(path.substr(0, rootLength));
    DWORD attrs = GetFileAttributesW(rootApiPath.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0)
        return FALSE;

    size_t componentStart = rootLength;
    while (componentStart < path.size())
    {
        while (componentStart < path.size() && path[componentStart] == L'\\')
            ++componentStart;
        if (componentStart == path.size())
            break;

        size_t componentEnd = path.find(L'\\', componentStart);
        if (componentEnd == std::wstring::npos)
            componentEnd = path.size();
        const std::wstring componentPath = path.substr(0, componentEnd);
        const std::wstring componentApiPath = AddExtendedPrefix(componentPath);
        attrs = GetFileAttributesW(componentApiPath.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES)
        {
            DWORD error = GetLastError();
            if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND)
                return FALSE;
            if (!CreateDirectoryW(componentApiPath.c_str(), NULL))
            {
                if (GetLastError() != ERROR_ALREADY_EXISTS)
                    return FALSE;
            }
            else if (createdLeaf != NULL && componentEnd == path.size())
                *createdLeaf = TRUE;
            attrs = GetFileAttributesW(componentApiPath.c_str());
        }
        if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0)
            return FALSE;
        componentStart = componentEnd + 1;
    }
    return TRUE;
}

BOOL IsSafeProfileDirectory(const std::wstring& directory)
{
    const std::wstring path = AddExtendedPrefix(directory);
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
           (attributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
}

BOOL IsSafeProfileDirectoryComponent(const std::wstring& component);

// Catalog identifiers are external bytes. Only the characters of a canonical
// GUID may become a directory component; anything else would be a path.
wchar_t ProfileDirectoryCharacter(wchar_t value)
{
    if (value == L'{' || value == L'}' || value == L'-' ||
        (value >= L'0' && value <= L'9') ||
        (value >= L'A' && value <= L'F') ||
        (value >= L'a' && value <= L'f'))
        return value;
    return 0;
}

BOOL AppendProfileDirectoryCharacter(std::wstring& target, wchar_t value)
{
    // The bound rejects the NUL sentinel and every non-printable catalog byte.
    wchar_t character = ProfileDirectoryCharacter(value);
    if (character < 0x20)
        return FALSE;
    target.push_back(character);
    return TRUE;
}

std::wstring ProfileIdToString(const GUID& id)
{
    wchar_t formatted[40];
    if (StringFromGUID2(id, formatted, (int)SizeOf(formatted)) != 39)
        return std::wstring();

    try
    {
        std::wstring text;
        text.reserve(38);
        for (int i = 0; i < 38; ++i)
        {
            if (!AppendProfileDirectoryCharacter(text, formatted[i]))
                return std::wstring();
        }
        if (!IsSafeProfileDirectoryComponent(text))
            return std::wstring();
        return text;
    }
    catch (...)
    {
        return std::wstring();
    }
}

BOOL IsSafeProfileDirectoryComponent(const std::wstring& component)
{
    // Catalog bytes are untrusted. Keep the on-disk identifier a single,
    // canonical GUID component even when the catalog itself was modified.
    if (component.size() != 38 || component[0] != L'{' || component[37] != L'}')
        return FALSE;
    for (size_t i = 1; i < 37; ++i)
    {
        if (i == 9 || i == 14 || i == 19 || i == 24)
        {
            if (component[i] != L'-')
                return FALSE;
        }
        else if (!((component[i] >= L'0' && component[i] <= L'9') ||
                   (component[i] >= L'a' && component[i] <= L'f') ||
                   (component[i] >= L'A' && component[i] <= L'F')))
            return FALSE;
    }
    return TRUE;
}

BOOL IsZeroGuid(const GUID& id)
{
    static const GUID zero = {0};
    return IsEqualGUID(id, zero);
}

template <typename T>
void AppendBytes(std::vector<BYTE>& bytes, const T& value)
{
    const BYTE* begin = reinterpret_cast<const BYTE*>(&value);
    bytes.insert(bytes.end(), begin, begin + sizeof(value));
}

template <typename T>
BOOL ReadBytes(const std::vector<BYTE>& bytes, size_t& offset, T& value)
{
    if (offset > bytes.size() || sizeof(value) > bytes.size() - offset)
        return FALSE;
    memcpy(&value, &bytes[offset], sizeof(value));
    offset += sizeof(value);
    return TRUE;
}

BOOL IsSupportedSessionAndIdentity(HWND senderWindow)
{
    if (senderWindow == NULL)
        return FALSE;
    DWORD senderPid = 0;
    GetWindowThreadProcessId(senderWindow, &senderPid);
    if (senderPid == 0 || senderPid == GetCurrentProcessId())
        return FALSE;

    DWORD senderSession = 0, ourSession = 0;
    if (!ProcessIdToSessionId(senderPid, &senderSession) ||
        !ProcessIdToSessionId(GetCurrentProcessId(), &ourSession) || senderSession != ourSession)
        return FALSE;

    HANDLE senderProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, senderPid);
    HANDLE senderToken = NULL, ourToken = NULL;
    BOOL valid = FALSE;
    if (senderProcess != NULL &&
        OpenProcessToken(senderProcess, TOKEN_QUERY, &senderToken) &&
        OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &ourToken))
    {
        DWORD senderUserBytes = 0, ourUserBytes = 0, senderIntegrityBytes = 0, ourIntegrityBytes = 0;
        GetTokenInformation(senderToken, TokenUser, NULL, 0, &senderUserBytes);
        GetTokenInformation(ourToken, TokenUser, NULL, 0, &ourUserBytes);
        GetTokenInformation(senderToken, TokenIntegrityLevel, NULL, 0, &senderIntegrityBytes);
        GetTokenInformation(ourToken, TokenIntegrityLevel, NULL, 0, &ourIntegrityBytes);
        std::vector<BYTE> senderUser(senderUserBytes), ourUser(ourUserBytes);
        std::vector<BYTE> senderIntegrity(senderIntegrityBytes), ourIntegrity(ourIntegrityBytes);
        if (senderUserBytes != 0 && ourUserBytes != 0 && senderIntegrityBytes != 0 && ourIntegrityBytes != 0 &&
            GetTokenInformation(senderToken, TokenUser, &senderUser[0], senderUserBytes, &senderUserBytes) &&
            GetTokenInformation(ourToken, TokenUser, &ourUser[0], ourUserBytes, &ourUserBytes) &&
            GetTokenInformation(senderToken, TokenIntegrityLevel, &senderIntegrity[0], senderIntegrityBytes, &senderIntegrityBytes) &&
            GetTokenInformation(ourToken, TokenIntegrityLevel, &ourIntegrity[0], ourIntegrityBytes, &ourIntegrityBytes))
        {
            TOKEN_USER* senderTokenUser = reinterpret_cast<TOKEN_USER*>(&senderUser[0]);
            TOKEN_USER* ourTokenUser = reinterpret_cast<TOKEN_USER*>(&ourUser[0]);
            TOKEN_MANDATORY_LABEL* senderLabel = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(&senderIntegrity[0]);
            TOKEN_MANDATORY_LABEL* ourLabel = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(&ourIntegrity[0]);
            DWORD senderLevel = *GetSidSubAuthority(senderLabel->Label.Sid,
                                                     *GetSidSubAuthorityCount(senderLabel->Label.Sid) - 1);
            DWORD ourLevel = *GetSidSubAuthority(ourLabel->Label.Sid,
                                                  *GetSidSubAuthorityCount(ourLabel->Label.Sid) - 1);
            valid = EqualSid(senderTokenUser->User.Sid, ourTokenUser->User.Sid) && senderLevel == ourLevel;
        }
    }
    if (senderToken != NULL)
        CloseHandle(senderToken);
    if (ourToken != NULL)
        CloseHandle(ourToken);
    if (senderProcess != NULL)
        CloseHandle(senderProcess);
    return valid;
}

struct CProfileActivationSearch
{
    CProfileActivationPayload Payload;
    HWND SenderWindow;
    BOOL Activated;
};

BOOL CALLBACK TryProfileActivationWindow(HWND window, LPARAM parameter)
{
    CProfileActivationSearch* search = reinterpret_cast<CProfileActivationSearch*>(parameter);
    if (search == NULL || search->Activated)
        return !search->Activated;

    wchar_t className[96];
    int length = GetClassNameW(window, className, (int)SizeOf(className));
    if (length <= 0 || wcscmp(className, L"SalamanderMainWindowVer25") != 0)
        return TRUE;

    COPYDATASTRUCT data;
    data.dwData = PROFILE_ACTIVATION_TAG;
    data.cbData = sizeof(search->Payload);
    data.lpData = &search->Payload;
    DWORD_PTR result = 0;
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (processId != 0)
        AllowSetForegroundWindow(processId);
    if (SendMessageTimeoutW(window, WM_COPYDATA, (WPARAM)search->SenderWindow,
                            (LPARAM)&data, SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &result) && result == 1)
        search->Activated = TRUE;
    return !search->Activated;
}

BOOL RemoveProfileTree(const std::wstring& inputPath)
{
    const std::wstring path = AddExtendedPrefix(inputPath);
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES)
        return GetLastError() == ERROR_FILE_NOT_FOUND || GetLastError() == ERROR_PATH_NOT_FOUND;
    if ((attributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
        return FALSE;
    if ((attributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
        return RemoveDirectoryW(path.c_str());

    const std::wstring pattern = JoinPath(path, L"*");
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW(pattern.c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return FALSE;
    do
    {
        if (wcscmp(data.cFileName, L".") == 0 || wcscmp(data.cFileName, L"..") == 0)
            continue;
        const std::wstring child = JoinPath(inputPath, data.cFileName);
        const std::wstring childApiPath = AddExtendedPrefix(child);
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        {
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
            {
                if (!RemoveDirectoryW(childApiPath.c_str()))
                {
                    FindClose(find);
                    return FALSE;
                }
            }
            else if (!RemoveProfileTree(child))
            {
                FindClose(find);
                return FALSE;
            }
        }
        else if (!DeleteFileW(childApiPath.c_str()))
        {
            FindClose(find);
            return FALSE;
        }
    } while (FindNextFileW(find, &data));
    const DWORD findError = GetLastError();
    FindClose(find);
    if (findError != ERROR_NO_MORE_FILES)
        return FALSE;
    return RemoveDirectoryW(path.c_str()) || GetLastError() == ERROR_PATH_NOT_FOUND;
}

} // namespace

CProfileCatalog::CProfileCatalog()
{
    ZeroMemory(&DefaultProfileId, sizeof(DefaultProfileId));
    ZeroMemory(&ActiveProfileId, sizeof(ActiveProfileId));
    AskAtStartup = FALSE;
    Portable = FALSE;
    Loaded = FALSE;
    ActiveProfileLock = NULL;
}

CProfileCatalog::~CProfileCatalog()
{
    ReleaseActiveProfileLock();
}

BOOL CProfileCatalog::ResolveRootPath()
{
    std::wstring executableDirectory;
    if (!GetExecutableDirectory(executableDirectory))
        return FALSE;

    const std::wstring markerPath = JoinPath(executableDirectory, L"profiles.portable");
    const DWORD markerAttributes = GetFileAttributesW(AddExtendedPrefix(markerPath).c_str());
    Portable = markerAttributes != INVALID_FILE_ATTRIBUTES &&
               (markerAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) == 0;

    if (!Portable)
    {
        CConfigurationStorageType storageType = cstRegistry;
        char configuredFile[SAL_MAX_PATH];
        configuredFile[0] = 0;
        char exeConfig[SAL_MAX_PATH];
        exeConfig[0] = 0;
        BOOL hasBootstrap = ConfigurationStorage.LoadStorageTypeBootstrap(storageType, configuredFile, SizeOf(configuredFile));
        if (hasBootstrap &&
            storageType == cstRegFile &&
            ConfigurationStorage.GetPortableConfigFilePath(exeConfig, SizeOf(exeConfig)) &&
            configuredFile[0] != 0 && _stricmp(configuredFile, exeConfig) == 0)
            Portable = TRUE;
        else if (!hasBootstrap &&
                 ConfigurationStorage.GetPortableConfigFilePath(exeConfig, SizeOf(exeConfig)) &&
                 GetFileAttributes(exeConfig) != INVALID_FILE_ATTRIBUTES)
            Portable = TRUE; // older portable copies used config.reg beside the executable without a bootstrap INI
    }

    if (Portable)
        RootPath = JoinPath(executableDirectory, L"Profiles");
    else
    {
        PWSTR localAppData = NULL;
        if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_DEFAULT, NULL, &localAppData)) || localAppData == NULL)
            return FALSE;
        try
        {
            RootPath = JoinPath(JoinPath(localAppData, L"Open Samandarin"), L"Profiles");
        }
        catch (...)
        {
            CoTaskMemFree(localAppData);
            return FALSE;
        }
        CoTaskMemFree(localAppData);
    }
    CatalogPath = JoinPath(RootPath, L"profiles.dat");
    return TRUE;
}

BOOL CProfileCatalog::Initialize()
{
    Profiles.clear();
    ZeroMemory(&DefaultProfileId, sizeof(DefaultProfileId));
    ZeroMemory(&ActiveProfileId, sizeof(ActiveProfileId));
    AskAtStartup = FALSE;
    Loaded = FALSE;
    if (!ResolveRootPath() || !LoadCatalog())
        return FALSE;
    Loaded = TRUE;
    return TRUE;
}

BOOL CProfileCatalog::LoadCatalog()
{
    Profiles.clear();
    ZeroMemory(&DefaultProfileId, sizeof(DefaultProfileId));
    AskAtStartup = FALSE;

    const std::wstring path = AddExtendedPrefix(CatalogPath);
    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES)
        return GetLastError() == ERROR_FILE_NOT_FOUND || GetLastError() == ERROR_PATH_NOT_FOUND;
    if ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0)
        return FALSE;

    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    LARGE_INTEGER size;
    size.QuadPart = 0;
    if (!GetFileSizeEx(file, &size) || size.QuadPart < 8 + sizeof(DWORD) * 3 + sizeof(GUID) ||
        size.QuadPart > PROFILE_CATALOG_MAX_BYTES || size.HighPart != 0)
    {
        CloseHandle(file);
        return FALSE;
    }
    std::vector<BYTE> bytes;
    try
    {
        bytes.resize((size_t)size.QuadPart);
    }
    catch (...)
    {
        CloseHandle(file);
        return FALSE;
    }
    DWORD bytesRead = 0;
    BOOL read = ReadFile(file, &bytes[0], (DWORD)bytes.size(), &bytesRead, NULL) && bytesRead == bytes.size();
    CloseHandle(file);
    if (!read || memcmp(&bytes[0], PROFILE_CATALOG_MAGIC, sizeof(PROFILE_CATALOG_MAGIC)) != 0)
        return FALSE;

    size_t offset = sizeof(PROFILE_CATALOG_MAGIC);
    DWORD version = 0, profileCount = 0, flags = 0;
    if (!ReadBytes(bytes, offset, version) || !ReadBytes(bytes, offset, profileCount) ||
        !ReadBytes(bytes, offset, flags) || !ReadBytes(bytes, offset, DefaultProfileId) ||
        version != PROFILE_CATALOG_VERSION || profileCount > PROFILE_CATALOG_MAX_PROFILES || (flags & ~1u) != 0)
        return FALSE;
    AskAtStartup = (flags & 1) != 0;

    for (DWORD i = 0; i < profileCount; ++i)
    {
        CNamedProfile profile;
        DWORD profileFlags = 0, nameChars = 0;
        if (!ReadBytes(bytes, offset, profile.Id) || !ReadBytes(bytes, offset, profileFlags) ||
            !ReadBytes(bytes, offset, nameChars) || nameChars == 0 || nameChars > 128 ||
            (profileFlags & ~(PROFILE_FLAG_LEGACY | PROFILE_FLAG_UNINITIALIZED)) != 0 ||
            (size_t)nameChars * sizeof(wchar_t) > bytes.size() - offset || IsZeroGuid(profile.Id))
        {
            Profiles.clear();
            return FALSE;
        }
        profile.Name.assign(reinterpret_cast<const wchar_t*>(&bytes[offset]), nameChars);
        offset += (size_t)nameChars * sizeof(wchar_t);
        profile.IsLegacy = (profileFlags & PROFILE_FLAG_LEGACY) != 0;
        profile.IsUninitialized = (profileFlags & PROFILE_FLAG_UNINITIALIZED) != 0;
        if (profile.Name.find(L'\0') != std::wstring::npos || !IsValidProfileName(profile.Name.c_str()))
        {
            Profiles.clear();
            return FALSE;
        }
        for (size_t existing = 0; existing < Profiles.size(); ++existing)
        {
            if (IsEqualGUID(Profiles[existing].Id, profile.Id) ||
                CompareStringOrdinal(Profiles[existing].Name.c_str(), -1, profile.Name.c_str(), -1, TRUE) == CSTR_EQUAL)
            {
                Profiles.clear();
                return FALSE;
            }
        }
        Profiles.push_back(profile);
    }
    if (offset != bytes.size() || (!Profiles.empty() && FindIndexById(DefaultProfileId) < 0) ||
        (Profiles.empty() && !IsZeroGuid(DefaultProfileId)))
    {
        Profiles.clear();
        ZeroMemory(&DefaultProfileId, sizeof(DefaultProfileId));
        AskAtStartup = FALSE;
        return FALSE;
    }
    return TRUE;
}

BOOL CProfileCatalog::SaveCatalog()
{
    if (Profiles.size() > PROFILE_CATALOG_MAX_PROFILES || !EnsureDirectoryExists(RootPath))
        return FALSE;
    if ((!Profiles.empty() && FindIndexById(DefaultProfileId) < 0) ||
        (Profiles.empty() && !IsZeroGuid(DefaultProfileId)))
        return FALSE;
    std::vector<BYTE> bytes;
    try
    {
        bytes.insert(bytes.end(), PROFILE_CATALOG_MAGIC, PROFILE_CATALOG_MAGIC + sizeof(PROFILE_CATALOG_MAGIC));
        const DWORD version = PROFILE_CATALOG_VERSION;
        const DWORD profileCount = (DWORD)Profiles.size();
        const DWORD flags = AskAtStartup ? 1 : 0;
        AppendBytes(bytes, version);
        AppendBytes(bytes, profileCount);
        AppendBytes(bytes, flags);
        AppendBytes(bytes, DefaultProfileId);
        for (size_t i = 0; i < Profiles.size(); ++i)
        {
            const CNamedProfile& profile = Profiles[i];
            if (!IsValidProfileName(profile.Name.c_str()) || profile.Name.size() > 128)
                return FALSE;
            const DWORD profileFlags = (profile.IsLegacy ? PROFILE_FLAG_LEGACY : 0) |
                                       (profile.IsUninitialized ? PROFILE_FLAG_UNINITIALIZED : 0);
            const DWORD nameChars = (DWORD)profile.Name.size();
            AppendBytes(bytes, profile.Id);
            AppendBytes(bytes, profileFlags);
            AppendBytes(bytes, nameChars);
            const BYTE* nameBytes = reinterpret_cast<const BYTE*>(profile.Name.data());
            bytes.insert(bytes.end(), nameBytes, nameBytes + (size_t)nameChars * sizeof(wchar_t));
        }
    }
    catch (...)
    {
        return FALSE;
    }
    if (bytes.size() > PROFILE_CATALOG_MAX_BYTES)
        return FALSE;

    const std::wstring target = AddExtendedPrefix(CatalogPath);
    const std::wstring temporary = target + L".tmp";
    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    DWORD bytesWritten = 0;
    BOOL written = WriteFile(file, &bytes[0], (DWORD)bytes.size(), &bytesWritten, NULL) && bytesWritten == bytes.size();
    if (written)
        written = FlushFileBuffers(file);
    CloseHandle(file);
    if (!written || !MoveFileExW(temporary.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        DeleteFileW(temporary.c_str());
        return FALSE;
    }
    return TRUE;
}

BOOL CProfileCatalog::AcquireCatalogLock(HANDLE& lockFile) const
{
    lockFile = INVALID_HANDLE_VALUE;
    if (RootPath.empty() || !EnsureDirectoryExists(RootPath))
        return FALSE;
    const std::wstring path = AddExtendedPrefix(JoinPath(RootPath, L"profiles.catalog.lock"));
    lockFile = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
                           FILE_ATTRIBUTE_HIDDEN, NULL);
    return lockFile != INVALID_HANDLE_VALUE;
}

int CProfileCatalog::FindIndexById(const GUID& id) const
{
    for (size_t i = 0; i < Profiles.size(); ++i)
        if (IsEqualGUID(Profiles[i].Id, id))
            return (int)i;
    return -1;
}

BOOL CProfileCatalog::IsValidProfileName(const wchar_t* name) const
{
    if (name == NULL)
        return FALSE;
    size_t length = wcslen(name);
    if (length == 0 || length > 128 || iswspace(name[0]) || iswspace(name[length - 1]))
        return FALSE;
    for (size_t i = 0; i < length; ++i)
    {
        if (name[i] < 0x20 || name[i] == 0x7f)
            return FALSE;
        if (name[i] >= 0xd800 && name[i] <= 0xdbff)
        {
            if (i + 1 >= length || name[i + 1] < 0xdc00 || name[i + 1] > 0xdfff)
                return FALSE;
            ++i;
        }
        else if (name[i] >= 0xdc00 && name[i] <= 0xdfff)
            return FALSE;
    }
    return TRUE;
}

BOOL CProfileCatalog::EnsureLegacyDefault(BOOL legacyConfigurationExists)
{
    if (!Loaded || !legacyConfigurationExists || !Profiles.empty())
        return TRUE;
    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    if (ret && Profiles.empty())
    {
        CNamedProfile profile;
        if (FAILED(CoCreateGuid(&profile.Id)))
            ret = FALSE;
        else
        {
            profile.Name = L"Default";
            profile.IsLegacy = TRUE;
            Profiles.push_back(profile);
            DefaultProfileId = profile.Id;
            ret = SaveCatalog();
            if (!ret)
            {
                Profiles.clear();
                ZeroMemory(&DefaultProfileId, sizeof(DefaultProfileId));
            }
        }
    }
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::ParseStartupOptions(CProfileStartupOptions& options) const
{
    return ParseProfileStartupOptions(options);
}

BOOL CProfileCatalog::ResolveStartupProfile(const CProfileStartupOptions& options, BOOL& needsSelection)
{
    needsSelection = FALSE;
    if (!Loaded)
        return FALSE;
    if (options.HasProfile)
    {
        const CNamedProfile* profile = NULL;
        if (options.UsesId)
        {
            if (!FindProfileById(options.RequestedId, profile))
                return FALSE;
            ActiveProfileId = profile->Id;
        }
        else
        {
            GUID id;
            if (!FindProfileByName(options.RequestedName.c_str(), id))
                return FALSE;
            ActiveProfileId = id;
        }
        return TRUE;
    }

    if (Profiles.empty())
    {
        needsSelection = !options.ShowWelcome;
        ZeroMemory(&ActiveProfileId, sizeof(ActiveProfileId));
        return TRUE;
    }
    if (FindIndexById(DefaultProfileId) < 0)
        DefaultProfileId = Profiles[0].Id;
    ActiveProfileId = DefaultProfileId;
    // Explicit -welcome is handled by the configuration Welcome dialog, which
    // also offers a target-profile selector. Ask-at-startup remains the compact
    // profile-only picker.
    needsSelection = AskAtStartup && !options.ShowWelcome;
    return TRUE;
}

BOOL CopyProfileFileHandle(HANDLE source, const std::wstring& targetPath)
{
    if (source == NULL || source == INVALID_HANDLE_VALUE || targetPath.empty())
        return FALSE;
    std::wstring targetApiPath;
    try
    {
        targetApiPath = AddExtendedPrefix(targetPath);
    }
    catch (...)
    {
        return FALSE;
    }
    HANDLE target = CreateFileW(targetApiPath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW,
                                FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (target == INVALID_HANDLE_VALUE)
        return FALSE;

    BY_HANDLE_FILE_INFORMATION information;
    BOOL copied = GetFileInformationByHandle(target, &information) &&
                  (information.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) == 0;
    BYTE buffer[64 * 1024];
    while (copied)
    {
        DWORD bytesRead = 0;
        if (!ReadFile(source, buffer, (DWORD)sizeof(buffer), &bytesRead, NULL))
        {
            copied = FALSE;
            break;
        }
        if (bytesRead == 0)
            break;
        DWORD writtenTotal = 0;
        while (writtenTotal < bytesRead)
        {
            DWORD written = 0;
            if (!WriteFile(target, buffer + writtenTotal, bytesRead - writtenTotal, &written, NULL) || written == 0)
            {
                copied = FALSE;
                break;
            }
            writtenTotal += written;
        }
    }
    if (copied)
        copied = FlushFileBuffers(target);
    CloseHandle(target);
    if (!copied)
        DeleteFileW(targetApiPath.c_str());
    return copied;
}

BOOL CProfileCatalog::FindProfileByName(const wchar_t* name, GUID& id) const
{
    if (name == NULL)
        return FALSE;
    for (size_t i = 0; i < Profiles.size(); ++i)
    {
        if (CompareStringOrdinal(Profiles[i].Name.c_str(), -1, name, -1, TRUE) == CSTR_EQUAL)
        {
            id = Profiles[i].Id;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL CProfileCatalog::FindProfileById(const GUID& id, const CNamedProfile*& profile) const
{
    int index = FindIndexById(id);
    if (index < 0)
    {
        profile = NULL;
        return FALSE;
    }
    profile = &Profiles[index];
    return TRUE;
}

BOOL CProfileCatalog::GetProfileDirectoryPath(const GUID& id, std::wstring& directoryPath) const
{
    if (FindIndexById(id) < 0 || RootPath.empty())
    {
        directoryPath.clear();
        return FALSE;
    }
    try
    {
        const std::wstring raw = ProfileIdToString(id);
        std::wstring component;
        component.reserve(38);
        for (size_t i = 0; i < raw.size(); ++i)
        {
            wchar_t character = ProfileDirectoryCharacter(raw[i]);
            if (character < 0x20)
            {
                directoryPath.clear();
                return FALSE;
            }
            component.push_back(character);
        }
        if (!IsSafeProfileDirectoryComponent(component))
        {
            directoryPath.clear();
            return FALSE;
        }
        directoryPath = JoinPath(RootPath, component.c_str());
        return TRUE;
    }
    catch (...)
    {
        directoryPath.clear();
        return FALSE;
    }
}

BOOL CProfileCatalog::GetProfileFilePath(const GUID& id, std::wstring& filePath) const
{
    std::wstring directory;
    if (!GetProfileDirectoryPath(id, directory))
    {
        filePath.clear();
        return FALSE;
    }
    try
    {
        filePath = JoinPath(directory, L"config.reg");
        return TRUE;
    }
    catch (...)
    {
        filePath.clear();
        return FALSE;
    }
}

BOOL CProfileCatalog::GetActiveProfileFilePath(std::wstring& filePath) const
{
    if (IsZeroGuid(ActiveProfileId) || IsActiveProfileLegacy())
        return FALSE;
    return GetProfileFilePath(ActiveProfileId, filePath);
}

BOOL CProfileCatalog::OpenProfileConfigurationForReading(const GUID& id, HANDLE& file) const
{
    file = INVALID_HANDLE_VALUE;
    const CNamedProfile* profile = NULL;
    std::wstring filePath;
    if (!FindProfileById(id, profile) || profile == NULL || profile->IsLegacy ||
        !GetProfileFilePath(id, filePath))
        return FALSE;

    std::wstring apiPath;
    try
    {
        apiPath = AddExtendedPrefix(filePath);
    }
    catch (...)
    {
        return FALSE;
    }
    HANDLE opened = CreateFileW(apiPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (opened == INVALID_HANDLE_VALUE)
        return FALSE;

    BY_HANDLE_FILE_INFORMATION information;
    if (!GetFileInformationByHandle(opened, &information) ||
        (information.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
    {
        CloseHandle(opened);
        return FALSE;
    }
    file = opened;
    return TRUE;
}

BOOL CProfileCatalog::OpenActiveProfileConfigurationForReading(HANDLE& file) const
{
    return OpenProfileConfigurationForReading(ActiveProfileId, file);
}

BOOL CProfileCatalog::GetActiveProfileName(std::wstring& name) const
{
    const CNamedProfile* profile = NULL;
    if (!FindProfileById(ActiveProfileId, profile))
        return FALSE;
    name = profile->Name;
    return TRUE;
}

BOOL CProfileCatalog::GetCatalogIdentity(unsigned __int64& identity) const
{
    if (RootPath.empty())
        return FALSE;
    identity = GetPathIdentity(RootPath);
    return TRUE;
}

BOOL CProfileCatalog::GetAppUserModelId(std::wstring& appUserModelId) const
{
    if (!IsActiveProfileSelected() || RootPath.empty())
        return FALSE;
    const unsigned __int64 hash = GetPathIdentity(RootPath);
    const std::wstring profileIdWithBraces = ProfileIdToString(ActiveProfileId);
    if (profileIdWithBraces.size() < 2)
        return FALSE;
    const std::wstring profileId = profileIdWithBraces.substr(1, profileIdWithBraces.size() - 2);
    wchar_t buffer[128];
    _snwprintf_s(buffer, _TRUNCATE, L"OpenSamandarin.Profile.%016llX.%ls", hash, profileId.c_str());
    appUserModelId.assign(buffer);
    return TRUE;
}

const CNamedProfile* CProfileCatalog::GetProfileAt(size_t index) const
{
    return index < Profiles.size() ? &Profiles[index] : NULL;
}

size_t CProfileCatalog::GetProfileCount() const { return Profiles.size(); }
const GUID& CProfileCatalog::GetDefaultProfileId() const { return DefaultProfileId; }
const GUID& CProfileCatalog::GetActiveProfileId() const { return ActiveProfileId; }
BOOL CProfileCatalog::IsAskAtStartup() const { return AskAtStartup; }
BOOL CProfileCatalog::IsPortable() const { return Portable; }

BOOL CProfileCatalog::IsActiveProfileLegacy() const
{
    const CNamedProfile* profile = NULL;
    return FindProfileById(ActiveProfileId, profile) && profile->IsLegacy;
}

BOOL CProfileCatalog::IsActiveProfileUninitialized() const
{
    const CNamedProfile* profile = NULL;
    return FindProfileById(ActiveProfileId, profile) && profile != NULL &&
           !profile->IsLegacy && profile->IsUninitialized;
}

BOOL CProfileCatalog::IsActiveProfileSelected() const
{
    return FindIndexById(ActiveProfileId) >= 0;
}

BOOL CProfileCatalog::SetActiveProfile(const GUID& id)
{
    if (FindIndexById(id) < 0)
        return FALSE;
    ActiveProfileId = id;
    return TRUE;
}

BOOL CProfileCatalog::SwitchActiveProfileForStartup(const GUID& id, DWORD& error)
{
    error = ERROR_SUCCESS;
    const int newIndex = FindIndexById(id);
    if (!Loaded || newIndex < 0)
    {
        error = ERROR_NOT_FOUND;
        return FALSE;
    }

    const GUID previousId = ActiveProfileId;
    const BOOL previousSelected = IsActiveProfileSelected();
    const BOOL previousWasNamed = previousSelected && !IsActiveProfileLegacy();
    if (!IsEqualGUID(previousId, id))
    {
        ReleaseActiveProfileLock();
        ActiveProfileId = id;
    }

    if (IsActiveProfileLegacy())
        return TRUE;
    if (AcquireActiveProfileLock(error))
        return TRUE;

    ActiveProfileId = previousId;
    if (previousWasNamed)
    {
        DWORD restoreError = ERROR_SUCCESS;
        if (!AcquireActiveProfileLock(restoreError))
            TRACE_E("SwitchActiveProfileForStartup(): failed to restore the previous profile lock, error: " << restoreError);
    }
    if (!previousSelected)
        ZeroMemory(&ActiveProfileId, sizeof(ActiveProfileId));
    return FALSE;
}

BOOL CProfileCatalog::SetDefaultProfile(const GUID& id)
{
    if (FindIndexById(id) < 0)
        return FALSE;
    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    if (ret && FindIndexById(id) >= 0)
    {
        const GUID previousDefault = DefaultProfileId;
        DefaultProfileId = id;
        ret = SaveCatalog();
        if (!ret)
            DefaultProfileId = previousDefault;
    }
    else
        ret = FALSE;
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::SetAskAtStartup(BOOL ask)
{
    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    if (ret)
    {
        const BOOL previousAskAtStartup = AskAtStartup;
        AskAtStartup = ask;
        ret = SaveCatalog();
        if (!ret)
            AskAtStartup = previousAskAtStartup;
    }
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::CreateProfile(const wchar_t* name, BOOL copyCurrentConfiguration, const char* sourceRoot,
                                    const GUID* startupSourceProfileId)
{
    if (!Loaded || !IsValidProfileName(name))
        return FALSE;
    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    if (!ret)
    {
        CloseHandle(catalogLock);
        return FALSE;
    }
    GUID duplicate;
    if (FindProfileByName(name, duplicate) || Profiles.size() >= PROFILE_CATALOG_MAX_PROFILES)
    {
        CloseHandle(catalogLock);
        return FALSE;
    }

    CNamedProfile profile;
    if (FAILED(CoCreateGuid(&profile.Id)))
    {
        CloseHandle(catalogLock);
        return FALSE;
    }
    try
    {
        profile.Name = name;
    }
    catch (...)
    {
        CloseHandle(catalogLock);
        return FALSE;
    }
    profile.IsLegacy = FALSE;
    profile.IsUninitialized = FALSE;

    std::wstring directory, configPath;
    BOOL createdProfileDirectory = FALSE;
    try
    {
        directory = JoinPath(RootPath, ProfileIdToString(profile.Id).c_str());
        configPath = JoinPath(directory, L"config.reg");
        ret = EnsureDirectoryExists(directory, &createdProfileDirectory) && IsSafeProfileDirectory(directory);
    }
    catch (...)
    {
        ret = FALSE;
    }
    if (ret && copyCurrentConfiguration && startupSourceProfileId != NULL)
    {
        const CNamedProfile* sourceProfile = NULL;
        ret = FindProfileById(*startupSourceProfileId, sourceProfile) && sourceProfile != NULL;
        if (ret)
            profile.IsUninitialized = sourceProfile->IsUninitialized;
        if (ret && sourceProfile->IsLegacy)
            ret = sourceRoot != NULL &&
                  ConfigurationStorage.ExportCurrentConfigurationToWideFile(configPath.c_str(), sourceRoot);
        else if (ret)
        {
            HANDLE sourceFile = INVALID_HANDLE_VALUE;
            ret = OpenProfileConfigurationForReading(*startupSourceProfileId, sourceFile);
            if (ret)
            {
                ret = CopyProfileFileHandle(sourceFile, configPath);
                CloseHandle(sourceFile);
            }
        }
    }
    else if (ret && copyCurrentConfiguration)
        ret = sourceRoot != NULL && ConfigurationStorage.ExportCurrentConfigurationToWideFile(configPath.c_str(), sourceRoot);
    else if (ret)
    {
        profile.IsUninitialized = TRUE;
        try
        {
            const std::wstring configFileForApi = AddExtendedPrefix(configPath);
            HANDLE emptyConfig = CreateFileW(configFileForApi.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW,
                                             FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
            ret = emptyConfig != INVALID_HANDLE_VALUE;
            if (ret)
                CloseHandle(emptyConfig);
        }
        catch (...)
        {
            ret = FALSE;
        }
    }
    if (ret)
    {
        const GUID previousDefault = DefaultProfileId;
        Profiles.push_back(profile);
        if (Profiles.size() == 1)
            DefaultProfileId = profile.Id;
        ret = SaveCatalog();
        if (!ret)
        {
            Profiles.pop_back();
            DefaultProfileId = previousDefault;
        }
    }
    if (!ret && createdProfileDirectory)
        RemoveProfileTree(directory);
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::RenameProfile(const GUID& id, const wchar_t* name)
{
    if (!IsValidProfileName(name))
        return FALSE;
    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    int index = ret ? FindIndexById(id) : -1;
    if (index < 0)
        ret = FALSE;
    GUID duplicate;
    if (ret && FindProfileByName(name, duplicate) && !IsEqualGUID(duplicate, id))
        ret = FALSE;
    if (ret)
    {
        std::wstring previousName = Profiles[index].Name;
        Profiles[index].Name = name;
        ret = SaveCatalog();
        if (!ret)
            Profiles[index].Name.swap(previousName);
    }
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::DeleteProfile(const GUID& id)
{
    if (IsEqualGUID(id, DefaultProfileId) || IsEqualGUID(id, ActiveProfileId))
        return FALSE;
    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    int index = ret ? FindIndexById(id) : -1;
    if (index < 0 || Profiles.size() <= 1 ||
        (ret && Profiles[index].IsLegacy) ||
        (ret && (IsEqualGUID(id, DefaultProfileId) || IsEqualGUID(id, ActiveProfileId))))
        ret = FALSE;

    HANDLE profileLock = INVALID_HANDLE_VALUE;
    std::wstring directory;
    CNamedProfile removedProfile;
    BOOL profileRemovedFromCatalog = FALSE;
    BOOL profileDirectoryExists = FALSE;
    if (ret)
    {
        ret = GetProfileDirectoryPath(id, directory);
    }
    if (ret)
    {
        const DWORD directoryAttributes = GetFileAttributesW(AddExtendedPrefix(directory).c_str());
        if (directoryAttributes == INVALID_FILE_ATTRIBUTES)
        {
            const DWORD error = GetLastError();
            ret = error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND;
        }
        else
        {
            profileDirectoryExists = TRUE;
            ret = IsSafeProfileDirectory(directory);
        }
    }
    if (ret && profileDirectoryExists)
    {
        const std::wstring lockPath = AddExtendedPrefix(JoinPath(directory, L"profile.lock"));
        profileLock = CreateFileW(lockPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
                                  FILE_ATTRIBUTE_HIDDEN | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
        ret = profileLock != INVALID_HANDLE_VALUE;
        if (ret)
        {
            BY_HANDLE_FILE_INFORMATION lockInformation;
            if (!GetFileInformationByHandle(profileLock, &lockInformation) ||
                (lockInformation.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
            {
                CloseHandle(profileLock);
                profileLock = INVALID_HANDLE_VALUE;
                ret = FALSE;
            }
        }
    }
    if (ret)
    {
        removedProfile = Profiles[index];
        Profiles.erase(Profiles.begin() + index);
        profileRemovedFromCatalog = TRUE;
        ret = SaveCatalog();
        if (!ret)
        {
            Profiles.insert(Profiles.begin() + index, removedProfile);
            profileRemovedFromCatalog = FALSE;
        }
    }
    if (profileLock != INVALID_HANDLE_VALUE)
        CloseHandle(profileLock);
    if (ret && !directory.empty() && !RemoveProfileTree(directory))
    {
        if (profileRemovedFromCatalog)
        {
            Profiles.insert(Profiles.begin() + index, removedProfile);
            if (!SaveCatalog())
                TRACE_E("DeleteProfile(): failed to restore the profile catalog after directory removal failed.");
        }
        ret = FALSE;
    }
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::AcquireProfileLock(const GUID& id, HANDLE& profileLock, DWORD& error)
{
    error = ERROR_SUCCESS;
    profileLock = NULL;
    if (!Loaded || IsZeroGuid(id))
    {
        error = ERROR_NOT_FOUND;
        return FALSE;
    }

    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
    {
        error = GetLastError();
        return FALSE;
    }
    if (!LoadCatalog() || FindIndexById(id) < 0)
    {
        CloseHandle(catalogLock);
        error = ERROR_NOT_FOUND;
        return FALSE;
    }

    std::wstring directory;
    if (!GetProfileDirectoryPath(id, directory))
    {
        CloseHandle(catalogLock);
        error = ERROR_NOT_FOUND;
        return FALSE;
    }
    if (!EnsureDirectoryExists(directory) || !IsSafeProfileDirectory(directory))
    {
        error = GetLastError();
        CloseHandle(catalogLock);
        return FALSE;
    }
    std::wstring lockPath;
    try
    {
        lockPath = AddExtendedPrefix(JoinPath(directory, L"profile.lock"));
    }
    catch (...)
    {
        error = ERROR_NOT_ENOUGH_MEMORY;
        CloseHandle(catalogLock);
        return FALSE;
    }
    HANDLE openedLock = CreateFileW(lockPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
                                    FILE_ATTRIBUTE_HIDDEN | FILE_FLAG_OPEN_REPARSE_POINT, NULL);
    if (openedLock == INVALID_HANDLE_VALUE)
    {
        error = GetLastError();
        CloseHandle(catalogLock);
        return FALSE;
    }
    BY_HANDLE_FILE_INFORMATION lockInformation;
    if (!GetFileInformationByHandle(openedLock, &lockInformation) ||
        (lockInformation.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
    {
        error = ERROR_INVALID_DATA;
        CloseHandle(openedLock);
        CloseHandle(catalogLock);
        return FALSE;
    }
    profileLock = openedLock;
    CloseHandle(catalogLock);
    return TRUE;
}

BOOL CProfileCatalog::AcquireActiveProfileLock(DWORD& error)
{
    error = ERROR_SUCCESS;
    if (ActiveProfileLock != NULL && ActiveProfileLock != INVALID_HANDLE_VALUE)
        return TRUE;
    return AcquireProfileLock(ActiveProfileId, ActiveProfileLock, error);
}

BOOL CProfileCatalog::MarkProfileInitialized(const GUID& id)
{
    if (!Loaded || IsZeroGuid(id))
        return FALSE;

    HANDLE catalogLock;
    if (!AcquireCatalogLock(catalogLock))
        return FALSE;
    BOOL ret = LoadCatalog();
    int index = ret ? FindIndexById(id) : -1;
    if (index < 0 || Profiles[index].IsLegacy)
        ret = FALSE;
    if (ret && Profiles[index].IsUninitialized)
    {
        Profiles[index].IsUninitialized = FALSE;
        ret = SaveCatalog();
        if (!ret)
            Profiles[index].IsUninitialized = TRUE;
    }
    CloseHandle(catalogLock);
    return ret;
}

BOOL CProfileCatalog::MarkActiveProfileInitialized()
{
    return MarkProfileInitialized(ActiveProfileId);
}

void CProfileCatalog::ReleaseActiveProfileLock()
{
    if (ActiveProfileLock != NULL && ActiveProfileLock != INVALID_HANDLE_VALUE)
        CloseHandle(ActiveProfileLock);
    ActiveProfileLock = NULL;
}

BOOL CProfileCatalog::TryActivateRunningProfile(const CCommandLineParams* params, DWORD* error) const
{
    if (error != NULL)
        *error = ERROR_SUCCESS;
    if (params == NULL || IsZeroGuid(ActiveProfileId))
        return FALSE;
    HWND sender = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL,
                                  GetModuleHandleW(NULL), NULL);
    if (sender == NULL)
    {
        if (error != NULL)
            *error = GetLastError();
        return FALSE;
    }

    CProfileActivationSearch search;
    search.Payload.Tag = PROFILE_ACTIVATION_TAG;
    search.Payload.Version = 2;
    if (!GetCatalogIdentity(search.Payload.CatalogIdentity))
    {
        DestroyWindow(sender);
        if (error != NULL)
            *error = ERROR_NOT_FOUND;
        return FALSE;
    }
    search.Payload.ProfileId = ActiveProfileId;
    search.Payload.Params = *params;
    search.SenderWindow = sender;
    search.Activated = FALSE;

    const DWORD start = GetTickCount();
    do
    {
        EnumWindows(TryProfileActivationWindow, (LPARAM)&search);
        if (search.Activated)
            break;
        Sleep(100);
    } while (GetTickCount() - start < TASKLIST_TODO_TIMEOUT);

    DestroyWindow(sender);
    if (!search.Activated && error != NULL)
        *error = ERROR_TIMEOUT;
    return search.Activated;
}

BOOL CProfileCatalog::IsCurrentProfileId(const GUID& id) const
{
    return !IsZeroGuid(ActiveProfileId) && IsEqualGUID(ActiveProfileId, id) && IsActiveProfileSelected();
}

BOOL ParseProfileStartupOptions(CProfileStartupOptions& options)
{
    options = CProfileStartupOptions();
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv == NULL)
        return FALSE;
    BOOL seenProfile = FALSE, seenWelcome = FALSE, seenLegacyImport = FALSE;
    BOOL valid = TRUE;
    for (int i = 1; i < argc && valid; ++i)
    {
        if (_wcsicmp(argv[i], L"-profile") == 0 || _wcsicmp(argv[i], L"-profile-id") == 0)
        {
            if (seenProfile || i + 1 >= argc || argv[i + 1][0] == 0)
            {
                valid = FALSE;
                break;
            }
            seenProfile = TRUE;
            options.HasProfile = TRUE;
            options.UsesId = _wcsicmp(argv[i], L"-profile-id") == 0;
            if (options.UsesId)
                valid = SUCCEEDED(CLSIDFromString(argv[++i], &options.RequestedId));
            else
                options.RequestedName = argv[++i];
        }
        else if (_wcsicmp(argv[i], L"-welcome") == 0)
        {
            seenWelcome = TRUE;
            options.ShowWelcome = TRUE;
        }
        else if (_wcsicmp(argv[i], L"-c") == 0)
        {
            seenLegacyImport = TRUE;
            options.HasLegacyImport = TRUE;
            if (i + 1 < argc)
                ++i;
        }
        else if (_wcsicmp(argv[i], L"-l") == 0 || _wcsicmp(argv[i], L"-r") == 0 ||
                 _wcsicmp(argv[i], L"-a") == 0 || _wcsicmp(argv[i], L"-aj") == 0 ||
                 _wcsicmp(argv[i], L"-i") == 0 || _wcsicmp(argv[i], L"-t") == 0 ||
                 _wcsicmp(argv[i], L"-p") == 0 || _wcsicmp(argv[i], L"-run_notepad") == 0 ||
                 _wcsicmp(argv[i], L"-language") == 0 || _wcsicmp(argv[i], L"/language") == 0 ||
                 _wcsicmp(argv[i], L"-language-hint") == 0)
        {
            if (i + 1 < argc)
                ++i;
        }
    }
    if (seenProfile && (seenWelcome || seenLegacyImport))
        valid = FALSE;
    LocalFree(argv);
    return valid;
}

BOOL ReceiveProfileActivation(HWND targetWindow, HWND senderWindow, const COPYDATASTRUCT* copyData)
{
    if (targetWindow == NULL || copyData == NULL || copyData->dwData != PROFILE_ACTIVATION_TAG ||
        copyData->cbData != sizeof(CProfileActivationPayload) || copyData->lpData == NULL ||
        !IsSupportedSessionAndIdentity(senderWindow))
        return FALSE;
    const CProfileActivationPayload* payload = reinterpret_cast<const CProfileActivationPayload*>(copyData->lpData);
    unsigned __int64 catalogIdentity = 0;
    if (payload->Tag != PROFILE_ACTIVATION_TAG || payload->Version != 2 ||
        !ProfileCatalog.GetCatalogIdentity(catalogIdentity) ||
        payload->CatalogIdentity != catalogIdentity ||
        !ProfileCatalog.IsCurrentProfileId(payload->ProfileId) ||
        payload->Params.ActivatePanel > 2 ||
        payload->Params.SetTitlePrefix > TRUE ||
        payload->Params.SetMainWindowIconIndex > TRUE ||
        (payload->Params.SetMainWindowIconIndex &&
         payload->Params.MainWindowIconIndex >= MAINWINDOWICONS_COUNT) ||
        memchr(payload->Params.LeftPath, 0, sizeof(payload->Params.LeftPath)) == NULL ||
        memchr(payload->Params.RightPath, 0, sizeof(payload->Params.RightPath)) == NULL ||
        memchr(payload->Params.ActivePath, 0, sizeof(payload->Params.ActivePath)) == NULL ||
        (payload->Params.SetTitlePrefix &&
         memchr(payload->Params.TitlePrefix, 0, sizeof(payload->Params.TitlePrefix)) == NULL))
        return FALSE;

    EnterCriticalSection(&CommandLineParamsCS);
    CommandLineParams = payload->Params;
    CommandLineParams.Version = 1;
    CommandLineParams.RequestUID = static_cast<DWORD>(InterlockedIncrement(&ProfileActivationRequestUID));
    if (CommandLineParams.RequestUID == 0)
        CommandLineParams.RequestUID = 1;
    CommandLineParams.RequestTimestamp = GetTickCount();
    const DWORD requestUID = CommandLineParams.RequestUID;
    if (CommandLineParamsProcessed != NULL)
        ResetEvent(CommandLineParamsProcessed);
    LeaveCriticalSection(&CommandLineParamsCS);
    if (PostMessage(targetWindow, WM_USER_WAKEUP_FROM_IDLE, 0, 0))
        return TRUE;

    EnterCriticalSection(&CommandLineParamsCS);
    if (CommandLineParams.RequestUID == requestUID)
    {
        CommandLineParams = CCommandLineParams();
        if (CommandLineParamsProcessed != NULL)
            SetEvent(CommandLineParamsProcessed);
    }
    LeaveCriticalSection(&CommandLineParamsCS);
    return FALSE;
}
