# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Guard stackable-tab group projection, persistence, and coexistence. | Catch regressions in group chips, index translation, and project-workspace compatibility. | | openai/gpt-6-luna-pro |
"""Source contracts for stackable tabs (tab groups)."""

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


class TabGroupContracts(unittest.TestCase):
    def test_group_model_and_per_panel_membership_exist(self):
        mainwnd = source("mainwnd.h")
        self.assertIn("struct SPanelTabGroup", mainwnd)
        self.assertIn("std::vector<SPanelTabGroup> LeftTabGroups", mainwnd)
        self.assertIn("std::vector<SPanelTabGroup> RightTabGroups", mainwnd)
        self.assertIn("LeftTabDisplayMap", mainwnd)
        self.assertIn("RightTabDisplayMap", mainwnd)

        fileswnd = source("fileswnd.h")
        self.assertIn("GUID TabGroupId", fileswnd)
        self.assertIn("GetTabGroupId", fileswnd)
        self.assertIn("SetTabGroupId", fileswnd)

    def test_rebuild_projects_groups_and_translates_selection(self):
        rebuild = body("mainwnd3.cpp", "void CMainWindow::RebuildPanelTabs(")
        self.assertIn("EnsurePanelTabGroups(side)", rebuild)
        self.assertIn("GroupChipParam", rebuild)
        self.assertIn("displayModelIndex", rebuild)
        self.assertIn(".Collapsed", rebuild)

        switch = body("mainwnd3.cpp", "void CMainWindow::SwitchPanelTab(")
        self.assertIn("GetPanelTabDisplayIndex(side, index)", switch)
        self.assertIn("SetCurSel(displayIndex)", switch)

    def test_chip_click_routing_is_not_a_tab_selection(self):
        tabwnd = source("tabwnd.cpp")
        self.assertIn("IsChipIndex(sel)", tabwnd)
        self.assertIn("OnPanelTabGroupChipClicked(Side, sel)", tabwnd)
        self.assertIn("OnPanelTabGroupChipContextMenu(Side, hit, screen)", tabwnd)

        mainwnd = source("mainwnd3.cpp")
        self.assertIn("GetPanelTabModelIndex(side, index)", mainwnd)

    def test_group_persistence_round_trips(self):
        save = body("mainwnd2.cpp", "static void SavePanelSettingsToKey(")
        self.assertIn("PANEL_TABGROUPID_REG", save)
        self.assertIn("GetTabGroupId", save)

        load = body("mainwnd2.cpp", "static void LoadPanelSettingsFromKey(")
        self.assertIn("PANEL_TABGROUPID_REG", load)
        self.assertIn("SetTabGroupId", load)

        save_cfg = body("mainwnd2.cpp", "void CMainWindow::SavePanelConfig(")
        self.assertIn("PANEL_TABGROUPS_REG", save_cfg)
        self.assertIn("PANEL_TABGROUPNAMEW_REG", save_cfg)

        load_cfg = body("mainwnd2.cpp", "void CMainWindow::LoadPanelConfig(")
        self.assertIn("PANEL_TABGROUPS_REG", load_cfg)
        # Groups load before the per-tab loop so tab group ids resolve.
        self.assertLess(load_cfg.index("PANEL_TABGROUPS_REG"), load_cfg.index("PANEL_TABCOUNT_REG"))

    def test_group_commands_and_context_menu_exist(self):
        mainwnd = source("mainwnd3.cpp")
        for cmd in (
            "CommandCreateTabGroup",
            "CommandRenameTabGroup",
            "CommandSetTabGroupColor",
            "CommandToggleTabGroupCollapsed",
            "CommandCloseTabGroup",
        ):
            self.assertIn(cmd, mainwnd)
        self.assertIn("CM_TABGROUP_CREATE", mainwnd)
        self.assertIn("CM_TABGROUP_ADD_TO_BASE", mainwnd)

    def test_groups_coexist_with_project_workspace(self):
        # Group assignment must not clear project-workspace fields.
        assign = body("mainwnd3.cpp", "void CMainWindow::AssignPanelTabToGroup(")
        self.assertNotIn("ClearProjectWorkspace", assign)
        self.assertIn("SetTabGroupId", assign)

        # Duplicate/reopen still copy the project workspace (unchanged contract).
        dup = body("mainwnd3.cpp", "CFilesWindow* CMainWindow::CreateDuplicatePanelTab(")
        self.assertIn("SetProjectWorkspace(sourcePanel->GetProjectWorkspaceRoot().c_str()", dup)

    def test_group_strings_are_localized_in_every_language(self):
        for slt in (ROOT.parent.parent / "translations").glob("*/salamand.slt"):
            text = slt.read_text(encoding="latin-1")
            for sid in (15130, 15136, 15140):
                self.assertRegex(
                    text,
                    rf"(?m)^{sid},1,\"",
                    msg=f"{slt} missing string {sid}",
                )

    def test_group_aware_drag_drop_resolves_target_group(self):
        mainwnd = source("mainwnd3.cpp")
        self.assertIn("ResolvePanelTabDropGroupAtPoint", mainwnd)
        self.assertIn("ResolvePanelTabDropGroup(targetSide, markItem, dropGroup)", mainwnd)
        self.assertIn("panel->SetTabGroupId(dropGroup)", mainwnd)
        # Intra-bar reorder consumes the resolved drop group.
        reorder = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabReordered(")
        self.assertIn("PanelTabDropGroupValid", reorder)
        self.assertIn("SetTabGroupId(dropGroup)", reorder)
        # Cross-side completion translates the final move to display indices.
        complete = body("mainwnd3.cpp", "bool CMainWindow::TryCompletePanelTabDrag(")
        self.assertIn("GetPanelTabDisplayIndex(finalSide, currentIndex)", complete)
        self.assertIn("hasDropGroup", complete)

    def test_chip_is_never_a_drag_source_or_tooltip_target(self):
        tabwnd = source("tabwnd.cpp")
        reorderable = body("tabwnd.cpp", "bool CTabWindow::IsReorderableIndex(")
        self.assertIn("IsChipIndex(index)", reorderable)
        tooltip = body("tabwnd.cpp", "void CTabWindow::ShowTabToolTip(")
        self.assertIn("IsChipIndex(tabIndex)", tooltip)
        resolve = body("tabwnd.cpp", "bool CTabWindow::TryResolveTabColor(")
        self.assertIn("IsChipIndex(index)", resolve)
        close = body("tabwnd.cpp", "bool CTabWindow::ShouldShowCloseButton(")
        self.assertIn("IsChipIndex(tabIndex)", close)


if __name__ == "__main__":
    unittest.main()