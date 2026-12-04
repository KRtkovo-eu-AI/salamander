// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-04 | Measure and draw DiskMap paths in UTF-16. | Preserve Unicode labels and map visible text to the original directories. | | GPT-6 |

#pragma once

#include <vector>

#include "GUI.CChildWindow.h"
#include "Utils.CZString.h"
#include "Utils.CStringFormatter.h"
#include "Utils.CZColors.h"
#include "GUI.ViewConnectorBase.h"

const TCHAR szDirectoryLineClass[] = TEXT("Zar.DM.DirLine.WC");

#define MAX_LONGSIZELEN 64
#define MAX_SHORTSIZELEN 32
#define NODEID_SIZE -3
#define NODEID_NOXY -2
#define NODEID_NONE -1
#define NODEID_ROOT 0

struct TDIRNODE
{
    size_t pathEnd;
    size_t textEnd;
    int xRight = 0;
};

class CDirectoryLine : public CChildWindow
{
protected:
    HFONT _hfont;

    HICON _hicon;
    INT_PTR _id; //icon ID

    CStringFormatter* _sFormatter;

    BOOL _trackingMouse;
    BOOL _isActive;

    // Data
    std::basic_string<TCHAR> _path;
    size_t _rootLen;
    INT64 _disksize;

    // Cached values - size
    BOOL _sizeCached;
    std::wstring _widePath;
    std::wstring _displayPath;
    int _rootX;
    int _ellipsisLeft;
    int _ellipsisRight;

    int _sizeX;
    CZStringBuffer* _sizestr;      //selected string
    CZStringBuffer* _sizestrlong;  //long version "1 234 567 bytes (1,23MB)"
    CZStringBuffer* _sizestrshort; //short version "1,23MB"

    std::vector<TDIRNODE> _nodes;
    int _mouseNode;

    // Cached values - colors: active/inactive
    COLORREF _backColor;
    COLORREF _rootColor;
    COLORREF _textColor;
    COLORREF _rootColorHot;
    COLORREF _textColorHot;

    // Cached values - system
    int _textTop;
    int _iconTop;
    int _dotsWidth;
    int _cxSmIcon;
    int _cySmIcon;

    // Shared objects
    CLogger* _logger;
    CFileInfoTooltip* _tooltip;
    CShellMenu* _shellmenu;

    CViewConnectorBase* _connector;

    HWND DoCreate(int left, int top, int width, int height)
    {
        return MyCreateWindow(
            0,
            szDirectoryLineClass,
            TEXT("Directory Line"),
            WS_CHILD | WS_VISIBLE,
            left, top,     //X, Y
            width, height, // WIDTH, HEIGHT
            NULL);
    }
    void UpdateValues()
    {
        if (this->_disksize >= 0)
        {
            this->_sFormatter->FormatHumanFileSize(this->_sizestrlong, this->_disksize);
            this->_sFormatter->FormatShortFileSize(this->_sizestrshort, this->_disksize);
        }

        this->_widePath = DiskMapNameToWide(this->_path.substr(0, this->_rootLen).c_str());
        this->_nodes.clear();
        this->_nodes.push_back({this->_rootLen, this->_widePath.size()});
        size_t end = this->_rootLen;
        while (end < this->_path.size())
        {
            const size_t previousEnd = end;
            const size_t start = end + (this->_path[end] == TEXT('\\'));
            end = this->_path.find(TEXT('\\'), start);
            if (end == std::basic_string<TCHAR>::npos)
                end = this->_path.size();
            this->_widePath += DiskMapNameToWide(this->_path.substr(previousEnd, end - previousEnd).c_str());
            this->_nodes.push_back({end, this->_widePath.size()});
        }

        this->_mouseNode = NODEID_NONE;
        this->_sizeCached = FALSE;
        this->Repaint();
    }

    int SearchNode(int x) const
    {
        if (x >= this->_ellipsisLeft && x < this->_ellipsisRight)
            return NODEID_NONE;
        for (size_t i = 0; i < this->_nodes.size(); i++)
        {
            if (x < this->_nodes[i].xRight)
                return (int)i;
        }
        return NODEID_NONE;
    }

