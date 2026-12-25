// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated stubs for CSalamatrixCompatGUI. Do not edit by hand.
#include "salamatrix_compat_precomp.h"

CGUIMenuBarAbstract* WINAPI CSalamatrixCompatGUI::CreateMenuBar(CGUIMenuPopupAbstract* menu, HWND hNotifyWindow)
{
    UNREFERENCED_PARAMETER(menu); UNREFERENCED_PARAMETER(hNotifyWindow);
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGUI::DestroyMenuBar(CGUIMenuBarAbstract* menuBar)
{
    UNREFERENCED_PARAMETER(menuBar);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGUI::CreateGrayscaleAndMaskBitmaps(HBITMAP hSource, COLORREF transparent, HBITMAP& hGrayscale, HBITMAP& hMask)
{
    UNREFERENCED_PARAMETER(hSource); UNREFERENCED_PARAMETER(transparent); UNREFERENCED_PARAMETER(hGrayscale); UNREFERENCED_PARAMETER(hMask);
    return FALSE;
}

CGUIToolBarAbstract* WINAPI CSalamatrixCompatGUI::CreateToolBar(HWND hNotifyWindow)
{
    UNREFERENCED_PARAMETER(hNotifyWindow);
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGUI::DestroyToolBar(CGUIToolBarAbstract* toolBar)
{
    UNREFERENCED_PARAMETER(toolBar);
    return FALSE;
}

void WINAPI CSalamatrixCompatGUI::SetCurrentToolTip(HWND hNotifyWindow, DWORD id)
{
    UNREFERENCED_PARAMETER(hNotifyWindow); UNREFERENCED_PARAMETER(id);
}

void WINAPI CSalamatrixCompatGUI::SuppressToolTipOnCurrentMousePos()
{
}

BOOL WINAPI CSalamatrixCompatGUI::DisableWindowVisualStyles(HWND hWindow)
{
    UNREFERENCED_PARAMETER(hWindow);
    return FALSE;
}

void WINAPI CSalamatrixCompatGUI::PrepareToolTipText(char* buf, BOOL stripHotKey)
{
    UNREFERENCED_PARAMETER(buf); UNREFERENCED_PARAMETER(stripHotKey);
}

void WINAPI CSalamatrixCompatGUI::SetSubjectTruncatedText(HWND subjectWnd, const char* subjectFormatString, const char* fileName, BOOL isDir, BOOL duplicateAmpersands)
{
    UNREFERENCED_PARAMETER(subjectWnd); UNREFERENCED_PARAMETER(subjectFormatString); UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(duplicateAmpersands);
}

void WINAPI CSalamatrixCompatGUI::ArrangeHorizontalLines(HWND hWindow)
{
    UNREFERENCED_PARAMETER(hWindow);
}

int WINAPI CSalamatrixCompatGUI::GetWindowFontHeight(HWND hWindow)
{
    UNREFERENCED_PARAMETER(hWindow);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGUI::CreateToolbarBitmaps(HINSTANCE hInstance, int resID, COLORREF transparent, COLORREF bkColorForAlpha, HBITMAP& hMaskBitmap, HBITMAP& hGrayBitmap, HBITMAP& hColorBitmap, const CSVGIcon* svgIcons, int svgIconsCount)
{
    UNREFERENCED_PARAMETER(hInstance); UNREFERENCED_PARAMETER(resID); UNREFERENCED_PARAMETER(transparent); UNREFERENCED_PARAMETER(bkColorForAlpha); UNREFERENCED_PARAMETER(hMaskBitmap); UNREFERENCED_PARAMETER(hGrayBitmap); UNREFERENCED_PARAMETER(hColorBitmap); UNREFERENCED_PARAMETER(svgIcons); UNREFERENCED_PARAMETER(svgIconsCount);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGUI::CreateToolbarBitmapsForWindow(HWND dpiWindow, HINSTANCE hInstance, int resID, COLORREF transparent, COLORREF bkColorForAlpha, HBITMAP& hMaskBitmap, HBITMAP& hGrayBitmap, HBITMAP& hColorBitmap, const CSVGIcon* svgIcons, int svgIconsCount)
{
    UNREFERENCED_PARAMETER(dpiWindow); UNREFERENCED_PARAMETER(hInstance); UNREFERENCED_PARAMETER(resID); UNREFERENCED_PARAMETER(transparent); UNREFERENCED_PARAMETER(bkColorForAlpha); UNREFERENCED_PARAMETER(hMaskBitmap); UNREFERENCED_PARAMETER(hGrayBitmap); UNREFERENCED_PARAMETER(hColorBitmap); UNREFERENCED_PARAMETER(svgIcons); UNREFERENCED_PARAMETER(svgIconsCount);
    return FALSE;
}

