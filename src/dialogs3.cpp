// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-11-29 | Restore separators in the F7 variable menu. | Distinguish related choices within the grouped picker. | | GPT-6.2-sol |
// | 2026-11-29 | Add calendar, panel and sequence variables to F7. | Group the 24 choices and evaluate them in the same preview and confirmation paths. | | GPT-6.2-sol |
// | 2026-11-29 | Open the F7 variable menu from a visible arrow button. | Share variable insertion with the existing edit context menu. | | GPT-6.2-sol |
// | 2026-11-29 | Show an inline F7 template preview. | Use the same expansion as confirmation and keep the ordinary dialog compact. | | GPT-6.2-sol |
// | 2026-11-29 | Add the F7 variable context menu. | Insert templates at the caret without changing the dialog layout. | | GPT-6.2-sol |
// | 2026-11-29 | Validate and expand disk F7 templates. | Keep raw text in the existing directory history. | | GPT-6.2-sol |
// | 2026-11-15 | Clarify dynamic operation shields. | Document when destination edits trigger a new access preview. | #731 | GPT-6 |
// | 2026-11-15 | Explain UAC integration boundaries. | Document scope, lifetime and native workflow decisions. | #731 | GPT-6 |
// | 2026-11-10 | Refresh Copy/Move OK after destination edits. | Leave the existing path parser and options intact. | #731 | GPT-6 (Codex) |
// | 2026-11-10 | Track the shield shown on the native operation dialog. | Preserve consent intent across the local attempt and deny fallback. | #731 | Codex |
// | 2026-11-10 | Set the native OK shield in F7 and F2. | Follow the current target without changing the consent or dialog layout. | #731 | GPT-6 (Codex) |
// | 2026-11-07 | Reset Copy/Move options before hiding the expanded controls. | Reset and hide options only hid the dialog without restoring configured defaults. |  | openai/gpt-5.6-luna-pro |
// | 2026-11-07 | Restore Copy/Move wait preference when resetting dialog defaults. | Reset options and defaults discarded the Configuration transfer preference's wait behavior. |  | openai/gpt-5.6-luna-pro |
// | 2026-11-05 | Save and reset Copy/Move transfer, conflict, and wait dialog defaults. | Save options as defaults ignored the newer dialog settings. | https://github.com/KRtkovo-eu-AI/salamander/issues/734 | Composer |
// | 2026-11-06 | Combine Branch path controls with per-operation scheduling controls. | Preserve upstream fixes and Branch View path and lifetime contracts. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
// | 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
// CommentsTranslationProject: TRANSLATED

#include "precomp.h"

#include <shlwapi.h>
#include <lmcons.h>
#include <algorithm>
#include <string>
#include <vector>
#undef PathIsPrefix // otherwise conflicts with CSalamanderGeneral::PathIsPrefix

#include "mainwnd.h"
#include "plugins.h"
#include "fileswnd.h"
#include "usermenu.h"
#include "execute.h"
#include "cfgdlg.h"
#include "dialogs.h"
#include "zip.h"
#include "gui.h"
#include "codetbl.h"
#include "codetbl_utils.h"
#include "worker.h"
#include "menu.h"
#include "darkmode.h"
#include "common/widepath.h"

namespace
{
HWND ResolveComboEditControl(HWND ctrl)
{
    char className[16];
    if (GetClassName(ctrl, className, (int)ARRAYSIZE(className)) > 0)
    {
        if (_stricmp(className, "ComboBox") == 0)
        {
            COMBOBOXINFO info;
            info.cbSize = sizeof(info);
            if (GetComboBoxInfo(ctrl, &info) && info.hwndItem != NULL)
                return info.hwndItem;
        }
    }
    return ctrl;
}

int TrimUtf8ToCompleteCharacter(char* buffer, int length)
{
    if (buffer == NULL || length <= 0)
        return 0;

    int trimmed = length;
    while (trimmed > 0)
    {
        if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, buffer, trimmed, NULL, 0) != 0)
            break;
        trimmed--;
    }

    buffer[trimmed] = '\0';
    return trimmed;
}

bool GetControlTextUtf8(HWND ctrl, char* buffer, int bufferSize)
{
    if (buffer == NULL || bufferSize <= 0)
        return false;

    buffer[0] = '\0';

    HWND source = ResolveComboEditControl(ctrl);
    if (GetACP() != CP_UTF8 && !IsWindowUnicode(source))
    {
        SendMessage(ctrl, WM_GETTEXT, bufferSize, (LPARAM)buffer);
        return true;
    }

    int length = GetWindowTextLengthW(source);
    if (length < 0)
        length = 0;

    std::vector<WCHAR> wide(length + 1);
    int copied = GetWindowTextW(source, wide.data(), length + 1);
    if (copied < 0)
        copied = 0;
    if ((size_t)copied >= wide.size())
        wide.push_back(L'\0');
    wide[copied] = L'\0';

    int required = WideCharToMultiByte(CP_UTF8, 0, wide.data(), copied, NULL, 0, NULL, NULL);
    if (required < 0)
        required = 0;

    if (required >= bufferSize)
    {
        if (bufferSize > 1)
        {
            int written = WideCharToMultiByte(CP_UTF8, 0, wide.data(), copied, buffer, bufferSize - 1, NULL, NULL);
            if (written < 0)
                written = 0;
            buffer[written] = '\0';
            TrimUtf8ToCompleteCharacter(buffer, written);
        }
        else
            buffer[0] = '\0';
        return false;
    }

    int written = WideCharToMultiByte(CP_UTF8, 0, wide.data(), copied, buffer, bufferSize, NULL, NULL);
    if (written < 0)
        written = 0;
    if (written >= bufferSize)
        written = bufferSize - 1;
    buffer[written] = '\0';
    return true;
}

bool Utf8ToWideString(const char* text, int count, std::wstring& wide);

void SetControlTextUtf8(HWND ctrl, const char* text)
{
    if (text == NULL)
        text = "";

    HWND target = ResolveComboEditControl(ctrl);
    if (GetACP() != CP_UTF8 && !IsWindowUnicode(target))
    {
        SendMessage(ctrl, WM_SETTEXT, 0, (LPARAM)text);
        return;
    }

    if (IsWindowUnicode(target))
    {
        std::wstring wide;
        if (Utf8ToWideString(text, -1, wide))
        {
            SetWindowTextW(target, wide.empty() ? L"" : wide.c_str());
            return;
        }
    }

    SendMessage(target, WM_SETTEXT, 0, (LPARAM)text);
}

LRESULT ComboAddStringUtf8(HWND combo, const char* text)
{
    if (text == NULL)
        text = "";

    if (IsWindowUnicode(combo))
    {
        std::wstring wide;
        if (Utf8ToWideString(text, -1, wide))
            return SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)(wide.empty() ? L"" : wide.c_str()));
    }

    return SendMessage(combo, CB_ADDSTRING, 0, (LPARAM)text);
}

bool Utf8ToWideString(const char* text, int count, std::wstring& wide)
{
    if (text == NULL)
    {
        wide.clear();
        return true;
    }

    if (count == 0)
    {
        wide.clear();
        return true;
    }

    if (count < 0)
    {
        int required = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
        if (required == 0)
            required = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
        if (required == 0)
        {
            wide.clear();
            return false;
        }

        wide.resize(required);
        int converted = MultiByteToWideChar(CP_UTF8, 0, text, -1, &wide[0], required);
        if (converted == 0)
        {
            wide.clear();
            return false;
        }

        if (!wide.empty() && wide.back() == L'\0')
            wide.pop_back();

        return true;
    }

    if (count == 0)
    {
        wide.clear();
        return true;
    }

    int required = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, count, NULL, 0);
    if (required == 0)
        required = MultiByteToWideChar(CP_UTF8, 0, text, count, NULL, 0);
    if (required == 0)
    {
        wide.clear();
        return false;
    }

    wide.resize(required);
    int converted = MultiByteToWideChar(CP_UTF8, 0, text, count, &wide[0], required);
    if (converted == 0)
    {
        wide.clear();
        return false;
    }

    if (converted < required)
        wide.resize(converted);

    return true;
}


const UINT WM_USER_ENABLEPATHAUTOCOMPLETE = WM_APP + 341;
const UINT WM_USER_UPDATEELEVATIONSHIELD = WM_APP + 428;
const UINT WM_USER_UPDATEMKDIRPREVIEW = WM_APP + 433;


void AddAutoCompleteItem(std::vector<std::wstring>& items, const std::wstring& item)
{
    if (!item.empty() && item != L"..")
        items.push_back(item);
}

void AddCurrentDirectoryAutoCompleteItem(std::vector<std::wstring>& items, const CFileData& fileData)
{
    if (fileData.Name == NULL || fileData.Name[0] == 0 || strcmp(fileData.Name, "..") == 0)
        return;

    if (fileData.UseWideName())
    {
        AddAutoCompleteItem(items, fileData.NameW);
        return;
    }

    UINT codePage = GetACP() == CP_UTF8 ? CP_UTF8 : CP_ACP;
    int wideLen = MultiByteToWideChar(codePage, 0, fileData.Name, -1, NULL, 0);
    if (wideLen <= 1)
        return;

    std::wstring wideName;
    wideName.resize(wideLen - 1);
    MultiByteToWideChar(codePage, 0, fileData.Name, -1, &wideName[0], wideLen);
    AddAutoCompleteItem(items, wideName);
}

void AddDirectoryAutoCompleteItems(std::vector<std::wstring>& items, const std::wstring& directory,
                                   const std::wstring& resultPrefix)
{
    if (directory.empty())
        return;

    std::wstring mask = directory;
    if (mask[mask.length() - 1] != L'\\' && mask[mask.length() - 1] != L'/')
        mask += L'\\';
    mask += L'*';

    WIN32_FIND_DATAW findData;
    HANDLE find = FindFirstFileW(mask.c_str(), &findData);
    if (find == INVALID_HANDLE_VALUE)
        return;

    do
    {
        if (wcscmp(findData.cFileName, L".") == 0 || wcscmp(findData.cFileName, L"..") == 0)
            continue;

        AddAutoCompleteItem(items, resultPrefix + findData.cFileName);
    } while (FindNextFileW(find, &findData));

    FindClose(find);
}

std::wstring MultiByteToWideString(const char* text)
{
    if (text == NULL || text[0] == 0)
        return std::wstring();

    UINT codePage = GetACP() == CP_UTF8 ? CP_UTF8 : CP_ACP;
    int wideLen = MultiByteToWideChar(codePage, 0, text, -1, NULL, 0);
    if (wideLen <= 1)
        return std::wstring();

    std::wstring wideText;
    wideText.resize(wideLen - 1);
    MultiByteToWideChar(codePage, 0, text, -1, &wideText[0], wideLen);
    return wideText;
}

class CCurrentDirectoryEnumString : public IEnumString, public IACList2
{
public:
    CCurrentDirectoryEnumString(const std::vector<std::wstring>& items, const std::wstring& basePath)
        : RefCount(1), InitialItems(items), Items(items), BasePath(basePath), Index(0), Options(0)
    {
    }

    STDMETHODIMP QueryInterface(REFIID riid, void** ppvObject)
    {
        if (ppvObject == NULL)
            return E_POINTER;

        if (riid == IID_IUnknown || riid == IID_IEnumString)
            *ppvObject = static_cast<IEnumString*>(this);
        else if (riid == IID_IACList || riid == IID_IACList2)
            *ppvObject = static_cast<IACList2*>(this);
        else
        {
            *ppvObject = NULL;
            return E_NOINTERFACE;
        }

        AddRef();
        return S_OK;
    }

    STDMETHODIMP_(ULONG) AddRef()
    {
        return InterlockedIncrement(&RefCount);
    }

    STDMETHODIMP_(ULONG) Release()
    {
        ULONG ref = InterlockedDecrement(&RefCount);
        if (ref == 0)
            delete this;
        return ref;
    }

    STDMETHODIMP Next(ULONG celt, LPOLESTR* rgelt, ULONG* pceltFetched)
    {
        if (rgelt == NULL)
            return E_POINTER;
        if (celt != 1 && pceltFetched == NULL)
            return E_POINTER;

        ULONG fetched = 0;
        while (fetched < celt && Index < Items.size())
        {
            const std::wstring& item = Items[Index++];
            size_t bytes = (item.length() + 1) * sizeof(wchar_t);
            rgelt[fetched] = static_cast<LPOLESTR>(CoTaskMemAlloc(bytes));
            if (rgelt[fetched] == NULL)
                return E_OUTOFMEMORY;
            memcpy(rgelt[fetched], item.c_str(), bytes);
            ++fetched;
        }

        if (pceltFetched != NULL)
            *pceltFetched = fetched;
        return fetched == celt ? S_OK : S_FALSE;
    }

    STDMETHODIMP Skip(ULONG celt)
    {
        Index += celt;
        if (Index > Items.size())
        {
            Index = Items.size();
            return S_FALSE;
        }
        return S_OK;
    }

    STDMETHODIMP Reset()
    {
        Index = 0;
        return S_OK;
    }

    STDMETHODIMP Clone(IEnumString** ppenum)
    {
        if (ppenum == NULL)
            return E_POINTER;

        CCurrentDirectoryEnumString* clone = new CCurrentDirectoryEnumString(InitialItems, BasePath);
        if (clone == NULL)
            return E_OUTOFMEMORY;
        clone->Items = Items;
        clone->Index = Index;
        clone->Options = Options;
        *ppenum = clone;
        return S_OK;
    }

    STDMETHODIMP Expand(LPCOLESTR pszExpand)
    {
        Items = InitialItems;
        Index = 0;

        if (pszExpand == NULL || pszExpand[0] == 0)
            return S_OK;

        std::wstring typed(pszExpand);
        size_t slash = typed.find_last_of(L"\\/");
        if (slash == std::wstring::npos)
            return S_OK;

        std::wstring prefix = typed.substr(0, slash + 1);
        std::wstring directory;
        if (!PathIsRelativeW(prefix.c_str()))
            directory = prefix;
        else if (!BasePath.empty())
        {
            directory = BasePath;
            if (directory[directory.length() - 1] != L'\\' && directory[directory.length() - 1] != L'/')
                directory += L'\\';
            directory += prefix;
        }

        AddDirectoryAutoCompleteItems(Items, directory, prefix);
        return S_OK;
    }

    STDMETHODIMP SetOptions(DWORD dwFlag)
    {
        Options = dwFlag;
        return S_OK;
    }

    STDMETHODIMP GetOptions(DWORD* pdwFlag)
    {
        if (pdwFlag == NULL)
            return E_POINTER;
        *pdwFlag = Options;
        return S_OK;
    }

private:
    LONG RefCount;
    std::vector<std::wstring> InitialItems;
    std::vector<std::wstring> Items;
    std::wstring BasePath;
    size_t Index;
    DWORD Options;
};

HRESULT EnableCurrentDirectoryAutoComplete(HWND hEdit)
{
    std::vector<std::wstring> items;
    std::wstring basePath;
    CFilesWindow* panel = MainWindow != NULL ? MainWindow->GetActivePanel() : NULL;
    if (panel != NULL)
    {
        for (int i = 0; i < panel->Dirs->Count; ++i)
            AddCurrentDirectoryAutoCompleteItem(items, panel->Dirs->At(i));
        for (int i = 0; i < panel->Files->Count; ++i)
            AddCurrentDirectoryAutoCompleteItem(items, panel->Files->At(i));

        if (panel->Is(ptDisk))
            basePath = MultiByteToWideString(panel->GetPath());
    }

    IAutoComplete2* autoComplete = NULL;
    HRESULT hr = CoCreateInstance(CLSID_AutoComplete, NULL, CLSCTX_INPROC_SERVER,
                                  IID_IAutoComplete2, (void**)&autoComplete);
    if (FAILED(hr))
        return hr;

    CCurrentDirectoryEnumString* source = new CCurrentDirectoryEnumString(items, basePath);
    if (source == NULL)
    {
        autoComplete->Release();
        return E_OUTOFMEMORY;
    }

    hr = autoComplete->Init(hEdit, static_cast<IUnknown*>(static_cast<IEnumString*>(source)), NULL, NULL);
    if (SUCCEEDED(hr))
        autoComplete->SetOptions(ACO_AUTOSUGGEST | ACO_AUTOAPPEND);

    source->Release();
    autoComplete->Release();
    return hr;
}

void EnablePathAutoComplete(HWND hComboOrEdit, BOOL nameAutoCompleteMode)
{
    if (hComboOrEdit == NULL || !Configuration.PathAutoComplete ||
        (nameAutoCompleteMode && !Configuration.CreateDirAutoComplete))
        return;

    HWND hEdit = hComboOrEdit;
    char className[32];
    if (GetClassName(hComboOrEdit, className, _countof(className)) != 0 &&
        lstrcmpi(className, "ComboBox") == 0)
    {
        COMBOBOXINFO cbi;
        cbi.cbSize = sizeof(cbi);
        if (GetComboBoxInfo(hComboOrEdit, &cbi) && cbi.hwndItem != NULL)
            hEdit = cbi.hwndItem;
        else
        {
            HWND hComboEdit = FindWindowEx(hComboOrEdit, NULL, "Edit", NULL);
            if (hComboEdit != NULL)
                hEdit = hComboEdit;
            else
                hEdit = GetWindow(hComboOrEdit, GW_CHILD);
        }
    }

    if (hEdit != NULL)
    {
        if (nameAutoCompleteMode)
            EnableCurrentDirectoryAutoComplete(hEdit);
        else
            SHAutoComplete(hEdit, SHACF_FILESYSTEM | SHACF_AUTOSUGGEST_FORCE_ON | SHACF_AUTOAPPEND_FORCE_ON);

        DarkModeEnableAutoSuggestSupport(hEdit);
    }
}

bool ShouldUseCopyMoveDarkPalette()
{
    if (DarkModeShouldUseDarkColors())
        return true;

    const COLORREF background = DarkModeGetDialogBackgroundColor();
    const int luminance = (GetRValue(background) * 30 + GetGValue(background) * 59 + GetBValue(background) * 11) / 100;
    return luminance < 128;
}


LRESULT ApplyCopyMoveDialogColors(WPARAM wParam, bool transparent)
{
    HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
    HDC dc = reinterpret_cast<HDC>(wParam);
    if (dc == NULL)
        return reinterpret_cast<LRESULT>(dialogBrush);

    const COLORREF background = DarkModeGetColors().background;
    const COLORREF text = DarkModeGetColors().readableText;
    SetTextColor(dc, text);
    SetBkColor(dc, background);
    SetBkMode(dc, transparent ? TRANSPARENT : OPAQUE);
    return reinterpret_cast<LRESULT>(dialogBrush);
}

COLORREF GetWaitWindowBackgroundColor()
{
    return DarkModeShouldUseDarkColors() ? DarkModeGetDialogBackgroundColor() : GetSysColor(COLOR_BTNFACE);
}

COLORREF GetWaitWindowTextColor()
{
    return DarkModeShouldUseDarkColors() ? DarkModeGetDialogTextColor() : GetSysColor(COLOR_BTNTEXT);
}

void FillWaitWindowRect(HDC dc, const RECT* rect)
{
    HBRUSH brush = CreateSolidBrush(GetWaitWindowBackgroundColor());
    if (brush != NULL)
    {
        FillRect(dc, rect, brush);
        DeleteObject(brush);
    }
    else
        FillRect(dc, rect, (HBRUSH)(COLOR_BTNFACE + 1));
}
}

//
// ****************************************************************************
// CChangeCaseDlg
//

CChangeCaseDlg::CChangeCaseDlg(HWND parent, BOOL selectionContainsDirectory)
    : CCommonDialog(HLanguage, IDD_CHANGECASE, IDD_CHANGECASE, parent, ooStandard)
{
    SelectionContainsDirectory = selectionContainsDirectory;
    FileNameFormat = 2;
    Change = 0;
    SubDirs = FALSE;
}

void CChangeCaseDlg::Transfer(CTransferInfo& ti)
{
    ti.RadioButton(IDC_CAPITALIZE, 1, FileNameFormat);
    ti.RadioButton(IDC_LOWERCASE, 2, FileNameFormat);
    ti.RadioButton(IDC_UPPERCASE, 3, FileNameFormat);
    ti.RadioButton(IDC_PARTMIXEDCASE, 7, FileNameFormat);

    ti.RadioButton(IDC_WHOLENAME, 0, Change);
    ti.RadioButton(IDC_ONLYNAME, 1, Change);
    ti.RadioButton(IDC_ONLYEXT, 2, Change);

    ti.CheckBox(IDC_RECURSESUBDIRS, SubDirs);
    if (ti.Type == ttDataToWindow)
        EnableWindow(GetDlgItem(HWindow, IDC_RECURSESUBDIRS), SelectionContainsDirectory);
}

//
// ****************************************************************************
// CConvertFilesDlg
//

CConvertFilesDlg::CConvertFilesDlg(HWND parent, BOOL selectionContainsDirectory)
    : CCommonDialog(HLanguage, IDD_CHANGECODING, IDD_CHANGECODING, parent, ooStandard)
{
    CodeTables.Init(HWindow);

    SelectionContainsDirectory = selectionContainsDirectory;
    strcpy(Mask, "*.*");
    Change = 0;
    SubDirs = FALSE;
    CodeType = 0;
    EOFType = 0;
}

void CConvertFilesDlg::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CConvertFilesDlg::Validate()");
    HWND hWnd;
    if (ti.GetControl(hWnd, IDE_FILEMASK))
    {
        if (ti.Type == ttDataFromWindow)
        {
            char buf[MAX_PATH];
            GetControlTextUtf8(hWnd, buf, MAX_PATH);
            CMaskGroup mask(buf);
            int errorPos;
            if (!mask.PrepareMasks(errorPos))
            {
                SalMessageBox(HWindow, LoadStr(IDS_INCORRECTSYNTAX), LoadStr(IDS_ERRORTITLE),
                              MB_OK | MB_ICONEXCLAMATION);
                SetFocus(hWnd);
                SendMessage(hWnd, CB_SETEDITSEL, 0, MAKELPARAM(errorPos, errorPos + 1));
                ti.ErrorOn(IDE_FILEMASK);
            }
        }
    }

    if (ti.IsGood())
    {
        int noneEOF = IsDlgButtonChecked(HWindow, IDC_CHC_EOFNONE) == BST_CHECKED;
        if (noneEOF && CodeType == 0)
        {
            SalMessageBox(HWindow, LoadStr(IDS_SPECIFY_CONVERT_ACTION), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
            ti.ErrorOn(IDC_CHC_CHANGECODING);
        }
    }
}