    void GetPathRect(RECT* rect)
    {
        //WARNING! Needs to stay in sync with DoPaint()
        //TODO: use this in DoPaint() as well
        GetClientRect(this->_hWnd, rect);
        rect->left += this->_cxSmIcon + 7 + /* margin */ 1 + /* inner border */ 1 + /* padding */ 1;
        rect->right -= /* margin */ 1 + /* inner border */ 1 + /* padding */ 1;

        rect->top += /* outer border */ 1 + /* margin */ 2 + /* inner border */ 1;
        rect->bottom -= /* outer border */ 1 + /* margin */ 2 + /* inner border */ 1;
    }
    BOOL IsInPathRect(int x, int y)
    {
        RECT rct;
        GetPathRect(&rct);
        return ((rct.top <= y && rct.bottom > y) && (rct.left - 1 <= x && rct.right + 1 > x));
    }
    int GetMouseNodeID(int x, int y)
    {
        if (!IsInPathRect(x, y))
            return NODEID_NOXY;

        if (!this->_sizeCached)
        {
            HDC hdc = GetDC(this->_hWnd);
            if (hdc == NULL)
                return NODEID_NONE;
            HFONT oldFont = SelectFont(hdc, this->_hfont);
            this->UpdateSizeCache(hdc);
            SelectFont(hdc, oldFont);
            ReleaseDC(this->_hWnd, hdc);
        }

        if (this->_sizeX >= 0 && x >= this->_sizeX)
            return NODEID_SIZE;

        RECT rct;
        GetPathRect(&rct);
        return x >= rct.left ? SearchNode(x) : NODEID_NONE;
    }

    void PrecalcTextSize(HDC hdc)
    {
        RECT rct;
        GetPathRect(&rct);

        int width = max(0, rct.right - rct.left);
        this->_sizeX = -1;
        this->_rootX = -1;
        this->_ellipsisLeft = 0;
        this->_ellipsisRight = 0;

        if (this->_disksize >= 0)
        {
            SIZE sz = {};
            GetTextExtentPoint32(hdc, this->_sizestrlong->GetString(), (int)this->_sizestrlong->GetLength(), &sz);
            const int sizeWidth = sz.cx + 2;
            if (sizeWidth < width)
            {
                width -= sizeWidth;
                this->_sizeX = rct.right - sizeWidth;
            }
        }

        const std::wstring& path = this->_widePath;
        std::vector<int> advance(path.size() + 1);
        SIZE fullSize = {};
        GetTextExtentExPointW(hdc, path.c_str(), (int)path.size(), 0, NULL, advance.data() + 1, &fullSize);
        this->_displayPath = path;

        const bool shortened = fullSize.cx > width;
        size_t prefixEnd = 0;
        size_t suffixStart = 0;
        if (shortened)
        {
            prefixEnd = path.find(L'\\');
            if (prefixEnd == std::wstring::npos || advance[prefixEnd] + this->_dotsWidth >= width)
                prefixEnd = 0;

            // Skip whole components. If the leaf alone is too wide, keep it
            // intact in the display string and let GDI clip it at the edge.
            suffixStart = path.find_last_of(L'\\');
            if (suffixStart == std::wstring::npos)
                suffixStart = 0;
            const int suffixWidth = width - advance[prefixEnd] - this->_dotsWidth;
            for (size_t separator = path.find(L'\\', prefixEnd + 1);
                 separator != std::wstring::npos;
                 separator = path.find(L'\\', separator + 1))
            {
                if (fullSize.cx - advance[separator] <= suffixWidth)
                {
                    suffixStart = separator;
                    break;
                }
            }

            this->_displayPath.assign(path, 0, prefixEnd);
            this->_displayPath += L"...";
            this->_displayPath.append(path, suffixStart, std::wstring::npos);
            advance.resize(this->_displayPath.size() + 1);
            SIZE displaySize = {};
            GetTextExtentExPointW(hdc, this->_displayPath.c_str(), (int)this->_displayPath.size(),
                                  0, NULL, advance.data() + 1, &displaySize);
            this->_ellipsisLeft = rct.left + advance[prefixEnd];
            this->_ellipsisRight = rct.left + min(width, advance[prefixEnd + 3]);
        }

        for (TDIRNODE& node : this->_nodes)
        {
            size_t end = node.textEnd;
            if (shortened)
                end = end > suffixStart ? prefixEnd + 3 + end - suffixStart : min(end, prefixEnd);
            node.xRight = rct.left + min(width, advance[end]);
        }
        if (this->_nodes.size() > 1)
            this->_rootX = this->_nodes.front().xRight;
    }

