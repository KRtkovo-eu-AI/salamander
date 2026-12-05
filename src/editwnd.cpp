// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-05 | Keep Unicode edit handlers in the common-controls subclass chain. | F7 must receive WM_NCDESTROY after WM_DESTROY. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
// | 2026-12-05 | Avoid updating a destroyed edit subclass. | Editing messages can synchronously close the control. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
// | 2026-12-05 | Keep the active selection end after copying. | Clipboard copy does not change the edit selection. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
// | 2026-12-05 | Preserve the direction of keyboard word selection. | The native edit control moves its caret to the upper selection bound. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
// | 2026-11-04 | Stop Ctrl+arrow on both sides of spaces too. | Spaces were still skipped while punctuation already stopped before and after. | | Composer |
// | 2026-11-04 | Stop Ctrl+arrow on punctuation and symbol runs. | Word movement skipped characters such as '-' and ':'. | | Grok 4.7 |

#include "precomp.h"
#include "common/winlibdpi.h"

#include "cfgdlg.h"
#include "mainwnd.h"
#include "plugins.h"
#include "fileswnd.h"
#include "editwnd.h"
#include "stswnd.h"
#include <uxtheme.h>

#include <Shlwapi.h>
#include "edit_word_break.h"

//*****************************************************************************
//
// InstallWordBreakProc
//
// Ctrl+Left/Right stops on both sides of a punctuation or symbol run.
// Keyboard movement is handled below. Double-click asks for WB_LEFT(index),
// then WB_RIGHT of that start plus one, and the callback returns that token.
//

static int EditWordAnsiToWide(const char* text, int textLen, int byteIndex, wchar_t* wide, int wideLen)
{
    int wideIndex;

    if (byteIndex <= 0 || text == NULL)
        return 0;
    if (byteIndex > textLen)
        byteIndex = textLen;
    wideIndex = MultiByteToWideChar(CP_ACP, 0, text, byteIndex, NULL, 0);
    if (wideIndex < 0)
        return 0;
    if (wideIndex > wideLen)
        return wideLen;
    return wideIndex;
}

static int EditWordWideToAnsi(const wchar_t* wide, int wideLen, int wideIndex, int textLen)
{
    int byteIndex;

    if (wideIndex <= 0 || wide == NULL)
        return 0;
    if (wideIndex > wideLen)
        wideIndex = wideLen;
    byteIndex = WideCharToMultiByte(CP_ACP, 0, wide, wideIndex, NULL, 0, NULL, NULL);
    if (byteIndex < 0)
        return 0;
    if (byteIndex > textLen)
        return textLen;
    return byteIndex;
}

int CALLBACK
EditWordBreakProc(char* text, int current, int textLen, int code)
{
    int wideLen;
    int wideCurrent;
    int wideResult;
    wchar_t* wide;

    CALL_STACK_MESSAGE5("EditWordBreakProc(0x%p, %d, %d, %d)", text, current, textLen, code);
    if (text == NULL || textLen <= 0)
        return 0;
    if (current < 0)
        current = 0;
    if (current > textLen)
        current = textLen;

    wideLen = MultiByteToWideChar(CP_ACP, 0, text, textLen, NULL, 0);
    if (wideLen <= 0 || (size_t)wideLen > ((size_t)-1) / sizeof(wchar_t))
        return current;
    wide = (wchar_t*)HeapAlloc(GetProcessHeap(), 0, (size_t)wideLen * sizeof(wchar_t));
    if (wide == NULL)
        return current;
    if (MultiByteToWideChar(CP_ACP, 0, text, textLen, wide, wideLen) != wideLen)
    {
        HeapFree(GetProcessHeap(), 0, wide);
        return current;
    }

    wideCurrent = EditWordAnsiToWide(text, textLen, current, wide, wideLen);
    if (code == WB_ISDELIMITER)
    {
        int delimiter = EditWordIsDelimiter(wide, wideLen, wideCurrent);
        HeapFree(GetProcessHeap(), 0, wide);
        return delimiter;
    }
    if (code != WB_LEFT && code != WB_RIGHT)
    {
        HeapFree(GetProcessHeap(), 0, wide);
        return textLen;
    }

    wideResult = EditWordBreakBoundary(wide, wideLen, wideCurrent, code);
    current = EditWordWideToAnsi(wide, wideLen, wideResult, textLen);
    HeapFree(GetProcessHeap(), 0, wide);
    return current;
}

int CALLBACK
EditWordBreakProcUNICODE(WCHAR* text, int current, int textLen, int code)
{
    CALL_STACK_MESSAGE5("EditWordBreakProcUNICODE(0x%p, %d, %d, %d)", text, current, textLen, code);
    return EditWordBreakBoundary(text, textLen, current, code);
}

const char* BACKSPACE_SUBCLASSPROC = "SALBSSubClass";

struct EditWordTextBuffer
{
    wchar_t* Wide;
    int WideLength;
    char* Ansi;
    int AnsiLength;
};

static void FreeEditWordText(EditWordTextBuffer* text)
{
    if (text->Wide != NULL)
        HeapFree(GetProcessHeap(), 0, text->Wide);
    if (text->Ansi != NULL)
        HeapFree(GetProcessHeap(), 0, text->Ansi);
    text->Wide = NULL;
    text->Ansi = NULL;
    text->WideLength = 0;
    text->AnsiLength = 0;
}

static BOOL LoadEditWordText(HWND hwnd, EditWordTextBuffer* text)
{
    int length;
    int wideLength;

    text->Wide = NULL;
    text->WideLength = 0;
    text->Ansi = NULL;
    text->AnsiLength = 0;

    if (IsWindowUnicode(hwnd))
    {
        length = GetWindowTextLengthW(hwnd);
        if (length < 0 || (size_t)length > (((size_t)-1) / sizeof(wchar_t)) - 1)
            return FALSE;
        text->Wide = (wchar_t*)HeapAlloc(GetProcessHeap(), 0, ((size_t)length + 1) * sizeof(wchar_t));
        if (text->Wide == NULL)
            return FALSE;
        text->WideLength = GetWindowTextW(hwnd, text->Wide, length + 1);
        if (text->WideLength < 0)
            text->WideLength = 0;
        return TRUE;
    }

    length = GetWindowTextLengthA(hwnd);
    if (length < 0)
        return FALSE;
    text->Ansi = (char*)HeapAlloc(GetProcessHeap(), 0, (size_t)length + 1);
    if (text->Ansi == NULL)
        return FALSE;
    text->AnsiLength = GetWindowTextA(hwnd, text->Ansi, length + 1);
    if (text->AnsiLength < 0)
        text->AnsiLength = 0;
    wideLength = text->AnsiLength == 0 ? 0 : MultiByteToWideChar(CP_ACP, 0, text->Ansi, text->AnsiLength, NULL, 0);
    if (wideLength < 0)
        wideLength = 0;
    if ((size_t)wideLength > (((size_t)-1) / sizeof(wchar_t)) - 1)
    {
        FreeEditWordText(text);
        return FALSE;
    }
    text->Wide = (wchar_t*)HeapAlloc(GetProcessHeap(), 0, ((size_t)wideLength + 1) * sizeof(wchar_t));
    if (text->Wide == NULL)
    {
        FreeEditWordText(text);
        return FALSE;
    }
    if (wideLength == 0)
        text->Wide[0] = 0;
    else if (MultiByteToWideChar(CP_ACP, 0, text->Ansi, text->AnsiLength, text->Wide, wideLength) != wideLength)
    {
        FreeEditWordText(text);
        return FALSE;
    }
    text->Wide[wideLength] = 0;
    text->WideLength = wideLength;
    return TRUE;
}

static int EditIndexToWide(const EditWordTextBuffer* text, int editIndex)
{
    if (text->Ansi == NULL)
    {
        if (editIndex < 0)
            return 0;
        if (editIndex > text->WideLength)
            return text->WideLength;
        return editIndex;
    }
    return EditWordAnsiToWide(text->Ansi, text->AnsiLength, editIndex, text->Wide, text->WideLength);
}

static int WideIndexToEdit(const EditWordTextBuffer* text, int wideIndex)
{
    if (text->Ansi == NULL)
    {
        if (wideIndex < 0)
            return 0;
        if (wideIndex > text->WideLength)
            return text->WideLength;
        return wideIndex;
    }
    return EditWordWideToAnsi(text->Wide, text->WideLength, wideIndex, text->AnsiLength);
}

static void ReplaceEditSelection(HWND hwnd, int start, int end)
{
    if (start == end)
        return;
    if (IsWindowUnicode(hwnd))
    {
        SendMessageW(hwnd, EM_SETSEL, start, end);
        SendMessageW(hwnd, EM_REPLACESEL, TRUE, (LPARAM)L"");
    }
    else
    {
        SendMessageA(hwnd, EM_SETSEL, start, end);
        SendMessageA(hwnd, EM_REPLACESEL, TRUE, (LPARAM)"");
    }
}

struct EditWordSubclass
{
    WNDPROC OldWndProc;
    EditWordSelection PreviousSelection;
};

static BOOL HandleEditWordKey(HWND hwnd, WPARAM wParam, LPARAM lParam, EditWordSubclass* subclass)
{
    BOOL controlPressed;
    BOOL altPressed;
    BOOL shiftPressed;
    BOOL forward;
    BOOL deleting;
    EditWordTextBuffer text;
    int caretWide;
    int anchorWide;
    UINT repeat;
    UINT step;

    controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
    shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (!controlPressed || altPressed)
        return FALSE;
    if (wParam != VK_LEFT && wParam != VK_RIGHT && wParam != VK_BACK && wParam != VK_DELETE)
        return FALSE;
    deleting = wParam == VK_BACK || wParam == VK_DELETE;
    if (deleting && shiftPressed)
        return FALSE;
    if (deleting && (GetWindowLong(hwnd, GWL_STYLE) & ES_READONLY) != 0)
        return TRUE;

    const EditWordSelection previous = subclass->PreviousSelection;
    forward = wParam == VK_RIGHT || wParam == VK_DELETE;
    if (!LoadEditWordText(hwnd, &text))
        return FALSE;

    const EditWordSelection selection = GetEditWordSelection(hwnd, previous);
    caretWide = EditIndexToWide(&text, selection.Caret);
    anchorWide = EditIndexToWide(&text, selection.Anchor);

    if (deleting)
    {
        EditWordSelection range = EditWordDeleteRange(text.Wide, text.WideLength, anchorWide, caretWide, forward);
        ReplaceEditSelection(hwnd, WideIndexToEdit(&text, range.Anchor), WideIndexToEdit(&text, range.Caret));
        FreeEditWordText(&text);
        return TRUE;
    }

    repeat = (UINT)(lParam & 0xFFFF);
    if (repeat == 0)
        repeat = 1;
    if (repeat > 64)
        repeat = 64;
    for (step = 0; step < repeat; step++)
    {
        EditWordSelection moved = MoveEditWordCaret(text.Wide, text.WideLength, anchorWide, caretWide, shiftPressed, forward);
        if (moved.Caret == caretWide && moved.Anchor == anchorWide)
            break;
        anchorWide = moved.Anchor;
        caretWide = moved.Caret;
    }
    const EditWordSelection moved = {WideIndexToEdit(&text, anchorWide), WideIndexToEdit(&text, caretWide)};
    SetEditCaret(hwnd, moved.Anchor, moved.Caret);
    // The edit may have been destroyed by a subclass during EM_SETSEL.
    if (GetProp(hwnd, BACKSPACE_SUBCLASSPROC) == (HANDLE)subclass)
        subclass->PreviousSelection = moved;
    FreeEditWordText(&text);
    return TRUE;
}

