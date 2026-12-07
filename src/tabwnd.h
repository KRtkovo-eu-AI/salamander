// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | 2026-12-07 | Expose the left-side group menu button hit area. | Keep menu interaction aligned with the group icon. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Track group-button drags, explicit drop placements and overflow scrolling. | Keep group joins distinct from insertion beside a button, including on long strips. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Share strip hit testing across drag sources. | Resolve drag targets before editing the tab model. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Add a dedicated group-chip arrow button. | Open the group tab menu without toggling its collapsed state. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Support stackable-tab group chips in the tab strip. | Render collapsible group headers and route chip clicks. | | openai/gpt-6-luna-pro |
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-05 | Paint and hit-test custom-height tab items using the full row. | Keep visuals and interaction aligned without changing native item metrics. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Add tab-item height updates alongside DPI resources. | Keep custom button sizing synchronized with the tab bar and monitor DPI. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Cache the primary tab's hand icon by size and appearance. | Keep SVG rendering correct when DPI or theme changes. | | openai/gpt-6-luna-pro |
// | 2026-11-04 | Always scroll the selected tab into view when it is clipped. | Startup cleared the one-shot pending flag while the first tab was still visible, so a later active overflow tab stayed hidden. | | Composer |
// | 2026-11-04 | Fix first-launch "+" selection and startup overflow scroll-to-active tab. | Clean default config left the new-tab button selected, and initial overflow positioning cleared its pending flag before the selected tab was actually visible. | | Composer |

#pragma once

#include <vector>

//
// ****************************************************************************

class CMainWindow;
enum CPanelSide;

struct STabStripDropTarget
{
    enum class Placement { Before, After, IntoGroup };
    int Index = -1;
    Placement Position = Placement::Before;
};

class CTabWindow : public CWindow
{
public:
    CTabWindow(CMainWindow* mainWindow, CPanelSide side);
    ~CTabWindow();

    BOOL Create(HWND parent, int controlID);
    void DestroyWindow();
    int GetNeededHeight() const;

    int AddTab(int index, const wchar_t* text, LPARAM data);
    void RemoveTab(int index);
    void RemoveAllTabs();
    void SetTabText(int index, const wchar_t* text);
    void SetCurSel(int index);
    bool EnsureSelectedTabVisible();
    int GetCurSel() const;
    int GetTabCount() const;
    LPARAM GetItemData(int index) const;
    int HitTest(POINT pt) const;
    BOOL HandleNotify(LPNMHDR nmhdr, LRESULT& result);

    void SetTabColor(int index, COLORREF color);
    void ClearTabColor(int index);

    bool IsPointOverStrip(POINT screenPt) const;
    STabStripDropTarget ComputeExternalDropTarget(POINT screenPt, bool allowGroupJoin) const;
    void UpdateExternalDragFeedback(const STabStripDropTarget& target, POINT screenPt);
    void ClearExternalDragFeedback();

    CPanelSide GetSide() const { return Side; }

    void RefreshLayout();
    void RefreshDPIResources();

    HWND GetTabToolTip() const { return HTabTipWnd; }

