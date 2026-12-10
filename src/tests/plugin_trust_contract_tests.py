# SPDX-FileCopyrightText: 2026 Open Salamander Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-10 | Check install roots and cancellation routing. | Keep packages under the kind-specific directory and stop a refused in-process install. | https://github.com/KRtkovo-eu-AI/salamander/pull/980 | GPT-6.2 Sol |
# | 2026-12-10 | Require a trimmed broker target and a case-safe post-exit path. | Program Files updates were staged correctly and then never copied. | https://github.com/KRtkovo-eu-AI/salamander/issues/978 | Grok 4.7 |

from pathlib import Path
import json
import re


ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "src"
INSTALLER = SRC / "plugins" / "samandarin" / "native_installer.cpp"
PATHOPS = SRC / "pathops.cpp"
AUTHENTICODE = SRC / "plugins" / "samandarin" / "native_install_security.cpp"
CATALOG = SRC / "plugins" / "samandarin" / "native_catalog.cpp"
NATIVE_UI = SRC / "plugins" / "samandarin" / "native_ui.cpp"
RECEIPTS = INSTALLER
INNO = ROOT / "doc" / "runbook-setup" / "inno_setup_salamander_x64.iss"
STRINGS = SRC / "plugins" / "samandarin" / "lang" / "lang.rc2"
RH2 = SRC / "plugins" / "samandarin" / "samandarin.rh2"
DIALOGS5 = SRC / "dialogs5.cpp"
PLUGINSECURITY = SRC / "pluginsecurity.cpp"
LANG_RC = SRC / "lang" / "lang.rc"
CAPABILITIES = ROOT / "doc" / "runbook-setup" / "plugin-capabilities.json"
RECEIPTS_DEFAULT = ROOT / "doc" / "runbook-setup" / "plugin-receipts.json"
CATALOG_UPDATER = ROOT / "tools" / "catalogs" / "update_stable_plugin_catalog.py"
STABLE_CATALOG = ROOT / "doc" / "catalogs-base" / "plugins-stable.json"
SECURITY_MD = ROOT / "SECURITY.md"
NETWORK_MD = ROOT / "doc" / "network-and-privacy.md"
CATALOG_README = ROOT / "doc" / "catalogs-base" / "README.md"
ISSUE_TEMPLATE = ROOT / ".github" / "ISSUE_TEMPLATE" / "05-plugin_catalog_entry.yml"


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def main() -> int:
    installer = read(INSTALLER)
    pathops = read(PATHOPS)
    authenticode = read(AUTHENTICODE)
    receipts = read(RECEIPTS)
    catalog = read(CATALOG)
    native_ui = read(NATIVE_UI)
    inno = read(INNO)
    strings = read(STRINGS)
    rh2 = read(RH2)
    dialogs5 = read(DIALOGS5)
    pluginsecurity = read(PLUGINSECURITY)
    lang_rc = read(LANG_RC)
    updater = read(CATALOG_UPDATER)
    catalog_readme = read(CATALOG_README)
    issue_template = read(ISSUE_TEMPLATE)

    require(
        "IsHexSha256(row.PackageSha256)" in catalog,
        "CanInstall does not require a catalog SHA-256 digest",
    )
    require(
        "IsTrustedInstallCatalogUrl(row.CatalogSourceUrl)" in catalog
        and 'https://github.com/KRtkovo-eu-AI/salamander-plugins/releases/download/' in catalog,
        "CanInstall does not require a trusted catalog and official GitHub package URL",
    )
    require(
        "ComputeSha256(archive, &actualHash, error)" in installer
        and "IDS_PLUGIN_INSTALL_HASH_MISMATCH" in installer,
        "Downloaded archives are not hashed against the catalog digest",
    )
    require(
        "VerifyExtractedPackage(extractedRoot" in installer,
        "Official install does not Authenticode-verify extracted binaries",
    )
    require(
        "WinVerifyTrust" in authenticode and "kExpectedPublishers" in authenticode,
        "Authenticode verifier does not call WinVerifyTrust with a publisher allow-list",
    )
    require(
        "WTD_STATEACTION_VERIFY" in authenticode or "dwStateAction = 1" in authenticode,
        "WinVerifyTrust is not used in verify state",
    )
    require(
        'kReceiptFileName = L"plugin-receipts.json"' in receipts
        and "CombinePath(GetExecutableDirectory(), kReceiptFileName)" in receipts,
        "Install receipts are not stored next to salamand.exe",
    )
    require(
        "LocalAppData" not in receipts and "configstorage.ini" not in receipts,
        "Receipts must not use LocalAppData or configstorage.ini",
    )
    require(
        "plugin-receipts.json" in inno
        and "onlyifdoesntexist" in inno
        and "users-modify" in inno,
        "Inno Setup does not ship plugin-receipts.json with users-modify and onlyifdoesntexist",
    )
    require(
        "plugin-capabilities.json" in inno,
        "Inno Setup does not ship plugin-capabilities.json",
    )
    require(
        "bundled-plugin-metadata.json" in inno
        and "{#PayloadDir}\\bundled-plugin-metadata.json" in inno,
        "Inno Setup does not ship bundled plugin metadata from the payload",
    )
    require(
        "DeleteFile(ExpandConstant('{app}\\plugin-receipts.json'))" in inno,
        "Uninstall does not delete plugin-receipts.json with user configuration",
    )
    require(
        "IDS_PLUGIN_INSTALL_MISSING_HASH, " in strings
        and "IDS_PLUGIN_INSTALL_HASH_MISMATCH, " in strings
        and "IDS_PLUGIN_INSTALL_UNSIGNED, " in strings
        and "IDS_PLUGIN_INSTALL_UNEXPECTED_PUBLISHER, " in strings,
        "Localized fail-closed install errors are missing",
    )
    require(
        "IDS_PLUGIN_INSTALL_MISSING_HASH" in installer
        and "#define IDS_PLUGIN_INSTALL_MISSING_HASH 125" in rh2,
        "Native updater does not use the localized missing-hash install error",
    )
    require(
        'CATALOG_SCHEMA_VERSION = 6' in updater,
        "Catalog updater is not on schema version 6",
    )
    require(
        "packageSha256" in updater and "apply_package_trust_fields" in updater,
        "Catalog updater does not preserve packageSha256",
    )
    stable = json.loads(read(STABLE_CATALOG))
    require(stable.get("schemaVersion") == 6, "plugins-stable.json is not schema 6")
    require(
        all("security" in plugin for plugin in stable.get("plugins", [])),
        "Stable catalog entries are missing security metadata",
    )
    require(
        not any(
            plugin.get("packageSha256")
            and not re.fullmatch(r"[0-9a-f]{64}", str(plugin["packageSha256"]))
            for plugin in stable.get("plugins", [])
        ),
        "Stable catalog contains a malformed packageSha256 value",
    )
    capabilities = json.loads(read(CAPABILITIES))
    require(capabilities.get("schemaVersion") == 1, "plugin-capabilities.json schema is not 1")
    require(isinstance(capabilities.get("packages"), list), "plugin-capabilities.json has no packages")
    receipts_default = json.loads(read(RECEIPTS_DEFAULT))
    require(receipts_default.get("schemaVersion") == 1, "plugin-receipts.json schema is not 1")
    require(receipts_default.get("receipts") == [], "Default receipts file is not empty")
    require(
        "IDC_PLUGINSECURITY" in lang_rc and "Security:" in lang_rc,
        "Plugin Manager is missing the Security block",
    )
    require(
        "PluginSecurityFormatForPlugin" in dialogs5
        and '#include "pluginsecurity.h"' in dialogs5,
        "Plugin Manager does not fill the Security block",
    )
    require(
        'IDC_PLUGINSECURITY,"Static",SS_LEFT | SS_NOPREFIX | WS_GROUP,51,223,273,72' in lang_rc,
        "Plugin Manager Security block is too short for wrapped SHA-256 values",
    )
    require(
        "WinVerifyTrust" in pluginsecurity
        and "plugin-receipts.json" in pluginsecurity
        and "bundled-plugin-metadata.json" in pluginsecurity,
        "Native Plugin Manager does not read receipts or verify the on-disk signer",
    )
    require(
        "IsHigherRisk" in catalog and "IDS_PLUGIN_SECURITY_CAPABILITIES_CONFIRM" in native_ui,
        "Plugin Updates does not warn before higher-risk installs",
    )
    require(
        "https://samandarin.krtkovo.eu/catalogs/plugins-stable.json" in catalog
        and "https://samandarin.krtkovo.eu/catalogs/extensions-stable.json" in catalog
        and "https://samandarin.krtkovo.eu/catalogs/plugins-unofficial.json" in catalog
        and "https://samandarin.krtkovo.eu/catalogs/extension-runtimes.json" in catalog
        and "https://samandarin.net/catalogs/plugins-stable.json" in catalog,
        "Plugin Updates catalog defaults are not the live krtkovo.eu catalogs",
    )
    require(
        "IDS_PLUGIN_SECURITY_UNVERIFIED" in native_ui and "Not cryptographically verified" in strings,
        "Unofficial or unverified packages are not labeled in Plugin Updates",
    )
    require(SECURITY_MD.is_file(), "SECURITY.md is missing")
    require(NETWORK_MD.is_file(), "doc/network-and-privacy.md is missing")
    require(
        "packageSha256" in catalog_readme and "Schema version 6" in catalog_readme,
        "Catalog README does not describe schema 6 / packageSha256",
    )
    require(
        "package-sha256" in issue_template and "network-access" in issue_template,
        "Catalog issue template does not request SHA-256 and security fields",
    )
    require(
        "github.com" in catalog
        and "/KRtkovo-eu-AI/salamander-plugins/releases/download/" in catalog,
        "Official auto-install URL allow-list changed unexpectedly",
    )
    require(
        "TrimInstallDirectory(GetExecutableDirectory())" in installer
        and "HexEncode(metadataUtf8)" in installer
        and "TrimBrokerDirectory" in pathops,
        "Protected package installation does not trim the broker directory or keep the post-exit path case-safe",
    )
    stage = installer[installer.index("bool StageAndSchedulePackage("):]
    require(
        'kind == PackageKind::Extension ? L"extensions"' in stage
        and r'runtime ? L"plugins\\extension-runtimes" : L"plugins"' in stage
        and "const bool useRecordedTarget = !runtime" in stage
        and "runtime ? CombinePath(packageRoot, row.Id.empty() ? GetFileName(contentRoot) : row.Id)" in stage,
        "An extension, runtime or ordinary plugin does not use its canonical package root",
    )
    target_check = stage.index("if (target.empty() || !IsPathInside(target, packageRoot)")
    require(
        target_check < stage.index("if (!CreateInstallMetadata("),
        "The target must be inside its package root before staging the install",
    )
    install_now = installer[installer.index("InstallNowResult TryFinishInstallNow("):
                            installer.index("bool ParseInstallArguments(")]
    require(
        install_now.index("CopyPackageTreeDetailed(contentRoot, target, &copyError)")
        < install_now.index("CopyDirectoryTreeElevated(owner, applyRoot.c_str(), hostDirectory.c_str())"),
        "The package must try the ordinary install before requesting an elevated apply",
    )
    cancelled = install_now[install_now.index("if (elevated == ERROR_CANCELLED)"):
                            install_now.rindex("return InstallNowResult::NeedsPostExit;")]
    require(
        "return InstallNowResult::Failed;" in cancelled,
        "Refusing an in-process install must stop instead of scheduling a post-exit helper",
    )
    require(
        "SalReplaceFileElevated" in pathops,
        "A protected configuration file has no single-consent broker replacement",
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