void CConvertFilesDlg::Transfer(CTransferInfo& ti)
{
    char** history = Configuration.ConvertHistory;
    HWND hWnd;
    if (ti.GetControl(hWnd, IDE_FILEMASK))
    {
        if (ti.Type == ttDataToWindow)
        {
            LoadComboFromStdHistoryValues(hWnd, history, CONVERT_HISTORY_SIZE);
            SendMessage(hWnd, CB_LIMITTEXT, MAX_PATH - 1, 0);
            SetControlTextUtf8(hWnd, Mask);
        }
        else
        {
            GetControlTextUtf8(hWnd, Mask, MAX_PATH);
            AddValueToStdHistoryValues(history, CONVERT_HISTORY_SIZE, Mask, FALSE);
        }
    }

    ti.RadioButton(IDC_CHC_EOFNONE, 0, EOFType);
    ti.RadioButton(IDC_CHC_EOFCRLF, 1, EOFType);
    ti.RadioButton(IDC_CHC_EOFLF, 2, EOFType);
    ti.RadioButton(IDC_CHC_EOFCR, 3, EOFType);

    ti.CheckBox(IDC_RECURSESUBDIRS, SubDirs);

    if (ti.Type == ttDataToWindow)
        EnableWindow(GetDlgItem(HWindow, IDC_RECURSESUBDIRS), SelectionContainsDirectory);
}

void CConvertFilesDlg::UpdateCodingText()
{
    char buff[1024];
    CodeTables.GetCodeName(CodeType, buff, 1024);

    // remove &
    RemoveAmpersands(buff);

    SetDlgItemText(HWindow, IDC_CHC_CODING, buff);
}
/*
int CEOFTypes[4] =
{
  IDS_EOF_NONE,
  IDS_EOF_CRLF,
  IDS_EOF_LF,
  IDS_EOF_CR
};

  void
CConvertFilesDlg::UpdateEOFText()
{
  char *p = LoadStr(CEOFTypes[EOFType]);
  // remove &
  RemoveAmpersands(p);

  SetDlgItemText(HWindow, IDC_CHC_EOF, p);
}
*/

INT_PTR
CConvertFilesDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        new CButton(HWindow, IDC_CHC_CHANGECODING, BTF_RIGHTARROW);
        UpdateCodingText();
        //      UpdateEOFText();

        CHyperLink* hl = new CHyperLink(HWindow, IDC_FILEMASK_HINT, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_MASKS_HINT));

        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDC_CHC_CHANGECODING)
        {
            RECT r;
            GetWindowRect(GetDlgItem(HWindow, IDC_CHC_CHANGECODING), &r);
            HMENU hMenu = CreatePopupMenu();
            CodeTables.InitMenu(hMenu, CodeType);
            TPMPARAMS tpmPar;
            tpmPar.cbSize = sizeof(tpmPar);
            tpmPar.rcExclude = r;
            DWORD cmd = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_RIGHTBUTTON, r.right, r.top, HWindow, &tpmPar);
            if (cmd != 0)
            {
                CodeType = cmd - CM_CODING_MIN;
                UpdateCodingText();
            }
            DestroyMenu(hMenu);
            return 0;
        }
        /*
      if (LOWORD(wParam) == IDC_CHC_CHANGEEOF)
      {
        RECT r;
        GetWindowRect(GetDlgItem(HWindow, IDC_CHC_CHANGEEOF), &r);
        POINT p;
        p.x = r.right;
        p.y = r.top;
        HMENU hMenu = CreatePopupMenu();

        MENUITEMINFO mi;
        memset(&mi, 0, sizeof(mi));
        mi.cbSize = sizeof(mi);

        int i;
        for (i = 0; i < 4; i++)
        {
          char *p = LoadStr(CEOFTypes[i]);
          mi.fMask = MIIM_TYPE | MIIM_ID | MIIM_STATE;
          mi.fType = MFT_STRING;
          mi.wID = i + 1;                   // +1 because of 'None'
          mi.dwTypeData = p;
          mi.cch = strlen(p);
          mi.fState = (i == EOFType ? MFS_CHECKED : MFS_UNCHECKED);
          InsertMenuItem(hMenu, i, TRUE, &mi);
          SetMenuItemBitmaps(hMenu, mi.wID, MF_BYCOMMAND, NULL, HMenuCheckDot);
        }

        // insert a separator after none
        mi.fMask = MIIM_TYPE;
        mi.fType = MFT_SEPARATOR;
        InsertMenuItem(hMenu, 1, TRUE, &mi);

        DWORD cmd = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN |
                                     TPM_RIGHTBUTTON, p.x, p.y,
                                     HWindow, NULL);
        if (cmd != 0)
        {
          EOFType = cmd - 1;
          UpdateEOFText();
        }
        DestroyMenu(hMenu);
        return 0;

      }
*/
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CFilterDialog
//

CFilterDialog::CFilterDialog(HWND parent, CMaskGroup* filter, char** filterHistory,
                             BOOL* use /*, BOOL *inverse*/)
    : CCommonDialog(HLanguage, IDD_CHANGEFILTER, IDD_CHANGEFILTER, parent)
{
    Filter = filter;
    UseFilter = use;
    //  Inverse = inverse;
    FilterHistory = filterHistory;
}

void CFilterDialog::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CFilterDialog::Validate()");
    BOOL useFilter;
    ti.RadioButton(IDC_DONTUSEFILTER, FALSE, useFilter);
    ti.RadioButton(IDC_USEFILTER, TRUE, useFilter);
    if (useFilter)
    {
        char buf[MAX_PATH];
        lstrcpyn(buf, Filter->GetMasksString(), MAX_PATH); // backup
        // provide a buffer for MasksString, there is a size check, nothing serious
        ti.EditLine(IDE_FILTER, Filter->GetWritableMasksString(), MAX_PATH);
        int errorPos;
        if (!Filter->PrepareMasks(errorPos))
        {
            SalMessageBox(HWindow, LoadStr(IDS_INCORRECTSYNTAX), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
            SetFocus(GetDlgItem(HWindow, IDE_FILTER));
            SendMessage(GetDlgItem(HWindow, IDE_FILTER), EM_SETSEL, errorPos, errorPos + 1);
            ti.ErrorOn(IDE_FILTER);
        }
        Filter->SetMasksString(buf); // restoration
    }
}

void CFilterDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CFilterDialog::Transfer()");
    ti.RadioButton(IDC_DONTUSEFILTER, FALSE, *UseFilter);
    ti.RadioButton(IDC_USEFILTER, TRUE, *UseFilter);
    //  ti.CheckBox(IDC_INVERSEFILTER, *Inverse);

    if (ti.Type == ttDataToWindow)
        EnableControls();
    /*
  ti.EditLine(IDE_FILTER, Filter->MasksString, MAX_PATH);
  int errorPos;
  Filter->PrepareMasks(errorPos);
  */
    char** history = FilterHistory;
    HWND hWnd;
    if (ti.GetControl(hWnd, IDE_FILTER))
    {
        if (ti.Type == ttDataToWindow)
        {
            LoadComboFromStdHistoryValues(hWnd, history, FILTER_HISTORY_SIZE);
            SendMessage(hWnd, CB_LIMITTEXT, MAX_PATH - 1, 0);
            SetControlTextUtf8(hWnd, Filter->GetMasksString());
        }
        else
        {
            GetControlTextUtf8(hWnd, Filter->GetWritableMasksString(), MAX_PATH);
            AddValueToStdHistoryValues(history, FILTER_HISTORY_SIZE, Filter->GetMasksString(), FALSE);
        }
    }
    int errorPos;
    Filter->PrepareMasks(errorPos);
}

void CFilterDialog::EnableControls()
{
    //  BOOL filter = IsDlgButtonChecked(HWindow, IDC_USEFILTER) == BST_CHECKED;
    //  EnableWindow(GetDlgItem(HWindow, IDC_INVERSEFILTER), filter);
    //  if (!filter)
    //    CheckDlgButton(HWindow, IDC_INVERSEFILTER, BST_UNCHECKED);
}

INT_PTR
CFilterDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        InstallWordBreakProc(GetDlgItem(HWindow, IDE_FILTER)); // install WordBreakProc into the combobox

        CHyperLink* hl = new CHyperLink(HWindow, IDC_FILEMASK_HINT, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_MASKS_HINT));

        if (*UseFilter)
        { // we want our own focus in the editbox filter
            CCommonDialog::DialogProc(uMsg, wParam, lParam);
            SendMessage(HWindow, WM_NEXTDLGCTL, (WPARAM)GetDlgItem(HWindow, IDE_FILTER), TRUE);
            return FALSE;
        }

        break;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == CBN_EDITCHANGE || HIWORD(wParam) == CBN_SELCHANGE)
        {
            if (IsDlgButtonChecked(HWindow, IDC_DONTUSEFILTER))
            {
                CheckDlgButton(HWindow, IDC_USEFILTER, BST_CHECKED);
                CheckDlgButton(HWindow, IDC_DONTUSEFILTER, BST_UNCHECKED);
                EnableControls();
            }
        }
        if (HIWORD(wParam) == BN_CLICKED &&
            (LOWORD(wParam) == IDC_DONTUSEFILTER || LOWORD(wParam) == IDC_USEFILTER))
        {
            EnableControls();
            if (LOWORD(wParam) == IDC_USEFILTER)
                SendMessage(HWindow, WM_NEXTDLGCTL, (WPARAM)GetDlgItem(HWindow, IDE_FILTER), TRUE);
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCopyMoveDialog
//

CCopyMoveDialog::CCopyMoveDialog(HWND parent, char* path, int pathBufSize, char* title,
                                 CTruncatedString* subject, DWORD helpID,
                                 char* history[], int historyCount, BOOL directoryHelper,
                                 BOOL allowChangeTarget)
    : CCommonDialog(HLanguage, history ? IDD_COPYMOVEDIALOG_CB : IDD_COPYMOVEDIALOG, parent)
{
    DirectoryHelper = FALSE;
    AllowChangeTarget = allowChangeTarget;
    NameAutoCompleteMode = helpID == IDD_CREATEDIRDIALOG || helpID == IDD_RENAMEDIALOG;
#ifndef _UNICODE
    UnicodeWnd = TRUE; // Salamander-style: file name dialogs must not lose Unicode edit text
#endif // _UNICODE
    if (directoryHelper)
    {
        if (history != NULL)
        {
            ResID = IDD_COPYMOVEDIALOG_CB_BT;
            DirectoryHelper = TRUE;
        }
        else
            TRACE_E("CCopyMoveDialog without history and with directoryHelper is not supported.");
    }
    Title = title;
    Subject = subject;
    Path = path;
    PathBufSize = pathBufSize;
    History = history;
    HistoryCount = historyCount;
    SetHelpID(helpID); // the dialog serves multiple purposes - set the proper helpID
    SelectionEnd = -1; // -1 = select all
    SelectionEndChars = -1;
}

void CCopyMoveDialog::SetSelectionEnd(int selectionEnd)
{
    SelectionEnd = selectionEnd;
    SelectionEndChars = -1;
    if (selectionEnd >= 0 && Path != NULL)
    {
        std::wstring wide;
        if (Utf8ToWideString(Path, selectionEnd, wide))
            SelectionEndChars = (int)wide.length();
    }
}

// Re-evaluate the shield for the edited destination; actual access is checked by the worker.
void CCopyMoveDialog::UpdateElevationShield()
{
    bool required = ElevationShield;
    if (ElevationShieldProbe)
    {
        const HWND edit = ResolveComboEditControl(GetDlgItem(HWindow, IDE_PATH));
        const int length = GetWindowTextLengthW(edit);
        required = false;
        if (length < PathBufSize)
        {
            std::wstring text(static_cast<size_t>(length) + 1, L'\0');
            GetWindowTextW(edit, text.data(), length + 1);
            required = ElevationShieldProbe(text.c_str(), ElevationShieldContext);
        }
    }
    Button_SetElevationRequiredState(GetDlgItem(HWindow, IDOK), required);
    ElevationShieldShown = required;
}

namespace
{
struct MkdirVariableItem
{
    const wchar_t* Token;
    int Label;
    int Group;
    bool SeparatorBefore = false;
};

constexpr MkdirVariableItem MkdirVariables[] = {
    {L"<DATE>", IDS_MKDIR_DATE, IDS_MKDIR_GROUP_DATE},
    {L"<YYYY>", IDS_MKDIR_YEAR, IDS_MKDIR_GROUP_DATE},
    {L"<YY>", IDS_MKDIR_SHORT_YEAR, IDS_MKDIR_GROUP_DATE},
    {L"<MM>", IDS_MKDIR_MONTH, IDS_MKDIR_GROUP_DATE},
    {L"<MONTHNAME>", IDS_MKDIR_MONTH_NAME, IDS_MKDIR_GROUP_DATE},
    {L"<DD>", IDS_MKDIR_DAY, IDS_MKDIR_GROUP_DATE},
    {L"<DAYNAME>", IDS_MKDIR_DAY_NAME, IDS_MKDIR_GROUP_DATE},
    {L"<YESTERDAY>", IDS_MKDIR_YESTERDAY, IDS_MKDIR_GROUP_DATE, true},
    {L"<TOMORROW>", IDS_MKDIR_TOMORROW, IDS_MKDIR_GROUP_DATE},
    {L"<Q>", IDS_MKDIR_QUARTER, IDS_MKDIR_GROUP_DATE, true},
    {L"<ISOWEEK>", IDS_MKDIR_ISO_WEEK, IDS_MKDIR_GROUP_DATE},
    {L"<ISOYEAR>", IDS_MKDIR_ISO_YEAR, IDS_MKDIR_GROUP_DATE},
    {L"<TIME>", IDS_MKDIR_TIME, IDS_MKDIR_GROUP_TIME},
    {L"<HH>", IDS_MKDIR_HOUR, IDS_MKDIR_GROUP_TIME, true},
    {L"<MIN>", IDS_MKDIR_MINUTE, IDS_MKDIR_GROUP_TIME},
    {L"<SS>", IDS_MKDIR_SECOND, IDS_MKDIR_GROUP_TIME},
    {L"<USER>", IDS_MKDIR_USER, IDS_MKDIR_GROUP_SYSTEM},
    {L"<PC>", IDS_MKDIR_COMPUTER, IDS_MKDIR_GROUP_SYSTEM},
    {L"<FOLDER>", IDS_MKDIR_FOLDER, IDS_MKDIR_GROUP_PANEL},
    {L"<PARENT>", IDS_MKDIR_PARENT, IDS_MKDIR_GROUP_PANEL},
    {L"<OTHERFOLDER>", IDS_MKDIR_OTHER_FOLDER, IDS_MKDIR_GROUP_PANEL},
    {L"<BASENAME>", IDS_MKDIR_BASE_NAME, IDS_MKDIR_GROUP_PANEL, true},
    {L"<MODDATE>", IDS_MKDIR_MOD_DATE, IDS_MKDIR_GROUP_PANEL},
    {L"<SEQ3>", IDS_MKDIR_SEQUENCE, IDS_MKDIR_GROUP_NUMBER},
};

std::wstring LoadMkdirMenuText(int resource)
{
    LPWSTR text = nullptr;
    int length = LoadStringW(HLanguage, resource, reinterpret_cast<LPWSTR>(&text), 0);
    if (length == 0 && HLanguage != HInstance)
        length = LoadStringW(HInstance, resource, reinterpret_cast<LPWSTR>(&text), 0);
    return length > 0 ? std::wstring(text, length) : std::wstring();
}

std::wstring GetMkdirPreviewText(std::wstring_view input, const SYSTEMTIME& now, const MkdirTemplateContext& context)
{
    const auto open = input.find(L'<');
    if (open == input.npos || input.find(L'>', open + 1) == input.npos)
        return {};

    std::wstring expanded;
    const int error = CMkdirDialog::ExpandTemplate(input, now, expanded, context);
    if (error == IDS_MKDIR_TEMPLATE_SYNTAX)
        return LoadMkdirMenuText(IDS_MKDIR_PREVIEW_SYNTAX);
    if (error != 0)
        return LoadMkdirMenuText(error);
    return LoadMkdirMenuText(IDS_MKDIR_PREVIEW_RESULT) + L" " + expanded;
}

bool InsertMkdirVariable(HWND edit, DWORD start, DWORD end, const wchar_t* token)
{
    const auto length = static_cast<size_t>(GetWindowTextLengthW(edit));
    const auto limit = static_cast<size_t>(SendMessageW(edit, EM_GETLIMITTEXT, 0, 0));
    if (start > end || end > length || length - (end - start) + wcslen(token) > limit)
        return false;
    SendMessageW(edit, EM_SETSEL, start, end);
    SendMessageW(edit, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(token));
    return true;
}

enum MkdirEditCommand
{
    mkdirUndo = 1,
    mkdirCut,
    mkdirCopy,
    mkdirPaste,
    mkdirDelete,
    mkdirSelectAll,
    mkdirFirstVariable
};

bool ShowMkdirEditMenu(HWND dialog, HWND edit, POINT point, const RECT* button = nullptr)
{
    DWORD start = 0;
    DWORD end = 0;
    SendMessageW(edit, EM_GETSEL, reinterpret_cast<WPARAM>(&start), reinterpret_cast<LPARAM>(&end));
    const bool selected = start != end;
    const bool canPaste = IsClipboardFormatAvailable(CF_UNICODETEXT) || IsClipboardFormatAvailable(CF_TEXT);
    const bool canSelectAll = start != 0 || end < static_cast<DWORD>(GetWindowTextLengthW(edit));
    HMENU variables = CreatePopupMenu();
    if (variables == NULL)
        return false;

    SYSTEMTIME now;
    GetLocalTime(&now);
    bool ready = true;
    HMENU group = nullptr;
    int groupLabel = 0;
    for (UINT i = 0; i < _countof(MkdirVariables) && ready; ++i)
    {
        const auto& item = MkdirVariables[i];
        if (groupLabel != item.Group)
        {
            groupLabel = item.Group;
            if ((groupLabel == IDS_MKDIR_GROUP_SYSTEM || groupLabel == IDS_MKDIR_GROUP_NUMBER) &&
                !AppendMenuW(variables, MF_SEPARATOR, 0, NULL))
            {
                ready = false;
                break;
            }
            group = CreatePopupMenu();
            if (group == nullptr ||
                !AppendMenuW(variables, MF_POPUP, reinterpret_cast<UINT_PTR>(group), LoadMkdirMenuText(groupLabel).c_str()))
            {
                if (group != nullptr)
                    DestroyMenu(group);
                ready = false;
                break;
            }
        }
        if (item.SeparatorBefore && !AppendMenuW(group, MF_SEPARATOR, 0, NULL))
        {
            ready = false;
            break;
        }
        std::wstring label = LoadMkdirMenuText(item.Label);
        label += L"  ";
        label += item.Token;
        std::wstring example;
        if (CMkdirDialog::ExpandTemplate(item.Token, now, example) == 0)
        {
            label += L'\t';
            for (wchar_t ch : example)
            {
                // Preserve ampersands in Windows account names as literal text.
                label += ch;
                if (ch == L'&')
                    label += ch;
            }
        }
        ready = AppendMenuW(group, MF_STRING, mkdirFirstVariable + i, label.c_str()) != FALSE;
    }

    HMENU menu = variables;
    if (ready && button == nullptr)
    {
        menu = CreatePopupMenu();
        const auto addEditCommand = [menu](UINT command, int resource, bool enabled) {
            return AppendMenuW(menu, MF_STRING | (enabled ? MF_ENABLED : MF_GRAYED),
                               command, LoadMkdirMenuText(resource).c_str()) != FALSE;
        };
        ready = menu != NULL &&
                addEditCommand(mkdirUndo, IDS_MKDIR_EDIT_UNDO, SendMessageW(edit, EM_CANUNDO, 0, 0) != 0) &&
                AppendMenuW(menu, MF_SEPARATOR, 0, NULL) &&
                addEditCommand(mkdirCut, IDS_MENU_EDIT_CUT, selected) &&
                addEditCommand(mkdirCopy, IDS_MENU_EDIT_COPY, selected) &&
                addEditCommand(mkdirPaste, IDS_MENU_EDIT_PASTE, canPaste) &&
                addEditCommand(mkdirDelete, IDS_DELETE, selected) &&
                AppendMenuW(menu, MF_SEPARATOR, 0, NULL) &&
                addEditCommand(mkdirSelectAll, IDS_MENU_EDIT_SELECTALL, canSelectAll) &&
                AppendMenuW(menu, MF_SEPARATOR, 0, NULL) &&
                AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(variables),
                            LoadMkdirMenuText(IDS_MKDIR_INSERT_VARIABLE).c_str());
    }
    if (!ready)
    {
        if (menu != NULL && menu != variables)
            DestroyMenu(menu);
        DestroyMenu(variables);
        return false;
    }

    CMenuPopup popup;
    popup.SetTemplateMenu(menu);
    const DWORD command = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON | MENU_TRACK_NONOTIFY,
                                     point.x, point.y, dialog, button);
    DestroyMenu(menu);
    if (command == 0 || !IsWindow(edit))
        return true;

    SetFocus(edit);
    if (command >= mkdirFirstVariable && command < mkdirFirstVariable + _countof(MkdirVariables))
    {
        if (InsertMkdirVariable(edit, start, end, MkdirVariables[command - mkdirFirstVariable].Token))
            PostMessage(dialog, WM_USER_UPDATEMKDIRPREVIEW, 0, 0);
        else
            SalMessageBox(dialog, LoadStr(IDS_TOOLONGPATH), LoadStr(IDS_ERRORCREATINGDIR), MB_OK | MB_ICONEXCLAMATION);
        return true;
    }

    SendMessageW(edit, EM_SETSEL, start, end);
    switch (command)
    {
    case mkdirUndo: SendMessageW(edit, WM_UNDO, 0, 0); break;
    case mkdirCut: SendMessageW(edit, WM_CUT, 0, 0); break;
    case mkdirCopy: SendMessageW(edit, WM_COPY, 0, 0); break;
    case mkdirPaste: SendMessageW(edit, WM_PASTE, 0, 0); break;
    case mkdirDelete: SendMessageW(edit, WM_CLEAR, 0, 0); break;
    case mkdirSelectAll: SendMessageW(edit, EM_SETSEL, 0, -1); break;
    }
    return true;
}

