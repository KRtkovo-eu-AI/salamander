// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Wrap Sally GUI objects for Samandarin plugin sources. | Salamatrix UI and menus call char* control methods that Sally implements as wchar_t. | | Grok 4.7 |

#include "salamatrix_compat_precomp.h"

#define NANOSVG_IMPLEMENTATION
#include "../../common/dep/nanosvg/nanosvg.h"
#define NANOSVGRAST_IMPLEMENTATION
#include "../../common/dep/nanosvg/nanosvgrast.h"

#include <stdio.h>
#include <vector>

namespace
{
class CompatStaticText : public CGUIStaticTextAbstract
{
public:
    explicit CompatStaticText(void* obj) : Obj(obj) {}
    void* Obj;
    virtual BOOL WINAPI SetText(const char* text) { return SalamatrixSallyStaticTextSetText(Obj, text); }
    virtual const char* WINAPI GetText() { return SalamatrixSallyStaticTextGetText(Obj); }
    virtual void WINAPI SetPathSeparator(char separator) { SalamatrixSallyStaticTextSetPathSeparator(Obj, separator); }
    virtual BOOL WINAPI SetToolTipText(const char* text) { return SalamatrixSallyStaticTextSetToolTipText(Obj, text); }
    virtual void WINAPI SetToolTip(HWND hNotifyWindow, DWORD id) { SalamatrixSallyStaticTextSetToolTip(Obj, hNotifyWindow, id); }
};

class CompatHyperLink : public CGUIHyperLinkAbstract
{
public:
    explicit CompatHyperLink(void* obj) : Obj(obj) {}
    void* Obj;
    virtual BOOL WINAPI SetText(const char* text) { return SalamatrixSallyHyperLinkSetText(Obj, text); }
    virtual const char* WINAPI GetText() { return SalamatrixSallyHyperLinkGetText(Obj); }
    virtual void WINAPI SetActionOpen(const char* file) { SalamatrixSallyHyperLinkSetActionOpen(Obj, file); }
    virtual void WINAPI SetActionPostCommand(WORD command) { SalamatrixSallyHyperLinkSetActionPostCommand(Obj, command); }
    virtual BOOL WINAPI SetActionShowHint(const char* text) { return SalamatrixSallyHyperLinkSetActionShowHint(Obj, text); }
    virtual BOOL WINAPI SetToolTipText(const char* text) { return SalamatrixSallyHyperLinkSetToolTipText(Obj, text); }
    virtual void WINAPI SetToolTip(HWND hNotifyWindow, DWORD id) { SalamatrixSallyHyperLinkSetToolTip(Obj, hNotifyWindow, id); }
};

class CompatProgressBar : public CGUIProgressBarAbstract
{
public:
    explicit CompatProgressBar(void* obj) : Obj(obj) {}
    void* Obj;
    virtual void WINAPI SetProgress(DWORD progress, const char* text) { SalamatrixSallyProgressSetProgress(Obj, progress, text); }
    virtual void WINAPI SetSelfMoveTime(DWORD time) { SalamatrixSallyProgressSetSelfMoveTime(Obj, time); }
    virtual void WINAPI SetSelfMoveSpeed(DWORD moveTime) { SalamatrixSallyProgressSetSelfMoveSpeed(Obj, moveTime); }
    virtual void WINAPI Stop() { SalamatrixSallyProgressStop(Obj); }
    virtual void WINAPI SetProgress2(const CQuadWord& progressCurrent, const CQuadWord& progressTotal, const char* text)
    {
        SalamatrixSallyProgressSetProgress2(Obj, progressCurrent.Value, progressTotal.Value, text);
    }
};

class CompatButton : public CGUIButtonAbstract
{
public:
    explicit CompatButton(void* obj) : Obj(obj) {}
    void* Obj;
    virtual BOOL WINAPI SetToolTipText(const char* text) { return SalamatrixSallyButtonSetToolTipText(Obj, text); }
    virtual void WINAPI SetToolTip(HWND hNotifyWindow, DWORD id) { SalamatrixSallyButtonSetToolTip(Obj, hNotifyWindow, id); }
};

class CompatColorArrow : public CGUIColorArrowButtonAbstract
{
public:
    explicit CompatColorArrow(void* obj) : Obj(obj) {}
    void* Obj;
    virtual void WINAPI SetColor(COLORREF textColor, COLORREF bkgndColor) { SalamatrixSallyColorArrowSetColor(Obj, textColor, bkgndColor); }
    virtual void WINAPI SetTextColor(COLORREF textColor) { SalamatrixSallyColorArrowSetTextColor(Obj, textColor); }
    virtual void WINAPI SetBkgndColor(COLORREF bkgndColor) { SalamatrixSallyColorArrowSetBkgndColor(Obj, bkgndColor); }
    virtual COLORREF WINAPI GetTextColor() { return SalamatrixSallyColorArrowGetTextColor(Obj); }
    virtual COLORREF WINAPI GetBkgndColor() { return SalamatrixSallyColorArrowGetBkgndColor(Obj); }
};

class CompatToolbarHeader : public CGUIToolbarHeaderAbstract
{
public:
    explicit CompatToolbarHeader(void* obj) : Obj(obj) {}
    void* Obj;
    virtual void WINAPI EnableToolbar(DWORD enableMask) { SalamatrixSallyToolbarHeaderEnable(Obj, enableMask); }
    virtual void WINAPI CheckToolbar(DWORD checkMask) { SalamatrixSallyToolbarHeaderCheck(Obj, checkMask); }
    virtual void WINAPI SetNotifyWindow(HWND hWnd) { SalamatrixSallyToolbarHeaderSetNotifyWindow(Obj, hWnd); }
};

class CompatIconList : public CGUIIconListAbstract
{
public:
    CompatIconList() : Obj(SalamatrixSallyCreateIconList()) {}
    void* Obj;
    void* SallyObject() const { return Obj; }
    virtual BOOL WINAPI Create(int imageWidth, int imageHeight, int imageCount)
    {
        return SalamatrixSallyIconListCreate(Obj, imageWidth, imageHeight, imageCount);
    }
    virtual BOOL WINAPI CreateFromImageList(HIMAGELIST, int) { return FALSE; }
    virtual BOOL WINAPI CreateFromPNG(HINSTANCE, LPCTSTR, int) { return FALSE; }
    virtual BOOL WINAPI ReplaceIcon(int index, HICON hIcon) { return SalamatrixSallyIconListReplaceIcon(Obj, index, hIcon); }
    virtual HICON WINAPI GetIcon(int index) { return SalamatrixSallyIconListGetIcon(Obj, index); }
    virtual BOOL WINAPI CreateFromRawPNG(const void*, DWORD, int) { return FALSE; }
    virtual BOOL WINAPI CreateAsCopy(const CGUIIconListAbstract* iconList, BOOL grayscale)
    {
        const CompatIconList* source = static_cast<const CompatIconList*>(iconList);
        return source != NULL ? SalamatrixSallyIconListCreateAsCopy(Obj, source->SallyObject(), grayscale) : FALSE;
    }
    virtual HIMAGELIST WINAPI GetImageList() { return SalamatrixSallyIconListGetImageList(Obj); }
};

class CompatMenuPopup : public CGUIMenuPopupAbstract
{
public:
    CompatMenuPopup() : Obj(SalamatrixSallyCreateMenuPopup()) {}
    void* Obj;
    virtual BOOL WINAPI LoadFromTemplate(HINSTANCE, const MENU_TEMPLATE_ITEM*, DWORD*, HIMAGELIST, HIMAGELIST) { return FALSE; }
    virtual void WINAPI SetSelectedItemIndex(int) {}
    virtual int WINAPI GetSelectedItemIndex() { return -1; }
    virtual void WINAPI SetTemplateMenu(HMENU) {}
    virtual HMENU WINAPI GetTemplateMenu() { return NULL; }
    virtual CGUIMenuPopupAbstract* WINAPI GetSubMenu(DWORD, BOOL) { return NULL; }
    virtual BOOL WINAPI InsertItem(DWORD position, BOOL byPosition, const MENU_ITEM_INFO* mii)
    {
        if (mii == NULL)
            return FALSE;
        SalamatrixBridgeMenuItem item;
        memset(&item, 0, sizeof(item));
        item.Mask = mii->Mask;
        item.Type = mii->Type;
        item.State = mii->State;
        item.ID = mii->ID;
        item.SubMenu = mii->SubMenu;
        item.HBmpChecked = mii->HBmpChecked;
        item.HBmpUnchecked = mii->HBmpUnchecked;
        item.HBmpItem = mii->HBmpItem;
        item.StringUtf8 = mii->String;
        item.StringLen = mii->StringLen;
        item.ImageIndex = mii->ImageIndex;
        item.HIcon = mii->HIcon;
        item.HOverlay = mii->HOverlay;
        item.CustomData = mii->CustomData;
        item.SkillLevel = mii->SkillLevel;
        item.Enabler = mii->Enabler;
        item.Flags = mii->Flags;
        if (mii->SubMenu != NULL)
            item.SubMenu = static_cast<CompatMenuPopup*>(mii->SubMenu)->Obj;
        return SalamatrixSallyMenuInsertItem(Obj, position, byPosition, &item);
    }
    virtual BOOL WINAPI SetItemInfo(DWORD, BOOL, const MENU_ITEM_INFO*) { return FALSE; }
    virtual BOOL WINAPI GetItemInfo(DWORD, BOOL, MENU_ITEM_INFO*) { return FALSE; }
    virtual BOOL WINAPI SetStyle(DWORD) { return FALSE; }
    virtual BOOL WINAPI CheckItem(DWORD, BOOL, BOOL) { return FALSE; }
    virtual BOOL WINAPI CheckRadioItem(DWORD, DWORD, DWORD, BOOL) { return FALSE; }
    virtual BOOL WINAPI SetDefaultItem(DWORD, BOOL) { return FALSE; }
    virtual BOOL WINAPI EnableItem(DWORD, BOOL, BOOL) { return FALSE; }
    virtual int WINAPI GetItemCount() { return 0; }
    virtual void WINAPI RemoveAllItems() {}
    virtual BOOL WINAPI RemoveItemsRange(int, int) { return FALSE; }
    virtual BOOL WINAPI BeginModifyMode() { return FALSE; }
    virtual BOOL WINAPI EndModifyMode() { return FALSE; }
    virtual void WINAPI SetSkillLevel(DWORD) {}
    virtual int WINAPI FindItemPosition(DWORD) { return -1; }
    virtual BOOL WINAPI FillMenuHandle(HMENU) { return FALSE; }
    virtual BOOL WINAPI GetStatesFromHWindowsMenu(HMENU) { return FALSE; }
    virtual void WINAPI SetImageList(HIMAGELIST hImageList, BOOL) { SalamatrixSallyMenuSetImageList(Obj, hImageList, FALSE); }
    virtual void WINAPI SetHotImageList(HIMAGELIST hHotImageList, BOOL) { SalamatrixSallyMenuSetImageList(Obj, hHotImageList, TRUE); }
    virtual DWORD WINAPI Track(DWORD trackFlags, int x, int y, HWND hwnd, const RECT*)
    {
        return SalamatrixSallyMenuTrack(Obj, trackFlags, x, y, hwnd);
    }
    virtual BOOL WINAPI GetItemRect(int, RECT*) { return FALSE; }
    virtual void WINAPI UpdateItemsState() {}
    virtual void WINAPI SetMinWidth(int) {}
    virtual void WINAPI SetPopupID(DWORD id) { SalamatrixSallyMenuSetPopupID(Obj, id); }
    virtual DWORD WINAPI GetPopupID() { return 0; }
    virtual void WINAPI AssignHotKeys() {}
};

HICON IconFromBitmap(HBITMAP color, HBITMAP mask)
{
    ICONINFO info;
    memset(&info, 0, sizeof(info));
    info.fIcon = TRUE;
    info.hbmColor = color;
    info.hbmMask = mask;
    return CreateIconIndirect(&info);
}
} // namespace

