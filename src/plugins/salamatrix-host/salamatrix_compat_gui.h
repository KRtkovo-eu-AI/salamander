// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated declaration for CSalamatrixCompatGUI. Do not edit by hand.
#pragma once

class CSalamatrixCompatGUI : public CSalamanderGUIAbstract
{
public:
    virtual CGUIProgressBarAbstract* WINAPI AttachProgressBar(HWND hParent, int ctrlID);
    virtual CGUIStaticTextAbstract* WINAPI AttachStaticText(HWND hParent, int ctrlID, DWORD flags);
    virtual CGUIHyperLinkAbstract* WINAPI AttachHyperLink(HWND hParent, int ctrlID, DWORD flags);
    virtual CGUIButtonAbstract* WINAPI AttachButton(HWND hParent, int ctrlID, DWORD flags);
    virtual CGUIColorArrowButtonAbstract* WINAPI AttachColorArrowButton(HWND hParent, int ctrlID, BOOL showArrow);
    virtual BOOL WINAPI ChangeToArrowButton(HWND hParent, int ctrlID);
    virtual CGUIMenuPopupAbstract* WINAPI CreateMenuPopup();
    virtual BOOL WINAPI DestroyMenuPopup(CGUIMenuPopupAbstract* popup);
    virtual CGUIMenuBarAbstract* WINAPI CreateMenuBar(CGUIMenuPopupAbstract* menu, HWND hNotifyWindow);
    virtual BOOL WINAPI DestroyMenuBar(CGUIMenuBarAbstract* menuBar);
    virtual BOOL WINAPI CreateGrayscaleAndMaskBitmaps(HBITMAP hSource, COLORREF transparent, HBITMAP& hGrayscale, HBITMAP& hMask);
    virtual CGUIToolBarAbstract* WINAPI CreateToolBar(HWND hNotifyWindow);
    virtual BOOL WINAPI DestroyToolBar(CGUIToolBarAbstract* toolBar);
    virtual void WINAPI SetCurrentToolTip(HWND hNotifyWindow, DWORD id);
    virtual void WINAPI SuppressToolTipOnCurrentMousePos();
    virtual BOOL WINAPI DisableWindowVisualStyles(HWND hWindow);
    virtual CGUIIconListAbstract* WINAPI CreateIconList();
    virtual BOOL WINAPI DestroyIconList(CGUIIconListAbstract* iconList);
    virtual void WINAPI PrepareToolTipText(char* buf, BOOL stripHotKey);
    virtual void WINAPI SetSubjectTruncatedText(HWND subjectWnd, const char* subjectFormatString, const char* fileName, BOOL isDir, BOOL duplicateAmpersands);
    virtual CGUIToolbarHeaderAbstract* WINAPI AttachToolbarHeader(HWND hParent, int ctrlID, HWND hAlignWindow, DWORD buttonMask);
    virtual void WINAPI ArrangeHorizontalLines(HWND hWindow);
    virtual int WINAPI GetWindowFontHeight(HWND hWindow);
    virtual BOOL WINAPI CreateToolbarBitmaps(HINSTANCE hInstance, int resID, COLORREF transparent, COLORREF bkColorForAlpha, HBITMAP& hMaskBitmap, HBITMAP& hGrayBitmap, HBITMAP& hColorBitmap, const CSVGIcon* svgIcons, int svgIconsCount);
    virtual HICON WINAPI CreateSVGIcon(const char* svgName, int iconSize);
    virtual BOOL WINAPI CreateToolbarBitmapsForWindow(HWND dpiWindow, HINSTANCE hInstance, int resID, COLORREF transparent, COLORREF bkColorForAlpha, HBITMAP& hMaskBitmap, HBITMAP& hGrayBitmap, HBITMAP& hColorBitmap, const CSVGIcon* svgIcons, int svgIconsCount);
};