LRESULT CALLBACK MkdirEditSubclass(HWND edit, UINT message, WPARAM wParam, LPARAM lParam,
                                  UINT_PTR subclassId, DWORD_PTR context)
{
    if (message == WM_NCDESTROY)
        RemoveWindowSubclass(edit, MkdirEditSubclass, subclassId);
    if (message == WM_RBUTTONUP || message == WM_CONTEXTMENU)
    {
        POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        if (message == WM_RBUTTONUP)
            ClientToScreen(edit, &point);
        else if (point.x == -1 && point.y == -1)
        {
            point = {0, 0};
            if (GetFocus() == edit)
                GetCaretPos(&point);
            ClientToScreen(edit, &point);
        }
        if (ShowMkdirEditMenu(reinterpret_cast<HWND>(context), edit, point))
            return 0;
    }
    return DefSubclassProc(edit, message, wParam, lParam);
}

bool ShiftMkdirDate(const SYSTEMTIME& date, int days, SYSTEMTIME& result)
{
    FILETIME fileTime;
    if (!SystemTimeToFileTime(&date, &fileTime))
        return false;
    ULARGE_INTEGER ticks;
    ticks.LowPart = fileTime.dwLowDateTime;
    ticks.HighPart = fileTime.dwHighDateTime;
    constexpr ULONGLONG ticksPerDay = 864000000000;
    if (days < 0)
        ticks.QuadPart -= static_cast<ULONGLONG>(-days) * ticksPerDay;
    else
        ticks.QuadPart += static_cast<ULONGLONG>(days) * ticksPerDay;
    fileTime = {ticks.LowPart, ticks.HighPart};
    return FileTimeToSystemTime(&fileTime, &result) != FALSE;
}

void FormatMkdirDate(const SYSTEMTIME& date, wchar_t (&value)[UNLEN + 1])
{
    swprintf_s(value, L"%04u-%02u-%02u", unsigned(date.wYear), unsigned(date.wMonth), unsigned(date.wDay));
}

int ReadMkdirVariable(std::wstring_view name, const SYSTEMTIME& now, wchar_t (&value)[UNLEN + 1],
                      const MkdirTemplateContext& context)
{
    const unsigned year = now.wYear;
    const unsigned month = now.wMonth;
    const unsigned day = now.wDay;
    const unsigned hour = now.wHour;
    const unsigned minute = now.wMinute;
    const unsigned second = now.wSecond;
    if (name == L"DATE")
        FormatMkdirDate(now, value);
    else if (name == L"YESTERDAY" || name == L"TOMORROW")
    {
        SYSTEMTIME shifted;
        if (!ShiftMkdirDate(now, name == L"YESTERDAY" ? -1 : 1, shifted))
            return IDS_MKDIR_TEMPLATE_VALUE;
        FormatMkdirDate(shifted, value);
    }
    else if (name == L"ISOYEAR" || name == L"ISOWEEK")
    {
        // An ISO week belongs to the year containing its Thursday.
        SYSTEMTIME thursday;
        if (!ShiftMkdirDate(now, 3 - (now.wDayOfWeek + 6) % 7, thursday))
            return IDS_MKDIR_TEMPLATE_VALUE;
        if (name == L"ISOYEAR")
            swprintf_s(value, L"%04u", unsigned(thursday.wYear));
        else
        {
            const SYSTEMTIME firstDay{thursday.wYear, 1, 0, 1, 0, 0, 0, 0};
            FILETIME start, end;
            if (!SystemTimeToFileTime(&firstDay, &start) || !SystemTimeToFileTime(&thursday, &end))
                return IDS_MKDIR_TEMPLATE_VALUE;
            ULARGE_INTEGER from, to;
            from.LowPart = start.dwLowDateTime;
            from.HighPart = start.dwHighDateTime;
            to.LowPart = end.dwLowDateTime;
            to.HighPart = end.dwHighDateTime;
            const auto week = static_cast<unsigned>((to.QuadPart - from.QuadPart) / 6048000000000ULL) + 1;
            swprintf_s(value, L"%02u", week);
        }
    }
    else if (name == L"Q")
        swprintf_s(value, L"%u", (month - 1) / 3 + 1);
    else if (name == L"MODDATE")
    {
        if (context.Modified.wYear == 0)
            return IDS_MKDIR_TEMPLATE_VALUE;
        FormatMkdirDate(context.Modified, value);
    }
    else if (name == L"FOLDER" || name == L"PARENT" || name == L"OTHERFOLDER" || name == L"BASENAME")
    {
        const std::wstring& text = name == L"FOLDER" ? context.Folder
                                   : name == L"PARENT" ? context.Parent
                                   : name == L"OTHERFOLDER" ? context.OtherFolder
                                                             : context.BaseName;
        if (text.empty() || text.size() >= _countof(value))
            return IDS_MKDIR_TEMPLATE_VALUE;
        wcscpy_s(value, text.c_str());
    }
    else if (name == L"TIME")
        swprintf_s(value, L"%02u-%02u-%02u", hour, minute, second);
    else if (name == L"YYYY")
        swprintf_s(value, L"%04u", year);
    else if (name == L"MONTHNAME" || name == L"DAYNAME")
    {
        // Windows numbers the day names from Monday, SYSTEMTIME from Sunday.
        const LCTYPE type = name == L"MONTHNAME" ? LOCALE_SMONTHNAME1 + month - 1
                                                : LOCALE_SDAYNAME1 + (now.wDayOfWeek + 6) % 7;
        if (GetLocaleInfoW(LOCALE_USER_DEFAULT, type, value, _countof(value)) == 0)
            return IDS_MKDIR_TEMPLATE_VALUE;
    }
    else if (name == L"USER" || name == L"PC")
    {
        DWORD length = _countof(value);
        const BOOL read = name == L"USER" ? GetUserNameW(value, &length)
                                         : GetComputerNameW(value, &length);
        if (!read)
            return IDS_MKDIR_TEMPLATE_VALUE;
    }
    else
    {
        const struct
        {
            std::wstring_view Name;
            unsigned Value;
        } parts[] = {{L"YY", year % 100}, {L"MM", month}, {L"DD", day},
                     {L"HH", hour}, {L"MIN", minute}, {L"SS", second}};
        for (const auto& part : parts)
        {
            if (name == part.Name)
            {
                swprintf_s(value, L"%02u", part.Value);
                return 0;
            }
        }
        return IDS_MKDIR_TEMPLATE_SYNTAX;
    }
    return 0;
}

int ResolveMkdirSequence(std::wstring& expanded, size_t position, const MkdirTemplateContext& context)
{
    if (context.Directory.empty())
        return IDS_MKDIR_TEMPLATE_VALUE;

    std::string normalized = SalWideToMultiBytePath(expanded.c_str(), CP_UTF8);
    SlashesToBackslashesAndRemoveDups(normalized.data());
    char* leaf = strrchr(normalized.data(), '\\');
    MakeValidFileName(leaf != nullptr ? leaf + 1 : normalized.data());
    std::wstring target = SalMultiByteToWidePath(normalized.c_str(), CP_UTF8);
    if (!SalGetFullNameW(target, nullptr, context.Directory.c_str(), nullptr, nullptr, FALSE))
        return IDS_MKDIR_SEQUENCE_ERROR;
    if (target.size() >= SAL_MAX_PATH)
        return IDS_TOOLONGPATH;
    size_t suffixEnd = expanded.size();
    while (suffixEnd > position + 3 && (expanded[suffixEnd - 1] <= L' ' || expanded[suffixEnd - 1] == L'.'))
        --suffixEnd;
    const auto suffixLength = suffixEnd - position - 3;
    if (suffixLength + 3 > target.size())
        return IDS_MKDIR_SEQUENCE_POSITION;
    const auto targetPosition = target.size() - suffixLength - 3;
    const auto leafStart = target.find_last_of(L'\\') + 1;
    if (leafStart > targetPosition)
        return IDS_MKDIR_SEQUENCE_POSITION;

    for (unsigned number = 1; number <= 999; ++number)
    {
        wchar_t digits[4];
        swprintf_s(digits, L"%03u", number);
        target.replace(targetPosition, 3, digits);
        const auto probe = target.size() >= MAX_PATH ? SalPathAddExtendedPrefixW(target.c_str()) : target;
        if (GetFileAttributesW(probe.c_str()) != INVALID_FILE_ATTRIBUTES)
            continue;
        const DWORD error = GetLastError();
        if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND)
            return IDS_MKDIR_SEQUENCE_ERROR;
        expanded.replace(position, 3, digits);
        return 0;
    }
    return IDS_MKDIR_SEQUENCE_ERROR;
}
}

int CMkdirDialog::ExpandTemplate(std::wstring_view input, const SYSTEMTIME& now, std::wstring& expanded,
                                const MkdirTemplateContext& context, bool resolveSequence)
{
    expanded.clear();
    size_t cursor = 0;
    size_t sequence = input.npos;
    while (cursor < input.size())
    {
        const size_t bracket = input.find_first_of(L"<>", cursor);
        expanded.append(input.substr(cursor, bracket == input.npos ? input.npos : bracket - cursor));
        if (bracket == input.npos)
            break;
        if (input[bracket] != L'<')
            return IDS_MKDIR_TEMPLATE_SYNTAX;
        const size_t end = input.find_first_of(L"<>", bracket + 1);
        if (end == input.npos || input[end] != L'>')
            return IDS_MKDIR_TEMPLATE_SYNTAX;

        const auto name = input.substr(bracket + 1, end - bracket - 1);
        if (name == L"SEQ3")
        {
            if (sequence != input.npos || input.find_first_of(L"/\\", end + 1) != input.npos)
                return IDS_MKDIR_SEQUENCE_POSITION;
            sequence = expanded.size();
            expanded += L"001";
            cursor = end + 1;
            continue;
        }
        wchar_t value[UNLEN + 1] = {};
        const int error = ReadMkdirVariable(name, now, value, context);
        if (error != 0)
            return error;
        const std::wstring_view replacement(value);
        // A value contributes name text and cannot introduce a new path component.
        if (replacement.empty() || replacement == L"." || replacement == L".." ||
            replacement.find_first_of(L"<>:\"/\\|?*") != replacement.npos ||
            std::any_of(replacement.begin(), replacement.end(), [](wchar_t ch) { return ch < L' '; }))
            return IDS_MKDIR_TEMPLATE_VALUE;
        expanded.append(replacement);
        if (expanded.size() >= SAL_MAX_PATH)
            return IDS_TOOLONGPATH;
        cursor = end + 1;
    }
    if (expanded.size() >= SAL_MAX_PATH)
        return IDS_TOOLONGPATH;
    return sequence != input.npos && resolveSequence ? ResolveMkdirSequence(expanded, sequence, context) : 0;
}

void CMkdirDialog::Validate(CTransferInfo& ti)
{
    ExpandedPath.clear();
    HWND combo;
    if (!ti.GetControl(combo, IDE_PATH))
        return;
    const HWND edit = ResolveComboEditControl(combo);
    const int length = GetWindowTextLengthW(edit);
    std::wstring input(static_cast<size_t>(length) + 1, L'\0');
    input.resize(GetWindowTextW(edit, input.data(), length + 1));
    if (input.find_first_of(L"<>") == input.npos)
        return;

    SYSTEMTIME now;
    GetLocalTime(&now);
    std::wstring expanded;
    int error = ExpandTemplate(input, now, expanded, TemplateContext);
    if (error == 0)
    {
        const int inputBytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, input.c_str(), -1, NULL, 0, NULL, NULL);
        const int expandedBytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, expanded.c_str(), -1, NULL, 0, NULL, NULL);
        if (inputBytes == 0 || expandedBytes == 0)
            error = IDS_PATHISINVALID;
        else if (inputBytes > PathBufSize || expandedBytes > PathBufSize)
            error = IDS_TOOLONGPATH;
        else
            ExpandedPath = SalWideToMultiBytePath(expanded.c_str(), CP_UTF8);
    }
    if (error != 0)
    {
        // A language pack from before template support may lack the new strings.
        HINSTANCE language = HLanguage;
        WCHAR firstCharacter[2];
        if ((error == IDS_MKDIR_TEMPLATE_SYNTAX || error == IDS_MKDIR_TEMPLATE_VALUE ||
             error == IDS_MKDIR_SEQUENCE_ERROR || error == IDS_MKDIR_SEQUENCE_POSITION) &&
            LoadStringW(language, error, firstCharacter, _countof(firstCharacter)) == 0)
            language = HInstance;
        SalMessageBox(HWindow, LoadStr(error, language), LoadStr(IDS_ERRORCREATINGDIR), MB_OK | MB_ICONEXCLAMATION);
        ti.ErrorOn(IDE_PATH);
    }
}

CMkdirDialog::CMkdirDialog(HWND parent, char* path, int pathBufSize, CTruncatedString* subject, char* history[], int historyCount,
                           const MkdirTemplateContext& context)
    : CCopyMoveDialog(parent, path, pathBufSize, LoadStr(IDS_CREATEDIRECTORY_TITLE), subject, IDD_CREATEDIRDIALOG, history, historyCount, FALSE),
      TemplateContext(context)
{
    ResID = IDD_COPYMOVEDIALOG_CB_BTSML;
}

void CMkdirDialog::SetPreviewText(const std::wstring& text)
{
    const bool show = !text.empty();
    const HWND combo = GetDlgItem(HWindow, IDE_PATH);
    if (show && Preview == nullptr)
    {
        Preview = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | SS_LEFTNOWORDWRAP | SS_NOPREFIX | SS_ENDELLIPSIS,
                                  0, 0, 0, 0, HWindow, nullptr, HInstance, nullptr);
        if (Preview == nullptr)
            return;
        SendMessageW(Preview, WM_SETFONT, SendMessageW(GetDlgItem(HWindow, IDS_SUBJECT), WM_GETFONT, 0, 0), FALSE);
    }
    if (show)
        SetWindowTextW(Preview, text.c_str());
    if (show == PreviewShown)
        return;

    RECT metrics = {0, 3, 0, 14};
    MapDialogRect(HWindow, &metrics);
    const int delta = show ? metrics.bottom : -metrics.bottom;
    constexpr UINT positionFlags = SWP_NOZORDER | SWP_NOACTIVATE;
    if (show)
    {
        RECT field;
        GetWindowRect(combo, &field);
        MapWindowPoints(HWND_DESKTOP, HWindow, reinterpret_cast<POINT*>(&field), 2);
        SetWindowPos(Preview, nullptr, field.left, field.bottom + metrics.top,
                     field.right - field.left, metrics.bottom - metrics.top, positionFlags);
    }
    else
        ShowWindow(Preview, SW_HIDE);

    for (int id : {IDOK, IDCANCEL, IDHELP})
    {
        const HWND button = GetDlgItem(HWindow, id);
        RECT bounds;
        GetWindowRect(button, &bounds);
        MapWindowPoints(HWND_DESKTOP, HWindow, reinterpret_cast<POINT*>(&bounds), 2);
        SetWindowPos(button, nullptr, bounds.left, bounds.top + delta, 0, 0, positionFlags | SWP_NOSIZE);
    }
    RECT bounds;
    GetWindowRect(HWindow, &bounds);
    SetWindowPos(HWindow, nullptr, 0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top + delta,
                 positionFlags | SWP_NOMOVE);
    PreviewShown = show;
    if (show)
        ShowWindow(Preview, SW_SHOWNA);
}

void CMkdirDialog::UpdatePreview()
{
    const HWND edit = ResolveComboEditControl(GetDlgItem(HWindow, IDE_PATH));
    const int length = GetWindowTextLengthW(edit);
    std::wstring input(static_cast<size_t>(length) + 1, L'\0');
    input.resize(GetWindowTextW(edit, input.data(), length + 1));
    SYSTEMTIME now;
    GetLocalTime(&now);
    SetPreviewText(GetMkdirPreviewText(input, now, TemplateContext));
}

INT_PTR CMkdirDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (uMsg == WM_USER_UPDATEMKDIRPREVIEW)
    {
        UpdatePreview();
        return TRUE;
    }
    const INT_PTR result = CCopyMoveDialog::DialogProc(uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        Preview = nullptr;
        PreviewShown = false;
        const HWND edit = ResolveComboEditControl(GetDlgItem(HWindow, IDE_PATH));
        SetWindowSubclass(edit, MkdirEditSubclass, 1, reinterpret_cast<DWORD_PTR>(HWindow));
        const auto tooltip = SalWideToMultiBytePath(LoadMkdirMenuText(IDS_MKDIR_INSERT_VARIABLE_TIP).c_str(), CP_UTF8);
        ChangeToArrowButton(HWindow, IDB_BROWSE, tooltip.c_str());
        VerticalAlignChildToChild(HWindow, IDB_BROWSE, IDE_PATH);
        UpdatePreview();
        break;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDB_BROWSE && HIWORD(wParam) == BN_CLICKED)
        {
            RECT button;
            if (GetWindowRect(GetDlgItem(HWindow, IDB_BROWSE), &button))
                ShowMkdirEditMenu(HWindow, ResolveComboEditControl(GetDlgItem(HWindow, IDE_PATH)),
                                  POINT{button.left, button.bottom}, &button);
            return TRUE;
        }
        if (LOWORD(wParam) == IDE_PATH &&
            (HIWORD(wParam) == CBN_EDITCHANGE || HIWORD(wParam) == CBN_SELCHANGE ||
             HIWORD(wParam) == CBN_SELENDOK || HIWORD(wParam) == CBN_CLOSEUP))
            // The combo may notify its parent before updating the edit field.
            PostMessage(HWindow, WM_USER_UPDATEMKDIRPREVIEW, 0, 0);
        break;
    }
    return result;
}

void CCopyMoveDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCopyMoveDialog::Transfer()");
    if (History != NULL)
    {
        HWND hWnd;
        if (ti.GetControl(hWnd, IDE_PATH))
        {
            if (ti.Type == ttDataToWindow)
            {
                LoadComboFromStdHistoryValues(hWnd, History, HistoryCount);
                SendMessage(hWnd, CB_LIMITTEXT, PathBufSize - 1, 0);
                SetControlTextUtf8(hWnd, Path);
            }
            else
            {
                GetControlTextUtf8(hWnd, Path, PathBufSize);
                AddValueToStdHistoryValues(History, HistoryCount, Path, FALSE);
            }
        }
    }
    else
    {
        ti.EditLine(IDE_PATH, Path, PathBufSize);
    }
}

