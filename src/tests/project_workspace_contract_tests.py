# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | 2026-12-13 | Cover inherited workspace cleanup when a tab leaves its group. | Preserve explicit roots and retain the distinction across reload and closing tabs. | https://github.com/KRtkovo-eu-AI/salamander/issues/999 | GPT-6 (Codex) |
# | 2026-12-07 | Verify binary workspace roots and legacy loading. | Preserve the root and its restriction across a portable configuration reload. | | GPT-6 (Codex) |
# | 2026-12-07 | Verify binary storage and legacy fallback for tab labels. | Catch portable UTF-16 truncation and keep old prefixes readable. | | GPT-6 (Codex) |
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-05 | Guard workspace inheritance and root navigation inside mixed groups. | Keep each member's own boundary through creation, duplication, reopening and selection. | | openrouter/openai/gpt-6.2-sol-pro |
# | 2026-11-28 | Assert distinct project-workspace and generic-lock tab badges. | Preserve separate workspace and lock visual states. | https://github.com/KRtkovo-eu-AI/salamander/issues/853 | openai/gpt-6-luna-pro |
# | 2026-11-28 | Guard project-workspace path routing and tab lifecycle contracts. | Catch bypasses through history, archives, plugin filesystems, recovery, or persistence. | https://github.com/KRtkovo-eu-AI/salamander/issues/853 | openai/gpt-6-luna-pro |
"""Source contracts for project-workspace navigation and tab lifecycle."""

from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]


def source(name: str) -> str:
    return (ROOT / name).read_text(encoding="utf-8-sig")


def body(name: str, signature: str) -> str:
    text = source(name)
    start = text.index(signature)
    end = re.search(r"^}\s*$", text[start:], re.MULTILINE)
    if end is None:
        raise AssertionError(f"Missing function end: {signature}")
    return text[start:start + end.end()]