    void UpdateSizeCache(HDC hdc)
    {
        if (this->_sizeCached)
            return;
        PrecalcTextSize(hdc);
        this->_sizeCached = TRUE;
    }

    void OnSize(WPARAM state, int cx, int cy)
    {
        this->_sizeCached = FALSE;
    }

    void CalcColors(BOOL isActive)
    {
        if (this->_isActive)
        {
            this->_backColor = GetSysColor(COLOR_ACTIVECAPTION);
            //this->_rootColor = RGB(0,0,128);
            this->_textColor = GetSysColor(COLOR_CAPTIONTEXT);
            this->_rootColorHot = RGB(192, 96, 96); //RGB(128,0,0);
            this->_textColorHot = RGB(255, 128, 128);
        }
        else
        {
            this->_backColor = GetSysColor(COLOR_INACTIVECAPTION);
            //this->_rootColor = RGB(0,0,128);
            this->_textColor = GetSysColor(COLOR_INACTIVECAPTIONTEXT);
            this->_rootColorHot = RGB(0, 0, 0);
            this->_textColorHot = RGB(128, 128, 128);
        }

        COLORREF ch = GetSysColor(COLOR_HIGHLIGHT);
        this->_rootColor = CZColors::Grey(CZColors::Mix34(this->_textColor, this->_backColor));

        this->_textColorHot = CZColors::Mix(this->_textColor, ch);
        //this->_textColorHot = ch;
        this->_rootColorHot = CZColors::Mix(this->_rootColor, ch);

        if (!this->_isActive)
        {
            this->_textColorHot = CZColors::Grey(this->_textColorHot);
            this->_rootColorHot = CZColors::Grey(this->_rootColorHot);
        }
        //this->_rootColorHot = CZColors::Mix(this->_textColorHot, this->_backColor);
        //this->_rootColor = CZColors::Grey(this->_textColor);
    }

