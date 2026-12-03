// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
/*
| Date | Summary | Reason | Ticket | Model |
| 2026-12-03 | Share one growing index for wrapped Unicode rows. | Keep seeking and scrolling responsive on long logical lines. | https://github.com/KRtkovo-eu-AI/salamander/issues/894 | GPT-6 |
| 2026-11-28 | Expose Internal Viewer menu-key dispatch. | The message-loop thread must route Alt mnemonics and F10 through the custom menu bar. | https://github.com/KRtkovo-eu-AI/salamander/issues/862 | openrouter/openai/gpt-6-luna-pro |
| 2026-11-25 | Accept a protected read and a generated-report source together. | Internal viewer navigation keeps both the approved handle and the original file. | https://github.com/KRtkovo-eu-AI/salamander/pull/843 | Grok 4.7 |
| 2026-11-20 | Store the original source and provider beside the generated report. | Preserve UnISO report navigation from its source list. | | gpt-6.2-sol |
| 2026-11-15 | Own a verified read handle per viewer document. | Read protected files without a whole-file snapshot. | #731 | GPT-6 |
| 2026-11-15 | Explain protected viewer ownership. | Keep one approved snapshot scoped to its viewer. | #731 | GPT-6 |
| 2026-11-08 | Accept an optional read-only snapshot in the internal viewer. | Keep the normal file reader and plugin entry points available. | | GPT-6.1 Sol (Codex) |
| 2026-11-04 | Cache sparse line-number checkpoints for Internal Viewer. | Avoid O(n) full-file rescans on every paint/status update near EOF (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
| 2026-11-05 | Cache previous visual-row size for line-up scrolling. | Scroll-up still recomputed ZeroLineSize on every step while scroll-down reused FirstLineSize (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
| 2026-11-05 | Cache decoded wrap-row starts per logical line. | Line-up through wrapped UTF-8 rows re-walked the whole logical line on every step (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
| 2026-11-05 | Index every logical line start for O(log n) line-up. | Scroll-up still called FindSeekBefore per step; scroll-down reused FirstLineSize (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
*/

#pragma once

#include <memory>
#include <string>
#include <vector>

// A broker-opened read handle belongs to exactly one viewer document.
struct ViewerReadHandleCloser
{
    void operator()(void* handle) const { if (handle && handle != INVALID_HANDLE_VALUE) CloseHandle(handle); }
};
using ViewerReadHandle = std::unique_ptr<void, ViewerReadHandleCloser>;

#define VIEW_BUFFER_SIZE 60000 // 0.5 * VIEW_BUFFER_SIZE must be > max. length \
                               // of a displayable line
#define BORDER_WIDTH 3         // separates the text from the window edge
#define APROX_LINE_LEN 1000

#define FIND_TEXT_LEN 201                    // +1; WARNING: should match GREP_TEXT_LEN
#define FIND_LINE_LEN 10000                  // must be > FIND_TEXT_LEN and the max line length for REGEXP (different macro for GREP)
#define TEXT_MAX_LINE_LEN 10000              // when a line is longer we ask about switching to hex mode; must be <= FIND_LINE_LEN
#define RECOGNIZE_FILE_TYPE_BUFFER_LEN 10000 // how many characters from the start of the file to use to recognize the file type (RecognizeFileType())

#include "common/unicode/ViewerBomText.h"

class CMenuPopup;
class CMenuBar;

#define VIEWER_HISTORY_SIZE 30 // number of remembered strings

// menu positions - redo when the menu changes!
#define VIEWER_FILE_MENU_INDEX 0         // in the viewer main menu
#define VIEWER_FILE_MENU_OTHFILESINDEX 3 // in the File submenu of the viewer main menu
#define VIEWER_EDIT_MENU_INDEX 1         // in the viewer main menu
#define VIEW_MENU_INDEX 3                // in the viewer main menu
#define CODING_MENU_INDEX 4              // in the viewer main menu
#define OPTIONS_MENU_INDEX 5             // in the viewer main menu

#define WM_USER_VIEWERREFRESH WM_APP + 201 // [0, 0] - perform a refresh
#define WM_USER_GETZOOM WM_APP + 202      // [0, 0] -> current ZoomPercent
#define WM_USER_VIEWERZOOMCHANGED WM_APP + 203 // [0, 0] - apply shared viewer zoom
#define WM_USER_VIEWERLOGCHANGE WM_APP + 204 // [0, 0] - the watched file changed

