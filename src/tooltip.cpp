// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Match bitmap query size to the API's return type. | Keep the thumbnail-size validation warning-clean. | https://github.com/KRtkovo-eu-AI/salamander/pull/916 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Render thumbnails inside panel item tooltips. | Let users preview supported files at the configured thumbnail size. | | openrouter/openai/gpt-6-luna-pro |

#include "precomp.h"
#include "common/winlibdpi.h"

#include "cfgdlg.h"
#include "tooltip.h"
#include "tooltipcursor.h"
#include "mainwnd.h"


#define WC_TOOLTIP "SalamanderToolTip"

//*****************************************************************************
//
// CToolTip
//

//nahrazeno metodou GetTime()
//#define TOOLTIP_SHOWDELAY 1000  // [ms] doba pred otevrenim tool tipu pri kurzoru nad jenim ID z jendnoho okna
//#define TOOLTIP_HIDEDELAY   80  // [ms] (krat 100) doba pred zhasnutim tool tipu, pokud ho nesejme neco jineho
#define TOOLTIP_KILLDELAY 300 // [ms] jak dlouho vydrzime, nez prejdeme do Killed rezimu (pro prechod pres separatory)

CToolTip* ToolTip = NULL;

CToolTip::CToolTip(CObjectOrigin origin)
    : CWindow(origin)
{
    CALL_STACK_MESSAGE_NONE
    HNotifyWindow = NULL;
    LastID = 0xFFFFFFFF;
    Text[0] = 0;
    TextLen = 0;
    WaitingMode = ttmNone;
    HideCounter = 0;
    IsModal = FALSE;
    ExitASAP = FALSE;
    TimerID = 0;
    WindowFont = NULL;
    WindowDPI = 0;
    CompactPanelToolTip = FALSE;
    ThumbnailBitmap = NULL;
    ThumbnailWidth = 0;
    ThumbnailHeight = 0;

    LastCursorPos.x = -1;
    LastCursorPos.y = -1;

    if (ToolTip != NULL)
        TRACE_E("ToolTip already exists!");
    else
        ToolTip = this;
}

CToolTip::~CToolTip()
{
    CALL_STACK_MESSAGE_NONE
    if (HWindow != NULL)
    {
        // prekrocime hranici threadu a zhazneme tooltip v threadu, ve kterem byl otevren
        SendMessage(HWindow, WM_USER_HIDETOOLTIP, 0, 0);
    }
    if (WindowFont != NULL)
        HANDLES(DeleteObject(WindowFont));
    ClearThumbnail();
}

void CToolTip::SuppressToolTipOnCurrentMousePos()
{
    CALL_STACK_MESSAGE_NONE
    GetCursorPos(&LastCursorPos);
}

static BOOL ToolTipRegistred = FALSE;

BOOL CToolTip::RegisterClass()
{
    CALL_STACK_MESSAGE1("CToolTip::Create()");
    if (!ToolTipRegistred)
    {
        if (!CWindow::RegisterUniversalClass(CS_SAVEBITS, 0, 0, NULL,
                                             LoadCursor(NULL, IDC_ARROW), (HBRUSH)NULL,
                                             NULL, WC_TOOLTIP, NULL))
        {
            TRACE_E("CToolTip RegisterUniversalClass failed");
            return FALSE;
        }
        ToolTipRegistred = TRUE;
    }
    return TRUE;
}

BOOL CToolTip::Create(HWND hParent)
{
    CALL_STACK_MESSAGE1("CToolTip::Create()");
    if (!ToolTipRegistred && !RegisterClass())
        return FALSE;

    if (HWindow != NULL)
    {
        if (IsWindowVisible(HWindow)) // pokud uz je okno skryte, nebudeme varovat, protoze jde o doruceni odlozene zpravy a nasledne by bylo okno destruovano, viz CToolTip::MessageLoop()
            TRACE_E("CToolTip::Create() Tooltip window already exists!");
        // prekrocime hranici threadu a zhasneme tooltip v threadu, ve kterem byl otevren
        SendMessage(HWindow, WM_USER_HIDETOOLTIP, 0, 0);
    }

    if (hParent == NULL)
        TRACE_E("CToolTip::Create hParent==NULL!");
    CreateEx(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, // extended window style
             WC_TOOLTIP,                       // address of registered class name
             "",                               // address of window name
             WS_POPUP | WS_BORDER,             // window style
             0, 0, 0, 0,
             hParent,   // handle of parent or owner window
             NULL,      // handle of menu or child-window identifier
             HInstance, // handle of application instance
             this);

    if (HWindow == NULL)
    {
        TRACE_E("CToolTip::Create() failed");
        return FALSE;
    }

    return TRUE;
}

