// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Keep whole words in compact messages with long paths. | Insert hard breaks only on lines too wide for normal wrapping. | | GPT-6.2 Sol |
// | 2026-12-11 | Limit the width of narrow message boxes. | Apply the limit to text measurement and wrapping. | | GPT-6.2 Sol |
// | 2026-12-02 | Keep a light message box one color on a dark Windows desktop. | The text band no longer follows the dark window color while the buttons stay light. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-11-15 | Explain shielded prompt layout and safety. | Keep the complete authorization text and explicit action visible. | #731 | GPT-6 |
// | 2026-11-09 | Scroll oversized administrator prompts. | Keep the complete path and Cancel within reach. | | Codex |
// | 2026-11-09 | Keep explicit message-box line breaks when sizing and drawing. | Display the complete UAC destination path. | | Codex |
// | 2026-11-07 | Put the UAC shield on the explicit OK button when requested. | Allow Cancel to retain default focus. | | GPT-6.1 Sol (Codex) |

#include "precomp.h"

#include "dialogs.h"
#include "stswnd.h"
#include "plugins.h"
#include "fileswnd.h"
#include "mainwnd.h"
#include "gui.h"
#include "logo.h"

#include <string>
#include <vector>


static int ColorLuminance(COLORREF color)
{
    return GetRValue(color) + GetGValue(color) + GetBValue(color);
}

// A light Salamander scheme keeps the whole message box on the button face.
// Windows in dark mode otherwise paints COLOR_WINDOW nearly black behind the
// text and leaves the button band white.
static BOOL MessageBoxUseButtonFace()
{
    if (DarkModeShouldUseDarkColors())
        return FALSE;
    const COLORREF windowColor = GetSysColor(COLOR_WINDOW);
    const COLORREF faceColor = GetSysColor(COLOR_BTNFACE);
    return ColorLuminance(windowColor) < 384 && ColorLuminance(faceColor) >= 384;
}

static std::wstring MessageBoxTextToWide(const char* text)
{
    if (text == NULL)
        text = "";
    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (len == 0)
    {
        codePage = CP_ACP;
        flags = 0;
        len = MultiByteToWideChar(codePage, flags, text, -1, NULL, 0);
    }
    if (len <= 0)
        return std::wstring();

    std::wstring wide(len, L'\0');
    int written = MultiByteToWideChar(codePage, flags, text, -1, &wide[0], len);
    if (written <= 0)
        return std::wstring();
    wide.resize(written - 1);
    return wide;
}

static void RepairCopyrightSymbol(std::wstring& text)
{
    const std::wstring marker = L"Copyright ";
    size_t pos = 0;
    while ((pos = text.find(marker, pos)) != std::wstring::npos)
    {
        size_t symbolPos = pos + marker.length();
        size_t yearPos = symbolPos + 1;
        if (symbolPos < text.length() && yearPos + 1 < text.length() &&
            text[yearPos] == L' ' && text[yearPos + 1] >= L'0' && text[yearPos + 1] <= L'9' &&
            (text[symbolPos] == L'\xFFFD' || text[symbolPos] == L'?'))
        {
            text[symbolPos] = L'\x00A9';
        }
        pos = symbolPos + 1;
    }
}

static void SetWindowTextUtf8Aware(HWND hWindow, const char* text)
{
    std::wstring wide = MessageBoxTextToWide(text);
    RepairCopyrightSymbol(wide);
    SetWindowTextW(hWindow, wide.c_str());
}

static void SetDlgItemTextUtf8Aware(HWND hWindow, int controlID, const char* text)
{
    std::wstring wide = MessageBoxTextToWide(text);
    RepairCopyrightSymbol(wide);
    SetDlgItemTextW(hWindow, controlID, wide.c_str());
}

// helper object for sending Ctrl+C to the parent via the WM_COPY message
class CKeyForwarderWindow : public CWindow
{
public:
    CKeyForwarderWindow(HWND hDlg, int ctrlID) : CWindow(hDlg, ctrlID)
    {
    }

protected:
    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        if (uMsg == WM_KEYDOWN)
        {
            BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            BOOL altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
            BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            if (!shiftPressed && controlPressed && !altPressed)
            {
                if (wParam == 'C')
                {
                    HWND hParent = GetParent(HWindow);
                    if (hParent != NULL)
                        PostMessage(hParent, WM_COPY, 0, 0);
                }
            }
        }
        return CWindow::WindowProc(uMsg, wParam, lParam);
    }
};

//****************************************************************************
//
// CMessageBox
//

CMessageBox::CMessageBox(HWND parent, DWORD flags, const char* title, const char* text,
                         const char* checkText, BOOL* check, HICON hOwnIcon,
                         DWORD contextHelpId, MSGBOXEX_CALLBACK helpCallback,
                         const char* aliasBtnNames, const char* url, const char* urlText)
    : CCommonDialog(HInstance, IDD_MSGBOX, parent, ooStandard)
{
    Flags = flags;
    if (title == NULL)
        Title = DupStr(LoadStr(IDS_ERRORTITLE));
    else
        Title = DupStr(title);
    Text.Set(text, NULL);
    if (checkText != NULL)
    {
        if (check == NULL)
        {
            TRACE_E("CMessageBox::CMessageBox: check parameter is NULL.");
            CheckText = NULL;
        }
        else
            CheckText = DupStr(checkText);
    }
    else
        CheckText = NULL;
    Check = check;
    HOwnIcon = hOwnIcon;
    if (Flags & MSGBOXEX_HELP)
        SetHelpID(contextHelpId);
    HelpCallback = helpCallback;
    AliasBtnNames = DupStr(aliasBtnNames);
    URL = DupStr(url);
    URLText = DupStr(urlText);
    BackgroundSeparator = 0;
}

CMessageBox::CMessageBox(HWND parent, DWORD flags, const char* title, CTruncatedString* text,
                         const char* checkText, BOOL* check, HICON hOwnIcon,
                         DWORD contextHelpId, MSGBOXEX_CALLBACK helpCallback,
                         const char* aliasBtnNames, const char* url, const char* urlText)
    : CCommonDialog(HInstance, IDD_MSGBOX, parent)
{
    Flags = flags;
    if (title == NULL)
        Title = DupStr(LoadStr(IDS_ERRORTITLE));
    else
        Title = DupStr(title);
    Text.CopyFrom(text);
    if (checkText != NULL)
    {
        if (check == NULL)
        {
            TRACE_E("CMessageBox::CMessageBox: check parameter is NULL.");
            CheckText = NULL;
        }
        else
            CheckText = DupStr(checkText);
    }
    else
        CheckText = NULL;
    Check = check;
    HOwnIcon = hOwnIcon;
    if (Flags & MSGBOXEX_HELP)
        SetHelpID(contextHelpId);
    HelpCallback = helpCallback;
    AliasBtnNames = DupStr(aliasBtnNames);
    URL = DupStr(url);
    URLText = DupStr(urlText);
    BackgroundSeparator = 0;
}