#ifndef INSIDE_SALAMANDER
char* LoadStr(int resID);
char* GetErrorText(DWORD error);
#endif // INSIDE_SALAMANDER

extern char* ViewerHistory[VIEWER_HISTORY_SIZE];

void HistoryComboBox(HWND hWindow, CTransferInfo& ti, int ctrlID, char* Text,
                     int textLen, BOOL hexMode, int historySize, char* history[],
                     BOOL changeOnlyHistory = FALSE);
void DoHexValidation(HWND edit, const int textLen);
void ConvertHexToString(char* text, char* hex, int& len);

int GetHexOffsetMode(unsigned __int64 fileSize, int& hexOffsetLength);
void PrintHexOffset(char* s, unsigned __int64 offset, int mode);

void GetDefaultViewerLogFont(LOGFONT* lf);

// ****************************************************************************

class CFindSetDialog : public CCommonDialog
{
public:
    int Forward, // forward/backward (1/0)
        WholeWords,
        CaseSensitive,
        HexMode,
        Regular;

    char Text[FIND_TEXT_LEN];

    CFindSetDialog(HINSTANCE modul, int resID, UINT helpID)
        : CCommonDialog(modul, resID, helpID, NULL, ooStatic)
    {
        Forward = TRUE;
        WholeWords = FALSE;
        CaseSensitive = FALSE;
        HexMode = FALSE;
        Regular = FALSE;
        Text[0] = 0;
    }

    CFindSetDialog& operator=(CFindSetDialog& d)
    {
        Forward = d.Forward;
        WholeWords = d.WholeWords;
        CaseSensitive = d.CaseSensitive;
        HexMode = d.HexMode;
        Regular = d.Regular;
        memmove(Text, d.Text, FIND_TEXT_LEN);
        return *this;
    }

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    int CancelHexMode, // only for the Cancel button to work correctly
        CancelRegular;
};

// ****************************************************************************

class CViewerGoToOffsetDialog : public CCommonDialog
{
public:
    CViewerGoToOffsetDialog(HWND parent, __int64* offset)
        : CCommonDialog(HLanguage, IDD_VIEWERGOTOOFFSET, IDD_VIEWERGOTOOFFSET, parent) { Offset = offset; }

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

protected:
    __int64* Offset;
};

// ****************************************************************************

enum CViewType
{
    vtText,
    vtHex
};

class CViewerWindow : public CWindow
{
public:
    CViewerWindow(const char* fileName, CViewType type, const char* caption,
                  BOOL wholeCaption, CObjectOrigin origin, int enumFileNamesSourceUID,
                  int enumFileNamesLastFileIndex);
    ~CViewerWindow();

    // The menu bar is a child CWindow.  Its HWND must be destroyed before the
    // CMenuBar object is released, otherwise WinLib can still dispatch to it.
    void DestroyViewerMenuControls();
    BOOL IsMenuBarMessage(CONST MSG* lpMsg);

    void OpenFile(const char* file, const char* caption, BOOL wholeCaption,
                  std::unique_ptr<std::vector<BYTE>> snapshot = {}, ViewerReadHandle readHandle = {}); // does not manage Lock
    void OpenFileW(const wchar_t* file, const char* caption, BOOL wholeCaption,
                   std::unique_ptr<std::vector<BYTE>> snapshot = {}, ViewerReadHandle readHandle = {}); // does not manage Lock

    void SetReportSource(const char* pluginID, const char* sourcePath, int sourceUID, int sourceIndex);

    virtual BOOL Is(int type) { return type == otViewerWindow || CWindow::Is(type); }
    BOOL IsGood() { return Buffer != NULL && ViewerFont != NULL; }
    void InitFindDialog(CFindSetDialog& dlg)
    {
        FindDialog = dlg;
        if (FindDialog.Text[0] == 0)
            return;
        else
        {
            if (FindDialog.Regular)
            {
                RegExp.Set(FindDialog.Text, 0);
            }
            else
            {
                if (FindDialog.HexMode)
                {
                    char hex[FIND_TEXT_LEN];
                    int len;
                    ConvertHexToString(FindDialog.Text, hex, len);
                    SearchData.Set(hex, len, 0);
                }
                else
                    SearchData.Set(FindDialog.Text, 0);
            }
        }
    }

    HANDLE GetLockObject(); // object for the disk cache - viewing from a ZIP
    void CloseLockObject();

    void ConfigHasChanged(); // called after OK in the configuration dialog

