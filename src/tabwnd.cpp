// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | 2026-12-07 | Close a tab group on middle-click. | Match the normal tab-button gesture and route it through group confirmation. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-07 | Point the tab-group menu arrow downward. | Match the arrow direction to its dropdown menu. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Keep locked groups selectable but block dragging their members as a unit. | Respect tab locks on both strips. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Drag group buttons, scroll over overflow arrows, and distinguish join/insertion feedback. | Reach any position in either strip while dropping into a group only over the button body. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Mark group buttons with a stack icon and recognize exact drop hits. | Distinguish groups in the strip and drop onto the intended group or standalone slot. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Clarify group-chip activation. | A chip opens its remembered member without expanding the strip. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Draw and handle the group-chip arrow sub-button. | Open group members without toggling the chip, including custom-height tabs. | | openai/gpt-6-luna-pro |
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-05 | Treat the full custom-height tab strip as a client hit area. | Forward clicks below native tab-item bounds to custom tab interaction. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Handle custom-height tab clicks across the full button row. | The native tab hit region can be shorter than the custom-painted item. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Draw custom-height tabs at the resized control height. | Avoid native vertical-padding quirks and center captions within the visible buttons. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Fill custom-height tab buttons and center their captions. | Keep native items aligned with the resized strip instead of leaving a gap above the directory line. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Make custom tab heights map monotonically to item and strip sizes. | Avoid feedback from native tab rectangles causing height plateaus and reversals. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Set tab-button padding and bar height from the custom dp value. | Scale the whole row per monitor while leaving the native height as the default. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Reserve enough width for the primary-tab hand icon. | Keep short path captions readable instead of squeezing them into the former flag-sized slot. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Render the primary panel tab with the Salamander hand SVG. | Reuse the light/dark artwork and reserve space for its caption. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Render and route stackable-tab group chips. | Draw collapsible group headers and toggle groups on chip click. | | openai/gpt-6-luna-pro |
// | 2026-11-04 | Always scroll the selected tab into view when it is clipped. | Startup cleared the one-shot pending flag while the first tab was still visible, so a later active overflow tab stayed hidden. | | Composer |
// | 2026-11-04 | Fix first-launch "+" selection and startup overflow scroll-to-active tab. | Clean default config left the new-tab button selected, and initial overflow positioning cleared its pending flag before the selected tab was actually visible. | | Composer |

#include "precomp.h"
#include "common/winlibdpi.h"

#include <commctrl.h>
#include <algorithm>
#include <string>

#include "tabwnd.h"
#include "mainwnd.h"
#include "fileswnd.h"
#include "consts.h"
#include "darkmode.h"
#include "svg.h"

#ifndef TCM_SETCURFOCUS
#define TCM_SETCURFOCUS (TCM_FIRST + 48)
#endif

#ifndef TCIS_BUTTONPRESSED
#define TCIS_BUTTONPRESSED 0x0001
#endif

#ifndef TCIS_HIGHLIGHTED
#define TCIS_HIGHLIGHTED 0x0002
#endif

//
// ****************************************************************************
// CTabWindow
//

namespace
{
    constexpr LPARAM kNewTabButtonParam = static_cast<LPARAM>(-1);
    constexpr wchar_t kTabWidthPaddingChar = L'\x2007';
    const wchar_t kPrimaryTabIconTextPlaceholder[] = L"\u2003 ";
    const wchar_t kNewTabButtonText[] = L"+";
    const wchar_t kEllipsisText[] = L"...";
    constexpr int kGroupIconSizeDip = 14;
    constexpr int kGroupIconGapDip = 4;
    constexpr int kGroupDropEdgeDip = 6;

    STabStripDropTarget::Placement GetTabHitDropPlacement(int index, const RECT& rect, int x, bool allowJoin, int edgeWidth)
    {
        using Placement = STabStripDropTarget::Placement;
        if (index == 0)
            return Placement::After; // the primary tab stays first
        const int width = rect.right - rect.left;
        const int edge = min(edgeWidth, width / 4);
        if (allowJoin && x >= rect.left + edge && x < rect.right - edge)
            return Placement::IntoGroup;
        return x < rect.left + width / 2 ? Placement::Before : Placement::After;
    }

    COLORREF BlendColor(COLORREF from, COLORREF to, int weight)
    {
        if (weight < 0)
            weight = 0;
        if (weight > 256)
            weight = 256;
        int inv = 256 - weight;
        int r = (GetRValue(from) * inv + GetRValue(to) * weight + 128) >> 8;
        int g = (GetGValue(from) * inv + GetGValue(to) * weight + 128) >> 8;
        int b = (GetBValue(from) * inv + GetBValue(to) * weight + 128) >> 8;
        return RGB(r, g, b);
    }

    COLORREF LightenColor(COLORREF color, int weight)
    {
        return BlendColor(color, RGB(255, 255, 255), weight);
    }

    COLORREF DarkenColor(COLORREF color, int weight)
    {
        return BlendColor(color, RGB(0, 0, 0), weight);
    }

    bool IsColorDark(COLORREF color)
    {
        int luminance = 30 * GetRValue(color) + 59 * GetGValue(color) + 11 * GetBValue(color);
        return luminance < 128 * 100;
    }

    class CSelChangeGuard
    {
    public:
        explicit CSelChangeGuard(int& counter) : Counter(counter)
        {
            ++Counter;
        }

        ~CSelChangeGuard()
        {
            --Counter;
        }

    private:
        int& Counter;
    };

    int ComputeNewTabMinWidth(HWND hwnd)
    {
        if (hwnd == NULL)
            return 0;

        int minWidth = 0;
        HDC hdc = GetDC(hwnd);
        if (hdc != NULL)
        {
            HFONT oldFont = NULL;
            HFONT font = (HFONT)SendMessage(hwnd, WM_GETFONT, 0, 0);
            if (font != NULL)
                oldFont = (HFONT)SelectObject(hdc, font);
            SIZE size = {0, 0};
            if (GetTextExtentPoint32W(hdc, kNewTabButtonText, _countof(kNewTabButtonText) - 1, &size))
                minWidth = size.cx;
            TEXTMETRIC tm;
            int fontHeight = GetTextMetrics(hdc, &tm) ? tm.tmHeight : EnvFontCharHeight;
            if (oldFont != NULL)
                SelectObject(hdc, oldFont);
            ReleaseDC(hwnd, hdc);
            if (minWidth <= 0)
                minWidth = fontHeight;
            int padding = fontHeight / 2;
            if (padding < 4)
                padding = 4;
            return minWidth + padding;
        }
        return EnvFontCharHeight + max(4, EnvFontCharHeight / 2);
    }

    void TrimTabWidthPadding(std::wstring& text)
    {
        while (!text.empty() && text[text.length() - 1] == kTabWidthPaddingChar)
            text.erase(text.length() - 1);
    }

    std::wstring EllipsizeTextToWidth(const std::wstring& text, HDC hdc, int maxWidth)
    {
        if (maxWidth <= 0)
            return std::wstring(kEllipsisText, kEllipsisText + _countof(kEllipsisText) - 1);
        if (text.empty())
            return text;

        SIZE textSize = {0, 0};
        if (!GetTextExtentPoint32W(hdc, text.c_str(), (int)text.length(), &textSize))
            return text;
        if (textSize.cx <= maxWidth)
            return text;

        SIZE ellipsisSize = {0, 0};
        if (!GetTextExtentPoint32W(hdc, kEllipsisText, _countof(kEllipsisText) - 1, &ellipsisSize))
            ellipsisSize.cx = 0;
        if (ellipsisSize.cx > maxWidth)
            return std::wstring(kEllipsisText, kEllipsisText + _countof(kEllipsisText) - 1);

        int low = 0;
        int high = (int)text.length();
        std::wstring best(kEllipsisText, kEllipsisText + _countof(kEllipsisText) - 1);
        while (low <= high)
        {
            int rawMid = (low + high) / 2;
            int mid = rawMid;
            if (mid > 0)
            {
                wchar_t ch = text[mid - 1];
                if (ch >= 0xD800 && ch <= 0xDBFF)
                    mid--;
            }

            std::wstring candidate;
            if (mid <= 0)
                candidate.assign(kEllipsisText, kEllipsisText + _countof(kEllipsisText) - 1);
            else
            {
                candidate.assign(text, 0, mid);
                candidate.append(kEllipsisText, kEllipsisText + _countof(kEllipsisText) - 1);
            }

            SIZE candidateSize = {0, 0};
            if (!GetTextExtentPoint32W(hdc, candidate.c_str(), (int)candidate.length(), &candidateSize))
            {
                high = mid - 1;
                continue;
            }

            if (candidateSize.cx <= maxWidth)
            {
                best = candidate;
                low = rawMid + 1;
            }
            else
                high = rawMid - 1;
        }

        return best;
    }

    std::wstring EllipsizeGroupLabel(const std::wstring& text, HDC hdc, int maxWidth)
    {
        // The final parenthesized count must survive truncation of the name/title.
        const size_t suffix = text.rfind(L" (");
        if (suffix == std::wstring::npos)
            return EllipsizeTextToWidth(text, hdc, maxWidth);
        const std::wstring count = text.substr(suffix);
        SIZE countSize = {};
        if (!GetTextExtentPoint32W(hdc, count.c_str(), (int)count.size(), &countSize))
            return EllipsizeTextToWidth(text, hdc, maxWidth);
        SIZE ellipsisSize = {};
        GetTextExtentPoint32W(hdc, kEllipsisText, _countof(kEllipsisText) - 1, &ellipsisSize);
        if (countSize.cx + ellipsisSize.cx > maxWidth)
            return count.substr(1);
        return EllipsizeTextToWidth(text.substr(0, suffix), hdc, maxWidth - countSize.cx) + count;
    }

    void DrawTabGroupIcon(HDC hdc, int x, int y, int size, COLORREF color)
    {
        const int offset = max(2, size / 4);
        HPEN pen = CreatePen(PS_SOLID, 1, color);
        if (pen == NULL)
            return;
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        if (oldPen != NULL && oldPen != HGDI_ERROR)
        {
            // The back tab is visible above and to the right of the front tab.
            const POINT back[] = {{x + offset, y + offset - 1}, {x + offset, y},
                                  {x + size - 1, y}, {x + size - 1, y + size - offset - 1},
                                  {x + size - offset - 1, y + size - offset - 1}};
            const POINT front[] = {{x, y + offset}, {x + size - offset - 1, y + offset},
                                   {x + size - offset - 1, y + size - 1}, {x, y + size - 1},
                                   {x, y + offset}};
            Polyline(hdc, back, _countof(back));
            Polyline(hdc, front, _countof(front));
            SelectObject(hdc, oldPen);
        }
        DeleteObject(pen);
    }
}

static char g_TabTipText[MAX_PATH] = "";
static bool g_TabTipClassRegistered = false;
static const UINT_PTR kTabTipTimerId = 1001;
static const UINT_PTR kEnsureVisibleTimerId = 1002;
static const UINT_PTR kDragScrollTimerId = 1003;
static const int kTabTipDelayMs = 500;
static const int kEnsureVisibleTimerDelayMs = 50;
static const int kEnsureVisibleTimerMaxRetries = 20;
static const int kDragScrollDelayMs = 180;
static const UINT WM_USER_ENSURE_SELECTED_TAB_VISIBLE = WM_APP + 321;


static LRESULT CALLBACK TabTipWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SETFONT:
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)wParam);
        if (lParam != 0)
            InvalidateRect(hWnd, NULL, TRUE);
        return 0;

    case WM_GETFONT:
        return GetWindowLongPtr(hWnd, GWLP_USERDATA);

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);
        FillRect(hdc, &rc, (HBRUSH)(COLOR_INFOBK + 1));
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, GetSysColor(COLOR_INFOTEXT));
        HFONT font = (HFONT)GetWindowLongPtr(hWnd, GWLP_USERDATA);
        if (font == NULL)
            font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        HFONT hOldFont = (HFONT)SelectObject(hdc, font);
        DrawText(hdc, g_TabTipText, -1, &rc, DT_CENTER | DT_VCENTER | DT_NOPREFIX | DT_SINGLELINE);
        SelectObject(hdc, hOldFont);
        EndPaint(hWnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    }
    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

CTabWindow::CTabWindow(CMainWindow* mainWindow, CPanelSide side)
#ifndef _UNICODE
    : CWindow(ooStatic, TRUE)
#else
    : CWindow(ooStatic)
#endif
{
    CALL_STACK_MESSAGE_NONE
    MainWindow = mainWindow;
    Side = side;
    ControlID = 0;
    SuppressSelectionNotifications = 0;
    DragTracking = false;
    Dragging = false;
    DragStartPoint.x = 0;
    DragStartPoint.y = 0;
    DragSourceModelIndex = -1;
    DragSourceTabId = 0;
    SetRectEmpty(&DragIndicatorRect);
    DragIndicatorVisible = false;
    LastClickedIndex = -1;
    LastClickWasSelected = false;
    MouseWheelAccumulator = 0;
    InitialEnsureSelectedTabVisiblePending = true;
    EnsureVisibleRetryCount = 0;
    HTabTipWnd = NULL;
    HTabTipFont = NULL;
    TabTipDPI = 0;
    TabTipTabIndex = -1;
    TabTipHoverIndex = -1;
    TabTipTracking = false;
    CloseButtonHoverIndex = -1;
    GroupArrowHoverIndex = -1;
    GroupArrowPressedIndex = -1;
    GroupArrowPressedInside = false;
    HDPIFont = NULL;
    HDPIFontBold = NULL;
    DPIFontHeight = 0;
    CustomHeightHoverIndex = -1;
    HPrimaryTabIcon = NULL;
    PrimaryTabIconSize = 0;
    PrimaryTabIconDarkMode = false;
    PrimaryTabIconCacheValid = false;
}

CTabWindow::~CTabWindow()
{
    CALL_STACK_MESSAGE1("CTabWindow::~CTabWindow()");
    DestroyWindow();
    if (HDPIFont != NULL)
        HANDLES(DeleteObject(HDPIFont));
    if (HDPIFontBold != NULL)
        HANDLES(DeleteObject(HDPIFontBold));
    if (HTabTipFont != NULL)
        HANDLES(DeleteObject(HTabTipFont));
    if (HPrimaryTabIcon != NULL)
        HANDLES(DeleteObject(HPrimaryTabIcon));
}