    void DoPaint(PAINTSTRUCT* pps)
    {
        RECT rct;
        HDC hdc = pps->hdc;
        GetClientRect(this->_hWnd, &rct);

        //edge painting
        DrawEdge(hdc, &rct, BDR_RAISEDINNER, BF_BOTTOM | BF_TOP);

        //background painting
        RECT trct;
        SetBkColor(hdc, GetSysColor(COLOR_BTNFACE));

        //top part
        trct.top = rct.top + 1;
        trct.bottom = rct.top + 1 + 2;
        trct.left = rct.left;
        trct.right = rct.right;
        ExtTextOut(hdc, 0, 0, ETO_OPAQUE, &trct, NULL, 0, NULL);

        // left section (behind the icon) - TODO: draw in segments to remove all flicker
        trct.top = rct.top + 3;
        trct.bottom = rct.bottom - 3;
        trct.right = rct.left + this->_cxSmIcon + 7 + 1;
        ExtTextOut(hdc, 0, 0, ETO_OPAQUE, &trct, NULL, 0, NULL);

        //right part
        trct.left = rct.right - 1;
        trct.right = rct.right;
        ExtTextOut(hdc, 0, 0, ETO_OPAQUE, &trct, NULL, 0, NULL);

        //bottom part
        trct.top = rct.bottom - 3;
        trct.bottom = rct.bottom - 1;
        trct.left = rct.left;
        trct.right = rct.right;
        ExtTextOut(hdc, 0, 0, ETO_OPAQUE, &trct, NULL, 0, NULL);

        if (this->_hicon)
            DrawIconEx(hdc, rct.left + 1 + 3, rct.top + 1 + 3 + this->_iconTop, this->_hicon, 0, 0, 0, GetSysColorBrush(COLOR_BTNFACE), DI_NORMAL);

        /*RECT xrc;
		xrc.left = rct.left;
		xrc.top = rct.top - 2;
		xrc.bottom = xrc.top + this->_cySmIcon + 4 + 2;
		xrc.right = xrc.left + this->_cxSmIcon + 4 + 2;
		DrawEdge(hdc, &xrc, BDR_RAISEDINNER, BF_RECT);*/

        rct.left += this->_cxSmIcon + 7 + 1;
        rct.top += 3;
        rct.right -= 1;
        rct.bottom -= 3;

        DrawEdge(hdc, &rct, BDR_SUNKENOUTER, BF_ADJUST | BF_RECT);

        SetBkColor(hdc, this->_backColor);

        HFONT hfold = SelectFont(hdc, this->_hfont);

        UpdateSizeCache(hdc);

        int texttop = this->_textTop;

        if (this->_sizeX >= 0)
        {
            RECT xrc = rct;
            xrc.left = this->_sizeX;
            //size string - textColor/hotTextColor
            if (this->_mouseNode != NODEID_SIZE)
            {
                SetTextColor(hdc, this->_textColor);
            }
            else
            {
                SetTextColor(hdc, this->_textColorHot);
            }
            ExtTextOut(hdc, xrc.left + 2, rct.top + texttop, ETO_OPAQUE | ETO_CLIPPED, &xrc, this->_sizestr->GetString(), (UINT)this->_sizestr->GetLength(), NULL);
            rct.right = this->_sizeX;
        }

        //root string color:
        if ((this->_mouseNode >= NODEID_ROOT) && (this->_mouseNode < (int)this->_nodes.size()))
        {
            SetTextColor(hdc, this->_rootColorHot);
        }
        else
        {
            SetTextColor(hdc, this->_rootColor);
        }

        if (this->_rootX >= 0)
        {
            //root string + path
            trct = rct;
            if (this->_rootX > 0)
            {
                //root string
                trct.right = this->_rootX;
                ExtTextOutW(hdc, rct.left + 1, rct.top + texttop, ETO_OPAQUE | ETO_CLIPPED, &trct, this->_displayPath.c_str(), (UINT)this->_displayPath.size(), NULL);
                trct.right = rct.right;
            }
            trct.left = this->_rootX;
            BOOL isLastNodeHighlighted = (this->_mouseNode == (int)this->_nodes.size() - 1);

            //path string
            if ((this->_mouseNode > NODEID_ROOT) && (this->_mouseNode < (int)this->_nodes.size()))
            {
                //highlighted part
                SetTextColor(hdc, this->_textColorHot);

                if (!isLastNodeHighlighted)
                {
                    int oR = trct.right;
                    int nr = this->_nodes[this->_mouseNode].xRight;
                    trct.right = nr;
                    ExtTextOutW(hdc, rct.left + 1, rct.top + texttop, ETO_OPAQUE | ETO_CLIPPED, &trct, this->_displayPath.c_str(), (UINT)this->_displayPath.size(), NULL);
                    trct.left = nr;
                    trct.right = oR;
                }
                else
                {
                    //whole string highlighted
                    ExtTextOutW(hdc, rct.left + 1, rct.top + texttop, ETO_OPAQUE | ETO_CLIPPED, &trct, this->_displayPath.c_str(), (UINT)this->_displayPath.size(), NULL);
                }
            }
            if (!isLastNodeHighlighted)
            {
                //normal - remaining part
                SetTextColor(hdc, this->_textColor);
                ExtTextOutW(hdc, rct.left + 1, rct.top + texttop, ETO_OPAQUE | ETO_CLIPPED, &trct, this->_displayPath.c_str(), (UINT)this->_displayPath.size(), NULL);
            }
        }
        else
        {
            //root string only
            ExtTextOutW(hdc, rct.left + 1, rct.top + texttop, ETO_OPAQUE | ETO_CLIPPED, &rct, this->_displayPath.c_str(), (UINT)this->_displayPath.size(), NULL);
        }

        SelectFont(hdc, hfold);
    }