    // returns text for Find - the (null-terminated) selected block; 'buf' is at least
    // FIND_TEXT_LEN bytes; returns TRUE if the buffer is filled (a block exists, etc.); returns the number
    // of written characters without the null terminator into 'len'
    BOOL GetFindText(char* buf, int& len, BOOL hexMode);

protected:
    void FatalFileErrorOccured(DWORD repeatCmd = -1); // called when a file error occurs (viewer refresh/clear is required)

    void OnVScroll();

    void CodeCharacters(unsigned char* start, unsigned char* end);
    // if 'hFile' is NULL, Prepare/LoadBefore/LoadBehind open and close the file themselves
    // if 'hFile' points to a variable (initialize its value to NULL at the start),
    // the methods open the file and store the file handle into that variable (when opening succeeds).
    // On the next call they do not open the file again and reuse the handle from that variable.
    // They also do not close the handle when exiting; the caller must handle that.
    // This is an optimization for network drives where repeatedly opening/closing the file 
    // slowed down searching terribly.
    BOOL LoadBefore(HANDLE* hFile);
    BOOL LoadBehind(HANDLE* hFile);

    // if a read error occurs, fatalErr == TRUE; ExitTextMode does not arise here (it does not become TRUE)
    __int64 Prepare(HANDLE* hFile, __int64 offset, __int64 bytes, BOOL& fatalErr);

    void GoToEnd() { SeekY = MaxSeekY; }
    // if a read error occurs, fatalErr == TRUE; ExitTextMode is TRUE when switching to hex mode
    void FileChanged(HANDLE file, BOOL testOnlyFileSize, BOOL& fatalErr, BOOL detectFileType,
                     BOOL* calledHeightChanged = NULL);
    // if a read error occurs, fatalErr == TRUE; ExitTextMode is TRUE when switching to hex mode
    void HeightChanged(BOOL& fatalErr);
    // if a read error occurs, fatalErr == TRUE; ExitTextMode is TRUE when switching to hex mode
    __int64 ZeroLineSize(BOOL& fatalErr, __int64* firstLineEndOff = NULL, __int64* firstLineCharLen = NULL);

    // text view only; if a read error occurs, fatalErr == TRUE; ExitTextMode is TRUE
    // when switching to hex mode
    __int64 FindSeekBefore(__int64 seek, int lines, BOOL& fatalErr, __int64* firstLineEndOff = NULL,
                           __int64* firstLineCharLen = NULL, BOOL addLineIfSeekIsWrap = FALSE);
    // 'hFile' parameter, see the comment for Prepare(); if a read error occurs, fatalErr == TRUE;
    // ExitTextMode does not arise here (it does not become TRUE)
    BOOL FindNextEOL(HANDLE* hFile, __int64 seek, __int64 maxSeek, __int64& lineEnd, __int64& nextLineBegin, BOOL& fatalErr);
    // if a read error occurs, fatalErr == TRUE; ExitTextMode is TRUE when switching to hex mode
    BOOL FindPreviousEOL(HANDLE* hFile, __int64 seek, __int64 minSeek, __int64& lineBegin,
                         __int64& previousLineEnd, BOOL allowWrap,
                         BOOL takeLineBegin, BOOL& fatalErr, int* lines, __int64* firstLineEndOff = NULL,
                         __int64* firstLineCharLen = NULL, BOOL addLineIfSeekIsWrap = FALSE);
    BOOL FindPreviousDecodedEOL(HANDLE* hFile, __int64 seek, __int64 minSeek, __int64& lineBegin,
                                __int64& previousLineEnd, BOOL allowWrap,
                                BOOL takeLineBegin, BOOL& fatalErr, int* lines, __int64* firstLineEndOff = NULL,
                                __int64* firstLineCharLen = NULL, BOOL addLineIfSeekIsWrap = FALSE);

    // if a read error occurs, fatalErr == TRUE; ExitTextMode is TRUE when switching to hex mode
    __int64 FindBegin(__int64 seek, BOOL& fatalErr);
    void ChangeType(CViewType type);

    void Paint(HDC dc);
    void SetScrollBar();
    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    // posts WM_MOUSEMOVE (used to move the block end to new mouse coordinates or
    // to recalculate the block end when the view shifts)
    void PostMouseMove();

    // scroll the view one line up
    BOOL ScrollViewLineUp(DWORD repeatCmd = -1, BOOL* scrolled = NULL, BOOL repaint = TRUE,
                          __int64* firstLineEndOff = NULL, __int64* firstLineCharLen = NULL);

    // scroll the view one line down
    BOOL ScrollViewLineDown(BOOL fullRedraw = FALSE);