void CTabWindow::RequestEnsureSelectedTabVisible()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return;

    PostMessage(HWindow, WM_USER_ENSURE_SELECTED_TAB_VISIBLE, 0, 0);

    // Layout and TCM_SETITEM during startup can reset the native scroll after an
    // earlier successful ensure. Keep retrying briefly until the selected tab
    // stays fully in view (or we give up after a short settle window).
    EnsureVisibleRetryCount = 0;
    KillTimer(HWindow, kEnsureVisibleTimerId);
    SetTimer(HWindow, kEnsureVisibleTimerId, kEnsureVisibleTimerDelayMs, NULL);
}

BOOL CTabWindow::Create(HWND parent, int controlID)
{
    CALL_STACK_MESSAGE_NONE
    ControlID = controlID;
    DWORD style = WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | TCS_TABS | TCS_FOCUSNEVER;
#ifndef _UNICODE
    HWND hwnd = CreateExW(0, WC_TABCONTROLW, L"", style, 0, 0, 0, 0, parent,
                          (HMENU)(INT_PTR)controlID, HInstance, this);
#else
    HWND hwnd = CreateEx(0, WC_TABCONTROL, "", style, 0, 0, 0, 0, parent,
                         (HMENU)(INT_PTR)controlID, HInstance, this);
#endif
    if (hwnd == NULL)
        return FALSE;
    DarkModePreserveCustomTabControl(HWindow);
    RefreshDPIResources();

    EnsureNewTabButton();
    return TRUE;
}

void CTabWindow::DestroyWindow()
{
    CALL_STACK_MESSAGE_NONE
    KillTimer(HWindow, kTabTipTimerId);
    KillTimer(HWindow, kEnsureVisibleTimerId);
    StopDragScroll();
    HideTabToolTip();
    if (HTabTipWnd != NULL)
    {
        ::DestroyWindow(HTabTipWnd);
        HTabTipWnd = NULL;
    }
    if (HWindow != NULL)
    {
        HWND hwnd = HWindow;
        DetachWindow();
        ::DestroyWindow(hwnd);
    }
}

int CTabWindow::GetNeededHeight() const
{
    CALL_STACK_MESSAGE_NONE
    if (Configuration.TabButtonCustomHeight > 0)
        return GetConfiguredHeight();

    int fontHeight = DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight;
    int verticalPadding = fontHeight / 8;
    if (verticalPadding < 2)
        verticalPadding = 2;
    return fontHeight + 2 * verticalPadding;
}

int CTabWindow::GetConfiguredHeight() const
{
    if (Configuration.TabButtonCustomHeight > 0)
        return WinLibDPIFromLogical(HWindow, Configuration.TabButtonCustomHeight);

    int fontHeight = DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight;
    int verticalPadding = fontHeight / 8;
    if (verticalPadding < 2)
        verticalPadding = 2;
    return fontHeight + 2 * verticalPadding;
}

void CTabWindow::RefreshDPIResources()
{
    RefreshTabToolTipFont();

    LOGFONT lf;
    GetEffectiveDefaultUILogFont(&lf, HWindow);
    HFONT font = HANDLES(CreateFontIndirect(&lf));
    if (font == NULL)
        return;

    lf.lfWeight = FW_BOLD;
    HFONT bold = HANDLES(CreateFontIndirect(&lf));
    if (bold == NULL)
    {
        HANDLES(DeleteObject(font));
        return;
    }

    HDC dc = HANDLES(GetDC(HWindow));
    TEXTMETRIC tm;
    if (dc != NULL)
    {
        HFONT oldFont = (HFONT)SelectObject(dc, font);
        GetTextMetrics(dc, &tm);
        SelectObject(dc, oldFont);
        HANDLES(ReleaseDC(HWindow, dc));
    }
    else
        tm.tmHeight = EnvFontCharHeight;

    SendMessage(HWindow, WM_SETFONT, (WPARAM)font, FALSE);
    if (HDPIFont != NULL)
        HANDLES(DeleteObject(HDPIFont));
    if (HDPIFontBold != NULL)
        HANDLES(DeleteObject(HDPIFontBold));
    HDPIFont = font;
    HDPIFontBold = bold;
    DPIFontHeight = tm.tmHeight;
    RefreshPrimaryTabIcon();
    RefreshLayout();
    InvalidateRect(HWindow, NULL, TRUE);
}

void CTabWindow::RefreshPrimaryTabIcon()
{
    int iconSize = DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight;
    if (iconSize <= 0)
        iconSize = 16;
    bool useDarkMode = Configuration.UseWindowsDarkMode != FALSE;
    if (PrimaryTabIconCacheValid && PrimaryTabIconSize == iconSize &&
        PrimaryTabIconDarkMode == useDarkMode)
        return;

    if (HPrimaryTabIcon != NULL)
    {
        HANDLES(DeleteObject(HPrimaryTabIcon));
        HPrimaryTabIcon = NULL;
    }

    PrimaryTabIconSize = iconSize;
    PrimaryTabIconDarkMode = useDarkMode;
    PrimaryTabIconCacheValid = true;
    RenderSVGIconBitmap("Salamander_hand", iconSize, TRUE, &HPrimaryTabIcon);
}

int CTabWindow::AddTab(int index, const wchar_t* text, LPARAM data)
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return -1;
    TCITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = TCIF_TEXT | TCIF_PARAM;
    item.pszText = const_cast<LPWSTR>(text != NULL ? text : L"");
    item.lParam = data;
    int count = GetTabCount();
    if (index < 0 || index > count)
        index = count;
    int insertIndex = index;
    int newTabIndex = GetNewTabButtonIndex();
    if (newTabIndex >= 0 && insertIndex > newTabIndex)
        insertIndex = newTabIndex;
    int colorIndex = (insertIndex < count) ? insertIndex : count;
    int result;
    {
        CSelChangeGuard guard(SuppressSelectionNotifications);
        result = (int)SendMessageW(HWindow, TCM_INSERTITEMW, insertIndex, (LPARAM)&item);
    }
    if (result < 0)
        return result;
    InsertTabColorSlot(colorIndex, count);
    if (CustomHeightHoverIndex >= insertIndex)
        CustomHeightHoverIndex++;
    if (GroupArrowHoverIndex >= insertIndex)
        GroupArrowHoverIndex++;
    if (GroupArrowPressedIndex >= insertIndex)
        GroupArrowPressedIndex++;
    EnsureNewTabButton();
    SetTabText(insertIndex, text);
    return result;
}

void CTabWindow::RemoveTab(int index)
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow != NULL)
    {
        if (index < 0 || index >= GetTabCount())
            return;
        BOOL removed = FALSE;
        {
            CSelChangeGuard guard(SuppressSelectionNotifications);
            removed = (BOOL)SendMessage(HWindow, TCM_DELETEITEM, index, 0);
        }
        if (removed)
        {
            RemoveTabColorSlot(index);
            if (CustomHeightHoverIndex == index)
                CustomHeightHoverIndex = -1;
            else if (CustomHeightHoverIndex > index)
                CustomHeightHoverIndex--;
            if (CloseButtonHoverIndex == index)
                CloseButtonHoverIndex = -1;
            else if (CloseButtonHoverIndex > index)
                CloseButtonHoverIndex--;
            if (GroupArrowHoverIndex == index)
                GroupArrowHoverIndex = -1;
            else if (GroupArrowHoverIndex > index)
                GroupArrowHoverIndex--;
            if (GroupArrowPressedIndex == index)
            {
                GroupArrowPressedIndex = -1;
                GroupArrowPressedInside = false;
            }
            else if (GroupArrowPressedIndex > index)
                GroupArrowPressedIndex--;
        }
        EnsureNewTabButton();
    }
}

void CTabWindow::RemoveAllTabs()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow != NULL)
    {
        {
            CSelChangeGuard guard(SuppressSelectionNotifications);
            SendMessage(HWindow, TCM_DELETEALLITEMS, 0, 0);
        }
        TabColors.clear();
        CustomHeightHoverIndex = -1;
        CloseButtonHoverIndex = -1;
        GroupArrowHoverIndex = -1;
        GroupArrowPressedIndex = -1;
        GroupArrowPressedInside = false;
        EnsureNewTabButton();
    }
}

void CTabWindow::SetTabText(int index, const wchar_t* text)
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL || index < 0 || index >= GetTabCount())
        return;
    std::wstring desired = (text != NULL) ? text : L"";
    if (index == 0)
        desired.insert(0, kPrimaryTabIconTextPlaceholder);

    int primaryTabExtraPaddingCount = 0;
    int primaryTabExtraPaddingWidth = 0;
    auto setItemText = [&](const std::wstring& value) {
        std::wstring paddedValue = value;
        if (primaryTabExtraPaddingCount > 0)
            paddedValue.append(primaryTabExtraPaddingCount, kTabWidthPaddingChar);

        TCITEMW item;
        ZeroMemory(&item, sizeof(item));
        item.mask = TCIF_TEXT;
        item.pszText = const_cast<LPWSTR>(paddedValue.c_str());
        SendMessageW(HWindow, TCM_SETITEMW, index, (LPARAM)&item);
    };

    int minWidthPx = DipToPixels(Configuration.TabButtonMinWidth);
    int maxWidthPx = DipToPixels(Configuration.TabButtonMaxWidth);

    std::wstring finalText = desired;

    int closeBtnExtraPx = 0;
    if (ShouldShowCloseButton(index, TabCtrl_GetCurSel(HWindow)))
    {
        RECT tabRect;
        if (GetTabItemDisplayRect(index, tabRect))
        {
            RECT closeRect = GetTabCloseButtonRect(tabRect);
            closeBtnExtraPx = (closeRect.right - closeRect.left) + 6;
        }
    }
    const bool isChip = IsChipIndex(index);
    const int groupExtraPx = isChip ? max(14, DipToPixels(18)) + DipToPixels(6) +
                                         DipToPixels(kGroupIconSizeDip) + DipToPixels(kGroupIconGapDip)
                                   : 0;

    HDC hdc = GetDC(HWindow);
    if (hdc == NULL)
    {
        setItemText(finalText);
        EnsureSelectedTabVisible();
        return;
    }
    HFONT oldFont = NULL;
    bool selected = (index == TabCtrl_GetCurSel(HWindow));
    HFONT fontToUse = (selected && HDPIFontBold != NULL) ? HDPIFontBold :
                      (HDPIFont != NULL ? HDPIFont : EnvFont);
    if (fontToUse != NULL)
        oldFont = (HFONT)SelectObject(hdc, fontToUse);

    if (index == 0 && HPrimaryTabIcon != NULL && PrimaryTabIconSize > 0)
    {
        SIZE iconPlaceholderSize = {0, 0};
        SIZE paddingSize = {0, 0};
        if (GetTextExtentPoint32W(hdc, kPrimaryTabIconTextPlaceholder, 1, &iconPlaceholderSize) &&
            GetTextExtentPoint32W(hdc, &kTabWidthPaddingChar, 1, &paddingSize) && paddingSize.cx > 0)
        {
            int extraTextWidth = DipToPixels(4);
            int iconWidthDeficit = PrimaryTabIconSize - iconPlaceholderSize.cx;
            if (iconWidthDeficit > extraTextWidth)
                extraTextWidth = iconWidthDeficit;
            if (extraTextWidth > 0)
            {
                primaryTabExtraPaddingCount = (extraTextWidth + paddingSize.cx - 1) / paddingSize.cx;
                primaryTabExtraPaddingWidth = primaryTabExtraPaddingCount * paddingSize.cx;
                if (maxWidthPx > 0)
                    maxWidthPx += primaryTabExtraPaddingWidth;
            }
        }
    }

    setItemText(finalText);

    int desiredWidth = 0;
    if (!desired.empty())
    {
        SIZE desiredSize = {0, 0};
        if (GetTextExtentPoint32W(hdc, desired.c_str(), (int)desired.length(), &desiredSize))
            desiredWidth = desiredSize.cx;
    }

    RECT rect;
    if (!TabCtrl_GetItemRect(HWindow, index, &rect))
    {
        if (oldFont != NULL)
            SelectObject(hdc, oldFont);
        ReleaseDC(HWindow, hdc);
        EnsureSelectedTabVisible();
        return;
    }
    int currentWidth = rect.right - rect.left;

    if (maxWidthPx > 0 && currentWidth + groupExtraPx > maxWidthPx && !desired.empty())
    {
        int extraWidth = currentWidth - desiredWidth;
        int allowedTextWidth = maxWidthPx - extraWidth - closeBtnExtraPx - groupExtraPx;
        auto ellipsize = [&](int width) {
            return isChip ? EllipsizeGroupLabel(desired, hdc, width) : EllipsizeTextToWidth(desired, hdc, width);
        };
        finalText = ellipsize(allowedTextWidth);

        for (int attempt = 0; attempt < 3; ++attempt)
        {
            setItemText(finalText);
            if (!TabCtrl_GetItemRect(HWindow, index, &rect))
                break;
            currentWidth = rect.right - rect.left;
            if (currentWidth + groupExtraPx <= maxWidthPx)
                break;

            allowedTextWidth -= currentWidth + groupExtraPx - maxWidthPx;
            finalText = ellipsize(allowedTextWidth);
        }
    }

    if (minWidthPx > 0 || closeBtnExtraPx > 0 || isChip)
    {
        int targetWidth = minWidthPx;
        if (isChip)
            targetWidth = max(minWidthPx, currentWidth + groupExtraPx);
        else if (closeBtnExtraPx > 0)
        {
            if (targetWidth <= 0)
                targetWidth = currentWidth + closeBtnExtraPx;
            else
                targetWidth += closeBtnExtraPx;
        }
        if (maxWidthPx > 0 && targetWidth > maxWidthPx)
            targetWidth = maxWidthPx;

        for (int attempt = 0; attempt < 4; ++attempt)
        {
            if (!TabCtrl_GetItemRect(HWindow, index, &rect))
                break;
            currentWidth = rect.right - rect.left;
            if (currentWidth >= targetWidth)
                break;

            SIZE paddingSize = {0, 0};
            if (!GetTextExtentPoint32W(hdc, &kTabWidthPaddingChar, 1, &paddingSize) || paddingSize.cx <= 0)
                break;

            int addCount = (targetWidth - currentWidth + paddingSize.cx - 1) / paddingSize.cx;
            if (addCount <= 0)
                addCount = 1;
            finalText.append(addCount, kTabWidthPaddingChar);
            setItemText(finalText);
        }
    }

    if (oldFont != NULL)
        SelectObject(hdc, oldFont);
    ReleaseDC(HWindow, hdc);
    // TCM_SETITEM on any tab can reset the native overflow scroll position, so
    // always re-check the selected tab — not only when its own title changed.
    EnsureSelectedTabVisible();
    if (!IsSelectedTabInView())
        RequestEnsureSelectedTabVisible();
}