    // Sentinel lParam identifying a group chip item (never a real panel ptr).
    static constexpr LPARAM GroupChipParam = (LPARAM)-2;
    bool IsChipIndex(int index) const;
    // Translate a tab-control display hit index to a model tab index, or -1 for
    // chips / the new-tab button / out-of-range.
    int GetModelHitIndex(int displayHit) const;

protected:
    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    void EnsureSelection();
    void EnsureInitialSelectedTabVisible();
    void RequestEnsureSelectedTabVisible();
    bool IsSelectedTabInView() const;
    bool GetSelectedTabVisibleRect(RECT& visibleRect) const;
    void EnsureNewTabButton();
    int GetConfiguredHeight() const;
    bool GetTabItemDisplayRect(int index, RECT& rect) const;
    int GetDisplayedTabCount() const;
    int GetNewTabButtonIndex() const;
    BOOL IsNewTabButtonIndex(int index) const;
    void UpdateNewTabButtonWidth();
    void UpdateOverflowButtonColors();
    bool IsReorderableIndex(int index) const;
    void StartDragTracking(int index, const POINT& pt);
    void UpdateDragTracking(const POINT& pt);
    void FinishDragTracking(const POINT& pt);
    void CancelDragTracking();
    void SetInsertMark(const STabStripDropTarget& target);
    void ClearInsertMark();
    void UpdateInsertMarkRect();
    void PaintDragIndicator(HDC hdc) const;
    HWND FindDragOverflowButton(POINT screenPt, int& direction) const;
    void ScrollDragOverflow();
    void StopDragScroll();
    void InvalidateTab(int index);
    void ExpandSelectedTabRect(RECT& rect) const;
    bool HandleMouseWheel(WPARAM wParam);
    void ScrollTabsByWheelSteps(int steps);
    void ShowTabToolTip(int tabIndex);
    void HideTabToolTip();
    void EnsureTabTipWnd();
    void RefreshTabToolTipFont();
    void RefreshPrimaryTabIcon();

    struct STabColor
    {
        bool Valid;
        COLORREF Color;
    };

    void EnsureTabColorCapacity();
    void InsertTabColorSlot(int index, int currentCount);
    void RemoveTabColorSlot(int index);
    STabColor* GetTabColor(int index);
    const STabColor* GetTabColor(int index) const;
    bool TryResolveTabColor(int index, COLORREF& color) const;
    void PaintWithBase(HDC hdc, const RECT* clipRect, bool paintTabs, bool paintIndicator);
    bool PaintBuffered(HDC targetDC, const RECT& updateRect, bool paintTabs, bool paintIndicator);
    void PaintCustomTabs(HDC hdc, const RECT* clipRect);
    void DrawColoredTab(HDC hdc, const RECT& itemRect, const wchar_t* text, COLORREF baseColor,
                        bool selected, bool hot, bool hasFocus, bool hasCustomColor,
                        int tabIndex, int selectedIndex, HBITMAP leadingIcon,
                        int leadingIconSize) const;

    CMainWindow* MainWindow;
    CPanelSide Side;
    int ControlID;
    int SuppressSelectionNotifications;
    bool DragTracking;
    bool Dragging;
    POINT DragStartPoint;
    int DragSourceModelIndex;
    ULONGLONG DragSourceTabId;
    GUID DragSourceGroupId = {};
    STabStripDropTarget DragInsertMark;
    RECT DragIndicatorRect;
    bool DragIndicatorVisible;
    bool DragScrollTimerActive = false;

    int LastClickedIndex;
    bool LastClickWasSelected;
    int MouseWheelAccumulator;
    bool InitialEnsureSelectedTabVisiblePending;
    int EnsureVisibleRetryCount;

    std::vector<STabColor> TabColors;

    HWND HTabTipWnd;
    HFONT HTabTipFont;
    UINT TabTipDPI;
    int TabTipTabIndex;
    int TabTipHoverIndex;
    bool TabTipTracking;

    int CloseButtonHoverIndex;
    int GroupMenuButtonHoverIndex;
    int GroupMenuButtonPressedIndex;
    bool GroupMenuButtonPressedInside;
    HFONT HDPIFont;
    HFONT HDPIFontBold;
    int DPIFontHeight;
    int CustomHeightHoverIndex;
    HBITMAP HPrimaryTabIcon;
    int PrimaryTabIconSize;
    bool PrimaryTabIconDarkMode;
    bool PrimaryTabIconCacheValid;

    RECT GetTabCloseButtonRect(const RECT& tabRect) const;
    RECT GetTabGroupMenuButtonRect(const RECT& tabRect) const;
    bool ShouldShowCloseButton(int tabIndex, int selectedIndex) const;
};