    // invalidate + optionally update selected rows of the view
    void InvalidateRows(int minRow, int maxRow, BOOL update = TRUE);

    // adjust OriginX if needed so that the x coordinate 'x' is visible in the view
    void EnsureXVisibleInView(__int64 x, BOOL showPrevChar, BOOL& fullRedraw,
                              __int64 newFirstLineLen = -1, BOOL ignoreFirstLine = FALSE,
                              __int64 maxLineLen = -1);

    // determine the maximum length of a visible line in the view (text mode: must be repainted,
    // otherwise LineOffset is outdated)
    __int64 GetMaxVisibleLineLen(__int64 newFirstLineLen = -1, BOOL ignoreFirstLine = FALSE);

    // determine the maximum OriginX for the current view (text mode: must be repainted,
    // otherwise LineOffset is outdated)
    __int64 GetMaxOriginX(__int64 newFirstLineLen = -1, BOOL ignoreFirstLine = FALSE, __int64 maxLineLen = -1);

    // determine the x coordinate 'x' of position 'offset' in the file on the line; if 'lineInView' is not -1,
    // use the line 'lineInView' from LineOffset and ignore 'lineBegOff', 'lineCharLen',
    // and 'lineEndOff'
    BOOL GetXFromOffsetInText(__int64* x, __int64 offset, int lineInView, __int64 lineBegOff = -1,
                              __int64 lineCharLen = -1, __int64 lineEndOff = -1);

    // find the closest file position 'offset' for the suggested x coordinate 'suggestedX' on the line;
    // returns in 'x' the x coordinate of position 'offset' in the file on the line; if 'lineInView' is not -1,
    // use the line 'lineInView' from LineOffset and ignore 'lineBegOff', 'lineCharLen',
    // and 'lineEndOff'
    BOOL GetOffsetFromXInText(__int64* x, __int64* offset, __int64 suggestedX, int lineInView,
                              __int64 lineBegOff = -1, __int64 lineCharLen = -1,
                              __int64 lineEndOff = -1);

    // return the file offset based on the [x, y] coordinates on the screen; if 'leftMost'
    // is FALSE the left and right halves of a character correspond to different offsets, if TRUE any point on the character
    // shares the same offset (the offset of that character) - used when detecting a click inside a block;
    // if 'onHexNum' != NULL and we are in hex mode and [x, y] is on a hex digit or a character,
    // '*onHexNum' becomes TRUE
    // if a read error occurs, fatalErr == TRUE; ExitTextMode does not arise here (it does not become TRUE)
    BOOL GetOffset(__int64 x, __int64 y, __int64& offset, BOOL& fatalErr, BOOL leftMost = FALSE,
                   BOOL* onHexNum = NULL);

    // return the file offset 'offset' at x coordinate 'x' on a line beginning at the offset
    // 'lineBegOff' with a length of 'lineCharLen' displayed characters (expanded tabs; this is
    // not used in hex mode, set to 0) and ending at 'lineEndOff' (not used in hex mode, set to 0);
    // returns in 'offsetX' the x coordinate of 'offset' (implemented only for text mode and
    // not necessarily equal to 'x'); if 'onHexNum' != NULL and we are in hex mode and the x coordinate 'x' is on
    // a hex digit or character, '*onHexNum' becomes TRUE; if a read error occurs, fatalErr == TRUE;
    // ExitTextMode does not arise here (it does not become TRUE); if 'getXFromOffset' is TRUE (we support it only for
    // the text view; set 'offset', 'offsetX', and 'onHexNum' to NULL), return the X coordinate (in 'foundX')
    // of the character at offset 'findOffset' instead of offset
    BOOL GetOffsetOrXAbs(__int64 x, __int64* offset, __int64* offsetX, __int64 lineBegOff, __int64 lineCharLen,
                         __int64 lineEndOff, BOOL& fatalErr, BOOL* onHexNum, BOOL getXFromOffset = FALSE,
                         __int64 findOffset = -1, __int64* foundX = NULL);

    // for a large selection (over 100 MB) ask the user whether they really want to allocate the selection
    // for drag & drop or the clipboard
    BOOL CheckSelectionIsNotTooBig(HWND parent, BOOL* msgBoxDisplayed = NULL);

    // if a read error occurs, fatalErr == TRUE; ExitTextMode does not arise here (it does not become TRUE)
    HGLOBAL GetSelectedText(BOOL& fatalErr); // text for clipboard and drag & drop operations
    HGLOBAL GetSelectedTextW(BOOL& fatalErr, int* textLen); // decoded Unicode text for clipboard and drag & drop operations