void CTabWindow::SetCurSel(int index)
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow != NULL)
    {
        if (index >= 0 && index < GetTabCount())
        {
            CSelChangeGuard guard(SuppressSelectionNotifications);
            TabCtrl_SetCurSel(HWindow, index);
        }
        // Do not gate this on InitialEnsureSelectedTabVisiblePending. Startup can
        // clear that flag while the first tab is still visible, then select an
        // overflowed active tab afterwards; that later selection must still scroll.
        EnsureSelectedTabVisible();
        RequestEnsureSelectedTabVisible();
    }
}

bool CTabWindow::GetSelectedTabVisibleRect(RECT& visibleRect) const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return false;

    RECT clientRect;
    if (!GetClientRect(HWindow, &clientRect))
        return false;
    if (clientRect.right - clientRect.left <= 0 || clientRect.bottom - clientRect.top <= 0)
        return false;

    visibleRect = clientRect;
    HWND upDown = FindWindowEx(HWindow, NULL, UPDOWN_CLASS, NULL);
    if (upDown == NULL || !IsWindowVisible(upDown))
        return true;

    RECT upDownRect;
    if (!GetWindowRect(upDown, &upDownRect))
        return true;

    POINT pt = {upDownRect.left, upDownRect.top};
    ScreenToClient(HWindow, &pt);
    upDownRect.left = pt.x;
    upDownRect.top = pt.y;
    pt.x = upDownRect.right;
    pt.y = upDownRect.bottom;
    ScreenToClient(HWindow, &pt);
    upDownRect.right = pt.x;
    upDownRect.bottom = pt.y;

    if (upDownRect.left > visibleRect.left && upDownRect.left < visibleRect.right)
        visibleRect.right = upDownRect.left;
    return true;
}

bool CTabWindow::IsSelectedTabInView() const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return false;

    int sel = TabCtrl_GetCurSel(HWindow);
    if (sel < 0 || IsNewTabButtonIndex(sel))
        return false;

    RECT visibleRect;
    if (!GetSelectedTabVisibleRect(visibleRect))
        return false;

    RECT tabRect;
    if (!TabCtrl_GetItemRect(HWindow, sel, &tabRect))
        return false;

    if (tabRect.left >= visibleRect.left && tabRect.right <= visibleRect.right)
        return true;

    // A tab wider than the strip can never be fully contained. Treat it as in
    // view once its left edge sits inside the visible area so startup retry
    // logic can settle instead of oscillating on the overflow arrows forever.
    int visibleWidth = visibleRect.right - visibleRect.left;
    int tabWidth = tabRect.right - tabRect.left;
    return tabWidth > visibleWidth &&
           tabRect.left >= visibleRect.left &&
           tabRect.left < visibleRect.right;
}

void CTabWindow::EnsureInitialSelectedTabVisible()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return;

    // The "+" new-tab button must never remain the selected item.
    EnsureSelection();

    int sel = TabCtrl_GetCurSel(HWindow);
    if (sel < 0 || IsNewTabButtonIndex(sel) || !IsWindowVisible(HWindow))
        return;

    EnsureSelectedTabVisible();
    if (IsSelectedTabInView())
        InitialEnsureSelectedTabVisiblePending = false;
}

bool CTabWindow::EnsureSelectedTabVisible()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return false;

    int sel = TabCtrl_GetCurSel(HWindow);
    if (sel < 0 || IsNewTabButtonIndex(sel))
        return false;

    if (IsSelectedTabInView())
        return true;

    // Ensuring selection can scroll the active tab back into view or grab
    // capture by simulating an arrow click. Neither is wanted during a drag.
    if (DragTracking || (MainWindow != NULL && MainWindow->IsPanelTabDragActive()))
        return false;

    HWND upDown = FindWindowEx(HWindow, NULL, UPDOWN_CLASS, NULL);
    if (upDown == NULL || !IsWindowVisible(upDown) || !IsWindowEnabled(upDown))
        return IsSelectedTabInView();

    CSelChangeGuard guard(SuppressSelectionNotifications);

    // TCM_SETCURFOCUS can move the native tab strip close to the selected tab,
    // but during startup/restored layouts it is not reliable enough by itself.
    SendMessage(HWindow, TCM_SETCURFOCUS, sel, 0);
    if (TabCtrl_GetCurSel(HWindow) != sel)
        TabCtrl_SetCurSel(HWindow, sel);

    if (IsSelectedTabInView())
    {
        UpdateOverflowButtonColors();
        return true;
    }

    RECT upDownClientRect;
    if (!GetClientRect(upDown, &upDownClientRect))
        return IsSelectedTabInView();

    int width = upDownClientRect.right - upDownClientRect.left;
    int height = upDownClientRect.bottom - upDownClientRect.top;
    if (width <= 0 || height <= 0)
        return IsSelectedTabInView();

    int leftArrowX = width / 4;
    int rightArrowX = (3 * width) / 4;
    int arrowY = height / 2;

    // Jump toward the selected tab by clicking the overflow arrows as many times
    // as the up-down position delta requires. Putting the selected index near the
    // first-visible position is much more reliable than inching from tab 0 after
    // startup layouts reset the native scroll.
    LRESULT range = SendMessage(upDown, UDM_GETRANGE, 0, 0);
    short maxPos = (short)LOWORD(range);
    short minPos = (short)HIWORD(range);
    int targetPos = sel;
    if (targetPos > maxPos)
        targetPos = maxPos;
    if (targetPos < minPos)
        targetPos = minPos;

    LRESULT posResult = SendMessage(upDown, UDM_GETPOS, 0, 0);
    int curPos = (short)LOWORD(posResult);
    int jumpDelta = targetPos - curPos;
    if (jumpDelta != 0)
    {
        bool scrollLeft = jumpDelta < 0;
        LPARAM clickPoint = MAKELPARAM(scrollLeft ? leftArrowX : rightArrowX, arrowY);
        int jumpCount = jumpDelta < 0 ? -jumpDelta : jumpDelta;
        for (int i = 0; i < jumpCount; ++i)
        {
            SendMessage(upDown, WM_LBUTTONDOWN, MK_LBUTTON, clickPoint);
            SendMessage(upDown, WM_LBUTTONUP, 0, clickPoint);
        }
        if (TabCtrl_GetCurSel(HWindow) != sel)
            TabCtrl_SetCurSel(HWindow, sel);
    }

    RECT visibleRect;
    if (!GetSelectedTabVisibleRect(visibleRect))
        return IsSelectedTabInView();

    int maxScrollAttempts = GetDisplayedTabCount() * 2;
    if (maxScrollAttempts < 1)
        maxScrollAttempts = 1;

    for (int i = 0; i < maxScrollAttempts; ++i)
    {
        if (IsSelectedTabInView())
            break;

        RECT tabRect;
        if (!TabCtrl_GetItemRect(HWindow, sel, &tabRect))
            break;

        bool scrollLeft = tabRect.left < visibleRect.left;
        LPARAM clickPoint = MAKELPARAM(scrollLeft ? leftArrowX : rightArrowX, arrowY);
        SendMessage(upDown, WM_LBUTTONDOWN, MK_LBUTTON, clickPoint);
        SendMessage(upDown, WM_LBUTTONUP, 0, clickPoint);

        if (TabCtrl_GetCurSel(HWindow) != sel)
            TabCtrl_SetCurSel(HWindow, sel);
    }

    UpdateOverflowButtonColors();
    InvalidateRect(HWindow, NULL, FALSE);
    return IsSelectedTabInView();
}

int CTabWindow::GetCurSel() const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return -1;
    int sel = TabCtrl_GetCurSel(HWindow);
    int newTabIndex = GetNewTabButtonIndex();
    if (newTabIndex >= 0 && sel == newTabIndex)
        return -1;
    return sel;
}

int CTabWindow::GetTabCount() const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return 0;
    int count = GetDisplayedTabCount();
    if (GetNewTabButtonIndex() >= 0)
        count--;
    return count;
}

LPARAM CTabWindow::GetItemData(int index) const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL || index < 0 || index >= GetTabCount())
        return 0;
    TCITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = TCIF_PARAM;
    if (!SendMessageW(HWindow, TCM_GETITEMW, index, (LPARAM)&item))
        return 0;
    return item.lParam;
}

bool CTabWindow::IsChipIndex(int index) const
{
    return GetItemData(index) == GroupChipParam;
}

int CTabWindow::GetModelHitIndex(int displayHit) const
{
    if (displayHit < 0 || MainWindow == NULL)
        return -1;
    if (IsChipIndex(displayHit))
        return -1;
    return MainWindow->GetPanelTabModelIndex(Side, displayHit);
}

int CTabWindow::HitTest(POINT pt) const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return -1;

    if (Configuration.TabButtonCustomHeight <= 0)
    {
        TCHITTESTINFO info;
        ZeroMemory(&info, sizeof(info));
        info.pt = pt;
        return (int)SendMessage(HWindow, TCM_HITTEST, 0, (LPARAM)&info);
    }

    RECT clientRect;
    if (!GetClientRect(HWindow, &clientRect) ||
        pt.x < clientRect.left || pt.x >= clientRect.right ||
        pt.y < clientRect.top || pt.y >= clientRect.bottom)
        return -1;

    HWND upDown = FindWindowEx(HWindow, NULL, UPDOWN_CLASS, NULL);
    if (upDown != NULL && IsWindowVisible(upDown))
    {
        RECT upDownRect;
        POINT screenPt = pt;
        ClientToScreen(HWindow, &screenPt);
        if (GetWindowRect(upDown, &upDownRect) && PtInRect(&upDownRect, screenPt))
            return -1;
    }

    for (int index = 0; index < GetDisplayedTabCount(); ++index)
    {
        RECT itemRect;
        if (TabCtrl_GetItemRect(HWindow, index, &itemRect) &&
            pt.x >= itemRect.left && pt.x < itemRect.right)
        {
            return index;
        }
    }

    return -1;
}

bool CTabWindow::GetTabItemDisplayRect(int index, RECT& rect) const
{
    if (HWindow == NULL || index < 0 || index >= GetDisplayedTabCount() ||
        !TabCtrl_GetItemRect(HWindow, index, &rect))
    {
        return false;
    }

    if (Configuration.TabButtonCustomHeight > 0)
    {
        RECT clientRect;
        if (GetClientRect(HWindow, &clientRect))
        {
            rect.top = clientRect.top;
            rect.bottom = clientRect.bottom;
        }
    }

    return true;
}

BOOL CTabWindow::HandleNotify(LPNMHDR nmhdr, LRESULT& result)
{
    CALL_STACK_MESSAGE_NONE
    if (nmhdr == NULL)
        return FALSE;

    if (nmhdr->hwndFrom != HWindow)
        return FALSE;

    switch (nmhdr->code)
    {
    case TCN_SELCHANGE:
    {
        TabTipHoverIndex = -1;
        KillTimer(HWindow, kTabTipTimerId);
        HideTabToolTip();
        if (SuppressSelectionNotifications > 0)
        {
            result = 0;
            return TRUE;
        }

        // Activating another tab is a selection operation, not a reorder.  Some
        // plug-in panels can run their activation code before the matching
        // button-up is delivered back here, so cancel any pending drag state now
        // to avoid leaving the insert mark painted in the tab bar.
        if (DragTracking)
            CancelDragTracking();
        else
            ClearInsertMark();

        int sel = TabCtrl_GetCurSel(HWindow);
        if (IsNewTabButtonIndex(sel))
        {
            if (MainWindow != NULL)
                MainWindow->CommandNewTab(Side, TRUE);
            result = 0;
            return TRUE;
        }
        if (IsChipIndex(sel))
        {
            // A chip click activates its group's remembered member. The chip is
            // a display projection, not a model tab; normalize selection after routing.
            if (MainWindow != NULL)
                MainWindow->OnPanelTabGroupChipClicked(Side, sel);
            EnsureSelection();
            result = 0;
            return TRUE;
        }
        EnsureSelection();
        if (MainWindow != NULL)
        {
            int current = GetCurSel();
            MainWindow->OnPanelTabSelected(Side, current);
        }
        result = 0;
        return TRUE;
    }

    case NM_RCLICK:
    {
        POINT screen;
        GetCursorPos(&screen);
        if (MainWindow != NULL && MainWindow->ShouldSuppressPanelTabMouseWheelContextMenu(screen))
        {
            result = 0;
            return TRUE;
        }
        POINT client = screen;
        ScreenToClient(HWindow, &client);
        int hit = HitTest(client);
        if (MainWindow != NULL)
        {
            if (hit >= 0 && !IsNewTabButtonIndex(hit) && IsChipIndex(hit))
            {
                MainWindow->OnPanelTabGroupChipContextMenu(Side, hit, screen);
            }
            else if (hit >= 0 && !IsNewTabButtonIndex(hit))
            {
                MainWindow->OnPanelTabContextMenu(Side, hit, screen);
            }
            else
            {
                MainWindow->OnPanelTabNewTabAreaContextMenu(Side, screen);
            }
        }
        result = 0;
        return TRUE;
    }

    }

    return FALSE;
}

void CTabWindow::EnsureSelection()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return;
    if (GetTabCount() <= 0)
        return;

    int sel = TabCtrl_GetCurSel(HWindow);
    int target = -1;
    if (sel < 0)
    {
        target = 0;
    }
    else
    {
        int newTabIndex = GetNewTabButtonIndex();
        if (newTabIndex >= 0 && sel == newTabIndex)
            target = (newTabIndex > 0) ? (newTabIndex - 1) : 0;
    }

    if (target < 0 || target >= GetTabCount())
        return;

    // Use TabCtrl_SetCurSel directly so callers such as EnsureNewTabButton /
    // EnsureInitialSelectedTabVisible do not re-enter SetCurSel.
    CSelChangeGuard guard(SuppressSelectionNotifications);
    TabCtrl_SetCurSel(HWindow, target);
}