INT_PTR
CCopyMoveDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        ElevationShieldShown = false;
        HWND hPath = GetDlgItem(HWindow, IDE_PATH);
        InstallWordBreakProc(hPath); // install WordBreakProc into the combobox
        PostMessage(HWindow, WM_USER_ENABLEPATHAUTOCOMPLETE, 0, 0);

        CreateKeyForwarder(HWindow, IDE_PATH); // so that we receive WM_USER_KEYDOWN
        if (DirectoryHelper)
        {
            ChangeToIconButton(HWindow, IDB_BROWSE, IDI_DIRECTORY);   // the button will have a folder icon and an arrow to the right
            VerticalAlignChildToChild(HWindow, IDB_BROWSE, IDE_PATH); // place the button precisely after the editline
        }

        SetWindowText(HWindow, Title);
        HWND hSubject = GetDlgItem(HWindow, IDS_SUBJECT);
        if (Subject->TruncateText(hSubject))
        {
            if (Subject->IsWide() && IsWindowUnicode(hSubject))
                SetWindowTextW(hSubject, Subject->GetW());
            else
                SetControlTextUtf8(hSubject, Subject->Get());
        }

        INT_PTR ret = CCommonDialog::DialogProc(uMsg, wParam, lParam);
        if (ElevationShield || ElevationShieldProbe)
            UpdateElevationShield();
        // umime vybirat pouze nazev bez tecky a pripony
        int selectionEnd = SelectionEnd;
        if (SelectionEndChars >= 0)
        {
            HWND combo = GetDlgItem(HWindow, IDE_PATH);
            if (combo != NULL)
            {
                HWND child = GetWindow(combo, GW_CHILD);
                while (child != NULL)
                {
                    char className[16];
                    if (GetClassName(child, className, (int)ARRAYSIZE(className)) > 0)
                    {
                        if (_stricmp(className, "Edit") == 0)
                            break;
                    }
                    child = GetWindow(child, GW_HWNDNEXT);
                }
                if (child != NULL && IsWindowUnicode(child))
                    selectionEnd = SelectionEndChars;
            }
        }
        PostMessage(GetDlgItem(HWindow, IDE_PATH), CB_SETEDITSEL, 0,
                    MAKELPARAM(0, selectionEnd));
        return FALSE;
    }

    case WM_COMMAND:
        // Re-evaluate the shield after the destination control processes its
        // edit or selection; the preview does not grant elevation by itself.
        if (ElevationShieldProbe && LOWORD(wParam) == IDE_PATH &&
            (HIWORD(wParam) == CBN_EDITCHANGE || HIWORD(wParam) == CBN_SELCHANGE || HIWORD(wParam) == EN_CHANGE))
            PostMessage(HWindow, WM_USER_UPDATEELEVATIONSHIELD, 0, 0);
        break;

    case WM_USER_UPDATEELEVATIONSHIELD:
        if (ElevationShieldProbe)
            UpdateElevationShield();
        return TRUE;

    case WM_USER_ENABLEPATHAUTOCOMPLETE:
    {
        EnablePathAutoComplete(GetDlgItem(HWindow, IDE_PATH), NameAutoCompleteMode);
        return 0;
    }


    case WM_USER_KEYDOWN:
    {
        BOOL processed = FALSE;
        if (DirectoryHelper)
        {
            processed = OnDirectoryKeyDown((DWORD)lParam, HWindow, IDE_PATH, PathBufSize,
                                           IDB_BROWSE, AllowChangeTarget);
            if (processed == DIRECTORY_KEY_CHANGE_TARGET)
            {
                EndDialog(HWindow, ID_CHANGE_SELECTED_TARGET_TAB);
                return TRUE;
            }
        }
        if (!processed)
            processed = OnKeyDownHandleSelectAll((DWORD)lParam, HWindow, IDE_PATH);
        SetWindowLongPtr(HWindow, DWLP_MSGRESULT, processed);
        return processed;
    }

    case WM_USER_BUTTON:
    {
        if (OnDirectoryButton(HWindow, IDE_PATH, PathBufSize, IDB_BROWSE, wParam, lParam,
                              AllowChangeTarget))
            EndDialog(HWindow, ID_CHANGE_SELECTED_TARGET_TAB);
        return 0;
    }

    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLORSTATIC:
    {
        LRESULT brush = 0;
        const bool handled = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
        DARKMODE_RETURN_IF_HANDLED(handled, brush);

        if (ShouldUseCopyMoveDarkPalette())
        {
            HWND ctrl = reinterpret_cast<HWND>(lParam);
            if (ctrl != NULL)
            {
                int ctrlId = GetDlgCtrlID(ctrl);
                switch (ctrlId)
                {
                case IDS_SUBJECT:
                case IDC_CM_STARTONIDLE:
                case IDC_CM_NEWER:
                case IDC_CM_SPEEDLIMIT:
                case IDC_CM_COPYATTRS:
                case IDC_CM_SECURITY:
                case IDC_CM_DIRTIME:
                case IDC_CM_IGNADS:
                case IDC_CM_EMPTY:
                case IDC_CM_NAMED:
                case IDC_CM_ADVANCED:
                case IDC_CM_TRANSFERMODE_LABEL:
                case IDC_CM_CONFLICTMODE_LABEL:
                case IDC_FILEMASK_HINT:
                case IDC_MORE:
                    return ApplyCopyMoveDialogColors(wParam, true);

                case IDE_CM_SPEEDLIMIT:
                case IDC_CM_NAMED_MASK:
                case IDC_CM_ADVANCED_INFO:
                case IDC_CM_TRANSFERMODE:
                case IDC_CM_CONFLICTMODE:
                    if (uMsg == WM_CTLCOLOREDIT)
                        return ApplyCopyMoveDialogColors(wParam, false);
                    break;
                }
            }
        }

        if (uMsg == WM_CTLCOLORSTATIC)
        {
            HWND ctrl = reinterpret_cast<HWND>(lParam);
            if (ctrl != NULL && GetDlgCtrlID(ctrl) == IDS_SUBJECT)
            {
                HDC hdc = reinterpret_cast<HDC>(wParam);
                if (hdc != NULL)
                {
                    const COLORREF background = DarkModeGetColors().background;
                    const COLORREF text = DarkModeGetColors().readableText;
                    SetTextColor(hdc, text);
                    SetBkColor(hdc, background);
                    SetBkMode(hdc, TRANSPARENT);
                    HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
                    return reinterpret_cast<INT_PTR>(dialogBrush);
                }
            }
        }
        if (handled)
            return brush;
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CEditNewFileDialog
//

CEditNewFileDialog::CEditNewFileDialog(HWND parent, char* path, int pathBufSize, CTruncatedString* subject, char* history[], int historyCount)
    : CCopyMoveDialog(parent, path, pathBufSize, LoadStr(IDS_EDITNEWFILE), subject, IDD_EDITNEWDIALOG, history, historyCount, FALSE)
{
    ResID = IDD_COPYMOVEDIALOG_CB_BTSML;
}

INT_PTR
CEditNewFileDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        ChangeToArrowButton(HWindow, IDB_BROWSE);
        VerticalAlignChildToChild(HWindow, IDB_BROWSE, IDE_PATH); // place the button precisely after the editline
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDB_BROWSE)
        {
            /* used by the export_mnu.py script which generates salmenu.mnu for the Translator
   keep synchronized with the InsertMenu() call below...
MENU_TEMPLATE_ITEM EditNewFileDialogMenu[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_EDITNEWFILE_SAVEASDEFAULT
  {MNTT_IT, IDS_EDITNEWFILE_REVERTDEFAULT
  {MNTT_PE, 0
};
*/
            HMENU hMenu = CreatePopupMenu();
            InsertMenu(hMenu, 0xFFFFFFFF, MF_BYCOMMAND | MF_STRING, 1, LoadStr(IDS_EDITNEWFILE_SAVEASDEFAULT));
            char buff[2 * MAX_PATH];
            wsprintf(buff, LoadStr(IDS_EDITNEWFILE_REVERTDEFAULT), LoadStr(IDS_EDITNEWFILE_DEFAULTNAME));
            InsertMenu(hMenu, 0xFFFFFFFF, MF_BYCOMMAND | MF_STRING, 2, buff);

            TPMPARAMS tpmPar;
            tpmPar.cbSize = sizeof(tpmPar);
            GetWindowRect((HWND)lParam, &tpmPar.rcExclude);
            DWORD cmd = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_RIGHTBUTTON, tpmPar.rcExclude.right, tpmPar.rcExclude.top,
                                         HWindow, &tpmPar);
            if (cmd == 1)
            {
                Configuration.UseEditNewFileDefault = TRUE;
                HWND edit = GetDlgItem(HWindow, IDE_PATH);
                if (edit != NULL)
                    GetControlTextUtf8(edit, Configuration.EditNewFileDefault, MAX_PATH);
            }
            if (cmd == 2)
            {
                Configuration.UseEditNewFileDefault = FALSE;
                Configuration.EditNewFileDefault[0] = 0;
            }
            return 0;
        }
        break;
    }
    }
    return CCopyMoveDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCopyMoveMoreDialog
//

// Shared atomic path read for Copy/Move and Unpack; never turn a shortened edit value into an I/O path.
static BOOL ReadUnpackDialogPath(HWND control, int capacity, std::string& path, int& errorTextID)
{
    path.clear();
    errorTextID = IDS_PATHISINVALID;
    if (capacity <= 0 || !IsWindow(control) || !IsWindowUnicode(control)) return FALSE;
    const int length = GetWindowTextLengthW(control);
    if (length >= SAL_MAX_PATH)
    {
        errorTextID = IDS_TOOLONGPATH;
        return FALSE;
    }
    std::vector<wchar_t> text((size_t)length + 1, L'\0');
    SetLastError(ERROR_SUCCESS);
    const int copied = GetWindowTextW(control, text.data(), (int)text.size());
    if (copied != length || (copied == 0 && GetLastError() != ERROR_SUCCESS) ||
        GetWindowTextLengthW(control) != copied) return FALSE;
    const std::wstring exact(text.data(), copied);
    std::string encoded = SalWideToMultiBytePath(exact.c_str(), CP_UTF8);
    if (SalMultiByteToWidePath(encoded.c_str(), CP_UTF8) != exact) return FALSE;
    if (encoded.size() >= (size_t)capacity)
    {
        errorTextID = IDS_TOOLONGPATH;
        return FALSE;
    }
    path.swap(encoded);
    return TRUE;
}

CCopyMoveMoreDialog::CCopyMoveMoreDialog(HWND parent, char* path, int pathBufSize, char* title,
                                         CTruncatedString* subject, DWORD helpID,
                                         char* history[], int historyCount, CCriteriaData* criteriaInOut,
                                         BOOL havePermissions, BOOL supportsADS,
                                         int* transferModeInOut,
                                         int* conflictModeInOut,
                                         int* operationSchedulingOverrideInOut,
                                         const std::vector<std::string>* targetPaths,
                                         BOOL allowChangeTarget, BOOL* keepBranchPathsInOut)
    : CCommonDialog(HLanguage,
                    targetPaths == NULL ? IDD_COPYMOVEMOREDIALOG : IDD_COPYTOSELECTEDDIRSDIALOG,
                    helpID, parent)
{
#ifndef _UNICODE
    UnicodeWnd = TRUE;
#endif
    if (history == NULL && targetPaths == NULL)
        TRACE_E("CCopyMoveMoreDialog without history is not supported.");

    Title = title;
    Subject = subject;
    Path = path;
    PathBufSize = pathBufSize;
    History = history;
    HistoryCount = historyCount;
    CriteriaInOut = criteriaInOut;
    Criteria = new CCriteriaData();
    *Criteria = *CriteriaInOut;
    Expanded = TRUE;
    HavePermissions = havePermissions;
    SupportsADS = supportsADS;
    TransferModeInOut = transferModeInOut;
    ConflictModeInOut = conflictModeInOut;
    OperationSchedulingOverrideInOut = operationSchedulingOverrideInOut;
    // Prefer the persisted Legacy wait choice from criteria defaults; fall back to
    // the current override so User-controlled Wait remains sticky across Storage-aware.
    LegacyWait = Criteria->StartOnIdle ||
                 (OperationSchedulingOverrideInOut != NULL &&
                  *OperationSchedulingOverrideInOut == COSO_WAIT_ALL);
    TargetPaths = targetPaths;
    AllowChangeTarget = allowChangeTarget;
    KeepBranchPathsInOut = keepBranchPathsInOut;
    KeepBranchPathsInOut = keepBranchPathsInOut;
    MoreButton = NULL;
}

CCopyMoveMoreDialog::~CCopyMoveMoreDialog()
{
    if (Criteria != NULL)
    {
        delete Criteria;
        Criteria = NULL;
    }
}

void CCopyMoveMoreDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCopyMoveMoreDialog::Transfer()");
    std::string target;
    if (ti.Type == ttDataFromWindow && TargetPaths == NULL)
    {
        HWND control;
        int errorTextID = IDS_PATHISINVALID;
        if (Path == NULL || !ti.GetControl(control, IDE_PATH) ||
            !ReadUnpackDialogPath(ResolveComboEditControl(control), PathBufSize, target, errorTextID))
        {
            if (ti.IsGood())
            {
                SalMessageBox(HWindow, LoadStr(errorTextID), LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDE_PATH);
            }
            return; // Do not approve a partial path or change history/options on failure.
        }
    }
    if (TargetPaths != NULL)
    {
        if (ti.Type == ttDataToWindow)
        {
            HWND targetList = GetDlgItem(HWindow, IDC_COPY_TARGETDIRS);
            SendMessage(targetList, LB_RESETCONTENT, 0, 0);
            for (std::vector<std::string>::const_iterator path = TargetPaths->begin();
                 path != TargetPaths->end(); ++path)
            {
                SendMessage(targetList, LB_ADDSTRING, 0, (LPARAM)path->c_str());
            }
        }
    }
    else if (History != NULL)
    {
        HWND hWnd;
        if (ti.GetControl(hWnd, IDE_PATH))
        {
            if (ti.Type == ttDataToWindow)
            {
                SendMessage(hWnd, CB_RESETCONTENT, 0, 0);
                for (int index = 0; index < HistoryCount; ++index)
                {
                    if (History[index] == NULL || History[index][0] == 0) continue;
                    const std::wstring item = SalMultiByteToWidePath(History[index], IsValidPathUtf8Text(History[index]) ? CP_UTF8 : CP_ACP);
                    if (!item.empty()) SendMessageW(hWnd, CB_ADDSTRING, 0, (LPARAM)item.c_str());
                }
                SendMessage(hWnd, CB_LIMITTEXT, PathBufSize > 0 ? PathBufSize - 1 : 0, 0);
                const std::wstring initial = SalMultiByteToWidePath(Path, IsValidPathUtf8Text(Path) ? CP_UTF8 : CP_ACP);
                SetWindowTextW(hWnd, initial.c_str());
            }
            else
            {
                memcpy(Path, target.c_str(), target.size() + 1);
                AddValueToStdHistoryValues(History, HistoryCount, Path, FALSE);
            }
        }
    }
    else
    {
        if (ti.Type == ttDataFromWindow)
            memcpy(Path, target.c_str(), target.size() + 1);
        else
        {
            HWND control;
            if (ti.GetControl(control, IDE_PATH))
            {
                const std::wstring initial = SalMultiByteToWidePath(Path, IsValidPathUtf8Text(Path) ? CP_UTF8 : CP_ACP);
                SetWindowTextW(control, initial.c_str());
            }
        }
    }
    if (KeepBranchPathsInOut != NULL)
        ti.CheckBox(IDC_BRANCH_KEEP_PATHS, *KeepBranchPathsInOut);
    TransferCriteriaControls(ti);
    if (TransferModeInOut != NULL)
    {
        HWND transferMode = GetDlgItem(HWindow, IDC_CM_TRANSFERMODE);
        if (ti.Type == ttDataToWindow)
        {
            SendMessage(transferMode, CB_RESETCONTENT, 0, 0);
            SendMessage(transferMode, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_COPYMOVE_PREFERRED_SEQUENTIAL));
            SendMessage(transferMode, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_COPYMOVE_PREFERRED_STORAGEAWARE));
            int mode = *TransferModeInOut;
            if (mode != CMS_SEQUENTIAL && mode != CMS_STORAGE_AWARE)
                mode = CMS_STORAGE_AWARE;
            SendMessage(transferMode, CB_SETCURSEL, mode, 0);
        }
        else
        {
            int mode = (int)SendMessage(transferMode, CB_GETCURSEL, 0, 0);
            *TransferModeInOut = mode == CMS_SEQUENTIAL ? CMS_SEQUENTIAL : CMS_STORAGE_AWARE;
            Criteria->TransferMode = *TransferModeInOut;
        }
    }
    if (OperationSchedulingOverrideInOut != NULL)
    {
        if (ti.Type == ttDataToWindow)
            UpdateTransferModeControls();
        else
        {
            int mode = TransferModeInOut != NULL ? *TransferModeInOut : CMS_SEQUENTIAL;
            if (mode == CMS_SEQUENTIAL)
                LegacyWait = IsDlgButtonChecked(HWindow, IDC_CM_STARTONIDLE) == BST_CHECKED;
            *OperationSchedulingOverrideInOut = CopyMoveGetSchedulingOverride(mode, LegacyWait);
            Criteria->StartOnIdle = LegacyWait;
        }
    }
    if (ConflictModeInOut != NULL)
    {
        HWND conflictMode = GetDlgItem(HWindow, IDC_CM_CONFLICTMODE);
        if (ti.Type == ttDataToWindow)
        {
            SendMessage(conflictMode, CB_RESETCONTENT, 0, 0);
            SendMessage(conflictMode, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_COPYMOVE_CONFLICT_CURRENT));
            SendMessage(conflictMode, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_COPYMOVE_CONFLICT_SCAN_AHEAD));
            int mode = *ConflictModeInOut;
            if (mode != CMCM_CURRENT && mode != CMCM_SCAN_AHEAD)
                mode = CMCM_CURRENT;
            SendMessage(conflictMode, CB_SETCURSEL, mode, 0);
        }
        else
        {
            int mode = (int)SendMessage(conflictMode, CB_GETCURSEL, 0, 0);
            *ConflictModeInOut = mode == CMCM_SCAN_AHEAD ? CMCM_SCAN_AHEAD : CMCM_CURRENT;
            Criteria->ConflictMode = *ConflictModeInOut;
        }
    }
}

BOOL GetSpeedLimit(int sel, char* speedLimitText, DWORD* returnSpeedLimit)
{
    if (sel >= 0 && sel <= 3)
    {
        __int64 speedLimit = 0;
        char* s = speedLimitText;
        while (*s != 0 && *s <= ' ')
            s++;
        while (*s >= '0' && *s <= '9')
        {
            speedLimit = 10 * speedLimit + (*s - '0');
            if (speedLimit - 1 > 0xFFFFFFFF)
                break;
            s++;
        }
        while (*s != 0 && *s <= ' ')
            s++;
        if (*s == 0)
        {
            switch (sel)
            {
            case 1:
                speedLimit *= 1024;
                break;
            case 2:
                speedLimit *= 1024 * 1024;
                break;
            case 3:
                speedLimit *= 1024 * 1024 * 1024;
                break;
            }
            if (speedLimit - 1 == 0xFFFFFFFF)
                speedLimit--; // treat 4GB as 0xFFFFFFFF, otherwise we cannot store the number
            if (speedLimit > 0 && speedLimit <= 0xFFFFFFFF)
            {
                if (returnSpeedLimit != NULL)
                    *returnSpeedLimit = (DWORD)speedLimit;
                return TRUE;
            }
        }
    }
    return FALSE;
}

void CCopyMoveMoreDialog::TransferCriteriaControls(CTransferInfo& ti)
{
    ti.CheckBox(IDC_CM_NEWER, Criteria->OverwriteOlder);
    ti.CheckBox(IDC_CM_SECURITY, Criteria->CopySecurity);
    ti.CheckBox(IDC_CM_COPYATTRS, Criteria->CopyAttrs);
    ti.CheckBox(IDC_CM_DIRTIME, Criteria->PreserveDirTime);
    ti.CheckBox(IDC_CM_IGNADS, Criteria->IgnoreADS);
    ti.CheckBox(IDC_CM_EMPTY, Criteria->SkipEmptyDirs);
    ti.CheckBox(IDC_CM_NAMED, Criteria->UseMasks);
    ti.CheckBox(IDC_CM_SPEEDLIMIT, Criteria->UseSpeedLimit);
    char masks[MAX_PATH];
    if (ti.Type == ttDataToWindow)
        strcpy(masks, Criteria->Masks.GetMasksString());
    ti.EditLine(IDC_CM_NAMED_MASK, masks, MAX_PATH - 1);
    if (ti.Type == ttDataFromWindow)
    {
        Criteria->Masks.SetMasksString(masks);
        int errpos = 0;
        // masks must go out in the Prepared state
        if (!Criteria->Masks.PrepareMasks(errpos)) // invalid mask, this shouldn't happen thanks to validation
            Criteria->UseMasks = FALSE;
        char dummy[200];
        Criteria->Advanced.GetAdvancedDescription(dummy, 200, Criteria->UseAdvanced);
        // Advanced must also be prepared
        Criteria->Advanced.PrepareForTest();

        if (Criteria->UseSpeedLimit)
        {
            int sel = (int)SendDlgItemMessage(HWindow, IDC_CM_SPEEDLIMITUNITS, CB_GETCURSEL, 0, 0);
            char speedLimitText[20];
            GetDlgItemText(HWindow, IDE_CM_SPEEDLIMIT, speedLimitText, 20);
            if (GetSpeedLimit(sel, speedLimitText, &Criteria->SpeedLimit))
                Configuration.LastUsedSpeedLimit = Criteria->SpeedLimit;
            else
                Criteria->UseSpeedLimit = FALSE;
        }
    }
    if (ti.Type == ttDataToWindow)
    {
        DWORD speedLimNum = Configuration.LastUsedSpeedLimit;
        if (Criteria->UseSpeedLimit)
            speedLimNum = Criteria->SpeedLimit;
        int speedLimUnits = 0;
        if (speedLimNum == 0xFFFFFFFF)
        {
            speedLimNum = 4;
            speedLimUnits = 3;
        }
        else
        {
            while (speedLimNum % 1024 == 0)
            {
                speedLimNum /= 1024;
                speedLimUnits++;
                if (speedLimNum == 0 || speedLimUnits > 3) // cannot happen, just for peace of mind
                {
                    TRACE_E("CCopyMoveMoreDialog::TransferCriteriaControls(): unexpected situation!");
                    speedLimNum = 4;
                    speedLimUnits = 3;
                    break;
                }
            }
        }

        HWND speedLimitUnits = GetDlgItem(HWindow, IDC_CM_SPEEDLIMITUNITS);
        SendMessage(speedLimitUnits, CB_RESETCONTENT, 0, 0);
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_B_per_s));
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_KB_per_s));
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_MB_per_s));
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_GB_per_s));
        SendMessage(speedLimitUnits, CB_SETCURSEL, speedLimUnits, 0);

        HWND speedLimit = GetDlgItem(HWindow, IDE_CM_SPEEDLIMIT);
        char num[20];
        sprintf(num, "%u", speedLimNum);
        SetWindowText(speedLimit, num);
        SendMessage(speedLimit, EM_LIMITTEXT, 19, 0);

        UpdateAdvancedText();
        EnableControls();
    }
}

void CCopyMoveMoreDialog::UpdateAdvancedText()
{
    char buff[200];
    BOOL dirty;
    Criteria->Advanced.GetAdvancedDescription(buff, 200, dirty);
    SetDlgItemText(HWindow, IDC_CM_ADVANCED_INFO, buff);
    EnableWindow(GetDlgItem(HWindow, IDC_CM_ADVANCED_INFO), dirty);
}