    BOOL HasDecodedTextMode() const { return Type == vtText && Salamander::Unicode::IsDecodedEncoding(TextEncoding); }
    BOOL HasDecodedTextEncoding() const { return Salamander::Unicode::IsDecodedEncoding(TextEncoding); }
    __int64 TextStartOffset() const { return HasDecodedTextEncoding() ? TextContentOffset : 0; }
    // Legacy (non-decoded) buffers hold bytes in the regional code page shown by
    // MyTextOut; returns that code page when it differs from the process code page.
    UINT GetLegacyFindCodePage() const;
    // Re-applies FindDialog.Text to RegExp/SearchData in the encoding of the searched bytes.
    void PrepareFindPattern();
    // Word-character test for "whole words" on searched (non-decoded) bytes.
    BOOL IsFindWordChar(char c) const;
    BOOL DecodeTextRange(HANDLE* hFile, __int64 start, __int64 end, Salamander::Unicode::DecodedRun& run,
                         BOOL& fatalErr, bool flush = true);
    BOOL ReadDecodedScalar(HANDLE* hFile, __int64 offset, Salamander::Unicode::DecodedRun& scalar, BOOL& fatalErr);
    BOOL GetDecodedOffsetFromPixel(__int64 pixelX, __int64 originCell, __int64* offset, __int64 lineBegOff,
                                   __int64 lineEndOff, BOOL& fatalErr);
    BOOL GetDecodedDoubleClickSelection(__int64 offset, BOOL wholeLine, __int64& selectionStart,
                                        __int64& selectionEnd, BOOL& fatalErr);
    __int64 PreviousTextOffset(__int64 offset, BOOL& fatalErr);
    __int64 NextTextOffset(__int64 offset, BOOL& fatalErr);
    BOOL ReadDecodedTextLine(HANDLE* hFile, __int64 lineOffset, __int64 maxCells,
                             Salamander::Unicode::DecodedRun& visualLine, __int64& lineEnd,
                             __int64& nextLineBegin, BOOL& eol, BOOL& wrapped,
                             int& eolBytes, BOOL& fatalErr);
    void PaintDecodedText(HDC dc, const RECT& fullLine, int lines, int columns, int clipFirstRow,
                          int clipLastRow, BOOL& fatalErr, BOOL& setFindOffset);
    BOOL FindDecodedLiteral(HANDLE* hFile, BOOL forward, WORD flags, BOOL& foundMatch, BOOL& fatalErr);
    // Regular expression on UTF-8/UTF-16 text (text and hex view): lines are decoded and searched
    // as UTF-8 (RegExp in UTF-8 mode, see PrepareFindPattern). On a match sets the selection and
    // FindOffset and returns TRUE; 'noNotFound' = a message (empty match, low memory) was shown.
    BOOL FindDecodedRegExp(HANDLE* hFile, BOOL forward, BOOL& noNotFound, BOOL& escPressed, BOOL& fatalErr);
    BOOL UseDecodedRegExp() const { return HasDecodedTextEncoding() && FindDialog.Regular && !FindDialog.HexMode; }

    void SetToolTipOffset(__int64 offset);

    void SetViewerCaption();

    // set CodeType + UseCodeTable + CodeTable + window caption
    // WARNING: CodeTables.Valid(c) must return TRUE
    void SetCodeType(int c);

    BOOL CreateViewerBrushs();
    void ReleaseViewerBrushs();
    void SetViewerFont();
    void SetViewerZoom(int percent);
    void RefreshStatusBarDPI();
    void LayoutStatusBar();
    void UpdateStatusBar(__int64 offset = -1);
    void SetLogViewMode(BOOL enable);
    void RefreshLogView();
    void ScheduleLogViewRetry();
    void CancelLogViewRetry();
    void StartLogViewWatcher();
    void StopLogViewWatcher();
    static DWORD WINAPI LogViewWatcherThreadProc(LPVOID param);
    int GetTextLeft() const;
    int GetDocumentTop() const;
    __int64 GetDocumentLineNumber(__int64 offset, __int64* lineStart = NULL);
    // Ensures LogicalLineStarts covers the file (one sequential scan). Used by
    // ZeroLineSize() so line-up does not re-read the file on every step.
    BOOL EnsureLogicalLineIndex(BOOL& fatalErr);
    // Greatest i with LogicalLineStarts[i] <= offset, or -1.
    int FindLogicalLineIndexForOffset(__int64 offset) const;
    // Fills DecodedWrapRowStarts for one logical line (cached by line begin).
    BOOL BuildDecodedWrapRowStarts(HANDLE* hFile, __int64 logicalBegin, BOOL& fatalErr);
    void ReleaseDecodedWrapRowStarts();