void CTabWindow::EnsureNewTabButton()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return;

    int total = GetDisplayedTabCount();
    int newTabIndex = GetNewTabButtonIndex();
    {
        CSelChangeGuard guard(SuppressSelectionNotifications);
        if (newTabIndex >= 0)
        {
            TCITEMW item;
            ZeroMemory(&item, sizeof(item));
            item.mask = TCIF_TEXT;
            item.pszText = const_cast<LPWSTR>(kNewTabButtonText);
            SendMessageW(HWindow, TCM_SETITEMW, newTabIndex, (LPARAM)&item);
        }
        else
        {
            TCITEMW item;
            ZeroMemory(&item, sizeof(item));
            item.mask = TCIF_TEXT | TCIF_PARAM;
            item.pszText = const_cast<LPWSTR>(kNewTabButtonText);
            item.lParam = kNewTabButtonParam;
            SendMessageW(HWindow, TCM_INSERTITEMW, total, (LPARAM)&item);
        }
    }

    UpdateNewTabButtonWidth();
    UpdateOverflowButtonColors();
    // Inserting the "+" button (or a real tab before it) can leave the native
    // tab control's CurSel on "+". That blocks further clicks on "+" because
    // TCN_SELCHANGE does not fire when the selection does not change. Keep a
    // real tab selected whenever one exists.
    EnsureSelection();
}

void CTabWindow::RefreshLayout()
{
    CALL_STACK_MESSAGE_NONE
    UpdateNewTabButtonWidth();
    UpdateOverflowButtonColors();
    EnsureSelectedTabVisible();
    RequestEnsureSelectedTabVisible();
}

void CTabWindow::EnsureTabTipWnd()
{
    CALL_STACK_MESSAGE_NONE
    if (HTabTipWnd != NULL || HWindow == NULL)
        return;

    if (!g_TabTipClassRegistered)
    {
        WNDCLASSEX wc = { sizeof(wc) };
        wc.lpfnWndProc = TabTipWndProc;
        wc.hInstance = HInstance;
        wc.hbrBackground = (HBRUSH)(COLOR_INFOBK + 1);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.lpszClassName = "SalamanderTabTip";
        RegisterClassEx(&wc);
        g_TabTipClassRegistered = true;
    }

    HTabTipWnd = CreateWindowEx(0, "SalamanderTabTip", "",
                                WS_POPUP | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                0, 0, 0, 0,
                                HWindow, NULL, HInstance, NULL);
    if (HTabTipWnd != NULL && HTabTipFont != NULL)
        SendMessage(HTabTipWnd, WM_SETFONT, (WPARAM)HTabTipFont, FALSE);
}

void CTabWindow::RefreshTabToolTipFont()
{
    UINT dpi = WinLibDPIGetWindowDPI(HWindow);
    if (HTabTipFont != NULL && TabTipDPI == dpi)
        return;

    LOGFONT lf;
    BOOL haveFont = TRUE;
    if (DialogFontMode == DIALOG_FONT_DEFAULT)
        haveFont = WinLibDPIGetStatusLogFontForDPI(dpi, &lf);
    else
        GetEffectiveDefaultUILogFont(&lf, HWindow);
    HFONT font = haveFont ? HANDLES(CreateFontIndirect(&lf)) : NULL;
    if (font == NULL)
        return;

    if (HTabTipWnd != NULL)
        SendMessage(HTabTipWnd, WM_SETFONT, (WPARAM)font, FALSE);
    if (HTabTipFont != NULL)
        HANDLES(DeleteObject(HTabTipFont));
    HTabTipFont = font;
    TabTipDPI = dpi;
}

void CTabWindow::ShowTabToolTip(int tabIndex)
{
    CALL_STACK_MESSAGE_NONE
    if (tabIndex < 0 || IsNewTabButtonIndex(tabIndex) || IsChipIndex(tabIndex))
    {
        HideTabToolTip();
        return;
    }
    CFilesWindow* panel = reinterpret_cast<CFilesWindow*>(GetItemData(tabIndex));
    if (panel == NULL)
    {
        HideTabToolTip();
        return;
    }
    char path[MAX_PATH];
    if (!panel->GetGeneralPath(path, MAX_PATH) || path[0] == 0)
    {
        HideTabToolTip();
        return;
    }

    // Store text for the tooltip's WM_PAINT
    lstrcpy(g_TabTipText, path);

    EnsureTabTipWnd();
    if (HTabTipWnd == NULL)
        return;

    RefreshTabToolTipFont();
    HDC hdc = GetDC(HTabTipWnd);
    HFONT oldFont = (HFONT)SelectObject(
        hdc, HTabTipFont != NULL ? HTabTipFont : (HFONT)GetStockObject(DEFAULT_GUI_FONT));
    SIZE sz;
    GetTextExtentPoint32(hdc, path, (int)strlen(path), &sz);
    SelectObject(hdc, oldFont);
    ReleaseDC(HTabTipWnd, hdc);
    UINT dpi = TabTipDPI != 0 ? TabTipDPI : USER_DEFAULT_SCREEN_DPI;
    int w = sz.cx + MulDiv(6, (int)dpi, USER_DEFAULT_SCREEN_DPI);
    int h = sz.cy + MulDiv(4, (int)dpi, USER_DEFAULT_SCREEN_DPI);

    RECT tabRect;
    if (!GetTabItemDisplayRect(tabIndex, tabRect))
    {
        HideTabToolTip();
        return;
    }
    POINT pt = { tabRect.left, tabRect.bottom };
    ClientToScreen(HWindow, &pt);

    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    GetMonitorInfo(hMon, &mi);
    if (pt.x + w > mi.rcWork.right)
        pt.x = mi.rcWork.right - w;
    if (pt.y + h > mi.rcWork.bottom)
    {
        pt.y = tabRect.top;
        ClientToScreen(HWindow, &pt);
        pt.y -= h;
    }

    if (IsWindowVisible(HTabTipWnd))
    {
        SetWindowPos(HTabTipWnd, HWND_TOPMOST, pt.x, pt.y, w, h,
                     SWP_NOACTIVATE);
        InvalidateRect(HTabTipWnd, NULL, TRUE);
    }
    else
    {
        SetWindowPos(HTabTipWnd, HWND_TOPMOST, pt.x, pt.y, w, h,
                     SWP_SHOWWINDOW | SWP_NOACTIVATE);
    }

    TabTipTabIndex = tabIndex;
}

void CTabWindow::HideTabToolTip()
{
    CALL_STACK_MESSAGE_NONE
    if (HTabTipWnd != NULL && IsWindowVisible(HTabTipWnd))
        ShowWindow(HTabTipWnd, SW_HIDE);
    TabTipTabIndex = -1;
}

void CTabWindow::UpdateOverflowButtonColors()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow != NULL)
        DarkModeUpdateTabControlOverflowButtons(HWindow);
}

bool CTabWindow::HandleMouseWheel(WPARAM wParam)
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return false;

    short zDelta = (short)HIWORD(wParam);
    if (zDelta == 0)
        return true;

    if ((zDelta < 0 && MouseWheelAccumulator > 0) ||
        (zDelta > 0 && MouseWheelAccumulator < 0))
    {
        MouseWheelAccumulator = 0;
    }

    MouseWheelAccumulator += zDelta;
    int steps = MouseWheelAccumulator / WHEEL_DELTA;
    if (steps != 0)
    {
        MouseWheelAccumulator -= steps * WHEEL_DELTA;
        ScrollTabsByWheelSteps(steps);
    }

    return true;
}

void CTabWindow::UpdateNewTabButtonWidth()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return;

    int minWidth = ComputeNewTabMinWidth(HWindow);
    if (minWidth > 0)
        TabCtrl_SetMinTabWidth(HWindow, minWidth);
}

int CTabWindow::GetDisplayedTabCount() const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return 0;
    return TabCtrl_GetItemCount(HWindow);
}

int CTabWindow::GetNewTabButtonIndex() const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return -1;
    int total = TabCtrl_GetItemCount(HWindow);
    if (total <= 0)
        return -1;
    TCITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = TCIF_PARAM;
    if (!SendMessageW(HWindow, TCM_GETITEMW, total - 1, (LPARAM)&item))
        return -1;
    if (item.lParam != kNewTabButtonParam)
        return -1;
    return total - 1;
}

BOOL CTabWindow::IsNewTabButtonIndex(int index) const
{
    CALL_STACK_MESSAGE_NONE
    if (index < 0)
        return FALSE;
    int newTabIndex = GetNewTabButtonIndex();
    return newTabIndex >= 0 && index == newTabIndex;
}

bool CTabWindow::IsReorderableIndex(int index) const
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL)
        return false;
    if (index <= 0)
        return false;
    if (IsNewTabButtonIndex(index))
        return false;
    if (IsChipIndex(index))
        return false; // group buttons use their own press and drag path
    if (GetTabCount() <= 1)
        return false;
    TCITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = TCIF_PARAM;
    if (!SendMessageW(HWindow, TCM_GETITEMW, index, (LPARAM)&item))
        return false;
    if (item.lParam == GroupChipParam)
        return false;
    CFilesWindow* panel = reinterpret_cast<CFilesWindow*>(item.lParam);
    if (panel == NULL)
        return false;
    if (panel->IsTabLocked())
        return false;
    return true;
}

void CTabWindow::StartDragTracking(int index, const POINT& pt)
{
    CALL_STACK_MESSAGE_NONE
    if (MainWindow == NULL || HWindow == NULL)
        return;
    const GUID groupId = MainWindow->GetPanelTabGroupIdAt(Side, index);
    const int modelIndex = GetModelHitIndex(index); // -1 for a group button
    CFilesWindow* panel = MainWindow->GetPanelTabAt(Side, modelIndex);
    if (panel == NULL && IsEqualGUID(groupId, GUID{}))
        return;

    // Capture the press so the first move still reaches the strip even if the
    // pointer has already left it when the drag threshold is crossed.
    const ULONGLONG tabId = panel != NULL ? panel->GetPanelTabId() : 0;
    SetCapture(HWindow);
    if (GetCapture() != HWindow)
        return;
    DragTracking = true;
    Dragging = false;
    DragSourceModelIndex = modelIndex;
    DragSourceTabId = tabId;
    DragSourceGroupId = groupId;
    DragStartPoint = pt;
    ClearInsertMark();
}

void CTabWindow::UpdateDragTracking(const POINT& pt)
{
    CALL_STACK_MESSAGE_NONE
    if (!DragTracking || HWindow == NULL || MainWindow == NULL)
        return;

    POINT screenPt = pt;
    ClientToScreen(HWindow, &screenPt);

    if (!Dragging)
    {
        int dx = pt.x - DragStartPoint.x;
        if (dx < 0)
            dx = -dx;
        int dy = pt.y - DragStartPoint.y;
        if (dy < 0)
            dy = -dy;

        int thresholdX = GetSystemMetrics(SM_CXDRAG);
        int thresholdY = GetSystemMetrics(SM_CYDRAG);
        if (thresholdX <= 0)
            thresholdX = 4;
        if (thresholdY <= 0)
            thresholdY = 4;

        if (dx < thresholdX && dy < thresholdY)
            return;
        if (!IsEqualGUID(DragSourceGroupId, GUID{}) && !MainWindow->CanMovePanelTabGroup(Side, DragSourceGroupId))
        {
            CancelDragTracking();
            return;
        }
        Dragging = true;
        MainWindow->OnPanelTabDragStarted(Side, DragSourceModelIndex);
    }
    MainWindow->OnPanelTabDragUpdated(Side, DragSourceModelIndex, screenPt);
}

void CTabWindow::FinishDragTracking(const POINT& pt)
{
    CALL_STACK_MESSAGE_NONE
    if (!DragTracking)
        return;

    const bool wasDragging = Dragging;
    const int sourceModelIndex = DragSourceModelIndex;
    const ULONGLONG sourceTabId = DragSourceTabId;
    const GUID sourceGroupId = DragSourceGroupId;
    // Releasing capture sends WM_CAPTURECHANGED synchronously. Stop tracking
    // first so the notification cannot cancel the pending drop.
    DragTracking = false;
    Dragging = false;
    DragSourceModelIndex = -1;
    DragSourceTabId = 0;
    DragSourceGroupId = GUID{};
    if (HWindow != NULL && GetCapture() == HWindow)
        ReleaseCapture();
    ClearInsertMark();

    if (MainWindow == NULL || HWindow == NULL)
        return;
    if (wasDragging)
    {
        POINT screenPt = pt;
        ClientToScreen(HWindow, &screenPt);
        if (!IsEqualGUID(sourceGroupId, GUID{}))
            MainWindow->TryCompletePanelTabGroupDrag(Side, sourceGroupId, screenPt);
        else
        {
            CFilesWindow* panel = MainWindow->GetPanelTabAt(Side, sourceModelIndex);
            if (panel != NULL && panel->GetPanelTabId() == sourceTabId)
                MainWindow->TryCompletePanelTabDrag(Side, sourceModelIndex, screenPt);
        }
        MainWindow->CancelPanelTabDrag();
    }
    else if (!IsEqualGUID(sourceGroupId, GUID{}))
    {
        const int hit = HitTest(pt);
        if (IsEqualGUID(MainWindow->GetPanelTabGroupIdAt(Side, hit), sourceGroupId))
            MainWindow->OnPanelTabGroupChipClicked(Side, hit);
    }
}

void CTabWindow::CancelDragTracking()
{
    CALL_STACK_MESSAGE_NONE
    if (!DragTracking)
        return;

    const bool wasDragging = Dragging;
    DragTracking = false;
    Dragging = false;
    DragSourceModelIndex = -1;
    DragSourceTabId = 0;
    DragSourceGroupId = GUID{};
    if (HWindow != NULL && GetCapture() == HWindow)
        ReleaseCapture();
    ClearInsertMark();

    if (wasDragging && MainWindow != NULL)
        MainWindow->CancelPanelTabDrag();
}

void CTabWindow::SetInsertMark(const STabStripDropTarget& target)
{
    CALL_STACK_MESSAGE_NONE
    DragInsertMark = target;
    UpdateInsertMarkRect();
}

void CTabWindow::ClearInsertMark()
{
    SetInsertMark({});
}