void CCopyMoveMoreDialog::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCopyMoveMoreDialog::Validate()");

    BOOL useSpeedLimit;
    ti.CheckBox(IDC_CM_SPEEDLIMIT, useSpeedLimit);
    if (useSpeedLimit)
    {
        int sel = (int)SendDlgItemMessage(HWindow, IDC_CM_SPEEDLIMITUNITS, CB_GETCURSEL, 0, 0);
        char speedLimitText[20];
        GetDlgItemText(HWindow, IDE_CM_SPEEDLIMIT, speedLimitText, 20);
        if (!GetSpeedLimit(sel, speedLimitText, NULL))
        {
            SalMessageBox(HWindow, LoadStr(IDS_SPEEDLIMITSIZE), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
            ti.ErrorOn(IDE_CM_SPEEDLIMIT);
            return;
        }
    }

    BOOL useMasks;
    ti.CheckBox(IDC_CM_NAMED, useMasks);
    if (useMasks)
    {
        char buf[MAX_PATH];
        ti.EditLine(IDC_CM_NAMED_MASK, buf, MAX_PATH - 1);
        CMaskGroup masks(buf);
        int errorPos;
        if (!masks.PrepareMasks(errorPos))
        {
            SalMessageBox(HWindow, LoadStr(IDS_INCORRECTSYNTAX), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
            SetFocus(GetDlgItem(HWindow, IDC_CM_NAMED_MASK));
            SendMessage(GetDlgItem(HWindow, IDC_CM_NAMED_MASK), EM_SETSEL, errorPos, errorPos + 1);
            ti.ErrorOn(IDC_CM_NAMED_MASK);
        }
    }
}

HDWP CCopyMoveMoreDialog::OffsetControl(HDWP hdwp, int id, int yOffset)
{
    HWND hCtrl = GetDlgItem(HWindow, id);
    RECT r;
    GetWindowRect(hCtrl, &r);
    ScreenToClient(HWindow, (LPPOINT)&r);

    hdwp = HANDLES(DeferWindowPos(hdwp, hCtrl, NULL, r.left, r.top + yOffset, 0, 0, SWP_NOSIZE | SWP_NOZORDER));
    return hdwp;
}

void CCopyMoveMoreDialog::SetOptionsButtonState(BOOL more)
{
    CheckDlgButton(HWindow, IDC_MORE, more ? BST_CHECKED : BST_UNCHECKED);

    // if the button is pressed (options expanded), it's not MORE but DROPDOWN (and vice versa)
    DWORD btnFlags = MoreButton->GetFlags();
    if (more)
    {
        btnFlags &= ~BTF_MORE;
        btnFlags |= BTF_DROPDOWN;
    }
    else
    {
        btnFlags |= BTF_MORE;
        btnFlags &= ~BTF_DROPDOWN;
    }
    MoreButton->SetFlags(btnFlags, TRUE);
}

void CCopyMoveMoreDialog::DisplayMore(BOOL more, BOOL fast)
{
    // hide the concealed controls so they are removed from the tab order
    int controls[] = {IDC_BRANCH_KEEP_PATHS, IDC_CM_NEWER, IDC_CM_STARTONIDLE, IDC_CM_TRANSFERMODE_LABEL, IDC_CM_TRANSFERMODE, IDC_CM_CONFLICTMODE_LABEL, IDC_CM_CONFLICTMODE, IDC_CM_SPEEDLIMIT, IDE_CM_SPEEDLIMIT,
                      IDC_CM_SPEEDLIMITUNITS, IDC_CM_SECURITY, IDC_CM_COPYATTRS,
                      IDC_CM_DIRTIME, IDC_CM_IGNADS, IDC_CM_EMPTY, IDC_CM_NAMED_MASK, IDC_CM_NAMED,
                      IDC_FILEMASK_HINT, IDC_CM_ADVANCED, IDC_CM_ADVANCED_INFO,
                      IDC_CM_SEPARATOR, -1};

    int wndHeight = OriginalHeight;
    if (!more)
        wndHeight -= SpacerHeight;
    SetWindowPos(HWindow, NULL, 0, 0, OriginalWidth, wndHeight,
                 SWP_NOZORDER | SWP_NOMOVE);

    HWND hFocus = GetFocus();
    int i;
    for (i = 0; controls[i] != -1; i++)
    {
        HWND hCtrl = GetDlgItem(HWindow, controls[i]);
        if (!more && hCtrl == hFocus)
        {
            SendMessage(HWindow, DM_SETDEFID, IDOK, 0);
            SetFocus(GetDlgItem(HWindow, TargetPaths == NULL ? IDE_PATH : IDC_COPY_TARGETDIRS));
        }
        ShowWindow(hCtrl, more && (controls[i] != IDC_BRANCH_KEEP_PATHS || KeepBranchPathsInOut != NULL) ? SW_SHOW : SW_HIDE);
    }

    int yOffset = more ? SpacerHeight : -SpacerHeight;

    HDWP hdwp = HANDLES(BeginDeferWindowPos(4));
    if (hdwp != NULL)
    {
        hdwp = OffsetControl(hdwp, IDOK, yOffset);
        hdwp = OffsetControl(hdwp, IDCANCEL, yOffset);
        hdwp = OffsetControl(hdwp, IDC_MORE, yOffset);
        hdwp = OffsetControl(hdwp, IDHELP, yOffset);
        HANDLES(EndDeferWindowPos(hdwp));
    }

    SetOptionsButtonState(more);

    if (!more && !fast) // fast is TRUE when the controls hold default values and don't need resetting
    {
        if (KeepBranchPathsInOut != NULL)
        {
            *KeepBranchPathsInOut = FALSE;
            CheckDlgButton(HWindow, IDC_BRANCH_KEEP_PATHS, BST_UNCHECKED);
        }
        Criteria->Reset();
        CTransferInfo ti(HWindow, ttDataToWindow);
        TransferCriteriaControls(ti);
    }
    Expanded = more;
}

void CCopyMoveMoreDialog::UpdateTransferModeControls()
{
    int mode = TransferModeInOut != NULL ?
                   (int)SendDlgItemMessage(HWindow, IDC_CM_TRANSFERMODE, CB_GETCURSEL, 0, 0) :
                   CMS_SEQUENTIAL;
    if (mode == CB_ERR)
        mode = *TransferModeInOut;
    BOOL userControlled = mode == CMS_SEQUENTIAL;
    EnableWindow(GetDlgItem(HWindow, IDC_CM_STARTONIDLE),
                 OperationSchedulingOverrideInOut != NULL && userControlled);
    // Storage-aware scheduling is shown as checked, but must not overwrite
    // the user's independent wait choice or become a wait-all override.
    CheckDlgButton(HWindow, IDC_CM_STARTONIDLE,
                   !userControlled || LegacyWait ? BST_CHECKED : BST_UNCHECKED);
}

void CCopyMoveMoreDialog::EnableControls()
{
    BOOL named = IsDlgButtonChecked(HWindow, IDC_CM_NAMED);
    EnableWindow(GetDlgItem(HWindow, IDC_CM_NAMED_MASK), named);
    BOOL speedLimit = IsDlgButtonChecked(HWindow, IDC_CM_SPEEDLIMIT);
    EnableWindow(GetDlgItem(HWindow, IDE_CM_SPEEDLIMIT), speedLimit);
    EnableWindow(GetDlgItem(HWindow, IDC_CM_SPEEDLIMITUNITS), speedLimit);
}

/*
BOOL
CCopyMoveMoreDialog::ManageHiddenShortcuts(const MSG *msg)
{
  if (msg->message == WM_SYSKEYDOWN)
  {
    BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    BOOL altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
    BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (!controlPressed && altPressed && !shiftPressed)
    {
      // if Alt+? is pressed and the Options section is collapsed, it's worth checking further
      if (!IsDlgButtonChecked(HWindow, IDC_FIND_GREP))
      {
        // try the hotkeys of the monitored controls
        int resID[] = {IDC_FIND_CONTAINING_TEXT, IDC_FIND_HEX, IDC_FIND_CASE,
                       IDC_FIND_WHOLE, IDC_FIND_REGULAR, -1}; // (terminate with -1)
                       int i;
        for (i = 0; resID[i] != -1; i++)
        {
          char key = GetControlHotKey(HWindow, resID[i]);
          if (key != 0 && (WPARAM)key == msg->wParam)
          {
            // expand the options section
            CheckDlgButton(HWindow, IDC_FIND_GREP, BST_CHECKED);
            SendMessage(HWindow, WM_COMMAND, MAKEWPARAM(IDC_FIND_GREP, BN_CLICKED), 0);
            return FALSE; // expanded, the rest is handled by IsDialogMessage after we return
          }
        }
      }
    }
  }
  return FALSE; // not our message
}
*/

// The expanded dialog uses the same live-path preview as the compact dialog.
void CCopyMoveMoreDialog::UpdateElevationShield()
{
    if (!ElevationShieldProbe)
        return;
    const HWND edit = ResolveComboEditControl(GetDlgItem(HWindow, IDE_PATH));
    const int length = GetWindowTextLengthW(edit);
    ElevationShieldShown = false;
    if (length > 0 && length < PathBufSize)
    {
        std::wstring text(static_cast<size_t>(length) + 1, L'\0');
        if (GetWindowTextW(edit, text.data(), length + 1) == length)
            ElevationShieldShown = ElevationShieldProbe(text.c_str(), ElevationShieldContext);
    }
    Button_SetElevationRequiredState(GetDlgItem(HWindow, IDOK), ElevationShieldShown);
}

INT_PTR
CCopyMoveMoreDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        if (TargetPaths == NULL)
        {
            HWND hPath = GetDlgItem(HWindow, IDE_PATH);
            InstallWordBreakProc(hPath); // install WordBreakProc into the combobox
            PostMessage(HWindow, WM_USER_ENABLEPATHAUTOCOMPLETE, 0, 0);
        }

        SetDlgItemText(HWindow, IDC_BRANCH_KEEP_PATHS, LoadStr(IDS_BRANCH_KEEP_PATHS));
        ShowWindow(GetDlgItem(HWindow, IDC_BRANCH_KEEP_PATHS), KeepBranchPathsInOut != NULL ? SW_SHOW : SW_HIDE);
        UpdateTransferModeControls();
        EnableWindow(GetDlgItem(HWindow, IDC_CM_SECURITY), HavePermissions);
        EnableWindow(GetDlgItem(HWindow, IDC_CM_IGNADS), SupportsADS);

        MoreButton = new CButton(HWindow, IDC_MORE, BTF_MORE | BTF_CHECKBOX);
        SetOptionsButtonState(TRUE);

        if (TargetPaths == NULL)
        {
            CreateKeyForwarder(HWindow, IDE_PATH); // so that we receive WM_USER_KEYDOWN
            ChangeToIconButton(HWindow, IDB_BROWSE, IDI_DIRECTORY); // the button will have a folder icon and an arrow to the right
        }

        CHyperLink* hl = new CHyperLink(HWindow, IDC_FILEMASK_HINT, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_MASKS_HINT));

        SetWindowText(HWindow, Title);
        HWND hSubject = GetDlgItem(HWindow, IDS_SUBJECT);
        if (Subject->TruncateText(hSubject))
        {
            char buff[MAX_PATH];
            lstrcpyn(buff, Subject->Get(), MAX_PATH - 1);
            DuplicateAmpersands(buff, MAX_PATH - 1, TRUE);
            SetWindowText(hSubject, buff);
        }

        // now we are at full size => measure the dialog
        RECT r;
        GetWindowRect(HWindow, &r);
        OriginalWidth = r.right - r.left;
        OriginalHeight = r.bottom - r.top;
        // original button positions
        GetWindowRect(GetDlgItem(HWindow, IDOK), &r);
        ScreenToClient(HWindow, (LPPOINT)&r);
        OriginalButtonsY = r.top;
        // separator height
        GetWindowRect(GetDlgItem(HWindow, IDC_CM_SPACER), &r);
        SpacerHeight = r.bottom - r.top;

        if (!Criteria->IsDirty() && KeepBranchPathsInOut == NULL)
            DisplayMore(FALSE, TRUE);
        const INT_PTR result = CCommonDialog::DialogProc(uMsg, wParam, lParam);
        UpdateElevationShield();
        return result;
    }

    case WM_USER_UPDATEELEVATIONSHIELD:
        UpdateElevationShield();
        return TRUE;

    case WM_USER_ENABLEPATHAUTOCOMPLETE:
    {
        if (TargetPaths == NULL)
            EnablePathAutoComplete(GetDlgItem(HWindow, IDE_PATH), FALSE);
        return 0;
    }


    case WM_USER_KEYDOWN:
    {
        if (TargetPaths != NULL)
            return 0;
        DWORD processed = OnDirectoryKeyDown((DWORD)lParam, HWindow, IDE_PATH, PathBufSize,
                                             IDB_BROWSE, AllowChangeTarget);
        if (processed == DIRECTORY_KEY_CHANGE_TARGET)
        {
            EndDialog(HWindow, ID_CHANGE_SELECTED_TARGET_TAB);
            return TRUE;
        }
        if (!processed)
            processed = OnKeyDownHandleSelectAll((DWORD)lParam, HWindow, IDE_PATH);
        SetWindowLongPtr(HWindow, DWLP_MSGRESULT, processed);
        return processed;
    }

    case WM_USER_BUTTON:
    {
        if (TargetPaths == NULL)
        {
            if (OnDirectoryButton(HWindow, IDE_PATH, PathBufSize, IDB_BROWSE, wParam, lParam,
                                  AllowChangeTarget))
                EndDialog(HWindow, ID_CHANGE_SELECTED_TARGET_TAB);
        }
        return 0;
    }

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    {
        LRESULT brush = 0;
        const bool handled = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
        DARKMODE_RETURN_IF_HANDLED(handled, brush);

        if (ShouldUseCopyMoveDarkPalette())
        {
            HWND ctrl = reinterpret_cast<HWND>(lParam);
            if (ctrl != NULL)
            {
                int ctrlId = GetDlgCtrlID(ctrl);
                switch (ctrlId)
                {
                case IDS_SUBJECT:
                case IDC_CM_STARTONIDLE:
                case IDC_CM_NEWER:
                case IDC_CM_SPEEDLIMIT:
                case IDC_CM_COPYATTRS:
                case IDC_CM_SECURITY:
                case IDC_CM_DIRTIME:
                case IDC_BRANCH_KEEP_PATHS:
                case IDC_CM_IGNADS:
                case IDC_CM_EMPTY:
                case IDC_CM_NAMED:
                case IDC_CM_ADVANCED:
                case IDC_CM_TRANSFERMODE_LABEL:
                case IDC_CM_CONFLICTMODE_LABEL:
                case IDC_FILEMASK_HINT:
                case IDC_MORE:
                    return ApplyCopyMoveDialogColors(wParam, true);

                case IDE_CM_SPEEDLIMIT:
                case IDC_CM_NAMED_MASK:
                case IDC_CM_ADVANCED_INFO:
                case IDC_CM_TRANSFERMODE:
                case IDC_CM_CONFLICTMODE:
                    if (uMsg == WM_CTLCOLOREDIT)
                        return ApplyCopyMoveDialogColors(wParam, false);
                    break;
                }
            }
        }
        if (handled)
            return brush;
        break;
    }

    case WM_USER_BUTTONDROPDOWN:
    {
        if (LOWORD(wParam) == IDC_MORE)
        {
            HWND hCtrl = GetDlgItem(HWindow, (int)wParam);
            RECT r;
            GetWindowRect(hCtrl, &r);

            CMenuPopup* popup = new CMenuPopup;
            if (popup != NULL)
            {
                /* used by the export_mnu.py script which generates salmenu.mnu for the Translator
   keep synchronized with the InsertItem() call below...
MENU_TEMPLATE_ITEM CopyMoveMoreDialogMenu[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_COPYMOVE_RESETHIDE
  {MNTT_IT, IDS_COPYMOVE_SAVEASDEF
  {MNTT_IT, IDS_COPYMOVE_RESETDEFS
  {MNTT_PE, 0
};
*/
                MENU_ITEM_INFO mii;
                mii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID;
                mii.Type = MENU_TYPE_STRING;

                mii.String = LoadStr(IDS_COPYMOVE_RESETHIDE);
                mii.ID = 1;
                popup->InsertItem(-1, TRUE, &mii);

                mii.String = LoadStr(IDS_COPYMOVE_SAVEASDEF);
                mii.ID = 2;
                popup->InsertItem(-1, TRUE, &mii);

                mii.String = LoadStr(IDS_COPYMOVE_RESETDEFS);
                mii.ID = 3;
                popup->InsertItem(-1, TRUE, &mii);

                BOOL selectMenuItem = LOWORD(lParam);
                DWORD flags = MENU_TRACK_RETURNCMD;
                if (selectMenuItem)
                {
                    popup->SetSelectedItemIndex(0);
                    flags |= MENU_TRACK_SELECT;
                }
                int menuCommand = popup->Track(flags, r.left, r.bottom, HWindow, &r);
                switch (menuCommand)
                {
                case 1: // Reset and hide options
                {
                    // clear the dialog, including transfer/conflict/wait controls
                    Criteria->Reset();
                    if (TransferModeInOut != NULL)
                    {
                        int mode = Configuration.CopyMoveScheduling == CMTP_KEEP_LAST
                                       ? Configuration.CopyMoveLastTransferMode
                                       : Configuration.CopyMoveScheduling;
                        if (mode != CMS_SEQUENTIAL && mode != CMS_STORAGE_AWARE)
                            mode = CMS_STORAGE_AWARE;
                        *TransferModeInOut = mode;
                        Criteria->TransferMode = mode;
                    }
                    if (ConflictModeInOut != NULL)
                    {
                        int mode = Configuration.CopyMoveConflictPreference == CMCP_KEEP_LAST
                                       ? Configuration.CopyMoveLastConflictMode
                                       : Configuration.CopyMoveConflictPreference;
                        if (mode != CMCM_CURRENT && mode != CMCM_SCAN_AHEAD)
                            mode = CMCM_CURRENT;
                        *ConflictModeInOut = mode;
                        Criteria->ConflictMode = mode;
                    }
                    LegacyWait = TransferModeInOut != NULL && *TransferModeInOut == CMS_SEQUENTIAL;
                    Criteria->StartOnIdle = LegacyWait;
                    if (OperationSchedulingOverrideInOut != NULL)
                    {
                        int mode = TransferModeInOut != NULL ? *TransferModeInOut : CMS_STORAGE_AWARE;
                        *OperationSchedulingOverrideInOut = CopyMoveGetSchedulingOverride(mode, LegacyWait);
                    }
                    TransferData(ttDataToWindow);
                    PostMessage(HWindow, WM_COMMAND, MAKELPARAM(IDC_MORE, BN_CLICKED), 0);
                    break;
                }

                case 2: // Save options as defaults
                {
                    // to save the options, they must pass validation
                    if (ValidateData())
                    {
                        if (TransferData(ttDataFromWindow))
                        {
                            if (Criteria->IsDirty())
                            {
                                // Transfer/conflict/wait are part of dialog defaults from now on
                                Criteria->HasSchedulingDefaults = TRUE;
                                CopyMoveOptions.Set(Criteria); // save the new default
                            }
                            else
                                CopyMoveOptions.Set(NULL);
                        }
                    }
                    break;
                }

                case 3: // Reset options and defaults
                {
                    CopyMoveOptions.Set(NULL);

                    // clear the dialog, including transfer/conflict/wait controls
                    Criteria->Reset();
                    if (TransferModeInOut != NULL)
                    {
                        int mode = Configuration.CopyMoveScheduling == CMTP_KEEP_LAST
                                       ? Configuration.CopyMoveLastTransferMode
                                       : Configuration.CopyMoveScheduling;
                        if (mode != CMS_SEQUENTIAL && mode != CMS_STORAGE_AWARE)
                            mode = CMS_STORAGE_AWARE;
                        *TransferModeInOut = mode;
                        Criteria->TransferMode = mode;
                    }
                    if (ConflictModeInOut != NULL)
                    {
                        int mode = Configuration.CopyMoveConflictPreference == CMCP_KEEP_LAST
                                       ? Configuration.CopyMoveLastConflictMode
                                       : Configuration.CopyMoveConflictPreference;
                        if (mode != CMCM_CURRENT && mode != CMCM_SCAN_AHEAD)
                            mode = CMCM_CURRENT;
                        *ConflictModeInOut = mode;
                        Criteria->ConflictMode = mode;
                    }
                    LegacyWait = TransferModeInOut != NULL && *TransferModeInOut == CMS_SEQUENTIAL;
                    Criteria->StartOnIdle = LegacyWait;
                    if (OperationSchedulingOverrideInOut != NULL)
                    {
                        int mode = TransferModeInOut != NULL ? *TransferModeInOut : CMS_STORAGE_AWARE;
                        *OperationSchedulingOverrideInOut = CopyMoveGetSchedulingOverride(mode, LegacyWait);
                    }
                    TransferData(ttDataToWindow);
                    break;
                }
                }
                delete popup;
            }
        }
        break;
    }

    case WM_COMMAND:
    {
        // Keep the expanded dialog's shield in sync with the current target.
        if (ElevationShieldProbe && LOWORD(wParam) == IDE_PATH &&
            (HIWORD(wParam) == CBN_EDITCHANGE || HIWORD(wParam) == CBN_SELCHANGE || HIWORD(wParam) == EN_CHANGE))
            PostMessage(HWindow, WM_USER_UPDATEELEVATIONSHIELD, 0, 0);
        if (LOWORD(wParam) == IDC_CM_TRANSFERMODE && HIWORD(wParam) == CBN_SELCHANGE)
        {
            UpdateTransferModeControls();
            return 0;
        }
        if (HIWORD(wParam) == BN_CLICKED)
        {
            if (LOWORD(wParam) == IDC_CM_STARTONIDLE &&
                IsWindowEnabled(GetDlgItem(HWindow, IDC_CM_STARTONIDLE)))
                LegacyWait = IsDlgButtonChecked(HWindow, IDC_CM_STARTONIDLE) == BST_CHECKED;
            switch (LOWORD(wParam))
            {
            case IDC_CM_STARTONIDLE:
            case IDC_CM_NEWER:
            case IDC_CM_SPEEDLIMIT:
            case IDC_CM_COPYATTRS:
            case IDC_CM_SECURITY:
            case IDC_CM_DIRTIME:
            case IDC_CM_IGNADS:
            case IDC_CM_EMPTY:
            case IDC_CM_NAMED:
            case IDC_CM_ADVANCED:
            {
                if (!Expanded)
                    DisplayMore(TRUE, FALSE);
                break;
            }
            }

            EnableControls();

            // if the user clicked at the mask enabling checkbox, they probably want to edit it
            if (LOWORD(wParam) == IDC_CM_NAMED)
            {
                if (IsDlgButtonChecked(HWindow, IDC_CM_NAMED))
                    SendMessage(HWindow, WM_NEXTDLGCTL, FALSE, FALSE); // focus to the mask
                else
                    SetDlgItemText(HWindow, IDC_CM_NAMED_MASK, "*.*"); // default value for the mask
            }

            // if the user clicked at the speed-limit checkbox, they probably want to edit it
            if (LOWORD(wParam) == IDC_CM_SPEEDLIMIT)
            {
                if (IsDlgButtonChecked(HWindow, IDC_CM_SPEEDLIMIT))
                    SendMessage(HWindow, WM_NEXTDLGCTL, FALSE, FALSE); // focus to the editbox
            }

            if (LOWORD(wParam) == IDC_MORE)
            {
                DisplayMore(!Expanded, FALSE);
                return 0;
            }

            if (LOWORD(wParam) == IDC_CM_ADVANCED)
            {
                CFilterCriteriaDialog dlg(HWindow, &Criteria->Advanced, FALSE);
                if (dlg.Execute() == IDOK)
                    UpdateAdvancedText();
                return 0;
            }

            if (LOWORD(wParam) == IDOK)
            {
                // custom OK handling -- we need to propagate Criteria out
                if (!ValidateData() ||
                    !TransferData(ttDataFromWindow))
                    return TRUE;
                *CriteriaInOut = *Criteria;
                EndDialog(HWindow, wParam);
                return TRUE;
            }
        }
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CChangeDirDlg
//

CChangeDirDlg::CChangeDirDlg(HWND parent, char* path, BOOL* sendDirectlyToPlugin) : CCommonDialog(HLanguage, IDD_CHANGEDIR, IDD_CHANGEDIR, parent)
{
#ifndef _UNICODE
    UnicodeWnd = TRUE; // keep Unicode text from the combo edit (emoji/CJK/etc.) lossless
#endif // _UNICODE
    Path = path;
    SendDirectlyToPlugin = sendDirectlyToPlugin;
}

void CChangeDirDlg::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CChangeDirDlg::Transfer()");
    char** history = Configuration.ChangeDirHistory;
    HWND hWnd;
    if (ti.GetControl(hWnd, IDE_PATH))
    {
        if (ti.Type == ttDataToWindow)
        {
            LoadComboFromStdHistoryValues(hWnd, history, CHANGEDIR_HISTORY_SIZE);
            SendMessage(hWnd, CB_LIMITTEXT, SAL_MAX_PATH - 1, 0);
            SetControlTextUtf8(hWnd, Path);
        }
        else
        {
            GetControlTextUtf8(hWnd, Path, SAL_MAX_PATH);
            AddValueToStdHistoryValues(history, CHANGEDIR_HISTORY_SIZE, Path, FALSE);
        }
    }
    if (SendDirectlyToPlugin != NULL)
        ti.CheckBox(IDC_SENDDIRECTTOPLG, *SendDirectlyToPlugin);
}

