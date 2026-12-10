// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Keep a trailing separator from shifting an install-relative path. | The executable directory ends with a slash, so extensions was staged as xtensions. | https://github.com/KRtkovo-eu-AI/salamander/issues/978 | Grok 4.7 |
// | 2026-12-02 | Trim whitespace around TC proxy registration labels. | The diskdir test registration stores a leading space before its wrapped module name. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Scope proxy matching to proxy catalog entries only. | Prevent TC module IDs from rewriting unrelated plugin rows. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Require a concrete TC module name before matching proxy instances. | Avoid emitting the generic wrapper as an installed module row. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Normalize proxy catalog rows from the installed module name. | Catalog labels can describe another TC module and must not replace the installed plugin identity. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Format wrapped TC proxy names like the original updater. | Keep the module filename inside the required Total Commander Proxy label. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Match TC proxy entries by host module ID or wrapper name. | Salamander can export a wrapped module label while registering tcproxy.spl. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Preserve every installed TC proxy match in catalog expansion. | Each installed proxy instance needs its own updater row. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-09 | Choose the canonical Salamatrix runtime directory and accept extension folder names. | Runtime packages belong under plugins\extension-runtimes, and an extension update can keep its existing folder. | | Grok 4.7 |
// | 2026-12-02 | Match package type from catalog metadata and port proxy-name matching. | Official extension archives use plugin-prefixed filenames, and proxy rows must mirror the former C# matcher. | | openrouter/openai/gpt-6-luna-pro |
#pragma once

#include <cstddef>
#include <initializer_list>
#include <string>