void CTabWindow::UpdateInsertMarkRect()
{
    CALL_STACK_MESSAGE_NONE
    RECT oldRect = DragIndicatorRect;
    bool oldVisible = DragIndicatorVisible;

    DragIndicatorVisible = false;
    SetRectEmpty(&DragIndicatorRect);

    if (HWindow != NULL && DragInsertMark.Index >= 0)
    {
        RECT itemRect;
        if (GetTabItemDisplayRect(DragInsertMark.Index, itemRect))
        {
            RECT indicatorRect = itemRect;
            if (DragInsertMark.Position != STabStripDropTarget::Placement::IntoGroup)
            {
                const int fontHeight = DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight;
                const int verticalOversize = max(4, fontHeight / 3);
                indicatorRect.top -= verticalOversize;
                indicatorRect.bottom += verticalOversize;
                int width = min(12, max(4, fontHeight / 4));
                if (DarkModeShouldUseDarkColors())
                    width = width * 3 / 2;
                const int center = DragInsertMark.Position == STabStripDropTarget::Placement::After
                                       ? itemRect.right
                                       : itemRect.left;
                indicatorRect.left = max(0, center - width / 2);
                indicatorRect.right = indicatorRect.left + width;
            }
            DragIndicatorRect = indicatorRect;
            DragIndicatorVisible = true;
        }
    }

    if (HWindow != NULL)
    {
        bool sameRect = oldVisible && DragIndicatorVisible &&
                        oldRect.left == DragIndicatorRect.left &&
                        oldRect.top == DragIndicatorRect.top &&
                        oldRect.right == DragIndicatorRect.right &&
                        oldRect.bottom == DragIndicatorRect.bottom;

        if (oldVisible && !sameRect)
            InvalidateRect(HWindow, &oldRect, FALSE);
        if (DragIndicatorVisible && (!oldVisible || !sameRect))
            InvalidateRect(HWindow, &DragIndicatorRect, FALSE);
    }
}

void CTabWindow::PaintDragIndicator(HDC hdc) const
{
    CALL_STACK_MESSAGE_NONE
    if (!DragIndicatorVisible)
        return;
    if (hdc == NULL)
        return;

    RECT rect = DragIndicatorRect;
    if (rect.right <= rect.left || rect.bottom <= rect.top)
        return;

    const bool useDark = DarkModeShouldUseDarkColors();
    COLORREF baseColor = GetSysColor(COLOR_HIGHLIGHT);
    if (DragInsertMark.Position == STabStripDropTarget::Placement::IntoGroup)
    {
        HBRUSH brush = (HBRUSH)GetStockObject(DC_BRUSH);
        COLORREF oldColor = SetDCBrushColor(hdc, IsColorDark(baseColor) ? RGB(255, 255, 255) : RGB(0, 0, 0));
        FrameRect(hdc, &rect, brush);
        InflateRect(&rect, -1, -1);
        SetDCBrushColor(hdc, baseColor);
        FrameRect(hdc, &rect, brush);
        SetDCBrushColor(hdc, oldColor);
        return;
    }
    COLORREF fillColor = LightenColor(baseColor, useDark ? 80 : 96);
    COLORREF borderColor = DarkenColor(baseColor, useDark ? 64 : 64);

    HBRUSH fillBrush = CreateSolidBrush(fillColor);
    if (fillBrush != NULL)
    {
        FillRect(hdc, &rect, fillBrush);
        DeleteObject(fillBrush);
    }

    HPEN borderPen = CreatePen(PS_SOLID, 1, borderColor);
    if (borderPen != NULL)
    {
        HPEN oldPen = (HPEN)SelectObject(hdc, borderPen);
        MoveToEx(hdc, rect.left, rect.top, NULL);
        LineTo(hdc, rect.left, rect.bottom - 1);
        LineTo(hdc, rect.right - 1, rect.bottom - 1);
        LineTo(hdc, rect.right - 1, rect.top);
        LineTo(hdc, rect.left, rect.top);
        if (oldPen != NULL)
            SelectObject(hdc, oldPen);
        DeleteObject(borderPen);
    }

    int centerX = (rect.left + rect.right) / 2;
    int capLength = (rect.right - rect.left) * 2;
    if (capLength < 6)
        capLength = 6;
    if (capLength > 18)
        capLength = 18;

    HPEN capPen = CreatePen(PS_SOLID, 1, borderColor);
    if (capPen != NULL)
    {
        HPEN oldPen = (HPEN)SelectObject(hdc, capPen);
        MoveToEx(hdc, centerX, rect.top, NULL);
        LineTo(hdc, centerX, rect.bottom - 1);
        MoveToEx(hdc, centerX - capLength / 2, rect.top, NULL);
        LineTo(hdc, centerX + capLength / 2, rect.top);
        MoveToEx(hdc, centerX - capLength / 2, rect.bottom - 1, NULL);
        LineTo(hdc, centerX + capLength / 2, rect.bottom - 1);
        if (oldPen != NULL)
            SelectObject(hdc, oldPen);
        DeleteObject(capPen);
    }
}

bool CTabWindow::IsPointOverStrip(POINT screenPt) const
{
    if (HWindow == NULL || !IsWindowVisible(HWindow))
        return false;
    HWND hit = WindowFromPoint(screenPt);
    return hit == HWindow || IsChild(HWindow, hit);
}

STabStripDropTarget CTabWindow::ComputeExternalDropTarget(POINT screenPt, bool allowGroupJoin) const
{
    CALL_STACK_MESSAGE_NONE
    // Never treat the overflow arrows or an overlapping window as a chip hit.
    if (HWindow == NULL || !IsWindowVisible(HWindow) || WindowFromPoint(screenPt) != HWindow)
        return {};

    POINT pt = screenPt;
    ScreenToClient(HWindow, &pt);
    RECT visible;
    if (!GetSelectedTabVisibleRect(visible) || !PtInRect(&visible, pt))
        return {};

    using Placement = STabStripDropTarget::Placement;
    const int tabCount = GetTabCount();
    RECT itemRect;
    const int hit = HitTest(pt);
    if (hit >= 0 && hit < tabCount && GetTabItemDisplayRect(hit, itemRect) && PtInRect(&itemRect, pt))
    {
        const bool canJoin = allowGroupJoin && IsChipIndex(hit);
        return {hit, GetTabHitDropPlacement(hit, itemRect, pt.x, canJoin, DipToPixels(kGroupDropEdgeDip))};
    }

    // Gaps and the + button are insertion slots. Include all visible items,
    // even when the last real button is a group.
    int lastVisible = -1;
    for (int index = 0; index < tabCount; ++index)
    {
        if (!GetTabItemDisplayRect(index, itemRect) || itemRect.right <= visible.left || itemRect.left >= visible.right)
            continue;
        if (pt.x < itemRect.left + (itemRect.right - itemRect.left) / 2)
            return {index, index == 0 ? Placement::After : Placement::Before};
        lastVisible = index;
    }
    return lastVisible >= 0 ? STabStripDropTarget{lastVisible, Placement::After} : STabStripDropTarget{};
}

void CTabWindow::UpdateExternalDragFeedback(const STabStripDropTarget& target, POINT screenPt)
{
    CALL_STACK_MESSAGE_NONE
    SetInsertMark(target);
    int direction;
    if (target.Index < 0 && FindDragOverflowButton(screenPt, direction) != NULL)
    {
        if (!DragScrollTimerActive)
            DragScrollTimerActive = SetTimer(HWindow, kDragScrollTimerId, kDragScrollDelayMs, NULL) != 0;
    }
    else
        StopDragScroll();
}

void CTabWindow::ClearExternalDragFeedback()
{
    CALL_STACK_MESSAGE_NONE
    StopDragScroll();
    ClearInsertMark();
}

HWND CTabWindow::FindDragOverflowButton(POINT screenPt, int& direction) const
{
    if (HWindow == NULL)
        return NULL;
    HWND upDown = FindWindowEx(HWindow, NULL, UPDOWN_CLASS, NULL);
    RECT rect;
    if (upDown == NULL || !IsWindowVisible(upDown) || !IsWindowEnabled(upDown) ||
        WindowFromPoint(screenPt) != upDown || !GetWindowRect(upDown, &rect))
        return NULL;
    direction = screenPt.x < rect.left + (rect.right - rect.left) / 2 ? -1 : 1;
    return upDown;
}

void CTabWindow::ScrollDragOverflow()
{
    POINT screenPt;
    int direction = 0;
    HWND upDown = DragScrollTimerActive && GetCursorPos(&screenPt) ? FindDragOverflowButton(screenPt, direction) : NULL;
    if (upDown == NULL)
    {
        StopDragScroll();
        return;
    }

    int first = 0, last = 0;
    SendMessage(upDown, UDM_GETRANGE32, (WPARAM)&first, (LPARAM)&last);
    const int current = (int)SendMessage(upDown, UDM_GETPOS32, 0, 0);
    if ((direction < 0 && current <= first) || (direction > 0 && current >= last))
    {
        StopDragScroll();
        return;
    }

    // Send the horizontal arrow's scroll notification without simulating a
    // button press, which would steal capture from the actual drag source.
    const int next = current + direction;
    SendMessage(upDown, UDM_SETPOS32, 0, next);
    SendMessage(HWindow, WM_HSCROLL, MAKEWPARAM(SB_THUMBPOSITION, next), (LPARAM)upDown);
    UpdateOverflowButtonColors();
    InvalidateRect(HWindow, NULL, FALSE);
}

void CTabWindow::StopDragScroll()
{
    if (DragScrollTimerActive)
    {
        DragScrollTimerActive = false;
        if (HWindow != NULL)
            KillTimer(HWindow, kDragScrollTimerId);
    }
}

void CTabWindow::SetTabColor(int index, COLORREF color)
{
    CALL_STACK_MESSAGE_NONE
    STabColor* entry = GetTabColor(index);
    if (entry != NULL)
    {
        entry->Valid = true;
        entry->Color = color;
    }
    InvalidateTab(index);
}

void CTabWindow::ClearTabColor(int index)
{
    CALL_STACK_MESSAGE_NONE
    STabColor* entry = GetTabColor(index);
    if (entry != NULL)
        entry->Valid = false;
    InvalidateTab(index);
}

void CTabWindow::ExpandSelectedTabRect(RECT& rect) const
{
    int expand = 2;
    if (HWindow != NULL)
    {
        RECT clientRect;
        if (GetClientRect(HWindow, &clientRect))
        {
            if (rect.left > clientRect.left)
            {
                rect.left -= expand;
                if (rect.left < clientRect.left)
                    rect.left = clientRect.left;
            }
            if (rect.right < clientRect.right)
            {
                rect.right += expand;
                if (rect.right > clientRect.right)
                    rect.right = clientRect.right;
            }
            if (rect.top > clientRect.top)
            {
                rect.top -= expand;
                if (rect.top < clientRect.top)
                    rect.top = clientRect.top;
            }
            return;
        }
    }

    rect.left -= expand;
    rect.right += expand;
    rect.top -= expand;
}

void CTabWindow::ScrollTabsByWheelSteps(int steps)
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow == NULL || steps == 0)
        return;

    HWND upDown = FindWindowEx(HWindow, NULL, UPDOWN_CLASS, NULL);
    if (upDown == NULL || !IsWindowVisible(upDown) || !IsWindowEnabled(upDown))
        return;

    RECT upDownClientRect;
    if (!GetClientRect(upDown, &upDownClientRect))
        return;

    int width = upDownClientRect.right - upDownClientRect.left;
    int height = upDownClientRect.bottom - upDownClientRect.top;
    if (width <= 0 || height <= 0)
        return;

    // The tab control's overflow arrows are implemented as an internal up-down child window.
    // Simulate clicks on that child instead of changing the tab control focus/selection:
    // clicking those arrows scrolls the visible tab strip without activating another tab.
    bool scrollLeft = steps > 0;
    int x = scrollLeft ? width / 4 : (3 * width) / 4;
    int y = height / 2;
    LPARAM clickPoint = MAKELPARAM(x, y);
    int count = steps > 0 ? steps : -steps;

    int oldSel = TabCtrl_GetCurSel(HWindow);
    for (int i = 0; i < count; ++i)
    {
        SendMessage(upDown, WM_LBUTTONDOWN, MK_LBUTTON, clickPoint);
        SendMessage(upDown, WM_LBUTTONUP, 0, clickPoint);
    }

    if (oldSel >= 0 && TabCtrl_GetCurSel(HWindow) != oldSel)
    {
        CSelChangeGuard guard(SuppressSelectionNotifications);
        TabCtrl_SetCurSel(HWindow, oldSel);
    }

    UpdateOverflowButtonColors();
    InvalidateRect(HWindow, NULL, FALSE);
}

void CTabWindow::InvalidateTab(int index)
{
    if (HWindow == NULL)
        return;
    if (index < 0)
        return;
    RECT rect;
    if (GetTabItemDisplayRect(index, rect))
    {
        if (TabCtrl_GetCurSel(HWindow) == index)
            ExpandSelectedTabRect(rect);
        InvalidateRect(HWindow, &rect, FALSE);
    }
    else
        InvalidateRect(HWindow, NULL, FALSE);
}

void CTabWindow::EnsureTabColorCapacity()
{
    int count = GetTabCount();
    if (count < 0)
        count = 0;
    if ((int)TabColors.size() < count)
    {
        STabColor empty = {false, RGB(0, 0, 0)};
        TabColors.resize(count, empty);
    }
    else if ((int)TabColors.size() > count)
    {
        TabColors.resize(count);
    }
}

void CTabWindow::InsertTabColorSlot(int index, int currentCount)
{
    if (currentCount < 0)
        currentCount = 0;
    if ((int)TabColors.size() < currentCount)
    {
        STabColor empty = {false, RGB(0, 0, 0)};
        TabColors.resize(currentCount, empty);
    }
    else if ((int)TabColors.size() > currentCount)
    {
        TabColors.resize(currentCount);
    }
    STabColor empty = {false, RGB(0, 0, 0)};
    if (index < 0)
        index = 0;
    if (index > (int)TabColors.size())
        index = (int)TabColors.size();
    TabColors.insert(TabColors.begin() + index, empty);
}

void CTabWindow::RemoveTabColorSlot(int index)
{
    if (index < 0 || index >= (int)TabColors.size())
        return;
    TabColors.erase(TabColors.begin() + index);
}

CTabWindow::STabColor* CTabWindow::GetTabColor(int index)
{
    if (index < 0)
        return NULL;
    EnsureTabColorCapacity();
    if (index < 0 || index >= (int)TabColors.size())
        return NULL;
    return &TabColors[index];
}

const CTabWindow::STabColor* CTabWindow::GetTabColor(int index) const
{
    if (index < 0)
        return NULL;
    const_cast<CTabWindow*>(this)->EnsureTabColorCapacity();
    if (index < 0 || index >= (int)TabColors.size())
        return NULL;
    return &TabColors[index];
}