INT_PTR
CChangeDirDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CChangeDirDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        HWND hPath = GetDlgItem(HWindow, IDE_PATH);
        if (SendDirectlyToPlugin == NULL)
            EnableWindow(GetDlgItem(HWindow, IDC_SENDDIRECTTOPLG), FALSE);
        InstallWordBreakProc(hPath);           // install WordBreakProc into the combobox
        CreateKeyForwarder(HWindow, IDE_PATH); // so that we receive WM_USER_KEYDOWN
        ChangeToIconButton(HWindow, IDB_BROWSE, IDI_DIRECTORY); // the button will have a folder icon and an arrow to the right

        CHyperLink* hl = new CHyperLink(HWindow, IDC_CHANGEDIR_HINT, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_CHANGEDIR_HINT));

        INT_PTR ret = CCommonDialog::DialogProc(uMsg, wParam, lParam);
        PostMessage(HWindow, WM_USER_ENABLEPATHAUTOCOMPLETE, 0, 0);
        return ret;
    }

    case WM_USER_ENABLEPATHAUTOCOMPLETE:
    {
        EnablePathAutoComplete(GetDlgItem(HWindow, IDE_PATH), FALSE);
        return 0;
    }

    case WM_USER_KEYDOWN:
    {
        BOOL processed = OnDirectoryKeyDown((DWORD)lParam, HWindow, IDE_PATH, SAL_MAX_PATH, IDB_BROWSE);
        if (!processed)
            processed = OnKeyDownHandleSelectAll((DWORD)lParam, HWindow, IDE_PATH);
        SetWindowLongPtr(HWindow, DWLP_MSGRESULT, processed);
        return processed;
    }

    case WM_USER_BUTTON:
    {
        OnDirectoryButton(HWindow, IDE_PATH, SAL_MAX_PATH, IDB_BROWSE, wParam, lParam);
        return 0;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CDriveInfo
//

CDriveInfo::CDriveInfo(HWND parent, const char* path, CObjectOrigin origin)
    : CCommonDialog(HLanguage, IDD_DRIVEINFO, IDD_DRIVEINFO, parent, origin)
{
    lstrcpyn(VolumePath, path, MAX_PATH);
    OldVolumeName[0] = 0;
    HDriveIcon = NULL;
}

void CDriveInfo::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CDriveInfo::Validate()");
    HWND edit;
    if (ti.GetControl(edit, IDE_VOLNAME) && ti.Type == ttDataFromWindow)
    {
        char newName[MAX_PATH];
        GetControlTextUtf8(edit, newName, MAX_PATH);

        if (strcmp(OldVolumeName, newName) != 0)
        {
            char volumePathWithBackslash[MAX_PATH];
            lstrcpyn(volumePathWithBackslash, VolumePath, MAX_PATH);
            SalPathAddBackslash(volumePathWithBackslash, MAX_PATH);
            BOOL handsOffLeft = SalPathIsPrefix(volumePathWithBackslash, MainWindow->LeftPanel->GetPath());
            BOOL handsOffRight = SalPathIsPrefix(volumePathWithBackslash, MainWindow->RightPanel->GetPath());
            if (handsOffLeft)
                MainWindow->LeftPanel->HandsOff(TRUE);
            if (handsOffRight)
                MainWindow->RightPanel->HandsOff(TRUE);
            //      SAD_SetUACParentWindow(HWindow);
            //      BOOL res = SAD_SetVolumeLabel(volumePathWithBackslash, newName);
            //      DWORD err = SAD_GetLastError();
            BOOL res = SetVolumeLabel(volumePathWithBackslash, newName);
            DWORD err = GetLastError();
            if (handsOffLeft)
                MainWindow->LeftPanel->HandsOff(FALSE);
            if (handsOffRight)
                MainWindow->RightPanel->HandsOff(FALSE);
            if (!res)
            {
                char buf[MAX_PATH + 100];
                sprintf(buf, LoadStr(IDS_UNABLETOCHANGEDRIVELABEL), GetErrorText(err));
                SalMessageBox(HWindow, buf, LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDE_VOLNAME);
            }
        }
    }
}

void CDriveInfo::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CDriveInfo::Transfer()");
    if (ti.Type == ttDataToWindow)
    {
        BOOL err;
        //---  GetVolumeInformation
        char volumeName[1000]; // later used as a buffer
        char buff[300];
        char volumePathWithBackslash[MAX_PATH];
        DWORD volumeSerialNumber;
        DWORD maximumComponentLength;
        DWORD fileSystemFlags;
        char fileSystemNameBuffer[100];
        char junctionOrSymlinkTgt[MAX_PATH];
        int linkType;
        err = (MyGetVolumeInformation(VolumePath, volumePathWithBackslash, junctionOrSymlinkTgt, &linkType,
                                      volumeName, 200, &volumeSerialNumber, &maximumComponentLength,
                                      &fileSystemFlags, fileSystemNameBuffer, 100) == 0);
        lstrcpyn(VolumePath, volumePathWithBackslash, MAX_PATH);
        SalPathAddBackslash(volumePathWithBackslash, MAX_PATH);
        //---  GetVolumeInformation - display
        if (!err)
        {
            SetWindowText(GetDlgItem(HWindow, IDE_VOLNAME), volumeName);
            strcpy(OldVolumeName, volumeName);

            char mountPoint[MAX_PATH];
            char guidPath[MAX_PATH];
            mountPoint[0] = 0;
            guidPath[0] = 0;
            if (GetResolvedPathMountPointAndGUID(VolumePath, mountPoint, guidPath))
            {
                SetWindowText(GetDlgItem(HWindow, IDT_MOUNTPOINT), mountPoint);
                SetWindowText(GetDlgItem(HWindow, IDT_GUIDPATH), guidPath);
            }

            strcpy(volumeName, VolumePath);
            if (volumeName[strlen(volumeName) - 1] == '\\')
                volumeName[strlen(volumeName) - 1] = 0; // shortened by the last character ('\\')
            sprintf(buff, "(%s) ", volumeName);
            GetWindowText(HWindow, buff + strlen(buff), 100);

            SetWindowText(HWindow, buff);

            sprintf(volumeName, "%04X-%04X", HIWORD(volumeSerialNumber), LOWORD(volumeSerialNumber));
            SetWindowText(GetDlgItem(HWindow, IDT_VOLSERNUM), volumeName);

            strcpy(volumeName, (maximumComponentLength > 100) ? LoadStr(IDS_INFODLGYES) : LoadStr(IDS_INFODLGNO));
            SetWindowText(GetDlgItem(HWindow, IDT_LONGNAMES), volumeName);

            volumeName[0] = 0;
            BOOL first = TRUE;
            if (fileSystemFlags & FS_CASE_IS_PRESERVED)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG1));
                first = FALSE;
            }
            if (fileSystemFlags & FS_CASE_SENSITIVE)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG2));
                first = FALSE;
            }
            if (fileSystemFlags & FS_UNICODE_STORED_ON_DISK)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG3));
                first = FALSE;
            }
            if (fileSystemFlags & FS_PERSISTENT_ACLS)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG4));
                first = FALSE;
            }
            if (fileSystemFlags & FS_FILE_COMPRESSION)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG5));
                first = FALSE;
            }
            if (fileSystemFlags & FS_VOL_IS_COMPRESSED)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG6));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_NAMED_STREAMS)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG7));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_READ_ONLY_VOLUME)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG8));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_SUPPORTS_ENCRYPTION)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG9));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_SUPPORTS_OBJECT_IDS)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG10));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_SUPPORTS_REPARSE_POINTS)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG11));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_SUPPORTS_SPARSE_FILES)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG12));
                first = FALSE;
            }
            if (fileSystemFlags & FILE_VOLUME_QUOTAS)
            {
                if (!first)
                    strcat(volumeName, ", ");
                strcat(volumeName, LoadStr(IDS_INFODLGFLAG13));
                first = FALSE;
            }
            SetWindowText(GetDlgItem(HWindow, IDT_FILESYSTEMFLAGS), volumeName);

            SetWindowText(GetDlgItem(HWindow, IDT_FILESYSTEMNAME), fileSystemNameBuffer);
        }
        //---  GetDiskFreeSpace
        DWORD sectorsPerCluster;
        DWORD bytesPerSector;
        DWORD numberOfFreeClusters;
        DWORD totalNumberOfClusters;
        err = (MyGetDiskFreeSpace(volumePathWithBackslash, &sectorsPerCluster,
                                  &bytesPerSector, &numberOfFreeClusters, &totalNumberOfClusters) == 0);

        CQuadWord diskTotalBytes = CQuadWord(-1, -1), diskFreeBytes;
        ULARGE_INTEGER availBytes, totalBytes, freeBytes;
        if (GetDiskFreeSpaceEx(volumePathWithBackslash, &availBytes, &totalBytes, &freeBytes))
        {
            diskTotalBytes.Value = (unsigned __int64)totalBytes.QuadPart;
            diskFreeBytes.Value = (unsigned __int64)availBytes.QuadPart;
        }
        if (diskTotalBytes == CQuadWord(-1, -1) && !err)
        {
            diskTotalBytes = CQuadWord(bytesPerSector, 0) * CQuadWord(sectorsPerCluster, 0) *
                             CQuadWord(totalNumberOfClusters, 0);
            diskFreeBytes = CQuadWord(bytesPerSector, 0) * CQuadWord(sectorsPerCluster, 0) *
                            CQuadWord(numberOfFreeClusters, 0);
        }
        //---  GetDiskFreeSpace - display
        if (!err)
        {
            NumberToStr(volumeName, CQuadWord(sectorsPerCluster, 0));
            SetWindowText(GetDlgItem(HWindow, IDT_SPC), volumeName);

            NumberToStr(volumeName, CQuadWord(bytesPerSector, 0));
            SetWindowText(GetDlgItem(HWindow, IDT_BPS), volumeName);

            if (CQuadWord(bytesPerSector, 0) * CQuadWord(sectorsPerCluster, 0) != CQuadWord(0, 0))
                NumberToStr(volumeName, diskTotalBytes / (CQuadWord(bytesPerSector, 0) * CQuadWord(sectorsPerCluster, 0)));
            else
                volumeName[0] = 0;
            SetWindowText(GetDlgItem(HWindow, IDT_NOC), volumeName);

            if (CQuadWord(bytesPerSector, 0) * CQuadWord(sectorsPerCluster, 0) != CQuadWord(0, 0))
                NumberToStr(volumeName, CQuadWord(bytesPerSector, 0) * CQuadWord(sectorsPerCluster, 0));
            else
                volumeName[0] = 0;
            SetWindowText(GetDlgItem(HWindow, IDT_BPC), volumeName);
        }
        if (diskTotalBytes != CQuadWord(-1, -1))
        {
            double used = 1 - (diskFreeBytes <= diskTotalBytes && diskTotalBytes > CQuadWord(0, 0) ? diskFreeBytes.GetDouble() / diskTotalBytes.GetDouble() : 1);
            Graph->SetUsed(used);

            int spaceForLongAndShort = 0;
            RECT tmpR1;
            RECT tmpR2;
            GetWindowRect(GetDlgItem(HWindow, IDT_CAPACITY), &tmpR1);
            GetWindowRect(GetDlgItem(HWindow, IDB_GRAPH), &tmpR2);
            spaceForLongAndShort = tmpR2.left - tmpR1.left;

            SetWindowText(GetDlgItem(HWindow, IDT_CAPACITY), PrintDiskSize(volumeName, diskTotalBytes, 2));
            SetWindowText(GetDlgItem(HWindow, IDT_CAPACITY_SHORT), PrintDiskSize(volumeName, diskTotalBytes, 0));
            SetWindowText(GetDlgItem(HWindow, IDT_FREESPACE), PrintDiskSize(volumeName, diskFreeBytes, 2));
            SetWindowText(GetDlgItem(HWindow, IDT_FREESPACE_SHORT), PrintDiskSize(volumeName, diskFreeBytes, 0));
            if (diskTotalBytes >= diskFreeBytes)
                diskTotalBytes -= diskFreeBytes;
            else
                diskTotalBytes.SetUI64(0); // rather zero than complete nonsense
            SetWindowText(GetDlgItem(HWindow, IDT_USEDSPACE), PrintDiskSize(volumeName, diskTotalBytes, 2));
            SetWindowText(GetDlgItem(HWindow, IDT_USEDSPACE_SHORT), PrintDiskSize(volumeName, diskTotalBytes, 0));
            // position the static controls
            int height;
            RECT r;
            GetClientRect(GetDlgItem(HWindow, IDT_CAPACITY), &r);
            height = r.bottom - r.top;
            int longWidth = 0;
            GrowWidth(IDT_CAPACITY, longWidth);
            GrowWidth(IDT_FREESPACE, longWidth);
            GrowWidth(IDT_USEDSPACE, longWidth);
            longWidth++; // switching to an editline caused the right edges to be offset by one pixel

            int y1, y2, y3;
            int x;

            GetWindowRect(GetDlgItem(HWindow, IDT_CAPACITY), &r);
            ScreenToClient(HWindow, (LPPOINT)&r);
            x = r.left;

            y1 = r.top;
            SetWindowPos(GetDlgItem(HWindow, IDT_CAPACITY), NULL, 0, 0, longWidth, height,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOOWNERZORDER);

            GetWindowRect(GetDlgItem(HWindow, IDT_FREESPACE), &r);
            ScreenToClient(HWindow, (LPPOINT)&r);
            y2 = r.top;
            SetWindowPos(GetDlgItem(HWindow, IDT_FREESPACE), NULL, 0, 0, longWidth, height,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOOWNERZORDER);

            GetWindowRect(GetDlgItem(HWindow, IDT_USEDSPACE), &r);
            ScreenToClient(HWindow, (LPPOINT)&r);
            y3 = r.top;
            SetWindowPos(GetDlgItem(HWindow, IDT_USEDSPACE), NULL, 0, 0, longWidth, height,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOOWNERZORDER);

            int shortWidth = 0;
            GrowWidth(IDT_CAPACITY_SHORT, shortWidth);
            GrowWidth(IDT_FREESPACE_SHORT, shortWidth);
            GrowWidth(IDT_USEDSPACE_SHORT, shortWidth);
            shortWidth++;                                                                 // switching to an editline caused the right edges to be offset by one pixel
            x = r.left + longWidth + (spaceForLongAndShort - longWidth - shortWidth) / 2; // center SHORT between LONG and GRAPH
            if (x < r.left + longWidth)
                x = r.left + longWidth + height;
            SetWindowPos(GetDlgItem(HWindow, IDT_CAPACITY_SHORT), NULL, x, y1, shortWidth, height,
                         SWP_NOZORDER | SWP_NOOWNERZORDER);
            SetWindowPos(GetDlgItem(HWindow, IDT_FREESPACE_SHORT), NULL, x, y2, shortWidth, height,
                         SWP_NOZORDER | SWP_NOOWNERZORDER);
            SetWindowPos(GetDlgItem(HWindow, IDT_USEDSPACE_SHORT), NULL, x, y3, shortWidth, height,
                         SWP_NOZORDER | SWP_NOOWNERZORDER);
        }
        //---  GetDriveType
        UINT driveType;
        char remoteName[MAX_PATH];
        BOOL remoteNameValid = FALSE;
        char userName[100];
        BOOL userNameValid = FALSE;
        driveType = MyGetDriveType(volumePathWithBackslash);
        err = (driveType == 0 || driveType == 1);
        if (driveType == DRIVE_REMOTE)
        {
            // GetRootPath(buff, volumePathWithBackslash);
            lstrcpyn(buff, volumePathWithBackslash, 300);
            if (buff[0] != 0 && buff[1] == ':' && strlen(buff) <= 3)
                buff[2] = 0; // "x:\\" -> "x:"
            DWORD l = MAX_PATH;
            remoteNameValid = (WNetGetConnection(buff, remoteName, &l) == NO_ERROR);
            l = 100;
            userNameValid = (WNetGetUser(buff, userName, &l) == NO_ERROR);
        }
        //---  GetDriveType - display
        if (!err)
        {
            switch (driveType)
            {
            case DRIVE_REMOVABLE:
                strcpy(volumeName, LoadStr(IDS_INFODLGTYPE1));
                break;
            case DRIVE_FIXED:
                strcpy(volumeName, LoadStr(IDS_INFODLGTYPE2));
                break;
            case DRIVE_REMOTE:
            {
                strcpy(volumeName, LoadStr(IDS_INFODLGTYPE3));
                if (remoteNameValid || userNameValid)
                {
                    strcat(volumeName, " ");
                    sprintf(volumeName + strlen(volumeName), LoadStr(IDS_INFODLGTYPE8),
                            remoteNameValid ? remoteName : "",
                            userNameValid ? userName : "");
                }
                break;
            }
            case DRIVE_CDROM:
                strcpy(volumeName, LoadStr(IDS_INFODLGTYPE4));
                break;
            case DRIVE_RAMDISK:
                strcpy(volumeName, LoadStr(IDS_INFODLGTYPE5));
                break;
            default:
                sprintf(volumeName, LoadStr(IDS_INFODLGTYPE6), driveType);
                break;
            }
            BOOL substInfo = FALSE;
            if (volumePathWithBackslash[0] != '\\' && strlen(volumePathWithBackslash) <= 3)
            {
                char drive = toupper(volumePathWithBackslash[0]);
                if (GetSubstInformation(drive - 'A', buff, 300))
                {
                    substInfo = TRUE;
                    strcat(volumeName, " ");
                    sprintf(volumeName + strlen(volumeName), LoadStr(IDS_INFODLGTYPE7), buff);
                }
            }
            if (!substInfo && junctionOrSymlinkTgt[0] != 0)
            {
                strcat(volumeName, " ");
                sprintf(volumeName + strlen(volumeName), LoadStr(linkType == 2 ? IDS_INFODLGTYPE9 : IDS_INFODLGTYPE10),
                        junctionOrSymlinkTgt);
            }
            SetWindowText(GetDlgItem(HWindow, IDT_DRIVETYPE), volumeName);
        }
        //---  GetDriveIcon
        HDriveIcon = GetDriveIcon(volumePathWithBackslash, driveType, TRUE, TRUE);
        SendDlgItemMessage(HWindow, IDI_DI_DRIVE, STM_SETIMAGE, IMAGE_ICON, (LPARAM)HDriveIcon);
    }
}

void CDriveInfo::GrowWidth(int resID, int& width)
{
    char buff[200];
    int minWidth = 0;

    HWND hItem = GetDlgItem(HWindow, resID);
    GetWindowText(hItem, buff, 200);
    strcat(buff, "M"); // the editbox has some margins; adding "M" compensates for them
    HFONT hFont = (HFONT)SendMessage(hItem, WM_GETFONT, 0, 0);

    SIZE sz;
    HDC hDC = HANDLES(GetDC(HWindow));
    HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);
    GetTextExtentPoint32(hDC, buff, (int)strlen(buff), &sz);
    SelectObject(hDC, hOldFont);
    HANDLES(ReleaseDC(HWindow, hDC));

    if (width < sz.cx)
        width = sz.cx;
}

INT_PTR
CDriveInfo::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CDriveInfo::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        COLORREF FreeLight, FreeDark, UsedLight, UsedDark;
        HDC hdc = HANDLES(GetDC(HWindow));
        int devCaps = GetDeviceCaps(hdc, NUMCOLORS);
        HANDLES(ReleaseDC(HWindow, hdc));
        if (devCaps == -1) // more than 256 colors
        {
            FreeLight = RGB(35, 245, 156);
            FreeDark = RGB(9, 159, 96);
            UsedLight = RGB(74, 163, 234);
            UsedDark = RGB(18, 95, 156);
        }
        else
        {
            FreeLight = RGB(0, 255, 0);
            FreeDark = RGB(0, 128, 0);
            UsedLight = RGB(0, 0, 255);
            UsedDark = RGB(0, 0, 128);
        }

        CColorRectangle* cr;
        cr = new CColorRectangle(HWindow, IDB_FREESPACE);
        if (cr != NULL)
            cr->SetColor(FreeLight);
        cr = new CColorRectangle(HWindow, IDB_USEDSPACE);
        if (cr != NULL)
            cr->SetColor(UsedLight);

        Graph = new CColorGraph(HWindow, IDB_GRAPH); // JRYFIXME - rewrite to W10 look; see disk properties, it won't be comfortable to use GDI+ maybe our SVG?
        if (Graph != NULL)
            Graph->SetColor(FreeLight, FreeDark, UsedLight, UsedDark);

        break;
    }

    case WM_DESTROY:
    {
        if (HDriveIcon != NULL)
            HANDLES(DestroyIcon(HDriveIcon));
        break;
    }

        //    case WM_COMMAND:
        //    {
        //      if (HIWORD(wParam) == EN_CHANGE)
        //        Dirty = TRUE;
        //      break;
        //    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CEnterPasswdDialog
//

CEnterPasswdDialog::CEnterPasswdDialog(HWND parent, const char* path, const char* user,
                                       CObjectOrigin origin)
    : CCommonDialog(HLanguage, IDD_ENTERPASSWD, IDD_ENTERPASSWD, parent, origin)
{
    Path = path;
    if (user != NULL)
        lstrcpyn(User, user, USERNAME_MAXLEN);
    else
        User[0] = 0;
    Passwd[0] = 0;
}

void CEnterPasswdDialog::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CEnterPasswdDialog::Validate()");
    /*  // empty user-name = default username
  HWND edit;
  if (ti.GetControl(edit, IDE_NETUSER) && ti.Type == ttDataFromWindow)
  {
    if (SendMessage(edit, WM_GETTEXTLENGTH, 0, 0) == 0)
    {
      SalMessageBox(HWindow, LoadStr(IDS_EMPTYUSERNAME),
                    LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
      ti.ErrorOn(IDE_NETUSER);
    }
  }
*/
}

void CEnterPasswdDialog::Transfer(CTransferInfo& ti)
{
    ti.EditLine(IDE_NETPASSWD, Passwd, PASSWORD_MAXLEN);
    ti.EditLine(IDE_NETUSER, User, USERNAME_MAXLEN);
}

INT_PTR
CEnterPasswdDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        SetWindowText(GetDlgItem(HWindow, IDS_NETPATH), Path);
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CPackDialog
//

CPackDialog::CPackDialog(HWND parent, char* path, const char* pathAlt,
                         CTruncatedString* subject, CPackerConfig* config)
    : CCommonDialog(HLanguage, IDD_PACK, IDD_PACK, parent)
{
    Subject = subject;
    Path = path;
    PathAlt = pathAlt;
    PackerConfig = config;
    SelectionEnd = -1;
}