static BOOL HandleEditWordMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, EditWordSubclass* subclass)
{
    switch (message)
    {
    case WM_CHAR:
        if (wParam == 127) // discard the "Ctrl+Backspace" character
            return TRUE;
        if (wParam != 3) // Ctrl+C leaves the selection as it is
            subclass->PreviousSelection = {-1, -1};
        break;

    case WM_KEYDOWN:
        if (HandleEditWordKey(hwnd, wParam, lParam, subclass))
            return TRUE;
        if (wParam == VK_LEFT || wParam == VK_RIGHT || wParam == VK_UP || wParam == VK_DOWN ||
            wParam == VK_HOME || wParam == VK_END || wParam == VK_PRIOR || wParam == VK_NEXT ||
            wParam == VK_BACK || wParam == VK_DELETE)
            subclass->PreviousSelection = {-1, -1};
        break;

    case EM_SETSEL:
    case EM_REPLACESEL:
    case EM_UNDO:
    case WM_UNDO:
    case WM_SETTEXT:
    case WM_CLEAR:
    case WM_CUT:
    case WM_PASTE:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
    case WM_KILLFOCUS:
        subclass->PreviousSelection = {-1, -1};
        break;
    }
    return FALSE;
}

static void ReleaseEditWordSubclass(HWND hwnd, EditWordSubclass* subclass)
{
    RemoveProp(hwnd, BACKSPACE_SUBCLASSPROC);
    HeapFree(GetProcessHeap(), 0, subclass);
}

static LRESULT CALLBACK EditWordSubclassProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam,
                                            UINT_PTR subclassId, DWORD_PTR context)
{
    EditWordSubclass* subclass = reinterpret_cast<EditWordSubclass*>(context);
    if (message == WM_NCDESTROY)
    {
        RemoveWindowSubclass(hwnd, EditWordSubclassProc, subclassId);
        ReleaseEditWordSubclass(hwnd, subclass);
    }
    else if (HandleEditWordMessage(hwnd, message, wParam, lParam, subclass))
        return 0;
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

// The common-controls subclass helper would make an ANSI edit report itself
// as Unicode. Keep the ANSI procedure for existing ANSI command-line and SDK edits.
static LRESULT CALLBACK EditWordAnsiSubclassProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    EditWordSubclass* subclass = (EditWordSubclass*)GetProp(hwnd, BACKSPACE_SUBCLASSPROC);
    if (subclass == NULL)
    {
        TRACE_E("EditWordAnsiSubclassProc: subclass == NULL");
        return 0;
    }

    const WNDPROC oldWndProc = subclass->OldWndProc;
    if (message == WM_DESTROY)
    {
        SetWindowLongPtrA(hwnd, GWLP_WNDPROC, (LONG_PTR)oldWndProc);
        ReleaseEditWordSubclass(hwnd, subclass);
    }
    else if (HandleEditWordMessage(hwnd, message, wParam, lParam, subclass))
        return 0;
    return CallWindowProcA(oldWndProc, hwnd, message, wParam, lParam);
}

static BOOL AttachBackspaceHandler(HWND hwndEdit)
{
    if (GetProp(hwndEdit, BACKSPACE_SUBCLASSPROC) != NULL)
        return TRUE;

    const BOOL unicode = IsWindowUnicode(hwndEdit);
    EditWordSubclass* subclass = (EditWordSubclass*)HeapAlloc(GetProcessHeap(), 0, sizeof(EditWordSubclass));
    if (subclass == NULL)
        return FALSE;

    subclass->OldWndProc = unicode ? NULL : (WNDPROC)GetWindowLongPtrA(hwndEdit, GWLP_WNDPROC);
    subclass->PreviousSelection = {-1, -1};
    if (!SetProp(hwndEdit, BACKSPACE_SUBCLASSPROC, (HANDLE)subclass))
    {
        HeapFree(GetProcessHeap(), 0, subclass);
        return FALSE;
    }

    if (unicode)
    {
        if (SetWindowSubclass(hwndEdit, EditWordSubclassProc, 1, reinterpret_cast<DWORD_PTR>(subclass)))
            return TRUE;
    }
    else if (SetWindowLongPtrA(hwndEdit, GWLP_WNDPROC, (LONG_PTR)EditWordAnsiSubclassProc) != 0)
        return TRUE;

    ReleaseEditWordSubclass(hwndEdit, subclass);
    return FALSE;
}

BOOL InstallWordBreakProc(HWND hWindow)
{
    CALL_STACK_MESSAGE2("InstallWordBreakProc(0x%p)", hWindow);

    if (hWindow == NULL)
    {
        TRACE_E("InstallWordBreakProc: hWindow == NULL");
        return FALSE;
    }

    char className[31];
    className[0] = 0;
    if (GetClassName(hWindow, className, 30) == 0 || StrICmp(className, "edit") != 0)
    {
        // might be a combobox, so try grabbing its internal edit control
        hWindow = GetWindow(hWindow, GW_CHILD);
        if (hWindow == NULL || GetClassName(hWindow, className, 30) == 0 || StrICmp(className, "edit") != 0)
        {
            TRACE_E("InstallWordBreakProc: edit window was not found ClassName is " << className);
            return FALSE;
        }
    }
    if (IsWindowUnicode(hWindow))
        SendMessageW(hWindow, EM_SETWORDBREAKPROC, NULL, (LPARAM)EditWordBreakProcUNICODE);
    else
        SendMessageA(hWindow, EM_SETWORDBREAKPROC, NULL, (LPARAM)EditWordBreakProc);

    // Ctrl+arrow movement and Ctrl+Backspace/Delete use the same word boundaries
    if (!AttachBackspaceHandler(hWindow))
        TRACE_E("AttachBackspaceHandler on hWnd=0x" << hWindow);

    return TRUE;
}

// returns TRUE if this is the "cd *" command
BOOL IsChangeDirAttempt(const char* text)
{
    while (*text == ' ')
        text++;
    return StrNICmp(text, "cd ", 3) == 0;
}

const char* COMMANDLINE_COMMAND_PLACEHOLDER = "{command}";

void GetCommandLineApplication(char* cmd, int cmdSize)
{
    if (Configuration.CommandLineApplication[0] != 0)
        lstrcpyn(cmd, Configuration.CommandLineApplication, cmdSize);
    else if (!GetEnvironmentVariable("COMSPEC", cmd, cmdSize))
        cmd[0] = 0;
}

BOOL IsCmdExeCommandLineApplication(const char* cmd)
{
    return cmd[0] == 0 || StrICmp(PathFindFileName(cmd), "cmd.exe") == 0;
}

BOOL AppendToCommandLine(char* cmd, int cmdSize, const char* text)
{
    int cmdLen = lstrlen(cmd);
    int textLen = lstrlen(text);
    if (cmdLen + textLen >= cmdSize)
        return FALSE;
    memcpy(cmd + cmdLen, text, textLen + 1);
    return TRUE;
}

BOOL AppendToCommandLine(char* cmd, int cmdSize, const char* text, int textLen)
{
    int cmdLen = lstrlen(cmd);
    if (cmdLen + textLen >= cmdSize)
        return FALSE;
    memcpy(cmd + cmdLen, text, textLen);
    cmd[cmdLen + textLen] = 0;
    return TRUE;
}

BOOL AppendCharToCommandLine(char* cmd, int cmdSize, char ch)
{
    int cmdLen = lstrlen(cmd);
    if (cmdLen + 1 >= cmdSize)
        return FALSE;
    cmd[cmdLen] = ch;
    cmd[cmdLen + 1] = 0;
    return TRUE;
}

BOOL AppendCharsToCommandLine(char* cmd, int cmdSize, char ch, int count)
{
    while (count > 0)
    {
        if (!AppendCharToCommandLine(cmd, cmdSize, ch))
            return FALSE;
        count--;
    }
    return TRUE;
}

BOOL AppendQuotedUserCommand(char* cmd, int cmdSize, const char* userCommand, BOOL escapeQuotes)
{
    if (!escapeQuotes)
    {
        // Preserve the historical cmd.exe command wrapping exactly: /C "command" or /K "command".
        return AppendToCommandLine(cmd, cmdSize, "\"") &&
               AppendToCommandLine(cmd, cmdSize, userCommand) &&
               AppendToCommandLine(cmd, cmdSize, "\"");
    }

    if (!AppendCharToCommandLine(cmd, cmdSize, '\"'))
        return FALSE;

    int backslashes = 0;
    const char* s = userCommand;
    while (*s != 0)
    {
        if (*s == '\\')
        {
            backslashes++;
        }
        else
        {
            if (*s == '\"')
            {
                if (!AppendCharsToCommandLine(cmd, cmdSize, '\\', backslashes * 2 + 1) ||
                    !AppendCharToCommandLine(cmd, cmdSize, '\"'))
                {
                    return FALSE;
                }
            }
            else
            {
                if (!AppendCharsToCommandLine(cmd, cmdSize, '\\', backslashes) ||
                    !AppendCharToCommandLine(cmd, cmdSize, *s))
                {
                    return FALSE;
                }
            }
            backslashes = 0;
        }
        s++;
    }

    return AppendCharsToCommandLine(cmd, cmdSize, '\\', backslashes * 2) &&
           AppendCharToCommandLine(cmd, cmdSize, '\"');
}

BOOL AppendConfiguredCommandLineArguments(char* cmd, int cmdSize, const char* userCommand)
{
    const char* args = Configuration.CommandLineArguments;
    const char* placeholder = strstr(args, COMMANDLINE_COMMAND_PLACEHOLDER);
    if (placeholder != NULL)
    {
        return AppendToCommandLine(cmd, cmdSize, args, (int)(placeholder - args)) &&
               AppendQuotedUserCommand(cmd, cmdSize, userCommand, TRUE) &&
               AppendToCommandLine(cmd, cmdSize, placeholder + lstrlen(COMMANDLINE_COMMAND_PLACEHOLDER));
    }
    return AppendToCommandLine(cmd, cmdSize, args) &&
           AppendToCommandLine(cmd, cmdSize, " ") &&
           AppendQuotedUserCommand(cmd, cmdSize, userCommand, TRUE);
}