bool CTabWindow::TryResolveTabColor(int index, COLORREF& color) const
{
    if (index < 0)
        return false;
    if (IsChipIndex(index))
    {
        // Group chips carry their color in the tab-color slot only.
        const STabColor* chipEntry = GetTabColor(index);
        if (chipEntry != NULL && chipEntry->Valid)
        {
            color = chipEntry->Color;
            return true;
        }
        return false;
    }

    CFilesWindow* panel = reinterpret_cast<CFilesWindow*>(GetItemData(index));
    if (panel != NULL && panel->HasCustomTabColor())
    {
        color = panel->GetCustomTabColor();
        return true;
    }

    const STabColor* entry = GetTabColor(index);
    if (entry != NULL && entry->Valid)
    {
        color = entry->Color;
        return true;
    }

    if (MainWindow != NULL)
    {
        int modelIndex = MainWindow->GetPanelTabModelIndex(Side, index);
        CFilesWindow* fallback = modelIndex >= 0 ? MainWindow->GetPanelTabAt(Side, modelIndex) : NULL;
        if (fallback != NULL && fallback->HasCustomTabColor())
        {
            color = fallback->GetCustomTabColor();
            return true;
        }
    }

    return false;
}

RECT CTabWindow::GetTabCloseButtonRect(const RECT& tabRect) const
{
    int tabHeight = tabRect.bottom - tabRect.top;
    int btnSize = tabHeight - 4;
    if (Configuration.TabButtonCustomHeight > 0)
    {
        int fontHeight = DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight;
        if (btnSize > fontHeight)
            btnSize = fontHeight;
    }
    if (btnSize < 8)
        btnSize = 8;
    int margin = 3;
    RECT closeRect;
    closeRect.right = tabRect.right - margin + 2;
    closeRect.left = closeRect.right - btnSize;
    closeRect.top = tabRect.top + (tabHeight - btnSize) / 2 - 1;
    closeRect.bottom = closeRect.top + btnSize;
    return closeRect;
}

RECT CTabWindow::GetTabGroupArrowRect(const RECT& tabRect) const
{
    int tabWidth = tabRect.right - tabRect.left;
    int buttonWidth = DipToPixels(18);
    if (buttonWidth < 14)
        buttonWidth = 14;
    int maxWidth = tabWidth - 4;
    if (buttonWidth > maxWidth)
        buttonWidth = maxWidth;
    if (buttonWidth < 1)
        buttonWidth = 1;

    int tabHeight = tabRect.bottom - tabRect.top;
    int verticalInset = tabHeight > 8 ? 2 : 0;
    RECT buttonRect;
    buttonRect.left = tabRect.right - buttonWidth;
    buttonRect.right = tabRect.right;
    buttonRect.top = tabRect.top + verticalInset;
    buttonRect.bottom = tabRect.bottom - verticalInset;
    if (buttonRect.bottom <= buttonRect.top)
    {
        buttonRect.top = tabRect.top;
        buttonRect.bottom = tabRect.bottom;
    }
    return buttonRect;
}

bool CTabWindow::ShouldShowCloseButton(int tabIndex, int selectedIndex) const
{
    if (IsNewTabButtonIndex(tabIndex))
        return false;
    if (IsChipIndex(tabIndex))
        return false;
    if (Configuration.TabCloseButtonAll)
        return true;
    if (Configuration.TabCloseButtonActive && tabIndex == selectedIndex)
        return true;
    return false;
}

void CTabWindow::PaintWithBase(HDC hdc, const RECT* clipRect, bool paintTabs, bool paintIndicator)
{
    if (hdc == NULL)
        return;

    if (DarkModeShouldUseDarkColors())
    {
        RECT clientRect = {0, 0, 0, 0};
        if (HWindow != NULL)
            GetClientRect(HWindow, &clientRect);

        RECT fillRect = clientRect;
        if (clipRect != NULL)
        {
            if (!IntersectRect(&fillRect, &clientRect, clipRect))
                SetRectEmpty(&fillRect);
        }

        HBRUSH backgroundBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
        if (!IsRectEmpty(&fillRect))
            FillRect(hdc, &fillRect, backgroundBrush);

        HPEN hSeparatorPen = CreatePen(PS_SOLID, 1, RGB(56, 56, 56));
        HGDIOBJ hOldPen = SelectObject(hdc, hSeparatorPen);
        MoveToEx(hdc, clientRect.left, clientRect.top, nullptr);
        LineTo(hdc, clientRect.right, clientRect.top);
        SelectObject(hdc, hOldPen);
        DeleteObject(hSeparatorPen);

        HBRUSH frameBrush = DarkModeGetPanelFrameBrush();
        if (frameBrush != NULL && clientRect.bottom > clientRect.top)
        {
            RECT borderRect = clientRect;
            borderRect.top = borderRect.bottom - 1;
            if (borderRect.top < borderRect.bottom)
                FillRect(hdc, &borderRect, frameBrush);
        }
    }
    else
    {
        LPARAM printFlags = PRF_CLIENT | PRF_ERASEBKGND;
        if (DefWndProc != NULL)
            CallWindowProc((WNDPROC)DefWndProc, HWindow, WM_PRINTCLIENT, (WPARAM)hdc, printFlags);
        else
            DefWindowProc(HWindow, WM_PRINTCLIENT, (WPARAM)hdc, printFlags);
    }

    if (paintTabs)
        PaintCustomTabs(hdc, clipRect);
    if (paintIndicator)
        PaintDragIndicator(hdc);
}

bool CTabWindow::PaintBuffered(HDC targetDC, const RECT& updateRect, bool paintTabs, bool paintIndicator)
{
    if (targetDC == NULL)
        return false;

    int width = updateRect.right - updateRect.left;
    int height = updateRect.bottom - updateRect.top;
    if (width <= 0 || height <= 0)
        return false;

    HDC bufferDC = CreateCompatibleDC(targetDC);
    if (bufferDC == NULL)
        return false;

    HBITMAP bufferBitmap = CreateCompatibleBitmap(targetDC, width, height);
    if (bufferBitmap == NULL)
    {
        DeleteDC(bufferDC);
        return false;
    }

    HBITMAP oldBitmap = (HBITMAP)SelectObject(bufferDC, bufferBitmap);
    POINT oldOrigin = {0, 0};
    BOOL originChanged = SetViewportOrgEx(bufferDC, -updateRect.left, -updateRect.top, &oldOrigin);

    PaintWithBase(bufferDC, &updateRect, paintTabs, paintIndicator);

    if (originChanged)
        SetViewportOrgEx(bufferDC, oldOrigin.x, oldOrigin.y, NULL);
    BitBlt(targetDC, updateRect.left, updateRect.top, width, height, bufferDC, 0, 0, SRCCOPY);

    SelectObject(bufferDC, oldBitmap);
    DeleteObject(bufferBitmap);
    DeleteDC(bufferDC);
    return true;
}

void CTabWindow::PaintCustomTabs(HDC hdc, const RECT* clipRect)
{
    if (hdc == NULL)
        return;
    if (HWindow == NULL)
        return;

    int total = GetDisplayedTabCount();
    if (total <= 0)
        return;

    RefreshPrimaryTabIcon();

    int selected = TabCtrl_GetCurSel(HWindow);
    int focus = TabCtrl_GetCurFocus(HWindow);
    HWND focusWnd = GetFocus();
    const bool useDark = DarkModeShouldUseDarkColors();
    COLORREF defaultBaseColor;
    if (useDark)
    {
        if (CurrentColors != NULL)
            defaultBaseColor = GetCOLORREF(CurrentColors[ITEM_BK_NORMAL]);
        else
            defaultBaseColor = DarkModeGetDialogBackgroundColor();
    }
    else
        defaultBaseColor = GetSysColor(COLOR_BTNFACE);

    for (int i = 0; i < total; ++i)
    {
        RECT itemRect;
        if (!GetTabItemDisplayRect(i, itemRect))
            continue;

        if (clipRect != NULL)
        {
            RECT intersection;
            if (!IntersectRect(&intersection, &itemRect, clipRect))
                continue;
        }

        wchar_t textBuffer[512];
        textBuffer[0] = L'\0';

        TCITEMW item;
        ZeroMemory(&item, sizeof(item));
        item.mask = TCIF_TEXT | TCIF_STATE;
        item.pszText = textBuffer;
        item.cchTextMax = _countof(textBuffer);
        item.dwStateMask = 0xFFFFFFFF;
        if (!SendMessageW(HWindow, TCM_GETITEMW, i, (LPARAM)&item))
            textBuffer[0] = L'\0';

        bool isNewTab = IsNewTabButtonIndex(i);
        bool isPrimaryTab = !isNewTab && i == 0;
        bool isChip = !isNewTab && IsChipIndex(i);

        COLORREF baseColor = defaultBaseColor;
        bool hasCustomColor = false;
        if (!isNewTab && TryResolveTabColor(i, baseColor))
            hasCustomColor = true;
        // Group chips are tinted with their group color (resolved by the owner
        // via SetTabColor); fall back to a subtle emphasis when colorless.
        if (isChip && !hasCustomColor)
        {
            baseColor = useDark ? DarkModeGetDialogBackgroundColor() : GetSysColor(COLOR_BTNFACE);
            hasCustomColor = false;
        }

        bool isSelected = (i == selected);
        bool isHot = (item.dwState & TCIS_HIGHLIGHTED) != 0 ||
                     (Configuration.TabButtonCustomHeight > 0 && i == CustomHeightHoverIndex);
        bool hasFocus = (focus == i) && (focusWnd == HWindow);

        std::wstring drawTextBuffer;
        const wchar_t* drawText = kNewTabButtonText;
        if (!isNewTab)
        {
            drawTextBuffer = textBuffer;
            const size_t placeholderLength = _countof(kPrimaryTabIconTextPlaceholder) - 1;
            if (isPrimaryTab &&
                drawTextBuffer.compare(0, placeholderLength, kPrimaryTabIconTextPlaceholder) == 0)
            {
                drawTextBuffer.erase(0, HPrimaryTabIcon != NULL ? 1 : placeholderLength);
            }
            TrimTabWidthPadding(drawTextBuffer);
            drawText = drawTextBuffer.c_str();
        }
        DrawColoredTab(hdc, itemRect, drawText, baseColor, isSelected, isHot, hasFocus, hasCustomColor || isChip,
                       i, selected, isPrimaryTab ? HPrimaryTabIcon : NULL,
                       isPrimaryTab ? PrimaryTabIconSize : 0);
    }

    // Draw separator lines between tabs (not after the last tab or the new-tab button).
    COLORREF separatorColor;
    if (useDark)
    {
        if (CurrentColors != NULL)
            separatorColor = GetCOLORREF(CurrentColors[ITEM_BK_FOCUSED]);
        else
            separatorColor = DarkModeGetDialogBackgroundColor();
    }
    else
        separatorColor = GetSysColor(COLOR_BTNSHADOW);

    HPEN hSepPen = CreatePen(PS_SOLID, 1, separatorColor);
    if (hSepPen != NULL)
    {
        HPEN hOldPen = (HPEN)SelectObject(hdc, hSepPen);
        for (int i = 0; i < total - 1; ++i)
        {
            RECT itemRect;
            if (!GetTabItemDisplayRect(i, itemRect))
                continue;
            if (IsNewTabButtonIndex(i))
                continue;
            int x = itemRect.right - 1;
            MoveToEx(hdc, x, itemRect.top, NULL);
            LineTo(hdc, x, itemRect.bottom);
        }
        SelectObject(hdc, hOldPen);
        DeleteObject(hSepPen);
    }
}