    void OnLButtonDown(int x, int y)
    {
        const int node = this->GetMouseNodeID(x, y);
        if (node >= NODEID_ROOT)
        {
            const int goToLevel = (int)this->_nodes.size() - node - 1;
            if (goToLevel > 0)
                this->_connector->DM_ZoomOut(goToLevel);
        }
    }

    void OnContextMenu(HWND hwndContext, int xPos, int yPos)
    {
        if (this->_mouseNode >= NODEID_ROOT && this->_mouseNode < (int)this->_nodes.size())
        {
            auto directory = this->_path.substr(0, this->_nodes[this->_mouseNode].pathEnd);
            if (!directory.empty())
            {
                int icmd = 0;
                int gotolevel = (int)this->_nodes.size() - this->_mouseNode - 1;
#ifdef SALAMANDER
                if (this->_connector->GetSalamander() != NULL)
                {
                    icmd = this->_shellmenu->ShowDirMenu(directory.data(), xPos, yPos, this->_connector->GetSalamander()->CanOpenFolder(), gotolevel > 0);
                }
                else
                {
                    icmd = this->_shellmenu->ShowDirMenu(directory.data(), xPos, yPos, FALSE, gotolevel > 0);
                }
#else
                icmd = this->_shellmenu->ShowDirMenu(directory.data(), xPos, yPos, gotolevel > 0);
#endif
                if (icmd == IDM_GOTO)
                {
                    this->_connector->DM_ZoomOut(gotolevel);
                }
#ifdef SALAMANDER
                else if (icmd == IDM_OPEN)
                {
                    if (this->_connector->GetSalamander())
                        this->_connector->GetSalamander()->OpenFolder(directory.c_str());
                }
#endif
            }
        }
    }

    BOOL OnCreate(LPCREATESTRUCT lpCreateStruct)
    {
        this->_x = lpCreateStruct->x;
        this->_y = lpCreateStruct->y;
        this->_width = lpCreateStruct->cx;
        this->_height = lpCreateStruct->cy;

        return true;
    }

    void OnDestroy()
    {
        if (this->_hicon)
            DestroyIcon(this->_hicon);
        this->_hicon = NULL;
    }

public:
    CDirectoryLine(HWND hwndParent, int top, CLogger* logger, CFileInfoTooltip* tooltip, CShellMenu* shellmenu) : CChildWindow(hwndParent)
    {
        this->_isActive = TRUE;
        this->_trackingMouse = FALSE;

        this->_sizeCached = FALSE;

        this->_sFormatter = NULL;

        this->_rootLen = 0;
        this->_disksize = -1;
        //this->_disksize = 12345678;

        this->_mouseNode = NODEID_NONE;

        this->_sizestrlong = new CZStringBuffer(MAX_LONGSIZELEN);
        this->_sizestrshort = new CZStringBuffer(MAX_SHORTSIZELEN);
        this->_sizestr = this->_sizestrlong;

        this->_logger = logger;
        this->_tooltip = tooltip;
        this->_shellmenu = shellmenu;

        this->_hfont = NULL;
        this->_dotsWidth = 0;
        this->_id = 0;

        this->_connector = NULL;

        this->OnSystemChange();

        this->UpdateValues();

        this->Create(top);
    }
    ~CDirectoryLine()
    {
        if (this->_sFormatter)
            delete this->_sFormatter;
        this->_sFormatter = NULL;
        if (this->_sizestrlong)
            delete this->_sizestrlong;
        this->_sizestrlong = NULL;
        if (this->_sizestrshort)
            delete this->_sizestrshort;
        this->_sizestrshort = NULL;

        if (this->_hfont)
            DeleteObject(this->_hfont);
        this->_hfont = NULL;

        this->Destroy();
    }

    void SetActiveState(BOOL isActive)
    {
        if (this->_isActive != isActive)
        {
            this->_isActive = isActive;
            CalcColors(isActive);
            this->Repaint(FALSE);
        }
    }

    HWND Create(int top)
    {
        this->SetMargins(0, top, 0, NO_MARGIN);

        return this->CChildWindow::Create(this->_x, this->_y, this->_width, this->_height);
    }