    void ResetMouseWheelAccumulator()
    {
        MouseWheelAccumulator = 0;
        MouseHWheelAccumulator = 0;
    }

    void ReleaseMouseDrag();

    void FindNewSeekY(__int64 newSeekY, BOOL& fatalErr);

    // calls SalMessageBox internally and blocks Paint just for it (only clears the viewer background, does not touch the file)
    int SalMessageBoxViewerPaintBlocked(HWND hParent, LPCTSTR lpText, LPCTSTR lpCaption, UINT uType);

    // One allocation holds converted text followed by the original file bytes.
    // Both views share Seek/Loaded and are moved/invalidated together.
    unsigned char* Buffer; // converted text, with size VIEW_BUFFER_SIZE
    unsigned char* RawBuffer; // original bytes, with size VIEW_BUFFER_SIZE
    unsigned char* GetSearchBuffer() { return FindDialog.HexMode ? RawBuffer : Buffer; }
    char* FileName;        // currently viewed file
    // Protected bytes belong to one viewer and are not a reusable elevated handle.
    std::unique_ptr<const std::vector<BYTE>> ProtectedSnapshot;
    ViewerReadHandle ProtectedReadHandle;
    BOOL GetViewerSize(HANDLE file, CQuadWord& size, DWORD& error) const;
    BOOL ReadViewerAt(HANDLE file, ULONGLONG offset, void* buffer, DWORD bytes, DWORD& read) const;
    std::wstring FileNameW; // Unicode filename for local file I/O when available
    __int64 Seek,          // offset of byte 0 in Buffer within the file
        Loaded,            // number of valid bytes in Buffer
        OriginX,           // first displayed column (in characters)
        SeekY,             // seek of the first displayed line
        MaxSeekY,          // seek of the end of the viewed file
        FileSize,          // file size
        ViewSize,          // size of the displayed portion of the file (in bytes)
        FirstLineSize,     // size of the first displayed line (in bytes)
        LastLineSize,      // size of the last fully displayed line (in bytes)
        // Byte length of the visual row immediately above SeekY.  Scroll-down
        // fills this from FirstLineSize so the next line-up is O(1); -1 means
        // ZeroLineSize() must recompute.  PrevLineSizeCacheSeekY is the SeekY
        // the cache belongs to (-1 = invalid).
        PrevLineSizeCache,
        PrevLineSizeCacheSeekY;
    // Visual-row starts for one decoded logical line while WrapText is on.
    // Line-up reuses this so scrolling through a long wrapped line is not O(n^2).
    std::vector<__int64> DecodedWrapRowStarts;
    __int64 DecodedWrapCacheLineBegin; // logical-line begin the array describes (-1 = invalid)

    __int64 StartSelection,           // seek of the selection start (including that character) (-1 = no selection yet)
        EndSelection;                 // seek of the selection end (up to but not including that character) (-1 = no selection yet)
    int TooBigSelAction;              // D&D or auto-/copy-to-clip of blocks over 100 MB: 0 = ask, 1 = YES, 2 = NO
    int EndSelectionRow;              // y offset of the line containing EndSelection (relative to the client area)
                                      // valid only during block dragging; used to optimize painting
                                      // if it is -1, the optimization is skipped
    __int64 EndSelectionPrefX;        // preferred x coordinate when dragging the block end via Shift+up/down arrows (-1 = none)
    TDirectArray<__int64> LineOffset; // array with offsets of line beginnings and ends (without EOL) + lengths in displayed characters (a triple per line)
    BOOL WrapIsBeforeFirstLine;       // text view only in wrap mode: the line before the first view line is a wrap (not an EOL)
    BOOL MouseDrag;                   // is the block being dragged with the mouse?
    BOOL ChangingSelWithShiftKey;     // is the selection being changed via Shift+key (arrows, End, Home)