void CTabWindow::DrawColoredTab(HDC hdc, const RECT& itemRect, const wchar_t* text, COLORREF baseColor,
                                bool selected, bool hot, bool hasFocus, bool hasCustomColor,
                                int tabIndex, int selectedIndex, HBITMAP leadingIcon,
                                int leadingIconSize) const
{
    if (hdc == NULL)
        return;

    RECT rect = itemRect;
    RECT fillRect = rect;
    if (selected)
    {
        ExpandSelectedTabRect(fillRect);
    }
    else
    {
        InflateRect(&fillRect, -1, 0);
        if (fillRect.right <= fillRect.left || fillRect.bottom <= fillRect.top)
            fillRect = rect;
    }

    const bool useDark = DarkModeShouldUseDarkColors();
    COLORREF fillColor = baseColor;
    if (useDark && !hasCustomColor)
    {
        int paletteIndex = ITEM_BK_NORMAL;
        if (selected)
            paletteIndex = ITEM_BK_FOCUSED;
        else if (hot)
            paletteIndex = ITEM_BK_HIGHLIGHT;

        if (CurrentColors != NULL)
            fillColor = GetCOLORREF(CurrentColors[paletteIndex]);
        else
            fillColor = DarkModeGetDialogBackgroundColor();
    }
    else
    {
        if (selected)
            fillColor = LightenColor(fillColor, 96);
        else if (hot)
            fillColor = LightenColor(fillColor, 48);
    }

    HBRUSH brush = CreateSolidBrush(fillColor);
    if (fillRect.right <= fillRect.left)
        fillRect.right = fillRect.left + 1;
    if (fillRect.bottom <= fillRect.top)
        fillRect.bottom = fillRect.top + 1;

    if (brush != NULL)
    {
        FillRect(hdc, &fillRect, brush);
        DeleteObject(brush);
    }

    RECT textRect = Configuration.TabButtonCustomHeight > 0 ? rect : fillRect;
    InflateRect(&textRect, -4, 0);
    if (textRect.right <= textRect.left)
    {
        textRect.left = fillRect.left;
        textRect.right = fillRect.right;
    }

    int fontHeight = DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight;
    if (Configuration.TabButtonCustomHeight > 0)
    {
        int verticalInset = fontHeight / 12;
        if (verticalInset < 1)
            verticalInset = 1;
        textRect.top += verticalInset;
        textRect.bottom -= verticalInset;
    }
    else
    {
        int topPadding = fontHeight / 12;
        if (topPadding < 1)
            topPadding = 1;
        int verticalLift = fontHeight / 6;
        if (verticalLift < 2)
            verticalLift = 2;
        ++verticalLift;
        if (selected && Configuration.TabActiveBorder)
        {
            int activeBorderTextLift = fontHeight / 8;
            if (activeBorderTextLift < 2)
                activeBorderTextLift = 2;
            verticalLift += activeBorderTextLift;
        }
        int bottomPadding = topPadding + verticalLift;

        textRect.top += topPadding;
        textRect.bottom -= bottomPadding;
    }
    if (textRect.bottom <= textRect.top)
    {
        textRect.top = fillRect.top;
        textRect.bottom = fillRect.bottom;
    }

    bool showGroupArrow = IsChipIndex(tabIndex);
    RECT groupArrowRect = {0, 0, 0, 0};
    if (showGroupArrow)
    {
        groupArrowRect = GetTabGroupArrowRect(itemRect);
        textRect.right = groupArrowRect.left - DipToPixels(3);
        if (textRect.right < textRect.left)
            textRect.right = textRect.left;
    }

    bool showCloseBtn = ShouldShowCloseButton(tabIndex, selectedIndex);
    RECT closeBtnRect = {0, 0, 0, 0};
    if (showCloseBtn)
    {
        closeBtnRect = GetTabCloseButtonRect(itemRect);
        int closeBtnWidth = closeBtnRect.right - closeBtnRect.left + 6;
        textRect.right -= closeBtnWidth;
        if (textRect.right < textRect.left)
            textRect.right = textRect.left;
    }

    if (leadingIcon != NULL && leadingIconSize > 0)
    {
        int availableWidth = textRect.right - textRect.left;
        int availableHeight = textRect.bottom - textRect.top;
        int iconSize = min(leadingIconSize, min(availableWidth, availableHeight));
        if (iconSize > 0)
        {
            HDC iconDC = HANDLES(CreateCompatibleDC(hdc));
            if (iconDC != NULL)
            {
                HGDIOBJ oldBitmap = SelectObject(iconDC, leadingIcon);
                if (oldBitmap != NULL && oldBitmap != HGDI_ERROR)
                {
                    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
                    int iconY = textRect.top + (availableHeight - iconSize) / 2;
                    if (AlphaBlend(hdc, textRect.left, iconY, iconSize, iconSize,
                                   iconDC, 0, 0, leadingIconSize, leadingIconSize, blend))
                        textRect.left += iconSize;
                    SelectObject(iconDC, oldBitmap);
                }
                HANDLES(DeleteDC(iconDC));
            }
        }
    }

    HFONT oldFont = NULL;
    HFONT fontToUse = (selected && HDPIFontBold != NULL) ? HDPIFontBold :
                      (HDPIFont != NULL ? HDPIFont : EnvFont);
    if (fontToUse != NULL)
        oldFont = (HFONT)SelectObject(hdc, fontToUse);
    int oldBkMode = SetBkMode(hdc, TRANSPARENT);
    COLORREF textColor;
    if (useDark)
    {
        if (!hasCustomColor)
        {
            if (CurrentColors != NULL)
            {
                int textIndex = ITEM_FG_NORMAL;
                if (selected)
                    textIndex = ITEM_FG_FOCUSED;
                else if (hot)
                    textIndex = ITEM_FG_HIGHLIGHT;
                textColor = GetCOLORREF(CurrentColors[textIndex]);
            }
            else
                textColor = DarkModeGetDialogTextColor();
        }
        else
            textColor = IsColorDark(fillColor) ? RGB(255, 255, 255) : RGB(0, 0, 0);

        textColor = DarkModeEnsureReadableForeground(textColor, fillColor);
    }
    else
        textColor = IsColorDark(fillColor) ? RGB(255, 255, 255) : RGB(0, 0, 0);
    COLORREF oldTextColor = SetTextColor(hdc, textColor);

    if (showGroupArrow)
    {
        const int iconSize = min(DipToPixels(kGroupIconSizeDip),
                                 min(textRect.right - textRect.left, textRect.bottom - textRect.top));
        if (iconSize >= 7)
        {
            const int iconY = textRect.top + (textRect.bottom - textRect.top - iconSize) / 2;
            DrawTabGroupIcon(hdc, textRect.left, iconY, iconSize, textColor);
            textRect.left = min(textRect.right, textRect.left + iconSize + DipToPixels(kGroupIconGapDip));
        }

        const bool arrowPressed = GroupArrowPressedIndex == tabIndex && GroupArrowPressedInside;
        const bool arrowHot = GroupArrowHoverIndex == tabIndex;
        if (arrowPressed || arrowHot)
        {
            COLORREF buttonColor = useDark ? RGB(0x48, 0x48, 0x48) : RGB(0xE4, 0xE4, 0xE4);
            if (arrowPressed)
                buttonColor = useDark ? RGB(0x34, 0x34, 0x34) : RGB(0xD2, 0xD2, 0xD2);
            HBRUSH buttonBrush = CreateSolidBrush(buttonColor);
            if (buttonBrush != NULL)
            {
                FillRect(hdc, &groupArrowRect, buttonBrush);
                DeleteObject(buttonBrush);
            }
        }

        COLORREF dividerColor = useDark ? RGB(0x65, 0x65, 0x65) : RGB(0xC0, 0xC0, 0xC0);
        HPEN dividerPen = CreatePen(PS_SOLID, 1, dividerColor);
        if (dividerPen != NULL)
        {
            HPEN oldPen = (HPEN)SelectObject(hdc, dividerPen);
            int dividerX = groupArrowRect.left;
            MoveToEx(hdc, dividerX, groupArrowRect.top + 2, NULL);
            LineTo(hdc, dividerX, groupArrowRect.bottom - 2);
            if (oldPen != NULL)
                SelectObject(hdc, oldPen);
            DeleteObject(dividerPen);
        }

        COLORREF arrowColor = (arrowHot || arrowPressed) ? textColor :
                              (useDark ? RGB(0xB0, 0xB0, 0xB0) : RGB(0x70, 0x70, 0x70));
        int centerX = (groupArrowRect.left + groupArrowRect.right) / 2;
        int centerY = (groupArrowRect.top + groupArrowRect.bottom) / 2;
        int halfHeight = min(4, max(2, (groupArrowRect.bottom - groupArrowRect.top) / 5));
        int inset = max(4, (groupArrowRect.right - groupArrowRect.left) / 3);
        POINT arrow[3];
        arrow[0].x = centerX - inset / 2;
        arrow[0].y = centerY - halfHeight;
        arrow[1].x = centerX + inset / 2;
        arrow[1].y = centerY - halfHeight;
        arrow[2].x = centerX;
        arrow[2].y = centerY + halfHeight;
        HBRUSH arrowBrush = CreateSolidBrush(arrowColor);
        if (arrowBrush != NULL)
        {
            HGDIOBJ oldBrush = SelectObject(hdc, arrowBrush);
            HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(NULL_PEN));
            Polygon(hdc, arrow, ARRAYSIZE(arrow));
            if (oldPen != NULL)
                SelectObject(hdc, oldPen);
            if (oldBrush != NULL)
                SelectObject(hdc, oldBrush);
            DeleteObject(arrowBrush);
        }
    }

    const wchar_t* drawText = (text != NULL) ? text : L"";
    UINT format = DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX;
    if (Configuration.TabCaptionAlignment == TAB_CAPTION_ALIGN_LEFT)
        format |= DT_LEFT;
    else
        format |= DT_CENTER;
    DrawTextW(hdc, drawText, -1, &textRect, format);

    if (hasFocus)
    {
        RECT focusRect = fillRect;
        InflateRect(&focusRect, -3, -3);
        DrawFocusRect(hdc, &focusRect);
    }

    if (showCloseBtn)
    {
        bool isCloseHover = (CloseButtonHoverIndex == tabIndex);
        if (isCloseHover)
        {
            HBRUSH hoverBrush = CreateSolidBrush(useDark ? RGB(0x40, 0x40, 0x40) : RGB(0xE0, 0xE0, 0xE0));
            if (hoverBrush != NULL)
            {
                FillRect(hdc, &closeBtnRect, hoverBrush);
                DeleteObject(hoverBrush);
            }
        }
        COLORREF closeColor;
        if (isCloseHover)
            closeColor = useDark ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x00, 0x00, 0x00);
        else
            closeColor = useDark ? RGB(0x88, 0x88, 0x88) : RGB(0x60, 0x60, 0x60);
        HPEN closePen = CreatePen(PS_SOLID, 1, closeColor);
        if (closePen != NULL)
        {
            HPEN oldPen = (HPEN)SelectObject(hdc, closePen);
            int inset = (closeBtnRect.right - closeBtnRect.left) / 4;
            if (inset < 3) inset = 3;
            MoveToEx(hdc, closeBtnRect.left + inset, closeBtnRect.top + inset, NULL);
            LineTo(hdc, closeBtnRect.right - inset, closeBtnRect.bottom - inset);
            MoveToEx(hdc, closeBtnRect.right - inset - 1, closeBtnRect.top + inset, NULL);
            LineTo(hdc, closeBtnRect.left + inset - 1, closeBtnRect.bottom - inset);
            if (oldPen != NULL)
                SelectObject(hdc, oldPen);
            DeleteObject(closePen);
        }
    }

    if (selected && Configuration.TabActiveBorder)
    {
        COLORREF borderColor;
        if (Configuration.TabActiveBorderColor != CLR_INVALID)
        {
            borderColor = Configuration.TabActiveBorderColor;
        }
        else
        {
            if (CurrentColors != NULL)
                borderColor = GetCOLORREF(CurrentColors[ACTIVE_CAPTION_BK]);
            else if (useDark)
                borderColor = DarkModeGetDialogBackgroundColor();
            else
                borderColor = GetSysColor(COLOR_ACTIVECAPTION);
            borderColor = LightenColor(borderColor, 96);
        }

        int borderHeight = 2;
        RECT borderRect = fillRect;
        if (HWindow != NULL)
        {
            RECT clientRect;
            if (GetClientRect(HWindow, &clientRect) && borderRect.bottom > clientRect.bottom - 1)
                borderRect.bottom = clientRect.bottom - 1;
        }
        borderRect.top = borderRect.bottom - borderHeight;
        if (borderRect.top < fillRect.top)
            borderRect.top = fillRect.top;
        if (borderRect.right > borderRect.left && borderRect.bottom > borderRect.top)
        {
            HBRUSH borderBrush = CreateSolidBrush(borderColor);
            if (borderBrush != NULL)
            {
                FillRect(hdc, &borderRect, borderBrush);
                DeleteObject(borderBrush);
            }
        }
    }

    if (oldTextColor != CLR_INVALID)
        SetTextColor(hdc, oldTextColor);
    SetBkMode(hdc, oldBkMode);
    if (oldFont != NULL)
        SelectObject(hdc, oldFont);
}