void CPackDialog::SetSelectionEnd(int selectionEnd)
{
    SelectionEnd = selectionEnd;
}

void CPackDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CPackDialog::Transfer()");
    HWND combo;
    if (ti.GetControl(combo, IDC_PACKER))
    {
        if (ti.Type == ttDataToWindow)
        {
            SendMessage(combo, CB_RESETCONTENT, 0, 0);
            int i;
            for (i = 0; i < PackerConfig->GetPackersCount(); i++)
            {
                SendMessage(combo, CB_ADDSTRING, 0, (LPARAM)PackerConfig->GetPackerTitle(i));
            }
            // sets the position in the combo, preferedPacker == -1 -> no selection
            SendMessage(combo, CB_SETCURSEL, (WPARAM)PackerConfig->GetPreferedPacker(), 0);

            i = (int)SendMessage(combo, CB_GETCURSEL, 0, 0);
            if (i != CB_ERR)
            {
                BOOL supMove = TRUE;
                if (PackerConfig->GetPackerType(i) == CUSTOMPACKER_EXTERNAL)
                {
                    supMove = PackerConfig->GetPackerSupMove(i);
                }
                EnableWindow(GetDlgItem(HWindow, IDC_MOVEFILES), supMove);
            }
        }
        else // ttDataFromWindow
        {
            int i = (int)SendMessage(combo, CB_GETCURSEL, (WPARAM)PackerConfig->GetPreferedPacker(), 0);
            if (i != CB_ERR)
                PackerConfig->SetPreferedPacker(i);
            else
                PackerConfig->SetPreferedPacker(-1);
        }
    }

    if (ti.Type == ttDataToWindow)
    {
        // WARNING: code must stay consistent with CPackDialog::DialogProc/WM_COMMAND
        ti.GetControl(combo, IDE_PATH);
        ComboAddStringUtf8(combo, Path);
        // if the alternative path matches the first one, don't add it (target isn't ptDisk)
        if (StrICmp(Path, PathAlt) != 0)
            ComboAddStringUtf8(combo, PathAlt);
        SendMessage(combo, CB_LIMITTEXT, SAL_MAX_PATH - 1, 0);
        SendMessage(combo, CB_SETCURSEL, 0, 0);
        SetControlTextUtf8(combo, Path);
    }
    else if (ti.GetControl(combo, IDE_PATH))
        GetControlTextUtf8(combo, Path, SAL_MAX_PATH);

    if (ti.Type == ttDataFromWindow) // if the entered name lacks an extension, add it automatically
    {
        if (PackerConfig->GetPreferedPacker() != -1) // if we have an extension, otherwise don't change the entered name
        {
            const char* ext = PackerConfig->GetPackerExt(PackerConfig->GetPreferedPacker());
            char* s = strrchr(Path, '.');
            char* s2 = strrchr(Path, '\\');
            int nameLen = (int)strlen(Path);
            if ((s == NULL || s2 != NULL && s2 > s) && // '.cvspass' in Windows is considered an extension ...
                (s2 == NULL || (s2 - Path + 1) < nameLen) &&
                nameLen > 0 &&
                nameLen + 1 + 1 + strlen(ext) < SAL_MAX_PATH)
            {
                strcpy(Path + nameLen, ".");
                strcpy(Path + nameLen + 1, ext);
            }
        }
    }

    HWND move;
    if (ti.GetControl(move, IDC_MOVEFILES))
    {
        if (ti.Type == ttDataToWindow)
        {
            ti.CheckBox(IDC_MOVEFILES, PackerConfig->Move);
        }
        else // ttDataFromWindow
        {
            if (IsWindowEnabled(move))
            {
                ti.CheckBox(IDC_MOVEFILES, PackerConfig->Move);
            }
            else
            {
                PackerConfig->Move = FALSE;
            }
        }
    }
}

BOOL CPackDialog::ChangeExtension(char* name, const char* ext)
{
    char* s = strrchr(name, '.');
    char* s2 = strrchr(name, '\\');
    if (s != NULL && // '.cvspass' in Windows is considered an extension ...
                     //if (s != NULL && s > name &&
        (s2 == NULL || s > s2) &&
        strlen(ext) + 1 + ((s + 1) - name) < SAL_MAX_PATH)
    {
        strcpy(s + 1, ext);
        return TRUE;
    }
    else
    {
        int nameLen = (int)strlen(name);
        if ((s == NULL || s2 != NULL && s2 > s) &&
            (s2 == NULL || (s2 - name + 1) < nameLen) &&
            nameLen > 0 &&
            nameLen + 1 + 1 + strlen(ext) < SAL_MAX_PATH)
        {
            strcpy(name + nameLen, ".");
            strcpy(name + nameLen + 1, ext);
            return TRUE;
        }
    }
    return FALSE;
}

INT_PTR
CPackDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CPackDialog::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    {
        if (DarkModeShouldUseDarkColors() && uMsg == WM_CTLCOLORSTATIC)
        {
            HWND ctrl = reinterpret_cast<HWND>(lParam);
            const int ctrlID = ctrl != NULL ? GetDlgCtrlID(ctrl) : 0;
            if (ctrlID == IDS_SUBJECT || ctrlID == IDC_STATIC_1)
            {
                HDC dc = reinterpret_cast<HDC>(wParam);
                const DarkModeColors& colors = DarkModeGetColors();
                if (dc != NULL)
                {
                    SetTextColor(dc, colors.readableText);
                    SetBkColor(dc, colors.background);
                    SetBkMode(dc, TRANSPARENT);
                }
                HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
                return reinterpret_cast<INT_PTR>(dialogBrush);
            }
        }

        LRESULT brush = 0;
        if (DarkModeHandleCtlColor(uMsg, wParam, lParam, brush))
            return brush;
        if (DarkModeShouldUseDarkColors())
        {
            HDC dc = reinterpret_cast<HDC>(wParam);
            HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
            if (dc != NULL)
            {
                const DarkModeColors& colors = DarkModeGetColors();
                SetTextColor(dc, colors.readableText);
                SetBkColor(dc, colors.background);
                SetBkMode(dc, (uMsg == WM_CTLCOLOREDIT || uMsg == WM_CTLCOLORLISTBOX) ? OPAQUE : TRANSPARENT);
            }
            return reinterpret_cast<INT_PTR>(dialogBrush);
        }
        break;
    }

    case WM_INITDIALOG:
    {
        InstallWordBreakProc(GetDlgItem(HWindow, IDE_PATH)); // install WordBreakProc into the editline

        HWND hSubject = GetDlgItem(HWindow, IDS_SUBJECT);
        if (Subject->TruncateText(hSubject))
            SetWindowText(hSubject, Subject->Get());

        INT_PTR ret = CCommonDialog::DialogProc(uMsg, wParam, lParam);
        if (WinLib_DarkMode_ShouldApplyDialogTree(HWindow))
        {
            DarkModeApplyTree(HWindow);
            DarkModeApplyStaticTextColors(HWindow, NULL);
            WinLib_DarkMode_PostDeferredRedraw(HWindow);
        }
        // we can select only the name without the dot and extension
        PostMessage(GetDlgItem(HWindow, IDE_PATH), CB_SETEDITSEL, 0, MAKELPARAM(0, SelectionEnd));
        return FALSE;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == CBN_SELCHANGE && LOWORD(wParam) == IDC_PACKER)
        {
            int i = (int)SendMessage((HWND)lParam, CB_GETCURSEL, 0, 0);
            if (i != CB_ERR)
            {
                // swap extensions
                char name[SAL_MAX_PATH];
                char name2[SAL_MAX_PATH];

                int curSel = (int)SendDlgItemMessage(HWindow, IDE_PATH, CB_GETCURSEL, 0, 0);
                if (curSel == CB_ERR) // we must retrieve the text here because CB_RESETCONTENT would wipe it
                    GetControlTextUtf8(GetDlgItem(HWindow, IDE_PATH), name2, _countof(name2));

                // WARNING: code must stay consistent with CPackDialog::Transfer
                // swap extensions in the combobox
                SendDlgItemMessage(HWindow, IDE_PATH, CB_RESETCONTENT, 0, 0);
                char selectedName[SAL_MAX_PATH];
                selectedName[0] = 0;
                strcpy(name, Path);
                if (ChangeExtension(name, PackerConfig->GetPackerExt(i)))
                {
                    ComboAddStringUtf8(GetDlgItem(HWindow, IDE_PATH), name);
                    if (curSel == 0)
                        strcpy(selectedName, name);
                }
                else
                {
                    ComboAddStringUtf8(GetDlgItem(HWindow, IDE_PATH), Path);
                    if (curSel == 0)
                        strcpy(selectedName, Path);
                }

                // if the alternative path matches the first one, don't add it (target isn't ptDisk)
                if (StrICmp(Path, PathAlt) != 0)
                {
                    strcpy(name, PathAlt);
                    if (ChangeExtension(name, PackerConfig->GetPackerExt(i)))
                    {
                        ComboAddStringUtf8(GetDlgItem(HWindow, IDE_PATH), name);
                        if (curSel == 1)
                            strcpy(selectedName, name);
                    }
                    else
                    {
                        ComboAddStringUtf8(GetDlgItem(HWindow, IDE_PATH), PathAlt);
                        if (curSel == 1)
                            strcpy(selectedName, PathAlt);
                    }
                }

                if (curSel != CB_ERR)
                {
                    SendDlgItemMessage(HWindow, IDE_PATH, CB_SETCURSEL, (WPARAM)curSel, 0);
                    if (selectedName[0] != 0)
                        SetControlTextUtf8(GetDlgItem(HWindow, IDE_PATH), selectedName);
                }
                else
                {
                    // if the editline was modified, change the extension there as well
                    if (ChangeExtension(name2, PackerConfig->GetPackerExt(i)))
                        SetControlTextUtf8(GetDlgItem(HWindow, IDE_PATH), name2);
                }

                BOOL supMove = TRUE;
                if (PackerConfig->GetPackerType(i) == CUSTOMPACKER_EXTERNAL)
                {
                    supMove = PackerConfig->GetPackerSupMove(i);
                }
                EnableWindow(GetDlgItem(HWindow, IDC_MOVEFILES), supMove);
            }
        }
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CUnpackDialog
//

CUnpackDialog::CUnpackDialog(HWND parent, char* path, int pathBufSize, const char* pathAlt, char* mask,
                             CTruncatedString* subject, CUnpackerConfig* config,
                             BOOL* delArchiveWhenDone, BOOL allowDeleteArchive)
    : CCommonDialog(HLanguage, IDD_UNPACK, IDD_UNPACK, parent)
{
#ifndef _UNICODE
    UnicodeWnd = TRUE;
#endif
    PathBufSize = pathBufSize;
    Subject = subject;
    Path = path;
    PathAlt = pathAlt;
    Mask = mask;
    UnpackerConfig = config;
    DelArchiveWhenDone = delArchiveWhenDone;
    AllowDeleteArchive = allowDeleteArchive;
}

bool CUnpackDialog::CaptureUnpackerChoices()
{
    UnpackerChoices.clear();
    if (UnpackerConfig == NULL)
        return false;
    try
    {
        std::vector<CUnpackerChoice> choices;
        for (int i = 0; i < UnpackerConfig->GetUnpackersCount(); ++i)
        {
            CUnpackerChoice choice;
            const char* title = UnpackerConfig->GetUnpackerTitle(i);
            const char* ext = UnpackerConfig->GetUnpackerExt(i);
            if (title == NULL || ext == NULL)
                return false;
            choice.Title = title;
            choice.Extensions = ext;
            choice.Type = UnpackerConfig->GetUnpackerType(i);
            choice.OldType = UnpackerConfig->GetUnpackerOldType(i);
            if (choice.OldType || choice.Type > CUSTOMUNPACKER_EXTERNAL)
                return false;
            if (choice.Type == CUSTOMUNPACKER_EXTERNAL)
            {
                const char* command = UnpackerConfig->GetUnpackerCmdExecExtract(i);
                const char* arguments = UnpackerConfig->GetUnpackerCmdArgsExtract(i);
                if (command == NULL || arguments == NULL)
                    return false;
                choice.Command = command;
                choice.Arguments = arguments;
                choice.SupportLongNames = UnpackerConfig->GetUnpackerSupLongNames(i);
                choice.NeedANSIListFile = UnpackerConfig->GetUnpackerNeedANSIListFile(i);
            }
            else
            {
                choice.Plugin = Plugins.Get(-(choice.Type + 1));
                if (choice.Plugin == NULL || choice.Plugin->DLLName == NULL)
                    return false;
                choice.DLLName = choice.Plugin->DLLName;
                choice.SupportCustomUnpack = choice.Plugin->SupportCustomUnpack;
            }
            choices.push_back(std::move(choice));
        }
        UnpackerChoices.swap(choices);
    }
    catch (const std::bad_alloc&)
    {
        UnpackerChoices.clear();
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return false;
    }
    return true;
}

bool CUnpackDialog::IsUnpackerChoiceCurrent(int index) const
{
    if (UnpackerConfig == NULL || index < 0 || (size_t)index >= UnpackerChoices.size() ||
        index >= UnpackerConfig->GetUnpackersCount())
        return false;
    const CUnpackerChoice& choice = UnpackerChoices[index];
    const char* title = UnpackerConfig->GetUnpackerTitle(index);
    const char* ext = UnpackerConfig->GetUnpackerExt(index);
    if (title == NULL || ext == NULL || choice.Title != title || choice.Extensions != ext ||
        choice.Type != UnpackerConfig->GetUnpackerType(index) || choice.OldType != UnpackerConfig->GetUnpackerOldType(index))
        return false;
    if (choice.Type == CUSTOMUNPACKER_EXTERNAL)
    {
        const char* command = UnpackerConfig->GetUnpackerCmdExecExtract(index);
        const char* arguments = UnpackerConfig->GetUnpackerCmdArgsExtract(index);
        return command != NULL && arguments != NULL && choice.Command == command && choice.Arguments == arguments &&
               choice.SupportLongNames == UnpackerConfig->GetUnpackerSupLongNames(index) &&
               choice.NeedANSIListFile == UnpackerConfig->GetUnpackerNeedANSIListFile(index);
    }
    CPluginData* live = Plugins.Get(-(choice.Type + 1));
    return live != NULL && live == choice.Plugin && live->DLLName != NULL &&
           _stricmp(live->DLLName, choice.DLLName.c_str()) == 0 &&
           choice.SupportCustomUnpack && live->SupportCustomUnpack == choice.SupportCustomUnpack;
}

bool CUnpackDialog::IsSelectionCurrent() const
{
    return UnpackerConfig != NULL && UnpackerConfig->GetPreferedUnpacker() == SelectedUnpacker &&
           IsUnpackerChoiceCurrent(SelectedUnpacker);
}

void CUnpackDialog::EnableDelArcCheckbox()
{
    int i = (int)SendDlgItemMessage(HWindow, IDC_PACKER, CB_GETCURSEL, 0, 0);
    EnableWindow(GetDlgItem(HWindow, IDC_DELETEARCHIVEFILES),
                 AllowDeleteArchive && IsUnpackerChoiceCurrent(i) && UnpackerChoices[i].Type != CUSTOMUNPACKER_EXTERNAL);
}

void CUnpackDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CUnpackDialog::Transfer()");
    HWND combo;
    std::string target;
    if (ti.Type == ttDataFromWindow)
    {
        int errorTextID = IDS_PATHISINVALID;
        if (!ti.GetControl(combo, IDE_PATH) || !ReadUnpackDialogPath(combo, PathBufSize, target, errorTextID))
        {
            // Missing controls are already marked by CTransferInfo; do not change caller state.
            if (ti.IsGood())
            {
                SalMessageBox(HWindow, LoadStr(errorTextID), LoadStr(IDS_ERRORUNPACK), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDE_PATH);
            }
            return;
        }
    }
    if (ti.GetControl(combo, IDC_PACKER))
    {
        if (ti.Type == ttDataToWindow)
        {
            SelectedUnpacker = -1;
            SendMessage(combo, CB_RESETCONTENT, 0, 0);
            SetLastError(ERROR_RETRY);
            if (!CaptureUnpackerChoices())
            {
                const DWORD error = GetLastError();
                SalMessageBox(HWindow, GetErrorText(error), LoadStr(IDS_ERRORUNPACK), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDC_PACKER);
                return;
            }
            for (size_t i = 0; i < UnpackerChoices.size(); ++i)
            {
                const LRESULT added = SendMessage(combo, CB_ADDSTRING, 0, (LPARAM)UnpackerChoices[i].Title.c_str());
                if (added == CB_ERR || added == CB_ERRSPACE)
                {
                    UnpackerChoices.clear();
                    SendMessage(combo, CB_RESETCONTENT, 0, 0);
                    SalMessageBox(HWindow, GetErrorText(ERROR_NOT_ENOUGH_MEMORY), LoadStr(IDS_ERRORUNPACK), MB_OK | MB_ICONEXCLAMATION);
                    ti.ErrorOn(IDC_PACKER);
                    return;
                }
            }
            // set the position in the combo, preferredUnpacker == -1 -> no selection
            SendMessage(combo, CB_SETCURSEL, (WPARAM)UnpackerConfig->GetPreferedUnpacker(), 0);
            EnableDelArcCheckbox();
        }
        else // ttDataFromWindow
        {
            int i = (int)SendMessage(combo, CB_GETCURSEL, 0, 0);
            if (i != CB_ERR && !IsUnpackerChoiceCurrent(i))
            {
                SalMessageBox(HWindow, GetErrorText(ERROR_RETRY), LoadStr(IDS_ERRORUNPACK), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDC_PACKER);
                return;
            }
            SelectedUnpacker = i != CB_ERR ? i : -1;
            UnpackerConfig->SetPreferedUnpacker(SelectedUnpacker);
        }
    }
    else
        return; // Missing backend control must not commit any caller fields.
    if (ti.Type == ttDataToWindow)
    {
        ti.GetControl(combo, IDE_PATH);
        const auto widePath = [](const char* value) {
            return SalMultiByteToWidePath(value, IsValidPathUtf8Text(value) ? CP_UTF8 : CP_ACP);
        };
        const std::wstring initial = widePath(Path);
        const std::wstring alternate = widePath(PathAlt);
        SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)initial.c_str());
        // if the alternative path matches the first one, don't add it (target isn't ptDisk)
        if (StrICmp(Path, PathAlt) != 0)
            SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)alternate.c_str());
        SendMessage(combo, CB_LIMITTEXT, PathBufSize > 0 ? PathBufSize - 1 : 0, 0);
        SendMessage(combo, CB_SETCURSEL, 0, 0);
        SetWindowTextW(combo, initial.c_str());
        BOOL showDelete = AllowDeleteArchive && *DelArchiveWhenDone;
        ti.CheckBox(IDC_DELETEARCHIVEFILES, showDelete);
    }
    else
    {
        memcpy(Path, target.c_str(), target.size() + 1);
        if (AllowDeleteArchive && IsWindowEnabled(GetDlgItem(HWindow, IDC_DELETEARCHIVEFILES)))
            ti.CheckBox(IDC_DELETEARCHIVEFILES, *DelArchiveWhenDone);
        else
            *DelArchiveWhenDone = FALSE;
    }

    ti.EditLine(IDE_MASK, Mask, MAX_PATH);
}

INT_PTR
CUnpackDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        InstallWordBreakProc(GetDlgItem(HWindow, IDE_PATH)); // install WordBreakProc into the editline
        InstallWordBreakProc(GetDlgItem(HWindow, IDE_MASK)); // install WordBreakProc into the editline

        HWND hSubject = GetDlgItem(HWindow, IDS_SUBJECT);
        if (Subject->TruncateText(hSubject))
        {
            if (Subject->IsWide()) SetWindowTextW(hSubject, Subject->GetW());
            else SetControlTextUtf8(hSubject, Subject->Get());
        }

        CHyperLink* hl = new CHyperLink(HWindow, IDC_FILEMASK_HINT, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_MASKS_HINT));

        break;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == CBN_SELCHANGE && LOWORD(wParam) == IDC_PACKER)
            EnableDelArcCheckbox();
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CZIPSizeResultsDlg
//

CZIPSizeResultsDlg::CZIPSizeResultsDlg(HWND parent, const CQuadWord& size, int files, int dirs)
    : CCommonDialog(HLanguage, IDD_ZIPSIZERESULTS, parent)
{
    Size = size;
    Files = files;
    Dirs = dirs;
}

INT_PTR
CZIPSizeResultsDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        /*
      RECT r1;                        // horizontal centering of the dialog
      GetWindowRect(HWindow, &r1);
      RECT r2;
      GetWindowRect(MainWindow->GetActivePanelHWND(), &r2);
      int width = r1.right - r1.left;
      r1.left = (r2.right + r2.left - width) / 2;
      MoveWindow(HWindow, r1.left, r1.top, width, r1.bottom - r1.top, FALSE);
      */
        char buf[50];
        SetWindowText(GetDlgItem(HWindow, IDS_SIZE), PrintDiskSize(buf, Size, 1));
        SetWindowText(GetDlgItem(HWindow, IDS_FILESCOUNT), NumberToStr(buf, CQuadWord(Files, 0)));
        SetWindowText(GetDlgItem(HWindow, IDS_DIRSCOUNT), NumberToStr(buf, CQuadWord(Dirs, 0)));
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//***************************************************************************
//
// CChangeIconDialog
//

CChangeIconDialog::CChangeIconDialog(HWND hParent, char* iconFile, int* iconIndex)
    : CCommonDialog(HLanguage, IDD_CHANGEICON, IDD_CHANGEICON, hParent)
{
    IconFile = iconFile;
    IconIndex = iconIndex;
    Dirty = FALSE;
    Icons = NULL;
    IconsCount = 0;
}

CChangeIconDialog::~CChangeIconDialog()
{
    DestroyIcons();
}

void CChangeIconDialog::GetShell32(char* fileName)
{
    GetSystemDirectory(fileName, MAX_PATH);
    SalPathAppend(fileName, "SHELL32.DLL", MAX_PATH);
    SetDlgItemText(HWindow, IDE_CHI_FILENAME, fileName);
}

void CChangeIconDialog::Transfer(CTransferInfo& ti)
{
    ti.EditLine(IDE_CHI_FILENAME, IconFile, MAX_PATH);

    if (ti.Type == ttDataToWindow)
    {
        LoadIcons();
        Dirty = FALSE;
    }
    else
    {
        int curSel = (int)SendDlgItemMessage(HWindow, IDL_CHI_LIST, LB_GETCURSEL, 0, 0);
        if (curSel == LB_ERR || curSel >= (int)IconsCount)
        {
            char fileName[MAX_PATH];
            GetShell32(fileName);
            LoadIcons();
            *IconIndex = 0;
        }
        else
        {
            *IconIndex = curSel;
        }
    }
}