BOOL AppendConfiguredCommandShellArguments(char* cmd, int cmdSize)
{
    const char* args = Configuration.CommandLineArguments;
    const char* placeholder = strstr(args, COMMANDLINE_COMMAND_PLACEHOLDER);
    if (placeholder != NULL)
    {
        int placeholderLen = lstrlen(COMMANDLINE_COMMAND_PLACEHOLDER);
        const char* quotedArgument = placeholder;
        while (quotedArgument > args && quotedArgument[-1] != '\"')
            quotedArgument--;

        if (quotedArgument > args && placeholder[placeholderLen] == '\"')
        {
            const char* argumentStart = quotedArgument - 1;
            const char* optionEnd = argumentStart;
            while (optionEnd > args && (optionEnd[-1] == ' ' || optionEnd[-1] == '\t'))
                optionEnd--;
            const char* optionStart = optionEnd;
            while (optionStart > args && optionStart[-1] != ' ' && optionStart[-1] != '\t')
                optionStart--;

            int optionLen = (int)(optionEnd - optionStart);
            if ((optionLen == lstrlen("-Command") && memcmp(optionStart, "-Command", optionLen) == 0) ||
                (optionLen == lstrlen("/K") && _strnicmp(optionStart, "/K", optionLen) == 0) ||
                (optionLen == lstrlen("/C") && _strnicmp(optionStart, "/C", optionLen) == 0))
            {
                argumentStart = optionStart;
            }
            else if (optionLen == 1 && *optionStart == '&')
            {
                argumentStart = optionStart;
            }
            else if ((optionLen == lstrlen("-lc") && memcmp(optionStart, "-lc", optionLen) == 0) ||
                     (optionLen == lstrlen("-c") && memcmp(optionStart, "-c", optionLen) == 0))
            {
                const char* fragmentStart = placeholder;
                while (fragmentStart > quotedArgument && (fragmentStart[-1] == ' ' || fragmentStart[-1] == '\t'))
                    fragmentStart--;
                if (fragmentStart - quotedArgument >= lstrlen("eval") &&
                    memcmp(fragmentStart - lstrlen("eval"), "eval", lstrlen("eval")) == 0 &&
                    (fragmentStart - lstrlen("eval") == quotedArgument ||
                     fragmentStart[-lstrlen("eval") - 1] == ' ' || fragmentStart[-lstrlen("eval") - 1] == '\t' ||
                     fragmentStart[-lstrlen("eval") - 1] == ';'))
                {
                    fragmentStart -= lstrlen("eval");
                    while (fragmentStart > quotedArgument && (fragmentStart[-1] == ' ' || fragmentStart[-1] == '\t'))
                        fragmentStart--;
                }
                if (fragmentStart > quotedArgument && fragmentStart[-1] == ';')
                {
                    fragmentStart--;
                    return AppendToCommandLine(cmd, cmdSize, args, (int)(fragmentStart - args)) &&
                           AppendToCommandLine(cmd, cmdSize, placeholder + placeholderLen);
                }

                const char* shellEnd = optionStart;
                while (shellEnd > args && (shellEnd[-1] == ' ' || shellEnd[-1] == '\t'))
                    shellEnd--;
                const char* shellStart = shellEnd;
                while (shellStart > args && shellStart[-1] != ' ' && shellStart[-1] != '\t')
                    shellStart--;
                const char* execEnd = shellStart;
                while (execEnd > args && (execEnd[-1] == ' ' || execEnd[-1] == '\t'))
                    execEnd--;
                const char* execStart = execEnd;
                while (execStart > args && execStart[-1] != ' ' && execStart[-1] != '\t')
                    execStart--;
                if (execEnd - execStart == lstrlen("--exec") && memcmp(execStart, "--exec", lstrlen("--exec")) == 0)
                    argumentStart = execStart;
                else
                    argumentStart = optionStart;
            }

            return AppendToCommandLine(cmd, cmdSize, args, (int)(argumentStart - args)) &&
                   AppendToCommandLine(cmd, cmdSize, placeholder + placeholderLen + 1);
        }
        return AppendToCommandLine(cmd, cmdSize, args, (int)(placeholder - args)) &&
               AppendToCommandLine(cmd, cmdSize, placeholder + lstrlen(COMMANDLINE_COMMAND_PLACEHOLDER));
    }
    return AppendToCommandLine(cmd, cmdSize, args);
}

void BuildCommandShellLine(CCommandLineLaunchInfo* launchInfo)
{
    GetCommandLineApplication(launchInfo->Application, SAL_MAX_PATH);
    lstrcpyn(launchInfo->CommandLine, launchInfo->Application, SALCMDLINE_MAXLEN + SAL_MAX_PATH);
    AddDoubleQuotesIfNeeded(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH); // CreateProcess wants names with spaces quoted (or it tries alternatives, see help)
    launchInfo->TooLong = Configuration.CommandLineArguments[0] != 0 &&
                          (!AppendToCommandLine(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH, " ") ||
                           !AppendConfiguredCommandShellArguments(launchInfo->CommandLine,
                                                                 SALCMDLINE_MAXLEN + SAL_MAX_PATH));
}

int GetCommandLineOverhead(const char* quotedApp, const char* app, BOOL closeShell)
{
    int overhead = lstrlen(quotedApp) + 1; // launcher application and the separating space

    if (Configuration.CommandLineArguments[0] != 0)
    {
        const char* args = Configuration.CommandLineArguments;
        const char* placeholder = strstr(args, COMMANDLINE_COMMAND_PLACEHOLDER);
        if (placeholder != NULL)
            overhead += lstrlen(args) - lstrlen(COMMANDLINE_COMMAND_PLACEHOLDER);
        else
            overhead += lstrlen(args) + 1; // template plus the separating space before appended command

        overhead += 2; // quotes added around the inserted/appended user command
    }
    else
    {
        if (IsCmdExeCommandLineApplication(app))
            overhead += lstrlen(closeShell ? "/C " : "/K ");
        overhead += 2; // quotes added around the user command
    }

    return overhead;
}

void BuildCommandLine(CCommandLineLaunchInfo* launchInfo, const char* userCommand, BOOL closeShell)
{
    GetCommandLineApplication(launchInfo->Application, SAL_MAX_PATH);
    lstrcpyn(launchInfo->CommandLine, launchInfo->Application, SALCMDLINE_MAXLEN + SAL_MAX_PATH);
    AddDoubleQuotesIfNeeded(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH); // CreateProcess wants names with spaces quoted (or it tries alternatives, see help)

    launchInfo->TooLong = FALSE;
    if (!AppendToCommandLine(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH, " "))
    {
        launchInfo->TooLong = TRUE;
        return;
    }

    if (Configuration.CommandLineArguments[0] != 0)
    {
        launchInfo->TooLong = !AppendConfiguredCommandLineArguments(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH, userCommand);
        return;
    }

    if (IsCmdExeCommandLineApplication(launchInfo->Application))
    {
        if (!AppendToCommandLine(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH, closeShell ? "/C " : "/K "))
        {
            launchInfo->TooLong = TRUE;
            return;
        }
    }

    launchInfo->TooLong = !AppendQuotedUserCommand(launchInfo->CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH, userCommand, FALSE);
}

int GetCmdLineLimit()
{
    /*
  Measured limits when launching via COMSPEC:
    (4094 + length of the exe string)  W2K (not dependent on COMSPEC length)
    (8190 + length of the exe string)  XP (not dependent on COMSPEC length)
    8156                             Vista + Win7 with COMSPEC=C:\Windows\system32\cmd.exe (depends on COMSPEC lenght: longer COMSPEC = smaller limit)
*/

#if SALCMDLINE_MAXLEN != 8192 // maximum value that GetCmdLineLimit() can return
#pragma message(__FILE__ " ERROR: SALCMDLINE_MAXLEN != 8192. SALCMDLINE_MAXLEN and GetCmdLineLimit() must contain the same maximal value!")
#endif

    char app[SAL_MAX_PATH];
    GetCommandLineApplication(app, SAL_MAX_PATH);

    char quotedApp[SALCMDLINE_MAXLEN + SAL_MAX_PATH];
    lstrcpyn(quotedApp, app, SALCMDLINE_MAXLEN + SAL_MAX_PATH);
    AddDoubleQuotesIfNeeded(quotedApp, SALCMDLINE_MAXLEN + SAL_MAX_PATH); // CreateProcess expects names with spaces quoted (otherwise it tries various variants; see help)

    // Use the same launcher/argument layout as BuildCommandLine().  FALSE selects /K for
    // the default cmd.exe case; /C has the same length, so CloseShell does not affect the limit.
    int overhead = GetCommandLineOverhead(quotedApp, app, FALSE);

    int limit = SALCMDLINE_MAXLEN; // XP: keep the historical maximum unless our own buffer needs a lower limit
    if (WindowsXP64AndLater) // XP64 + Vista + Win7 + ...
        limit = min(limit, 8191 - overhead);

    // The CreateProcess command line is assembled into a SALCMDLINE_MAXLEN + SAL_MAX_PATH buffer.
    limit = min(limit, SALCMDLINE_MAXLEN + SAL_MAX_PATH - 1 - overhead);
    return max(0, limit);
}

//
// ****************************************************************************
// CEditLine
//

CEditLine::CEditLine()
    : CWindow(ooStatic)
{
#ifndef _UNICODE
    SetUnicodeWindow(TRUE);
#endif // _UNICODE
    SkipCharacter = FALSE;
    SelChangeDisabled = FALSE;
    EditWindow = NULL;
}

void CEditLine::InsertText(char* s)
{
    SendMessage(HWindow, EM_REPLACESEL, TRUE, (LPARAM)s);
}

BOOL SkipNextSysCharacter = FALSE;