LRESULT CTabWindow::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CTabWindow::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_DPICHANGED_AFTERPARENT:
        RefreshDPIResources();
        return 0;

    case WM_SIZE:
    case WM_THEMECHANGED:
        DarkModePreserveCustomTabControl(HWindow);
        UpdateOverflowButtonColors();
        RequestEnsureSelectedTabVisible();
        break;

    case WM_SHOWWINDOW:
        if (wParam)
            RequestEnsureSelectedTabVisible();
        break;

    case WM_ERASEBKGND:
        if (DarkModeIsWindowsDarkSchemeSelected())
        {
            RECT r;
            GetClientRect(HWindow, &r);
            HDC hDC = (HDC)wParam;
            COLORREF oldColor = SetDCBrushColor(hDC, DarkModeGetColors().background);
            FillRect(hDC, &r, (HBRUSH)GetStockObject(DC_BRUSH));
            SetDCBrushColor(hDC, oldColor);
            return TRUE;
        }
        break;

    case WM_USER_ENSURE_SELECTED_TAB_VISIBLE:
        EnsureSelection();
        EnsureSelectedTabVisible();
        if (IsSelectedTabInView())
            InitialEnsureSelectedTabVisiblePending = false;
        return 0;

    case WM_PARENTNOTIFY:
        if (LOWORD(wParam) == WM_CREATE)
            UpdateOverflowButtonColors();
        break;

    case WM_PAINT:
    {
        if (HWindow == NULL)
            break;

        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(HWindow, &ps);
        if (hdc != NULL)
        {
            RECT updateRect = ps.rcPaint;
            bool shouldPaintTabs = true;
            bool shouldPaintIndicator = DragIndicatorVisible;

            bool painted = false;
            if (shouldPaintTabs || shouldPaintIndicator)
                painted = PaintBuffered(hdc, updateRect, shouldPaintTabs, shouldPaintIndicator);

            if (!painted)
            {
                const RECT* clipRect = (shouldPaintTabs || shouldPaintIndicator) ? &updateRect : NULL;
                PaintWithBase(hdc, clipRect, shouldPaintTabs, shouldPaintIndicator);
            }

            EndPaint(HWindow, &ps);
        }
        return 0;
    }

    case WM_PRINTCLIENT:
    {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        if (hdc != NULL)
        {
            int saved = SaveDC(hdc);
            PaintWithBase(hdc, NULL, true, DragIndicatorVisible);
            RestoreDC(hdc, saved);
        }
        return 0;
    }

    case WM_NCHITTEST:
        if (Configuration.TabButtonCustomHeight > 0 && HWindow != NULL)
        {
            POINT screenPt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            POINT clientPt = screenPt;
            ScreenToClient(HWindow, &clientPt);
            RECT clientRect;
            if (GetClientRect(HWindow, &clientRect) && PtInRect(&clientRect, clientPt))
                return HTCLIENT;
        }
        break;

    case WM_RBUTTONDOWN:
    {
        if (MainWindow != NULL)
            MainWindow->ResetPanelTabMouseWheelContextMenuSuppression();
        break;
    }

    case WM_LBUTTONDOWN:
    {
        TabTipHoverIndex = -1;
        KillTimer(HWindow, kTabTipTimerId);
        HideTabToolTip();
        POINTS pts = MAKEPOINTS(lParam);
        POINT pt;
        pt.x = pts.x;
        pt.y = pts.y;
        int hit = HitTest(pt);
        bool customHeightHit = Configuration.TabButtonCustomHeight > 0 && hit >= 0;
        if (hit >= 0 && IsChipIndex(hit))
        {
            RECT itemRect;
            if (GetTabItemDisplayRect(hit, itemRect))
            {
                RECT arrowRect = GetTabGroupArrowRect(itemRect);
                if (PtInRect(&arrowRect, pt))
                {
                    LastClickedIndex = -1;
                    LastClickWasSelected = false;
                    CancelDragTracking();
                    GroupArrowPressedIndex = hit;
                    GroupArrowPressedInside = true;
                    GroupArrowHoverIndex = hit;
                    InvalidateTab(hit);
                    SetCapture(HWindow);
                    return 0;
                }
            }
            LastClickedIndex = -1;
            LastClickWasSelected = false;
            StartDragTracking(hit, pt);
            return 0;
        }
        if (hit >= 0 && !IsNewTabButtonIndex(hit))
        {
            RECT itemRect;
            if (GetTabItemDisplayRect(hit, itemRect))
            {
                RECT closeRect = GetTabCloseButtonRect(itemRect);
                if (PtInRect(&closeRect, pt) && ShouldShowCloseButton(hit, TabCtrl_GetCurSel(HWindow)))
                {
                    LastClickedIndex = -1;
                    if (MainWindow != NULL)
                    {
                        int modelHit = GetModelHitIndex(hit);
                        CFilesWindow* panel = modelHit >= 0 ? MainWindow->GetPanelTabAt(Side, modelHit) : NULL;
                        if (panel != NULL && !panel->IsTabLocked())
                            MainWindow->ClosePanelTab(panel);
                    }
                    if (customHeightHit)
                        return 0;
                    break;
                }
            }
        }
        LastClickedIndex = hit;
        LastClickWasSelected =
            (hit >= 0 && !IsNewTabButtonIndex(hit) && TabCtrl_GetCurSel(HWindow) == hit);
        const bool reorderable = IsReorderableIndex(hit);
        if (reorderable)
            StartDragTracking(hit, pt);
        else
            CancelDragTracking();

        if (customHeightHit || reorderable)
        {
            // Use the full-row selection path for custom heights and for drag
            // sources: native TCN_SELCHANGE would cancel the pending drag
            // when the mouse goes down on an inactive tab.
            if (IsNewTabButtonIndex(hit))
            {
                LastClickedIndex = -1;
                LastClickWasSelected = false;
                if (MainWindow != NULL)
                    MainWindow->CommandNewTab(Side, TRUE);
                return 0;
            }

            if (!LastClickWasSelected)
            {
                {
                    CSelChangeGuard guard(SuppressSelectionNotifications);
                    TabCtrl_SetCurSel(HWindow, hit);
                }
                EnsureSelection();
                if (MainWindow != NULL)
                    MainWindow->OnPanelTabSelected(Side, hit);
                InvalidateRect(HWindow, NULL, FALSE);
            }
            return 0;
        }
        break;
    }

    case WM_RBUTTONUP:
    {
        if (Configuration.TabButtonCustomHeight > 0 && MainWindow != NULL)
        {
            POINTS pts = MAKEPOINTS(lParam);
            POINT pt = { pts.x, pts.y };
            POINT screen = pt;
            ClientToScreen(HWindow, &screen);
            if (MainWindow->ShouldSuppressPanelTabMouseWheelContextMenu(screen))
                return 0;

            int hit = HitTest(pt);
            if (hit >= 0 && !IsNewTabButtonIndex(hit) && IsChipIndex(hit))
                MainWindow->OnPanelTabGroupChipContextMenu(Side, hit, screen);
            else if (hit >= 0 && !IsNewTabButtonIndex(hit))
                MainWindow->OnPanelTabContextMenu(Side, hit, screen);
            else
                MainWindow->OnPanelTabNewTabAreaContextMenu(Side, screen);
            return 0;
        }
        break;
    }

    case WM_MOUSEWHEEL:
        if (MouseWheelMSGThroughHook && MouseWheelMSGTime != 0 && (GetTickCount() - MouseWheelMSGTime < MOUSEWHEELMSG_VALID))
            return 0;
        MouseWheelMSGThroughHook = FALSE;
        MouseWheelMSGTime = GetTickCount();
        if (MainWindow != NULL)
        {
            POINT screenPt;
            screenPt.x = GET_X_LPARAM(lParam);
            screenPt.y = GET_Y_LPARAM(lParam);
            if (MainWindow->TrySwitchPanelTabByMouseWheel(screenPt, wParam))
                return 0;
        }
        HandleMouseWheel(wParam);
        return 0;

    case WM_USER_MOUSEWHEEL:
        if (MainWindow != NULL)
        {
            POINT screenPt;
            screenPt.x = GET_X_LPARAM(lParam);
            screenPt.y = GET_Y_LPARAM(lParam);
            if (MainWindow->TrySwitchPanelTabByMouseWheel(screenPt, wParam))
                return 0;
        }
        HandleMouseWheel(wParam);
        return 0;



    case WM_MBUTTONDOWN:
    {
        POINTS pts = MAKEPOINTS(lParam);
        POINT pt;
        pt.x = pts.x;
        pt.y = pts.y;
        int hit = HitTest(pt);
        if (hit >= 0 && IsChipIndex(hit) && MainWindow != NULL)
        {
            MainWindow->CommandCloseTabGroup(Side, MainWindow->GetPanelTabGroupIdAt(Side, hit));
        }
        else if (hit > 0 && !IsNewTabButtonIndex(hit) && MainWindow != NULL)
        {
            int modelHit = GetModelHitIndex(hit);
            CFilesWindow* panel = modelHit >= 0 ? MainWindow->GetPanelTabAt(Side, modelHit) : NULL;
            if (panel != NULL && !panel->IsTabLocked())
                MainWindow->ClosePanelTab(panel);
        }
        return 0;
    }

    case WM_LBUTTONDBLCLK:
    {
        POINTS pts = MAKEPOINTS(lParam);
        POINT pt;
        pt.x = pts.x;
        pt.y = pts.y;
        int hit = HitTest(pt);
        if (hit >= 0 && IsChipIndex(hit))
            return WindowProc(WM_LBUTTONDOWN, wParam, lParam);
        if (hit >= 0 && !IsNewTabButtonIndex(hit) && !IsChipIndex(hit) && MainWindow != NULL)
        {
            int modelHit = GetModelHitIndex(hit);
            if (modelHit >= 0)
                MainWindow->CommandDuplicateTab(Side, modelHit);
            return 0;
        }
        if (Configuration.TabButtonCustomHeight > 0 && IsNewTabButtonIndex(hit))
        {
            if (MainWindow != NULL)
                MainWindow->CommandNewTab(Side, TRUE);
            return 0;
        }
        break;
    }

    case WM_MOUSEMOVE:
    {
        if (!TabTipTracking)
        {
            TRACKMOUSEEVENT tme = { sizeof(tme) };
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = HWindow;
            TrackMouseEvent(&tme);
            TabTipTracking = true;
        }
        POINTS pts = MAKEPOINTS(lParam);
        POINT pt = { pts.x, pts.y };
        int hitIndex = HitTest(pt);
        if (Configuration.TabButtonCustomHeight > 0 && CustomHeightHoverIndex != hitIndex)
        {
            int oldHover = CustomHeightHoverIndex;
            CustomHeightHoverIndex = hitIndex;
            if (oldHover >= 0)
                InvalidateTab(oldHover);
            if (hitIndex >= 0)
                InvalidateTab(hitIndex);
        }
        int newGroupArrowHover = -1;
        if (hitIndex >= 0 && IsChipIndex(hitIndex))
        {
            RECT itemRect;
            if (GetTabItemDisplayRect(hitIndex, itemRect))
            {
                RECT arrowRect = GetTabGroupArrowRect(itemRect);
                if (PtInRect(&arrowRect, pt))
                    newGroupArrowHover = hitIndex;
            }
        }
        if (GroupArrowHoverIndex != newGroupArrowHover)
        {
            int oldHover = GroupArrowHoverIndex;
            GroupArrowHoverIndex = newGroupArrowHover;
            if (oldHover >= 0)
                InvalidateTab(oldHover);
            if (newGroupArrowHover >= 0)
                InvalidateTab(newGroupArrowHover);
        }
        if (GroupArrowPressedIndex >= 0)
        {
            bool pressedInside = (newGroupArrowHover == GroupArrowPressedIndex);
            if (GroupArrowPressedInside != pressedInside)
            {
                GroupArrowPressedInside = pressedInside;
                InvalidateTab(GroupArrowPressedIndex);
            }
            return 0;
        }
        if (hitIndex >= 0 && !IsNewTabButtonIndex(hitIndex))
        {
            if (TabTipHoverIndex != hitIndex)
            {
                // New tab hovered – start/restart delay timer
                TabTipHoverIndex = hitIndex;
                KillTimer(HWindow, kTabTipTimerId);
                SetTimer(HWindow, kTabTipTimerId, kTabTipDelayMs, NULL);
            }
        }
        else
        {
            if (TabTipHoverIndex != -1 || TabTipTabIndex != -1)
            {
                TabTipHoverIndex = -1;
                KillTimer(HWindow, kTabTipTimerId);
                HideTabToolTip();
            }
        }
        int newCloseHover = -1;
        if (hitIndex >= 0 && !IsNewTabButtonIndex(hitIndex) &&
            ShouldShowCloseButton(hitIndex, TabCtrl_GetCurSel(HWindow)))
        {
            RECT itemRect;
            if (GetTabItemDisplayRect(hitIndex, itemRect))
            {
                RECT closeRect = GetTabCloseButtonRect(itemRect);
                if (PtInRect(&closeRect, pt))
                    newCloseHover = hitIndex;
            }
        }
        if (CloseButtonHoverIndex != newCloseHover)
        {
            int oldHover = CloseButtonHoverIndex;
            CloseButtonHoverIndex = newCloseHover;
            if (oldHover >= 0)
                InvalidateTab(oldHover);
            if (newCloseHover >= 0)
                InvalidateTab(newCloseHover);
        }
        if (DragTracking)
        {
            POINTS pts = MAKEPOINTS(lParam);
            POINT pt;
            pt.x = pts.x;
            pt.y = pts.y;
            UpdateDragTracking(pt);
        }
        break;
    }

    case WM_LBUTTONUP:
    {
        POINTS pts = MAKEPOINTS(lParam);
        POINT pt;
        pt.x = pts.x;
        pt.y = pts.y;
        if (GroupArrowPressedIndex >= 0)
        {
            int pressedIndex = GroupArrowPressedIndex;
            int hit = HitTest(pt);
            RECT chipRect;
            bool activate = hit == pressedIndex && IsChipIndex(hit) && GetTabItemDisplayRect(hit, chipRect);
            if (activate)
            {
                RECT arrowRect = GetTabGroupArrowRect(chipRect);
                activate = PtInRect(&arrowRect, pt);
            }
            GroupArrowPressedIndex = -1;
            GroupArrowPressedInside = false;
            GroupArrowHoverIndex = activate ? pressedIndex : -1;
            InvalidateTab(pressedIndex);
            LastClickedIndex = -1;
            LastClickWasSelected = false;
            if (GetCapture() == HWindow)
                ReleaseCapture();
            if (activate && MainWindow != NULL)
            {
                MapWindowPoints(HWindow, NULL, reinterpret_cast<POINT*>(&chipRect), 2);
                MainWindow->OnPanelTabGroupChipArrowClicked(Side, pressedIndex, chipRect);
            }
            return 0;
        }
        const bool wasTracking = DragTracking;
        const bool wasDragging = Dragging;
        int clickedIndex = LastClickedIndex;
        bool clickedSelected = LastClickWasSelected;
        FinishDragTracking(pt);
        LastClickedIndex = -1;
        LastClickWasSelected = false;
        if (wasDragging)
            return 0;
        if (clickedIndex >= 0 && clickedSelected && MainWindow != NULL &&
            !IsNewTabButtonIndex(clickedIndex))
        {
            MainWindow->OnPanelTabSelected(Side, clickedIndex);
        }
        if (wasTracking)
            return 0;
        break;
    }

    case WM_CAPTURECHANGED:
        if (GroupArrowPressedIndex >= 0)
        {
            int oldPressed = GroupArrowPressedIndex;
            GroupArrowPressedIndex = -1;
            GroupArrowPressedInside = false;
            InvalidateTab(oldPressed);
        }
        if ((HWND)lParam != HWindow)
            CancelDragTracking();
        break;

    case WM_CANCELMODE:
        if (GroupArrowPressedIndex >= 0)
        {
            int oldPressed = GroupArrowPressedIndex;
            GroupArrowPressedIndex = -1;
            GroupArrowPressedInside = false;
            InvalidateTab(oldPressed);
        }
        CancelDragTracking();
        break;

    case WM_TIMER:
        if (wParam == kDragScrollTimerId)
        {
            ScrollDragOverflow();
            return 0;
        }
        if (wParam == kEnsureVisibleTimerId)
        {
            KillTimer(HWindow, kEnsureVisibleTimerId);
            EnsureSelection();
            EnsureSelectedTabVisible();
            if (IsSelectedTabInView())
            {
                InitialEnsureSelectedTabVisiblePending = false;
                EnsureVisibleRetryCount = 0;
            }
            else if (EnsureVisibleRetryCount < kEnsureVisibleTimerMaxRetries)
            {
                EnsureVisibleRetryCount++;
                SetTimer(HWindow, kEnsureVisibleTimerId, kEnsureVisibleTimerDelayMs, NULL);
            }
            return 0;
        }
        if (wParam == kTabTipTimerId)
        {
            KillTimer(HWindow, kTabTipTimerId);
            if (TabTipHoverIndex >= 0 && TabTipTabIndex != TabTipHoverIndex)
                ShowTabToolTip(TabTipHoverIndex);
        }
        break;

    case WM_MOUSELEAVE:
        TabTipTracking = false;
        TabTipHoverIndex = -1;
        KillTimer(HWindow, kTabTipTimerId);
        HideTabToolTip();
        if (CustomHeightHoverIndex >= 0)
        {
            int oldHover = CustomHeightHoverIndex;
            CustomHeightHoverIndex = -1;
            InvalidateTab(oldHover);
        }
        if (CloseButtonHoverIndex >= 0)
        {
            int oldHover = CloseButtonHoverIndex;
            CloseButtonHoverIndex = -1;
            InvalidateTab(oldHover);
        }
        if (GroupArrowHoverIndex >= 0)
        {
            int oldHover = GroupArrowHoverIndex;
            GroupArrowHoverIndex = -1;
            if (GroupArrowPressedIndex == oldHover)
            {
                GroupArrowPressedInside = false;
                InvalidateTab(oldHover);
            }
            else
                InvalidateTab(oldHover);
        }
        break;
    }

    return CWindow::WindowProc(uMsg, wParam, lParam);
}