DWORD
CToolTip::GetTime(BOOL init)
{
    // casy viz MSDN/TTM_SETDELAYTIME
    if (init)
        return GetDoubleClickTime();
    else
        return (GetDoubleClickTime() * 10) / 100;
}

void CToolTip::MessageLoop()
{
    CALL_STACK_MESSAGE1("CToolTip::MessageLoop()");
    SetCapture(HWindow);
    SetCursor(LoadCursor(NULL, IDC_ARROW));
    IsModal = TRUE;
    ExitASAP = FALSE;
    MSG msg;
    while (!ExitASAP && GetMessage(&msg, NULL, 0, 0))
    {
        switch (msg.message)
        {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK:
        case WM_NCLBUTTONUP:
        case WM_NCRBUTTONDOWN:
        case WM_NCRBUTTONUP:
        case WM_NCMBUTTONDOWN:
        case WM_NCMBUTTONUP:
        case WM_SYSKEYDOWN:
        case WM_KEYDOWN:
        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
        case WM_ACTIVATEAPP:
        case WM_ACTIVATE:
        case WM_NCACTIVATE:
        case WM_KILLFOCUS:
        {
            ExitASAP = TRUE;
            break;
        }
        }
        if (!ExitASAP)
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    if (GetCapture() == HWindow)
        ReleaseCapture();

    ShowWindow(HWindow, SW_HIDE);
    IsModal = FALSE;

    // nase okno bylo captured, vsechny zpravy jsme dostali my
    // ted bychom potreboali dorucit posledni zpravu adresatovi
    if (msg.message == WM_LBUTTONDOWN || msg.message == WM_RBUTTONDOWN ||
        msg.message == WM_MBUTTONDOWN)
    {
        HWND hWindow = WindowFromPoint(msg.pt);
        if (hWindow != NULL && hWindow != HWindow &&
            GetWindowThreadProcessId(hWindow, NULL) == GetCurrentThreadId()) // SendMessage(hWindow, WM_NCHITTEST do jineho threadu zpusoboval deadlock
        {
            POINT p;
            p.x = GET_X_LPARAM(msg.lParam);
            p.y = GET_Y_LPARAM(msg.lParam);
            ClientToScreen(msg.hwnd, &p);
            LRESULT hit = SendMessage(hWindow, WM_NCHITTEST, 0, MAKELPARAM(p.x, p.y));
            if (hit == HTCLIENT)
                ScreenToClient(hWindow, &p);
            else
            {
                switch (msg.message)
                {
                case WM_LBUTTONDOWN:
                    msg.message = WM_NCLBUTTONDOWN;
                    break;
                case WM_RBUTTONDOWN:
                    msg.message = WM_NCRBUTTONDOWN;
                    break;
                case WM_MBUTTONDOWN:
                    msg.message = WM_NCMBUTTONDOWN;
                    break;
                }
                msg.wParam = hit;
            }
            msg.lParam = MAKELPARAM(p.x, p.y);
            msg.hwnd = hWindow;

            // dame prilezitost dialogu, aby si nastavil default push button
            HWND hDialog = GetTopVisibleParent(hWindow);

            if (hDialog != NULL)
            {
                DWORD pid;
                GetWindowThreadProcessId(hDialog, &pid);
                // zpravu nesmime dorucit do jineho procesu,
                // jinak nam padal Salamander v USER32.DLL
                if (pid == GetCurrentProcessId())
                {
                    if (hDialog == NULL || !IsDialogMessage(hDialog, &msg))
                    {
                        TranslateMessage(&msg);
                        DispatchMessage(&msg);
                    }
                }
            }
        }
    }
    //IsModal = FALSE; // zde uz je pozde, nefunguje potom preklikavani mezi dvema tooltipama, napr Config > Change Drive Menu dialog
    HNotifyWindow = NULL;
    LastID = 0;
    Hide(); // IsModal uze je FALSE, muzeme zavolat Hide()
    if (msg.message == WM_KEYDOWN && msg.wParam == VK_TAB)
    {
        HWND hDialog = GetForegroundWindow();
        if (hDialog == NULL || !IsDialogMessage(hDialog, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
}

BOOL CToolTip::GetText()
{
    ClearThumbnail();
    if (HNotifyWindow != NULL)
    {
        Text[0] = 0;
        SendMessage(HNotifyWindow, WM_USER_TTGETTEXT, LastID, (LPARAM)Text);
        TextLen = lstrlen(Text);
    }
    if (TextLen == 0)
    {
        // neobdrzeli jsme text - zhasneme minuly tooltip a vypadneme
        if (HWindow != NULL)
            Hide();
        return FALSE;
    }

    if (CompactPanelToolTip && Configuration.PanelTooltipThumbnails)
    {
        ThumbnailBitmap = (HBITMAP)SendMessage(HNotifyWindow, WM_USER_TTGETTHUMBNAIL, LastID, 0);
        if (ThumbnailBitmap != NULL)
        {
            BITMAP bitmap;
            if (GetObject(ThumbnailBitmap, sizeof(bitmap), &bitmap) == (int)sizeof(bitmap) &&
                bitmap.bmWidth > 0 && bitmap.bmHeight > 0)
            {
                ThumbnailWidth = bitmap.bmWidth;
                ThumbnailHeight = bitmap.bmHeight;
            }
            else
                ClearThumbnail();
        }
    }
    return TRUE;
}

void CToolTip::ClearThumbnail()
{
    if (ThumbnailBitmap != NULL)
        HANDLES(DeleteObject(ThumbnailBitmap));
    ThumbnailBitmap = NULL;
    ThumbnailWidth = 0;
    ThumbnailHeight = 0;
}

void CToolTip::GetNeededWindowSize(SIZE* sz)
{
    HDC hDC = HANDLES(GetDC(HWindow));
    HFONT hFont = WindowFont != NULL ? WindowFont : TooltipFont;
    HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);
    RECT tR = {0, 0, 0, 0};
    if (!CompactPanelToolTip)
    {
        DrawText(hDC, Text, TextLen, &tR, DT_CALCRECT | DT_LEFT | DT_NOPREFIX | DT_EXPANDTABS);
    }
    else
    {
        TEXTMETRIC tm;
        GetTextMetrics(hDC, &tm);
        UINT dpi = WindowDPI != 0 ? WindowDPI : USER_DEFAULT_SCREEN_DPI;
        int lineStep = max(1, tm.tmHeight - MulDiv(1, (int)dpi, USER_DEFAULT_SCREEN_DPI));
        int lineCount = 0;
        int lineStart = 0;
        while (lineStart <= TextLen)
        {
            int lineEnd = lineStart;
            while (lineEnd < TextLen && Text[lineEnd] != '\n')
                ++lineEnd;

            int measuredEnd = lineEnd;
            if (measuredEnd > lineStart && Text[measuredEnd - 1] == '\r')
                --measuredEnd;

            RECT lineRect = {0, 0, 0, 0};
            DrawText(hDC, Text + lineStart, measuredEnd - lineStart, &lineRect,
                     DT_CALCRECT | DT_SINGLELINE | DT_LEFT | DT_NOPREFIX | DT_EXPANDTABS);
            tR.right = max(tR.right, lineRect.right);
            ++lineCount;

            if (lineEnd == TextLen)
                break;
            lineStart = lineEnd + 1;
        }
        tR.bottom = lineCount > 0 ? tm.tmHeight + (lineCount - 1) * lineStep : 0;
    }
    SelectObject(hDC, hOldFont);
    HANDLES(ReleaseDC(HWindow, hDC));
    sz->cx = max(tR.right - tR.left, ThumbnailBitmap != NULL ? ThumbnailWidth : 0);
    sz->cy = tR.bottom - tR.top;
    UINT dpi = WindowDPI != 0 ? WindowDPI : USER_DEFAULT_SCREEN_DPI;
    sz->cx += MulDiv(3 + 3, (int)dpi, USER_DEFAULT_SCREEN_DPI);
    sz->cy += MulDiv(2 + 2, (int)dpi, USER_DEFAULT_SCREEN_DPI);
    if (ThumbnailBitmap != NULL)
        sz->cy += ThumbnailHeight + MulDiv(3, (int)dpi, USER_DEFAULT_SCREEN_DPI);
}

BOOL CToolTip::UpdateFontForDPI(UINT dpi, BOOL compactPanelToolTip)
{
    if (dpi == 0)
        dpi = USER_DEFAULT_SCREEN_DPI;
    if (WindowFont != NULL && WindowDPI == dpi && CompactPanelToolTip == compactPanelToolTip)
        return TRUE;

    LOGFONT lf;
    HFONT font = NULL;
    if (WinLibDPIGetStatusLogFontForDPI(dpi, &lf))
    {
        if (compactPanelToolTip && lf.lfHeight != 0)
        {
            int reduction = max(1, (int)((dpi + 36) / 72));
            int height = max(1, abs(lf.lfHeight) - reduction);
            lf.lfHeight = lf.lfHeight < 0 ? -height : height;
        }
        font = HANDLES(CreateFontIndirect(&lf));
    }
    if (font == NULL)
        return FALSE;
    if (WindowFont != NULL)
        HANDLES(DeleteObject(WindowFont));
    WindowFont = font;
    WindowDPI = dpi;
    CompactPanelToolTip = compactPanelToolTip;
    return TRUE;
}

BOOL CToolTip::UpdateFontForWindow(HWND hWindow)
{
    return UpdateFontForDPI(WinLibDPIGetWindowDPI(hWindow), CompactPanelToolTip);
}

BOOL CToolTip::Show(int x, int y, BOOL considerCursor, BOOL modal, HWND hParent)
{
    CALL_STACK_MESSAGE1("CToolTip::Show()");

    // vytahneme text z okna
    TextLen = 0;

    if (GetText())
    {
        UpdateFontForWindow(hParent);

        // merime text
        SIZE sz;
        GetNeededWindowSize(&sz);

        int oldY = y;
        int cursorHeight = considerCursor ? GetToolTipCursorHeight(GetCursor()) : 0;
        if (considerCursor)
            y += cursorHeight;
        if (HWindow != NULL)
            Hide(); // zhasneme predchozi tooltip

        // zajistime viditelnost tooltipu na obrazovce
        RECT r, clipRect;
        r.left = x;
        r.right = x + 1;
        r.top = y;
        r.bottom = y + 1;
        MultiMonGetClipRectByRect(&r, &clipRect, NULL);
        int scrW = clipRect.right - clipRect.left;
        int scrH = clipRect.bottom - clipRect.top;
        if (x + sz.cx > clipRect.right)
            x = clipRect.right - sz.cx;
        if (y + sz.cy > clipRect.bottom)
            y = oldY - sz.cy; // tooltip umistime nad kurzor
        if (x < clipRect.left)
            x = 0;
        if (y < clipRect.top)
            y = 0;

        Create(hParent);
        SetWindowPos(HWindow, NULL, x, y, sz.cx, sz.cy, SWP_SHOWWINDOW | SWP_NOACTIVATE);

        if (modal)
        {
            MessageLoop();
        }
    }
    else
        return FALSE;

    return TRUE;
}

void CToolTip::Hide()
{
    CALL_STACK_MESSAGE_NONE
    if (IsModal)
    {
        ExitASAP = TRUE;
    }
    else if (HWindow != NULL)
    {
        // prekrocime hranici threadu a zhazneme tooltip v threadu, ve kterem byl otevren
        SendMessage(HWindow, WM_USER_HIDETOOLTIP, 0, 0);
    }
}

VOID CALLBACK ToolTipTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime)
{
    if (MainWindow != NULL && MainWindow->ToolTip != NULL)
    {
        CToolTip* toolTip = MainWindow->ToolTip;
        //    if (toolTip->HWindow == NULL)
        //      toolTip->Create();

        toolTip->OnTimer();
    }
}

void CToolTip::MySetTimer(DWORD elapse)
{
    if (TimerID != 0)
        KillTimer(NULL, TimerID);
    TimerID = SetTimer(NULL, 0, elapse, ToolTipTimerProc);
}

void CToolTip::MyKillTimer()
{
    if (TimerID != 0)
        KillTimer(NULL, TimerID);
    TimerID = 0;
}

void CToolTip::SetCurrentToolTip(HWND hNotifyWindow, DWORD id, int showDelay)
{
    SetCurrentToolTipInternal(hNotifyWindow, id, showDelay, FALSE);
}

void CToolTip::RearmCurrentToolTip(HWND hNotifyWindow, DWORD id, int showDelay)
{
    if (IsModal)
        return;
    SetCurrentToolTip(NULL, 0, 0);
    GetCursorPos(&LastCursorPos);
    LastCursorPos.x ^= 1; // bypass only this explicit call's stationary suppression
    SetCurrentToolTip(hNotifyWindow, id, showDelay);
}

void CToolTip::SetCurrentPanelToolTip(HWND hNotifyWindow, DWORD id, int showDelay)
{
    SetCurrentToolTipInternal(hNotifyWindow, id, showDelay, TRUE);
}

void CToolTip::SetCurrentToolTipInternal(HWND hNotifyWindow, DWORD id, int showDelay,
                                         BOOL compactPanelToolTip)
{
    CALL_STACK_MESSAGE2("CToolTip::SetCurrentToolTip(, 0x%X)", id);
    if (IsModal)
        return; // behem modalniho tooltipu nebereme toto volani

    CompactPanelToolTip = compactPanelToolTip;

    HWND hOldNotifyWindow = HNotifyWindow;
    HNotifyWindow = hNotifyWindow;
    DWORD oldLastID = LastID;
    LastID = id;

    // zabranime nechtenemu zobrazeni tooltipu pri prepnuti do okna
    POINT currentPos;
    GetCursorPos(&currentPos);
    BOOL sameCursorPos = (currentPos.x == LastCursorPos.x && currentPos.y == LastCursorPos.y);
    LastCursorPos = currentPos;

    if (HNotifyWindow == NULL)
    {
        if (WaitingMode != ttmNone)
        {
            WaitingMode = ttmNone;
            MyKillTimer();
            Hide();
        }
        return;
    }
    if (hOldNotifyWindow != HNotifyWindow)
    {
        // zmenilo se okno - sestrelim casovac a zhasnu
        if (WaitingMode != ttmNone)
        {
            WaitingMode = ttmNone;
            MyKillTimer();
            Hide();
        }
    }

    if (sameCursorPos)
        return;

    if (HWindow != NULL || WaitingMode == ttmWaitingKill)
    {
        if (HNotifyWindow == hOldNotifyWindow && LastID == oldLastID)
            return;
        DWORD pos = GetMessagePos();
        if (Show(GET_X_LPARAM(pos), GET_Y_LPARAM(pos), TRUE, FALSE, HNotifyWindow))
        {
            // pokud se podarilo text zobrazit, zacneme cekat na jeho zhasnuti
            WaitingMode = ttmWaitingClose;
            MySetTimer(GetTime(FALSE));
            HideCounter = 0;
        }
        else
        {
            if (WaitingMode != ttmWaitingKill)
            {
                // text nebyl dodan - nahodime cekani na KILL
                WaitingMode = ttmWaitingKill;
                MySetTimer(TOOLTIP_KILLDELAY);
            }
        }
    }
    else
    {
        if (HNotifyWindow == hOldNotifyWindow && LastID == oldLastID && WaitingMode == ttmNone)
            return;
        // jinak nahodim (pripadne znovu nastavime) casovac
        if (showDelay >= 0)
        {
            if (showDelay == 0)
                showDelay = GetTime(TRUE);
            WaitingMode = ttmWaitingOpen;
            MySetTimer(showDelay);
        }
    }
}

BOOL HasActiveParent(HWND hWindow)
{
    CALL_STACK_MESSAGE_NONE
    HWND hIterator = hWindow;
    for (;;)
    {
        HWND hParent = GetParent(hIterator);
        if (hParent == NULL)
            return GetActiveWindow() == hIterator;
        if (hParent == GetForegroundWindow())
            return TRUE;
        hIterator = hParent;
    }
}

void CToolTip::OnTimer()
{
    CALL_STACK_MESSAGE1("CToolTip::OnTimer()");
    if (WaitingMode != ttmWaitingClose)
        MyKillTimer();
    switch (WaitingMode)
    {
    case ttmNone:
    {
        // jak je mozne, ze nam prisel timer, kdyz podle stavove promenne nema zadny bezet
        TRACE_E("WaitingMode == ttmNone");
        break;
    }

    case ttmWaitingOpen:
    {
        WaitingMode = ttmNone;
        POINT p;
        GetCursorPos(&p);
        HWND hWnd = WindowFromPoint(p);
        if (hWnd == HNotifyWindow) // musime stale byt na notify oknem
        {
            if (HasActiveParent(hWnd)) // a jeho root musi byt aktivni
            {
                if (Show(p.x, p.y, TRUE, FALSE, HNotifyWindow))
                {
                    // pokud se podarilo text zobrazit, zacneme cekat na jeho zhasnuti
                    WaitingMode = ttmWaitingClose;
                    MySetTimer(GetTime(FALSE));
                    HideCounter = 0;
                }
                else
                {
                    // text nebyl dodan - nahodime cekani na KILL
                    WaitingMode = ttmWaitingKill;
                    MySetTimer(TOOLTIP_KILLDELAY);
                }
            }
        }
        else
        {
            HNotifyWindow = NULL;
            LastID = 0;
        }
        break;
    }

    case ttmWaitingClose:
    {
        // zkontroluju, jestli neni treba zhasnout tooltip
        POINT p;
        GetCursorPos(&p);
        HWND hWnd = WindowFromPoint(p);
        if (HideCounter == 0)
            HideCounterMax = max(100, (TextLen * 10) / 4);
        if (hWnd != HNotifyWindow || HideCounter == HideCounterMax)
        {
            Hide();
            // pokud slo o zhasnuti diky time-outu, necham timer jeste bezet
            // po dobu, nez mys opusti okno nebo dojde k voalni SetCurrentToolTip
            if (hWnd != HNotifyWindow)
            {
                WaitingMode = ttmNone;
                MyKillTimer();
                POINT p2;
                GetCursorPos(&p2);
                if (WindowFromPoint(p2) != HNotifyWindow)
                {
                    HNotifyWindow = NULL;
                    LastID = 0;
                }
            }
        }
        else
            HideCounter++;
        break;
    }

    case ttmWaitingKill:
    {
        WaitingMode = ttmNone;
        break;
    }

    default:
    {
        TRACE_E("Unknown waiting mode=" << WaitingMode);
        break;
    }
    }
}

LRESULT
CToolTip::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CToolTip::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam,
                        lParam);
    switch (uMsg)
    {
    case WM_DPICHANGED:
    {
        UINT dpi = HIWORD(wParam);
        UpdateFontForDPI(dpi, CompactPanelToolTip);
        SIZE sz;
        GetNeededWindowSize(&sz);
        int x = 0;
        int y = 0;
        if (lParam != 0)
        {
            const RECT* suggested = (const RECT*)lParam;
            x = suggested->left;
            y = suggested->top;
        }
        else
        {
            RECT r;
            GetWindowRect(HWindow, &r);
            x = r.left;
            y = r.top;
        }
        SetWindowPos(HWindow, NULL, x, y, sz.cx, sz.cy,
                     SWP_NOACTIVATE | SWP_NOZORDER);
        InvalidateRect(HWindow, NULL, TRUE);
        return 0;
    }

    case WM_USER_REFRESHTOOLTIP:
    {
        // musime zachovat stavajici okenko -- pouze ho natahnem pro novy text
        if (GetText())
        {
            UpdateFontForWindow(HNotifyWindow);
            SIZE sz;
            GetNeededWindowSize(&sz); // kaslem na osetreni vylezeni z obrazovky
            SetWindowPos(HWindow, NULL, 0, 0, sz.cx, sz.cy, SWP_NOACTIVATE | SWP_NOMOVE);
            InvalidateRect(HWindow, NULL, TRUE);
            UpdateWindow(HWindow);
        }
        return 0;
    }

    case WM_ERASEBKGND:
    {
        // podmazeme a soucasne vykreslime text
        HDC hDC = (HDC)wParam;
        RECT r;
        GetClientRect(HWindow, &r);
        FillRect(hDC, &r, (HBRUSH)(COLOR_INFOBK + 1));
        HFONT hOldFont = (HFONT)SelectObject(
            hDC, WindowFont != NULL ? WindowFont : TooltipFont);
        COLORREF oldTextColor = SetTextColor(hDC, GetSysColor(COLOR_INFOTEXT));
        int oldBkMode = SetBkMode(hDC, TRANSPARENT);
        UINT dpi = WindowDPI != 0 ? WindowDPI : USER_DEFAULT_SCREEN_DPI;
        r.left += MulDiv(2, (int)dpi, USER_DEFAULT_SCREEN_DPI);
        r.top += MulDiv(1, (int)dpi, USER_DEFAULT_SCREEN_DPI);
        if (ThumbnailBitmap != NULL)
        {
            int thumbnailX = r.left + (r.right - r.left - ThumbnailWidth) / 2;
            HDC thumbnailDC = HANDLES(CreateCompatibleDC(hDC));
            if (thumbnailDC != NULL)
            {
                HBITMAP oldBitmap = (HBITMAP)SelectObject(thumbnailDC, ThumbnailBitmap);
                if (oldBitmap != NULL && oldBitmap != (HBITMAP)HGDI_ERROR)
                {
                    BitBlt(hDC, thumbnailX, r.top, ThumbnailWidth, ThumbnailHeight,
                           thumbnailDC, 0, 0, SRCCOPY);
                    SelectObject(thumbnailDC, oldBitmap);
                }
                HANDLES(DeleteDC(thumbnailDC));
            }
            r.top += ThumbnailHeight + MulDiv(3, (int)dpi, USER_DEFAULT_SCREEN_DPI);
        }
        if (!CompactPanelToolTip)
        {
            DrawText(hDC, Text, TextLen, &r, DT_LEFT | DT_NOPREFIX | DT_NOCLIP | DT_EXPANDTABS);
        }
        else
        {
            TEXTMETRIC tm;
            GetTextMetrics(hDC, &tm);
            int lineStep = max(1, tm.tmHeight - MulDiv(1, (int)dpi, USER_DEFAULT_SCREEN_DPI));
            int lineStart = 0;
            int lineNumber = 0;
            while (lineStart <= TextLen)
            {
                int lineEnd = lineStart;
                while (lineEnd < TextLen && Text[lineEnd] != '\n')
                    ++lineEnd;

                int measuredEnd = lineEnd;
                if (measuredEnd > lineStart && Text[measuredEnd - 1] == '\r')
                    --measuredEnd;

                RECT lineRect = r;
                lineRect.top += lineNumber * lineStep;
                lineRect.bottom = lineRect.top + tm.tmHeight;
                DrawText(hDC, Text + lineStart, measuredEnd - lineStart, &lineRect,
                         DT_SINGLELINE | DT_LEFT | DT_NOPREFIX | DT_NOCLIP | DT_EXPANDTABS);
                ++lineNumber;

                if (lineEnd == TextLen)
                    break;
                lineStart = lineEnd + 1;
            }
        }
        SetBkMode(hDC, oldBkMode);
        SetTextColor(hDC, oldTextColor);
        SelectObject(hDC, hOldFont);
        return TRUE;
    }

    case WM_PAINT:
    {
        // nedelame nic - vse je zarizeno v WM_ERASEBKGND
        PAINTSTRUCT ps;
        HANDLES(BeginPaint(HWindow, &ps));
        HANDLES(EndPaint(HWindow, &ps));
        return 0;
    }

    case WM_USER_HIDETOOLTIP:
    {
        DestroyWindow(HWindow);
        return 0;
    }

    case WM_DESTROY:
    {
        if (WaitingMode != ttmNone)
        {
            MyKillTimer();
            WaitingMode = ttmNone;
        }
        break;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
}