CGUIProgressBarAbstract* WINAPI CSalamatrixCompatGUI::AttachProgressBar(HWND hParent, int ctrlID)
{
    void* obj = SalamatrixSallyAttachProgressBar(hParent, ctrlID);
    return obj != NULL ? new CompatProgressBar(obj) : NULL;
}
CGUIStaticTextAbstract* WINAPI CSalamatrixCompatGUI::AttachStaticText(HWND hParent, int ctrlID, DWORD flags)
{
    void* obj = SalamatrixSallyAttachStaticText(hParent, ctrlID, flags);
    return obj != NULL ? new CompatStaticText(obj) : NULL;
}
CGUIHyperLinkAbstract* WINAPI CSalamatrixCompatGUI::AttachHyperLink(HWND hParent, int ctrlID, DWORD flags)
{
    void* obj = SalamatrixSallyAttachHyperLink(hParent, ctrlID, flags);
    return obj != NULL ? new CompatHyperLink(obj) : NULL;
}
CGUIButtonAbstract* WINAPI CSalamatrixCompatGUI::AttachButton(HWND hParent, int ctrlID, DWORD flags)
{
    void* obj = SalamatrixSallyAttachButton(hParent, ctrlID, flags);
    return obj != NULL ? new CompatButton(obj) : NULL;
}
CGUIColorArrowButtonAbstract* WINAPI CSalamatrixCompatGUI::AttachColorArrowButton(HWND hParent, int ctrlID, BOOL showArrow)
{
    void* obj = SalamatrixSallyAttachColorArrowButton(hParent, ctrlID, showArrow);
    return obj != NULL ? new CompatColorArrow(obj) : NULL;
}
BOOL WINAPI CSalamatrixCompatGUI::ChangeToArrowButton(HWND hParent, int ctrlID)
{
    return SalamatrixSallyChangeToArrowButton(hParent, ctrlID);
}
CGUIMenuPopupAbstract* WINAPI CSalamatrixCompatGUI::CreateMenuPopup()
{
    CompatMenuPopup* popup = new CompatMenuPopup();
    if (popup->Obj == NULL)
    {
        delete popup;
        return NULL;
    }
    return popup;
}
BOOL WINAPI CSalamatrixCompatGUI::DestroyMenuPopup(CGUIMenuPopupAbstract* popup)
{
    CompatMenuPopup* local = static_cast<CompatMenuPopup*>(popup);
    if (local == NULL)
        return FALSE;
    BOOL ok = SalamatrixSallyDestroyMenuPopup(local->Obj);
    delete local;
    return ok;
}
CGUIIconListAbstract* WINAPI CSalamatrixCompatGUI::CreateIconList()
{
    CompatIconList* list = new CompatIconList();
    if (list->Obj == NULL)
    {
        delete list;
        return NULL;
    }
    return list;
}
BOOL WINAPI CSalamatrixCompatGUI::DestroyIconList(CGUIIconListAbstract* iconList)
{
    CompatIconList* local = static_cast<CompatIconList*>(iconList);
    if (local == NULL)
        return FALSE;
    BOOL ok = SalamatrixSallyDestroyIconList(local->Obj);
    delete local;
    return ok;
}
CGUIToolbarHeaderAbstract* WINAPI CSalamatrixCompatGUI::AttachToolbarHeader(HWND hParent, int ctrlID, HWND hAlignWindow, DWORD buttonMask)
{
    void* obj = SalamatrixSallyAttachToolbarHeader(hParent, ctrlID, hAlignWindow, buttonMask);
    return obj != NULL ? new CompatToolbarHeader(obj) : NULL;
}

