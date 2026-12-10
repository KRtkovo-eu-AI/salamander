# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-10 | Cover the Welcome config.reg export. | File storage in Program Files must replace the file once and stay quiet when consent is dismissed. | | Grok 4.7 |
# | 2026-12-09 | Keep Sync name visible for generated Open Samandarin names. | A platform suffix such as (x64) must not hide the button for version 0.16. | | Grok 4.7 |
# | 2026-12-08 | Require profile ids to be rebuilt from allow-listed characters. | Keep catalog bytes from flowing back into profile paths. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | Grok 4.7 |
# | 2026-12-08 | Cover profile-aware window title labels. | Hide only a sole Default profile while keeping multiple and custom profiles distinguishable. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-08 | Check canonical version labels and compact target spacing. | Catch casing, separator and historical-label regressions in the configuration dialog. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-08 | Cover profile-targeted Manage Configurations imports. | Prevent menu imports from bypassing the selected profile or restarting into the wrong target. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-07 | Guard Welcome profile selection and profile-path validation. | Cover the migration Welcome path and the CodeQL path-injection fixes. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
"""Source-contract regression checks for profile-aware configuration selection."""

from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]


def read(relative_path: str) -> str:
    return (ROOT / relative_path).read_text(encoding="utf-8")


def region(source: str, start: str, end: str) -> str:
    start_index = source.index(start)
    end_index = source.index(end, start_index + len(start))
    return source[start_index:end_index]


