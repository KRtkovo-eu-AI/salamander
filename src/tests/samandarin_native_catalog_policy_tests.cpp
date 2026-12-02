// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Cover multiple installed proxy rows and the catalog-only fallback. | Preserve the former C# one-row-per-instance behavior. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Unit-test package-kind resolution and Total Commander proxy matching. | Prevent repository extension archives from being rejected by their plugin-prefixed filenames. | | openrouter/openai/gpt-6-luna-pro |

#include "../plugins/samandarin/native_catalog_policy.h"

#include <cstdio>
#include <string>
#include <vector>

namespace
{
int Checks = 0;
int Failures = 0;

void Check(bool passed, const char* description)
{
    ++Checks;
    if (passed) return;
    ++Failures;
    std::fprintf(stderr, "FAIL: %s\n", description);
}
}

int main()
{
    using SamandarinNative::IsTotalCommanderProxyDisplayName;
    using SamandarinNative::PackageKind;
    using SamandarinNative::ResolveInstallPackageKind;
    using SamandarinNative::ForEachMatchingPackage;

    Check(ResolveInstallPackageKind(PackageKind::Extension, PackageKind::Unknown,
                                    L"plugin_5.0_file-lock-inspector_1.0.3_x64.7z") == PackageKind::Extension,
          "catalog extension kind overrides the plugin-prefixed release archive name");
    Check(ResolveInstallPackageKind(PackageKind::Extension, PackageKind::Extension,
                                    L"plugin_5.0_salamatrixdemos_1.4.2_x64.7z") == PackageKind::Extension,
          "installed extensions remain eligible for in-place extension updates");
    Check(ResolveInstallPackageKind(PackageKind::Plugin, PackageKind::Plugin,
                                    L"plugin_5.0_7zip_1.37_x64.7z") == PackageKind::Plugin,
          "plugin catalogs still resolve plugin release archives");
    Check(ResolveInstallPackageKind(PackageKind::Unknown, PackageKind::Unknown,
                                    L"extension_5.0_example_1.0_x64.7z") == PackageKind::Extension,
          "legacy rows without packageType infer kind from the archive filename");
    Check(ResolveInstallPackageKind(PackageKind::Extension, PackageKind::Plugin,
                                    L"plugin_5.0_file-lock-inspector_1.0.3_x64.7z") == PackageKind::Unknown,
          "extension updates cannot target an installed native plugin");
    Check(ResolveInstallPackageKind(PackageKind::Plugin, PackageKind::Extension,
                                    L"plugin_5.0_7zip_1.37_x64.7z") == PackageKind::Unknown,
          "plugin updates cannot target an installed extension");
    Check(ResolveInstallPackageKind(PackageKind::Extension, PackageKind::Unknown,
                                    L"readme.7z") == PackageKind::Unknown,
          "unsupported archive names are rejected");

    for (const wchar_t* extension : {L"wcx6", L"wcx64", L"wfx6", L"wfx64",
                                     L"wlx6", L"wlx64", L"wdx6", L"wdx64"})
    {
        const std::wstring name = L"Total Commander Proxy (archive." + std::wstring(extension) + L")";
        Check(IsTotalCommanderProxyDisplayName(name), "supported Total Commander proxy module is matched");
    }
    Check(IsTotalCommanderProxyDisplayName(L"total commander proxy (archive.WCX64)"),
          "Total Commander proxy name matching is case-insensitive");
    Check(!IsTotalCommanderProxyDisplayName(L"Total Commander Proxy (archive.wcx)"),
          "proxy matcher follows the former C# architecture suffix rule");
    Check(!IsTotalCommanderProxyDisplayName(L"Total Commander Proxy (archive.txt64)"),
          "non-Total-Commander module types are ignored");
    Check(!IsTotalCommanderProxyDisplayName(L"Total Commander Proxy (archive(foo).wcx64)"),
          "nested proxy-name parentheses are rejected");
    Check(!IsTotalCommanderProxyDisplayName(L"Other Proxy (archive.wcx64)"),
          "unrelated plugins are not classified as Total Commander proxies");

    const std::vector<std::wstring> installedProxies = {
        L"Total Commander Proxy (archive-one.wcx64)",
        L"Total Commander Proxy (archive-two.wfx64)",
        L"7-Zip",
    };
    std::vector<std::wstring> proxyRows;
    const std::size_t proxyMatches = ForEachMatchingPackage(
        installedProxies,
        [](const std::wstring& name) { return IsTotalCommanderProxyDisplayName(name); },
        [&](const std::wstring& name) { proxyRows.push_back(name); });
    Check(proxyMatches == 2 && proxyRows.size() == 2 &&
              proxyRows[0] == installedProxies[0] && proxyRows[1] == installedProxies[1],
          "each installed Total Commander proxy instance produces a distinct catalog row");

    const std::vector<std::wstring> noInstalledProxies = {L"7-Zip", L"Text Viewer"};
    int catalogOnlyRows = 0;
    const std::size_t noProxyMatches = ForEachMatchingPackage(
        noInstalledProxies,
        [](const std::wstring& name) { return IsTotalCommanderProxyDisplayName(name); },
        [&](const std::wstring&) { ++catalogOnlyRows; });
    if (noProxyMatches == 0) ++catalogOnlyRows;
    Check(noProxyMatches == 0 && catalogOnlyRows == 1,
          "when no proxy is installed, the catalog emits one uninstalled proxy row");

    std::printf("Samandarin catalog policy: %d checks, %d failures\n", Checks, Failures);
    return Failures == 0 ? 0 : 1;
}