class ProjectWorkspaceContracts(unittest.TestCase):
    def test_disk_archive_and_plugin_routes_preflight_destinations(self):
        disk = body("fileswn2.cpp", "BOOL CFilesWindow::ChangePathToDisk(HWND parent,")
        self.assertIn("ConfirmUnlockTabForPathChange(resolvedPathW.c_str(), TRUE)", disk)
        self.assertIn("IsProjectWorkspacePath(fallbackPathW.c_str())", disk)
        self.assertIn("restrictFallbackToWorkspace", disk)
        self.assertLess(disk.index("ConfirmUnlockTabForPathChange("), disk.index("RefreshPathHistoryData()"))

        archive = body("fileswn2.cpp", "BOOL CFilesWindow::ChangePathToArchive(")
        self.assertIn("ConfirmUnlockTabForPathChange(archivePathW.c_str(), TRUE)", archive)
        self.assertLess(archive.index("ConfirmUnlockTabForPathChange("), archive.index("RefreshPathHistoryData()"))

        plugin = body("fileswn2.cpp", "BOOL CFilesWindow::ChangePathToPluginFS(")
        self.assertIn("ConfirmUnlockTabForPathChange(L\"\", FALSE)", plugin)

        detached = body("fileswn2.cpp", "BOOL CFilesWindow::ChangePathToDetachedFS(")
        self.assertIn("ConfirmUnlockTabForPathChange(L\"\", FALSE)", detached)

    def test_history_preflights_its_destination_before_execution(self):
        history = body("salamdr3.cpp", "void CPathHistory::ExecuteInOriginalTab(")
        self.assertIn("destinationIsDiskOrArchive", history)
        self.assertIn("ConfirmUnlockTabForPathChange(destinationIsDiskOrArchive ? destinationPathW.c_str() : L\"\",", history)
        self.assertLess(history.index("ConfirmUnlockTabForPathChange("), history.index("ExecuteDirectoryHistoryItem(destination, panel)"))

    def test_workspace_navigation_and_recovery_keep_the_stored_root(self):
        confirm = body("fileswn1.cpp", "BOOL CFilesWindow::ConfirmUnlockTabForPathChange(")
        self.assertIn("IsProjectWorkspacePath(targetPath)", confirm)
        self.assertIn("SetProjectWorkspaceRestricted(false)", confirm)

        go_root = body("fileswn1.cpp", "void CFilesWindow::GotoRoot()")
        self.assertIn("ProjectWorkspaceRoot.c_str()", go_root)
        self.assertIn("ChangePathToDiskW(HWindow, ProjectWorkspaceRoot.c_str())", go_root)

        recovery = body("mainwnd2.cpp", "static BOOL RestoreDeniedSavedPanelPath(")
        self.assertIn("IsProjectWorkspacePathLexicallyInside(candidate.c_str())", recovery)
        self.assertIn("IsProjectWorkspaceRootPath(candidate.c_str())", recovery)
        self.assertIn("if (projectRestricted)", recovery)
        self.assertNotIn("ChangeToFixedDrive(panel->HWindow)", recovery[:recovery.index("if (projectRestricted)")])

        root_restore = body("mainwnd2.cpp", "static BOOL TryRestoreProjectWorkspaceRoot(")
        self.assertIn("NULL, TRUE, FALSE, TRUE, NULL", root_restore)
        self.assertIn("CloseCurrentPath(panel->HWindow, FALSE, FALSE, FALSE, TRUE, FALSE)", root_restore)
        self.assertIn("panel->SetPath(rootPath.c_str())", root_restore)

        restore_config = body("mainwnd2.cpp", "static BOOL RestorePanelPathFromConfig(")
        restricted_restore = restore_config[:restore_config.index("if (RestoreDeniedSavedPanelPath(panel, path)")]
        self.assertIn("if (panel->IsProjectWorkspaceRestricted())", restricted_restore)
        self.assertIn("TryRestoreProjectWorkspaceRoot(panel)", restricted_restore)
        self.assertNotIn("ChangeToRescuePathOrFixedDrive", restricted_restore)

        load_tabs = body("mainwnd2.cpp", "void CMainWindow::LoadPanelConfig(")
        self.assertIn("IsProjectWorkspacePath(savedPath.c_str())", load_tabs)
        self.assertIn("GetProjectWorkspaceRoot().c_str()", load_tabs)

    def test_workspace_state_survives_tab_lifecycle_and_configuration(self):
        save = body("mainwnd2.cpp", "static void SavePanelSettingsToKey(")
        self.assertIn("SaveProjectWorkspaceSettings(key, panel->GetProjectWorkspaceRoot(), "
                      "panel->IsProjectWorkspaceRestricted(),", save)
        self.assertIn("panel->IsProjectWorkspaceInheritedFromGroup()", save)
        self.assertIn("PANEL_TABPREFIXW_REG", save)

        load = body("mainwnd2.cpp", "static void LoadPanelSettingsFromKey(")
        self.assertIn("LoadProjectWorkspaceSettings(key, root, restricted, inheritedFromGroup)", load)
        self.assertLess(load.index("panel->SetTabGroupId(groupId)"),
                        load.index("SetProjectWorkspace(root.c_str(), restricted, inheritedFromGroup)"))
        self.assertIn("LoadTabPrefix(key)", load)

        duplicate = body("mainwnd3.cpp", "CFilesWindow* CMainWindow::CreateDuplicatePanelTab(")
        self.assertIn("sourceSide == targetSide ? sourcePanel->GetTabGroupId() : GUID{}", duplicate)
        self.assertLess(duplicate.index("workspaceRoot = sourcePanel->GetProjectWorkspaceRoot()"),
                        duplicate.index("AddPanelTab(targetSide, insertIndex, groupId)"))
        self.assertRegex(duplicate, r"workspaceInheritedFromGroup = !IsEqualGUID\(groupId, GUID\{\}\) &&\s+"
                                    r"sourcePanel->IsProjectWorkspaceInheritedFromGroup\(\)")
        self.assertLess(duplicate.index("newPanel->SetProjectWorkspace(workspaceRoot.c_str(), workspaceRestricted, workspaceInheritedFromGroup)"),
                        duplicate.index("RestorePanelTabLocation(newPanel, location)"))

        remember = body("mainwnd3.cpp", "void CMainWindow::RememberClosedTab(")
        self.assertIn("info.ProjectWorkspaceRoot = panel->GetProjectWorkspaceRoot()", remember)
        self.assertIn("info.ProjectWorkspaceInheritedFromGroup = panel->IsProjectWorkspaceInheritedFromGroup()", remember)

        reopen = body("mainwnd3.cpp", "bool CMainWindow::CommandReopenClosedTab(")
        self.assertIn("entry.ProjectWorkspaceInheritedFromGroup", reopen)
        self.assertLess(reopen.index("panel->SetProjectWorkspace(entry.ProjectWorkspaceRoot.c_str(),"),
                        reopen.index("RestorePanelTabLocation(panel, entry.Location)"))

    def test_workspace_root_uses_binary_storage_and_rejects_legacy_fragments(self):
        save = body("mainwnd2.cpp", "static void SaveProjectWorkspaceSettings(")
        self.assertIn("SaveWideTabSetting(key, PANEL_PROJECTROOTBINARY_REG, PANEL_PROJECTROOT_REG, root)", save)
        self.assertIn("SetValue(key, PANEL_PROJECTRESTRICTED_REG, REG_DWORD", save)
        self.assertIn("DeleteValue(key, PANEL_PROJECTRESTRICTED_REG)", save)
        self.assertIn("SetValue(key, PANEL_PROJECTINHERITED_REG, REG_DWORD", save)
        self.assertIn("DeleteValue(key, PANEL_PROJECTINHERITED_REG)", save)

        load = body("mainwnd2.cpp", "static bool LoadProjectWorkspaceSettings(")
        self.assertLess(load.index("PANEL_PROJECTROOTBINARY_REG, REG_BINARY, root)"),
                        load.index("PANEL_PROJECTROOT_REG, REG_SZ, root)"))
        self.assertIn("restricted = !GetValue(key, PANEL_PROJECTRESTRICTED_REG, REG_DWORD", load)
        self.assertIn("|| value != 0", load)
        self.assertIn("inheritedFromGroup = GetValue(key, PANEL_PROJECTINHERITED_REG, REG_DWORD, &value, sizeof(value)) && value == 1", load)

    def test_tab_labels_use_binary_storage_and_read_legacy_values(self):
        save_label = body("mainwnd2.cpp", "static void SaveWideTabSetting(")
        self.assertIn("SetValue(key, name, REG_BINARY, value.c_str()", save_label)

        save_tab = body("mainwnd2.cpp", "static void SavePanelSettingsToKey(")
        self.assertIn("SaveWideTabSetting(key, PANEL_TABPREFIXBINARY_REG, PANEL_TABPREFIXW_REG, prefix)", save_tab)
        self.assertIn("DeleteValue(key, PANEL_TABPREFIXBINARY_REG)", save_tab)
        save_group = body("mainwnd2.cpp", "void CMainWindow::SavePanelConfig(")
        self.assertIn("SaveWideTabSetting(groupKey, PANEL_TABGROUPNAMEBINARY_REG, PANEL_TABGROUPNAMEW_REG,", save_group)

        load_prefix = body("mainwnd2.cpp", "static std::wstring LoadTabPrefix(")
        self.assertLess(load_prefix.index("PANEL_TABPREFIXBINARY_REG, REG_BINARY, prefix"),
                        load_prefix.index("PANEL_TABPREFIXW_REG, REG_SZ, prefix, true"))
        self.assertIn("PANEL_TABPREFIX_REG, REG_SZ", load_prefix)
        self.assertIn("legacyPrefix.compare(0, prefix.size(), prefix) == 0", load_prefix)
        load_group = body("mainwnd2.cpp", "void CMainWindow::LoadPanelConfig(")
        self.assertLess(load_group.index("PANEL_TABGROUPNAMEBINARY_REG, REG_BINARY, loaded.Name"),
                        load_group.index("PANEL_TABGROUPNAMEW_REG, REG_SZ, loaded.Name, true"))

    def test_project_workspace_badge_is_distinct_from_generic_tab_lock(self):
        badges = body("mainwnd3.cpp", "static std::wstring BuildTabStateBadges(")
        self.assertRegex(badges, r'if \(locked\)\s+result = L"\\U0001F512";')
        self.assertRegex(badges, r'(?s)if \(projectWorkspace\)\s*\{.*?result \+= L"\\U0001F4BC";')
        display = body("mainwnd3.cpp", "static std::wstring BuildTabDisplayText(")
        self.assertIn("BuildTabStateBadges(index > 0 && panel->IsTabLocked(), panel->HasProjectWorkspace())", display)
        chip = body("mainwnd3.cpp", "std::wstring CMainWindow::BuildPanelTabGroupChipText(")
        self.assertIn("BuildTabStateBadges(state.LockedCount > 0, member != NULL && member->HasProjectWorkspace())", chip)

    def test_new_group_tab_inherits_only_its_source_members_workspace(self):
        context = body("mainwnd3.cpp", "void CMainWindow::ShowPanelTabContextMenu(")
        self.assertRegex(context, r"if \(FindPanelTabGroup\(side, targetPanel->GetTabGroupId\(\)\) != NULL\)\s*"
                                  r"appendMenuItem\(CM_TABGROUP_NEWTAB,[^;]+;\s*else\s*appendMenuItem\(newCmd,")
        lookup = body("mainwnd3.cpp", "const CMainWindow::SPanelTabGroup* CMainWindow::FindPanelTabGroup(")
        self.assertRegex(lookup, r"if \(IsEqualGUID\(id, GUID\{\}\)\)\s*return NULL;")
        new_tab = body("mainwnd3.cpp", "void CMainWindow::CommandNewTab(")
        self.assertIn("FindPanelTabByStableId(this, side, sourceTabId)", new_tab)
        self.assertIn("GetPanelTabGroupRepresentedMember(side, *requestedGroup)", new_tab)
        self.assertIn("!IsEqualGUID(source->GetTabGroupId(), requestedGroupId)", new_tab)
        self.assertIn("requestedGroup != NULL && source->HasProjectWorkspace()", new_tab)
        self.assertIn("inheritWorkspace && source->IsProjectWorkspaceRestricted()", new_tab)
        self.assertLess(new_tab.index("panel->SetProjectWorkspace(workspaceRoot.c_str(), workspaceRestricted, inheritWorkspace)"),
                        new_tab.index("RestorePanelTabLocation(panel, location)"))
        self.assertNotIn("SetTabLocked", new_tab)

    def test_membership_change_clears_only_the_inherited_workspace(self):
        set_group = body("fileswn9.cpp", "void CFilesWindow::SetTabGroupId(")
        self.assertRegex(set_group, r"if \(ProjectWorkspaceInheritedFromGroup && !IsEqualGUID\(TabGroupId, id\)\)\s*"
                                    r"\{\s*ProjectWorkspaceRoot.clear\(\);\s*ProjectWorkspaceRestricted = false;\s*"
                                    r"ProjectWorkspaceInheritedFromGroup = false;\s*\}\s*TabGroupId = id;")
        remove = body("mainwnd3.cpp", "void CMainWindow::RemovePanelTabFromGroup(")
        self.assertIn("AssignPanelTabToGroup(side, panel, GUID{})", remove)
        assign = body("mainwnd3.cpp", "void CMainWindow::AssignPanelTabToGroup(")
        self.assertIn("MovePanelTabToModelPosition(side, index, insertIndex, group)", assign)
        move = body("mainwnd3.cpp", "bool CMainWindow::MovePanelTabToModelPosition(")
        self.assertIn("panel->SetTabGroupId(groupId)", move)
        transfer = body("mainwnd3.cpp", "int CMainWindow::TransferPanelTabRange(")
        self.assertIn("panel->SetTabGroupId(destinationGroup)", transfer)

    def test_setting_a_workspace_explicitly_replaces_inheritance(self):
        header = source("fileswnd.h")
        self.assertIn("bool restrictNavigation, bool inheritedFromGroup = false", header)
        explicit_set = body("fileswn9.cpp", "bool CFilesWindow::SetProjectWorkspaceFromCurrentPath(")
        self.assertIn("SetProjectWorkspace(GetPathW(), true);", explicit_set)
        set_workspace = body("fileswn9.cpp", "void CFilesWindow::SetProjectWorkspace(")
        self.assertIn("inheritedFromGroup && IsEqualGUID(TabGroupId, GUID{})", set_workspace)
        self.assertIn("ProjectWorkspaceInheritedFromGroup = inheritedFromGroup && HasProjectWorkspace()", set_workspace)

    def test_restricted_tab_creation_reuses_physical_disk_and_archive_checks(self):
        location = body("mainwnd2.cpp", "void CMainWindow::RestorePanelTabLocation(")
        self.assertRegex(location, r"ChangePathToDiskW\([^;]+TRUE, FALSE, restricted, NULL, !restricted\)")
        self.assertRegex(location, r"ChangePathToArchive\([^;]+FALSE, NULL, TRUE, NULL, TRUE\)")
        self.assertRegex(location, r"else if \(!location.GeneralPath.empty\(\)\)\s+panel->ChangeDir\(")
        self.assertRegex(location, r"if \(restricted && !panel->IsCurrentPathInProjectWorkspace\(\)\)\s+"
                                  r"TryRestoreProjectWorkspaceRoot\(panel\)")

    def test_group_workspace_root_command_uses_the_represented_members_identity(self):
        menu = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipContextMenu(")
        self.assertIn("GetPanelTabGroupRepresentedMember(side, *group, &state)", menu)
        self.assertIn("CommandGoToPanelProjectRoot(side, workspaceTabId, &groupId)", menu)
        go_root = body("mainwnd3.cpp", "void CMainWindow::CommandGoToPanelProjectRoot(")
        self.assertIn("FindPanelTabByStableId(this, side, tabId)", go_root)
        self.assertIn("IsEqualGUID(panel->GetTabGroupId(), *groupId)", go_root)
        self.assertLess(go_root.index("SwitchPanelTab(panel, false)"), go_root.rindex("panel = findWorkspace()"))
        self.assertIn("panel->GotoRoot()", go_root)

    def test_workspace_strings_are_localized_in_every_language(self):
        translations = ROOT.parent / "translations"
        string_ids = (*range(15120, 15127), 15142)
        files = sorted(translations.glob("*/salamand.slt"))
        self.assertGreater(len(files), 0)
        for translation in files:
            text = translation.read_text(encoding="utf-8-sig")
            for string_id in string_ids:
                self.assertRegex(text, rf"(?m)^{string_id},1,\"")


if __name__ == "__main__":
    unittest.main()