    BOOL SetPath(CZString const* path)
    {
        this->_id++;

        CZIconLoader::BeginAsyncLoadIcon(path, SHGFI_SMALLICON | SHGFI_ADDOVERLAYS, this->_hWnd, WM_APP_ICONLOADED, (void*)this->_id)->SetSelfDelete(TRUE);

        this->_path = path->GetString();
        this->_rootLen = this->_path.size();

        this->UpdateValues();
        return TRUE;
    }
    BOOL SetSubPath(CZString const* subpath) //subpath does NOT start with a backslash
    {
        this->_path.resize(this->_rootLen);
        if (subpath->GetLength() != 0)
        {
            if (!this->_path.empty() && this->_path.back() != TEXT('\\'))
                this->_path += TEXT('\\');
            this->_path += subpath->GetString();
        }

        this->UpdateValues();
        return TRUE;
    }
    BOOL SetDiskSize(INT64 disksize)
    {
        this->_disksize = disksize;

        this->UpdateValues();
        return TRUE;
    }
    void OnIconLoad(HICON hicon, INT_PTR id)
    {
        if (id == this->_id)
        {
            if (this->_hicon)
                DestroyIcon(this->_hicon);
            this->_hicon = hicon;
            this->Repaint(TRUE); //only the icon is drawn over the empty space
        }
        else
        {
            DestroyIcon(hicon);
        }
    }
    void OnSystemChange()
    {
        if (this->_hfont)
            DeleteFont(this->_hfont);
        if (this->_sFormatter)
            delete this->_sFormatter;

        this->_sFormatter = new CStringFormatter(LOCALE_USER_DEFAULT);

        this->_cxSmIcon = GetSystemMetrics(SM_CXSMICON);
        this->_cySmIcon = GetSystemMetrics(SM_CYSMICON);

        this->CalcColors(this->_isActive);

        LOGFONT lf;
        SystemParametersInfo(SPI_GETICONTITLELOGFONT, sizeof lf, &lf, 0);
        lf.lfItalic = FALSE; //HACK: force italics off so characters do not overflow the width (Overhang/Underhang: GetCharABCWidths() and GetCharABCWidthsFloat())
        this->_hfont = CreateFontIndirect(&lf);

        HDC hdc = GetDC(this->_hWnd); //if NULL, that is fine
        HFONT hfold = SelectFont(hdc, this->_hfont);

        SIZE sz;
        GetTextExtentPoint32W(hdc, L"...", 3, &sz); //obtain the width of "..." and character height
        this->_dotsWidth = sz.cx;
        this->_sizeCached = FALSE;
        this->_height = max(sz.cy, this->_cySmIcon) + 8;

        this->_textTop = max(0, (this->_height - 8 - sz.cy) / 2);
        this->_iconTop = max(0, (this->_height - 8 - this->_cySmIcon) / 2);

        SelectFont(hdc, hfold);

        ReleaseDC(this->_hWnd, hdc);
    }
    void OnSysColorChange()
    {
        this->CalcColors(this->_isActive);
    }

