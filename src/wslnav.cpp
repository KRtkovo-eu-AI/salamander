// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Detect WSL from the Lxss registry key. | Availability must not start a distribution or open its filesystem. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Open the WSL registry key outside the handle monitor. | The monitor tracks RegOpenKeyEx, and the wide call is not one of its methods. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Enumerate installed WSL distributions from the registry. | Change Drive can list distros and open their roots without starting them. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |

#include "precomp.h"

#include "wslnav.h"
#include "fileswnd.h"

#include <algorithm>
#include <string>
#include <vector>

namespace
{

const wchar_t* const WslRegistryKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Lxss";
const DWORD WslStateInstalled = 1;

std::wstring Utf8ToWide(const char* text)
{
    if (text == NULL || text[0] == 0)
        return std::wstring();
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (count <= 0)
    {
        count = MultiByteToWideChar(CP_ACP, 0, text, -1, NULL, 0);
        codePage = CP_ACP;
        flags = 0;
    }
    if (count <= 1)
        return std::wstring();
    std::wstring wide(static_cast<size_t>(count - 1), L'\0');
    if (MultiByteToWideChar(codePage, flags, text, -1, &wide[0], count) == 0)
        return std::wstring();
    return wide;
}

std::string WideToUtf8(const std::wstring& text)
{
    if (text.empty())
        return std::string();
    int count = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, NULL, 0, NULL, NULL);
    if (count <= 1)
        return std::string();
    std::string utf8(static_cast<size_t>(count - 1), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, &utf8[0], count, NULL, NULL);
    return utf8;
}

std::wstring TrimTrailingSlashes(std::wstring path)
{
    while (path.size() > 1 && (path.back() == L'\\' || path.back() == L'/'))
        path.pop_back();
    return path;
}

BOOL DistributionNameFromUnc(const std::wstring& unc, std::wstring* name)
{
    static const wchar_t* prefixes[] = {L"\\\\wsl.localhost\\", L"\\\\wsl$\\"};
    for (int index = 0; index < 2; ++index)
    {
        const size_t prefixLength = wcslen(prefixes[index]);
        if (unc.size() < prefixLength ||
            CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE,
                           unc.c_str(), static_cast<int>(prefixLength),
                           prefixes[index], static_cast<int>(prefixLength)) != CSTR_EQUAL)
            continue;
        size_t end = unc.find_first_of(L"\\/", prefixLength);
        *name = unc.substr(prefixLength, end == std::wstring::npos ? std::wstring::npos : end - prefixLength);
        return !name->empty();
    }
    return FALSE;
}

BOOL ReadRegistryString(HKEY key, const wchar_t* valueName, std::wstring* value)
{
    DWORD type = 0;
    DWORD bytes = 0;
    if (RegQueryValueExW(key, valueName, NULL, &type, NULL, &bytes) != ERROR_SUCCESS ||
        type != REG_SZ || bytes < sizeof(wchar_t) || bytes > 2048 * sizeof(wchar_t))
        return FALSE;
    std::wstring text(bytes / sizeof(wchar_t), L'\0');
    if (RegQueryValueExW(key, valueName, NULL, &type,
                         reinterpret_cast<BYTE*>(&text[0]), &bytes) != ERROR_SUCCESS ||
        type != REG_SZ)
        return FALSE;
    size_t end = text.find(L'\0');
    if (end != std::wstring::npos)
        text.erase(end);
    if (text.empty())
        return FALSE;
    *value = text;
    return TRUE;
}

BOOL ReadInstalledState(HKEY key)
{
    DWORD type = 0;
    DWORD state = 0;
    DWORD bytes = sizeof(state);
    if (RegQueryValueExW(key, L"State", NULL, &type,
                         reinterpret_cast<BYTE*>(&state), &bytes) != ERROR_SUCCESS ||
        type != REG_DWORD || bytes != sizeof(state))
        return FALSE;
    return state == WslStateInstalled;
}

} // namespace

BOOL IsWslAvailable()
{
    HKEY key = NULL;
    if (NOHANDLES(RegOpenKeyExW(HKEY_CURRENT_USER, WslRegistryKey, 0, KEY_READ, &key)) == ERROR_SUCCESS)
    {
        NOHANDLES(RegCloseKey(key));
        return TRUE;
    }
    if (NOHANDLES(RegOpenKeyExW(HKEY_LOCAL_MACHINE, WslRegistryKey, 0, KEY_READ, &key)) == ERROR_SUCCESS)
    {
        NOHANDLES(RegCloseKey(key));
        return TRUE;
    }
    return FALSE;
}

