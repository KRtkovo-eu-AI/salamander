// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Preserve every installed TC proxy match in catalog expansion. | Each installed proxy instance needs its own updater row. | | openrouter/openai/gpt-6-luna-pro |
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

inline bool IsTotalCommanderProxyDisplayName(const std::wstring& name)
{
    const std::wstring prefix = L"Total Commander Proxy (";
    if (!StartsWithAsciiIgnoreCase(name, prefix) || name.size() <= prefix.size() + 1 ||
        name.back() != L')')
        return false;
    const std::wstring file = name.substr(prefix.size(), name.size() - prefix.size() - 1);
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
} // namespace SamandarinNative