namespace SamandarinNative
{
enum class PackageKind
{
    Unknown,
    Plugin,
    Extension,
};

inline wchar_t LowerAsciiCharacter(wchar_t character)
{
    return character >= L'A' && character <= L'Z'
               ? static_cast<wchar_t>(character - L'A' + L'a')
               : character;
}

inline bool StartsWithAsciiIgnoreCase(const std::wstring& value, const std::wstring& prefix)
{
    if (value.size() < prefix.size()) return false;
    for (std::size_t index = 0; index < prefix.size(); ++index)
    {
        if (LowerAsciiCharacter(value[index]) != LowerAsciiCharacter(prefix[index])) return false;
    }
    return true;
}

inline bool EqualsAsciiIgnoreCase(const std::wstring& value, const std::wstring& expected)
{
    return value.size() == expected.size() && StartsWithAsciiIgnoreCase(value, expected);
}

inline PackageKind PackageKindFromArchiveName(const std::wstring& fileName)
{
    if (StartsWithAsciiIgnoreCase(fileName, L"plugin")) return PackageKind::Plugin;
    if (StartsWithAsciiIgnoreCase(fileName, L"extension")) return PackageKind::Extension;
    return PackageKind::Unknown;
}

inline PackageKind ResolveInstallPackageKind(PackageKind catalogKind,
                                             PackageKind installedKind,
                                             const std::wstring& fileName)
{
    const PackageKind archiveKind = PackageKindFromArchiveName(fileName);
    if (archiveKind == PackageKind::Unknown) return PackageKind::Unknown;
    const PackageKind resolvedKind = catalogKind == PackageKind::Unknown ? archiveKind : catalogKind;
    if (resolvedKind != PackageKind::Plugin && resolvedKind != PackageKind::Extension)
        return PackageKind::Unknown;
    if (installedKind != PackageKind::Unknown && installedKind != resolvedKind)
        return PackageKind::Unknown;
    return resolvedKind;
}

inline bool IsTotalCommanderPluginModuleName(const std::wstring& file)
{
    if (file.empty() || file.find_first_of(L"()") != std::wstring::npos) return false;
    const size_t dot = file.find_last_of(L'.');
    if (dot == std::wstring::npos || dot == 0 || dot + 1 >= file.size()) return false;
    std::wstring extension = file.substr(dot + 1);
    for (wchar_t& character : extension) character = LowerAsciiCharacter(character);
    for (const wchar_t* base : {L"wcx", L"wfx", L"wlx", L"wdx"})
    {
        if (extension == std::wstring(base) + L"6" || extension == std::wstring(base) + L"64")
            return true;
    }
    return false;
}

inline bool IsAsciiWhitespace(wchar_t character)
{
    return character == L' ' || character == L'\t' || character == L'\r' ||
           character == L'\n' || character == L'\v' || character == L'\f';
}

inline std::wstring TrimAsciiWhitespace(const std::wstring& value)
{
    size_t begin = 0;
    size_t end = value.size();
    while (begin < end && IsAsciiWhitespace(value[begin])) ++begin;
    while (end > begin && IsAsciiWhitespace(value[end - 1])) --end;
    return value.substr(begin, end - begin);
}

inline bool IsTotalCommanderProxyDisplayName(const std::wstring& name)
{
    const std::wstring normalizedName = TrimAsciiWhitespace(name);
    const std::wstring prefix = L"Total Commander Proxy (";
    if (!StartsWithAsciiIgnoreCase(normalizedName, prefix) ||
        normalizedName.size() <= prefix.size() + 1 || normalizedName.back() != L')')
        return false;
    const std::wstring file = normalizedName.substr(prefix.size(), normalizedName.size() - prefix.size() - 1);
    return IsTotalCommanderPluginModuleName(file);
}

inline bool IsTotalCommanderPluginModuleDisplayName(const std::wstring& displayName)
{
    std::wstring moduleName = TrimAsciiWhitespace(displayName);
    if (moduleName.size() >= 2 && moduleName.front() == L'(' && moduleName.back() == L')')
        moduleName = moduleName.substr(1, moduleName.size() - 2);
    return IsTotalCommanderPluginModuleName(moduleName);
}

inline bool IsTotalCommanderProxyModuleId(const std::wstring& moduleId)
{
    return EqualsAsciiIgnoreCase(moduleId, L"tcproxy") ||
           EqualsAsciiIgnoreCase(moduleId, L"x-tc-proxy");
}

inline bool IsTotalCommanderProxyInstance(const std::wstring& moduleId,
                                          const std::wstring& displayName)
{
    const std::wstring normalizedName = TrimAsciiWhitespace(displayName);
    return IsTotalCommanderProxyDisplayName(normalizedName) ||
           (IsTotalCommanderProxyModuleId(moduleId) &&
            IsTotalCommanderPluginModuleDisplayName(normalizedName));
}

inline bool IsUnresolvedTotalCommanderProxy(const std::wstring& moduleId,
                                            const std::wstring& displayName)
{
    if (IsTotalCommanderProxyInstance(moduleId, displayName)) return false;
    const std::wstring normalizedName = TrimAsciiWhitespace(displayName);
    return IsTotalCommanderProxyModuleId(moduleId) ||
           StartsWithAsciiIgnoreCase(normalizedName, L"Total Commander Proxy");
}

inline std::wstring FormatTotalCommanderProxyDisplayName(const std::wstring& moduleId,
                                                         const std::wstring& displayName)
{
    const std::wstring normalizedName = TrimAsciiWhitespace(displayName);
    if (IsTotalCommanderProxyDisplayName(normalizedName)) return normalizedName;
    if (!IsTotalCommanderProxyInstance(moduleId, normalizedName)) return displayName;

    std::wstring moduleName = normalizedName;
    if (moduleName.size() >= 2 && moduleName.front() == L'(' && moduleName.back() == L')')
        moduleName = moduleName.substr(1, moduleName.size() - 2);
    if (!IsTotalCommanderPluginModuleName(moduleName)) return displayName;
    return L"Total Commander Proxy (" + moduleName + L")";
}

inline bool IsCatalogEntryMatchPolicy(bool idsMatch, bool isProxyCatalogEntry,
                                      PackageKind catalogKind, PackageKind installedKind,
                                      const std::wstring& installedId,
                                      const std::wstring& installedName)
{
    if (catalogKind != PackageKind::Unknown && installedKind != PackageKind::Unknown &&
        catalogKind != installedKind)
        return false;
    if (isProxyCatalogEntry)
        return IsTotalCommanderProxyInstance(installedId, installedName);
    if (IsTotalCommanderProxyInstance(installedId, installedName) ||
        IsUnresolvedTotalCommanderProxy(installedId, installedName))
        return false;
    return idsMatch;
}

template <typename Range, typename Predicate, typename Callback>
std::size_t ForEachMatchingPackage(const Range& packages, const Predicate& predicate,
                                   const Callback& callback)
{
    std::size_t matches = 0;
    for (const auto& package : packages)
    {
        if (!predicate(package)) continue;
        callback(package);
        ++matches;
    }
    return matches;
}

inline bool EndsWithAsciiIgnoreCase(const std::wstring& value, const std::wstring& suffix)
{
    return value.size() >= suffix.size() &&
           EqualsAsciiIgnoreCase(value.substr(value.size() - suffix.size()), suffix);
}

inline std::wstring NormalizeInstallPath(std::wstring path)
{
    for (wchar_t& character : path)
    {
        if (character == L'/') character = L'\\';
    }
    while (path.size() > 1 && path.back() == L'\\') path.pop_back();
    return path;
}

// Drop a trailing separator without turning C:\ into C:. GetExecutableDirectory
// keeps the final slash, and skipping one extra character renamed extensions.
inline std::wstring TrimInstallDirectory(std::wstring path)
{
    for (wchar_t& character : path)
    {
        if (character == L'/') character = L'\\';
    }
    while (path.size() > 3 && path.back() == L'\\') path.pop_back();
    return path;
}

inline bool SameInstallDirectory(const std::wstring& left, const std::wstring& right)
{
    return EqualsAsciiIgnoreCase(TrimInstallDirectory(left), TrimInstallDirectory(right));
}

inline std::wstring InstallPathRelativeTo(const std::wstring& root, const std::wstring& path)
{
    const std::wstring fullRoot = TrimInstallDirectory(root);
    const std::wstring fullPath = TrimInstallDirectory(path);
    if (fullRoot.empty() || fullPath.size() <= fullRoot.size()) return std::wstring();
    const size_t split = fullRoot.back() == L'\\' ? fullRoot.size() : fullRoot.size() + 1;
    if (fullPath.size() <= split || fullPath[split - 1] != L'\\' ||
        !EqualsAsciiIgnoreCase(fullPath.substr(0, fullRoot.size()), fullRoot))
        return std::wstring();
    return fullPath.substr(split);
}

// These five modules ship in plugins\extension-runtimes. salamatrix, salamatrixai,
// and demoplug are listed in the same catalog but install as ordinary plugins.
inline bool IsExtensionRuntimePluginId(const std::wstring& id)
{
    return EqualsAsciiIgnoreCase(id, L"javascriptruntime") ||
           EqualsAsciiIgnoreCase(id, L"luaruntime") ||
           EqualsAsciiIgnoreCase(id, L"phpruntime") ||
           EqualsAsciiIgnoreCase(id, L"powershellruntime") ||
           EqualsAsciiIgnoreCase(id, L"pythonruntime");
}

inline bool IsCanonicalExtensionRuntimeInstallDirectory(const std::wstring& installDirectory,
                                                        const std::wstring& id)
{
    if (!IsExtensionRuntimePluginId(id) || id.empty()) return false;
    const std::wstring path = NormalizeInstallPath(installDirectory);
    return EndsWithAsciiIgnoreCase(path, L"\\plugins\\extension-runtimes\\" + id);
}

// Higher rank is the directory an update must replace. A nested or stray copy
// stays below the canonical plugins\extension-runtimes\<id> directory.
inline int ExtensionRuntimeInstallRank(const std::wstring& installDirectory, const std::wstring& id)
{
    if (!IsExtensionRuntimePluginId(id)) return 0;
    if (IsCanonicalExtensionRuntimeInstallDirectory(installDirectory, id)) return 3;
    const std::wstring path = NormalizeInstallPath(installDirectory);
    if (EndsWithAsciiIgnoreCase(path, L"\\extension-runtimes\\" + id)) return 2;
    return 0;
}

// An existing extension directory is valid when its name matches the catalog
// id, it is the bundled demos folder, or it already contains extension.json.
inline bool ExtensionInstallNameAccepted(const std::wstring& id, const std::wstring& targetName,
                                         bool hasManifest)
{
    if (EqualsAsciiIgnoreCase(id, L"salamatrixdemos") && EqualsAsciiIgnoreCase(targetName, L"demos"))
        return true;
    if (hasManifest) return true;
    return EqualsAsciiIgnoreCase(id, targetName);
}

inline bool IsRecordedUpdateRoot(const std::wstring& path)
{
    return EndsWithAsciiIgnoreCase(NormalizeInstallPath(path),
                                   L"\\OpenSamandarin\\Samandarin\\Updates");
}
} // namespace SamandarinNative