LRESULT
CEditLine::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    SLOW_CALL_STACK_MESSAGE4("CEditLine::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_CHAR:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        CEditWindow* editWindow = EditWindow != NULL ? EditWindow : MainWindow->EditWindow;
        if (editWindow != NULL && editWindow->Dropped())
            break;

        if (SkipCharacter)
            return 0;
        switch (wParam)
        {
        case '\t': // change panel
        {
            MainWindow->ChangePanel();
            return 0;
        }

        case '\r':
        {
            if (SendMessage(HWindow, WM_GETTEXTLENGTH, 0, 0) == 0)
                MainWindow->GetActivePanel()->CtrlPageDnOrEnter(VK_RETURN);
            else
            {
                char cmdLine[SALCMDLINE_MAXLEN + 1];
                SendMessage(HWindow, WM_GETTEXT, SALCMDLINE_MAXLEN + 1, (LPARAM)cmdLine);

                MainWindow->SetDefaultDirectories();

                char command[SALCMDLINE_MAXLEN + 1];
                command[0] = 0;
                int selFrom = 0;
                int selTo = 0;

                BOOL executed = FALSE;
                CFilesWindow* panel = MainWindow->GetActivePanel();
                if (panel->Is(ptDisk)) // running commands on disk -> executed in DOS Prompt
                {
                    // users coming from TC and other file managers tend to change the panel path via the command line
                    // we'll try to break this habit
                    if (IsChangeDirAttempt(cmdLine))
                    {
                        if (Configuration.CnfrmChangeDirTC)
                        {
                            BOOL dontShow = !Configuration.CnfrmChangeDirTC;

                            MSGBOXEX_PARAMS params;
                            memset(&params, 0, sizeof(params));
                            params.HParent = HWindow;
                            params.Flags = MB_OK | MB_ICONINFORMATION;
                            params.Caption = LoadStr(IDS_INFOTITLE);
                            params.Text = LoadStr(IDS_CHANGEDIR_TC_HINT);
                            params.CheckBoxText = LoadStr(IDS_DONTSHOWAGAIN2);
                            params.CheckBoxValue = &dontShow;
                            SalMessageBoxEx(&params);
                            Configuration.CnfrmChangeDirTC = !dontShow;
                        }
                        // let the command fall through to the shell so the message box text stays simple
                    }

                    CCommandLineLaunchInfo launchInfo;
                    // Honor Configuration > General > Close shell window after command execution
                    // directly; do not let keyboard modifiers close the shell when the option is off.
                    BOOL closeShell = (Configuration.CloseShell != 0);
                    BuildCommandLine(&launchInfo, cmdLine, closeShell);

                    if (!launchInfo.TooLong && SystemPolicies.GetMyRunRestricted() &&
                        (!SystemPolicies.GetMyCanRun(launchInfo.Application) ||
                         !SystemPolicies.GetMyCanRun(launchInfo.CommandLine)))
                    {
                        MSGBOXEX_PARAMS params;
                        memset(&params, 0, sizeof(params));
                        params.HParent = HWindow;
                        params.Flags = MSGBOXEX_OK | MSGBOXEX_HELP | MSGBOXEX_ICONEXCLAMATION;
                        params.Caption = LoadStr(IDS_POLICIESRESTRICTION_TITLE);
                        params.Text = LoadStr(IDS_POLICIESRESTRICTION);
                        params.ContextHelpId = IDH_GROUPPOLICY;
                        params.HelpCallback = MessageBoxHelpCallback;
                        SalMessageBoxEx(&params);
                        return 0;
                    }

                    panel->UserWorkedOnThisPath = TRUE;

                    BOOL setWait = (GetCursor() != LoadCursor(NULL, IDC_WAIT)); // is it already waiting?
                    HCURSOR oldCur;
                    if (setWait)
                        oldCur = SetCursor(LoadCursor(NULL, IDC_WAIT));

                    STARTUPINFO si;
                    memset(&si, 0, sizeof(STARTUPINFO));
                    si.cb = sizeof(STARTUPINFO);
                    si.lpTitle = LoadStr(IDS_COMMANDSHELL);
                    si.dwFlags = STARTF_USESHOWWINDOW;
                    POINT p;
                    if (MultiMonGetDefaultWindowPos(MainWindow->GetDetachedAwareDialogParent(MainWindow->HWindow), &p))
                    {
                        // if the main window is on another monitor, we should open
                        // the created window there as well, ideally at the default position (same as on the primary)
                        si.dwFlags |= STARTF_USEPOSITION;
                        si.dwX = p.x;
                        si.dwY = p.y;
                    }
                    si.wShowWindow = SW_SHOWNORMAL;

                    PROCESS_INFORMATION pi;

                    BOOL proc_ret = FALSE;
                    DWORD err = 0;
                    if (!launchInfo.TooLong)
                    {
                        CALL_STACK_MESSAGE3("CEditLine::WindowProc::CreateProcess(, %s, , , , , , %s, ,)",
                                            strlen(launchInfo.CommandLine) > 300 ? "(very long cmd)" : launchInfo.CommandLine,
                                            MainWindow->GetActivePanel()->GetPath());
                        proc_ret = HANDLES(CreateProcess(NULL, launchInfo.CommandLine, NULL, NULL, FALSE,
                                                         CREATE_DEFAULT_ERROR_MODE | NORMAL_PRIORITY_CLASS,
                                                         NULL, MainWindow->GetActivePanel()->GetPath(), &si, &pi));
                        err = GetLastError();
                    }
                    if (launchInfo.TooLong || !proc_ret)
                    {
                        SalMessageBox(HWindow, launchInfo.TooLong ? LoadStr(IDS_TOOLONGPATH) : GetErrorText(err),
                                      LoadStr(IDS_ERROREXECCMDLINE), MB_OK | MB_ICONEXCLAMATION);
                    }
                    else
                    {
                        HANDLES(CloseHandle(pi.hProcess));
                        HANDLES(CloseHandle(pi.hThread));
                        executed = TRUE;
                    }
                    if (setWait)
                        SetCursor(oldCur);
                }
                else
                {
                    if (panel->Is(ptPluginFS) && panel->GetPluginFS()->NotEmpty() &&
                        panel->GetPluginFS()->IsServiceSupported(FS_SERVICE_COMMANDLINE))
                    { // executing commands from FS
                        lstrcpyn(command, cmdLine, SALCMDLINE_MAXLEN + 1);

                        panel->UserWorkedOnThisPath = TRUE;

                        // lower the thread priority to "normal" (so the operations do not burden the machine too much)
                        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

                        if (panel->GetPluginFS()->ExecuteCommandLine(HWindow, command, selFrom, selTo))
                        {
                            executed = TRUE;
                        }

                        // increase the thread priority again once the operation has finished
                        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
                    }
                }

                // also add the command to history
                if (executed)
                {
                    if (Configuration.EnableCmdLineHistory)
                    {
                        char** history = Configuration.EditHistory;
                        int from = EDIT_HISTORY_SIZE - 1;
                        int i;
                        for (i = 0; i < EDIT_HISTORY_SIZE; i++)
                            if (history[i] != NULL)
                                if (strcmp(history[i], cmdLine) == 0)
                                {
                                    from = i;
                                    break;
                                }
                        if (from > 0)
                        {
                            char* text = (char*)malloc(strlen(cmdLine) + 1);
                            if (text != NULL)
                            {
                                free(history[from]);
                                for (i = from - 1; i >= 0; i--)
                                    history[i + 1] = history[i];
                                history[0] = text;
                                strcpy(history[0], cmdLine);
                            }
                        }
                    }
                    MainWindow->EditWindow->FillHistory();

                    int l = (int)strlen(command);
                    if (selFrom < 0)
                        selFrom = 0;
                    if (selFrom > l)
                        selFrom = l;
                    if (selTo < 0)
                        selTo = 0;
                    if (selTo > l)
                        selTo = l;
                    SendMessage(HWindow, WM_SETTEXT, 0, (LPARAM)command);
                    SendMessage(HWindow, EM_SETSEL, selFrom, selTo);
                }
            }
            return 0;
        }
        }
        break;
    }

    case WM_COPY:
    case WM_CUT:
    case WM_DESTROYCLIPBOARD:
    {
        // clipboard changed -> trigger recalculation of clipboard function enablers
        IdleRefreshStates = TRUE;  // force a status variable check on the next Idle
        IdleCheckClipboard = TRUE; // request clipboard check as well
        break;
    }

    case WM_KILLFOCUS:
    {
        SelChangeDisabled = TRUE;
        LRESULT res = CWindow::WindowProc(uMsg, wParam, lParam);
        SelChangeDisabled = FALSE;
        return res;
    }

    case WM_SETFOCUS:
    {
        SelChangeDisabled = TRUE;
        LRESULT res = CWindow::WindowProc(uMsg, wParam, lParam);
        SelChangeDisabled = FALSE;
        return res;
    }

    case EM_SETSEL:
    {
        if (SelChangeDisabled)
            return 0;
        break;
    }

    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
    case WM_SETCURSOR:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        break;
    }

    case WM_MOUSEHWHEEL:
    case WM_MOUSEWHEEL:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        // 7.10.2009 - AS253_B1_IB34: Manison reported that horizontal scrolling didn't work under Windows Vista.
        // It worked for me (via this method). After installing IntelliPoint drivers v7 (previously I had no special drivers
        // on Vista x64) WM_MOUSEHWHEEL messages stopped passing through the hook and flowed directly
        // to the focused window; I disabled the hook and now we must catch the messages in windows that may get focus
        // so the forwarding continues.
        // 30.11.2012 - someone on the forum reported that WM_MOUSEHWHEEL no longer flows through the message hook (the same as
        // Manison previously had with WM_MOUSEHWHEEL): https://forum.altap.cz/viewtopic.php?f=24&t=6039
        // so now we also catch the message in each window where it can flow to (depends on focus)
        // and then route it so it reaches the window under the cursor as we've always done

        // if the message arrived "recently" through the other channel, ignore this one
        if (MouseWheelMSGThroughHook && MouseWheelMSGTime != 0 && (GetTickCount() - MouseWheelMSGTime < MOUSEWHEELMSG_VALID))
            return 0;
        MouseWheelMSGThroughHook = FALSE;
        MouseWheelMSGTime = GetTickCount();

        MSG msg;
        DWORD pos = GetMessagePos();
        msg.pt.x = GET_X_LPARAM(pos);
        msg.pt.y = GET_Y_LPARAM(pos);
        msg.lParam = lParam;
        msg.wParam = wParam;
        msg.hwnd = HWindow;
        msg.message = uMsg;
        PostMouseWheelMessage(&msg);
        return 0;
    }

    case WM_USER_MOUSEWHEEL:
    {
        // suppress default processing
        return 0;
    }

    case WM_SYSKEYUP:
    case WM_KEYUP:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        CEditWindow* editWindow = EditWindow != NULL ? EditWindow : MainWindow->EditWindow;
        if (editWindow != NULL && editWindow->Dropped())
            break;
        SkipCharacter = FALSE;
        break;
    }

    case WM_SYSCOMMAND:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        CEditWindow* editWindow = EditWindow != NULL ? EditWindow : MainWindow->EditWindow;
        if (editWindow != NULL && editWindow->Dropped())
            break;
        if (SkipCharacter)
            return 0;
        break;
    }

    case WM_SYSCHAR:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        if (SkipNextSysCharacter)
        {
            SkipNextSysCharacter = FALSE;
            return FALSE;
        }
        return TRUE;
    }

    case WM_SYSKEYDOWN:
    case WM_KEYDOWN:
    {
        if (MainWindow->HasLockedUI())
            return 0;
        SkipCharacter = FALSE;
        BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        BOOL altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
        BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

        if (!IsWindowEnabled(MainWindow->HWindow))
            return 0;

        // set the panel variable SelectedItems so that selection via Shift+arrows works
        // when the focus is here in the edit line
        CFilesWindow* panel = MainWindow->GetActivePanel();
        BOOL firstPress = (lParam & 0x40000000) == 0;
        // j.r.: Dusek found an issue where UP wasn't paired with DOWN
        // therefore I introduce a check for the first press of the SHIFT key
        if (wParam == VK_SHIFT && firstPress && panel->Dirs->Count + panel->Files->Count > 0)
        {
            panel->SelectItems = !panel->GetSel(panel->FocusedIndex);
        }

        CEditWindow* editWindow = EditWindow != NULL ? EditWindow : MainWindow->EditWindow;
        if (editWindow != NULL && editWindow->Dropped())
            break;
        else
        {
            if (wParam == VK_UP || wParam == VK_DOWN)
            {
                // Alt - let the listbox pop up
                if (!controlPressed && altPressed && !shiftPressed)
                    break;
                // Control - scroll without popping up the listbox
                if (controlPressed && !altPressed && !shiftPressed)
                    break;
                if (!controlPressed && !altPressed && !shiftPressed &&
                    editWindow != NULL && editWindow->NavigateHistory(wParam == VK_UP))
                {
                    SkipCharacter = TRUE;
                    return 0;
                }
            }
        }

        if (altPressed && !controlPressed && !shiftPressed)
        {
            // change panel mode
            if (wParam >= '0' && wParam <= '9')
            {
                int index = (int)(wParam - '0');
                if (index == 0)
                    index = 9;
                else
                    index--;
                if (MainWindow->GetActivePanel()->IsViewTemplateValid(index))
                    MainWindow->GetActivePanel()->SelectViewTemplate(index, TRUE, FALSE);
                SkipNextSysCharacter = TRUE; // prevent a beep
                return TRUE;
            }
        }

        if (controlPressed && !shiftPressed && !altPressed)
        {
            // starting with Windows Vista, SelectAll works natively, so we leave it to them
            if (!WindowsVistaAndLater)
            {
                if (wParam == 'A')
                {
                    SendMessage(HWindow, EM_SETSEL, 0, -1);
                    SkipCharacter = TRUE; // prevent a beep
                    return TRUE;
                }
            }
        }

        /*
      if (shiftPressed && controlPressed && !altPressed)
      {
        if (wParam >= 'A' && wParam <= 'Z')
        {
          SkipCharacter = TRUE;
          MainWindow->HandleCtrlLetter((char)wParam);
          return 0;
        }
      }
*/

        if (wParam >= '0' && wParam <= '9')
        {
            BOOL exit = FALSE;
            // define hot path
            if (shiftPressed && controlPressed && !altPressed)
            {
                MainWindow->GetActivePanel()->SetUnescapedHotPath((char)wParam == '0' ? 9 : (char)wParam - '1');
                if (!Configuration.HotPathAutoConfig)
                    MainWindow->GetActivePanel()->DirectoryLine->FlashText();
                exit = TRUE;
            }

            // go to hot path

            // I cannot type the characters @, L, $, {, [, ], } on the command line in
            // Open Salamander. With my Danish keyboard these characters all require me
            // to press AltGr+<a digit> (= Ctrl+Alt+<digit>), but to Salamander this has a
            // special meaning, which seems to be: "go to hot path in the non-focused
            // panel". I am not interested in this special Alt-Ctrl-functionality in
            // Salamander, I am definitely more interested in being able to type the
            // mentioned characters on the command line.
            if ((controlPressed && !shiftPressed && !altPressed) /* || // Shift+number from the edit line won't work (you need to type '*' and others)
            (Configuration.ShiftForHotPaths && !controlPressed && shiftPressed) */
            )
            {
                MainWindow->GetActivePanel()->GotoHotPath((char)wParam == '0' ? 9 : (char)wParam - '1');
                /*
          if (altPressed)
            MainWindow->GetNonActivePanel()->GotoHotPath((char)wParam == '0' ? 9 : (char)wParam - '1');
          else
            MainWindow->GetActivePanel()->GotoHotPath((char)wParam == '0' ? 9 : (char)wParam - '1');
          */
                exit = TRUE;
            }

            if (exit)
            {
                SkipCharacter = TRUE;
                return 0;
            }
        }

        if (wParam == VK_BACK && (!controlPressed && !altPressed && shiftPressed))
        { // Shift+backspace
            SkipCharacter = TRUE;
            MainWindow->GetActivePanel()->GotoRoot();
            return 0;
        }

        if (controlPressed && !altPressed)
        {
            if (!shiftPressed)
            {
                if (wParam == 0xBF) // Ctrl+'/'
                {
                    SkipCharacter = TRUE;
                    PostMessage(MainWindow->HWindow, WM_COMMAND, CM_DOSSHELL, 0);
                    return 0;
                }

                if (wParam == 0xBB) // Ctrl+'+'
                {
                    SkipCharacter = TRUE;
                    PostMessage(MainWindow->HWindow, WM_COMMAND, CM_ACTIVESELECT, 0);
                    return 0;
                }

                if (wParam == 0xBD) // Ctrl+'-'
                {
                    SkipCharacter = TRUE;
                    PostMessage(MainWindow->HWindow, WM_COMMAND, CM_ACTIVEUNSELECT, 0);
                    return 0;
                }

                if (wParam == VK_BACKSLASH) // Ctrl+'\\'
                {
                    SkipCharacter = TRUE;
                    MainWindow->GetActivePanel()->GotoRoot();
                    return 0;
                }
            }
        }

        switch (wParam)
        {
        case VK_RETURN:
        {
            if (controlPressed && !altPressed) // filename of the selected file to the command line
            {
                SkipCharacter = TRUE;
                char path[MAX_PATH + 1];
                const char* s;
                int l;
                CFilesWindow* p = MainWindow->GetActivePanel();
                if (p->FocusedIndex >= 0 &&
                    p->FocusedIndex < p->Files->Count + p->Dirs->Count)
                {
                    CFileData* file = (p->FocusedIndex < p->Dirs->Count) ? &p->Dirs->At(p->FocusedIndex) : &p->Files->At(p->FocusedIndex - p->Dirs->Count);
                    if (shiftPressed) // DOS name
                    {
                        s = (file->DosName == NULL) ? file->Name : file->DosName;
                    }
                    else
                    {
                        s = file->Name;
                    }
                }
                else
                    return 0;
                l = (int)strlen(s);
                memmove(path, s, l);
                path[l++] = ' ';
                path[l] = 0;
                InsertText(path);
                return 0;
            }
            else
            {
                if (shiftPressed)
                {
                    SkipCharacter = TRUE;
                    MainWindow->GetActivePanel()->CtrlPageDnOrEnter(wParam);
                    return 0;
                }
                else
                {
                    if (altPressed)
                    {
                        SendMessage(HWindow, WM_CHAR, '\r', 0);
                        SkipCharacter = TRUE;
                        return 0;
                    }
                }
            }
            break;
        }

        case VK_INSERT:
        {
            if (!shiftPressed && !controlPressed && altPressed ||
                shiftPressed && !controlPressed && altPressed)
            { // clipboard: (full) name of focused item
                CCopyFocusedNameModeEnum mode;
                if (!shiftPressed && !controlPressed && altPressed)
                    mode = cfnmFull;
                else
                    mode = cfnmShort;
                MainWindow->GetActivePanel()->CopyFocusedNameToClipboard(mode);
                return 0;
            }
            if (!shiftPressed && controlPressed && altPressed)
            { // clipboard: current full path
                MainWindow->GetActivePanel()->CopyCurrentPathToClipboard();
                return 0;
            }
            if (shiftPressed && controlPressed && !altPressed)
            { // clipboard: (full) UNC name of focused item
                MainWindow->GetActivePanel()->CopyFocusedNameToClipboard(cfnmUNC);
                return 0;
            }
            if (controlPressed || shiftPressed)
                break;
            MainWindow->GetActivePanel()->SelectFocusedIndex();
            return 0;
        }

        case VK_ESCAPE:
        case VK_TAB:
        {
            if (wParam == VK_ESCAPE || controlPressed)
            {
                if (wParam == VK_ESCAPE)
                {
                    // people want compatibility with WinCmd, NC, FAR -- delete the contents on Escape
                    SetWindowText(HWindow, "");
                }
                SkipCharacter = TRUE;
                MainWindow->FocusPanel(MainWindow->GetActivePanel());
                return 0;
            }
            break;
        }

        case VK_LBRACKET:
        case VK_RBRACKET:
        case VK_SPACE:
        {
            if (controlPressed && !altPressed)
            {
                SkipCharacter = TRUE;
                char path[MAX_PATH];
                const char* s;
                switch (wParam)
                {
                case VK_LBRACKET:
                    s = MainWindow->LeftPanel->Is(ptDisk) ? MainWindow->LeftPanel->GetPath() : NULL;
                    break;
                case VK_RBRACKET:
                    s = MainWindow->RightPanel->Is(ptDisk) ? MainWindow->RightPanel->GetPath() : NULL;
                    break;
                default:
                    s = MainWindow->GetActivePanel()->Is(ptDisk) ? MainWindow->GetActivePanel()->GetPath() : NULL;
                    break;
                }
                if (s != NULL)
                {
                    if (shiftPressed) // DOS path
                    {
                        if (!GetShortPathName(s, path, MAX_PATH))
                        {
                            strcpy(path, s);
                        }
                    }
                    else
                    {
                        strcpy(path, s);
                    }
                    SalPathAddBackslash(path, MAX_PATH);
                    InsertText(path);
                }
                return 0;
            }
            break;
        }

        case VK_UP:
        case VK_DOWN:
        case VK_PRIOR:
        case VK_NEXT:
        {
            CFilesWindow* activePanel = MainWindow->GetActivePanel();
            LRESULT dummy;
            activePanel->OnSysKeyDown(WM_SYSKEYDOWN, wParam, lParam, &dummy);
            return 0;
        }
        }

        // give plugins a chance (we do the same in the panels)
        if (Plugins.HandleKeyDown(wParam, lParam, MainWindow->GetActivePanel(), MainWindow->HWindow))
        {
            return 0;
        }

        break;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
}