    CFindSetDialog FindDialog;
    CSearchData SearchData;
    CRegularExpression RegExp;
    BYTE FindLowerTable[256];         // case-insensitive map for legacy bytes in FindLowerTableCodePage
    UINT FindLowerTableCodePage = 0;  // code page FindLowerTable was built for (0 = not built)
    __int64 FindOffset,             // seek from which to search
        LastFindSeekY,               // seek of the first screen line after searching, for detecting back-and-forth movement
        LastFindOffset;              // seek from which to search (set after searching), for detecting back-and-forth movement
    BOOL ResetFindOffsetOnNextPaint; // TRUE = set FindOffset during the next WM_PAINT (the visible page size is known only after drawing, enabling FindOffset to be set even for backward searches)
    BOOL SelectionIsFindResult;      // TRUE = the selection was created as a search result

    int DefViewMode; // 0 = Auto-Select, 1 = Text, 2 = Hex
    CViewType Type;  // display type
    BOOL EraseBkgnd; // ensure the background is cleared once at the beginning

    int Width,  // window width (in points)
        Height; // window height (in points)

    BOOL EnablePaint; // for recursive Paint calls on errors: FALSE = only clear the viewer background (leave the file alone)

    BOOL ScrollToSelection; // during the next drawing shift to the selection position (OriginX)

    double ScrollScaleX,  // horizontal scrollbar coefficient
        ScrollScaleY;     // vertical scrollbar coefficient
    BOOL EnableSetScroll; // do not refresh scrollbar data while dragging

    __int64 ToolTipOffset; // hex mode: file offset (shown in the tooltip)
    HWND HToolTip;         // tooltip window

    HANDLE Lock; // handle for the disk cache

    BOOL WrapText; // local copy of Configuration.WrapText
    BOOL ShowLineNumbers;
    BOOL ShowStatusBar;
    BOOL LogViewMode;
    HANDLE LogViewStopEvent;
    HANDLE LogViewWatcherThread;
    BOOL LogViewRetryScheduled;
    std::wstring LogViewDirectoryW;
    std::wstring LogViewFileNameW;
    int LineNumberDigits;

    BOOL CodePageAutoSelect;  // local copy of Configuration.CodePageAutoSelect
    char DefaultConvert[200]; // local copy of Configuration.DefaultConvert

    BOOL ExitTextMode;  // TRUE = the current message processing must end quickly; switching to hex mode
                        //         (the file is unsuitable for text mode, it lacks EOLs)
    BOOL ForceTextMode; // TRUE = the user insists on text mode at any cost (they will wait)

    int CodeType;        // numeric encoding identifier; CodeTables memory for this viewer window
    BOOL UseCodeTable;   // should CodeTable be used for recoding?
    char CodeTable[256]; // code table
    Salamander::Unicode::BomEncoding TextEncoding; // decoded text mode selected for BOM/UTF-8 files
    __int64 TextContentOffset;                // first raw byte of text content (after BOM when present)

    char CurrentDir[SAL_MAX_PATH]; // path for the open dialog

    BOOL WaitForViewerRefresh;   // TRUE - waiting for WM_USER_VIEWERREFRESH; other commands are skipped
    __int64 LastSeekY;           // SeekY before the error
    __int64 LastOriginX;         // OriginX before the error
    DWORD RepeatCmdAfterRefresh; // command to repeat after refresh (-1 = no command)

    char* Caption;     // if not NULL, contains the proposed viewer window caption
    BOOL WholeCaption; // meaningful if Caption != NULL. TRUE -> only 
                       // Caption is displayed in the viewer title; FALSE -> append 
                       // the standard " - Viewer" to Caption.

    BOOL CanSwitchToHex,           // TRUE if switching to hex is possible when there are more than 10000 characters per line
        CanSwitchQuietlyToHex,     // TRUE if switching does not need confirmation (while loading a file)
        FindingSoDonotSwitchToHex; // TRUE if switching to hex should be blocked when there are more than 10000 characters per line (undesirable during text searching)

    int HexOffsetLength; // hex mode: number of characters in the offset (in the leftmost column)

    // GDI objects (each thread has its own)
    HBRUSH BkgndBrush;       // solid brush with the window background color
    HBRUSH BkgndBrushSel;    // solid brush with the window background color - selected text
    HBRUSH LineNumberBrush;  // distinct background for the line-number gutter

    CBitmap Bitmap;
    HFONT ViewerFont;
    HFONT StatusFont;
    HFONT MenuFont;
    CMenuPopup* ViewerPopupMenu;
    CMenuBar* ViewerMenuBar;