CMessageBox::~CMessageBox()
{
    if (Title != NULL)
        free(Title);
    if (CheckText != NULL)
        free(CheckText);
    if (AliasBtnNames != NULL)
        free(AliasBtnNames);
    if (URL != NULL)
        free(URL);
    if (URLText != NULL)
        free(URLText);
}

void CMessageBox::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CMessageBox::Transfer()");
    if (CheckText != NULL && Check != NULL)
        ti.CheckBox(IDS_MSGBOX_CHECK, *Check);
}

int CMessageBox::Execute()
{
    SplashScreenCloseIfExist();

    HWND mainWnd = GetWndToFlash(Parent);

    // this patch caused many crashes in SS2.5RC1, so we are abandoning it
    // and fixing FileComparator so WM_USER_ACTIVATEWINDOW behaves less
    // aggressively
    /*
  // first deliver messages (a standard MessageBox behaves the same way)
  // for example, File Comparator has a postponed WM_USER_ACTIVATEWINDOW message in the queue
  // which without this pump would be delivered only after the message box activation
  // so diffwnd would steal the activation afterwards
  MSG msg;
  while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
  {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  */

    int ret = (int)CCommonDialog::Execute();
    if (mainWnd != NULL)
        FlashWindow(mainWnd, FALSE);

    return ret;
}

// move a child window by dx and dy
void OffsetChildWindow(HWND hDialog, int resID, int dx, int dy)
{
    HWND hWnd = GetDlgItem(hDialog, resID);
    RECT windowR;
    GetWindowRect(hWnd, &windowR);
    POINT p;
    p.x = windowR.left;
    p.y = windowR.top;
    ScreenToClient(hDialog, &p);
    SetWindowPos(hWnd, NULL, p.x + dx, p.y + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

BOOL CMessageBox::EscapeEnabled()
{
    DWORD flagsType = Flags & MSGBOXEX_TYPEMASK;
    if (flagsType == MSGBOXEX_ABORTRETRYIGNORE)
        return (Flags & MSGBOXEX_ESCAPEENABLED) != 0;
    if (flagsType == MSGBOXEX_YESNO)
        return (Flags & MSGBOXEX_ESCAPEENABLED) != 0;
    else
        return TRUE;
}

// Insert breaks into text that exceeds maxWidth, using the font selected in hDC.
// With preserveWordWrap, leave lines that fit using native word wrapping for the static control.
// Return NULL if no breaks were needed or the conversion failed.

char* DuplicateStrAndInsertEOLs(const char* src, HDC hDC, int maxWidth, bool preserveWordWrap)
{
    if (src == NULL || *src == 0)
        return NULL;
    try
    {
        const std::wstring wide = MessageBoxTextToWide(src);
        if (wide.empty())
            return NULL;
        std::vector<int> widths(wide.size() + 1, 0);
        SIZE size;
        if (!GetTextExtentExPointW(hDC, wide.c_str(), (int)wide.size(), 0,
                                  NULL, widths.data() + 1, &size))
            return NULL;

        std::wstring wrapped;
        int lineWidth = 0;
        bool changed = false;
        size_t lineEnd = 0;
        for (size_t i = 0; i < wide.size();)
        {
            if (preserveWordWrap && i == lineEnd)
            {
                const size_t eol = wide.find_first_of(L"\r\n", i);
                lineEnd = eol == std::wstring::npos ? wide.size() : eol + 1;
                RECT lineRect = {0, 0, maxWidth, 0};
                DrawTextW(hDC, wide.c_str() + i, (int)(lineEnd - i), &lineRect,
                          DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_EXPANDTABS | DT_NOPREFIX);
                if (lineRect.right <= maxWidth)
                {
                    wrapped.append(wide, i, lineEnd - i);
                    i = lineEnd;
                    lineWidth = 0;
                    continue;
                }
            }

            // Measure and copy a complete Unicode scalar. Never insert an EOL
            // between UTF-8 bytes or between the halves of a surrogate pair.
            size_t next = i + 1;
            if (wide[i] >= 0xD800 && wide[i] <= 0xDBFF && next < wide.size() &&
                wide[next] >= 0xDC00 && wide[next] <= 0xDFFF)
                ++next;
            const int width = widths[next] - widths[i];
            if (wide[i] == L'\r' || wide[i] == L'\n')
                lineWidth = 0;
            else
            {
                if (lineWidth > 0 && lineWidth + width > maxWidth)
                {
                    wrapped += L'\n';
                    lineWidth = 0;
                    changed = true;
                }
                lineWidth += width;
            }
            wrapped.append(wide, i, next - i);
            i = next;
        }
        if (!changed)
            return NULL;
        const int bytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
            wrapped.c_str(), -1, NULL, 0, NULL, NULL);
        if (bytes <= 0)
            return NULL;
        char* text = (char*)malloc(bytes);
        if (text == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return NULL;
        }
        if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wrapped.c_str(), -1,
                              text, bytes, NULL, NULL) != bytes)
        {
            free(text);
            return NULL;
        }
        return text;
    }
    catch (const std::bad_alloc&)
    {
        TRACE_E(LOW_MEMORY);
        return NULL;
    }
}

BOOL CMessageBox::CopyToClipboard()
{
    const char* separator = "---------------------------\r\n";

    // compute the total buffer size
    const char* text = Text.Get();
    int urlTextLen = 0;
    if (URL != NULL)
    {
        urlTextLen += (int)strlen(URL) + 4;
        if (URLText != NULL)
            urlTextLen += (int)strlen(URLText) + 4;
    }
    int buffSize = 4 * (int)strlen(separator) +
                   (int)strlen(Title) +
                   2 * (int)strlen(text) + // every character may be '\n'; we'll convert them to "\r\n"
                   urlTextLen +
                   MESSAGEBOX_MAXBUTTONS * (100 + 2 + 4) + // max number of characters in a button we're willing to handle
                   50;                                     // extra space for "\r\n"
    if (CheckText != NULL)
        buffSize += 300 + 2 + (int)strlen(separator);

    char* buff = (char*)malloc(buffSize);
    if (buff == NULL)
    {
        TRACE_E(LOW_MEMORY);
        return FALSE;
    }

    DWORD written = wsprintf(buff, "%s%s\r\n%s", separator, Title, separator);
    char* ptr = buff + written;

    // convert '\n' -> "\r\n"
    while (*text != 0)
    {
        if (*text == '\n')
            *ptr++ = '\r';
        *ptr++ = *text++;
    }

    if (URL != NULL)
    {
        ptr += wsprintf(ptr, "\r\n");
        if (URLText != NULL)
            ptr += wsprintf(ptr, "%s ", URLText);
        ptr += wsprintf(ptr, "%s", URL);
    }

    written = wsprintf(ptr, "\r\n%s", separator);
    ptr += written;

    // append list of buttons, remove '&'
    int i;
    for (i = 0; i < MESSAGEBOX_MAXBUTTONS; i++)
    {
        if (ButtonsID[i] != 0)
        {
            char btnText[100];
            GetDlgItemText(HWindow, ButtonsID[i], btnText, 100);
            btnText[99] = 0;
            RemoveAmpersands(btnText);

            written = wsprintf(ptr, "[%s]", btnText);
            ptr += written;
            if (i < MESSAGEBOX_MAXBUTTONS - 1 && ButtonsID[i + 1] != 0)
            {
                *ptr++ = ' ';
                *ptr++ = ' ';
                *ptr++ = ' ';
            }
        }
    }

    written = wsprintf(ptr, "\r\n%s", separator);
    ptr += written;

    // if a checkbox exists, append its text (strip the '&')
    if (CheckText != NULL)
    {
        char chkText[300];
        GetDlgItemText(HWindow, IDS_MSGBOX_CHECK, chkText, 300);
        chkText[299] = 0;
        RemoveAmpersands(chkText);
        written = wsprintf(ptr, "[ ] %s\r\n%s", chkText, separator);
        BOOL checked = IsDlgButtonChecked(HWindow, IDS_MSGBOX_CHECK) == BST_CHECKED;
        if (checked)
            ptr[1] = 'x';
        ptr += written;
    }

    *ptr = 0; // terminator

    BOOL ret = CopyTextToClipboard(buff);
    free(buff);

    return ret;
}

