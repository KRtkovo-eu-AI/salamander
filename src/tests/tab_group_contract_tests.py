# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | 2026-12-07 | Guard selected group-menu icon alignment. | Keep the icon aligned with the selected tab caption. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-07 | Guard the left-side group menu icon. | Keep the group label clear and the menu button recognizable. | | openrouter/openai/gpt-6-luna-pro |
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-07 | Cover confirmed group closure and middle-click. | Prevent accidental bulk close and preserve the group-button shortcut. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-05 | Guard group lock, hidden-member actions and membership across reopen. | Prevent whole-group operations from bypassing per-tab state. | | openrouter/openai/gpt-6.2-sol-pro |
# | 2026-12-05 | Cover mixed strip order, whole-group transfers and distinct drop targets. | Guard against appending chips, splitting groups, or joining a group from its insertion slot. | | openrouter/openai/gpt-6.2-sol-pro |
# | 2026-12-05 | Guard permanently stacked tabs and editable, draggable menu rows. | Catch regressions in group projection, remembered member identity, and explicit drop targets. | | openrouter/openai/gpt-6.2-sol-pro |
# | 2026-12-05 | Verify group-chip clicks activate the recent member. | Prevent a chip click from expanding the group's tabs into the strip. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-05 | Guard private group-menu drag dispatch. | Keep the menu callback on CMainWindow without exposing tab-window internals. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-05 | Cover group-chip arrows and popup dragging. | Guard the submenu path, reorder, extraction, and model/display translation. | | openai/gpt-6-luna-pro |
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

    def test_standalone_tabs_and_group_buttons_share_model_order(self):
        rebuild = body("mainwnd3.cpp", "void CMainWindow::RebuildPanelTabs(")
        self.assertRegex(rebuild, r"for \(int i = 0; i < tabs.Count;\)\s*\{")
        self.assertRegex(rebuild, r"(?s)if \(group != NULL\).*?display.push_back\(\{-1, group->Id\}\);"
                                  r".*?while \(i < tabs.Count && IsEqualGUID\(tabs\[i\]->GetTabGroupId\(\), group->Id\)\);"
                                  r"\s*\}\s*else\s*\{.*?display.push_back\(\{i, GUID\{\}\}\);")
        lookup = body("mainwnd3.cpp", "const CMainWindow::SPanelTabGroup* CMainWindow::GetPanelTabGroupByChipIndex(")
        self.assertIn("FindPanelTabGroup(side, GetPanelTabGroupIdAt(side, chipIndex))", lookup)
        self.assertIn("GetPanelTabGroupChipDisplayIndex(side, current->GetTabGroupId())", rebuild)
        self.assertNotIn("bool Collapsed", source("mainwnd.h"))
        self.assertNotIn("CM_TABGROUP_TOGGLE", source("resource.rh2"))
        self.assertNotIn("PANEL_TABGROUPCOLLAPSED_REG", source("mainwnd2.cpp"))

        switch = body("mainwnd3.cpp", "void CMainWindow::SwitchPanelTab(")
        self.assertIn("GetPanelTabGroupChipDisplayIndex(side, panel->GetTabGroupId())", switch)
        self.assertIn("GetPanelTabDisplayIndex(side, index)", switch)
        self.assertIn("SetCurSel(displayIndex)", switch)
        self.assertNotIn("RebuildPanelTabs", switch)

    def test_group_button_activates_and_names_the_same_recent_member(self):
        chip_click = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipClicked(")
        self.assertIn("GetPanelTabGroupRepresentedMember(side, *group)", chip_click)
        self.assertIn("SwitchPanelTab(targetPanel, false)", chip_click)

        representative = body("mainwnd3.cpp", "CFilesWindow* CMainWindow::GetPanelTabGroupRepresentedMember(")
        self.assertIn("IsEqualGUID(panel->GetHistoryTabId(), group.ActiveTabId)", representative)
        title = body("mainwnd3.cpp", "std::wstring CMainWindow::BuildPanelTabGroupChipText(")
        self.assertIn("GetPanelTabGroupRepresentedMember(side, group, &state)", title)
        self.assertIn("group.Name", title)
        self.assertIn("BuildTabName(member)", title)
        self.assertIn('L"(" + std::to_wstring(state.MemberCount) + L")"', title)
        update_title = body("mainwnd3.cpp", "void CMainWindow::UpdatePanelTabTitle(")
        self.assertIn("GetPanelTabGroupRepresentedMember(side, *group) == panel", update_title)
        self.assertIn("UpdatePanelTabGroupChipTitle(side, *group)", update_title)

    def test_group_button_uses_a_left_group_icon_as_its_menu_affordance(self):
        draw = body("tabwnd.cpp", "void CTabWindow::DrawColoredTab(")
        self.assertIn("GetTabGroupMenuButtonRect", draw)
        self.assertIn("DrawTabGroupIcon(hdc, iconX, iconY, iconSize, iconColor)", draw)
        self.assertIn("textRect.left = groupMenuButtonRect.right + DipToPixels(3)", draw)
        self.assertNotIn("DrawTabGroupIcon(hdc, textRect.left", draw)
        self.assertNotIn("POINT arrow[3]", draw)
        self.assertIn("kGroupMenuIconSizeDip = 12", source("tabwnd.cpp"))
        group_icon = draw[draw.index("COLORREF iconColor ="):]
        self.assertIn("textRect.top + (textRect.bottom - textRect.top - iconSize) / 2", group_icon)

        menu_button_rect = body("tabwnd.cpp", "RECT CTabWindow::GetTabGroupMenuButtonRect(")
        self.assertIn("buttonRect.left = tabRect.left", menu_button_rect)
        self.assertIn("buttonRect.right = buttonRect.left + buttonWidth", menu_button_rect)

        wndproc = body("tabwnd.cpp", "LRESULT CTabWindow::WindowProc(")
        self.assertIn("OnPanelTabGroupChipMenuClicked(Side, pressedIndex, chipRect)", wndproc)
        self.assertIn("StartDragTracking(hit, pt)", wndproc)
        finish = body("tabwnd.cpp", "void CTabWindow::FinishDragTracking(")
        self.assertIn("IsEqualGUID(MainWindow->GetPanelTabGroupIdAt(Side, hit), sourceGroupId)", finish)
        self.assertIn("OnPanelTabGroupChipClicked(Side, hit)", finish)

        menu_button = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipMenuClicked(")
        self.assertIn("MENU_TRACK_VERTICAL", menu_button)
        self.assertIn("chipRect.left, chipRect.bottom, HWindow, &chipRect", menu_button)
        self.assertIn("CommandNewTab(side, false, &groupId)", menu_button)

    def test_member_menu_reflects_live_tab_state_and_reuses_tab_actions(self):
        menu_button = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipMenuClicked(")
        self.assertIn("BuildPanelTabMenuLabel(GetPanelTabDisplayText(panel))", menu_button)
        self.assertIn("panel == represented ? MENU_STATE_DEFAULT", menu_button)
        self.assertIn("SetItemColorSwatch(row, panel->GetCustomTabColor())", menu_button)
        self.assertIn("item->ColorSwatch", body("menu3.cpp", "void CMenuPopup::DrawItem("))
        self.assertIn("SetSecondaryAction(mii.ID, kPanelTabGroupMenuContextCommandBase + row", menu_button)
        self.assertNotIn("MENU_TRACK_RIGHTBUTTON", menu_button)
        self.assertLess(menu_button.index("popup.Track("), menu_button.index("ShowPanelTabContextMenu(side, panelId, contextPoint)"))
        self.assertIn("SwitchPanelTab(panel, false)", menu_button)

        context = body("mainwnd3.cpp", "void CMainWindow::ShowPanelTabContextMenu(")
        standard = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabContextMenu(")
        self.assertIn("ShowPanelTabContextMenu(side, panel->GetPanelTabId(), screenPt)", standard)
        self.assertGreater(context.rindex("FindPanelTabByStableId(this, side, tabId, &index)"),
                           context.index("popup.Track("))
        for action in ("CommandSetPanelTabPrefix", "CommandSetPanelTabColor", "CommandLockTab",
                       "CommandUnlockTab", "ClosePanelTab", "RemovePanelTabFromGroup"):
            self.assertIn(f"{action}(", context)
        for action in ("CommandSetPanelTabPrefix", "CommandSetPanelTabColor", "CommandLockTab",
                       "CommandUnlockTab", "ClosePanelTab"):
            self.assertIn(f"{action}(targetPanel)", context)

    def test_member_actions_accept_mouse_and_keyboard_context_requests(self):
        menu_button = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipMenuClicked(")
        self.assertIn("UseSecondaryActionsForContextMenu(contextPoint)", menu_button)
        dispatch = body("menu2.cpp", "void CMenuPopup::DoDispatchMessage(")
        self.assertIn("VK_APPS || (shiftPressed && msg->wParam == VK_F10)", dispatch)
        self.assertIn("FinishSecondaryAction(popup->SelectedItemIndex, NULL", dispatch)
        self.assertIn("FinishSecondaryAction(index, &msg->pt", dispatch)
        self.assertIn("WM_USER_CONTEXTMENU", dispatch)  # ordinary popups still notify their owner

    def test_popup_drag_is_host_only_and_supports_reorder_and_extraction(self):
        menu_header = source("menu.h")
        sdk = source("plugins/shared/spl_gui.h")
        for method in ("SetItemDragCallback", "SetItemColorSwatch", "UseSecondaryActionsForContextMenu"):
            self.assertRegex(menu_header, rf"(?m)^\s*(?:void|BOOL) {method}\(")
            self.assertNotIn(method, sdk)

        mainwnd_header = source("mainwnd.h")
        main_window_class = mainwnd_header[mainwnd_header.index("class CMainWindow :"):]
        private_helpers = main_window_class[main_window_class.index("private:"):]
        self.assertIn("CTabWindow* GetPanelTabWindow", private_helpers)
        self.assertIn("void RebuildPanelTabs", private_helpers)
        self.assertIn("bool ResolvePanelTabGroupDropPosition", private_helpers)
        self.assertIn("static BOOL PanelTabGroupMenuItemDragCallback", private_helpers)

        dispatch = body("menu2.cpp", "void CMenuPopup::DoDispatchMessage(")
        for phase in (
            "MENU_POPUP_ITEM_DRAG_QUERY",
            "MENU_POPUP_ITEM_DRAG_START",
            "MENU_POPUP_ITEM_DRAG_UPDATE",
            "MENU_POPUP_ITEM_DRAG_DROP",
            "MENU_POPUP_ITEM_DRAG_CANCEL",
        ):
            self.assertIn(phase, dispatch)

        menu_button = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipMenuClicked(")
        self.assertIn("SetItemDragCallback", menu_button)
        callback = body("mainwnd3.cpp", "BOOL CMainWindow::PanelTabGroupMenuItemDragCallback(")
        self.assertIn("sourceModelIndex > 0", callback)
        self.assertIn("!sourcePanel->IsTabLocked()", callback)
        self.assertIn("IsEqualGUID(targetPanel->GetTabGroupId(), context->GroupId)", callback)
        self.assertRegex(callback, r"MovePanelTabToModelPosition\(context->Side, sourceModelIndex,\s+insertion, context->GroupId\)")
        self.assertIn("TryCompletePanelTabDrag(context->Side, sourceModelIndex, screenPt)", callback)

    def test_only_group_body_hit_joins_a_group(self):
        hit = body("tabwnd.cpp", "STabStripDropTarget CTabWindow::ComputeExternalDropTarget(")
        self.assertIn("PtInRect(&itemRect, pt)", hit)
        self.assertIn("allowGroupJoin && IsChipIndex(hit)", hit)
        self.assertIn("GetTabHitDropPlacement(hit, itemRect, pt.x, canJoin", hit)
        gap = hit[hit.index("int lastVisible") :]
        self.assertNotIn("IsChipIndex", gap)  # gaps and + can insert beside a group
        self.assertIn("STabStripDropTarget{lastVisible, Placement::After}", gap)

        resolve = body("mainwnd3.cpp", "bool CMainWindow::ResolvePanelTabGroupDropPosition(")
        self.assertLess(resolve.index("group = GUID{}"), resolve.index("GetPanelTabModelIndex("))
        self.assertRegex(resolve, r"if \(target.Position == Placement::IntoGroup\)\s+group = targetGroup;")
        self.assertIn("modelInsertIndex = target.Position == Placement::Before ? first : end;", resolve)

        paint = body("tabwnd.cpp", "void CTabWindow::PaintDragIndicator(")
        self.assertRegex(paint, r"(?s)if \(DragInsertMark.Position == .*?::IntoGroup\).*?FrameRect\(hdc")

    def test_group_drag_uses_a_whole_range_and_never_joins_another_group(self):
        move = body("mainwnd3.cpp", "bool CMainWindow::TryCompletePanelTabGroupDrag(")
        self.assertIn("ResolvePanelTabStripDrop(screenPt, false, targetSide, insertIndex", move)
        self.assertIn("RotatePanelTabRange(tabs.GetData(), first, end, insertIndex)", move)
        self.assertIn("GetPanelTabGroupRepresentedMember(side, *group)", move)
        self.assertIn("TransferPanelTabRange(side, first, end - first, insertIndex, destinationId, group, representative)", move)
        self.assertNotIn("DetachPanelTab(", move)

    def test_drag_release_does_not_lose_target_on_capture_change(self):
        finish = body("tabwnd.cpp", "void CTabWindow::FinishDragTracking(")
        self.assertLess(finish.index("DragTracking = false"), finish.index("ReleaseCapture()"))
        self.assertIn("panel->GetPanelTabId() == sourceTabId", finish)
        self.assertIn("TryCompletePanelTabDrag(Side, sourceModelIndex", finish)
        self.assertIn("TryCompletePanelTabGroupDrag(Side, sourceGroupId", finish)
        popup = body("menu2.cpp", "void CMenuPopup::EndItemDrag(")
        self.assertLess(popup.index("ItemDragTracking = FALSE"), popup.index("ReleaseCapture()"))

    def test_drag_scroll_reaches_overflowed_slots_without_grabbing_capture(self):
        scroll = body("tabwnd.cpp", "void CTabWindow::ScrollDragOverflow(")
        self.assertIn("WM_HSCROLL, MAKEWPARAM(SB_THUMBPOSITION", scroll)
        self.assertNotIn("WM_LBUTTONDOWN", scroll)
        self.assertNotIn("SetCapture(", scroll)
        clear = body("tabwnd.cpp", "void CTabWindow::ClearExternalDragFeedback(")
        self.assertIn("StopDragScroll()", clear)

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
        self.assertIn("SetValue(groupKey, PANEL_TABGROUPACTIVE_REG, REG_BINARY", save_cfg)
        self.assertIn("SavePanelSettingsToKey(tabs[i], tabKey, TRUE)", save_cfg)

        load_cfg = body("mainwnd2.cpp", "void CMainWindow::LoadPanelConfig(")
        self.assertIn("GetValue(groupKey, PANEL_TABGROUPACTIVE_REG, REG_BINARY", load_cfg)
        self.assertIn("LoadPanelTabHistoryId(panel, tabKey)", load_cfg)
        # Groups load before the per-tab loop so tab group ids resolve.
        self.assertLess(load_cfg.index("PANEL_TABGROUPS_REG"), load_cfg.index("PANEL_TABCOUNT_REG"))
        # Legacy interleaving is coalesced without interpreting the saved active index twice.
        self.assertLess(load_cfg.index("activePanel = localTabs[activeIndex]"),
                        load_cfg.rindex("NormalizePanelTabGroupOrder(side)"))
        switch = body("mainwnd3.cpp", "void CMainWindow::SwitchPanelTab(")
        self.assertIn("group->ActiveTabId = panel->GetHistoryTabId()", switch)

    def test_group_commands_and_context_menu_exist(self):
        mainwnd = source("mainwnd3.cpp")
        for cmd in (
            "CommandCreateTabGroup",
            "CommandRenameTabGroup",
            "CommandSetTabGroupColor",
            "CommandCloseTabGroup",
        ):
            self.assertIn(cmd, mainwnd)
        self.assertIn("CM_TABGROUP_CREATE", mainwnd)
        self.assertIn("CM_TABGROUP_ADD_TO_BASE", mainwnd)

    def test_groups_coexist_with_project_workspace(self):
        # Changing membership or transferring a range is not a workspace change.
        move = body("mainwnd3.cpp", "bool CMainWindow::MovePanelTabToModelPosition(")
        self.assertIn("SetTabGroupId", move)
        transfer = body("mainwnd3.cpp", "int CMainWindow::TransferPanelTabRange(")
        for path in (move, transfer):
            self.assertNotRegex(path, r"(?:Set|Clear)ProjectWorkspace")

    def test_lock_in_any_member_prevents_moving_the_group(self):
        update_drag = body("tabwnd.cpp", "void CTabWindow::UpdateDragTracking(")
        self.assertLess(update_drag.index("!MainWindow->CanMovePanelTabGroup(Side, DragSourceGroupId)"),
                        update_drag.index("OnPanelTabDragStarted"))
        drop = body("mainwnd3.cpp", "bool CMainWindow::TryCompletePanelTabGroupDrag(")
        self.assertLess(drop.index("!CanMovePanelTabGroup(side, groupId)"), drop.index("ResolvePanelTabStripDrop("))
        check = body("mainwnd3.cpp", "bool CMainWindow::CanMovePanelTabGroup(")
        self.assertIn("state.MemberCount != 0 && state.LockedCount == 0", check)

        lock = body("mainwnd3.cpp", "void CMainWindow::SetPanelTabLockState(")
        self.assertIn("UpdatePanelTabGroupChipTitle(side, *group)", lock)
        self.assertNotIn("SwitchPanelTab", lock)
        bulk = body("mainwnd3.cpp", "void CMainWindow::SetPanelTabGroupLockState(")
        self.assertIn("GetPanelTabGroupRange(side, groupId, first, end)", bulk)
        self.assertIn("GetPanelTabAt(side, i)->SetTabLocked(locked)", bulk)
        self.assertNotIn("SwitchPanelTab", bulk)

    def test_group_close_uses_normal_locked_tab_guards_and_keeps_reopen_order(self):
        menu = body("mainwnd3.cpp", "void CMainWindow::OnPanelTabGroupChipContextMenu(")
        self.assertIn("IDS_MENU_TABGROUP_CLOSE, state.ClosableCount > 0", menu)
        self.assertIn("IDS_MENU_TABGROUP_LOCK, state.LockedCount < state.MemberCount", menu)
        self.assertIn("IDS_MENU_TABGROUP_UNLOCK, state.LockedCount > 0", menu)
        close_group = body("mainwnd3.cpp", "void CMainWindow::CommandCloseTabGroup(")
        self.assertIn("IDS_TABGROUP_CLOSE_CONFIRM", close_group)
        self.assertIn("MB_YESNO", close_group)
        self.assertIn("!= IDYES", close_group)
        self.assertLess(close_group.index("SalMessageBox("), close_group.index("for (int i = end - 1; i >= first; --i)"))
        self.assertIn("for (int i = end - 1; i >= first; --i)", close_group)
        self.assertIn("FindPanelTabByStableId(this, side, tabId)", close_group)
        self.assertIn("ClosePanelTab(panel)", close_group)

        wndproc = body("tabwnd.cpp", "LRESULT CTabWindow::WindowProc(")
        middle_click = wndproc[wndproc.index("case WM_MBUTTONDOWN:"):wndproc.index("case WM_LBUTTONDBLCLK:")]
        self.assertIn("IsChipIndex(hit)", middle_click)
        self.assertIn("CommandCloseTabGroup(Side, MainWindow->GetPanelTabGroupIdAt(Side, hit))", middle_click)

        close = body("mainwnd3.cpp", "void CMainWindow::ClosePanelTab(")
        snapshot = close.index("RememberClosedTab(side, panel, index)")
        self.assertLess(close.index("if (storeForReopen && panel->IsTabLocked())"), snapshot)
        self.assertLess(snapshot, close.index("tabs.Detach(index)"))
        remember = body("mainwnd3.cpp", "void CMainWindow::RememberClosedTab(")
        self.assertIn("info.Group = *group", remember)
        self.assertIn("info.GroupMemberIndex = insertIndex - first", remember)
        reopen = body("mainwnd3.cpp", "bool CMainWindow::CommandReopenClosedTab(")
        add = reopen.index("AddPanelTab(side, insertIndex, groupId)")
        self.assertLess(reopen.index("insertIndex = first + min(entry.GroupMemberIndex, end - first)"), add)
        self.assertLess(reopen.index("GetPanelTabGroups(side).push_back(entry.Group)"), add)

    def test_group_strings_are_localized_in_every_language(self):
        catalogs = sorted((ROOT.parent / "translations").glob("*/salamand.slt"))
        self.assertTrue(catalogs, "No language catalogs found")
        for slt in catalogs:
            text = slt.read_text(encoding="utf-8-sig")
            with self.subTest(catalog=slt.parent.name):
                self.assertTrue(text.startswith("[EXPORTINFO]"))
                for sid in (15130, 15131, 15132, *range(15136, 15146)):
                    self.assertEqual(len(re.findall(rf'(?m)^{sid},1,"[^\n]+"$', text)), 1)
                self.assertNotRegex(text, r"(?m)^1513[345],")

        czech = (ROOT.parent / "translations" / "czech" / "salamand.slt").read_text(encoding="utf-8-sig")
        self.assertRegex(czech, r'(?m)^15145,1,"Zavřít tuto skupinu karet\? Uzamčené nebo právě používané karty zůstanou otevřené\."$')

    def test_cross_side_drop_assigns_the_destination_group_before_rebuild(self):
        complete = body("mainwnd3.cpp", "bool CMainWindow::TryCompletePanelTabDrag(")
        self.assertIn("ResolvePanelTabStripDrop(screenPt, true, targetSide, insertIndex, dropGroup)", complete)
        self.assertIn("MovePanelTabToModelPosition(side, index, insertIndex, dropGroup)", complete)
        self.assertIn("CommandMoveTabToOtherSide(side, index, insertIndex, &dropGroup)", complete)
        cross = body("mainwnd3.cpp", "int CMainWindow::CommandMoveTabToOtherSide(CPanelSide side, int index,")
        self.assertIn("dropGroup != NULL ? *dropGroup : panel->GetTabGroupId()", cross)
        transfer = body("mainwnd3.cpp", "int CMainWindow::TransferPanelTabRange(")
        insert = transfer.index("targetTabs.Insert(insertIndex, fromTabs.GetData() + first, count)")
        detach = transfer.index("fromTabs.Detach(first, count)")
        self.assertLess(insert, detach)
        self.assertLess(detach, transfer.index("panel->SetTabGroupId(destinationGroup)"))
        self.assertLess(transfer.index("panel->SetTabGroupId(destinationGroup)"),
                        transfer.index("RebuildPanelTabs(targetSide)"))

    def test_chip_does_not_get_a_member_tooltip_or_close_button(self):
        tooltip = body("tabwnd.cpp", "void CTabWindow::ShowTabToolTip(")
        self.assertIn("IsChipIndex(tabIndex)", tooltip)
        resolve = body("tabwnd.cpp", "bool CTabWindow::TryResolveTabColor(")
        self.assertIn("IsChipIndex(index)", resolve)
        close = body("tabwnd.cpp", "bool CTabWindow::ShouldShowCloseButton(")
        self.assertIn("IsChipIndex(tabIndex)", close)


if __name__ == "__main__":
    unittest.main()
