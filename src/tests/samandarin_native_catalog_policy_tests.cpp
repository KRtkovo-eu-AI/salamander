// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Keep a trailing executable-directory slash in the extension relative path. | The protected apply tree was staged as xtensions and missed TabuleSprZel. | https://github.com/KRtkovo-eu-AI/salamander/issues/978 | Grok 4.7 |
// | 2026-12-09 | Cover Salamatrix runtime directories and extension folder names. | A runtime update must prefer plugins\extension-runtimes and an extension may keep its installed folder. | | Grok 4.7 |
// | 2026-12-02 | Verify TC proxy names are trimmed before matching and display. | Reproduce the leading space in the diskdir registration from the user's test instance. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Prevent proxy IDs from matching non-proxy catalog rows. | Guard against the duplicate all-plugins proxy regression. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Reject generic wrapper labels without a TC module name. | Prevent a second proxy row from displaying the catalog's generic product name. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Cover proxy IDs exposed as catalog IDs and formatted installed names. | Ensure proxy rows don't fall back to the catalog's sample module. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Verify TC proxy labels are formatted for table display. | Match the original updater's full proxy-name presentation. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Exercise TC proxy matching with host module IDs and wrapped names. | Cover the actual exported-name shape that was reported as not in catalog. | | openrouter/openai/gpt-6-luna-pro |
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
    using SamandarinNative::IsTotalCommanderProxyInstance;
    using SamandarinNative::IsTotalCommanderProxyModuleId;
    using SamandarinNative::IsTotalCommanderPluginModuleDisplayName;
    using SamandarinNative::IsUnresolvedTotalCommanderProxy;
    using SamandarinNative::FormatTotalCommanderProxyDisplayName;
    using SamandarinNative::IsCatalogEntryMatchPolicy;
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

    Check(IsTotalCommanderProxyInstance(L"tcproxy", L"(diskdir.wcx64)"),
          "the exported tcproxy module ID matches its wrapped module display name");
    Check(IsTotalCommanderProxyInstance(L"TCPROXY", L"(diskdir.wcx64)"),
          "the exported TC proxy module ID is matched case-insensitively");
    Check(IsTotalCommanderProxyModuleId(L"x-tc-proxy") &&
              IsTotalCommanderProxyInstance(L"x-tc-proxy", L"(diskdir.wcx64)"),
          "the catalog's TC proxy ID is recognized when the host exports it as the module ID");
    Check(!IsTotalCommanderProxyInstance(L"tcproxy", L"Total Commander Proxy Plugin"),
          "the generic wrapper name alone is not treated as a TC plugin instance");
    Check(IsUnresolvedTotalCommanderProxy(L"tcproxy", L"Total Commander Proxy Plugin"),
          "generic proxy-wrapper registrations can be excluded without a module filename");
    Check(IsTotalCommanderProxyInstance(L"tcproxy", L" (diskdir.wcx64)"),
          "the leading space in the diskdir wrapper label does not hide its TC module name");
    Check(IsTotalCommanderProxyInstance(L"tcproxy", L"Total Commander Proxy (sftpplug.wfx64)"),
          "the sftp proxy's already formatted module name is recognized");
    Check(IsTotalCommanderProxyInstance(L"legacyproxy", L"Total Commander Proxy (archive.wlx64)"),
          "the former C# display-name matcher remains supported");
    Check(FormatTotalCommanderProxyDisplayName(L"tcproxy", L"(diskdir.wcx64)") ==
              L"Total Commander Proxy (diskdir.wcx64)",
          "a bare host-exported module name is formatted with the required TC proxy prefix");
    Check(FormatTotalCommanderProxyDisplayName(L"tcproxy", L"diskdir.wcx64") ==
              L"Total Commander Proxy (diskdir.wcx64)",
          "an unwrapped host module filename is formatted consistently");
    Check(FormatTotalCommanderProxyDisplayName(L"tcproxy", L" (diskdir.wcx64) ") ==
              L"Total Commander Proxy (diskdir.wcx64)",
          "leading and trailing whitespace are removed from the required proxy label");
    Check(FormatTotalCommanderProxyDisplayName(L"x-tc-proxy", L"(diskdir.wcx64)") ==
              L"Total Commander Proxy (diskdir.wcx64)",
          "the catalog proxy ID also formats a bare installed module name");
    Check(FormatTotalCommanderProxyDisplayName(L"tcproxy", L"Total Commander Proxy (sftpplug.wfx64)") ==
              L"Total Commander Proxy (sftpplug.wfx64)",
          "an already formatted TC proxy display name is not prefixed twice");
    Check(FormatTotalCommanderProxyDisplayName(L"unrelated", L"(diskdir.wcx64)") ==
              L"(diskdir.wcx64)",
          "a bare module label from an unrelated host DLL ID is not treated as a proxy");
    Check(FormatTotalCommanderProxyDisplayName(L"unrelated", L"Unrelated plugin") ==
              L"Unrelated plugin",
          "ordinary plugin names are not rewritten as TC proxy entries");
    Check(FormatTotalCommanderProxyDisplayName(L"tcproxy", L"(diskdir.txt)") ==
              L"(diskdir.txt)",
          "unrecognized wrapped-module names are left unchanged");

    Check(IsCatalogEntryMatchPolicy(false, true, PackageKind::Plugin, PackageKind::Plugin,
                                    L"tcproxy", L"(diskdir.wcx64)"),
          "a plugin catalog entry matches an installed tcproxy module with the host-exported name");
    Check(IsCatalogEntryMatchPolicy(false, true, PackageKind::Plugin, PackageKind::Plugin,
                                    L"tcproxy", L" (diskdir.wcx64)"),
          "the proxy catalog row matches the diskdir registration with its leading space");
    Check(!IsCatalogEntryMatchPolicy(false, true, PackageKind::Extension, PackageKind::Plugin,
                                     L"tcproxy", L"(diskdir.wcx64)"),
          "the proxy fallback still rejects a package-kind mismatch");
    Check(!IsCatalogEntryMatchPolicy(true, true, PackageKind::Plugin, PackageKind::Plugin,
                                     L"tcproxy", L"Total Commander Proxy Plugin"),
          "an exact wrapper ID does not turn the generic product name into a module row");
    Check(!IsCatalogEntryMatchPolicy(true, true, PackageKind::Plugin, PackageKind::Plugin,
                                     L"x-tc-proxy", L"Total Commander Proxy Plugin"),
          "the catalog proxy ID also rejects a generic wrapper without a TC module name");
    Check(!IsCatalogEntryMatchPolicy(true, false, PackageKind::Plugin, PackageKind::Plugin,
                                     L"tcproxy", L"Total Commander Proxy (sftpplug.wfx64)"),
          "a concrete TC proxy instance cannot match an unrelated catalog row by ID alone");
    Check(!IsCatalogEntryMatchPolicy(true, false, PackageKind::Plugin, PackageKind::Plugin,
                                     L"tcproxy", L" (diskdir.wcx64)"),
          "the diskdir TC proxy instance cannot match the ordinary catalog row by ID");
    Check(IsCatalogEntryMatchPolicy(true, false, PackageKind::Plugin, PackageKind::Plugin,
                                    L"7zip", L"7-Zip"),
          "ordinary plugin IDs continue to match their own catalog rows");

    struct InstalledTestPackage
    {
        std::wstring Id;
        std::wstring Name;
        PackageKind Kind;
    };
    const std::vector<InstalledTestPackage> installedProxies = {
        {L"tcproxy", L" (diskdir.wcx64)", PackageKind::Plugin},
        {L"tcproxy", L"Total Commander Proxy (sftpplug.wfx64)", PackageKind::Plugin},
        {L"tcproxy", L"Total Commander Proxy Plugin", PackageKind::Plugin},
        {L"7zip", L"7-Zip", PackageKind::Plugin},
    };
    std::vector<std::wstring> proxyRows;
    const std::size_t proxyMatches = ForEachMatchingPackage(
        installedProxies,
        [](const InstalledTestPackage& package)
        {
            return IsCatalogEntryMatchPolicy(false, true, PackageKind::Plugin,
                                             package.Kind, package.Id, package.Name);
        },
        [&](const InstalledTestPackage& package)
        {
            proxyRows.push_back(FormatTotalCommanderProxyDisplayName(package.Id, package.Name));
        });
    Check(proxyMatches == 2 && proxyRows.size() == 2 &&
              proxyRows[0] == L"Total Commander Proxy (diskdir.wcx64)" &&
              proxyRows[1] == L"Total Commander Proxy (sftpplug.wfx64)",
          "each installed TC proxy instance produces a distinct, correctly formatted catalog row");

    const std::vector<InstalledTestPackage> noInstalledProxies = {
        {L"7zip", L"7-Zip", PackageKind::Plugin},
        {L"textviewer", L"Text Viewer", PackageKind::Plugin},
    };
    int catalogOnlyRows = 0;
    const std::size_t noProxyMatches = ForEachMatchingPackage(
        noInstalledProxies,
        [](const InstalledTestPackage& package)
        {
            return IsCatalogEntryMatchPolicy(false, true, PackageKind::Plugin,
                                             package.Kind, package.Id, package.Name);
        },
        [&](const InstalledTestPackage&) { ++catalogOnlyRows; });
    if (noProxyMatches == 0) ++catalogOnlyRows;
    Check(noProxyMatches == 0 && catalogOnlyRows == 1,
          "when no proxy is installed, the catalog emits one uninstalled proxy row");

    using SamandarinNative::IsExtensionRuntimePluginId;
    using SamandarinNative::IsCanonicalExtensionRuntimeInstallDirectory;
    using SamandarinNative::ExtensionRuntimeInstallRank;
    using SamandarinNative::ExtensionInstallNameAccepted;
    using SamandarinNative::IsRecordedUpdateRoot;
    using SamandarinNative::InstallPathRelativeTo;
    using SamandarinNative::SameInstallDirectory;

    Check(IsExtensionRuntimePluginId(L"javascriptruntime") &&
              IsExtensionRuntimePluginId(L"PythonRuntime") &&
              IsExtensionRuntimePluginId(L"luaruntime") &&
              IsExtensionRuntimePluginId(L"phpruntime") &&
              IsExtensionRuntimePluginId(L"powershellruntime"),
          "the five Salamatrix runtimes use the extension-runtimes directory");
    Check(!IsExtensionRuntimePluginId(L"salamatrix") &&
              !IsExtensionRuntimePluginId(L"salamatrixai") &&
              !IsExtensionRuntimePluginId(L"demoplug"),
          "ordinary plugins from the runtime catalog stay in plugins");
    const std::wstring canonical = L"C:\\Program Files\\Open Samandarin\\plugins\\extension-runtimes\\javascriptruntime";
    const std::wstring nested = canonical + L"\\javascriptruntime";
    const std::wstring stray = L"C:\\Program Files\\Open Samandarin\\plugins\\javascriptruntime";
    Check(IsCanonicalExtensionRuntimeInstallDirectory(canonical, L"javascriptruntime"),
          "the canonical runtime directory is recognized");
    Check(!IsCanonicalExtensionRuntimeInstallDirectory(nested, L"javascriptruntime") &&
              !IsCanonicalExtensionRuntimeInstallDirectory(stray, L"javascriptruntime"),
          "a nested or stray runtime directory is not canonical");
    Check(ExtensionRuntimeInstallRank(canonical, L"javascriptruntime") >
              ExtensionRuntimeInstallRank(nested, L"javascriptruntime") &&
          ExtensionRuntimeInstallRank(canonical, L"javascriptruntime") >
              ExtensionRuntimeInstallRank(stray, L"javascriptruntime"),
          "an update prefers the canonical runtime directory over a duplicate");
    Check(ExtensionInstallNameAccepted(L"salamatrixdemos", L"demos", false),
          "the bundled demos package may live in extensions\\demos");
    Check(ExtensionInstallNameAccepted(L"tabulesprzel", L"TabuleSpr\u017del", true),
          "an existing extension folder is valid when it contains extension.json");
    Check(!ExtensionInstallNameAccepted(L"file-lock-inspector", L"other-folder", false),
          "a new extension folder must match its package id");
    Check(IsRecordedUpdateRoot(L"C:\\Users\\ok\\AppData\\Local\\Temp\\OpenSamandarin\\Samandarin\\Updates"),
          "the elevated installer can trust the recorded user update root");
    Check(!IsRecordedUpdateRoot(L"C:\\Users\\ok\\AppData\\Local\\Temp"),
          "an arbitrary directory is not an update root");
    const std::wstring host = L"C:\\Program Files\\vvfv\\";
    const std::wstring extension = L"C:\\Program Files\\vvfv\\extensions\\TabuleSprZel";
    Check(SameInstallDirectory(host, L"C:\\Program Files\\vvfv"),
          "the executable directory matches with or without its trailing slash");
    Check(InstallPathRelativeTo(host, extension) == L"extensions\\TabuleSprZel",
          "a trailing executable-directory slash keeps the extensions folder name");
    Check(InstallPathRelativeTo(L"C:\\", L"C:\\Program Files\\vvfv\\extensions") ==
              L"Program Files\\vvfv\\extensions",
          "a drive root keeps its separator when a relative install path is formed");

    std::printf("Samandarin catalog policy: %d checks, %d failures\n", Checks, Failures);
    return Failures == 0 ? 0 : 1;
}