INT_PTR
CMessageBox::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // unmask individual parts of the flag
        DWORD flagsType = Flags & MSGBOXEX_TYPEMASK;
        DWORD flagsIcon = Flags & MSGBOXEX_ICONMASK;
        DWORD flagsDef = Flags & MSGBOXEX_DEFMASK;
        DWORD flagsMode = Flags & MSGBOXEX_MODEMASK;
        DWORD flagsMisc = Flags & MSGBOXEX_MISCMASK;
        DWORD flagsEx = Flags & MSGBOXEX_EXMASK;
        BOOL scrollableText = (flagsEx & MSGBOXEX_SCROLLABLETEXT) != 0;

        if (!EscapeEnabled())
            EnableMenuItem(GetSystemMenu(HWindow, FALSE), SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);

        // set the window title and body text
        SetWindowTextUtf8Aware(HWindow, Title);
        if (Text.NeedTruncate())
            Text.TruncateText(GetDlgItem(HWindow, IDS_MSGBOX_TEXT), TRUE);
        std::wstring scrollableLabelText;
        std::wstring scrollableBodyText;
        if (scrollableText)
        {
            std::wstring fullText = Text.IsWide() ? Text.GetW() : MessageBoxTextToWide(Text.Get());
            size_t bodyPos = fullText.find(L"\r\n\r\n");
            size_t bodySkip = 4;
            if (bodyPos == std::wstring::npos)
            {
                bodyPos = fullText.find(L"\n\n");
                bodySkip = 2;
            }
            if (bodyPos != std::wstring::npos)
            {
                scrollableLabelText = fullText.substr(0, bodyPos);
                scrollableBodyText = fullText.substr(bodyPos + bodySkip);
            }
            else
            {
                scrollableLabelText = fullText;
            }
            SetWindowTextW(GetDlgItem(HWindow, IDS_MSGBOX_TEXT), scrollableLabelText.c_str());
        }
        else
            SetDlgItemTextUtf8Aware(HWindow, IDS_MSGBOX_TEXT, Text.Get());

        const char* urlText = NULL;
        if (URL != NULL)
        {
            CHyperLink* hl = new CHyperLink(HWindow, IDS_MSGBOX_URL);
            hl->SetActionOpen(URL);
            urlText = URLText != NULL ? URLText : URL;
            SetDlgItemTextUtf8Aware(HWindow, IDS_MSGBOX_URL, urlText);
        }
        else
            DestroyWindow(GetDlgItem(HWindow, IDS_MSGBOX_URL));

        // space between the buttons and the horizontal line / bottom of the dialog
        RECT lineR;
        GetWindowRect(GetDlgItem(HWindow, IDC_MSGBOX_LINE), &lineR);
        RECT btnR;
        GetWindowRect(GetDlgItem(HWindow, IDC_MSGBOX_1), &btnR);
        int btnBottomMargin = lineR.top - btnR.bottom;

        // text for the checkbox
        int checkLineH = 0;
        BOOL hintVisible = FALSE;
        char* hintLabel = NULL;
        if (CheckText != NULL)
        {
            if (flagsEx & MSGBOXEX_HINT)
            {
                // parse CheckText and locate two '\t' characters
                // after the first '\t' is the "clickable" text, which we display next to the checkbox
                // after the second '\t' is the actual hint, which is shown when the clickable text is clicked
                hintLabel = CheckText;
                while (*hintLabel != '\t' && *hintLabel != 0)
                    hintLabel++;
                char* hintText = hintLabel;
                if (*hintText == '\t')
                    hintText++;
                while (*hintText != '\t' && *hintText != 0)
                    hintText++;
                if (hintLabel > CheckText && *hintLabel != 0 &&
                    hintText > CheckText && *hintText != 0 &&
                    hintText > hintLabel)
                {
                    *hintLabel = 0;
                    hintLabel++;
                    *hintText = 0;
                    hintText++;

                    CHyperLink* hl = new CHyperLink(HWindow, IDS_MSGBOX_HINT, STF_DOTUNDERLINE);
                    if (hl != NULL)
                    {
                        SetDlgItemTextUtf8Aware(HWindow, IDS_MSGBOX_HINT, hintLabel);
                        hl->SetActionShowHint(hintText);
                        hintVisible = TRUE;
                    }
                }
                else
                    TRACE_E("CMessageBox: MSGBOXEX_HINT was specified, but has CheckText invalid syntax.");
            }
            else
            {
                // TAB has no place in a checkbox (W2K shows a vertical bar, XP shows nothing)
                char* p = CheckText;
                while (*p != '\t' && *p != 0)
                    p++;
                if (*p == '\t')
                {
                    TRACE_E("CMessageBox: CheckText contains TAB character while MSGBOXEX_HINT was not specified. Trimming.");
                    *p = 0;
                }
            }

            SetDlgItemTextUtf8Aware(HWindow, IDS_MSGBOX_CHECK, CheckText);
        }
        else
        {
            if (flagsEx & MSGBOXEX_HINT)
                TRACE_E("CMessageBox: MSGBOXEX_HINT has sense only if CheckText is specified");

            RECT r1;
            GetWindowRect(GetDlgItem(HWindow, IDC_MSGBOX_LINE), &r1);
            ScreenToClient(HWindow, (LPPOINT)&r1);
            RECT r2;
            GetClientRect(HWindow, &r2);
            checkLineH = r2.bottom - r1.top + 1;

            DestroyWindow(GetDlgItem(HWindow, IDC_MSGBOX_LINE));
            DestroyWindow(GetDlgItem(HWindow, IDS_MSGBOX_CHECK));
        }
        if (!hintVisible)
            DestroyWindow(GetDlgItem(HWindow, IDS_MSGBOX_HINT));

        // select the desired icon
        LPCTSTR iconID = 0;
        DWORD beepID = MB_OK;

        HICON hIcon;
        if (HOwnIcon != NULL)
        {
            if (flagsType == MSGBOXEX_YESNO || flagsType == MSGBOXEX_YESNOCANCEL)
                beepID = MB_ICONQUESTION;
            else
                beepID = MB_ICONASTERISK;
            hIcon = HOwnIcon;
        }
        else
        {
            switch (flagsIcon)
            {
            case MSGBOXEX_ICONHAND:
            {
                iconID = IDI_HAND;
                beepID = MB_ICONHAND;
                break;
            }

            case MSGBOXEX_ICONQUESTION:
            {
                iconID = IDI_QUESTION;
                beepID = MB_ICONQUESTION;
                break;
            }

            case MSGBOXEX_ICONEXCLAMATION:
            {
                iconID = IDI_EXCLAMATION;
                beepID = MB_ICONEXCLAMATION;
                break;
            }

            case MSGBOXEX_ICONINFORMATION:
            {
                iconID = IDI_INFORMATION;
                beepID = MB_ICONASTERISK;
                break;
            }
            }

            hIcon = NULL;
            if (iconID != 0)
                hIcon = SalLoadIcon(NULL, iconID, ICONSIZE_32);
        }

        int iconWidth = 0;
        int topMargin = 0;
        int iconHeight = 0;
        if (hIcon != NULL)
        {
            RECT r;
            GetWindowRect(GetDlgItem(HWindow, IDI_MSGBOX_ICON), &r);
            POINT p;
            p.x = r.left;
            p.y = r.top;
            ScreenToClient(HWindow, &p);
            topMargin = p.y;
            iconHeight = r.bottom - r.top;
            SendDlgItemMessage(HWindow, IDI_MSGBOX_ICON, STM_SETICON, (WPARAM)hIcon, 0);
        }
        else
        {
            RECT r1, r2;
            GetWindowRect(GetDlgItem(HWindow, IDS_MSGBOX_TEXT), &r1);
            POINT p;
            p.x = r1.left;
            p.y = r1.top;
            ScreenToClient(HWindow, &p);
            topMargin = p.y;
            GetWindowRect(GetDlgItem(HWindow, IDI_MSGBOX_ICON), &r2);
            iconWidth = r1.left - r2.left;
            DestroyWindow(GetDlgItem(HWindow, IDI_MSGBOX_ICON));
        }

        // get the desktop rectangle where we will be positioned
        RECT clipRect;
        HWND hParent = Parent;
        if (hParent != NULL)
            hParent = GetTopVisibleParent(hParent);
        MultiMonGetClipRectByWindow(Parent, &clipRect, NULL);

        // measure the text size
        HDC hDC = HANDLES(GetDC(HWindow));
        HFONT hOldFont = (HFONT)SelectObject(hDC, (HFONT)SendMessage(HWindow, WM_GETFONT, 0, 0));
        RECT tR;
        GetClientRect(GetDlgItem(HWindow, IDS_MSGBOX_TEXT), &tR);
        RECT textR = tR;
        RECT tRCheck = tR;
        RECT tRHint = tR;

        // test the average character width of the font
        const char* FONT_TEST_TEXT = "ABCDEabcde12345";
        RECT fontR = {0};
        DrawText(hDC, FONT_TEST_TEXT, -1, &fontR, DT_CALCRECT | DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
        int fontCharWidth = (fontR.right - fontR.left) / (int)strlen(FONT_TEST_TEXT);
        int fontCharHeight = fontR.bottom - fontR.top;

        // maximum width relative to the desktop where the dialog will appear
        int maxTextWidth = (int)((clipRect.right - clipRect.left) / 1.8);
        const bool narrowText = (Flags & MSGBOXEX_NARROWTEXT) != 0;
        const int textColumns = narrowText ? 54 : 90;
        maxTextWidth = min(maxTextWidth, fontCharWidth * textColumns);

        tR.right = maxTextWidth;
        if (scrollableText)
        {
            DrawTextW(hDC, scrollableLabelText.c_str(), -1, &tR, DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_EXPANDTABS | DT_NOPREFIX);
        }
        else
            DrawTextW(hDC, MessageBoxTextToWide(Text.Get()).c_str(), -1, &tR, DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_EXPANDTABS | DT_NOPREFIX);

        bool needsHardWrap = tR.right > maxTextWidth;
        if (!needsHardWrap && !scrollableText && (Flags & MSGBOXEX_SHIELDONOKBTN))
        {
            // A full-width character inside a path can hide the size of the
            // unbroken component from the usual word-wrap measurement.
            RECT pathRect = {0, 0, maxTextWidth, 0};
            DrawTextW(hDC, MessageBoxTextToWide(Text.Get()).c_str(), -1, &pathRect,
                      DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_NOFULLWIDTHCHARBREAK | DT_EXPANDTABS | DT_NOPREFIX);
            needsHardWrap = pathRect.right > maxTextWidth;
        }
        if (needsHardWrap && !scrollableText)
        {
            // text width exceeds maxTextWidth limit, so we create a new one
            // text into which we will insert hard line breaks
            const char* newText = DuplicateStrAndInsertEOLs(Text.Get(), hDC, maxTextWidth, narrowText);
            if (newText != NULL)
            {
                tR.right = maxTextWidth;
                const UINT wrapFlags = narrowText ? DT_WORDBREAK : 0;
                DrawTextW(hDC, MessageBoxTextToWide(newText).c_str(), -1, &tR,
                          DT_CALCRECT | DT_LEFT | DT_EXPANDTABS | DT_NOPREFIX | wrapFlags);
                HWND textControl = GetDlgItem(HWindow, IDS_MSGBOX_TEXT);
                if (!narrowText)
                {
                    // In this mode the inserted line breaks define the layout.
                    LONG style = GetWindowLong(textControl, GWL_STYLE);
                    SetWindowLong(textControl, GWL_STYLE, (style & ~SS_TYPEMASK) | SS_LEFTNOWORDWRAP);
                }
                SetDlgItemTextUtf8Aware(HWindow, IDS_MSGBOX_TEXT, newText);
                free((void*)newText);
            }
        }
        else if (!scrollableText)
        {
            // decrease the text width until the lines are optimally filled
            // a bit time-consuming, but there's no need to rush
            RECT iterRect = tR;
            int goodRight;
            do
            {
                goodRight = iterRect.right;
                iterRect.right -= 5; // step by five pixels
                DrawTextW(hDC, MessageBoxTextToWide(Text.Get()).c_str(), -1, &iterRect, DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_EXPANDTABS | DT_NOPREFIX);
                //        TRACE_I("Iter: right="<<iterRect.right);
            } while (iterRect.bottom == tR.bottom && iterRect.right < goodRight && iterRect.right >= 0);
            tR.right = goodRight;
        }


        // Long consent descriptions must remain readable without pushing the
        // confirmation and cancellation controls off the available screen.
        const int workHeight = clipRect.bottom - clipRect.top;
        const bool oversizedConsent = !scrollableText && (Flags & MSGBOXEX_SHIELDONOKBTN) &&
                                      workHeight > 0 && tR.bottom > workHeight / 2;
        if (oversizedConsent)
        {
            // Keep the original text in the read-only edit so it can be
            // scrolled and copied without the display-only hard line breaks.
            const std::wstring fullText = Text.IsWide() ? Text.GetW() : MessageBoxTextToWide(Text.Get());
            scrollableBodyText.reserve(fullText.size());
            for (size_t i = 0; i < fullText.size(); ++i)
            {
                if (fullText[i] == L'\n' && (i == 0 || fullText[i - 1] != L'\r'))
                    scrollableBodyText += L'\r';
                scrollableBodyText += fullText[i];
            }
            scrollableText = TRUE;
            tR = {0, 0, maxTextWidth, 0};
            SetDlgItemTextW(HWindow, IDS_MSGBOX_TEXT, L"");
        }

        int scrollableEditTopMargin = fontCharHeight / 2;
        int scrollableEditHeight = 0;
        if (scrollableText)
        {
            tR.right = max(tR.right, textR.right);
            if (tR.right > maxTextWidth)
                tR.right = maxTextWidth;
            scrollableEditHeight = fontCharHeight * 10;
            if (oversizedConsent)
                scrollableEditHeight = min(scrollableEditHeight, workHeight / 2);
            tR.bottom += scrollableEditTopMargin + scrollableEditHeight;
        }

        // if there's a URL below the text, we add it to the text height for simplicity
        RECT urlR = {0};
        if (urlText != NULL)
        {
            DrawText(hDC, urlText, -1, &urlR, DT_CALCRECT | DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
            tR.bottom += urlR.bottom; // URL height
        }

        BOOL multiline = tR.bottom > textR.bottom;
        if (CheckText != NULL)
        {
            DrawText(hDC, CheckText, -1, &tRCheck, DT_SINGLELINE | DT_CALCRECT | DT_LEFT | DT_EXPANDTABS);
            //tRCheck.right -= (3 * tRCheck.bottom) / 2;
        }
        else
            memset(&tRCheck, 0, sizeof(tRCheck));
        if (hintVisible)
            DrawText(hDC, hintLabel, -1, &tRHint, DT_SINGLELINE | DT_CALCRECT | DT_LEFT);
        else
            memset(&tRHint, 0, sizeof(tRHint));
        int hintWidth = tRHint.right - tRHint.left;
        SelectObject(hDC, hOldFont);
        HANDLES(ReleaseDC(HWindow, hDC));

        int deltaY = 0;
        if (tR.bottom > iconHeight)
            deltaY = tR.bottom - iconHeight;
        if (hIcon == NULL)
            deltaY -= 2 * topMargin;
        deltaY += fontCharHeight;

        // assign the buttons
        int btnText[MESSAGEBOX_MAXBUTTONS];
        int btnID[MESSAGEBOX_MAXBUTTONS];
        int btnCount = 0;
        switch (flagsType)
        {
        case MSGBOXEX_OKCANCEL:
        {
            btnText[btnCount] = IDS_BUTTON_OK;
            btnID[btnCount++] = DIALOG_OK;
            btnText[btnCount] = IDS_BUTTON_CANCEL;
            btnID[btnCount++] = DIALOG_CANCEL;
            break;
        }

        case MSGBOXEX_ABORTRETRYIGNORE:
        {
            btnText[btnCount] = IDS_BUTTON_ABORT;
            btnID[btnCount++] = DIALOG_ABORT;
            btnText[btnCount] = IDS_BUTTON_RETRY;
            btnID[btnCount++] = DIALOG_RETRY;
            btnText[btnCount] = IDS_BUTTON_IGNORE;
            btnID[btnCount++] = DIALOG_IGNORE;
            break;
        }

        case MSGBOXEX_YESNOCANCEL:
        {
            btnText[btnCount] = IDS_BUTTON_YES;
            btnID[btnCount++] = DIALOG_YES;
            btnText[btnCount] = IDS_BUTTON_NO;
            btnID[btnCount++] = DIALOG_NO;
            btnText[btnCount] = IDS_BUTTON_CANCEL;
            btnID[btnCount++] = DIALOG_CANCEL;
            break;
        }

        case MSGBOXEX_YESNO:
        {
            btnText[btnCount] = IDS_BUTTON_YES;
            btnID[btnCount++] = DIALOG_YES;
            btnText[btnCount] = IDS_BUTTON_NO;
            btnID[btnCount++] = DIALOG_NO;
            break;
        }

        case MSGBOXEX_RETRYCANCEL:
        {
            btnText[btnCount] = IDS_BUTTON_RETRY;
            btnID[btnCount++] = DIALOG_RETRY;
            btnText[btnCount] = IDS_BUTTON_CANCEL;
            btnID[btnCount++] = DIALOG_CANCEL;
            break;
        }

        case MSGBOXEX_CANCELTRYCONTINUE:
        {
            btnText[btnCount] = IDS_BUTTON_CANCEL;
            btnID[btnCount++] = DIALOG_CANCEL;
            btnText[btnCount] = IDS_BUTTON_TRY;
            btnID[btnCount++] = DIALOG_TRYAGAIN;
            btnText[btnCount] = IDS_BUTTON_CONTINUE;
            btnID[btnCount++] = DIALOG_CONTINUE;
            break;
        }

        case MSGBOXEX_CONTINUEABORT:
        {
            btnText[btnCount] = IDS_BUTTON_CONTINUE;
            btnID[btnCount++] = DIALOG_CONTINUE;
            btnText[btnCount] = IDS_BUTTON_ABORT;
            btnID[btnCount++] = DIALOG_ABORT;
            break;
        }

        case MSGBOXEX_YESNOOKCANCEL:
        {
            btnText[btnCount] = IDS_BUTTON_YES;
            btnID[btnCount++] = DIALOG_YES;
            btnText[btnCount] = IDS_BUTTON_NO;
            btnID[btnCount++] = DIALOG_NO;
            btnText[btnCount] = IDS_BUTTON_OK;
            btnID[btnCount++] = DIALOG_OK;
            btnText[btnCount] = IDS_BUTTON_CANCEL;
            btnID[btnCount++] = DIALOG_CANCEL;
            break;
        }

        default: //case MSGBOXEX_OK:
        {
            // if an unknown flag falls through, we will behave like the MSGBOXEX_OK variant
            if (flagsType != MSGBOXEX_OK)
                TRACE_E("CMessageBox: unknown flags: " << Flags);

            btnText[btnCount] = IDS_BUTTON_OK;
            btnID[btnCount++] = DIALOG_OK;
            break;
        }
        }
        if (flagsMisc & MSGBOXEX_HELP)
        {
            if (flagsType == MSGBOXEX_YESNOOKCANCEL)
            {
                TRACE_E("Invalid flags combination, message box can have only 4 buttons.");
            }
            else
            {
                btnText[btnCount] = IDS_BUTTON_HELP;
                btnID[btnCount++] = IDHELP;
            }
        }

        // detection of the button dimensions and the spacing between buttons
        RECT buttonR1;
        GetWindowRect(GetDlgItem(HWindow, IDC_MSGBOX_1), &buttonR1);
        RECT buttonR2;
        GetWindowRect(GetDlgItem(HWindow, IDC_MSGBOX_2), &buttonR2);
        int btnWidth = buttonR1.right - buttonR1.left;
        int btnHeight = buttonR1.bottom - buttonR1.top;
        int btnMargin = buttonR2.left - buttonR1.right;
        POINT p;
        p.x = buttonR1.left;
        p.y = buttonR1.top;
        ScreenToClient(HWindow, &p);
        int btnY = p.y + deltaY;

        // configure buttons (IDs, text, visibility)
        int origBtnID[MESSAGEBOX_MAXBUTTONS] = {IDC_MSGBOX_1, IDC_MSGBOX_2, IDC_MSGBOX_3, IDC_MSGBOX_4};
        HWND origBtnWnd[MESSAGEBOX_MAXBUTTONS];
        int btnAddedWidth = 0;
        int i;
        for (i = 0; i < MESSAGEBOX_MAXBUTTONS; i++)
        {
            HWND hButton = GetDlgItem(HWindow, origBtnID[i]);
            origBtnWnd[i] = hButton;
            if (i < btnCount)
            {
                // assign ID
                ButtonsID[i] = btnID[i];
                SetWindowLongPtr(hButton, GWLP_ID, btnID[i]);

                // assign text
                BOOL btnTextWasSet = FALSE;
                if (AliasBtnNames != NULL) // alias button names
                {
                    char tmpBuff[1000];
                    char seps[] = "\t";
                    if (i == 0 && strlen(AliasBtnNames) > 999)
                        TRACE_E("AliasBtnNames is too long");
                    lstrcpyn(tmpBuff, AliasBtnNames, 1000);

                    char* aliasID = strtok(tmpBuff, seps);
                    char* aliasName = strtok(NULL, seps);
                    while (aliasID != NULL && aliasName != NULL)
                    {
                        int id = atoi(aliasID);
                        if (btnID[i] == id)
                        {
                            btnTextWasSet = TRUE;
                            SetWindowTextUtf8Aware(hButton, aliasName);

                            // measure whether the button needs to be expanded
                            char btnText2[300];
                            lstrcpyn(btnText2, aliasName, 300);
                            RemoveAmpersands(btnText2);
                            HFONT hFont = (HFONT)SendMessage(hButton, WM_GETFONT, 0, 0);
                            SIZE sz;
                            HDC hDC2 = HANDLES(GetDC(HWindow));
                            HFONT hOldFont2 = (HFONT)SelectObject(hDC2, hFont);
                            GetTextExtentPoint32(hDC2, btnText2, (int)strlen(btnText2), &sz);
                            SelectObject(hDC2, hOldFont2);
                            HANDLES(ReleaseDC(HWindow, hDC2));

                            int neededBtnWidth = sz.cx + btnWidth / 2;
                            if (neededBtnWidth > btnWidth)
                            {
                                btnAddedWidth += neededBtnWidth - btnWidth;
                                SetWindowPos(hButton, NULL, 0, 0, neededBtnWidth, btnHeight,
                                             SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE);
                            }
                            break;
                        }
                        aliasID = strtok(NULL, seps);
                        aliasName = strtok(NULL, seps);
                    }
                }
                if (!btnTextWasSet)
                    SetWindowTextUtf8Aware(hButton, LoadStr(btnText[i]));

                // request to receive Ctrl+C in the form of WM_COPY
                CKeyForwarderWindow* wnd = new CKeyForwarderWindow(HWindow, btnID[i]);
                if (wnd != NULL && wnd->HWindow == NULL)
                    delete wnd; // attaching failed - manually delete
            }
            else
            {
                ButtonsID[i] = 0;
                // remove unnecessary buttons
                DestroyWindow(hButton);
            }
        }

        // total width of buttons and gaps between them
        int totalBtnWidth = btnWidth * btnCount + btnMargin * (btnCount - 1) + btnAddedWidth;

        // adjust dialog dimensions
        RECT windowR;
        GetWindowRect(HWindow, &windowR);
        int width = windowR.right - windowR.left;
        int height = windowR.bottom - windowR.top - checkLineH;
        const int scrollableWindowWidth = 620;
        const int scrollableWindowHeight = 300;

        RECT clientR;
        GetClientRect(HWindow, &clientR);

        // adjust the dialog width: the text, checkbox and buttons must fit with margins
        int checkAndHint = tRCheck.right;
        if (hintVisible)
            checkAndHint += hintWidth;
        int deltaX = max(tR.right, checkAndHint) - textR.right - iconWidth;

        if (clientR.right + deltaX < totalBtnWidth + 2 * btnBottomMargin)
            deltaX = totalBtnWidth + 2 * btnBottomMargin - clientR.right;
        if (scrollableText && !oversizedConsent)
        {
            deltaX = scrollableWindowWidth - width;
            deltaY = scrollableWindowHeight - height;
            btnY = p.y + deltaY;
            tR.right = textR.right + deltaX + iconWidth;
        }

        // reduce the text height
        GetWindowRect(GetDlgItem(HWindow, IDS_MSGBOX_TEXT), &textR);
        p.x = textR.left;
        ScreenToClient(HWindow, &p);
        // text is vertically centered relative to the icon
        p.y = topMargin + (iconHeight - tR.bottom - tR.top) / 2;
        // but it must not extend above it
        if (p.y < topMargin)
            p.y = topMargin;
        HWND hText = GetDlgItem(HWindow, IDS_MSGBOX_TEXT);
        if (scrollableText)
        {
            int labelHeight = tR.bottom - tR.top - scrollableEditTopMargin - scrollableEditHeight;
            SetWindowPos(hText, NULL, p.x - iconWidth, p.y,
                         tR.right - tR.left, labelHeight,
                         SWP_NOZORDER);
            int editHeight = oversizedConsent ? scrollableEditHeight :
                                                 max(fontCharHeight * 4, btnY - btnBottomMargin - (p.y + labelHeight + scrollableEditTopMargin));
            DWORD editStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL |
                              ES_LEFT | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL;
            if (!oversizedConsent)
                editStyle |= WS_HSCROLL | ES_AUTOHSCROLL;
            HWND hEdit = CreateWindowExW(0, L"EDIT", L"", editStyle,
                                         p.x - iconWidth + 1, p.y + labelHeight + scrollableEditTopMargin + 1,
                                         tR.right - tR.left - 2, editHeight - 2,
                                         HWindow, (HMENU)(INT_PTR)IDS_MSGBOX_URL, HInstance, NULL);
            SendMessage(hEdit, WM_SETFONT, SendMessage(HWindow, WM_GETFONT, 0, 0), TRUE);
            const BOOL textSet = SetWindowTextW(hEdit, scrollableBodyText.c_str());
            // Do not request approval if the protected path or scope was
            // truncated while creating the scrollable description.
            if (oversizedConsent && (!textSet || GetWindowTextLengthW(hEdit) != (int)scrollableBodyText.size()))
            {
                EndDialog(HWindow, IDCANCEL);
                return FALSE;
            }
            DarkModeApplyWindow(hEdit);
            if (DarkModeShouldUseDarkColors())
            {
                DarkModeFixScrollbars();
                DarkModeAllowDarkScrollbars(hEdit);
            }
            else
                DarkModeDisallowDarkScrollbars(hEdit);
        }
        else
        {
            SetWindowPos(hText, NULL, p.x - iconWidth, p.y,
                         tR.right - tR.left, tR.bottom - tR.top,
                         SWP_NOZORDER);
        }

        if (urlText != NULL)
        {
            SetWindowPos(GetDlgItem(HWindow, IDS_MSGBOX_URL), NULL, p.x - iconWidth, p.y + tR.bottom - tR.top - (urlR.bottom - urlR.top),
                         tR.right - tR.left, urlR.bottom - urlR.top, SWP_NOZORDER);
        }

        // the actual dialog
        SetWindowPos(HWindow, NULL, 0, 0, width + deltaX, height + deltaY,
                     SWP_NOZORDER | SWP_NOMOVE);

        GetClientRect(HWindow, &clientR);

        // arrange the buttons
        int x = (clientR.right - totalBtnWidth) / 2;
        if (WindowsVistaAndLater)
            x = clientR.right - totalBtnWidth - btnBottomMargin;
        BackgroundSeparator = btnY - btnBottomMargin + 1;
        for (i = 0; i < btnCount; i++)
        {
            SetWindowPos(origBtnWnd[i], NULL, x, btnY, 0, 0,
                         SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSIZE);

            RECT buttonRect;
            GetWindowRect(origBtnWnd[i], &buttonRect);
            x += (buttonRect.right - buttonRect.left) + btnMargin;
        }

        int defIndex = 0;
        switch (flagsDef)
        {
        case MSGBOXEX_DEFBUTTON2:
            defIndex = 1;
            break;
        case MSGBOXEX_DEFBUTTON3:
            defIndex = 2;
            break;
        case MSGBOXEX_DEFBUTTON4:
            defIndex = 3;
            break;
        default:
        {
            if (flagsDef != MSGBOXEX_DEFBUTTON1)
                TRACE_E("CMessageBox: uknown flags: " << Flags);
            defIndex = 0;
        }
        }
        SendMessage(HWindow, DM_SETDEFID, btnID[defIndex], 0);
        SetFocus(GetDlgItem(HWindow, btnID[defIndex]));

// remove the following definitions once they are included...
#define BCM_FIRST 0x1600 // Button control messages
#define BCM_SETSHIELD (BCM_FIRST + 0x000C)

        if (WindowsVistaAndLater)
        {
            // The explicit privileged action may differ from the default
            // button, which can remain Cancel for safe keyboard behavior.
            const int shieldButton = (Flags & MSGBOXEX_SHIELDONOKBTN) ? IDOK :
                                     ((flagsEx & MSGBOXEX_SHIELDONDEFBTN) ? btnID[defIndex] : 0);
            if (shieldButton != 0)
            {
                HWND button = GetDlgItem(HWindow, shieldButton);
                if (button != NULL)
                    SendMessage(button, BCM_SETSHIELD, 0, TRUE);
            }
        }

        // move the checkbox and line
        if (CheckText != NULL)
        {
            OffsetChildWindow(HWindow, IDC_MSGBOX_LINE, 0, deltaY);
            OffsetChildWindow(HWindow, IDS_MSGBOX_CHECK, 0, deltaY);

            RECT r;
            GetWindowRect(GetDlgItem(HWindow, IDC_MSGBOX_LINE), &r);
            p.x = r.left;
            p.y = r.top;
            ScreenToClient(HWindow, &p);
            SetWindowPos(GetDlgItem(HWindow, IDC_MSGBOX_LINE), NULL, p.x, p.y,
                         clientR.right - 2 * p.x, r.bottom - r.top, SWP_NOZORDER);

            GetWindowRect(GetDlgItem(HWindow, IDS_MSGBOX_CHECK), &r);
            p.x = r.left;
            p.y = r.top;
            ScreenToClient(HWindow, &p);
            int checkBoxHeight = r.bottom - r.top;
            SetWindowPos(GetDlgItem(HWindow, IDS_MSGBOX_CHECK), NULL, p.x, p.y,
                         tRCheck.right + 3 * p.x, r.bottom - r.top, SWP_NOZORDER);

            // forward Ctrl+C as a WM_COPY message
            CKeyForwarderWindow* wnd = new CKeyForwarderWindow(HWindow, IDS_MSGBOX_CHECK);
            if (wnd != NULL && wnd->HWindow == NULL)
                delete wnd; // attaching failed - manually delete

            if (hintVisible)
            {
                GetWindowRect(GetDlgItem(HWindow, IDS_MSGBOX_HINT), &r);
                int hintHeight = r.bottom - r.top;
                SetWindowPos(GetDlgItem(HWindow, IDS_MSGBOX_HINT), NULL,
                             clientR.right - hintWidth - p.x, p.y + (checkBoxHeight - hintHeight) / 2,
                             hintWidth, hintHeight, SWP_NOZORDER);
            }
        }

        //      MessageBox(Parent, Text.Get(), Title, Flags);  // experimental

        // beep - like a proper message box
        if ((Flags & MSGBOXEX_SILENT) == 0)
            MessageBeep(beepID);

        // let it be centered
        CCommonDialog::DialogProc(uMsg, wParam, lParam);

        // on Windows 2000, when launched via a shortcut with MAXIMIZED set
        // the dialog appeared maximized; SC_RESTORE fixes that
        SendMessage(HWindow, WM_SYSCOMMAND, SC_RESTORE, 0);

        if (Flags & MB_TASKMODAL)
            TRACE_E("MB_TASKMODAL flags is not implemented.");

        if ((Flags & MB_SYSTEMMODAL) || (Flags & MB_TOPMOST))
            SetWindowPos(HWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);

        if (Flags & MSGBOXEX_SETFOREGROUND)
            SetForegroundWindow(HWindow);

        return FALSE; // prevent the system from setting the default keyboard focus
    }

    case WM_ERASEBKGND:
    {
        if (WindowsVistaAndLater)
        {
            HDC hDC = (HDC)wParam;
            RECT r;
            GetClientRect(HWindow, &r);
            RECT rOrig = r;
            int ySeparator = BackgroundSeparator;
            const bool useDark = DarkModeShouldUseDarkColors();
            const bool useFace = MessageBoxUseButtonFace() != FALSE;
            r.bottom = ySeparator;
            if (useDark)
            {
                HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
                FillRect(hDC, &r, dialogBrush);
            }
            else if (useFace)
                FillRect(hDC, &r, (HBRUSH)(COLOR_BTNFACE + 1));
            else
                FillRect(hDC, &r, (HBRUSH)(COLOR_WINDOW + 1));
            r = rOrig;
            r.top = ySeparator;
            r.bottom = r.top + 1;
            FillRect(hDC, &r, useDark ? (HBRUSH)(COLOR_BTNSHADOW + 1) : (HBRUSH)(COLOR_3DLIGHT + 1));
            r = rOrig;
            r.top = ySeparator + 1;
            if (useDark)
            {
                HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
                FillRect(hDC, &r, dialogBrush);
            }
            else
                FillRect(hDC, &r, (HBRUSH)(COLOR_BTNFACE + 1));

            HWND hEdit = GetDlgItem(HWindow, IDS_MSGBOX_URL);
            if (hEdit != NULL)
            {
                RECT editR;
                GetWindowRect(hEdit, &editR);
                MapWindowPoints(NULL, HWindow, (POINT*)&editR, 2);
                InflateRect(&editR, 1, 1);
                HBRUSH borderBrush = CreateSolidBrush(useDark ? RGB(56, 56, 56) : GetSysColor(COLOR_WINDOWFRAME));
                if (borderBrush != NULL)
                {
                    FrameRect(hDC, &editR, borderBrush);
                    DeleteObject(borderBrush);
                }
            }
            return TRUE;
        }
        else
            break;
    }

    case WM_SETTINGCHANGE:
    {
        if (DarkModeHandleSettingChange(uMsg, lParam))
        {
            HWND hEdit = GetDlgItem(HWindow, IDS_MSGBOX_URL);
            if (hEdit != NULL)
            {
                DarkModeApplyWindow(hEdit);
                if (DarkModeShouldUseDarkColors())
                {
                    DarkModeFixScrollbars();
                    DarkModeAllowDarkScrollbars(hEdit);
                }
                else
                    DarkModeDisallowDarkScrollbars(hEdit);
            }
            DarkModeApplyStaticTextColors(HWindow, NULL);
            InvalidateRect(HWindow, NULL, TRUE);
        }
        break;
    }

    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORSTATIC:
    {
        if (WindowsVistaAndLater)
        {
            LRESULT brush = 0;
            const bool handled = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
            DARKMODE_RETURN_IF_HANDLED(handled, brush);
            HDC hdcStatic = (HDC)wParam;
            HWND hwndStatic = (HWND)lParam;
            int resID = GetWindowLong(hwndStatic, GWL_ID);
            if (resID == IDI_MSGBOX_ICON || resID == IDS_MSGBOX_TEXT || resID == IDS_MSGBOX_URL)
            {
                if (DarkModeShouldUseDarkColors())
                {
                    const DarkModeColors& dmColors = DarkModeGetColors();
                    COLORREF textClr = dmColors.readableText;
                    COLORREF bgClr = dmColors.background;
                    SetTextColor(hdcStatic, textClr);
                    SetBkColor(hdcStatic, bgClr);
                    HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
                    return (INT_PTR)dialogBrush;
                }

                if (MessageBoxUseButtonFace())
                {
                    SetTextColor(hdcStatic, GetSysColor(COLOR_BTNTEXT));
                    SetBkColor(hdcStatic, GetSysColor(COLOR_BTNFACE));
                    return (INT_PTR)GetSysColorBrush(COLOR_BTNFACE);
                }
                SetTextColor(hdcStatic, GetSysColor(COLOR_WINDOWTEXT));
                SetBkColor(hdcStatic, GetSysColor(COLOR_WINDOW));
                return (INT_PTR)GetSysColorBrush(COLOR_WINDOW);
            }
            if (handled)
                return brush;
            break;
        }
        else
            break;
    }

    case WM_HELP:
    {
        if (Flags & MSGBOXEX_HELP)
            DialogProc(WM_COMMAND, IDHELP, 0);
        return TRUE;
    }

    case WM_COPY:
    {
        CopyToClipboard();
        return 0;
    }

    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case IDHELP:
        {
            HELPINFO hi;
            memset(&hi, 0, sizeof(hi));
            hi.cbSize = sizeof(hi);
            hi.iContextType = HELPINFO_WINDOW;
            hi.dwContextId = HelpID;
            GetCursorPos(&hi.MousePos);
            // if we have a callback, invoke it
            if (HelpCallback != NULL)
                HelpCallback(&hi);
            else
            { // otherwise send WM_HELP
                if (Parent != NULL)
                    SendMessage(Parent, WM_HELP, 0, (LPARAM)&hi);
                else
                    TRACE_E("CMessageBox::DialogProc(): received IDHELP: unable to send WM_HELP to parent (this message-box has no parent)!");
            }
            return TRUE;
        }

        // only these buttons close the dialog (clicks on the checkbox also arrive here)
        case DIALOG_OK:
        case DIALOG_CANCEL:
        case DIALOG_ABORT:
        case DIALOG_RETRY:
        case DIALOG_IGNORE:
        case DIALOG_YES:
        case DIALOG_NO:
        case DIALOG_TRYAGAIN:
        case DIALOG_CONTINUE:
        {
            if (LOWORD(wParam) == DIALOG_CANCEL && !EscapeEnabled()) // block VK_ESCAPE for some button combinations
                return TRUE;

            TransferData(ttDataFromWindow); // force transfer even when DIALOG_CANCEL is used (MSDN: If users select the option and click Cancel, this option does take effect. This setting is a meta-option, so it doesn't follow the standard Cancel behavior of leaving no side effect.)
            if (Modal)
            {
                // message boxes MSGBOXEX_OK and MSGBOXEX_YESNO must not return CANCEL (whereas MSGBOXEX_ABORTRETRYIGNORE does return CANCEL)
                if (LOWORD(wParam) == DIALOG_CANCEL)
                {
                    DWORD flagsType = Flags & MSGBOXEX_TYPEMASK;
                    if (flagsType == MSGBOXEX_OK)
                        wParam = MAKELPARAM(DIALOG_OK, HIWORD(wParam)); // cancel -> ok
                    if (flagsType == MSGBOXEX_YESNO)
                        wParam = MAKELPARAM(DIALOG_NO, HIWORD(wParam)); // cancel -> no
                }
                EndDialog(HWindow, wParam);
            }
            else
            {
                TRACE_E("CMessageBox is not modal!");
                DestroyWindow(HWindow);
            }
            return TRUE;
        }
        }
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//****************************************************************************
//
// SalMessageBox / SalMessageBoxEx
//