    void OnMouseMove(int x, int y, WPARAM keyFlags)
    {
        CZDirectory* dir = NULL;
        int ni = GetMouseNodeID(x, y);
        if (ni != NODEID_NOXY)
        {
            if (ni != this->_mouseNode)
            {
                this->_mouseNode = ni;
                if (!this->_trackingMouse && ni != NODEID_NONE)
                {
                    TRACKMOUSEEVENT trme;
                    trme.cbSize = sizeof trme;
                    trme.dwFlags = TME_LEAVE;
                    trme.hwndTrack = this->_hWnd;
                    this->_trackingMouse = TrackMouseEvent(&trme);
                }
                this->Repaint();
            }
            if (this->_mouseNode >= NODEID_ROOT && this->_mouseNode < (int)this->_nodes.size())
            {
                int parentlevel = (int)this->_nodes.size() - this->_mouseNode - 1;
                dir = this->_connector->DM_GetViewDirectory(parentlevel);
            }
            else if (this->_mouseNode == NODEID_SIZE)
            {
                dir = this->_connector->DM_GetViewDirectory(0);
            }
        }
        else
        {
            if (this->_mouseNode != NODEID_NONE)
            {
                this->_mouseNode = NODEID_NONE;
                this->Repaint();
            }
        }
        if (dir)
        {
            this->ShowTooltip(dir, x, y);
        }
        else
        {
            this->HideTooltip();
        }
    }
    void ShowTooltip(CZDirectory* file, int x, int y)
    {
        if (this->_tooltip)
        {
            this->_tooltip->ShowDirectoryInfo(file);

            POINT pt;
            pt.x = x;
            pt.y = y;
            ClientToScreen(this->_hWnd, &pt);
            this->_tooltip->Move(pt.x, pt.y, true);

            this->_tooltip->Show(SW_SHOWNOACTIVATE);

            if (!this->_trackingMouse)
            {
                TRACKMOUSEEVENT trme;
                trme.cbSize = sizeof trme;
                trme.dwFlags = TME_LEAVE;
                trme.hwndTrack = this->_hWnd;
                this->_trackingMouse = TrackMouseEvent(&trme);
            }
        }
    }
    void HideTooltip()
    {
        if (this->_tooltip)
            this->_tooltip->Hide();
    }
    void OnMouseLeave()
    {
        this->_trackingMouse = FALSE;
        if (this->_mouseNode != NODEID_NONE)
        {
            this->_mouseNode = NODEID_NONE;
            this->Repaint();
        }
        if (this->_tooltip)
            this->_tooltip->Hide();
    }
    void SetConnector(CViewConnectorBase* connector)
    {
        this->_connector = connector;
    }

    LRESULT WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        case WM_MOUSEMOVE:
            return this->OnMouseMove((short)LOWORD(lParam), (short)HIWORD(lParam), wParam), 0;
        case WM_MOUSELEAVE:
            return this->OnMouseLeave(), 0;

            //case WM_APP_LOGUPDATED: return this->OnLogUpdated(wParam, lParam), 0;

        case WM_LBUTTONDOWN:
            return this->OnLButtonDown((short)LOWORD(lParam), (short)HIWORD(lParam)), 0;
            //case WM_RBUTTONDOWN:	return this->OnRButtonDown(/*FALSE,*/ (int)(short)LOWORD(lParam), (int)(short)HIWORD(lParam), (UINT)(wParam)), 0;

        case WM_CONTEXTMENU:
            return this->OnContextMenu((HWND)wParam, (short)LOWORD(lParam), (short)HIWORD(lParam)), 0;

        case WM_APP_ICONLOADED:
            return this->OnIconLoad((HICON)wParam, (INT_PTR)lParam), 0;

        case WM_SIZE:
            return this->OnSize(wParam, (short)LOWORD(lParam), (short)HIWORD(lParam)), 0;

        case WM_ERASEBKGND:
            return TRUE;
        case WM_PAINT:
            return this->OnPaint(), 0;

        case WM_CREATE:
            return this->OnCreate((LPCREATESTRUCT)lParam) ? 0 : (LRESULT)-1L;

        case WM_DESTROY:
            return this->OnDestroy(), 0;
        }
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    static BOOL RegisterClass()
    {
        static ATOM a = NULL;
        if (!a)
        {
            WNDCLASSEX wcex;

            wcex.cbSize = sizeof(WNDCLASSEX);

            wcex.style = 0;
            wcex.lpfnWndProc = CDirectoryLine::s_WndProc;
            wcex.cbClsExtra = 0;
            wcex.cbWndExtra = 0;
            wcex.hInstance = CWindow::s_hInstance;
            wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
            wcex.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
            //wcex.hbrBackground	= (HBRUSH)(COLOR_BTNTEXT + 1);
            wcex.lpszMenuName = NULL;
            wcex.lpszClassName = szDirectoryLineClass;
            wcex.hIcon = NULL;
            wcex.hIconSm = NULL;

            a = ::RegisterClassEx(&wcex);
        }
        BOOL ret = (a != NULL);
        return ret;
    }
    static BOOL UnregisterClass()
    {
        BOOL ret = ::UnregisterClass(szDirectoryLineClass, CWindow::s_hInstance);
        if (!ret)
            TRACE_E("UnregisterClass(szDirectoryLineClass) has failed");
        return ret;
    }
};