class CEditDropTarget : public IDropTarget
{
private:
    long RefCount;                    // object lifetime
    IDataObject* DataObject;          // IDataObject that entered the drag
    IDataObject* ForbiddenDataObject; // IDataObject we ignore (we are its source)
    BOOL UseUnicode;                  // is Unicode text in DataObject? (otherwise we try ANSI text)
    CEditLine* EditLine;              // edit line we operate on
    int EditWidth;
    int EditHeight;
    char* TextBuff;
    int TextLen;
    int OldIsertMarkX;

public:
    CEditDropTarget(CEditLine* editLine)
    {
        RefCount = 1;
        DataObject = NULL;
        ForbiddenDataObject = NULL;
        EditLine = editLine;
        OldIsertMarkX = -1;
        TextBuff = NULL;
        UseUnicode = TRUE;
    }

    virtual ~CEditDropTarget()
    {
        if (TextBuff != NULL)
        {
            TRACE_E("~CEditDropTarget(): unexpected situation: TextBuff != NULL");
            free(TextBuff);
            TextBuff = NULL;
        }
        if (RefCount != 0)
            TRACE_E("Preliminary destruction of object!");
    }

    void DrawInsertMark(int x)
    {
        HDC hDC = HANDLES(GetDC(EditLine->HWindow));
        int oldRop = SetROP2(hDC, R2_NOT);
        MoveToEx(hDC, x, 0, NULL);
        LineTo(hDC, x, EditHeight);
        MoveToEx(hDC, x - 2, 0, NULL);
        LineTo(hDC, x + 3, 0);
        MoveToEx(hDC, x - 2, EditHeight - 1, NULL);
        LineTo(hDC, x + 3, EditHeight - 1);
        SetROP2(hDC, oldRop);
        HANDLES(ReleaseDC(EditLine->HWindow, hDC));
    }

    void SetInsertMark(int x)
    {
        if (x != OldIsertMarkX)
        {
            if (ImageDragging)
                ImageDragShow(FALSE);
            if (OldIsertMarkX != -1)
                DrawInsertMark(OldIsertMarkX); // erase
            if (x != -1)
                DrawInsertMark(x); // draw
            OldIsertMarkX = x;
            if (ImageDragging)
                ImageDragShow(TRUE);
        }
    }