def main() -> None:
    catalog = read("src/profilecatalog.cpp")
    resolver = region(
        catalog,
        "BOOL CProfileCatalog::ResolveStartupProfile",
        "BOOL CopyProfileFileHandle",
    )
    assert "needsSelection = !options.ShowWelcome;" in resolver
    assert "needsSelection = AskAtStartup && !options.ShowWelcome;" in resolver

    profile_character = region(
        catalog,
        "BOOL AppendProfileDirectoryCharacter",
        "std::wstring ProfileIdToString",
    )
    assert "ProfileDirectoryCharacter(value)" in profile_character
    assert "character < 0x20" in profile_character

    profile_id = region(
        catalog,
        "std::wstring ProfileIdToString",
        "BOOL IsSafeProfileDirectoryComponent(const std::wstring& component)",
    )
    assert "AppendProfileDirectoryCharacter(text, formatted[i])" in profile_id
    assert "IsSafeProfileDirectoryComponent(text)" in profile_id
    assert "return std::wstring(formatted)" not in profile_id
    assert "return std::wstring(text)" not in profile_id

    safe_component = region(
        catalog,
        "BOOL IsSafeProfileDirectoryComponent",
        "BOOL IsZeroGuid",
    )
    assert "component.size() != 38" in safe_component
    assert "component[i] != L'-'" in safe_component

    profile_path = region(
        catalog,
        "BOOL CProfileCatalog::GetProfileDirectoryPath",
        "BOOL CProfileCatalog::GetProfileFilePath",
    )
    assert "ProfileDirectoryCharacter(raw[i])" in profile_path
    assert "character < 0x20" in profile_path
    assert "component.push_back(character)" in profile_path
    assert "IsSafeProfileDirectoryComponent(component)" in profile_path
    assert "JoinPath(RootPath, component.c_str())" in profile_path
    assert "JoinPath(RootPath, raw.c_str())" not in profile_path

    profile_read = region(
        catalog,
        "BOOL CProfileCatalog::OpenProfileConfigurationForReading",
        "BOOL CProfileCatalog::OpenActiveProfileConfigurationForReading",
    )
    assert "FILE_FLAG_OPEN_REPARSE_POINT" in profile_read
    assert "FILE_ATTRIBUTE_REPARSE_POINT" in profile_read

    profile_lock = region(
        catalog,
        "BOOL CProfileCatalog::AcquireProfileLock",
        "BOOL CProfileCatalog::AcquireActiveProfileLock",
    )
    assert "FILE_FLAG_OPEN_REPARSE_POINT" in profile_lock
    assert "FILE_ATTRIBUTE_REPARSE_POINT" in profile_lock

    profile_delete = region(
        catalog,
        "BOOL CProfileCatalog::DeleteProfile",
        "BOOL CProfileCatalog::AcquireActiveProfileLock",
    )
    assert "GetProfileDirectoryPath(id, directory)" in profile_delete
    assert "FILE_FLAG_OPEN_REPARSE_POINT" in profile_delete
    assert "FILE_ATTRIBUTE_REPARSE_POINT" in profile_delete

    startup = read("src/salamdr1.cpp")
    picker_flow = region(startup, "PROFILE_SELECTION:", "if (RunningInCompatibilityMode())")
    assert "ForceWelcomeDialog = FALSE" not in picker_flow

    startup_choice = region(
        startup,
        "FindLatestConfiguration() shows the Welcome import dialog",
        "// pokud jeste neexistuje novy klic konfigurace",
    )
    assert "namedProfileSelectedAfterConfigurationChoice" in startup_choice
    assert "ProfileCatalog.GetActiveProfileFilePath(activeProfilePath)" in startup_choice
    assert "LoadStartupSettingsFromWideProfile(configKey" in startup_choice

    portable_probe = region(
        startup,
        "static char portableConfigPath[SAL_MAX_PATH];",
        "BOOL currentRegistryConfigExistsAtStartup",
    )
    assert "!restrictedFileStorageImported" in portable_probe
    assert "GetFileAttributes(portableConfigPath) != INVALID_FILE_ATTRIBUTES" in portable_probe

    main_window_titles = read("src/mainwnd1.cpp")
    title_profile = region(
        main_window_titles,
        "static BOOL GetProfileNameForWindowTitle(std::wstring& profileName)",
        "void CMainWindow::SetWindowTitle(const char* text)",
    )
    assert "profileCount > 1 ||" in title_profile
    assert 'profileCount == 1 && CompareStringOrdinal(profileName.c_str(), -1, L"Default", -1, TRUE) != CSTR_EQUAL' in title_profile
    assert main_window_titles.count("if (GetProfileNameForWindowTitle(profileName))") == 2

    main_window = read("src/mainwnd2.cpp")
    version_normalizer = region(
        main_window,
        "void MCDNormalizeConfigurationVersion(char* version)",
        "static BOOL MCDRestartSalamanderAfterWelcome(",
    )
    assert '_strnicmp(candidate, "Samandarin", brandLength)' in version_normalizer
    assert "if (brand == NULL)" in version_normalizer
    assert "*p = '-';" in version_normalizer
    assert 'memcpy(brand, "samandarin", brandLength);' in version_normalizer

    file_version_flow = region(
        main_window,
        "BOOL MCDReadFileConfigurationInfo(",
        "static BOOL MCDSetValueInSubkey(",
    )
    assert file_version_flow.count("MCDNormalizeConfigurationVersion(cfg.Version)") == 2

    welcome_flow = region(
        main_window,
        "BOOL FindLatestConfiguration(",
        "// deletes keys according to the array returned by FindLatestConfiguration",
    )
    assert "dlg.ProfileSelectionEnabled = forceWelcomeDialog || ProfileCatalog.GetProfileCount() > 0;" in welcome_flow
    assert welcome_flow.count("MCDNormalizeConfigurationVersion(cfg.Version)") == 2
    switch_profile = welcome_flow.index("ProfileCatalog.SwitchActiveProfileForStartup(dlg.SelectedProfileId")
    apply_selection = welcome_flow.index("MCDApplyConfigurationSelection(NULL, dlg, TRUE")
    assert switch_profile < apply_selection

    apply_flow = region(
        main_window,
        "BOOL MCDApplyConfigurationSelection(",
        "BOOL MCDMigrateProfileConfiguration(",
    )
    assert "dlg.SelectedProfileId" in apply_flow
    assert "ProfileCatalog.GetProfileFilePath(dlg.SelectedProfileId, profilePath)" in apply_flow
    assert "ProfileCatalog.MarkProfileInitialized(dlg.SelectedProfileId)" in apply_flow
    assert "ExportRegistryToWideFile(targetReg, profilePath.c_str(), clearKeyName)" in apply_flow
    assert "ExportRegistryFile(parent, targetReg, dlg.RegFilePath, clearKeyName, &exportError)" in apply_flow
    assert "exportError != ERROR_CANCELLED" in apply_flow

    dialogs = read("src/dialogs2.cpp")
    target_layout = region(
        dialogs,
        "void CManageConfigsDialog::UpdateTargetControls()",
        "void CManageConfigsDialog::UpdateDeleteButtonState()",
    )
    assert "GetClientRect(HWindow, &clientRect)" in target_layout
    assert "dialogSize.bottom + nonClientHeight" in target_layout
    assert "const BOOL showProfileSelector = ProfileSelectionEnabled;" in target_layout
    assert "targetHeight = 64;" in target_layout
    assert "storageY = 281;" in target_layout
    assert "buttonY = 319;" in target_layout
    assert "dialogHeight = 338;" in target_layout

    target_lookup = region(
        dialogs,
        "BOOL CManageConfigsDialog::GetSelectedProfileTarget(GUID& id) const",
        "void CManageConfigsDialog::PopulateProfileTargets()",
    )
    assert "if (!ProfileSelectionEnabled)" in target_lookup
    assert "!ManageMode" not in target_lookup
    target_population = region(
        dialogs,
        "void CManageConfigsDialog::PopulateProfileTargets()",
        "void CManageConfigsDialog::UpdateTargetControls()",
    )
    assert "if (!ProfileSelectionEnabled)" in target_population
    assert "ManageMode" not in target_population
    validation = region(
        dialogs,
        "void CManageConfigsDialog::Validate(CTransferInfo& ti)",
        "static void DrawCheckbox(",
    )
    assert "if (ProfileSelectionEnabled)" in validation
    assert "!ManageMode" not in validation

    main_window3 = read("src/mainwnd3.cpp")
    manage_import = region(main_window3, "case CM_IMPORTCONFIG:", "case CM_MANAGEPROFILES:")
    assert "dlg.ProfileSelectionEnabled = ProfileCatalog.GetProfileCount() > 0;" in manage_import
    assert manage_import.count("MCDNormalizeConfigurationVersion(cfg.Version)") == 2
    assert "cfg.IsGeneratedName = MCDIsGeneratedConfigDisplayName(" in manage_import

    generated_name = region(
        dialogs,
        "static BOOL MCDLooksLikeGeneratedConfigName(",
        "void CManageConfigsDialog::UpdateSyncNameButton()",
    )
    assert "MCDStripGeneratedPlatformSuffix(name)" in generated_name
    assert 'const char openSamandarinPrefix[] = "Open Samandarin ";' in generated_name
    assert "MCDVersionContainsWholeToken(version, name + openSamandarinPrefixLength)" in generated_name
    assert "StrIStr(version, name + 16)" not in generated_name
    platform_strip = region(
        dialogs,
        "static void MCDStripGeneratedPlatformSuffix(",
        "static BOOL MCDVersionContainsWholeToken(",
    )
    assert '" (x64)"' in platform_strip
    assert '" (x86)"' in platform_strip
    assert "AcquireProfileLock(dlg.SelectedProfileId, targetProfileLock, lockError)" in manage_import
    assert "!ProfileCatalog.FindProfileById(dlg.SelectedProfileId, selectedProfile)" in manage_import
    assert '"-profile-id %s"' in manage_import
    assert "se.lpParameters = profileArguments;" in manage_import
    bootstrap_flow = region(manage_import, "BOOL bootstrapSaved = TRUE;", "if (!bootstrapSaved")
    assert "if (!selectedNamedProfileTarget)" in bootstrap_flow
    assert "SaveStorageTypeBootstrap" in bootstrap_flow
    restart_flow = region(manage_import, "char profileArguments[64];", "// Zavrit aplikaci bez ulozeni konfigurace")
    assert restart_flow.index("CloseHandle(targetProfileLock)") < restart_flow.index("ShellExecuteEx(&se)")

    catalog = read("src/profilecatalog.cpp")
    profile_lock = region(
        catalog,
        "BOOL CProfileCatalog::AcquireProfileLock(",
        "BOOL CProfileCatalog::AcquireActiveProfileLock(",
    )
    assert "GetProfileDirectoryPath(id, directory)" in profile_lock
    assert "FILE_FLAG_OPEN_REPARSE_POINT" in profile_lock
    assert "BOOL CProfileCatalog::MarkProfileInitialized(const GUID& id)" in catalog


if __name__ == "__main__":
    main()