BOOL IsSafeWslDistributionName(const wchar_t* name)
{
    if (name == NULL || name[0] == 0)
        return FALSE;
    const size_t length = wcslen(name);
    if (name[0] == L' ' || name[0] == L'.' ||
        name[length - 1] == L' ' || name[length - 1] == L'.')
        return FALSE;
    if (wcscmp(name, L".") == 0 || wcscmp(name, L"..") == 0)
        return FALSE;
    for (const wchar_t* cursor = name; *cursor != 0; ++cursor)
    {
        if (*cursor < 32 || wcschr(L"\\/:*?\"<>|", *cursor) != NULL)
            return FALSE;
    }
    return TRUE;
}

std::wstring WslDistributionUncRoot(const wchar_t* name)
{
    std::wstring path = L"\\\\wsl.localhost\\";
    if (name != NULL)
        path += name;
    return path;
}

BOOL EnumerateInstalledWslDistributions(std::vector<std::wstring>& names)
{
    names.clear();
    HKEY root = NULL;
    if (NOHANDLES(RegOpenKeyExW(HKEY_CURRENT_USER, WslRegistryKey, 0, KEY_READ, &root)) != ERROR_SUCCESS)
        return TRUE;

    DWORD index = 0;
    for (;;)
    {
        wchar_t child[64];
        DWORD childLength = _countof(child);
        const LONG enumerated = RegEnumKeyExW(root, index, child, &childLength, NULL, NULL, NULL, NULL);
        if (enumerated != ERROR_SUCCESS)
            break;
        ++index;
        HKEY distro = NULL;
        if (NOHANDLES(RegOpenKeyExW(root, child, 0, KEY_READ, &distro)) != ERROR_SUCCESS)
            continue;
        std::wstring name;
        if (ReadInstalledState(distro) &&
            ReadRegistryString(distro, L"DistributionName", &name) &&
            IsSafeWslDistributionName(name.c_str()))
            names.push_back(name);
        NOHANDLES(RegCloseKey(distro));
    }
    NOHANDLES(RegCloseKey(root));

    std::sort(names.begin(), names.end(), [](const std::wstring& left, const std::wstring& right) {
        return CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE,
                              left.c_str(), -1, right.c_str(), -1) == CSTR_LESS_THAN;
    });
    names.erase(std::unique(names.begin(), names.end(), [](const std::wstring& left, const std::wstring& right) {
                    return CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE,
                                          left.c_str(), -1, right.c_str(), -1) == CSTR_EQUAL;
                }),
                names.end());
    return TRUE;
}

char* BuildWslDistributionSignatureAlloc()
{
    std::vector<std::wstring> names;
    EnumerateInstalledWslDistributions(names);
    std::string signature;
    for (size_t index = 0; index < names.size(); ++index)
    {
        if (index != 0)
            signature.push_back('\n');
        signature += WideToUtf8(names[index]);
    }
    return DupStr(signature.c_str());
}

BOOL WslUncMatchesPanelPath(const char* panelPath, const char* distributionUncUtf8)
{
    if (panelPath == NULL || distributionUncUtf8 == NULL)
        return FALSE;
    const std::wstring panel = TrimTrailingSlashes(Utf8ToWide(panelPath));
    const std::wstring distribution = TrimTrailingSlashes(Utf8ToWide(distributionUncUtf8));
    std::wstring panelName;
    std::wstring distributionName;
    if (!DistributionNameFromUnc(panel, &panelName) ||
        !DistributionNameFromUnc(distribution, &distributionName))
        return FALSE;
    return CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE,
                          panelName.c_str(), -1, distributionName.c_str(), -1) == CSTR_EQUAL;
}

BOOL WslDistributionSignatureChanged()
{
    char* current = BuildWslDistributionSignatureAlloc();
    const std::string signature = current != NULL ? current : "";
    if (current != NULL)
        free(current);
    static BOOL haveSignature = FALSE;
    static std::string lastSignature;
    const BOOL changed = haveSignature && signature != lastSignature;
    lastSignature = signature;
    haveSignature = TRUE;
    return changed;
}

BOOL OpenWslDistributionPath(CFilesWindow* panel, HWND parent, const char* utf8Unc)
{
    if (panel == NULL || utf8Unc == NULL || utf8Unc[0] == 0)
        return FALSE;
    std::wstring wide = Utf8ToWide(utf8Unc);
    if (wide.empty())
        return FALSE;
    if (wide.back() != L'\\')
        wide.push_back(L'\\');
    return panel->ChangePathToDiskW(parent != NULL ? parent : panel->HWindow, wide.c_str());
}