    BOOL HitTest(POINTL pt, BOOL showInsertMark, int* xPos)
    {
        POINT p;
        p.x = pt.x;
        p.y = pt.y;
        ScreenToClient(EditLine->HWindow, &p);
        if (TextBuff != NULL && p.x >= 0 && p.x <= EditWidth && p.y >= 0 && p.y <= EditHeight)
        {
            // the EM_POSFROMCHAR message is unreliable - work around it
            LRESULT pos = SendMessage(EditLine->HWindow, EM_CHARFROMPOS, 0, MAKELPARAM(p.x, p.y));
            int myPos = *xPos = LOWORD(pos);
            BOOL byPass = FALSE;
            if (TextLen > 0 && myPos == TextLen)
            {
                myPos--;
                byPass = TRUE;
            }
            pos = SendMessage(EditLine->HWindow, EM_POSFROMCHAR, myPos, 0);
            short x = (short)LOWORD(pos);
            if (x < 0)
                x = 0;
            if (x > EditWidth)
                x = EditWidth;
            if (byPass)
            {
                HFONT hFont = (HFONT)SendMessage(EditLine->HWindow, WM_GETFONT, 0, 0);
                HDC hDC = HANDLES(GetDC(EditLine->HWindow));
                HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);
                SIZE sz;
                GetTextExtentPoint32(hDC, TextBuff + TextLen - 1, 1, &sz);
                SelectObject(hDC, hOldFont);
                HANDLES(ReleaseDC(EditLine->HWindow, hDC));
                x += (short)sz.cx;
            }
            if (showInsertMark)
                SetInsertMark(x);
            return TRUE;
        }
        return FALSE;
    }

    BOOL InsertText(POINTL pt, const char* text)
    {
        int xPos;
        if (HitTest(pt, FALSE, &xPos))
        {
            SetInsertMark(-1);
            char buff[10000];
            lstrcpyn(buff, text, 10000);
            char* start = buff;
            if ((GetKeyState(VK_MENU) & 0x8000) != 0)
            {
                // we do not want the whole path - trim it
                int len = lstrlen(buff);
                if (len > 2)
                {
                    if (buff[len - 1] == '\\')
                    {
                        buff[len - 1] = 0;
                        len--;
                    }
                    char* p = buff + len - 1;
                    while (p >= buff && *p != '\\')
                        p--;
                    if (p >= buff && *p == '\\')
                        start = p + 1;
                }
            }
            if (ImageDragging)
                ImageDragShow(FALSE);
            SendMessage(EditLine->HWindow, EM_SETSEL, xPos, xPos);
            SendMessage(EditLine->HWindow, EM_REPLACESEL, TRUE, (LPARAM)start);
            UpdateWindow(EditLine->HWindow);
            if (ImageDragging)
                ImageDragShow(TRUE);
            return TRUE;
        }
        return FALSE;
    }

    void SetForbiddenDataObject(IDataObject* forbiddenDataObject)
    {
        ForbiddenDataObject = forbiddenDataObject;
    }

    // returns a directory or a file (there must be exactly one)
    BOOL GetNameFromDataObject(IDataObject* pDataObject, char* path)
    {
        FORMATETC formatEtc;
        formatEtc.cfFormat = RegisterClipboardFormat(SALCF_FAKE_REALPATH);
        formatEtc.ptd = NULL;
        formatEtc.dwAspect = DVASPECT_CONTENT;
        formatEtc.lindex = -1;
        formatEtc.tymed = TYMED_HGLOBAL;

        STGMEDIUM stgMedium;
        stgMedium.tymed = TYMED_HGLOBAL;
        stgMedium.hGlobal = NULL;
        stgMedium.pUnkForRelease = NULL;

        if (pDataObject->GetData(&formatEtc, &stgMedium) == S_OK)
        {
            BOOL havePath = FALSE;
            if (path != NULL)
                path[0] = 0;
            if (stgMedium.tymed == TYMED_HGLOBAL && stgMedium.hGlobal != NULL)
            {
                char* data = (char*)HANDLES(GlobalLock(stgMedium.hGlobal));
                if (data != NULL)
                {
                    havePath = data[0] != 0 && data[1] != 0;
                    if (data[0] != 0 && path != NULL)
                        lstrcpyn(path, data + 1, MAX_PATH);
                    HANDLES(GlobalUnlock(stgMedium.hGlobal));
                }
            }
            ReleaseStgMedium(&stgMedium);
            return havePath;
        }

        formatEtc.cfFormat = CF_HDROP;
        formatEtc.ptd = NULL;
        formatEtc.dwAspect = DVASPECT_CONTENT;
        formatEtc.lindex = -1;
        formatEtc.tymed = TYMED_HGLOBAL;

        stgMedium.tymed = TYMED_HGLOBAL;
        stgMedium.hGlobal = NULL;
        stgMedium.pUnkForRelease = NULL;

        BOOL ret = FALSE;
        if (pDataObject->GetData(&formatEtc, &stgMedium) == S_OK)
        {
            if (stgMedium.tymed == TYMED_HGLOBAL && stgMedium.hGlobal != NULL)
            {
                DROPFILES* data = (DROPFILES*)HANDLES(GlobalLock(stgMedium.hGlobal));
                if (data != NULL)
                {
                    if (data->fWide)
                    {
                        const wchar_t* fileW = (wchar_t*)(((char*)data) + data->pFiles);
                        int l = lstrlenW(fileW);
                        if (l < MAX_PATH && *(fileW + l + 1) == 0)
                        {
                            if (path != NULL)
                            {
                                WideCharToMultiByte(CP_ACP, 0, fileW, l + 1, path, MAX_PATH, NULL, NULL);
                                path[MAX_PATH - 1] = 0;
                            }
                            ret = TRUE;
                        }
                    }
                    else
                    {
                        const char* fileA = ((char*)data) + data->pFiles;
                        int l = (int)strlen(fileA);
                        if (l < MAX_PATH && *(fileA + l + 1) == 0)
                        {
                            if (path != NULL)
                                lstrcpyn(path, fileA, MAX_PATH);
                            ret = TRUE;
                        }
                    }

                    HANDLES(GlobalUnlock(stgMedium.hGlobal));
                }
            }
            ReleaseStgMedium(&stgMedium);
        }
        /* removed overly strict check - dropping pagefile.sys failed
      if (ret && path != NULL)
      {
        DWORD attrs = SalGetFileAttributes(path);
        if (attrs == 0xFFFFFFFF)
          ret = FALSE;
      }
*/
        return ret;
    }

    STDMETHOD(QueryInterface)
    (REFIID refiid, void FAR* FAR* ppv)
    {
        if (refiid == IID_IUnknown || refiid == IID_IDropTarget)
        {
            *ppv = this;
            AddRef();
            return NOERROR;
        }
        else
        {
            *ppv = NULL;
            return E_NOINTERFACE;
        }
    }

    STDMETHOD_(ULONG, AddRef)
    (void) { return ++RefCount; }
    STDMETHOD_(ULONG, Release)
    (void)
    {
        if (--RefCount == 0)
        {
            delete this;
            return 0; // must not touch the object, it no longer exists
        }
        return RefCount;
    }

    STDMETHOD(DragEnter)
    (IDataObject* pDataObject, DWORD grfKeyState,
     POINTL pt, DWORD* pdwEffect)
    {
        if (ImageDragging)
            ImageDragEnter(pt.x, pt.y);
        if (DataObject != NULL)
            DataObject->Release();
        DataObject = pDataObject;
        DataObject->AddRef();

        SetInsertMark(-1);

        // if our panel is also the source, disable paste
        if (DataObject == ForbiddenDataObject)
        {
            *pdwEffect = DROPEFFECT_NONE;
            return S_OK;
        }

        RECT r;
        GetClientRect(EditLine->HWindow, &r);
        EditWidth = r.right;
        EditHeight = r.bottom;

        if (TextBuff != NULL)
        {
            TRACE_E("CEditDropTarget::DragEnter: Unexpected situation: TextBuff != NULL");
            free(TextBuff);
        }
        TextLen = GetWindowTextLength(EditLine->HWindow);
        TextBuff = (char*)malloc(TextLen + 1);
        if (TextBuff != NULL)
            TextLen = GetWindowText(EditLine->HWindow, TextBuff, TextLen + 1);
        else
            TextLen = 0;

        // check whether there is text on the clipboard
        FORMATETC formatEtc;
        ZeroMemory(&formatEtc, sizeof(formatEtc));
        formatEtc.cfFormat = CF_UNICODETEXT;
        formatEtc.dwAspect = DVASPECT_CONTENT;
        formatEtc.lindex = -1;
        formatEtc.tymed = TYMED_HGLOBAL;
        UseUnicode = TRUE;
        HRESULT textRes;
        if ((textRes = pDataObject->QueryGetData(&formatEtc)) != S_OK)
        {
            formatEtc.cfFormat = CF_TEXT;
            UseUnicode = FALSE;
            textRes = pDataObject->QueryGetData(&formatEtc);
        }
        if (textRes == S_OK || GetNameFromDataObject(DataObject, NULL))
        {
            *pdwEffect = DROPEFFECT_COPY;
            return S_OK;
        }
        *pdwEffect = DROPEFFECT_NONE;
        return S_OK;
    }

    STDMETHOD(DragOver)
    (DWORD grfKeyState, POINTL pt, DWORD* pdwEffect)
    {
        if (ImageDragging)
            ImageDragMove(pt.x, pt.y);
        if (DataObject != NULL)
        {
            // if our panel is also the source, disable paste
            if (DataObject == ForbiddenDataObject)
            {
                *pdwEffect = DROPEFFECT_NONE;
                return S_OK;
            }
            // check whether there is text on the clipboard
            FORMATETC formatEtc;
            ZeroMemory(&formatEtc, sizeof(formatEtc));
            formatEtc.cfFormat = UseUnicode ? CF_UNICODETEXT : CF_TEXT;
            formatEtc.dwAspect = DVASPECT_CONTENT;
            formatEtc.lindex = -1;
            formatEtc.tymed = TYMED_HGLOBAL;
            if (DataObject->QueryGetData(&formatEtc) == S_OK || GetNameFromDataObject(DataObject, NULL))
            {
                int xPosDummy;
                if (HitTest(pt, TRUE, &xPosDummy))
                {
                    *pdwEffect = DROPEFFECT_COPY;
                    return S_OK;
                }
            }
        }
        *pdwEffect = DROPEFFECT_NONE;
        return S_OK;
    }

    STDMETHOD(DragLeave)
    ()
    {
        if (ImageDragging)
            ImageDragLeave();
        if (DataObject != NULL)
        {
            DataObject->Release();
            DataObject = NULL;
        }
        SetInsertMark(-1);
        if (TextBuff != NULL)
        {
            free(TextBuff);
            TextBuff = NULL;
        }
        return S_OK;
    }

    STDMETHOD(Drop)
    (IDataObject* pDataObject, DWORD grfKeyState, POINTL pt,
     DWORD* pdwEffect)
    {
        // attempt to extract text from the DataObject
        FORMATETC formatEtc;
        ZeroMemory(&formatEtc, sizeof(formatEtc));
        formatEtc.cfFormat = UseUnicode ? CF_UNICODETEXT : CF_TEXT;
        formatEtc.dwAspect = DVASPECT_CONTENT;
        formatEtc.lindex = -1;
        formatEtc.tymed = TYMED_HGLOBAL;

        STGMEDIUM stgMedium;
        ZeroMemory(&stgMedium, sizeof(stgMedium));
        stgMedium.tymed = TYMED_HGLOBAL;

        if (ImageDragging)
            ImageDragLeave();
        SetInsertMark(-1);

        if (pDataObject->GetData(&formatEtc, &stgMedium) == S_OK)
        {
            char* path = (char*)HANDLES(GlobalLock(stgMedium.hGlobal));
            if (path != NULL)
            {
                // change the path
                if (UseUnicode)
                    path = ConvertAllocU2A((const WCHAR*)path, -1);
                if (path != NULL)
                {
                    InsertText(pt, path);
                    if (UseUnicode)
                        free(path);
                }
                HANDLES(GlobalUnlock(stgMedium.hGlobal));
            }
        }
        else
        {
            char path[2 * MAX_PATH];
            if (GetNameFromDataObject(pDataObject, path)) // at most MAX_PATH characters are placed into 'path'
            {
                // change the path
                if (!IsPluginFSPath(path))
                {
                    int l = (int)strlen(path);
                    if (l > 0 && path[l - 1] == '\\')
                        path[--l] = 0;             // trailing '\\' is not welcomed
                    if (l == 2 && path[0] != '\\') // a non-UNC root path must end with '\\'
                    {
                        path[l++] = '\\';
                        path[l] = 0;
                    }
                }
                else
                    PluginFSConvertPathToExternal(path); // here 'path' must have MAX_PATH characters after the fs name (hence it is 2 * MAX_PATH long)

                InsertText(pt, path);
            }
        }

        if (DataObject != NULL)
        {
            DataObject->Release();
            DataObject = NULL;
        }
        *pdwEffect = DROPEFFECT_NONE;
        if (TextBuff != NULL)
        {
            free(TextBuff);
            TextBuff = NULL;
        }
        return S_OK;
    }
};

void CEditLine::RegisterDragDrop()
{
    CALL_STACK_MESSAGE1("CEditLine::RegisterDragDrop()");
    CEditDropTarget* dropTarget = new CEditDropTarget(this);
    if (dropTarget != NULL)
    {
        if (HANDLES(RegisterDragDrop(HWindow, dropTarget)) != S_OK)
        {
            TRACE_E("RegisterDragDrop error.");
        }
        //    else
        //      IDropTargetPtr = dropTarget;
        dropTarget->Release(); // RegisterDragDrop called AddRef()
    }
}

void CEditLine::RevokeDragDrop()
{
    HANDLES(RevokeDragDrop(HWindow));
}