int SalMessageBox(HWND hParent, LPCTSTR lpText, LPCTSTR lpCaption, UINT uType)
{
    CALL_STACK_MESSAGE5("SalMessageBox(0x%p, %s, %s, 0x%X)", hParent, lpText, lpCaption, uType);

    // limitations that SalMessageBox cannot handle
    if (uType & MSGBOXEX_HELP)
    {
        TRACE_E("SalMessageBox: use SalMessageBoxEx with MSGBOXEX_HELP flag");
        uType &= ~MSGBOXEX_HELP;
    }

    // forward the call to SalMessageBoxEx
    MSGBOXEX_PARAMS params;
    memset(&params, 0, sizeof(params));
    params.HParent = hParent;
    params.Text = lpText;
    params.Caption = lpCaption;
    params.Flags = uType;
    return SalMessageBoxEx(&params);
}

int SalMessageBoxEx(const MSGBOXEX_PARAMS* params)
{
    return CMessageBox(params->HParent,
                       params->Flags,
                       params->Caption,
                       params->Text,
                       params->CheckBoxText,
                       params->CheckBoxValue,
                       params->HIcon,
                       params->ContextHelpId,
                       params->HelpCallback,
                       params->AliasBtnNames,
                       params->URL,
                       params->URLText)
        .Execute();
}