BOOL CChangeIconDialog::LoadIcons()
{
    char fileName[MAX_PATH];
    GetDlgItemText(HWindow, IDE_CHI_FILENAME, fileName, MAX_PATH);
    int counter = 0;

AGAIN:
    counter++;
    DestroyIcons();
    SendDlgItemMessage(HWindow, IDL_CHI_LIST, LB_SETCOUNT, 0, 0);

    if (MainWindow->GetActivePanel()->CheckPath(FALSE, fileName) != ERROR_SUCCESS)
    {
        char buff[1024];
        sprintf(buff, LoadStr(IDS_CANNONTFINDFILE), fileName);
        SalMessageBox(HWindow, buff, LoadStr(IDS_ERRORTITLE),
                      MB_OK | MB_ICONEXCLAMATION);

        // fall back to default
        GetShell32(fileName);
    }

    // enumeration of icons from *.ICO, *.EXE, *.DLL files, including 16-bit PE
    int iconsCount = ExtractIconEx(fileName, -1, NULL, NULL, 0);
    if (iconsCount > 0)
    {
        Icons = new HICON[iconsCount];
        if (Icons != NULL)
        {
            IconsCount = ExtractIconEx(fileName, 0, Icons, NULL, iconsCount);
            // add the HIcon handle to HANDLES
            for (DWORD i = 0; i < IconsCount; i++)
                HANDLES_ADD(__htIcon, __hoLoadImage, Icons[i]);
        }
        else
            TRACE_E(LOW_MEMORY);
    }

    if (IconsCount == 0)
    {
        char buff[1024];
        sprintf(buff, LoadStr(IDS_NOICONS), fileName);
        SalMessageBox(HWindow, buff, LoadStr(IDS_ERRORTITLE),
                      MB_OK | MB_ICONEXCLAMATION);

        // fall back to default
        GetShell32(fileName);
        if (counter < 2) // safety check
            goto AGAIN;
    }

    SendDlgItemMessage(HWindow, IDL_CHI_LIST, LB_SETCOUNT, IconsCount, 0);

    if (IconsCount > 0 && *IconIndex < (int)IconsCount)
        SendDlgItemMessage(HWindow, IDL_CHI_LIST, LB_SETCURSEL, *IconIndex, 0);

    return TRUE;
}

void CChangeIconDialog::DestroyIcons()
{
    int i;
    for (i = 0; i < (int)IconsCount; i++)
        HANDLES(DestroyIcon(Icons[i]));
    delete[] Icons;
    Icons = NULL;
    IconsCount = 0;
}

INT_PTR
CChangeIconDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        HWND hList = GetDlgItem(HWindow, IDL_CHI_LIST);
        SendMessage(hList, LB_SETCOLUMNWIDTH, 32 + 8, 0);
        SendMessage(hList, LB_SETITEMHEIGHT, 0, MAKELPARAM(32 + 8, 0));

        // adjust the list box size
        RECT wRect;
        RECT cRect;
        GetWindowRect(hList, &wRect);
        GetClientRect(hList, &cRect);

        int deltaH = cRect.bottom - 4 * (32 + 8);

        SetWindowPos(hList, NULL, 0, 0,
                     wRect.right - wRect.left,
                     wRect.bottom - wRect.top - deltaH,
                     SWP_NOMOVE | SWP_NOZORDER);
        break;
    }

    case WM_DRAWITEM:
    {
        LPDRAWITEMSTRUCT lpdis = (LPDRAWITEMSTRUCT)lParam;
        if ((int)lpdis->itemID >= 0 && (int)lpdis->itemID < (int)IconsCount)
        {
            RECT r = lpdis->rcItem;

            // draw the background
            DWORD bkColor = (lpdis->itemState & ODS_SELECTED) ? COLOR_HIGHLIGHT : COLOR_WINDOW;
            FillRect(lpdis->hDC, &r, (HBRUSH)(DWORD_PTR)(bkColor + 1));

            // draw the icon
            DrawIconEx(lpdis->hDC, r.left + 4, r.top + 4, Icons[lpdis->itemID], 32, 32, 0, NULL, DI_NORMAL);

            if (lpdis->itemState & ODS_FOCUS)
                DrawFocusRect(lpdis->hDC, &r);
        }
        return TRUE;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDL_CHI_LIST && HIWORD(wParam) == LBN_DBLCLK)
        {
            PostMessage(HWindow, WM_COMMAND, MAKELPARAM(IDOK, BN_CLICKED), 0);
            break;
        }

        if (LOWORD(wParam) == IDOK)
        {
            if (Dirty)
            {
                Dirty = FALSE;
                LoadIcons();
                return 0;
            }
            break;
        }

        if (LOWORD(wParam) == IDE_CHI_FILENAME)
        {
            if (HIWORD(wParam) == EN_CHANGE)
                Dirty = TRUE;
            if (HIWORD(wParam) == EN_KILLFOCUS)
            {
                if (Dirty)
                {
                    LoadIcons();
                    Dirty = FALSE;
                }
            }
            break;
        }

        if (LOWORD(wParam) == IDL_CHI_BROWSE)
        {
            if (BrowseCommand(HWindow, IDE_CHI_FILENAME, IDS_ICOFILTER))
            {
                LoadIcons();
                Dirty = FALSE;
            }
            return 0;
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//****************************************************************************
//
// CWaitWindow
//

CWaitWindow::CWaitWindow(HWND hParent, int textResID, BOOL showCloseButton, CObjectOrigin origin, BOOL showProgressBar)
    : CWindow(origin)
{
    HParent = hParent;
    HForegroundWnd = NULL;
    if (textResID != 0)
    {
        char* t = LoadStr(textResID);
        Text = DupStr(t);
    }
    else
        Text = NULL;
    Caption = NULL;
    ShowCloseButton = showCloseButton;
    ShowProgressBar = showProgressBar;
    BarMax = 0;
    BarPos = 0;
    NeedWrap = FALSE;
    CacheBitmap = NULL;
}

CWaitWindow::~CWaitWindow()
{
    if (Text != NULL)
        free(Text);
    if (Caption != NULL)
        free(Caption);
    if (CacheBitmap != NULL)
        delete (CacheBitmap);
}

void CWaitWindow::SetText(const char* text)
{
    if (Text != NULL)
        free(Text);
    Text = DupStr(text);
    if (HWindow != NULL && IsWindowVisible(HWindow))
    {
        HDC hDC = GetDC(HWindow);
        if (CacheBitmap == NULL) // only when the text changes we use a cache bitmap
        {
            CacheBitmap = new CBitmap();
            if (CacheBitmap != NULL)
            {
                RECT r;
                GetClientRect(HWindow, &r);
                if (!CacheBitmap->CreateBmp(hDC, r.right, r.bottom))
                {
                    delete (CacheBitmap);
                    CacheBitmap = NULL;
                }
            }
        }
        PaintText(hDC);
        ReleaseDC(HWindow, hDC);
    }
}

void CWaitWindow::SetCaption(const char* text)
{
    if (Caption != NULL)
        free(Caption);
    Caption = DupStr(text);
}

#define WAITWINDOW_HMARGIN 21
#define WAITWINDOW_VMARGIN 14

HWND CWaitWindow::Create(HWND hForegroundWnd)
{
    if (Text == NULL)
    {
        TRACE_E("CWaitWindow::Create(): you must set text for wait-wnd first!");
        return NULL;
    }
    HForegroundWnd = hForegroundWnd;

    if (HForegroundWnd != NULL)
        HForegroundWnd = GetTopVisibleParent(HForegroundWnd);

    // compute the window position; primarily center to HForegroundWindow, secondarily to MainWindow
    HWND hCenterWnd = NULL;
    if (HForegroundWnd != NULL)
        hCenterWnd = HForegroundWnd;
    else if (MainWindow != NULL)
        hCenterWnd = MainWindow->HWindow;

    RECT clipRect;
    MultiMonGetClipRectByWindow(hCenterWnd, &clipRect, NULL);

    int scrW = clipRect.right - clipRect.left;
    int scrH = clipRect.bottom - clipRect.top;

    // compute the text size => window size
    NeedWrap = FALSE;
    HDC dc = HANDLES(GetDC(NULL));
    if (dc != NULL)
    {
        HFONT old = (HFONT)SelectObject(dc, EnvFont);

        RECT tR;
        tR.left = 0;
        tR.top = 0;
        tR.right = 1;
        tR.bottom = 1;
        DrawText(dc, Text, -1, &tR, DT_CALCRECT | DT_LEFT | DT_NOPREFIX);
        if (tR.right + 2 * WAITWINDOW_HMARGIN >= scrW)
        {
            tR.right = (int)(scrW / 1.8);
            tR.bottom = 1;
            DrawText(dc, Text, -1, &tR, DT_CALCRECT | DT_LEFT | DT_NOPREFIX | DT_WORDBREAK);
            NeedWrap = TRUE;
        }
        TextSize.cx = tR.right;
        TextSize.cy = tR.bottom;
        SelectObject(dc, old);
        HANDLES(ReleaseDC(NULL, dc));
    }

    // an application compiled with a newer platform toolset handles window sizes differently, see
    // https://social.msdn.microsoft.com/Forums/vstudio/en-US/7ca548b5-8931-41dc-ac1d-ed9aed223d7a/different-dialog-box-position-and-size-with-visual-c-2012
    // https://connect.microsoft.com/VisualStudio/feedback/details/768135/different-dialog-box-size-and-position-when-compiled-in-visual-c-2012-vs-2010-2008
    // so we use a hack: create the window first, then measure the client area and adjust the window size after
    // note: AdjustWindowRectEx is unusable because it lies; the original frame addition is unusable too, see the links above

    int width = TextSize.cx + 2 * WAITWINDOW_HMARGIN;
    int height = TextSize.cy + 2 * WAITWINDOW_VMARGIN;

    if (ShowProgressBar)
    {
        height += 8; // create space for the progress bar

        BarRect.left = WAITWINDOW_HMARGIN;
        BarRect.top = WAITWINDOW_VMARGIN + TextSize.cy + 7;
        BarRect.right = BarRect.left + TextSize.cx;
        BarRect.bottom = BarRect.top + 4;
    }

    CreateEx(WS_EX_DLGMODALFRAME | WS_EX_TOOLWINDOW,
             SAVEBITS_CLASSNAME,
             Caption == NULL ? "Open Samandarin" : Caption,
             WS_BORDER | WS_OVERLAPPED | (ShowCloseButton ? WS_SYSMENU : 0),
             0, 0, width, height,
             HParent,
             NULL,
             HInstance,
             this);

    if (HWindow != NULL)
    {
        DarkModeApplyWindow(HWindow);
        DarkModeRefreshTitleBar(HWindow);
    }

    // hack: adjust window size in real time so it works with both old (5 / XP compatible) and new toolsets
    RECT clientR;
    GetClientRect(HWindow, &clientR);
    width += width - (clientR.right - clientR.left);
    height += height - (clientR.bottom - clientR.top);

    SetWindowPos(HWindow, HWND_TOPMOST, 0, 0, width, height, SWP_NOMOVE | SWP_NOACTIVATE);
    MultiMonCenterWindow(HWindow, hCenterWnd, TRUE);

    // if HForegroundWnd != NULL, the display will be handled elsewhere
    if (HForegroundWnd == NULL)
        SetWindowPos(HWindow, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_SHOWWINDOW | SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);

    return HWindow;
}

void CWaitWindow::SetProgressMax(DWORD max)
{
    if (ShowProgressBar)
    {
        BarMax = max;
        if (HWindow != NULL)
            PaintProgressBar(NULL);
    }
    else
        TRACE_E("CWaitWindow::SetProgressMax() The progress bar must be enabled in the CWaitWindow constructor");
}
void CWaitWindow::SetProgressPos(DWORD pos)
{
    if (ShowProgressBar)
    {
        BarPos = pos;
        if (HWindow != NULL)
            PaintProgressBar(NULL);
    }
    else
        TRACE_E("CWaitWindow::SetProgressPos() The progress bar must be enabled in the CWaitWindow constructor");
}

extern BOOL SafeWaitWindowClosePressed;

void CWaitWindow::PaintProgressBar(HDC dc)
{
    BOOL releaseDC = FALSE;
    if (dc == NULL)
    {
        if (HWindow == NULL)
            return;
        dc = GetDC(HWindow);
        releaseDC = TRUE;
    }
    const bool useDark = DarkModeShouldUseDarkColors();
    HPEN borderPen = CreatePen(PS_SOLID, 1, useDark ? RGB(0x70, 0x70, 0x70) : GetSysColor(COLOR_WINDOWTEXT));
    HPEN oldPen = borderPen != NULL ? (HPEN)SelectObject(dc, borderPen) : NULL;
    MoveToEx(dc, BarRect.left, BarRect.top, NULL);
    LineTo(dc, BarRect.right, BarRect.top);
    LineTo(dc, BarRect.right, BarRect.bottom);
    LineTo(dc, BarRect.left, BarRect.bottom);
    LineTo(dc, BarRect.left, BarRect.top);
    if (oldPen != NULL)
        SelectObject(dc, oldPen);
    if (borderPen != NULL)
        DeleteObject(borderPen);

    int width = BarRect.right - BarRect.left;
    if (width > 2)
    {
        int done = 0;
        if (BarMax > 0)
            done = ((width - 1) * BarPos) / BarMax;
        if (done > width - 1)
            done = width - 1;
        RECT r = BarRect;
        r.left++;
        r.top++;
        RECT r2 = r;
        r2.right = r2.left + done;
        HBRUSH doneBrush = CreateSolidBrush(useDark ? RGB(0x4C, 0x9C, 0xE6) : GetSysColor(COLOR_HIGHLIGHT));
        HBRUSH restBrush = CreateSolidBrush(useDark ? RGB(0x2B, 0x2B, 0x2B) : GetSysColor(COLOR_WINDOW));
        FillRect(dc, &r2, doneBrush != NULL ? doneBrush : (HBRUSH)(COLOR_HIGHLIGHT + 1));
        r2 = r;
        r2.left = r2.left + done;
        FillRect(dc, &r2, restBrush != NULL ? restBrush : (HBRUSH)(COLOR_WINDOW + 1));
        if (doneBrush != NULL)
            DeleteObject(doneBrush);
        if (restBrush != NULL)
            DeleteObject(restBrush);
    }
    if (releaseDC)
        ReleaseDC(HWindow, dc);
    GdiFlush();
}

void CWaitWindow::PaintText(HDC hDC)
{
    RECT r;
    GetClientRect(HWindow, &r);

    r.left = (r.right - TextSize.cx) / 2;
    r.top = (r.bottom - TextSize.cy) / 2;
    r.right = r.left + TextSize.cx;
    r.bottom = r.top + TextSize.cy;

    if (ShowProgressBar)
    {
        r.top -= 4;
        r.bottom -= 4;
    }

    if (Text != NULL)
    {

        HDC hDestDC = hDC;
        if (CacheBitmap != NULL && CacheBitmap->HMemDC != NULL)
            hDestDC = CacheBitmap->HMemDC;

        FillWaitWindowRect(hDestDC, &r);

        HFONT hOldFont = (HFONT)SelectObject(hDestDC, EnvFont);
        int prevBkMode = SetBkMode(hDestDC, TRANSPARENT);
        SetTextColor(hDestDC, GetWaitWindowTextColor());
        // we won't clip so that we survive minor text extension
        // that may occur during a SetText call
        DrawText(hDestDC, Text, (int)strlen(Text), &r, DT_LEFT | DT_NOPREFIX | DT_NOCLIP | (NeedWrap ? DT_WORDBREAK : 0));
        SetBkMode(hDestDC, prevBkMode);
        SelectObject(hDestDC, hOldFont);

        if (CacheBitmap != NULL && CacheBitmap->HMemDC != NULL)
        {
            BitBlt(hDC, r.left, r.top, r.right - r.left, r.bottom - r.top,
                   CacheBitmap->HMemDC, r.left, r.top, SRCCOPY);
        }
    }
    GdiFlush();
}

LRESULT
CWaitWindow::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_ERASEBKGND:
    {
        HDC hDC = (HDC)wParam;

        RECT r;
        GetClientRect(HWindow, &r);
        FillWaitWindowRect(hDC, &r);

        PaintText(hDC);

        if (ShowProgressBar)
            PaintProgressBar(hDC);

        GdiFlush();

        return TRUE; // background is erased
    }

    case WM_NCHITTEST:
    {
        // prevent moving the window by dragging the title bar
        // also block the tooltip over the Close button
        return HTCLIENT;
    }

    case WM_NCLBUTTONDBLCLK:
    case WM_NCLBUTTONDOWN:
    case WM_NCLBUTTONUP:
    case WM_NCMBUTTONDBLCLK:
    case WM_NCMBUTTONDOWN:
    case WM_NCMBUTTONUP:
    case WM_NCRBUTTONDBLCLK:
    case WM_NCRBUTTONDOWN:
    case WM_NCRBUTTONUP:
    case WM_LBUTTONDBLCLK:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_MBUTTONDBLCLK:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
    case WM_RBUTTONDBLCLK:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    {
        HWND hActivate;
        if (HForegroundWnd != NULL)
            hActivate = HForegroundWnd;
        else
            hActivate = MainWindow->HWindow;
        SetForegroundWindow(hActivate);
        SetActiveWindow(hActivate);
        // just to be safe, let's do one more round...
        SetForegroundWindow(hActivate);
        SetActiveWindow(hActivate);

        // JR: we originally caught only WM_LBUTTONDOWN, but Manison reported Automation couldn't detect close-button clicks
        // I found that WM_NCLBUTTONDOWN is sent when the user clicks
        if (uMsg == WM_LBUTTONDOWN || uMsg == WM_NCLBUTTONDOWN)
        {
            // if the user clicked the Close button, set the global variable
            if (CWindow::WindowProc(WM_NCHITTEST, NULL, GetMessagePos()) == HTCLOSE)
                SafeWaitWindowClosePressed = TRUE;
        }
        return 0;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
}

//****************************************************************************
//
// CConversionTablesDialog
//

CConversionTablesDialog::CConversionTablesDialog(HWND parent, char* dirName)
    : CCommonDialog(HLanguage, IDD_CONVERSION_TABLES, IDD_CONVERSION_TABLES, parent)
{
    HListView = NULL;
    DirName = dirName;
}

CConversionTablesDialog::~CConversionTablesDialog()
{
    CodeTables.FreePreloadedConversions();
}

void CConversionTablesDialog::Transfer(CTransferInfo& ti)
{
    if (ti.Type == ttDataToWindow)
    {
        // load all available conversions
        CodeTables.PreloadAllConversions();

        HListView = GetDlgItem(HWindow, IDC_CT_LIST);

        DWORD exFlags = LVS_EX_FULLROWSELECT;
        DWORD origFlags = ListView_GetExtendedListViewStyle(HListView);
        ListView_SetExtendedListViewStyle(HListView, origFlags | exFlags); // 4.71

        // fill the listview with Name, Mode and HotKey columns
        LVCOLUMN lvc;
        lvc.mask = LVCF_TEXT | LVCF_SUBITEM | LVCF_FMT;
        lvc.pszText = LoadStr(IDS_CONVERSION_DESCRIPTION);
        lvc.iSubItem = 0;
        lvc.fmt = LVCFMT_LEFT;
        ListView_InsertColumn(HListView, 0, &lvc);

        lvc.pszText = LoadStr(IDS_CONVERSION_CODEPAGE);
        lvc.iSubItem = 1;
        lvc.fmt = LVCFMT_RIGHT;
        ListView_InsertColumn(HListView, 1, &lvc);

        lvc.pszText = LoadStr(IDS_CONVERSION_PATH);
        lvc.iSubItem = 2;
        lvc.fmt = LVCFMT_LEFT;
        ListView_InsertColumn(HListView, 2, &lvc);

        RECT r;
        GetClientRect(HListView, &r);
        ListView_SetColumnWidth(HListView, 0, r.right / 2.3);
        ListView_SetColumnWidth(HListView, 1, LVSCW_AUTOSIZE_USEHEADER);
        ListView_SetColumnWidth(HListView, 2, LVSCW_AUTOSIZE_USEHEADER);

        int index = 0;
        const char* winCodePage;
        DWORD winCodePageIdentifier;
        const char* winCodePageDescription;
        const char* dirName;
        char buff[MAX_PATH + 120];

        char bestDirName[MAX_PATH];
        CodeTables.GetBestPreloadedConversion(DirName, bestDirName);
        int bestIndex = -1;

        while (CodeTables.EnumPreloadedConversions(&index, &winCodePage, &winCodePageIdentifier,
                                                   &winCodePageDescription, &dirName))
        {
            if (bestIndex == -1 && stricmp(bestDirName, dirName) == 0)
                bestIndex = index - 1;
            LVITEM lvi;
            lvi.mask = 0;
            lvi.iItem = index - 1;
            lvi.iSubItem = 0;
            ListView_InsertItem(HListView, &lvi);

            ListView_SetItemText(HListView, index - 1, 0, (char*)winCodePageDescription);
            sprintf(buff, "%u", winCodePageIdentifier);
            ListView_SetItemText(HListView, index - 1, 1, buff);
            sprintf(buff, "convert\\%s\\convert.cfg", dirName);
            ListView_SetItemText(HListView, index - 1, 2, buff);
        }
        sprintf(buff, "%u", GetEffectiveConversionCodePage());
        SetDlgItemText(HWindow, IDC_CT_CODEPAGE, buff);
        if (bestIndex != -1)
        {
            DWORD state = LVIS_SELECTED | LVIS_FOCUSED;
            ListView_SetItemState(HListView, bestIndex, state, state);
            ListView_EnsureVisible(HListView, bestIndex, FALSE);
        }
    }
    else
    {
        int index = ListView_GetNextItem(HListView, -1, LVIS_FOCUSED);
        if (index != -1)
        {
            const char* winCodePage;
            DWORD winCodePageIdentifier;
            const char* winCodePageDescription;
            const char* dirName;
            if (CodeTables.EnumPreloadedConversions(&index, &winCodePage, &winCodePageIdentifier,
                                                    &winCodePageDescription, &dirName))
            {
                strcpy(DirName, dirName);
            }
        }
    }
}

INT_PTR
CConversionTablesDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SYSCOLORCHANGE:
    {
        ListView_SetBkColor(GetDlgItem(HWindow, IDC_CT_LIST), GetSysColor(COLOR_WINDOW));
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}