//
// ****************************************************************************
// CInnerText
//

CInnerText::CInnerText(CEditWindow* editWindow)
    : CWindow(ooStatic)
{
    Allocated = 0;
    Message = NULL;
    Width = 0;
    Height = 0;
    EditWindow = editWindow;
}

CInnerText::~CInnerText()
{
    if (Message != NULL)
        free(Message);
}

LRESULT
CInnerText::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CInnerText::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_SIZE:
    {
        Width = LOWORD(lParam);
        Height = HIWORD(lParam);
        ItemBitmap.Enlarge(Width, Height); // allocation of bitmap in ItemBitmap.HMemDC
        return 0;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HANDLES(BeginPaint(HWindow, &ps));

        HDC dc = ItemBitmap.HMemDC;

        if (Message != NULL)
        {
            bool useDark = DarkModeShouldUseDarkColors();
            COLORREF textColor;
            if (EditWindow->Enabled)
                textColor = useDark ? GetCOLORREF(CurrentColors[ITEM_FG_NORMAL]) : GetSysColor(COLOR_WINDOWTEXT);
            else
                textColor = useDark ? RGB(160, 160, 160) : GetSysColor(COLOR_BTNSHADOW);
            HBRUSH backgroundBrush;
            if (useDark)
            {
                if (EditWindow->Enabled)
                {
                    static HBRUSH hCmdLineBrush = CreateSolidBrush(RGB(15, 15, 15));
                    backgroundBrush = hCmdLineBrush;
                }
                else
                    backgroundBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_WINDOW);
            }
            else
                backgroundBrush = (HBRUSH)(UINT_PTR)(EditWindow->Enabled ? COLOR_WINDOW + 1 : COLOR_BTNFACE + 1);
            int oldColor = SetTextColor(dc, textColor);
            HFONT oldFont = (HFONT)SelectObject(dc, EditWindow->HDPIFont != NULL ? EditWindow->HDPIFont : EnvFont);
            RECT r;
            GetClientRect(HWindow, &r);
            FillRect(dc, &r, backgroundBrush);
            int oldBkMode = SetBkMode(dc, TRANSPARENT);
            r.right -= TXEL_SPACE - 1; // bold fonts make the text overflow - hence this correction

            // PathCompactPath() works better than combining DT_PATH_ELLIPSIS with DT_END_ELLIPSIS (because the last character misbehaves).
            // Use the Unicode variant for UTF-8 paths so compaction never splits a multi-byte character.
            int wideLen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, Message, -1, NULL, 0);
            UINT codePage = CP_UTF8;
            if (wideLen == 0)
            {
                codePage = CP_ACP;
                wideLen = MultiByteToWideChar(codePage, 0, Message, -1, NULL, 0);
            }
            if (wideLen > 0)
            {
                std::wstring buffW(wideLen, L'\0');
                MultiByteToWideChar(codePage, codePage == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0, Message, -1, &buffW[0], wideLen);
                PathCompactPathW(dc, &buffW[0], r.right - r.left);
                DrawTextW(dc, buffW.c_str(), -1, &r,
                          /*DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | */ DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            }
            else
            {
                char buff[2 * MAX_PATH];
                strncpy_s(buff, _countof(buff), Message, _TRUNCATE);
                PathCompactPath(dc, buff, r.right - r.left);
                DrawText(dc, buff, -1, &r,
                         /*DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | */ DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            }
            SetBkMode(dc, oldBkMode);
            SetTextColor(dc, oldColor);
            SelectObject(dc, oldFont);
            BitBlt(ps.hdc, 0, 0, Width, Height, dc, 0, 0, SRCCOPY);
        }

        HANDLES(EndPaint(HWindow, &ps));
        return 0;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
}

void CInnerText::UpdateControl()
{
    if (HWindow != NULL)
        InvalidateRect(HWindow, NULL, FALSE);
}

BOOL CInnerText::SetText(const char* txt)
{
    CALL_STACK_MESSAGE2("CInnerText::SetText(%s)", txt);
    if (txt == NULL)
        txt = ">";
    int l = (int)strlen(txt);
    int lm = (Message == NULL) ? 0 : ((int)strlen(Message) - 1);
    if (Allocated < l + 2)
    {
        if (Message != NULL)
            free(Message);
        Message = (char*)malloc(l + 2);
        if (Message == NULL)
        {
            TRACE_E(LOW_MEMORY);
            Allocated = 0;
            return FALSE;
        }
        Allocated = l + 2;
    }
    if (lm == l && strncmp(Message, txt, l) == 0)
        return FALSE;
    memmove(Message, txt, l);
    Message[l] = '>';
    Message[l + 1] = 0;
    return TRUE;
}

int CInnerText::GetNeededWidth()
{
    if (Message == NULL)
        return 0;

    HDC dc = HANDLES(GetDC(NULL));
    if (dc != NULL)
    {
        HFONT old = (HFONT)SelectObject(dc, EditWindow->HDPIFont != NULL ? EditWindow->HDPIFont : EnvFont);
        SIZE s;
        GetTextExtentPoint32(dc, Message, (int)strlen(Message), &s);
        SelectObject(dc, old);
        HANDLES(ReleaseDC(NULL, dc));
        return s.cx + TXEL_SPACE;
    }
    return 0;
}

//
// ****************************************************************************
// CEditWindow
//

CEditWindow::CEditWindow()
    : CWindow(ooStatic)
{
#ifndef _UNICODE
    SetUnicodeWindow(TRUE);
#endif // _UNICODE
    EditLine = new CEditLine();
    EditLine->SetEditWindow(this);
    Text = new CInnerText(this);
    LastText = NULL;
    Enabled = TRUE;
    Tracking = FALSE;
    HDPIFont = NULL;
    DPIFontHeight = 0;
}

CEditWindow::~CEditWindow()
{
    if (EditLine != NULL)
        delete EditLine;
    if (Text != NULL)
        delete Text;
    if (HDPIFont != NULL)
        HANDLES(DeleteObject(HDPIFont));
    ResetStoredContent();
}

BOOL CEditWindow::Create(HWND hParent, int childID)
{
    CALL_STACK_MESSAGE2("CEditWindow::Create(, %d)", childID);
#ifndef _UNICODE
    HWND hWnd = CreateExW(0,
                          L"ComboBox",
                          L"",
                          WS_CHILD | WS_VSCROLL | WS_CLIPSIBLINGS |
                              CBS_AUTOHSCROLL | CBS_HASSTRINGS | CBS_DROPDOWN,
                          0, 0, 0, 0,
                          hParent,
                          (HMENU)(UINT_PTR)childID,
                          HInstance,
                          this);
#else
    HWND hWnd = CreateEx(0,
                         "ComboBox",
                         "",
                         WS_CHILD | WS_VSCROLL | WS_CLIPSIBLINGS |
                             CBS_AUTOHSCROLL | CBS_HASSTRINGS | CBS_DROPDOWN,
                         0, 0, 0, 0,
                         hParent,
                         (HMENU)(UINT_PTR)childID,
                         HInstance,
                         this);
#endif
    if (hWnd != NULL)
    {
        if (EditLine != NULL)
        {
            EditLine->AttachToWindow(GetWindow(HWindow, GW_CHILD));
            EditLine->RegisterDragDrop();
            if (!IsWindowUnicode(EditLine->HWindow))
                InstallWordBreakProc(EditLine->HWindow);
        }
        if (Text != NULL)
        {
            if (!Text->Create("STATIC",
                              "",
                              WS_VISIBLE | WS_CHILD | SS_RIGHT | SS_NOPREFIX,
                              0, 0, 0, 0,
                              HWindow,
                              (HMENU)IDC_DIRTEXT,
                              HInstance,
                              Text))
            {
                TRACE_E("Unable to create text control.");
            }
        }
    }
    SetFont();
    SendMessage(HWindow, CB_LIMITTEXT, GetCmdLineLimit(), 0);
    FillHistory();
    EnableWindow(HWindow, Enabled);
    return hWnd != NULL;
}

void CEditWindow::FillHistory()
{
    SendMessage(HWindow, CB_RESETCONTENT, 0, 0);
    if (Configuration.EnableCmdLineHistory)
    {
        int i;
        for (i = 0; i < EDIT_HISTORY_SIZE; i++)
            if (Configuration.EditHistory[i] != NULL)
                SendMessage(HWindow, CB_ADDSTRING, 0, (LPARAM)Configuration.EditHistory[i]);
    }
}