void* SalamatrixCompatUnwrapIconList(void* compatIconList)
{
    CompatIconList* local = static_cast<CompatIconList*>(compatIconList);
    return local != NULL ? local->SallyObject() : NULL;
}

HICON WINAPI CSalamatrixCompatGUI::CreateSVGIcon(const char* svgName, int iconSize)
{
    if (svgName == NULL || iconSize <= 0)
        return NULL;
    wchar_t wide[SALAMATRIX_HOST_PATH_CHARS];
    SalamatrixUtf8ToWide(svgName, wide, SALAMATRIX_HOST_PATH_CHARS);
    HANDLE file = CreateFileW(wide, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return NULL;
    DWORD size = GetFileSize(file, NULL);
    std::vector<char> data(size + 1, 0);
    DWORD read = 0;
    ReadFile(file, &data[0], size, &read, NULL);
    CloseHandle(file);
    NSVGimage* image = nsvgParse(&data[0], "px", 96.0f);
    if (image == NULL)
        return NULL;
    NSVGrasterizer* rast = nsvgCreateRasterizer();
    if (rast == NULL)
    {
        nsvgDelete(image);
        return NULL;
    }
    std::vector<unsigned char> pixels(static_cast<size_t>(iconSize * iconSize * 4), 0);
    float scale = image->width > 0 ? static_cast<float>(iconSize) / image->width : 1.0f;
    nsvgRasterize(rast, image, 0, 0, scale, &pixels[0], iconSize, iconSize, iconSize * 4);
    nsvgDeleteRasterizer(rast);
    nsvgDelete(image);

    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = iconSize;
    bmi.bmiHeader.biHeight = -iconSize;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    void* bits = NULL;
    HBITMAP color = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, &bits, NULL, 0);
    HBITMAP mask = CreateBitmap(iconSize, iconSize, 1, 1, NULL);
    if (color == NULL || bits == NULL)
    {
        if (color) DeleteObject(color);
        if (mask) DeleteObject(mask);
        return NULL;
    }
    memcpy(bits, &pixels[0], pixels.size());
    HICON icon = IconFromBitmap(color, mask);
    DeleteObject(color);
    DeleteObject(mask);
    return icon;
}