    HWND HStatusBar;
    HWND HScrollBar;
    HWND VScrollBar;
    HWND HZoomReset;
    HWND HZoomOut;
    HWND HZoomEdit;
    HWND HZoomIn;
    int StatusBarHeight;
    int ZoomPercent;
    __int64 StatusOffset;
    __int64 CachedTotalLines;  // cached total line count for gutter sizing (-1 = not computed)
    // Longest rendered line encountered in this document.  It grows while
    // navigating, avoiding a blocking full-file scan for the scrollbar.
    __int64 CachedMaxLineLen;
    __int64 VisibleFirstDocumentLine;
    __int64 CachedSelectionStart;
    __int64 CachedSelectionEnd;
    __int64 CachedSelectionLineCount;
    __int64 CachedSelectionCharacterCount;
    __int64 CachedVerticalPageSize; // stable V-scrollbar page extent (-1 = not computed)
    // Start offset of every logical line (index 0 = line 1).  Built while
    // scanning for line numbers / first line-up so ZeroLineSize() can step
    // backwards with a binary search instead of FindSeekBefore() (#746).
    TDirectArray<__int64> LogicalLineStarts;
    BOOL LogicalLineIndexComplete;    // TRUE = index covers the whole file
    __int64 LineNumberCacheOffset;    // last resolved offset (-1 = none)
    __int64 LineNumberCacheLine;      // line number at LineNumberCacheOffset
    __int64 LineNumberCacheLineStart; // logical line start for that offset
    BOOL LayoutNeeded; // TRUE = LayoutStatusBar() must run before the next paint

    std::string ReportPluginID;
    std::wstring ReportSourcePath;
    const wchar_t* GetEnumerationPath() const
    {
        return ReportSourcePath.empty() ? FileNameW.c_str() : ReportSourcePath.c_str();
    }
    void DetachReportSource();
    void RequestViewerReport(const std::wstring& path, int index);

    int EnumFileNamesSourceUID;     // UID of our source for enumerating names in the viewer
    int EnumFileNamesLastFileIndex; // index of the currently viewed file

    WPARAM VScrollWParam; // wParam from WM_VSCROLL/SB_THUMB*; -1 if dragging is not in progress
    WPARAM VScrollWParamOld;

    int MouseWheelAccumulator;  // vertical
    int MouseHWheelAccumulator; // horizontal
};

// ****************************************************************************

BOOL InitializeViewer();
void ReleaseViewer();
void ClearViewerHistory(BOOL dataOnly); // clears histories; for dataOnly==FALSE also clears the Find dialog combobox (if any)
void UpdateViewerColors(SALCOLOR* colors);

extern const char* CVIEWERWINDOW_CLASSNAME; // viewer window class
extern const wchar_t* CVIEWERWINDOW_CLASSNAMEW; // Unicode viewer window class

std::wstring ViewerTextToWide(const char* text);
void SetViewerWindowText(HWND hWindow, const char* text);

extern CWindowQueue ViewerWindowQueue; // list of all viewer windows

extern CFindSetDialog GlobalFindDialog; // for initializing a new viewer window
// TRUE only while the Find dialog opens a viewer with its "Containing" text copied
// into GlobalFindDialog; plugin viewers get the search phrase only then
extern BOOL PassFindTextToPluginViewer;

extern BOOL UseCustomViewerFont; // if TRUE, use the ViewerLogFont structure stored in the configuration; otherwise default values
extern LOGFONT ViewerLogFont;
extern HMENU ViewerMenu;
extern HACCEL ViewerTable;
extern int CharWidth, // character width (in points)
    CharHeight;       // character height (in points)

// Vista: the fixedsys font contains characters that do not have the expected width (even though it is a fixed-width font), therefore
// measure individual characters and map those with an incorrect width to a replacement character with the correct width
extern CRITICAL_SECTION ViewerFontMeasureCS; // critical section for measuring the font
extern BOOL ViewerFontMeasured;              // TRUE = the font created from ViewerLogFont was already measured; FALSE = the font must be measured
extern BOOL ViewerFontNeedsMapping;          // TRUE = ViewerFontMapping must be used; FALSE = the font is OK and mapping is unnecessary
extern char ViewerFontMapping[256];          // remapping to characters that have the expected fixed width

extern HANDLE ViewerContinue; // helper event - waiting for the message-loop thread to start

BOOL OpenViewer(const char* name, CViewType mode, int left, int top, int width, int height,
                UINT showCmd, BOOL returnLock, HANDLE* lock, BOOL* lockOwner,
                CSalamanderPluginViewerData* viewerData, int enumFileNamesSourceUID,
                int enumFileNamesLastFileIndex, std::unique_ptr<std::vector<BYTE>> snapshot = {},
                ViewerReadHandle readHandle = {}, const char* reportPluginID = NULL);