BOOL CEditWindow::NavigateHistory(BOOL older)
{
    if (HWindow == NULL || !Configuration.EnableCmdLineHistory)
        return FALSE;

    int count = (int)SendMessage(HWindow, CB_GETCOUNT, 0, 0);
    if (count <= 0)
        return FALSE;

    int index = (int)SendMessage(HWindow, CB_GETCURSEL, 0, 0);
    if (older)
    {
        if (index == CB_ERR)
            index = 0;
        else if (index < count - 1)
            index++;
        else
            return TRUE;
    }
    else
    {
        if (index == CB_ERR)
            return TRUE;
        if (index > 0)
            index--;
        else
            return TRUE;
    }

    if (SendMessage(HWindow, CB_SETCURSEL, index, 0) != CB_ERR)
    {
        if (EditLine != NULL && EditLine->HWindow != NULL)
        {
            int len = GetWindowTextLength(EditLine->HWindow);
            SendMessage(EditLine->HWindow, EM_SETSEL, len, len);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL CEditWindow::Dropped()
{
    return (BOOL)SendMessage(HWindow, CB_GETDROPPEDSTATE, 0, 0);
}

void CEditWindow::SetFont()
{
    if (EditLine != NULL && EditLine->HWindow != NULL &&
        Text != NULL && Text->HWindow != NULL)
    {
        LOGFONT lf;
        GetEffectiveDefaultUILogFont(&lf, HWindow);
        HFONT newFont = HANDLES(CreateFontIndirect(&lf));
        if (newFont != NULL)
        {
            HDC dc = HANDLES(GetDC(HWindow));
            TEXTMETRIC tm;
            if (dc != NULL)
            {
                HFONT oldFont = (HFONT)SelectObject(dc, newFont);
                GetTextMetrics(dc, &tm);
                SelectObject(dc, oldFont);
                HANDLES(ReleaseDC(HWindow, dc));
            }
            else
                tm.tmHeight = EnvFontCharHeight;
            if (WinLibDPISetControlFont(HWindow, newFont, FALSE))
            {
                if (HDPIFont != NULL)
                    HANDLES(DeleteObject(HDPIFont));
                HDPIFont = newFont;
                DPIFontHeight = tm.tmHeight;
            }
            else
                HANDLES(DeleteObject(newFont));
        }
        else
            WinLibDPISetControlFont(HWindow, HDPIFont != NULL ? HDPIFont : EnvFont, FALSE);
        SendMessage(EditLine->HWindow, EM_SETMARGINS, (WPARAM)EC_LEFTMARGIN | EC_RIGHTMARGIN, 0);

        RECT r;
        GetClientRect(HWindow, &r);
        ResizeChilds(r.right - r.left, r.bottom - r.top, FALSE);
        Text->UpdateControl();
    }
}

void CEditWindow::SetDirectory(const char* dir)
{
    if (Text != NULL && !Text->SetText(dir))
        return;
    if (HWindow != NULL)
    {
        RECT r;
        GetClientRect(HWindow, &r);
        ResizeChilds(r.right - r.left, r.bottom - r.top, FALSE);
        if (Text != NULL)
            Text->UpdateControl();
        UpdateWindow(HWindow);
    }
}

#define EL_XBORDER 4
#define EL_YBORDER 1

int CEditWindow::GetNeededHeight()
{
    return 2 * (EL_YBORDER + 3) + (DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight);
}

void CEditWindow::ResizeChilds(int cx, int cy, BOOL repaint)
{
    int textWidth;
    if (Text != NULL && Text->HWindow != NULL)
    {
        textWidth = Text->GetNeededWidth();
        int pulka = (cx - 2 * EL_XBORDER) / 2;
        if (textWidth > pulka)
            textWidth = pulka;
        MoveWindow(Text->HWindow, EL_XBORDER, 4, textWidth,
                   DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight, repaint);
    }
    else
        textWidth = 0;

    if (EditLine != NULL && EditLine->HWindow != NULL)
        MoveWindow(EditLine->HWindow, EL_XBORDER + textWidth, 4,
                   cx - 2 * EL_XBORDER - textWidth + 1 - WinLibDPIGetSystemMetric(HWindow, SM_CXVSCROLL),
                   DPIFontHeight > 0 ? DPIFontHeight : EnvFontCharHeight, repaint);
}

LRESULT
CEditWindow::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    SLOW_CALL_STACK_MESSAGE4("CEditWindow::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_DPICHANGED_AFTERPARENT:
        SetFont();
        return 0;

    case WM_SIZE:
    {
        LRESULT result = CWindow::WindowProc(uMsg, wParam, lParam);
        ResizeChilds(LOWORD(lParam), HIWORD(lParam), TRUE);
        return result;
    }

    case WM_DESTROY:
    {
        if (EditLine != NULL)
        {
            EditLine->RevokeDragDrop();
            EditLine->DetachWindow();
        }
        if (Text != NULL)
            Text->DetachWindow();
        break;
    }

    case WM_LBUTTONDOWN:
    {
        int sbWidth = GetSystemMetrics(SM_CXVSCROLL);
        RECT cr;
        GetClientRect(HWindow, &cr);
        if (!SendMessage(HWindow, CB_GETDROPPEDSTATE, 0, 0) &&
            LOWORD(lParam) > cr.right - 3 - sbWidth &&
            LOWORD(lParam) < cr.right - 2 &&
            HIWORD(lParam) > cr.top + 1 &&
            HIWORD(lParam) < cr.bottom - 2)
        {
            Tracking = TRUE;
        }
        break;
    }

    case WM_CAPTURECHANGED:
    case WM_LBUTTONUP:
    {
        Tracking = FALSE;
        break;
    }

    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORSTATIC:
    {
        if (DarkModeShouldUseDarkColors())
        {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, Enabled ? GetCOLORREF(CurrentColors[ITEM_FG_NORMAL])
                                      : RGB(160, 160, 160));
            if (Enabled)
            {
                SetBkColor(hdc, RGB(15, 15, 15));
                static HBRUSH hCmdLineBrush = CreateSolidBrush(RGB(15, 15, 15));
                return (LRESULT)hCmdLineBrush;
            }
            else
            {
                SetBkColor(hdc, GetCOLORREF(CurrentColors[ITEM_BK_NORMAL]));
                return (LRESULT)HDialogBrush;
            }
        }
        break;
    }

    case WM_PAINT:
    {
        RECT cr;
        GetClientRect(HWindow, &cr);
        // ensure the 2-pixel frame around the combo is not cleared during painting
        RECT r;
        r.left = 0;
        r.top = 0;
        r.right = cr.right;
        r.bottom = 2;
        ValidateRect(HWindow, &r);
        r.left = 0;
        r.top = cr.bottom - 2;
        r.right = cr.right;
        r.bottom = cr.bottom;
        ValidateRect(HWindow, &r);
        r.left = 0;
        r.top = 2;
        r.right = 2;
        r.bottom = cr.bottom - 2;
        ValidateRect(HWindow, &r);
        r.left = cr.right - 2;
        r.top = 2;
        r.right = cr.right;
        r.bottom = cr.bottom - 2;
        ValidateRect(HWindow, &r);

        HDC hDC = HANDLES(GetDC(HWindow));

        if (DarkModeShouldUseDarkColors())
        {
            HPEN hDarkPen = CreatePen(PS_SOLID, 1, RGB(24, 24, 24));
            HPEN hOldPen2 = (HPEN)SelectObject(hDC, hDarkPen);
            HBRUSH hCmdLineBrush = CreateSolidBrush(RGB(24, 24, 24));
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hDC, hCmdLineBrush);
            // fill only the border area, exclude child controls
            if (EditLine != NULL && EditLine->HWindow != NULL)
            {
                RECT editRC;
                GetWindowRect(EditLine->HWindow, &editRC);
                ScreenToClient(HWindow, (LPPOINT)&editRC);
                ScreenToClient(HWindow, ((LPPOINT)&editRC) + 1);
                ExcludeClipRect(hDC, editRC.left, editRC.top, editRC.right, editRC.bottom);
            }
            if (Text != NULL && Text->HWindow != NULL)
            {
                RECT textRC;
                GetWindowRect(Text->HWindow, &textRC);
                ScreenToClient(HWindow, (LPPOINT)&textRC);
                ScreenToClient(HWindow, ((LPPOINT)&textRC) + 1);
                ExcludeClipRect(hDC, textRC.left, textRC.top, textRC.right, textRC.bottom);
            }
            Rectangle(hDC, cr.left, cr.top, cr.right, cr.bottom);
            SelectObject(hDC, hOldPen2);
            DeleteObject(hDarkPen);
            SelectObject(hDC, hOldBrush);
            DeleteObject(hCmdLineBrush);
            HANDLES(ReleaseDC(HWindow, hDC));
            break;
        }

        // we will draw our own (the outer gray and the inner sunken)
        HPEN hOldPen = (HPEN)SelectObject(hDC, BtnFacePen);
        SelectObject(hDC, HANDLES(GetStockObject(NULL_BRUSH)));
        Rectangle(hDC, cr.left, cr.top, cr.right, cr.bottom);
        SelectObject(hDC, BtnShadowPen);
        MoveToEx(hDC, cr.left + 1, cr.bottom - 2, NULL);
        LineTo(hDC, cr.left + 1, cr.top + 1);
        LineTo(hDC, cr.right - 2, cr.top + 1);
        SelectObject(hDC, BtnHilightPen);
        MoveToEx(hDC, cr.right - 2, cr.top + 1, NULL);
        LineTo(hDC, cr.right - 2, cr.bottom - 2);
        LineTo(hDC, cr.left, cr.bottom - 2);

        if (WindowsVistaAndLater)
        {
            // Vista finally fixed the combobox flickering during resize
            // so we must manually clear the area between child windows and the
            // combobox edge, otherwise garbage remains there
            (HPEN) SelectObject(hDC, WndPen);
            Rectangle(hDC, cr.left + EL_XBORDER - 1, cr.top + 4 - 1,
                      cr.right - GetSystemMetrics(SM_CXVSCROLL) - 1, cr.bottom - 4 + 1);
        }

        // if a visual style is active, we won't decorate the button
        if (IsAppThemed())
        {
            SelectObject(hDC, hOldPen);
            HANDLES(ReleaseDC(HWindow, hDC));
            break;
        }

        // ensure the 2-pixel frame around the button is not cleared during painting
        int sbWidth = GetSystemMetrics(SM_CXVSCROLL);
        r.left = cr.right - 2 - sbWidth;
        r.top = 2;
        r.right = cr.right - 2;
        r.bottom = 4;
        ValidateRect(HWindow, &r);
        r.left = cr.right - 2 - sbWidth;
        r.top = cr.bottom - 4;
        r.right = cr.right - 2;
        r.bottom = cr.bottom - 2;
        ValidateRect(HWindow, &r);
        r.left = cr.right - 2 - sbWidth;
        r.top = 2;
        r.right = cr.right - 2 - sbWidth + 2;
        r.bottom = cr.bottom - 2;
        ValidateRect(HWindow, &r);
        r.left = cr.right - 4;
        r.top = 2;
        r.right = cr.right - 2;
        r.bottom = cr.bottom - 2;
        ValidateRect(HWindow, &r);

        // draw a custom frame around the button
        HPEN leftTopPen;
        HPEN bottomRightPen;
        POINT pos;
        GetCursorPos(&pos);
        ScreenToClient(HWindow, &pos);
        if (Tracking && pos.x > cr.right - 3 - sbWidth &&
            pos.x < cr.right - 2 &&
            pos.y > cr.top + 1 &&
            pos.y < cr.bottom - 2)
        {
            // draw a sunken frame
            leftTopPen = BtnShadowPen;
            //bottomRightPen = BtnHilightPen;
            bottomRightPen = BtnShadowPen;
        }
        else
        {
            // draw a normal frame
            leftTopPen = BtnHilightPen;
            bottomRightPen = BtnShadowPen;
        }
        SelectObject(hDC, BtnFacePen);
        SelectObject(hDC, HANDLES(GetStockObject(NULL_BRUSH)));
        Rectangle(hDC, cr.right - 2 - sbWidth + 1, 3, cr.right - 3, cr.bottom - 3);
        SelectObject(hDC, leftTopPen);
        MoveToEx(hDC, cr.right - 2 - sbWidth, cr.bottom - 4, NULL);
        LineTo(hDC, cr.right - 2 - sbWidth, cr.top + 2);
        LineTo(hDC, cr.right - 3, cr.top + 2);
        SelectObject(hDC, bottomRightPen);
        MoveToEx(hDC, cr.right - 3, cr.top + 2, NULL);
        LineTo(hDC, cr.right - 3, cr.bottom - 3);
        LineTo(hDC, cr.right - 2 - sbWidth - 1, cr.bottom - 3);

        SelectObject(hDC, hOldPen);
        HANDLES(ReleaseDC(HWindow, hDC));
        break;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
}

BOOL CEditWindow::HideCaret()
{
    if (EditLine->HWindow == NULL)
        return FALSE;
    if (GetFocus() != EditLine->HWindow)
        return FALSE;
    return ::HideCaret(EditLine->HWindow);
}

void CEditWindow::ShowCaret()
{
    if (EditLine->HWindow != NULL)
        ::ShowCaret(EditLine->HWindow);
}

void CEditWindow::Enable(BOOL enable)
{
    if (Enabled != enable)
    {
        Enabled = enable;
        EnableWindow(HWindow, Enabled);
        if (EditLine != NULL && EditLine->HWindow != NULL)
            InvalidateRect(EditLine->HWindow, NULL, TRUE);
        if (Text != NULL)
            Text->UpdateControl();
        if (HWindow != NULL)
            InvalidateRect(HWindow, NULL, TRUE);
    }
}

void CEditWindow::StoreContent()
{
    if (HWindow == NULL)
        return;
    ResetStoredContent();
    int textLen = GetWindowTextLength(EditLine->HWindow);
    if (textLen > 0)
    {
        LastText = (char*)malloc(textLen + 1);
        if (LastText != NULL)
        {
            GetWindowText(EditLine->HWindow, LastText, textLen + 1);
            SendMessage(EditLine->HWindow, EM_GETSEL, (WPARAM)&LastSelStart, (LPARAM)&LastSelEnd);
        }
    }
}

void CEditWindow::RestoreContent()
{
    if (Enabled && LastText != NULL)
    {
        // if the old window state (contents and selection) was saved, we restore it
        SetWindowText(HWindow, LastText);
        SendMessage(EditLine->HWindow, EM_SETSEL, (WPARAM)LastSelStart, (LPARAM)LastSelEnd);
    }
}

void CEditWindow::ResetStoredContent()
{
    if (LastText != NULL)
    {
        free(LastText);
        LastText = NULL;
    }
}
