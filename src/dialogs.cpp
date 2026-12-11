// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Reconcile file-operation dialogs with upstream 0.18. | Preserve scoped copy errors and confirmed file-lock recovery. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Offer UAC when ending a process that holds a file. | The existing terminate action stays confirmed, then asks only if the process cannot be opened. | | Grok 4.7 |
// | 2026-12-10 | Handle a terminal scoped copy error in the original progress dialog. | Keep the same feedback when an authenticated F5 connection is lost. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-08 | Let a main-thread caller wait for the file progress dialog. | The dialog thread records completion, and the wait delivers sent messages without reentering the caller. | | Grok 4.7 |
// | 2026-12-03 | Preserve unknown external progress in the dialog and taskbar. | A zero total means unmeasured work, not a completed 0-percent operation. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Retain pause for external progress without transfer status. | Hash scans hide copy-only text but still support pause and resume. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Name shared UAC operations by their current role. | Avoid historical pilot terminology without changing behavior. | | GPT-6 |
// | 2026-11-15 | Clarify protected consent dialog ownership. | Document safe defaults and progress-window handoff. | #731 | GPT-6 |
// | 2026-11-15 | Explain UAC integration boundaries. | Document scope, lifetime and native workflow decisions. | #731 | GPT-6 |
// | 2026-11-14 | Explain uncertain thin-copy cleanup in terminal errors. | Tell users to check a retained destination without weakening identity checks. | #731 | GPT-6 |
// | 2026-11-13 | Identify accepted thin batch scope. | Preserve consent only when the scope was actually displayed. | #731 | GPT-6 |
// | 2026-11-13 | Report transfer prompt allocation failures. | Distinguish low memory from a user's refusal. | #731 | GPT-6 |
// | 2026-11-13 | Show terminal thin-copy errors without retry controls. | Preserve the native caption, target and error when retry is unsafe. | #731 | GPT-6 |
// | 2026-11-13 | Distinguish experimental thin copy consent. | Avoid claiming support for alternate streams. | #731 | GPT-6 |
// | 2026-11-12 | Hand thin F5 completion to the main UI thread. | Complete foreground activation before closing progress. | #731 | GPT-6 |
// | 2026-11-12 | Return thin F5 progress focus without overriding later input. | Keep the native panel active after a short elevated operation. | #731 | GPT-6 |
// | 2026-11-12 | Guard native singleton overwrite and post-cancel recovery warning. | Keep this UAC slice reviewable and fail closed. | #731 | GPT-6 (Codex) |
// | 2026-11-11 | Guard typed overwrite prompts during nested dispatch. | Keep native prompt payload alive until the worker resumes. | #731 | GPT-6 (Codex) |
// | 2026-11-11 | Resolve native conflict dialogs against their original snapshot. | Discard stale answers when Scan Ahead changes the conflict. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Explain uncertain disk overwrite recovery. | Point users to preserved backup and journal files. | #731 | GPT-6.1 Terra |
// | 2026-11-10 | Respect refused UAC consent in the same delete scope. | Suppress repeated system prompts while allowing an explicit retry. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Display the approved roots for an existing F5 tree. | Keep the consent scope independent of the first denied entry. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Show the scope of the rooted F5 consent. | Describe the selected trees instead of their parent directories. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Describe the directory rename used for same-volume F6. | Show the exact source and destination in the existing transfer dialog. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Use accepted Copy/Move OK for the first matching target denial. | Avoid a duplicate Administrator button while preserving normal consent. | #731 | GPT-6 (Codex) |
// | 2026-11-10 | Honor the initial shield for one verified permanent deletion. | Go straight to Windows for the explicitly approved item. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Use the shielded metadata confirmation for the same denied item. | Go straight to Windows consent for one verified change. | #731 | GPT-6.1 Sol (Codex) |
// | 2026-11-10 | Update the Change Attributes OK shield from the selected options. | Leave elevation and write handling in the existing worker. | #731 | GPT-6 (Codex) |
// | 2026-11-10 | Handle UAC foreground return on the owner thread. | Avoid activating a dialog directly from the broker worker. | #731 | GPT-6 (Codex) |
// | 2026-11-09 | Suppress queued conflict prompts during cancellation. | Keep Scan Ahead from reopening a prompt during job shutdown. | | Codex |
// | 2026-11-09 | Show the Windows shield while an elevated job runs. | Restore the previous small caption icon when the broker returns. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Release closed leaf broker sessions during a batch. | Keep metadata and deletion scopes only while connected. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Show both options in protected F5 consent. | Explain that compression and permissions will both be preserved. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Cancel active protected transfers. | Keep the progress dialog responsive and wait for the actual broker outcome. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Share one consent across matching leaf mutations. | Display the approved directory and preserve default Cancel. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Report only uncertain broker outcomes in the consent dialog. | Let the ordinary worker dialog handle confirmed failures. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Reuse approved F5 and F6 scopes in the progress dialog. | Ask again only for a different scope. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Describe EFS preservation in the F5 consent. | Identify what the elevated copy will preserve. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Explain the scope of elevated batch items. | Make cancellation and completed items predictable. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Identify the protected F5 replacement. | Show the authorized replacement paths. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Share the protected read consent prompt with F3. | Keep the scope and shield consistent. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Offer explicit administrator consent for a protected read. | Keep the exact folder and operation visible in a shared prompt. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Describe a refused EFS broker copy. | Report the exact boundary when EFS is detected after consent. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Identify the security scope in F5 consent. | Show the owner and access rules covered by the request. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Describe junction deletion in the consent prompt. | Identify the link and explain that its target is kept. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Identify directory symbolic links in permanent-delete consent. | Make clear that the linked folder is kept. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Identify file symbolic links in permanent-delete consent. | Describe the exact object approved for deletion. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Describe compression preservation in F5 consent. | Show the attribute requested from the broker. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | State when a protected F5 skips named streams. | Make the selected stream behavior visible at consent. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Select consent text for folder attributes. | Keep timestamp-only and ordinary file prompts specific. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Describe a folder timestamp change in the UAC prompt. | Distinguish the directory and file scopes. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Keep Cancel responsive during a protected tree copy. | Show the confirmed result even after a cancel request. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Show tree copy consent from the admitted progress dialog. | Keep queued tree operations behind the FIFO barrier. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Show the shield on Administrator in permanent-delete consent. | Keep Cancel as the default independently of the shield. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Confirm the exact permanent delete path in the progress dialog. | Default to Cancel and report an unconfirmed deletion without replay. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Show the metadata UAC consent on the progress dialog thread. | Keep secure consent and uncertain results in the existing UI. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Show the exact F5 source and target before broker consent. | Default to Cancel and show failures without replay. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Show exact F6 paths and the move-specific result. | Share the F5 consent UI while keeping the requested action explicit. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Pass lock paths with a typed payload and format localized text safely. | Address CodeQL findings in the file-lock recovery dialog. | https://github.com/KRtkovo-eu-AI/salamander/pull/842 | GPT-6 (Codex) |
// | 2026-11-09 | Offer lock-process recovery in file error dialogs. | Let users resolve sharing failures without installing an extension. | https://github.com/KRtkovo-eu-AI/salamander/issues/836 | GPT-6 (Codex) |

#include "precomp.h"
#ifdef SAM_UAC_THIN_COPY_TEST
#include "uac_thin_foreground.h"
#endif

#include "mainwnd.h"
#include "plugins.h"
#include "fileswnd.h"
#include "cfgdlg.h"
#include "dialogs.h"
#include "worker.h"
#include "usermenu.h"
#include "execute.h"
#include "gui.h"
#include "menu.h"
#include "consts.h"
#include "common/widepath.h"

// Show the exact requested path with Cancel as the default; the shielded OK
// explicitly requests elevation but does not itself start the broker.
bool ConfirmProtectedRead(HWND owner, int caption, int description, const std::wstring& path)
{
    const std::string message = std::string(LoadStr(description)) + "\n\n" +
                                SalWideToMultiBytePath(path.c_str(), CP_UTF8);
    const std::string alias = std::to_string(IDOK) + "\t" + LoadStr(IDS_AS_ADMIN_TITLE);
    MSGBOXEX_PARAMS consent{};
    consent.HParent = owner;
    consent.Text = message.c_str();
    consent.Caption = LoadStr(caption);
    consent.Flags = MSGBOXEX_OKCANCEL | MSGBOXEX_ICONQUESTION | MSGBOXEX_DEFBUTTON2 | MSGBOXEX_SHIELDONOKBTN;
    consent.AliasBtnNames = alias.c_str();
    return SalMessageBoxEx(&consent) == IDOK;
}
#include "uacbroker/uacoperations.h"

CConfiguration Configuration;

#define IDT_UPDATESTATUS_PERIOD 500 // interval for updating progress dialog status

//
// ****************************************************************************
// CChangeAttrDialog
//

CChangeAttrDialog::CChangeAttrDialog(HWND parent, DWORD attr, DWORD attrDiff,
                                     BOOL selectionContainsDirectory, BOOL fileBasedCompression,
                                     BOOL fileBasedEncryption,
                                     const SYSTEMTIME* timeModified,
                                     const SYSTEMTIME* timeCreated,
                                     const SYSTEMTIME* timeAccessed)
    : CCommonDialog(HLanguage, IDD_ATTRIBUTES, IDD_ATTRIBUTES, parent)
{
    SelectionContainsDirectory = selectionContainsDirectory;
    FileBasedCompression = fileBasedCompression;
    FileBasedEncryption = fileBasedEncryption;
    Archive = (attr & FILE_ATTRIBUTE_ARCHIVE) != 0;
    ReadOnly = (attr & FILE_ATTRIBUTE_READONLY) != 0;
    Hidden = (attr & FILE_ATTRIBUTE_HIDDEN) != 0;
    System = (attr & FILE_ATTRIBUTE_SYSTEM) != 0;
    Compressed = (attr & FILE_ATTRIBUTE_COMPRESSED) != 0;
    Encrypted = (attr & FILE_ATTRIBUTE_ENCRYPTED) != 0;
    if (attrDiff & FILE_ATTRIBUTE_ARCHIVE)
        Archive = 2;
    if (attrDiff & FILE_ATTRIBUTE_READONLY)
        ReadOnly = 2;
    if (attrDiff & FILE_ATTRIBUTE_HIDDEN)
        Hidden = 2;
    if (attrDiff & FILE_ATTRIBUTE_SYSTEM)
        System = 2;
    if (attrDiff & FILE_ATTRIBUTE_COMPRESSED)
        Compressed = 2;
    if (attrDiff & FILE_ATTRIBUTE_ENCRYPTED)
        Encrypted = 2;
    ArchiveDirty = FALSE;
    ReadOnlyDirty = FALSE;
    HiddenDirty = FALSE;
    SystemDirty = FALSE;
    CompressedDirty = FALSE;
    EncryptedDirty = FALSE;
    RecurseSubDirs = FALSE;
    ChangeTimeModified = FALSE;
    ChangeTimeCreated = FALSE;
    ChangeTimeAccessed = FALSE;
    TimeModified = *timeModified;
    TimeCreated = *timeCreated;
    TimeAccessed = *timeAccessed;
    HModifiedDate = NULL;
    HModifiedTime = NULL;
    HCreatedDate = NULL;
    HCreatedTime = NULL;
    HAccessedDate = NULL;
    HAccessedTime = NULL;
}

static bool ReadAttributeDialogTime(const SYSTEMTIME& date, HWND clock, SYSTEMTIME& value, FILETIME& local)
{
    if (DateTime_GetSystemtime(clock, &value) != GDT_VALID)
        return false;
    value.wYear = date.wYear;
    value.wMonth = date.wMonth;
    value.wDayOfWeek = date.wDayOfWeek;
    value.wDay = date.wDay;
    value.wMilliseconds = 0;
    return SystemTimeToFileTime(&value, &local) != FALSE;
}

BOOL CChangeAttrDialog::GetAndValidateTime(CTransferInfo* ti, int resIDDate, int resIDTime, SYSTEMTIME* time)
{
    SYSTEMTIME date{}, value{};
    FILETIME local{};
    if (DateTime_GetSystemtime(GetDlgItem(HWindow, resIDDate), &date) != GDT_VALID ||
        !ReadAttributeDialogTime(date, GetDlgItem(HWindow, resIDTime), value, local))
    {
        SalMessageBox(HWindow, LoadStr(IDS_INVALIDDATE), LoadStr(IDS_ERRORTITLE),
                      MB_OK | MB_ICONEXCLAMATION);
        ti->ErrorOn(resIDDate);
        return FALSE;
    }
    *time = value;
    return TRUE;
}

// Preview the requested metadata changes without granting access or changing the native dialog flow.
void CChangeAttrDialog::UpdateElevationShield()
{
    if (!ElevationShieldProbe)
        return;
    bool required = false;
    if (IsDlgButtonChecked(HWindow, IDC_RECURSESUBDIRS) != BST_CHECKED)
    {
        const auto readTime = [](HWND dateControl, HWND clock, LONGLONG& time) {
            SYSTEMTIME date{}, value{};
            const DWORD selected = DateTime_GetSystemtime(dateControl, &date);
            if (selected == GDT_NONE)
                return true;
            FILETIME local{}, utc{};
            if (selected != GDT_VALID || !ReadAttributeDialogTime(date, clock, value, local) ||
                !LocalFileTimeToFileTime(&local, &utc))
                return false;
            ULARGE_INTEGER ticks{};
            ticks.LowPart = utc.dwLowDateTime;
            ticks.HighPart = utc.dwHighDateTime;
            time = static_cast<LONGLONG>(ticks.QuadPart);
            return time > 0;
        };

        Uac::MetadataChange times{};
        if (readTime(HCreatedDate, HCreatedTime, times.created) &&
            readTime(HAccessedDate, HAccessedTime, times.accessed) &&
            readTime(HModifiedDate, HModifiedTime, times.modified))
        {
            constexpr struct
            {
                int control;
                DWORD attribute;
            } attributes[] = {
                {IDC_ARCHIVE, FILE_ATTRIBUTE_ARCHIVE},
                {IDC_READONLY, FILE_ATTRIBUTE_READONLY},
                {IDC_HIDDEN, FILE_ATTRIBUTE_HIDDEN},
                {IDC_SYSTEM, FILE_ATTRIBUTE_SYSTEM},
                {IDC_COMPRESSED, FILE_ATTRIBUTE_COMPRESSED},
                {IDC_ENCRYPTED, FILE_ATTRIBUTE_ENCRYPTED},
            };
            DWORD set = 0, clear = 0;
            for (const auto& item : attributes)
            {
                const auto state = IsDlgButtonChecked(HWindow, item.control);
                if (state == BST_CHECKED)
                    set |= item.attribute;
                else if (state == BST_UNCHECKED)
                    clear |= item.attribute;
            }
            required = ElevationShieldProbe(set, clear, times, ElevationShieldContext);
        }
    }
    Button_SetElevationRequiredState(GetDlgItem(HWindow, IDOK), required);
    ElevationShieldShown = required;
}

void CChangeAttrDialog::Transfer(CTransferInfo& ti)
{
    ti.CheckBox(IDC_ARCHIVE, Archive);
    ti.CheckBox(IDC_READONLY, ReadOnly);
    ti.CheckBox(IDC_HIDDEN, Hidden);
    ti.CheckBox(IDC_SYSTEM, System);
    ti.CheckBox(IDC_COMPRESSED, Compressed);
    ti.CheckBox(IDC_ENCRYPTED, Encrypted);
    ti.CheckBox(IDC_RECURSESUBDIRS, RecurseSubDirs);

    if (ti.Type == ttDataToWindow)
    {
        EnableWindow(GetDlgItem(HWindow, IDC_RECURSESUBDIRS), SelectionContainsDirectory);
        EnableWindow(GetDlgItem(HWindow, IDC_COMPRESSED), FileBasedCompression);
        EnableWindow(GetDlgItem(HWindow, IDC_ENCRYPTED), FileBasedEncryption);

        // first fill in the dates
        DateTime_SetSystemtime(HModifiedDate, GDT_VALID, &TimeModified);
        DateTime_SetSystemtime(HCreatedDate, GDT_VALID, &TimeCreated);
        DateTime_SetSystemtime(HAccessedDate, GDT_VALID, &TimeAccessed);
        // then disable them (cannot be done in a single step)
        DateTime_SetSystemtime(HModifiedDate, GDT_NONE, &TimeModified);
        DateTime_SetSystemtime(HCreatedDate, GDT_NONE, &TimeCreated);
        DateTime_SetSystemtime(HAccessedDate, GDT_NONE, &TimeAccessed);
        // fill in the times
        DateTime_SetSystemtime(HModifiedTime, GDT_VALID, &TimeModified);
        DateTime_SetSystemtime(HCreatedTime, GDT_VALID, &TimeCreated);
        DateTime_SetSystemtime(HAccessedTime, GDT_VALID, &TimeAccessed);
        // work around a common controls bug -- if SetFocus is not called,
        // all three controls appear focused
        SetFocus(HModifiedDate);
        SetFocus(HCreatedDate);
        SetFocus(HAccessedDate);
    }
    if (ti.Type == ttDataFromWindow)
    {
        SYSTEMTIME dummy;
        ChangeTimeModified = DateTime_GetSystemtime(HModifiedDate, &dummy) == GDT_VALID;
        ChangeTimeCreated = DateTime_GetSystemtime(HCreatedDate, &dummy) == GDT_VALID;
        ChangeTimeAccessed = DateTime_GetSystemtime(HAccessedDate, &dummy) == GDT_VALID;
        BOOL ret = TRUE;
        if (ret & ChangeTimeModified)
            ret &= GetAndValidateTime(&ti, IDC_ATTR_MODIFIED_DATE, IDC_ATTR_MODIFIED_TIME, &TimeModified);
        if (ret & ChangeTimeCreated)
            ret &= GetAndValidateTime(&ti, IDC_ATTR_CREATED_DATE, IDC_ATTR_CREATED_TIME, &TimeCreated);
        if (ret & ChangeTimeAccessed)
            ret &= GetAndValidateTime(&ti, IDC_ATTR_ACCESSED_DATE, IDC_ATTR_ACCESSED_TIME, &TimeAccessed);
        ElevationShieldAccepted = ret && ElevationShieldShown;
    }

    if (ti.Type == ttDataToWindow)
        EnableWindows();
}

void CChangeAttrDialog::EnableWindows()
{
    SYSTEMTIME st;
    BOOL enabledM = DateTime_GetSystemtime(HModifiedDate, &st) == GDT_VALID;
    EnableWindow(HModifiedTime, enabledM);
    BOOL enabledC = DateTime_GetSystemtime(HCreatedDate, &st) == GDT_VALID;
    EnableWindow(HCreatedTime, enabledC);
    BOOL enabledA = DateTime_GetSystemtime(HAccessedDate, &st) == GDT_VALID;
    EnableWindow(HAccessedTime, enabledA);
    EnableWindow(GetDlgItem(HWindow, IDC_ATTR_CURRENT), enabledM | enabledC | enabledA);
}

INT_PTR
CChangeAttrDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        HModifiedDate = GetDlgItem(HWindow, IDC_ATTR_MODIFIED_DATE);
        HModifiedTime = GetDlgItem(HWindow, IDC_ATTR_MODIFIED_TIME);
        HCreatedDate = GetDlgItem(HWindow, IDC_ATTR_CREATED_DATE);
        HCreatedTime = GetDlgItem(HWindow, IDC_ATTR_CREATED_TIME);
        HAccessedDate = GetDlgItem(HWindow, IDC_ATTR_ACCESSED_DATE);
        HAccessedTime = GetDlgItem(HWindow, IDC_ATTR_ACCESSED_TIME);
        const auto result = CCommonDialog::DialogProc(uMsg, wParam, lParam);
        UpdateElevationShield();
        return result;
    }
    case WM_COMMAND:
    {
        if (HIWORD(wParam) == BN_CLICKED)
        {
            switch (LOWORD(wParam))
            {
            case IDC_ARCHIVE:
                ArchiveDirty = TRUE;
                break;
            case IDC_READONLY:
                ReadOnlyDirty = TRUE;
                break;
            case IDC_HIDDEN:
                HiddenDirty = TRUE;
                break;
            case IDC_SYSTEM:
                SystemDirty = TRUE;
                break;

            case IDC_COMPRESSED:
            {
                CompressedDirty = TRUE;
                if (IsDlgButtonChecked(HWindow, IDC_COMPRESSED) == BST_CHECKED)
                {
                    EncryptedDirty = TRUE;
                    CheckDlgButton(HWindow, IDC_ENCRYPTED, BST_UNCHECKED); // Compressed & Encrypted are mutually exclusive
                }
                break;
            }

            case IDC_ENCRYPTED:
            {
                EncryptedDirty = TRUE;
                if (IsDlgButtonChecked(HWindow, IDC_ENCRYPTED) == BST_CHECKED)
                {
                    CompressedDirty = TRUE;
                    CheckDlgButton(HWindow, IDC_COMPRESSED, BST_UNCHECKED); // Compressed & Encrypted are mutually exclusive
                }
                break;
            }

            case IDC_RECURSESUBDIRS:
            {
                // when the user enables Include Subdirs we gray untouched check boxes
                // because we do not know what the selected directories contain
                // when it is turned off we restore the original check box states
                BOOL checked = IsDlgButtonChecked(HWindow, IDC_RECURSESUBDIRS) == BST_CHECKED;
                if (!ArchiveDirty)
                    CheckDlgButton(HWindow, IDC_ARCHIVE, checked ? 2 : Archive);
                if (!ReadOnlyDirty)
                    CheckDlgButton(HWindow, IDC_READONLY, checked ? 2 : ReadOnly);
                if (!HiddenDirty)
                    CheckDlgButton(HWindow, IDC_HIDDEN, checked ? 2 : Hidden);
                if (!SystemDirty)
                    CheckDlgButton(HWindow, IDC_SYSTEM, checked ? 2 : System);
                if (!CompressedDirty && FileBasedCompression)
                    CheckDlgButton(HWindow, IDC_COMPRESSED, checked ? 2 : Compressed);
                if (!EncryptedDirty && FileBasedEncryption)
                    CheckDlgButton(HWindow, IDC_ENCRYPTED, checked ? 2 : Encrypted);
                break;
            }
            case IDC_ATTR_CURRENT:
            {
                SYSTEMTIME st;
                GetLocalTime(&st); // get the current time

                SYSTEMTIME dummy;
                if (DateTime_GetSystemtime(HModifiedDate, &dummy) == GDT_VALID)
                {
                    DateTime_SetSystemtime(HModifiedDate, GDT_VALID, &st);
                    DateTime_SetSystemtime(HModifiedTime, GDT_VALID, &st);
                }
                if (DateTime_GetSystemtime(HCreatedDate, &dummy) == GDT_VALID)
                {
                    DateTime_SetSystemtime(HCreatedDate, GDT_VALID, &st);
                    DateTime_SetSystemtime(HCreatedTime, GDT_VALID, &st);
                }
                if (DateTime_GetSystemtime(HAccessedDate, &dummy) == GDT_VALID)
                {
                    DateTime_SetSystemtime(HAccessedDate, GDT_VALID, &st);
                    DateTime_SetSystemtime(HAccessedTime, GDT_VALID, &st);
                }
                break;
            }
            default:
                return CCommonDialog::DialogProc(uMsg, wParam, lParam);
            }
            UpdateElevationShield();
        }
        break;
    }

    case WM_NOTIFY:
    {
        LPNMHDR nmh = (LPNMHDR)lParam;
        if (nmh->code == DTN_DATETIMECHANGE)
        {
            EnableWindows();
            UpdateElevationShield();
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CProgressDialog
//

unsigned ThreadProgressDlgBody(void* parameter)
{
    CALL_STACK_MESSAGE1("ThreadProgressDlgBody()");
    SetThreadNameInVCAndTrace("ProgrDlg");
    TRACE_I("Begin");
    CStartProgressDialogData* data = (CStartProgressDialogData*)parameter;
    // Copy this before the dialog signals the caller. The caller's data struct
    // is gone once that event is set, while this pointer stays on its stack.
    LONG* completionCode = data->CompletionCode;
    CChangeAttrsData attrsDataCopy;
    if (data->AttrsData != NULL)
        attrsDataCopy = *data->AttrsData;
    CChangeAttrsData* attrsData = (data->AttrsData != NULL ? &attrsDataCopy : NULL);
    CConvertData convertDataCopy;
    if (data->ConvertData != NULL)
        convertDataCopy = *data->ConvertData;
    CConvertData* convertData = (data->ConvertData != NULL ? &convertDataCopy : NULL);
    char workPath1[MAX_PATH];
    lstrcpyn(workPath1, data->Script->WorkPath1, MAX_PATH);
    BOOL workPath1InclSubDirs = data->Script->WorkPath1InclSubDirs;
    char workPath2[MAX_PATH];
    lstrcpyn(workPath2, data->Script->WorkPath2, MAX_PATH);
    BOOL workPath2InclSubDirs = data->Script->WorkPath2InclSubDirs;

    CProgressDialog dlg(NULL, data->Script, data->Caption, attrsData, convertData, TRUE, data);
    INT_PTR res = dlg.Execute();
    if (completionCode != NULL)
    {
        LONG code = IDOK;
        if (res == IDCANCEL || res == IDABORT)
            code = (LONG)res;
        else if (res == 0 || res == -1)
            code = IDABORT;
        InterlockedExchange(completionCode, code);
    }
    if (res == 0 || res == -1 || res == IDABORT) // failed to open the dialog or worker thread
        SetEvent(data->ContEvent);               // let the main thread continue (opening the dialog or starting the operation failed)

    if (workPath1[0] != 0)
        MainWindow->PostChangeOnPathNotification(workPath1, workPath1InclSubDirs);
    if (workPath2[0] != 0)
        MainWindow->PostChangeOnPathNotification(workPath2, workPath2InclSubDirs);
    TRACE_I("End");
    return 0;
}

unsigned ThreadProgressDlgEH(void* param)
{
#ifndef CALLSTK_DISABLE
    __try
    {
#endif // CALLSTK_DISABLE
        return ThreadProgressDlgBody(param);
#ifndef CALLSTK_DISABLE
    }
    __except (CCallStack::HandleException(GetExceptionInformation()))
    {
        TRACE_I("Thread Progress Dlg: calling ExitProcess(1).");
        //    ExitProcess(1);
        TerminateProcess(GetCurrentProcess(), 1); // harder exit (this one still calls some operations)
        return 1;
    }
#endif // CALLSTK_DISABLE
}

DWORD WINAPI ThreadProgressDlg(void* param)
{
    CCallStack stack;
    return ThreadProgressDlgEH(param);
}

void WaitForProgressDialogThread(HANDLE thread, LONG* completionCode)
{
    for (;;)
    {
        if (thread == NULL)
        {
            if (completionCode == NULL || InterlockedCompareExchange(completionCode, 0, 0) != 0)
                return;
        }
        HANDLE waits[1];
        DWORD count = 0;
        if (thread != NULL)
            waits[count++] = thread;
        // Posted clicks, refreshes, and paint stay queued. Dispatching them
        // can reenter the extension worker that is blocked in this wait.
        // The progress dialog runs on its own thread. Inbound SendMessage
        // calls are delivered so a cross-thread prompt can finish.
        const DWORD wait = MsgWaitForMultipleObjects(
            count, count != 0 ? waits : NULL, FALSE,
            thread != NULL ? INFINITE : 50, QS_SENDMESSAGE);
        if (thread != NULL && (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED))
        {
            MSG sent;
            PeekMessage(&sent, NULL, WM_NULL, WM_NULL, PM_NOREMOVE);
            return;
        }
        MSG message;
        PeekMessage(&message, NULL, WM_NULL, WM_NULL, PM_NOREMOVE);
        // A sent-message wake that does not clear must not spin the UI thread.
        Sleep(1);
    }
}

BOOL StartProgressDialog(COperations* script, const char* caption,
                         CChangeAttrsData* attrsData, CConvertData* convertData,
                         LONG* completionCode, HANDLE* dialogThread)
{
    if (dialogThread != NULL)
        *dialogThread = NULL;
    BOOL ret = FALSE;
    ProgressDlgArray.RemoveFinishedDlgs();
    HANDLE contEvent = HANDLES(CreateEvent(NULL, FALSE, FALSE, NULL)); // "nonsignaled" state, auto
    if (contEvent != NULL)
    {
        CProgressDlgArrItem* newDlg = ProgressDlgArray.PrepareNewDlg();
        if (newDlg != NULL)
        {
            CStartProgressDialogData data;
            data.Script = script;
            data.Caption = caption;
            data.AttrsData = attrsData;
            data.ConvertData = convertData;
            data.NewDlg = newDlg;
            data.OperationWasStarted = FALSE;
            data.ContEvent = contEvent;
            data.CompletionCode = completionCode;
            MultiMonGetClipRectByWindow(MainWindow->HWindow, &data.MainWndRectClipR, NULL);
            if (!IsIconic(MainWindow->HWindow))
                GetWindowRect(MainWindow->HWindow, &data.MainWndRectByR);
            else
                data.MainWndRectByR = data.MainWndRectClipR;

            DWORD threadID;
            HANDLE dlgThread = HANDLES(CreateThread(NULL, 0, ThreadProgressDlg, &data, 0, &threadID));
            if (dlgThread != NULL)
            {
                BOOL duplicated = FALSE;
                if (dialogThread != NULL)
                {
                    HANDLE duplicate = NULL;
                    if (HANDLES(DuplicateHandle(GetCurrentProcess(), dlgThread, GetCurrentProcess(),
                                                &duplicate, 0, FALSE, DUPLICATE_SAME_ACCESS)))
                    {
                        *dialogThread = duplicate;
                        duplicated = TRUE;
                    }
                }
                // wait until the dialog thread takes the data, opens the dialog and starts the worker thread and
                // passes the data to it
                WaitForSingleObject(contEvent, INFINITE);
                ProgressDlgArray.SetDlgData(newDlg, dlgThread, NULL);
                ret = data.OperationWasStarted;
                // The caller frees the script when the operation did not start.
                // Without a duplicate handle it cannot wait for this thread to
                // leave that script, so join the thread before returning.
                if (dialogThread != NULL && !duplicated && !ret)
                    WaitForSingleObject(dlgThread, INFINITE);
            }
            else
            {
                TRACE_E("StartProgressDialog(): unable to start progress dialog thread!");
                ProgressDlgArray.RemoveDlg(newDlg);
            }
        }
        HANDLES(CloseHandle(contEvent));
    }
    else
        TRACE_E("StartProgressDialog(): unable to create 'contEvent' system event!");
    return ret;
}

CProgressDialog::CProgressDialog(HWND parent, COperations* script, const char* caption,
                                 CChangeAttrsData* attrsData, CConvertData* convertData,
                                 BOOL runningInOwnThread, CStartProgressDialogData* progrDlgData)
    : CCommonDialog(HLanguage, script != NULL && script->CopyMoveConflictMode == CMCM_SCAN_AHEAD ? IDD_PROGRESSDLG_SCANAHEAD : IDD_PROGRESSDLG, parent)
{
    RunningInOwnThread = runningInOwnThread;
    ProgrDlgData = progrDlgData;
    Worker = NULL;
    WContinue = NULL;
    WorkerNotSuspended = NULL;
    CancelWorkerEvent = NULL;
    CancelWorker = FALSE;
    OperationProgress = 0;
    SummaryProgress = 0;
    Caption = caption != NULL ? caption : "";
    Script = script;
    AttrsData = attrsData;
    AcceptCommands = TRUE;
    CanClose = TRUE;
    ConvertData = convertData;
    TimerIsRunning = FALSE;
    FirstUserSetDialog = TRUE;
    NextForegroundWindow = NULL;
    CacheIsDirty = FALSE;
    OperationCache[0] = 0;
    PrepositionCache[0] = 0;
    SourceCache[0] = 0;
    TargetCache[0] = 0;
    OperationProgressCacheIsDirty = FALSE;
    OperationProgressCache = 0;
    SummaryProgressCacheIsDirty = FALSE;
    SummaryProgressCache = 0;
    ActiveParallelProgressStreams = 1;
    ParallelProgressActive = FALSE;
    DelayParallelProgressShow = FALSE;
    HConflictOperations = NULL;
    ConflictListVersion = -1;
    ConflictVisibleCount = 0;
    ConflictPanelExpanded = FALSE;
    LayoutConflictPanelExpanded = FALSE;
    ConflictScanLink = NULL;
    ConflictPromptIndex = -1;
    ConflictSelectionRowAfterRemoval = -1;
    ConflictPromptActive = FALSE;
    DeferredParallelProgress = NULL;
    DeferredProgressKind = dpkNone;
    ConflictRefreshDeferred = FALSE;
    ConflictLayoutExtension = 0;
    ConflictAutomaticPromptConsumed = FALSE;
    memset(&TemplateLayout, 0, sizeof(TemplateLayout));
    for (int parallelIndex = 0; parallelIndex < 7; parallelIndex++)
    {
        ParallelOperations[parallelIndex] = NULL;
        ParallelSources[parallelIndex] = NULL;
        ParallelTargets[parallelIndex] = NULL;
    }
    ShowPause = TRUE;
    DoNotBeepOnClose = FALSE;
    IsInQueue = FALSE;
    AutoPaused = FALSE;
    QueueWaitReason = CSWR_NONE;
    StatusPaused = FALSE;
    NextTimeLeftUpdateTime = GetTickCount();
    TimeLeftLastValue.SetUI64(0);

    if (Script != NULL && Script->IsCopyOrMoveOperation && !Script->ProtectedTreeTransfer)
    {
        const char* mode = LoadStr(IDS_COPYMOVE_SCHED_TITLE_STORAGEAWARE);
        if (Script->CopyMoveTransferMode == CMS_SEQUENTIAL)
            mode = LoadStr(IDS_COPYMOVE_SCHED_TITLE_SEQUENTIAL);
        SchedulingTitleSuffix = " - ";
        SchedulingTitleSuffix += mode;
        SchedulingTitleSuffix += " [";
        SchedulingTitleSuffix += StorageUse_GetEndpointLabel(&Script->StorageUse, SACCESS_READ);
        SchedulingTitleSuffix += " -> ";
        SchedulingTitleSuffix += StorageUse_GetEndpointLabel(&Script->StorageUse, SACCESS_WRITE);
        SchedulingTitleSuffix += ']';
    }
}

CProgressDialog::~CProgressDialog()
{
    if (BrokerShieldIcon != NULL)
        DestroyIcon(BrokerShieldIcon);
    if (Worker != NULL)
        TRACE_E("Unexpected situation in CProgressDialog::~CProgressDialog(): worker thread is still alive!");
}

char* RemapNames(char* name, int bufLen, char* source, COperations* script)
{
    CALL_STACK_MESSAGE3("RemapNames(, %d, %s,)", bufLen, source);
    char* s = strstr(source, script->RemapNameFrom);
    if (s != NULL)
    {
        int len = (int)strlen(source);
        if (len - script->RemapNameFromLen + script->RemapNameToLen < bufLen)
        {
            memcpy(name, source, s - source);
            char* st = name + (s - source);
            memcpy(st + script->RemapNameToLen, s + script->RemapNameFromLen,
                   len - ((s + script->RemapNameFromLen) - source) + 1);
            memcpy(st, script->RemapNameTo, script->RemapNameToLen);
            return name;
        }
        else
            return source;
    }
    else
        return source;
}

BOOL CProgressDialog::FlushCachedData()
{
    BOOL changed = CacheIsDirty | OperationProgressCacheIsDirty | SummaryProgressCacheIsDirty;
    // texts
    if (CacheIsDirty)
    {
        if (OperationText != NULL)
            OperationText->SetText(OperationCache);
        if (Source != NULL && Script != NULL)
        {
            if (Script->RemapNameFrom != NULL)
            {
                char name[MAX_PATH];
                Source->SetTextToDblQuotesIfNeeded(RemapNames(name, MAX_PATH, SourceCache, Script));
            }
            else
                Source->SetTextToDblQuotesIfNeeded(SourceCache);
        }
        SetWindowText(HPreposition, PrepositionCache);
        if (Target != NULL)
            Target->SetTextToDblQuotesIfNeeded(TargetCache);
        CacheIsDirty = FALSE;
    }

    // progress bar
    if (OperationProgressCacheIsDirty)
    {
        if (Operation != NULL && !ParallelProgressActive)
            Operation->SetProgress(OperationProgressCache);
        OperationProgressCacheIsDirty = FALSE;
    }

    // progress bar + dialog title
    if (SummaryProgressCacheIsDirty)
    {
        SetDlgTitle(IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow));
        if (Summary != NULL)
            Summary->SetProgress(SummaryProgressCache);
        if (SummaryProgressCache >= 0)
            TaskBarList3.SetProgressValue(static_cast<ULONGLONG>(SummaryProgressCache), 1000);
        SummaryProgressCacheIsDirty = FALSE;
    }

    return changed;
}

std::string CProgressDialog::GetProgressCaption() const
{
    return Caption + SchedulingTitleSuffix;
}

void CProgressDialog::LayoutActiveProgressStreams(int count, BOOL repaint)
{
    if (count < 1) count = 1;
    if (count > COPYMOVE_MAX_PARALLEL_STREAMS) count = COPYMOVE_MAX_PARALLEL_STREAMS;
    if (!TemplateLayout.Captured ||
        count == ActiveParallelProgressStreams && LayoutConflictPanelExpanded == ConflictPanelExpanded)
        return;

    static const int controlIds[7][6] = {
        {IDC_PROGRESS_STREAM2_OPERATION, IDC_PROGRESS_STREAM2_SOURCE, IDC_PROGRESS_STREAM2_PREPOSITION, IDC_PROGRESS_STREAM2_TARGET, IDC_PROGRESS_STREAM2_FILELABEL, IDC_PROGRESS_STREAM2_BAR},
        {IDC_PROGRESS_STREAM3_OPERATION, IDC_PROGRESS_STREAM3_SOURCE, IDC_PROGRESS_STREAM3_PREPOSITION, IDC_PROGRESS_STREAM3_TARGET, IDC_PROGRESS_STREAM3_FILELABEL, IDC_PROGRESS_STREAM3_BAR},
        {IDC_PROGRESS_STREAM4_OPERATION, IDC_PROGRESS_STREAM4_SOURCE, IDC_PROGRESS_STREAM4_PREPOSITION, IDC_PROGRESS_STREAM4_TARGET, IDC_PROGRESS_STREAM4_FILELABEL, IDC_PROGRESS_STREAM4_BAR},
        {IDC_PROGRESS_STREAM5_OPERATION, IDC_PROGRESS_STREAM5_SOURCE, IDC_PROGRESS_STREAM5_PREPOSITION, IDC_PROGRESS_STREAM5_TARGET, IDC_PROGRESS_STREAM5_FILELABEL, IDC_PROGRESS_STREAM5_BAR},
        {IDC_PROGRESS_STREAM6_OPERATION, IDC_PROGRESS_STREAM6_SOURCE, IDC_PROGRESS_STREAM6_PREPOSITION, IDC_PROGRESS_STREAM6_TARGET, IDC_PROGRESS_STREAM6_FILELABEL, IDC_PROGRESS_STREAM6_BAR},
        {IDC_PROGRESS_STREAM7_OPERATION, IDC_PROGRESS_STREAM7_SOURCE, IDC_PROGRESS_STREAM7_PREPOSITION, IDC_PROGRESS_STREAM7_TARGET, IDC_PROGRESS_STREAM7_FILELABEL, IDC_PROGRESS_STREAM7_BAR},
        {IDC_PROGRESS_STREAM8_OPERATION, IDC_PROGRESS_STREAM8_SOURCE, IDC_PROGRESS_STREAM8_PREPOSITION, IDC_PROGRESS_STREAM8_TARGET, IDC_PROGRESS_STREAM8_FILELABEL, IDC_PROGRESS_STREAM8_BAR}};
    static const int streamRects[6][4] = {{3, 0, 39, 8}, {45, 0, 305, 8}, {3, 12, 39, 8},
                                            {45, 12, 305, 8}, {18, 30, 24, 8}, {45, 29, 297, 12}};

    HDWP hdwp = HANDLES(BeginDeferWindowPos(64));
    for (int index = 0; index < 7 && hdwp != NULL; ++index)
    {
        const BOOL visible = index + 2 <= count;
        const int rowTop = 11 + 50 * (index + 1);
        for (int control = 0; control < 6; ++control)
        {
            HWND window = GetDlgItem(HWindow, controlIds[index][control]);
            if (window == NULL) continue;
            RECT rect = {streamRects[control][0], rowTop + streamRects[control][1],
                         streamRects[control][0] + streamRects[control][2],
                         rowTop + streamRects[control][1] + streamRects[control][3]};
            MapDialogRect(HWindow, &rect);
            hdwp = HANDLES(DeferWindowPos(hdwp, window, NULL, rect.left, rect.top,
                                          rect.right - rect.left, rect.bottom - rect.top,
                                          SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW |
                                              (visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW)));
        }
    }

    RECT transfer = {0, 0, 0, 50 * (count - 1)};
    MapDialogRect(HWindow, &transfer);
    const int transferY = transfer.bottom;
    // ConflictLayoutExtension was converted to client pixels when captured.
    // Keep the independently mapped transfer offset in pixels and subtract the
    // captured extension directly so each quantity is converted exactly once.
    const int conflictY = Script != NULL && Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD &&
                                  !ConflictPanelExpanded ? -ConflictLayoutExtension : 0;
    const int footerY = transferY + conflictY;
    const int sectionIds[] = {IDC_STATIC_2, IDF_SUMMARY, IDT_STATUS,
                              IDC_PROGRESS_CONFLICT_SCAN_LINK, IDC_PROGRESS_CONFLICT_STATUS,
                              IDC_PROGRESS_OPERATIONS, IDC_PROGRESS_SOLVE, IDC_PROGRESS_SKIP,
                              IDC_PROGRESS_OVERWRITE_ALL, IDC_PROGRESS_SKIP_ALL};
    const RECT* sectionRects[] = {&TemplateLayout.TotalLabel, &TemplateLayout.TotalBar,
                                  &TemplateLayout.Status, &TemplateLayout.ConflictLink,
                                  &TemplateLayout.ConflictStatus, &TemplateLayout.ConflictTable,
                                  &TemplateLayout.ConflictActions[0], &TemplateLayout.ConflictActions[1],
                                  &TemplateLayout.ConflictActions[2], &TemplateLayout.ConflictActions[3]};
    for (int index = 0; index < _countof(sectionIds) && hdwp != NULL; ++index)
    {
        HWND window = GetDlgItem(HWindow, sectionIds[index]);
        if (window == NULL) continue;
        hdwp = HANDLES(DeferWindowPos(hdwp, window, NULL, sectionRects[index]->left,
                                      sectionRects[index]->top + transferY, 0, 0,
                                      SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW));
    }
    const int footerIds[] = {IDB_MINIMIZE, IDB_PAUSERESUME, IDCANCEL};
    for (int index = 0; index < _countof(footerIds) && hdwp != NULL; ++index)
    {
        HWND window = GetDlgItem(HWindow, footerIds[index]);
        hdwp = HANDLES(DeferWindowPos(hdwp, window, NULL, TemplateLayout.Footer[index].left,
                                      TemplateLayout.Footer[index].top + footerY, 0, 0,
                                      SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW));
    }
    if (hdwp == NULL)
        return;
    HANDLES(EndDeferWindowPos(hdwp));

    const int requiredHeight = TemplateLayout.DialogHeight + footerY;
    RECT dialogRect;
    GetWindowRect(HWindow, &dialogRect);
    const int centerY = dialogRect.top + (dialogRect.bottom - dialogRect.top) / 2;
    dialogRect.top = centerY - requiredHeight / 2;
    dialogRect.right = dialogRect.left + TemplateLayout.DialogWidth;
    dialogRect.bottom = dialogRect.top + requiredHeight;
    MultiMonEnsureRectVisible(&dialogRect, FALSE);
    // Visibility adjustment may move the rectangle, but must never reduce the
    // resource-derived height needed for Total, status/link and the footer.
    dialogRect.bottom = dialogRect.top + requiredHeight;
    SetWindowPos(HWindow, NULL, dialogRect.left, dialogRect.top,
                 TemplateLayout.DialogWidth, requiredHeight,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
    if (repaint)
        RedrawWindow(HWindow, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    ActiveParallelProgressStreams = count;
    LayoutConflictPanelExpanded = ConflictPanelExpanded;
}

static void SetProgressStaticTextIfChanged(HWND window, const char* text)
{
    if (window == NULL)
        return;
    char current[100];
    current[0] = 0;
    GetWindowText(window, current, _countof(current));
    if (strcmp(current, text != NULL ? text : "") != 0)
        SetWindowText(window, text != NULL ? text : "");
}

static void SetParallelProgressRowVisible(HWND dialog, int index, BOOL visible)
{
    const int firstRowIds[] = {IDS_OPERATION, IDS_SOURCE, IDS_PREPOSITION, IDS_TARGET, IDC_STATIC_1, IDF_OPERATION};
    for (int control = 0; control < _countof(firstRowIds); control++)
    {
        const int id = index == 0 ? firstRowIds[control] :
                                   IDC_PROGRESS_STREAM2_OPERATION + (index - 1) * 6 + control;
        HWND window = GetDlgItem(dialog, id);
        if (window != NULL)
            ShowWindow(window, visible ? SW_SHOWNA : SW_HIDE);
    }
}

static void SetParallelProgressSlotActive(HWND dialog, int index, BOOL active)
{
    const int textIds[] = {IDS_OPERATION, IDS_SOURCE, IDS_PREPOSITION, IDS_TARGET};
    for (int control = 0; control < _countof(textIds); control++)
    {
        const int id = index == 0 ? textIds[control] :
                                   IDC_PROGRESS_STREAM2_OPERATION + (index - 1) * 6 + control;
        HWND window = GetDlgItem(dialog, id);
        if (window != NULL)
            ShowWindow(window, active ? SW_SHOWNA : SW_HIDE);
    }
    const int fileLabelId = index == 0 ? IDC_STATIC_1 :
                                           IDC_PROGRESS_STREAM2_FILELABEL + (index - 1) * 6;
    const int progressId = index == 0 ? IDF_OPERATION :
                                          IDC_PROGRESS_STREAM2_BAR + (index - 1) * 6;
    ShowWindow(GetDlgItem(dialog, fileLabelId), SW_SHOWNA);
    ShowWindow(GetDlgItem(dialog, progressId), SW_SHOWNA);
}

void CProgressDialog::SetParallelProgress(const CParallelProgressData* data, BOOL repaint, BOOL layout)
{
    if (data == NULL)
        return;
    // This synchronous snapshot is newer than any regular operation text
    // queued before parallel planning completed. Do not let the dialog timer
    // replay that stale cache over the first parallel stream.
    CacheIsDirty = FALSE;
    OperationProgressCacheIsDirty = FALSE;
    int activeCount = data->ActiveCount;
    if (activeCount < 0)
        activeCount = 0;
    if (activeCount > COPYMOVE_MAX_PARALLEL_STREAMS)
        activeCount = COPYMOVE_MAX_PARALLEL_STREAMS;
    int displayCount = data->DisplayCount;
    if (displayCount < activeCount)
        displayCount = activeCount;
    if (displayCount > COPYMOVE_MAX_PARALLEL_STREAMS)
        displayCount = COPYMOVE_MAX_PARALLEL_STREAMS;
    const BOOL layoutChanged = displayCount != ActiveParallelProgressStreams;
    const BOOL atomicUpdate = layoutChanged || data->ResetSlots;
    if (layoutChanged && layout)
        LayoutActiveProgressStreams(displayCount, FALSE);

    for (int index = 0; index < activeCount; index++)
    {
        const CParallelProgressStreamData& stream = data->Streams[index];
        SetParallelProgressSlotActive(HWindow, index, stream.Active);
        if (!stream.Active)
            continue;
        if (index == 0)
        {
            if (OperationText != NULL) OperationText->SetText(stream.Operation);
            if (Source != NULL) Source->SetTextToDblQuotesIfNeeded(stream.Source);
            SetProgressStaticTextIfChanged(HPreposition, stream.Preposition);
            if (Target != NULL) Target->SetTextToDblQuotesIfNeeded(stream.Target);
            if (Operation != NULL) Operation->SetProgress(stream.Progress);
        }
        else
        {
            const int extra = index - 1;
            SetProgressStaticTextIfChanged(GetDlgItem(HWindow, IDC_PROGRESS_STREAM2_OPERATION + extra * 6), stream.Operation);
            if (ParallelSources[extra] != NULL) ParallelSources[extra]->SetTextToDblQuotesIfNeeded(stream.Source);
            SetProgressStaticTextIfChanged(GetDlgItem(HWindow, IDC_PROGRESS_STREAM2_PREPOSITION + extra * 6), stream.Preposition);
            if (ParallelTargets[extra] != NULL) ParallelTargets[extra]->SetTextToDblQuotesIfNeeded(stream.Target);
            if (ParallelOperations[extra] != NULL) ParallelOperations[extra]->SetProgress(stream.Progress);
        }
    }
    if (data->ResetSlots)
    {
        for (int index = 0; index < displayCount; index++)
        {
            if (index < activeCount && data->Streams[index].Active)
                continue;
            SetParallelProgressSlotActive(HWindow, index, FALSE);
            if (index == 0)
            {
                if (OperationText != NULL) OperationText->SetText("");
                if (Source != NULL) Source->SetText("");
                SetProgressStaticTextIfChanged(HPreposition, "");
                if (Target != NULL) Target->SetText("");
                if (Operation != NULL) Operation->SetProgress(0);
            }
            else
            {
                const int extra = index - 1;
                SetProgressStaticTextIfChanged(GetDlgItem(HWindow, IDC_PROGRESS_STREAM2_OPERATION + extra * 6), "");
                if (ParallelSources[extra] != NULL) ParallelSources[extra]->SetText("");
                SetProgressStaticTextIfChanged(GetDlgItem(HWindow, IDC_PROGRESS_STREAM2_PREPOSITION + extra * 6), "");
                if (ParallelTargets[extra] != NULL) ParallelTargets[extra]->SetText("");
                if (ParallelOperations[extra] != NULL) ParallelOperations[extra]->SetProgress(0);
            }
        }
    }
    if (atomicUpdate && repaint)
    {
        UINT redrawFlags = RDW_INVALIDATE | RDW_ALLCHILDREN;
        if (layoutChanged && layout)
            redrawFlags |= RDW_ERASE;
        RedrawWindow(HWindow, NULL, NULL, redrawFlags);
    }
}

void CProgressDialog::SetDlgTitle(BOOL minimized)
{
    const std::string progressCaption = GetProgressCaption();
    TaskBarList3.SetProgressState(
        !ShowPause ? TBPF_PAUSED :
        (SummaryProgress < 0 ? TBPF_INDETERMINATE : TBPF_NORMAL));
    if (RunningInOwnThread)
    {
        std::string title;
        if (ShowPause)
        {
            if (SummaryProgress >= 0)
            {
                char percent[16];
                sprintf_s(percent, "(%d %%) ", (int)((min(1000, SummaryProgress) /*+ 5*/) / 10)); // no rounding (100% must appear only at 100% and not at 99.5%)
                title = percent;
            }
            title += progressCaption;
        }
        else
        {
            title = "(";
            int pausedTextID = IDS_PROGDLGPAUSED;
            if (AutoPaused)
            {
                switch (QueueWaitReason)
                {
                case CSWR_PHYSICAL_DEVICE_CONFLICT:
                    pausedTextID = IDS_PROGDLGQUEUE_DEVICE;
                    break;
                case CSWR_SSD_NVME_STREAM_LIMIT:
                    pausedTextID = IDS_PROGDLGQUEUE_STREAMLIMIT;
                    break;
                case CSWR_UNKNOWN_FALLBACK:
                    pausedTextID = IDS_PROGDLGQUEUE_UNKNOWN;
                    break;
                default:
                    pausedTextID = IDS_PROGDLGQUEUE_EXPLICIT;
                    break;
                }
            }
            title += LoadStr(pausedTextID);
            title += ") ";
            title += AutoPaused && Script != NULL && Script->WaitInQueueSubject != NULL ? Script->WaitInQueueSubject : progressCaption;
            if (AutoPaused && Script != NULL && Script->WaitInQueueSubject != NULL)
                title += SchedulingTitleSuffix;
        }
        if (GetWindowTextLength(HWindow) != (int)title.length())
            SetWindowText(HWindow, title.c_str());
        else
        {
            std::vector<char> oldCaption(title.length() + 1);
            GetWindowText(HWindow, oldCaption.data(), (int)oldCaption.size());
            if (title != oldCaption.data())
                SetWindowText(HWindow, title.c_str());
        }
    }
    else
    {
        if (minimized)
        {
            std::string title;
            if (ShowPause)
            {
                char percent[16];
                sprintf_s(percent, "(%d %%) ", (int)((min(1000, SummaryProgress) /*+ 5*/) / 10)); // no rounding (100% must appear only at 100% and not at 99.5%)
                title = percent;
                title += MAINWINDOW_NAME;
                title += ": ";
                title += progressCaption;
            }
            else
            {
                title = "(";
                title += LoadStr(IDS_PROGDLGPAUSED);
                title += ") ";
                title += MAINWINDOW_NAME;
                title += ": ";
                title += progressCaption;
            }

            MainWindow->SetWindowTitle(title.c_str());
        }
        else
            MainWindow->SetWindowTitle();
    }
}

void CProgressDialog::SetWindowIcon()
{
    if (RunningInOwnThread)
    {
        // from XP the taskbar shows the application icon even for windows without an assigned icon
        // because we do not control which icon the OS shows (it probably uses the default EXE icon),
        // set the correct icon for the dialog to avoid this problem
        int resID = MainWindowIcons[Configuration.GetMainWindowIconIndex()].IconResID;
        SendMessage(HWindow, WM_SETICON, ICON_BIG,
                    (LPARAM)HANDLES(LoadIcon(HInstance, MAKEINTRESOURCE(resID))));
    }
}

void NotifyNativeBrokerActivity(HWND dialog, bool active)
{
    SendMessage(dialog, WM_USER_UAC_PROGRESS_ACTIVE, active, 0);
}

void CProgressDialog::SetBrokerActive(bool active)
{
    // Restore the original caption icon when the privileged part of the operation ends.
    if (active == BrokerShieldVisible)
        return;
    if (active)
    {
        if (BrokerShieldIcon == NULL)
        {
            SHSTOCKICONINFO info{};
            info.cbSize = sizeof(info);
            if (FAILED(SHGetStockIconInfo(SIID_SHIELD, SHGSI_ICON | SHGSI_SMALLICON, &info)))
                return;
            BrokerShieldIcon = info.hIcon;
        }
        PreviousSmallIcon = (HICON)SendMessage(HWindow, WM_SETICON, ICON_SMALL, (LPARAM)BrokerShieldIcon);
    }
    else
    {
        SendMessage(HWindow, WM_SETICON, ICON_SMALL, (LPARAM)PreviousSmallIcon);
        PreviousSmallIcon = NULL;
    }
    BrokerShieldVisible = active;
}

int CProgressDialog::GetSelectedConflictIndex() const
{
    if (HConflictOperations == NULL || Script == NULL)
        return -1;
    int row = ListView_GetNextItem(HConflictOperations, -1, LVNI_SELECTED);
    if (row < 0)
        return -1;
    LVITEM item = {};
    item.mask = LVIF_PARAM;
    item.iItem = row;
    if (!ListView_GetItem(HConflictOperations, &item) || item.lParam < 0 || item.lParam >= Script->Count)
        return -1;
    return (int)item.lParam;
}

int CProgressDialog::GetConflictActionIndex() const
{
    const int selectedIndex = GetSelectedConflictIndex();
    return selectedIndex >= 0 ? selectedIndex : ConflictPromptIndex;
}

class CConflictPromptPresentationGuard
{
public:
    explicit CConflictPromptPresentationGuard(CProgressDialog* dialog) : Dialog(dialog)
    {
        Dialog->BeginConflictPromptPresentation();
    }

    ~CConflictPromptPresentationGuard()
    {
        Dialog->EndConflictPromptPresentation();
    }

private:
    CProgressDialog* Dialog;
};
void CProgressDialog::BeginConflictPromptPresentation()
{
    if (ConflictPromptActive)
        return;
    ConflictPromptActive = TRUE;
    ConflictRefreshDeferred = TRUE;
}

void CProgressDialog::EndConflictPromptPresentation()
{
    if (!ConflictPromptActive)
        return;

    // The modal loop is over before any child, list, layout or visibility state
    // is changed. Apply only the newest payload kind, then derive conflict state
    // and geometry once from the immutable template and latched stream count.
    ConflictPromptActive = FALSE;
    const CDeferredProgressKind progressKind = DeferredProgressKind;
    CParallelProgressData* parallel = DeferredParallelProgress;
    int displayCount = ActiveParallelProgressStreams;
    if (progressKind == dpkParallel && parallel != NULL)
    {
        displayCount = max(parallel->DisplayCount, parallel->ActiveCount);
        if (displayCount < 1) displayCount = 1;
        if (displayCount > COPYMOVE_MAX_PARALLEL_STREAMS)
            displayCount = COPYMOVE_MAX_PARALLEL_STREAMS;
    }
    DeferredParallelProgress = NULL;
    DeferredProgressKind = dpkNone;

    // Ending the worker can close this window during the nested modal loop.
    // The deferred payload is still ours even when there is no UI to update.
    if (Script == NULL || HWindow == NULL || !IsWindow(HWindow))
    {
        if (parallel != NULL) FreeParallelProgressMessage(parallel);
        ConflictRefreshDeferred = FALSE;
        return;
    }

    if (progressKind == dpkParallel && parallel != NULL)
    {
        ParallelProgressActive = TRUE;
        SetParallelProgress(parallel, FALSE, FALSE);
    }
    else if (progressKind == dpkRegular)
    {
        ParallelProgressActive = FALSE;
        SetParallelProgressRowVisible(HWindow, 0, TRUE);
        FlushCachedData();
    }
    if (parallel != NULL)
        FreeParallelProgressMessage(parallel);

    if (ConflictRefreshDeferred)
        RefreshConflictOperations(FALSE, FALSE);
    ConflictRefreshDeferred = FALSE;
    SetConflictPanelExpanded(ConflictPanelExpanded, FALSE, FALSE);
    ShowWindow(HConflictOperations, ConflictPanelExpanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SOLVE), ConflictPanelExpanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP), ConflictPanelExpanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_OVERWRITE_ALL), ConflictPanelExpanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP_ALL), ConflictPanelExpanded ? SW_SHOWNA : SW_HIDE);
    LayoutActiveProgressStreams(displayCount, FALSE);
    RedrawWindow(HWindow, NULL, NULL,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}
void CProgressDialog::PromptNextConflict()
{
    if (ConflictPromptActive || ConflictAutomaticPromptConsumed || Script == NULL ||
        Script->CopyMoveConflictMode != CMCM_SCAN_AHEAD ||
        CancelWorker || (CancelWorkerEvent != NULL && WaitForSingleObject(CancelWorkerEvent, 0) == WAIT_OBJECT_0))
        return;

    int index = -1;
    if (!Script->GetNextConflictPromptItem(index, ConflictPromptIndex))
        return;

    ConflictPromptIndex = index;
    CConflictPromptPresentationGuard presentation(this);
    // Operation/dialog lifetime policy: opening the first automatic prompt consumes
    // the only automatic admission, regardless of its eventual result.
    ConflictAutomaticPromptConsumed = TRUE;
    CCopyMoveConflictDecisionSnapshot conflict;
    COperations* const promptScript = Script;
    const HWND promptWindow = HWindow;
    BOOL decided = FALSE;
    if (Script->GetConflictDecisionSnapshot(index, conflict))
    {
        COperation& operation = Script->At(index);
        const std::string targetName = operation.TargetName != NULL ? operation.TargetName : "";
        const std::string sourceName = operation.SourceName != NULL ? operation.SourceName : "";
        char targetInfo[101], sourceInfo[101];
        std::wstring targetPath = operation.TargetNameWValid ? operation.TargetNameW :
            SalMultiByteToWidePath(targetName.c_str(), IsValidPathUtf8Text(targetName.c_str()) ? CP_UTF8 : CP_ACP);
        std::wstring sourcePath = operation.SourceNameWValid ? operation.SourceNameW :
            SalMultiByteToWidePath(sourceName.c_str(), IsValidPathUtf8Text(sourceName.c_str()) ? CP_UTF8 : CP_ACP);
        if (!targetPath.empty() && !sourcePath.empty())
        {
            targetPath = SalPathAddExtendedPrefixW(targetPath.c_str());
            sourcePath = SalPathAddExtendedPrefixW(sourcePath.c_str());
            BOOL failed = FALSE;
            HANDLE target = HANDLES_Q(CreateFileW(targetPath.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
            HANDLE source = HANDLES_Q(CreateFileW(sourcePath.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
            GetFileOverwriteInfo(targetInfo, _countof(targetInfo), target, targetName.c_str(), NULL, &failed);
            GetFileOverwriteInfo(sourceInfo, _countof(sourceInfo), source, sourceName.c_str(), NULL, &failed);
            if (target != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(target));
            if (source != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(source));
            COverwriteDlg dlg(promptWindow, targetName.c_str(), targetInfo, sourceName.c_str(),
                              sourceInfo, FALSE, conflict.Conflict.Type == cmctDirectoryExists);
            int ret = (int)dlg.Execute();
            if (Script != promptScript || HWindow != promptWindow || !IsWindow(promptWindow) || CancelWorker ||
                (CancelWorkerEvent != NULL && WaitForSingleObject(CancelWorkerEvent, 0) == WAIT_OBJECT_0))
                return;
            if (ret == IDYES || ret == IDB_ALL || ret == IDB_SKIP || ret == IDB_SKIPALL)
            {
                const auto decision = ret == IDYES || ret == IDB_ALL ? cmcdOverwrite : cmcdSkip;
                decided = Script == promptScript && !CancelWorker &&
                    Script->ResolveConflictSnapshot(conflict, decision, ret == IDB_ALL || ret == IDB_SKIPALL);
                if (!decided && Script == promptScript && !CancelWorker)
                {
                    CCopyMoveConflictSnapshot current;
                    ConflictPromptIndex = -1;
                    if (Script->GetConflictSnapshot(index, current))
                    {
                        // A changed generation needs a new native decision, not
                        // the answer just given for its predecessor.
                        ConflictAutomaticPromptConsumed = FALSE;
                        PostMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0);
                    }
                }
            }
            else
                ConflictPromptIndex = index;
        }
    }
    if (decided)
    {
        ConflictPromptIndex = -1;
        PostMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0);
    }
}

void CProgressDialog::SetConflictPanelExpanded(BOOL expanded, BOOL repaint, BOOL layout)
{
    if (HConflictOperations == NULL || ConflictPanelExpanded == expanded)
        return;
    ConflictPanelExpanded = expanded;
    if (ConflictPromptActive)
    {
        ConflictRefreshDeferred = TRUE;
        return;
    }
    ShowWindow(HConflictOperations, expanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SOLVE), expanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP), expanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_OVERWRITE_ALL), expanded ? SW_SHOWNA : SW_HIDE);
    ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP_ALL), expanded ? SW_SHOWNA : SW_HIDE);
    if (layout)
        LayoutActiveProgressStreams(ActiveParallelProgressStreams, FALSE);
    if (repaint)
        RedrawWindow(HWindow, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}
void CProgressDialog::RefreshConflictOperations(BOOL repaint, BOOL layout)
{
    if (ConflictPromptActive)
    {
        ConflictRefreshDeferred = TRUE;
        return;
    }
    if (Script == NULL || HConflictOperations == NULL || Script->CopyMoveConflictMode != CMCM_SCAN_AHEAD)
        return;
    int pending = Script->GetDeferredConflictCount();
    int scanned = Script->GetConflictScannedCount();
    int version = Script->GetConflictListVersion();
    char status[160];
    DWORD_PTR statusArgs[4];
    statusArgs[0] = reinterpret_cast<DWORD_PTR>(LoadStr(Script->IsConflictScanActive() ? IDS_COPYMOVE_CONFLICT_ACTIVE : IDS_COPYMOVE_CONFLICT_FINISHED));
    statusArgs[1] = static_cast<DWORD_PTR>(pending);
    statusArgs[2] = static_cast<DWORD_PTR>(scanned);
    statusArgs[3] = static_cast<DWORD_PTR>(Script->Count);
    FormatMessageA(FORMAT_MESSAGE_FROM_STRING | FORMAT_MESSAGE_ARGUMENT_ARRAY,
                   LoadStr(IDS_COPYMOVE_CONFLICT_SCAN_STATUS), 0, 0, status,
                   static_cast<DWORD>(_countof(status)), reinterpret_cast<va_list*>(statusArgs));
    SetDlgItemText(HWindow, IDC_PROGRESS_CONFLICT_STATUS, status);
    if (version != ConflictListVersion)
    {
        int selectedIndex = GetSelectedConflictIndex();
        const int selectionRowAfterRemoval = ConflictSelectionRowAfterRemoval;
        ConflictSelectionRowAfterRemoval = -1;
        std::vector<CCopyMoveConflictSnapshot> conflicts;
        Script->GetDeferredConflicts(conflicts);
        SendMessage(HConflictOperations, WM_SETREDRAW, FALSE, 0);
        ListView_DeleteAllItems(HConflictOperations);
        for (size_t itemIndex = 0; itemIndex < conflicts.size(); itemIndex++)
        {
            int scriptIndex = conflicts[itemIndex].ScriptIndex;
            COperation* op = &Script->At(scriptIndex);
            LVITEM item = {};
            item.mask = LVIF_TEXT | LVIF_PARAM;
            item.iItem = ListView_GetItemCount(HConflictOperations);
            item.pszText = const_cast<char*>(op->TargetName != NULL ? op->TargetName : "");
            item.lParam = scriptIndex;
            int row = ListView_InsertItem(HConflictOperations, &item);
            const char* conflictType = conflicts[itemIndex].Type == cmctDirectoryExists
                ? LoadStr(IDS_COPYMOVE_CONFLICT_DIRECTORY)
                : conflicts[itemIndex].Type == cmctTypeMismatch
                    ? LoadStr(IDS_COPYMOVE_CONFLICT_TYPE_MISMATCH)
                    : LoadStr(IDS_COPYMOVE_CONFLICT_FILE);
            ListView_SetItemText(HConflictOperations, row, 1, const_cast<char*>(conflictType));
            const char* conflictStatus = LoadStr(IDS_COPYMOVE_CONFLICT_WAITING);
            if (conflicts[itemIndex].State == cmisSkip) conflictStatus = LoadStr(IDS_COPYMOVE_CONFLICT_SKIPPED);
            else if (conflicts[itemIndex].State == cmisReady || conflicts[itemIndex].State == cmisOverwrite) conflictStatus = LoadStr(IDS_COPYMOVE_CONFLICT_READY);
            else if (conflicts[itemIndex].State == cmisRunning) conflictStatus = LoadStr(IDS_COPYMOVE_CONFLICT_RUNNING);
            else if (conflicts[itemIndex].State == cmisDone) conflictStatus = LoadStr(IDS_COPYMOVE_CONFLICT_DONE);
            else if (conflicts[itemIndex].State == cmisSuppressed) conflictStatus = LoadStr(IDS_COPYMOVE_CONFLICT_SUPPRESSED);
            ListView_SetItemText(HConflictOperations, row, 2, const_cast<char*>(conflictStatus));
            if (selectionRowAfterRemoval < 0 && scriptIndex == selectedIndex)
                ListView_SetItemState(HConflictOperations, row, LVIS_SELECTED | LVIS_FOCUSED,
                                      LVIS_SELECTED | LVIS_FOCUSED);
        }
        if (selectionRowAfterRemoval >= 0 && !conflicts.empty())
        {
            const int row = min(selectionRowAfterRemoval, (int)conflicts.size() - 1);
            ListView_SetItemState(HConflictOperations, row, LVIS_SELECTED | LVIS_FOCUSED,
                                  LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(HConflictOperations, row, FALSE);
        }
        SendMessage(HConflictOperations, WM_SETREDRAW, TRUE, 0);
        InvalidateRect(HConflictOperations, NULL, TRUE);
        ConflictListVersion = version;
    }
    const int previousVisibleCount = ConflictVisibleCount;
    ConflictVisibleCount = pending;
    if (pending == 0)
        SetConflictPanelExpanded(FALSE, repaint, layout);
    else if (previousVisibleCount == 0 && pending > 0)
        SetConflictPanelExpanded(TRUE, repaint, layout);
    BOOL selected = GetConflictActionIndex() >= 0;
    EnableWindow(GetDlgItem(HWindow, IDC_PROGRESS_SOLVE), selected);
    EnableWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP), selected);
    EnableWindow(GetDlgItem(HWindow, IDC_PROGRESS_OVERWRITE_ALL), pending > 0);
    EnableWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP_ALL), pending > 0);
}

INT_PTR
CProgressDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    SLOW_CALL_STACK_MESSAGE4("CProgressDialog::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        if (WinLib_DarkMode_ShouldApplyDialogTree(HWindow))
        {
            DarkModeApplyTree(HWindow);
            DarkModeRefreshTitleBar(HWindow);
            DarkModeApplyStaticTextColors(HWindow, NULL);
            WinLib_DarkMode_PostDeferredRedraw(HWindow);
        }

        SetDlgItemText(HWindow, IDB_PAUSERESUME, LoadStr(IDS_PROGDLGPAUSE));

        if (!RunningInOwnThread)
            SetWindowText(HWindow, GetProgressCaption().c_str()); // in the modal version of the dialog this is the only title setup

        SetWindowIcon();

        SetDlgTitle(FALSE);
        if ((OperationText = new CStaticText(HWindow, IDS_OPERATION, STF_CACHED_PAINT)) == NULL)
            TRACE_E(LOW_MEMORY);
        if ((Operation = new CProgressBar(HWindow, IDF_OPERATION)) == NULL)
            TRACE_E(LOW_MEMORY);
        if ((Summary = new CProgressBar(HWindow, IDF_SUMMARY)) == NULL)
            TRACE_E(LOW_MEMORY);
        if ((Source = new CStaticText(HWindow, IDS_SOURCE, STF_PATH_ELLIPSIS | STF_CACHED_PAINT)) == NULL)
            TRACE_E(LOW_MEMORY);
        if ((Target = new CStaticText(HWindow, IDS_TARGET, STF_PATH_ELLIPSIS | STF_CACHED_PAINT)) == NULL)
            TRACE_E(LOW_MEMORY);
        static const int extraSourceIds[7] = {IDC_PROGRESS_STREAM2_SOURCE, IDC_PROGRESS_STREAM3_SOURCE, IDC_PROGRESS_STREAM4_SOURCE, IDC_PROGRESS_STREAM5_SOURCE, IDC_PROGRESS_STREAM6_SOURCE, IDC_PROGRESS_STREAM7_SOURCE, IDC_PROGRESS_STREAM8_SOURCE};
        static const int extraTargetIds[7] = {IDC_PROGRESS_STREAM2_TARGET, IDC_PROGRESS_STREAM3_TARGET, IDC_PROGRESS_STREAM4_TARGET, IDC_PROGRESS_STREAM5_TARGET, IDC_PROGRESS_STREAM6_TARGET, IDC_PROGRESS_STREAM7_TARGET, IDC_PROGRESS_STREAM8_TARGET};
        static const int extraProgressIds[7] = {IDC_PROGRESS_STREAM2_BAR, IDC_PROGRESS_STREAM3_BAR, IDC_PROGRESS_STREAM4_BAR, IDC_PROGRESS_STREAM5_BAR, IDC_PROGRESS_STREAM6_BAR, IDC_PROGRESS_STREAM7_BAR, IDC_PROGRESS_STREAM8_BAR};
        static const int extraFileLabelIds[7] = {IDC_PROGRESS_STREAM2_FILELABEL, IDC_PROGRESS_STREAM3_FILELABEL, IDC_PROGRESS_STREAM4_FILELABEL, IDC_PROGRESS_STREAM5_FILELABEL, IDC_PROGRESS_STREAM6_FILELABEL, IDC_PROGRESS_STREAM7_FILELABEL, IDC_PROGRESS_STREAM8_FILELABEL};
        char fileLabel[32];
        GetDlgItemText(HWindow, IDC_STATIC_1, fileLabel, _countof(fileLabel));
        for (int parallelIndex = 0; parallelIndex < 7; parallelIndex++)
        {
            ParallelSources[parallelIndex] = new CStaticText(HWindow, extraSourceIds[parallelIndex], STF_PATH_ELLIPSIS | STF_CACHED_PAINT);
            ParallelTargets[parallelIndex] = new CStaticText(HWindow, extraTargetIds[parallelIndex], STF_PATH_ELLIPSIS | STF_CACHED_PAINT);
            ParallelOperations[parallelIndex] = new CProgressBar(HWindow, extraProgressIds[parallelIndex]);
            SetDlgItemText(HWindow, extraFileLabelIds[parallelIndex], fileLabel);
        }

        if (!Script->ShowStatus)
        {
            ShowWindow(GetDlgItem(HWindow, IDT_STATUS), SW_HIDE);
            Status = NULL;
        }
        else
        {
            if ((Status = new CStaticText(HWindow, IDT_STATUS, STF_CACHED_PAINT)) == NULL)
                TRACE_E(LOW_MEMORY);
        }
        if (Script->ShowStatus || Script->ExternalProgress != NULL)
        {
            new CButton(HWindow, IDB_PAUSERESUME, BTF_DROPDOWN);
        }

        // A storage-aware copy can publish its first parallel payload only
        // after the worker has preflighted the batch.  Do not paint the
        // one-stream template in the meantime, otherwise the dialog visibly
        // jumps from one block to the configured parallel count.
        if (Script != NULL && Script->CopyMoveConflictMode != CMCM_SCAN_AHEAD &&
            Script->IsCopyOperation && Script->CopyMoveTransferMode == CMS_STORAGE_AWARE &&
            Script->OperationSchedulingOverride != COSO_WAIT_ALL && Script->Count > 1 &&
            max(Configuration.CopyMoveSsdParallelFiles,
                Configuration.CopyMoveNvmeParallelFiles) > 1)
        {
            DelayParallelProgressShow = TRUE;
            ShowWindow(HWindow, SW_HIDE);
        }

        HPreposition = GetDlgItem(HWindow, IDS_PREPOSITION);
        if (Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
        {
            HConflictOperations = GetDlgItem(HWindow, IDC_PROGRESS_OPERATIONS);
#ifdef new
#undef new
#define RESTORE_CONFLICT_LINK_DEBUG_NEW_MACRO
#endif
            ConflictScanLink = new (std::nothrow) CHyperLink(HWindow, IDC_PROGRESS_CONFLICT_SCAN_LINK, STF_DOTUNDERLINE | STF_HYPERLINK_COLOR);
#ifdef RESTORE_CONFLICT_LINK_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_CONFLICT_LINK_DEBUG_NEW_MACRO
#endif
            if (ConflictScanLink != NULL)
            {
                ConflictScanLink->SetText(LoadStr(IDS_COPYMOVE_CONFLICT_SCAN_LINK));
                ConflictScanLink->SetActionShowHint(LoadStr(IDS_COPYMOVE_CONFLICT_SCAN_LINK));
                ConflictScanLink->SetActionPostCommand(IDC_PROGRESS_CONFLICT_SCAN_LINK);
            }
            ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_CONFLICT_STATUS), SW_SHOW);
            ShowWindow(HConflictOperations, SW_HIDE);
            ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SOLVE), SW_HIDE);
            ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP), SW_HIDE);
            ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_OVERWRITE_ALL), SW_HIDE);
            ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_SKIP_ALL), SW_HIDE);
            ShowWindow(GetDlgItem(HWindow, IDC_PROGRESS_CONFLICT_SCAN_LINK), SW_SHOW);
            LVCOLUMN column = {};
            column.mask = LVCF_TEXT | LVCF_WIDTH;
            column.cx = 245;
            column.pszText = LoadStr(IDS_COPYMOVE_CONFLICT_COLUMN_OPERATION);
            ListView_InsertColumn(HConflictOperations, 0, &column);
            column.cx = 95;
            column.pszText = LoadStr(IDS_COPYMOVE_CONFLICT_COLUMN_TYPE);
            ListView_InsertColumn(HConflictOperations, 1, &column);
            column.pszText = LoadStr(IDS_COPYMOVE_CONFLICT_COLUMN_STATUS);
            ListView_InsertColumn(HConflictOperations, 2, &column);
            ListView_SetExtendedListViewStyle(HConflictOperations, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
            RECT conflictPanel = {0, 0, 0, 102};
            MapDialogRect(HWindow, &conflictPanel);
            ConflictLayoutExtension = conflictPanel.bottom;
            RefreshConflictOperations();
        }

        // Capture named sections directly from the selected resource template.
        // These coordinates are immutable for the lifetime of the operation.
        const int sectionIds[] = {IDC_STATIC_2, IDF_SUMMARY, IDT_STATUS,
                                  IDC_PROGRESS_CONFLICT_SCAN_LINK, IDC_PROGRESS_CONFLICT_STATUS,
                                  IDC_PROGRESS_OPERATIONS, IDC_PROGRESS_SOLVE, IDC_PROGRESS_SKIP,
                                  IDC_PROGRESS_OVERWRITE_ALL, IDC_PROGRESS_SKIP_ALL,
                                  IDB_MINIMIZE, IDB_PAUSERESUME, IDCANCEL};
        RECT* sectionRects[] = {&TemplateLayout.TotalLabel, &TemplateLayout.TotalBar,
                                &TemplateLayout.Status, &TemplateLayout.ConflictLink,
                                &TemplateLayout.ConflictStatus, &TemplateLayout.ConflictTable,
                                &TemplateLayout.ConflictActions[0], &TemplateLayout.ConflictActions[1],
                                &TemplateLayout.ConflictActions[2], &TemplateLayout.ConflictActions[3],
                                &TemplateLayout.Footer[0], &TemplateLayout.Footer[1],
                                &TemplateLayout.Footer[2]};
        for (int index = 0; index < _countof(sectionIds); ++index)
        {
            HWND window = GetDlgItem(HWindow, sectionIds[index]);
            if (window == NULL) continue;
            GetWindowRect(window, sectionRects[index]);
            POINT topLeft = {sectionRects[index]->left, sectionRects[index]->top};
            ScreenToClient(HWindow, &topLeft);
            const int width = sectionRects[index]->right - sectionRects[index]->left;
            const int height = sectionRects[index]->bottom - sectionRects[index]->top;
            sectionRects[index]->left = topLeft.x;
            sectionRects[index]->top = topLeft.y;
            sectionRects[index]->right = topLeft.x + width;
            sectionRects[index]->bottom = topLeft.y + height;
        }
        RECT dialogRect;
        GetWindowRect(HWindow, &dialogRect);
        TemplateLayout.DialogWidth = dialogRect.right - dialogRect.left;
        TemplateLayout.DialogHeight = dialogRect.bottom - dialogRect.top;
        TemplateLayout.Captured = TRUE;
        if (Script != NULL && Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
        {
            ConflictPanelExpanded = TRUE;
            LayoutConflictPanelExpanded = TRUE;
            SetConflictPanelExpanded(FALSE);
        }

        BOOL useSpeedLimit = FALSE;
        DWORD speedLimit;
        Script->GetSpeedLimit(&useSpeedLimit, &speedLimit);
        Script->StorageUse.StreamDemand =
            Script->IsCopyOperation && !useSpeedLimit &&
                    Script->CopyMoveTransferMode == CMS_STORAGE_AWARE
                ? GetCopyOperationStreamDemand(Script,
                                               Configuration.CopyMoveSsdParallelFiles,
                                               Configuration.CopyMoveNvmeParallelFiles)
                : 1;
        // Latch the operation geometry before starting any worker. Scan-ahead
        // may initially admit fewer leases, but activity never changes row count.
        LayoutActiveProgressStreams(Script->StorageUse.StreamDemand);

        PostMessage(HWindow, WM_USER_PROGRDLGSTART, 0, 0); // probably needless on W2K+: delay the start of the worker thread

        if (Parent == NULL && ProgrDlgData != NULL)
        {
            MultiMonCenterWindowByRect(HWindow, ProgrDlgData->MainWndRectClipR, ProgrDlgData->MainWndRectByR);
            return CDialog::DialogProc(uMsg, wParam, lParam); // skip CCommonDialog::DialogProc()
        }
        else
            break;
    }

    case WM_USER_PROGRDLGSTART: // probably needless on W2K+: just a delayed worker thread start
    {
        //--- creation of synchronization objects
        WContinue = HANDLES(CreateEvent(NULL, FALSE, FALSE, NULL));
        if (WContinue == NULL)
        {
            TRACE_E("Unable to create WContinue event.");
            EndDialog(HWindow, IDABORT); // fatal error
            break;
        }
        WorkerNotSuspended = HANDLES(CreateEvent(NULL, TRUE, TRUE, NULL));
        CancelWorkerEvent = HANDLES(CreateEvent(NULL, TRUE, FALSE, NULL));
        if (WorkerNotSuspended == NULL || CancelWorkerEvent == NULL)
        {
            TRACE_E("Unable to create WorkerNotSuspended event.");
            if (WorkerNotSuspended != NULL) HANDLES(CloseHandle(WorkerNotSuspended));
            WorkerNotSuspended = NULL;
            if (CancelWorkerEvent != NULL) HANDLES(CloseHandle(CancelWorkerEvent));
            CancelWorkerEvent = NULL;
            HANDLES(CloseHandle(WContinue));
            WContinue = NULL;
            EndDialog(HWindow, IDABORT); // fatal error
            break;
        }
        BOOL startPaused = FALSE;
        QueueWaitReason = CSWR_NONE;
        if (Script->IsCopyOrMoveOperation && OperationsQueue.AddOperation(
                HWindow, Script->OperationSchedulingPolicy, Script->OperationSchedulingOverride,
                &startPaused, &QueueWaitReason, &Script->StorageUse))
        {
            IsInQueue = TRUE;
            if (startPaused)
            {
                AutoPaused = TRUE;
                ResetEvent(WorkerNotSuspended);
                ShowPause = FALSE;
                SetDlgItemText(HWindow, IDB_PAUSERESUME, LoadStr(ShowPause ? IDS_PROGDLGPAUSE : IDS_PROGDLGRESUME));
                SetDlgTitle(IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow));

                if (Script->WaitInQueueFrom != NULL && Script->WaitInQueueTo != NULL)
                {
                    if (OperationText != NULL)
                        OperationText->SetText(LoadStr(IDS_COPYINGFROM));
                    if (Source != NULL)
                        Source->SetTextToDblQuotesIfNeeded(Script->WaitInQueueFrom);
                    SetWindowText(HPreposition, LoadStr(IDS_COPYINGTO));
                    if (Target != NULL)
                        Target->SetTextToDblQuotesIfNeeded(Script->WaitInQueueTo);
                }
            }
        }

        if (Script->ProtectedTreeTransfer)
            EnableWindow(GetDlgItem(HWindow, IDB_PAUSERESUME), FALSE);
        if (!Script->ProtectedTreeTransfer || IsInQueue)
            Worker = StartWorker(Script, HWindow, AttrsData, ConvertData, WContinue,
                                 WorkerNotSuspended, CancelWorkerEvent, &CancelWorker, &OperationProgress,
                                 &SummaryProgress);
        if (Worker == NULL)
        {
            if (IsInQueue)
                OperationsQueue.OperationEnded(HWindow, TRUE, NULL);
            IsInQueue = FALSE;
            HANDLES(CloseHandle(WorkerNotSuspended));
            WorkerNotSuspended = NULL;
            HANDLES(CloseHandle(CancelWorkerEvent));
            CancelWorkerEvent = NULL;
            HANDLES(CloseHandle(WContinue));
            WContinue = NULL;
            EndDialog(HWindow, IDABORT); // fatal error
        }
        else
        {
            if (RunningInOwnThread)
            {
                if (ProgrDlgData != NULL)
                {
                    ProgressDlgArray.SetDlgData(ProgrDlgData->NewDlg, NULL, HWindow);
                    ProgrDlgData->OperationWasStarted = TRUE;
                    SetEvent(ProgrDlgData->ContEvent); // let the main thread continue (it waits for the dialog to open and the operation to start)
                    ProgrDlgData = NULL;
                }
                if (Configuration.AlwaysOnTop) // handle always-on-top at least "statically" (not in the system menu)
                    SetWindowPos(HWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
                if (startPaused)
                {
                    if (DelayParallelProgressShow)
                    {
                        DelayParallelProgressShow = FALSE;
                        ShowWindow(HWindow, SW_SHOWNOACTIVATE);
                    }
                    PostMessage(HWindow, WM_COMMAND, IDB_MINIMIZE, 0); // minimize the "waiting" operation immediately (nothing to watch, saves one step for the user)
                }
                else
                    SetForegroundWindow(HWindow);
            }
            if (!startPaused && (Status != NULL || Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD))
            {
                NextTimeLeftUpdateTime = GetTickCount();
                SetTimer(HWindow, IDT_UPDATESTATUS, IDT_UPDATESTATUS_PERIOD, NULL);
            }
        }
        return TRUE;
    }

        //--- setting controls and caption
    case WM_USER_PROGRDLG_CONFLICT_CHANGED:
    {
        if (Script != NULL)
        {
            Script->AcknowledgeConflictProgressNotification();
            if (ConflictPromptActive)
                ConflictRefreshDeferred = TRUE;
            else
            {
                RefreshConflictOperations();
                PromptNextConflict();
            }
        }
        return TRUE;
    }
    // Restore the invoking progress window on its own UI thread after consent.
    case Uac::restoreConsentForegroundMessage:
        Uac::RestoreConsentForeground(HWindow, reinterpret_cast<HWND>(wParam), static_cast<DWORD>(lParam));
        return TRUE;
#ifdef SAM_UAC_THIN_COPY_TEST
    case Uac::restoreThinProgressForegroundMessage:
    {
        ThinConsentReturned = false;
        const HWND foreground = reinterpret_cast<HWND>(wParam);
        const DWORD lastInput = static_cast<DWORD>(lParam);
        if (!ThinProgressSnapshotMatches(foreground, lastInput))
            return TRUE;
        Uac::RestoreConsentForeground(HWindow, foreground, lastInput);
        ThinConsentReturned = ThinProgressIsActive(HWindow, lastInput);
        return TRUE;
    }
#endif

    // Indicate privileged work only while the broker is active for this operation.
    case WM_USER_UAC_PROGRESS_ACTIVE:
        SetBrokerActive(wParam != 0);
        return TRUE;

    case WM_USER_SETDIALOG:
    {
        WPARAM progressWParam = wParam;
        LPARAM progressLParam = lParam;
        if (Script != NULL && Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
        {
            MSG queuedProgress;
            while (PeekMessage(&queuedProgress, HWindow, WM_USER_SETDIALOG,
                               WM_USER_SETDIALOG, PM_REMOVE))
            {
                if (queuedProgress.lParam == 2 || queuedProgress.lParam == 3)
                {
                    if (progressLParam == 2)
                        FreeParallelProgressMessage((CParallelProgressData*)progressWParam);
                    else if (progressLParam == 3)
                        FreeProgressMessage((CProgressData*)progressWParam);
                    progressWParam = queuedProgress.wParam;
                    progressLParam = queuedProgress.lParam;
                }
                // Numeric-only updates carry no payload; the shared progress
                // fields already contain their newest values.
            }
        }
        if (ConflictPromptActive)
        {
            if (progressLParam == 1 || progressLParam == 2)
            {
                CParallelProgressData* deferred =
                    AllocateParallelProgressMessage(*(const CParallelProgressData*)progressWParam);
                if (deferred != NULL)
                {
                    if (DeferredParallelProgress != NULL)
                        FreeParallelProgressMessage(DeferredParallelProgress);
                    DeferredParallelProgress = deferred;
                    DeferredProgressKind = dpkParallel;
                }
                if (progressLParam == 2)
                    FreeParallelProgressMessage((CParallelProgressData*)progressWParam);
            }
            else if (progressWParam != 0)
            {
                CProgressData* data = (CProgressData*)progressWParam;
                lstrcpyn(OperationCache, data->Operation, 100);
                lstrcpyn(PrepositionCache, data->Preposition, 100);
                lstrcpyn(SourceCache, data->Source, 2 * MAX_PATH);
                lstrcpyn(TargetCache, data->Target, 2 * MAX_PATH);
                CacheIsDirty = TRUE;
                DeferredProgressKind = dpkRegular;
                if (DeferredParallelProgress != NULL)
                {
                    FreeParallelProgressMessage(DeferredParallelProgress);
                    DeferredParallelProgress = NULL;
                }
                if (progressLParam == 3)
                    FreeProgressMessage(data);
            }
            if (OperationProgress != OperationProgressCache)
            {
                OperationProgressCache = OperationProgress;
                OperationProgressCacheIsDirty = TRUE;
            }
            if (SummaryProgress != SummaryProgressCache)
            {
                SummaryProgressCache = SummaryProgress;
                SummaryProgressCacheIsDirty = TRUE;
            }
            ConflictRefreshDeferred = TRUE;
            return TRUE;
        }
        if (progressLParam == 1 || progressLParam == 2)
        {
            ParallelProgressActive = TRUE;
            SetParallelProgress((const CParallelProgressData*)progressWParam);
            if (progressLParam == 2)
                FreeParallelProgressMessage((CParallelProgressData*)progressWParam);
        }
        CProgressData* data = (CProgressData*)progressWParam;
        const BOOL ownedRegularProgress = progressLParam == 3;
        const BOOL hasRegularProgress = data != NULL && progressLParam != 1 && progressLParam != 2;
        if (hasRegularProgress)
        {
            // A regular operation description marks the end of a parallel
            // batch (or means that this operation could not use the parallel
            // fast path).  Collapse the extra stream slots only here; the
            // ordinary progress updates sent while a batch is running carry
            // no CProgressData payload and must not reset the layout.
            const BOOL parallelBatchEnded = ParallelProgressActive;
            ParallelProgressActive = FALSE;
            SetParallelProgressRowVisible(HWindow, 0, TRUE);
            // Once parallel rows have been shown, keep the footer and buttons
            // fixed for the rest of this operation. Short sequential metadata
            // boundaries must not collapse and immediately regrow the dialog.
            lstrcpyn(OperationCache, data->Operation, 100);
            lstrcpyn(PrepositionCache, data->Preposition, 100);
            lstrcpyn(SourceCache, data->Source, 2 * MAX_PATH);
            lstrcpyn(TargetCache, data->Target, 2 * MAX_PATH);
            if (ownedRegularProgress)
            {
                FreeProgressMessage(data);
                data = NULL;
            }
            CacheIsDirty = TRUE;
            if (ActiveParallelProgressStreams == 1)
                LayoutActiveProgressStreams(1);
            else if (parallelBatchEnded)
            {
                // Keep the dialog size, but do not present completed files as
                // active during a sequential metadata boundary.
                for (int index = 1; index < ActiveParallelProgressStreams; index++)
                {
                    SetParallelProgressSlotActive(HWindow, index, FALSE);
                    const int extra = index - 1;
                    SetProgressStaticTextIfChanged(GetDlgItem(HWindow, IDC_PROGRESS_STREAM2_OPERATION + extra * 6), "");
                    if (ParallelSources[extra] != NULL) ParallelSources[extra]->SetText("");
                    SetProgressStaticTextIfChanged(GetDlgItem(HWindow, IDC_PROGRESS_STREAM2_PREPOSITION + extra * 6), "");
                    if (ParallelTargets[extra] != NULL) ParallelTargets[extra]->SetText("");
                    if (ParallelOperations[extra] != NULL) ParallelOperations[extra]->SetProgress(0);
                }
                FlushCachedData();
                RedrawWindow(HWindow, NULL, NULL,
                             RDW_INVALIDATE | RDW_ALLCHILDREN);
            }
        }

        if (OperationProgress != OperationProgressCache)
        {
            OperationProgressCache = OperationProgress;
            OperationProgressCacheIsDirty = TRUE;
        }

        if (SummaryProgress != SummaryProgressCache)
        {
            SummaryProgressCache = SummaryProgress;
            SummaryProgressCacheIsDirty = TRUE;
        }

        if (FirstUserSetDialog)
        {
            FirstUserSetDialog = FALSE;
            UpdateWindow(HWindow);
        }

        if (!TimerIsRunning)
        {
            // for updating data
            SetTimer(HWindow, IDT_REPAINT, 100, NULL);
            TimerIsRunning = TRUE;
            FlushCachedData();
        }

        // A parallel payload is the first reliable indication that the
        // storage-aware batch has been preflighted.  Keep the dialog hidden
        // until that payload arrives, instead of revealing the one-stream
        // template on an ordinary progress update.
        if (DelayParallelProgressShow &&
            (progressLParam == 1 || progressLParam == 2 || hasRegularProgress))
        {
            DelayParallelProgressShow = FALSE;
            ShowWindow(HWindow, SW_SHOWNOACTIVATE);
            UpdateWindow(HWindow);
        }

        return TRUE;
    }
        //--- worker request to show a dialog
    case WM_USER_DIALOG:
    {
        if (CancelWorker && wParam != WORKER_DIALOG_UAC_TREE_RESULT && wParam != WORKER_DIALOG_UAC_TRANSFER_UNKNOWN &&
            wParam != WORKER_DIALOG_UAC_DISK_RECOVERY_UNKNOWN
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            && wParam != WORKER_DIALOG_UAC_THIN_TERMINAL
#endif
            )
            return TRUE; // other worker prompts are suppressed after cancellation

        if (DelayParallelProgressShow)
        {
            // A prompt/error dialog can be requested before the first
            // parallel progress payload (for example when an existing target
            // needs overwrite confirmation).  Do not leave the progress
            // dialog hidden in that case.
            DelayParallelProgressShow = FALSE;
            ShowWindow(HWindow, SW_SHOWNOACTIVATE);
        }

        BOOL canFlash = RunningInOwnThread;
        if (IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow))
        {
            SetDlgTitle(FALSE);
            if (RunningInOwnThread)
                ShowWindow(HWindow, SW_SHOWNOACTIVATE /*SW_RESTORE*/); // activate minimized dlg
            else
                RestoreApp(MainWindow->HWindow, HWindow);
            if (Worker != NULL)
                SetThreadPriority(Worker, THREAD_PRIORITY_NORMAL);
        }
        else
            canFlash = TRUE;
        if (canFlash && GetForegroundWindow() != HWindow)
            FlashWindow(RunningInOwnThread ? HWindow : MainWindow->HWindow, TRUE);
        else
            canFlash = FALSE;

        //      EndSuspendMode();  // work interruption, time to refresh
        //      MainWindow->RefreshDiskFreeSpace();

        if (Status != NULL)
        { // we must stop showing the status
            KillTimer(HWindow, IDT_UPDATESTATUS);
            StatusPaused = TRUE;                                 // so that time-left and speed are not displayed
            PostMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0); // send one more timer so that the "paused" status is displayed
        }

        char** data = (char**)lParam;
        switch (wParam)
        {
        case 0:
        {
            CFileErrorDlg dlg(HWindow, data[1], data[2], data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 13:
        {
            CFileLockRecoveryDialogData* lockData = (CFileLockRecoveryDialogData*)lParam;
            CFileErrorDlg dlg(HWindow, lockData->Caption, lockData->FileName, lockData->Error,
                              FALSE, 0, lockData->ExactPath);
            *lockData->Result = (int)dlg.Execute();
            break;
        }

        case WORKER_DIALOG_UAC_OVERWRITE_PROBE:
        {
            auto* prompt = reinterpret_cast<CUacOverwriteProbePrompt*>(lParam);
            if (!prompt || WorkerOverwriteProbePromptActive) break;
            try
            {
                // Local ownership makes the visible data independent of list or
                // operation changes during the modal dispatch.
                CPathBuffer targetBuffer, sourceBuffer;
                const std::string targetName = Script && Script->RemapNameFrom ?
                    RemapNames(targetBuffer.Data(), targetBuffer.Capacity(), prompt->targetName.data(), Script) : prompt->targetName;
                const std::string sourceName = Script && Script->RemapNameFrom ?
                    RemapNames(sourceBuffer.Data(), sourceBuffer.Capacity(), prompt->sourceName.data(), Script) : prompt->sourceName;
                const std::string targetInfo = prompt->targetInfo, sourceInfo = prompt->sourceInfo;
                WorkerOverwriteProbePromptInvalidated = FALSE;
                struct PromptGuard
                {
                    BOOL& active;
                    explicit PromptGuard(BOOL& value) : active(value) { active = TRUE; }
                    ~PromptGuard() { active = FALSE; }
                } guard(WorkerOverwriteProbePromptActive);
                COverwriteDlg dlg(HWindow, targetName.c_str(), targetInfo.c_str(), sourceName.c_str(), sourceInfo.c_str(), prompt->singleItem);
                const int answer = static_cast<int>(dlg.Execute());
                prompt->result = CancelWorker || WorkerOverwriteProbePromptInvalidated ? IDCANCEL : answer;
            }
            catch (const std::bad_alloc&) { prompt->error = ERROR_NOT_ENOUGH_MEMORY; prompt->result = IDCANCEL; }
            break;
        }

        case 1:
        {
            char tmpName[MAX_PATH];
            char tmpName2[MAX_PATH];
            char *filename1, *filename2;
            if (Script != NULL && Script->RemapNameFrom != NULL)
            {
                filename1 = RemapNames(tmpName, MAX_PATH, data[1], Script);
                filename2 = RemapNames(tmpName2, MAX_PATH, data[3], Script);
            }
            else
            {
                filename1 = data[1];
                filename2 = data[3];
            }
            COverwriteDlg dlg(HWindow, filename1, data[2], filename2, data[4]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 2:
        {
            CHiddenOrSystemDlg dlg(HWindow, data[1], data[2], data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 3:
        {
            CCannotMoveDlg dlg(HWindow, IDD_CANNOTMOVE, data[1], data[2], data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 4:
        {
            CCannotMoveDlg dlg(HWindow, IDD_RENAMEDIR, data[1], data[2], data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 5:
        {
            CFileErrorDlg dlg(HWindow, data[0], data[1], data[2], FALSE, IDD_ERROR3);
            dlg.Execute();
            break;
        }

        case 6:
        {
            CErrorReadingADSDlg dlg(HWindow, data[1], data[2]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 7:
        {
            COverwriteDlg dlg(HWindow, data[1], data[2], data[3], data[4], FALSE, TRUE);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 8:
        {
            CFileErrorDlg dlg(HWindow, data[1], data[2], data[3], FALSE, IDD_CANNOTOPENADS);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 9:
        {
            CErrorSettingAttrsDlg dlg(HWindow, data[1], (DWORD)(DWORD_PTR)data[2], (DWORD)(DWORD_PTR)data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 10:
        {
            CErrorCopyingPermissionsDlg dlg(HWindow, data[1], data[2], (DWORD)(DWORD_PTR)data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 11:
        {
            CErrorCopyingDirTimeDlg dlg(HWindow, data[1], (DWORD)(DWORD_PTR)data[2]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case 12:
        {
            CConfirmEncryptionLossDlg dlg(HWindow, (BOOL)(INT_PTR)data[1], data[2], (BOOL)(INT_PTR)data[3]);
            *(int*)data[0] = (int)dlg.Execute();
            break;
        }

        case WORKER_DIALOG_UAC_TRANSFER:
        {
            auto& prompt = *reinterpret_cast<Uac::TransferPrompt*>(lParam);
            try
            {
                if (prompt.targetDenied && Script->ShieldedTransferTarget &&
                    prompt.request.MatchesTargetDirectory(*Script->ShieldedTransferTarget))
                {
                    Script->ShieldedTransferTarget.reset();
                    prompt.approved = !CancelWorker;
                    break;
                }
                const bool moving = prompt.request.IsMove();
                const bool tree = prompt.request.IsTree();
                int confirmText = moving ? IDS_UAC_MOVE_CONFIRM : IDS_UAC_COPY_CONFIRM;
                if (prompt.request.IsDirectoryMove())
                    confirmText = IDS_UAC_RENAME_DIRECTORY_CONFIRM;
                else if (prompt.request.IsOverwrite())
                    confirmText = prompt.request.IgnoresAds() ? IDS_UAC_COPY_OVERWRITE_IGNORE_ADS_CONFIRM : IDS_UAC_COPY_OVERWRITE_CONFIRM;
                else if (tree)
                    confirmText = IDS_UAC_TREE_COPY_CONFIRM;
                else if (prompt.request.PreservesSecurity())
                    confirmText = prompt.request.PreservesCompression() ? IDS_UAC_COPY_COMPRESSED_SECURITY_CONFIRM
                                                                         : IDS_UAC_COPY_SECURITY_CONFIRM;
                else if (prompt.request.PreservesEncryption())
                    confirmText = IDS_UAC_COPY_ENCRYPTED_CONFIRM;
                else if (prompt.request.PreservesCompression())
                    confirmText = IDS_UAC_COPY_COMPRESSED_CONFIRM;
                else if (prompt.request.IgnoresAds())
                    confirmText = IDS_UAC_COPY_IGNORE_ADS_CONFIRM;
    #ifdef SAM_UAC_THIN_COPY_TEST
                else if (prompt.kind == Uac::TransferPromptKind::ThinPlainCopy && !moving && !tree)
                    confirmText = IDS_UAC_THIN_COPY_CONFIRM;
    #endif
                // Tell the user when this consent also covers eligible items in the same job.
                const bool shareJob = Script->Count > 1 && prompt.request.CanShareJob();
                std::string message = std::string(LoadStr(confirmText)) + "\n\n" +
                                      prompt.sourcePath + "\n -> " + prompt.targetPath;
                if (shareJob && !prompt.request.IsScopedTree())
                {
                    auto parent = [](std::string_view path) { return path.substr(0, path.rfind('\\') + 1); };
                    message += std::string("\n\n") + LoadStr(IDS_UAC_TRANSFER_JOB_SCOPE) + "\n" +
                               std::string(parent(prompt.sourcePath)) + "\n -> " + std::string(parent(prompt.targetPath));
                }
                else if (Script->Count > 1 && !prompt.request.IsScopedTree())
                    message += std::string("\n\n") + LoadStr(IDS_UAC_BATCH_ITEM_SCOPE);
                const std::string alias = std::to_string(IDOK) + "\t" + LoadStr(IDS_AS_ADMIN_TITLE);
                MSGBOXEX_PARAMS confirm{};
                confirm.HParent = HWindow;
                confirm.Text = message.c_str();
                confirm.Caption = LoadStr(moving ? IDS_MOVE : IDS_COPY);
                confirm.Flags = MSGBOXEX_OKCANCEL | MSGBOXEX_ICONQUESTION | MSGBOXEX_DEFBUTTON2 | MSGBOXEX_SHIELDONOKBTN;
                confirm.AliasBtnNames = alias.c_str();
                prompt.approved = SalMessageBoxEx(&confirm) == IDOK && !CancelWorker;
#ifdef SAM_UAC_THIN_COPY_TEST
                prompt.batchScopeShownAndApproved = prompt.approved &&
                    prompt.kind == Uac::TransferPromptKind::ThinPlainCopy &&
                    shareJob && !prompt.request.IsScopedTree();
#endif
            }
            catch (const std::bad_alloc&)
            {
                // The worker must not mistake failure to construct the
                // dialog for a refusal or close previously approved sessions.
                prompt.approved = false;
                prompt.promptError = ERROR_NOT_ENOUGH_MEMORY;
            }
            break;
        }

        case WORKER_DIALOG_UAC_TRANSFER_PROMPT_ERROR:
        {
            // This is a pre-broker error, unlike an uncertain transfer
            // result. Cancellation takes precedence on the UI thread too.
            if (CancelWorker)
                break;
            DWORD error = static_cast<DWORD>(lParam);
            if (!CancelWorkerEvent)
                error = ERROR_INVALID_HANDLE;
            else
            {
                const DWORD wait = WaitForSingleObject(CancelWorkerEvent, 0);
                if (wait == WAIT_OBJECT_0)
                    break;
                if (wait == WAIT_FAILED)
                {
                    error = GetLastError();
                    if (error == ERROR_SUCCESS) error = ERROR_INVALID_HANDLE;
                }
                else if (wait != WAIT_TIMEOUT)
                    error = ERROR_INVALID_HANDLE;
            }
            SalMessageBox(HWindow, GetErrorText(error), LoadStr(IDS_ERRORCOPY), MB_OK | MB_ICONEXCLAMATION);
            break;
        }

        case WORKER_DIALOG_UAC_TRANSFER_UNKNOWN:
        {
            const bool moving = lParam != 0;
            SalMessageBox(HWindow, LoadStr(moving ? IDS_UAC_MOVE_UNKNOWN : IDS_UAC_COPY_UNKNOWN),
                          LoadStr(moving ? IDS_ERRORMOVE : IDS_ERRORCOPY), MB_OK | MB_ICONEXCLAMATION);
            break;
        }

        case WORKER_DIALOG_UAC_DISK_RECOVERY_UNKNOWN:
        {
            SalMessageBox(HWindow, LoadStr(IDS_UAC_DISK_RECOVERY_UNKNOWN),
                          LoadStr(lParam ? IDS_ERRORMOVE : IDS_ERRORCOPY), MB_OK | MB_ICONEXCLAMATION);
            break;
        }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        case WORKER_DIALOG_UAC_THIN_TERMINAL:
        {
            const auto& error = *reinterpret_cast<const CThinTerminalFileError*>(lParam);
            if (CancelWorker || (CancelWorkerEvent && WaitForSingleObject(CancelWorkerEvent, 0) == WAIT_OBJECT_0))
            {
                if (error.cleanupUncertain)
                    SalMessageBox(HWindow, LoadStr(IDS_UAC_COPY_UNKNOWN), LoadStr(IDS_ERRORCOPY), MB_OK | MB_ICONEXCLAMATION);
                break;
            }
            const char* description = GetErrorText(error.error);
            const char* target = error.target ? error.target : "";
            // Truncate only on a UTF-8 character boundary; other code pages
            // may still shorten an unusually long name conservatively.
            const auto prefix = [](const char* value, size_t limit) {
                size_t length = strnlen_s(value, limit + 1);
                if (length <= limit) return length;
                length = limit;
                while (length > 0 && (static_cast<unsigned char>(value[length]) & 0xc0) == 0x80) --length;
                return length;
            };
            const size_t descriptionLength = prefix(description, 800);
            const size_t targetLength = prefix(target, 3000);
            const char* warning = error.cleanupUncertain ? LoadStr(IDS_UAC_COPY_UNKNOWN) : "";
            const size_t warningLength = prefix(warning, 240);
            char text[4096];
            _snprintf_s(text, _countof(text), _TRUNCATE, "%.*s%s\n\n%.*s%s%s%.*s%s",
                        static_cast<int>(descriptionLength), description, description[descriptionLength] ? "..." : "",
                        static_cast<int>(targetLength), target, target[targetLength] ? "..." : "",
                        warningLength ? "\n\n" : "", static_cast<int>(warningLength), warning,
                        warning[warningLength] ? "..." : "");
            SalMessageBox(HWindow, text, LoadStr(error.caption), MB_OK | MB_ICONEXCLAMATION);
            break;
        }
#endif

        case WORKER_DIALOG_UAC_TREE_RESULT:
        {
            const auto& result = *reinterpret_cast<const Uac::Result*>(lParam);
            if (result.unknown || (result.error != ERROR_SUCCESS && result.error != ERROR_CANCELLED))
                SalMessageBox(HWindow, result.unknown ? LoadStr(IDS_UAC_TREE_COPY_UNKNOWN) : GetErrorText(result.error),
                              LoadStr(IDS_ERRORCOPY), MB_OK | MB_ICONEXCLAMATION);
            else if (result.error == ERROR_SUCCESS)
                MainWindow->PostChangeOnPathNotification(Script->WaitInQueueTo, TRUE);
            break;
        }

        case WORKER_DIALOG_UAC_METADATA:
        case WORKER_DIALOG_UAC_DELETE:
        {
            const bool deleting = wParam == WORKER_DIALOG_UAC_DELETE;
            auto& prompt = *reinterpret_cast<Uac::LeafPrompt*>(lParam);
            int confirmText = deleting ? IDS_UAC_DELETE_CONFIRM : IDS_UAC_METADATA_CONFIRM;
            int unknownText = deleting ? IDS_UAC_DELETE_UNKNOWN : IDS_UAC_METADATA_UNKNOWN;
            if (prompt.request.IsDirectoryDelete())
                confirmText = IDS_UAC_DELETE_EMPTY_DIRECTORY_CONFIRM;
            else if (prompt.request.IsJunctionDelete())
                confirmText = IDS_UAC_DELETE_JUNCTION_CONFIRM;
            else if (prompt.request.IsDirectorySymlinkDelete())
                confirmText = IDS_UAC_DELETE_DIRECTORY_SYMLINK_CONFIRM;
            else if (prompt.request.IsSymlinkDelete())
                confirmText = IDS_UAC_DELETE_SYMLINK_CONFIRM;
            else if (prompt.request.IsDirectoryMetadata())
            {
                const bool attributes = prompt.request.ChangesAttributes();
                confirmText = attributes ? IDS_UAC_DIRECTORY_ATTRS_CONFIRM : IDS_UAC_DIRECTORY_TIMES_CONFIRM;
                unknownText = attributes ? IDS_UAC_DIRECTORY_ATTRS_UNKNOWN : IDS_UAC_DIRECTORY_TIMES_UNKNOWN;
            }
            const bool shareJob = Script->Count > 1;
            const bool trackDeleteRefusal = deleting && shareJob;
            Uac::TransferJobScope deleteScope;
            if (trackDeleteRefusal)
            {
                deleteScope = prompt.request.JobScope();
                const auto declined = std::find_if(DeclinedDeleteScopes.begin(), DeclinedDeleteScopes.end(),
                    [&](const auto& scope) { return scope.Matches(deleteScope); });
                if (declined != DeclinedDeleteScopes.end())
                {
                    if (!prompt.retryDeclined)
                        break; // Leave the cancellation result for the worker's usual error choices.
                    DeclinedDeleteScopes.erase(declined);
                }
            }
            auto existing = shareJob ? std::find_if(TransferJobs.begin(), TransferJobs.end(),
                                                     [&](const auto& job) { return prompt.request.IsInJob(job); })
                                     : TransferJobs.end();
            bool approved = existing != TransferJobs.end() || ((deleting || !shareJob) && prompt.shieldedOk);
            if (!approved)
            {
                std::string message = std::string(LoadStr(confirmText)) + "\n\n" + prompt.path;
                if (shareJob && !prompt.request.IsDirectoryDelete())
                {
                    const std::string_view path(prompt.path);
                    message += std::string("\n\n") + LoadStr(IDS_UAC_LEAF_JOB_SCOPE) + "\n" +
                               std::string(path.substr(0, path.rfind('\\') + 1));
                }
                const std::string alias = std::to_string(IDOK) + "\t" + LoadStr(IDS_AS_ADMIN_TITLE);
                MSGBOXEX_PARAMS confirm{};
                confirm.HParent = HWindow;
                confirm.Text = message.c_str();
                confirm.Caption = LoadStr(deleting ? IDS_CONFIRM_DELETE_TITLE : IDS_CHANGEATTRSTITLE);
                confirm.Flags = MSGBOXEX_OKCANCEL | MSGBOXEX_DEFBUTTON2 | MSGBOXEX_SHIELDONOKBTN |
                                (deleting ? MSGBOXEX_ICONEXCLAMATION : MSGBOXEX_ICONQUESTION);
                confirm.AliasBtnNames = alias.c_str();
                approved = SalMessageBoxEx(&confirm) == IDOK;
            }
            if (approved && !CancelWorker)
            {
                const bool newScope = existing == TransferJobs.end();
                if (shareJob && newScope)
                    existing = TransferJobs.emplace(TransferJobs.end());
                prompt.result = prompt.request.Execute(HWindow, existing != TransferJobs.end() ? &*existing : nullptr,
                                                       NotifyNativeBrokerActivity);
                if (trackDeleteRefusal && newScope && !prompt.result.unknown && prompt.result.error == ERROR_CANCELLED)
                    DeclinedDeleteScopes.push_back(std::move(deleteScope));
                if (existing != TransferJobs.end() && (CancelWorker || !existing->IsOpen()))
                    TransferJobs.erase(existing);
                if (prompt.result.unknown)
                    SalMessageBox(HWindow, LoadStr(unknownText),
                                  LoadStr(deleting ? IDS_ERRORDELETINGFILE : IDS_ERRORCHANGINGATTRS),
                                  MB_OK | MB_ICONEXCLAMATION);
            }
            break;
        }
        }

        StatusPaused = FALSE; // now time-left and speed can be displayed again

        if (Status != NULL && ShowPause)
        { // the operation continues, show the status again
            NextTimeLeftUpdateTime = GetTickCount();
            SetTimer(HWindow, IDT_UPDATESTATUS, IDT_UPDATESTATUS_PERIOD, NULL);
            if (Script != NULL)
                Script->InitSpeedMeters(TRUE);
        }

        //      BeginSuspendMode();  // we are doing something again ...

        if (canFlash)
            FlashWindow(RunningInOwnThread ? HWindow : MainWindow->HWindow, FALSE);
        AcceptCommands = TRUE;
        return TRUE;
    }

    case WM_TIMER:
    {
        if (ConflictPromptActive &&
            (wParam == IDT_REPAINT || wParam == IDT_UPDATESTATUS))
            return 0;
        if (wParam == IDT_REPAINT)
        {
            if (!FlushCachedData()) // WM_USER_SETDIALOG did not arrive, we can safely cancel the timer
            {
                TimerIsRunning = FALSE;
                KillTimer(HWindow, IDT_REPAINT);
            }
            return 0;
        }
        if (wParam == IDT_UPDATESTATUS)
        {
            RefreshConflictOperations();
            PromptNextConflict();
            // text operation status (transfer speed, etc.)
            if (Status != NULL)
            {
                char buf[300];
                buf[0] = 0;
                char num1[100];
                char num2[100];
                const BOOL hasExternalStatus =
                    Script != NULL && Script->ExternalProgress != NULL &&
                    Script->ShowStatus &&
                    GetExternalOperationProgressStatus(
                        Script->ExternalProgress, buf, sizeof(buf));
                if (!hasExternalStatus && Script != NULL)
                {
                    CQuadWord transferredFileSize, transferSpeed, progressSize, progressSpeed;
                    BOOL useSpeedLimit;
                    DWORD speedLimit;
                    Script->GetStatus(&transferredFileSize, &transferSpeed, &progressSize, &progressSpeed,
                                      &useSpeedLimit, &speedLimit);

                    if (!Script->FastMoveUsed)
                    {
                        PrintDiskSize(num1, transferredFileSize, 4);
                        if (transferredFileSize <= Script->TotalFileSize)
                        {
                            PrintDiskSize(num2, Script->TotalFileSize, 4);
                            sprintf(buf, LoadStr(Script->IsCopyOperation ? IDS_PROGDLGSTATUSCOPY : IDS_PROGDLGSTATUSMOVE),
                                    num1, num2);
                        }
                        else
                            strcpy(buf, num1);
                    }
                    int len = (int)strlen(buf);

                    if (!StatusPaused && ShowPause && transferSpeed.Value > 0)
                    {
                        if (len > 0)
                        {
                            buf[len++] = ',';
                            buf[len++] = ' ';
                        }
                        PrintDiskSize(num1, transferSpeed, 4);
                        if (useSpeedLimit)
                        {
                            PrintDiskSize(num2, CQuadWord(speedLimit, 0), 4);
                            sprintf(buf + len, LoadStr(IDS_PROGDLGTRRATELIM), num1, num2);
                        }
                        else
                            sprintf(buf + len, LoadStr(IDS_PROGDLGTRRATE), num1);
                        len = (int)strlen(buf);
                    }

                    DWORD ti = GetTickCount();
                    if (!StatusPaused && ShowPause && progressSpeed.Value > 0 && Script->TotalSize > progressSize)
                    {
                        if (len > 0)
                        {
                            buf[len++] = ',';
                            buf[len++] = ' ';
                        }

                        CQuadWord secs = (Script->TotalSize - progressSize) / progressSpeed; // estimate of remaining seconds
                                                                                             /*
              SYSTEMTIME st;
              GetLocalTime(&st);
              FILETIME ft;
              SystemTimeToFileTime(&st, &ft);
              *(unsigned __int64 *)&ft = *(unsigned __int64 *)&ft + secs.Value * 1000 * 1000 * 10;
*/
                        secs.Value++;                                                        // add one second so we finish the operation with "time left: 1 sec" (instead of 0 sec)

                        // rounding calculation (roughly 10% error + rounded to nice numbers 1,2,5,10,20,40)
                        CQuadWord dif = (secs + CQuadWord(5, 0)) / CQuadWord(10, 0);
                        int expon = 0;
                        while (dif >= CQuadWord(50, 0))
                        {
                            dif /= CQuadWord(60, 0);
                            expon++;
                        }
                        if (dif <= CQuadWord(1, 0))
                            dif = CQuadWord(1, 0);
                        else if (dif <= CQuadWord(3, 0))
                            dif = CQuadWord(2, 0);
                        else if (dif <= CQuadWord(7, 0))
                            dif = CQuadWord(5, 0);
                        else if (dif < CQuadWord(15, 0))
                            dif = CQuadWord(10, 0);
                        else if (dif < CQuadWord(30, 0))
                            dif = CQuadWord(20, 0);
                        else
                            dif = CQuadWord(40, 0);
                        while (expon--)
                            dif *= CQuadWord(60, 0);
                        secs = ((secs + dif / CQuadWord(2, 0)) / dif) * dif; // round 'secs' to 'dif' seconds

                        if ((int)(ti - NextTimeLeftUpdateTime) >= 0 ||                         // time to display a new value
                            (secs > (TimeLeftLastValue * CQuadWord(3, 0)) / CQuadWord(2, 0) || // or the new value differs by more than 50%
                             secs < TimeLeftLastValue / CQuadWord(2, 0)))
                        {
                            TimeLeftLastValue = secs;
                            // slow down updating the time-left information based on the calculated time (the longer the time, the fewer the updates)
                            if (secs.Value <= 10)
                                NextTimeLeftUpdateTime = 500;
                            else if (secs.Value <= 30)
                                NextTimeLeftUpdateTime = 1000;
                            else if (secs.Value <= 60)
                                NextTimeLeftUpdateTime = 2000;
                            else if (secs.Value <= 300)
                                NextTimeLeftUpdateTime = 5000;
                            else
                                NextTimeLeftUpdateTime = 10000;
                            NextTimeLeftUpdateTime += ti - IDT_UPDATESTATUS_PERIOD / 2;
                        }
                        else
                            secs = TimeLeftLastValue; // otherwise show the old value (to keep the time-left estimate from changing too often)

                        PrintTimeLeft(num1, secs);
                        sprintf(buf + len, LoadStr(IDS_PROGDLGTIMELEFT), num1);

                        /*
              len = strlen(buf);
              FileTimeToSystemTime(&ft, &st);
              sprintf(buf + len, " (done: %d:%02d:%02d)", st.wHour, st.wMinute, st.wSecond);
*/
                    }
                    else
                    {
                        TimeLeftLastValue.SetUI64(0);
                        NextTimeLeftUpdateTime = ti;
                    }
                }
                Status->SetText(buf);
            }
            return 0;
        }
        break;
    }

    case WM_USER_BUTTONDROPDOWN:
    {
        if (!AcceptCommands || !CanClose || CancelWorker || Script == NULL)
            return 0;

        Script->ChangeSpeedLimit = TRUE; // the speed limit may change, let the worker stop at an "appropriate" point
        if (ShowPause)
            ResetEvent(WorkerNotSuspended);

        // show the cache so it does not redraw under menus or dialogs
        FlushCachedData();

        if (Status != NULL && !AutoPaused)
        { // we must stop showing the status
            KillTimer(HWindow, IDT_UPDATESTATUS);
            StatusPaused = TRUE;                                 // so that time-left and speed are not displayed
            SendMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0); // send one more timer so the "stopped" status is displayed
        }

        HWND hCtrl = GetDlgItem(HWindow, (int)wParam);
        RECT r;
        GetWindowRect(hCtrl, &r);

        BOOL setSpeedLimit = FALSE;
        CMenuPopup* popup = new CMenuPopup;
        if (popup != NULL)
        {
            /* used by the export_mnu.py script that generates salmenu.mnu for the Translator
   keep synchronized with the InsertItem() calls below...
MENU_TEMPLATE_ITEM ProgressDialogMenu1[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_PROGDLGPAUSE
  {MNTT_IT, IDS_PROGDLGSETSPLIM
  {MNTT_IT, IDS_PROGDLGAUTOPAUSE
  {MNTT_PE, 0
};
MENU_TEMPLATE_ITEM ProgressDialogMenu2[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_PROGDLGRESUME
  {MNTT_IT, IDS_PROGDLGSETSPLIM
  {MNTT_IT, IDS_PROGDLGAUTOPAUSE
  {MNTT_PE, 0
};
*/
            MENU_ITEM_INFO mii;
            mii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID;
            mii.Type = MENU_TYPE_STRING;
            mii.String = LoadStr(ShowPause ? IDS_PROGDLGPAUSE : IDS_PROGDLGRESUME);
            mii.ID = 1;
            popup->InsertItem(-1, TRUE, &mii);

            mii.String = LoadStr(IDS_PROGDLGSETSPLIM);
            mii.ID = 2;
            popup->InsertItem(-1, TRUE, &mii);

            if (IsInQueue)
            {
                mii.Mask |= MENU_MASK_STATE;
                mii.State = OperationsQueue.GetNumOfOperations() > 1 ? 0 : MENU_STATE_GRAYED;
                mii.String = LoadStr(IDS_PROGDLGAUTOPAUSE);
                mii.ID = 3;
                popup->InsertItem(-1, TRUE, &mii);
                mii.Mask &= ~MENU_MASK_STATE;
            }

            BOOL selectMenuItem = LOWORD(lParam);
            DWORD flags = MENU_TRACK_RETURNCMD;
            if (selectMenuItem)
            {
                popup->SetSelectedItemIndex(0);
                flags |= MENU_TRACK_SELECT;
            }
            switch (popup->Track(flags, r.left, r.bottom, HWindow, &r))
            {
            case 1:
                PostMessage(HWindow, WM_COMMAND, IDB_PAUSERESUME, 0);
                break; // Pause / Resume
            case 2:
                setSpeedLimit = TRUE;
                break; // Set Speed Limit...

            case 3: // Wait Until All Other Copy/Move Operations are Finished
            {
                HWND activateOperDlg = NULL;
                OperationsQueue.AutoPauseOperation(HWindow, &activateOperDlg);
                AutoPaused = TRUE;
                QueueWaitReason = CSWR_EXPLICIT_OR_GLOBAL_WAIT;
                ShowPause = FALSE;
                SetDlgItemText(HWindow, IDB_PAUSERESUME, LoadStr(IDS_PROGDLGRESUME));
                PostMessage(HWindow, WM_NEXTDLGCTL, (WPARAM)GetDlgItem(HWindow, IDB_MINIMIZE), TRUE);
                PostMessage(HWindow, WM_COMMAND, IDB_MINIMIZE, 0); // minimize the "waiting" operation immediately (nothing to watch, saves one step for the user)
                if (activateOperDlg != NULL)
                {
                    PostMessage(activateOperDlg, WM_USER_FOCUSPROGRDLG, 0, 0);
                    NextForegroundWindow = NULL;
                }
                break;
            }
            }
            delete popup;
        }

        if (setSpeedLimit && Script != NULL)
        {
            BOOL useSpeedLimit;
            DWORD speedLimit;
            Script->GetSpeedLimit(&useSpeedLimit, &speedLimit);
            if (!useSpeedLimit && speedLimit == 1)
                speedLimit = Configuration.LastUsedSpeedLimit; // on first enable of speed limit use its last used value
            CSetSpeedLimDialog dlg(HWindow, &useSpeedLimit, &speedLimit);
            if (!AutoPaused)
                SendMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0); // send one more timer so status gets updated (some data might have finished copying)
            if (dlg.Execute() == IDOK)
            {
                if (useSpeedLimit)
                    Configuration.LastUsedSpeedLimit = speedLimit;
                Script->SetSpeedLimit(useSpeedLimit, speedLimit);
            }
            if (!AutoPaused)
                SendMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0); // send one more timer so status gets updated (some data might have finished copying)
        }

        StatusPaused = FALSE; // now time-left and speed can be displayed again

        if (Status != NULL && ShowPause)
        { // the operation continues, show the status again
            NextTimeLeftUpdateTime = GetTickCount();
            SetTimer(HWindow, IDT_UPDATESTATUS, IDT_UPDATESTATUS_PERIOD, NULL);
            if (Script != NULL)
                Script->InitSpeedMeters(TRUE);
        }

        if (Script != NULL)
            Script->ChangeSpeedLimit = FALSE;
        if (ShowPause)
            SetEvent(WorkerNotSuspended);

        break;
    }

    case WM_USER_CANCELPROGRDLG:
    {
        if (CanClose)
        {
            if (!IsWindowEnabled(HWindow)) // there is a modal dialog above this dialog (a message box asking about operation canceling or reporting an error)
                CloseAllOwnedEnabledDialogs(HWindow);
            for (auto& job : TransferJobs)
                job.Close();
            CancelWorker = TRUE; // set worker cancel
            if (CancelWorkerEvent != NULL) SetEvent(CancelWorkerEvent);
            EnableWindow(GetDlgItem(HWindow, IDB_PAUSERESUME), FALSE);
            if (WorkerNotSuspended != NULL)
                SetEvent(WorkerNotSuspended); // so that Cancel proceeds even after Pause is pressed
            DoNotBeepOnClose = TRUE;
        }
        return TRUE; // message processed
    }

    case WM_USER_PROGRDLG_QUEUE_REASON:
        if (AutoPaused)
        {
            QueueWaitReason = (int)wParam;
            SetDlgTitle(IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow));
        }
        return TRUE;

    case WM_USER_PROGRDLG_UPDATEICON:
    {
        SetWindowIcon();
        return TRUE; // message processed
    }

    case WM_USER_FOCUSPROGRDLG:
    {
        if (IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow))
        {
            SetDlgTitle(FALSE);
            if (RunningInOwnThread)
                ShowWindow(HWindow, SW_RESTORE); // activate minimized dlg
            else
                RestoreApp(MainWindow->HWindow, HWindow);
            if (Worker != NULL)
                SetThreadPriority(Worker, THREAD_PRIORITY_NORMAL);
            AcceptCommands = TRUE;
        }
        if (!IsWindowEnabled(HWindow)) // there is a modal window above this dialog (a message box asking about operation canceling or reporting an error)
        {
            HWND dlg = GetLastActivePopup(HWindow);
            if (dlg != NULL && dlg != HWindow)
                SetForegroundWindow(dlg);
        }
        else
            SetForegroundWindow(HWindow);
        return TRUE; // message processed
    }

    case WM_SYSCOMMAND:
    {
        if (wParam == SC_MINIMIZE || wParam == SC_MINIMIZE + 2)
        {
            PostMessage(HWindow, WM_COMMAND, IDB_MINIMIZE, 0);
            return TRUE;
        }
        if (RunningInOwnThread && (wParam == SC_RESTORE || wParam == SC_RESTORE + 2))
        { // window is being restored - we must react:
            SetDlgTitle(FALSE);
            if (Worker != NULL)
                SetThreadPriority(Worker, THREAD_PRIORITY_NORMAL);
            AcceptCommands = TRUE;
        }
        break;
    }

    case WM_USER_PROGRDLGEND: // probably needless on W2K+: we had to delay the dialog termination a bit
    {
#ifdef SAM_UAC_THIN_COPY_TEST
        if (ThinHandoffInProgress)
            return TRUE;
#endif
        uMsg = WM_COMMAND;
#ifdef SAM_UAC_THIN_COPY_TEST
        bool thinCompletionSelected = false;
        DWORD thinCompletionInput = 0;
#endif
        if (RunningInOwnThread &&
#ifdef SAM_UAC_THIN_COPY_TEST
            (!Configuration.AlwaysOnTop || ThinConsentReturned) &&
#else
            !Configuration.AlwaysOnTop &&
#endif
            GetForegroundWindow() == HWindow)
        {
            // Prior to Windows Vista we only called GetNextWindow(), which was enough to reach the next window in the Z-order.
            // Vista introduced new hidden helper windows such as "MSCTFIME UI" and "Default IME" that sit between us and 
            // our window (main, viver, ect.). So we skip hidden windows here.
#ifdef SAM_UAC_THIN_COPY_TEST
            if (ThinConsentReturned)
            {
                // Do not use the legacy deferred activation for this path if
                // its target or input snapshot cannot be verified.
                thinCompletionSelected = true;
                NextForegroundWindow = NULL;
                const HWND thinTarget = ThinProgressReturnTarget(HWindow,
                    MainWindow ? MainWindow->HWindow : nullptr, true);
                LASTINPUTINFO input{sizeof(input)};
                if (thinTarget && GetLastInputInfo(&input) && ThinProgressIsActive(HWindow, input.dwTime))
                {
                    NextForegroundWindow = thinTarget;
                    thinCompletionInput = input.dwTime;
                }
            }
            else
#endif
            {
                BOOL valid;
                HWND hNext = HWindow;
                do
                {
                    hNext = GetNextWindow(hNext, GW_HWNDNEXT);
                    //          TRACE_I("WM_USER_PROGRDLGEND hNext=0x"<<std::hex<<hNext);
                    if (hNext != NULL)
                        valid = IsWindowVisible(hNext) && IsWindowEnabled(hNext);
                    else
                        valid = FALSE;
                } while (hNext != NULL && hNext != HWindow && !valid);
                NextForegroundWindow = hNext;
            }
        }
        if (IsInQueue)
        {
            HWND activateOperDlg = NULL;
            OperationsQueue.OperationEnded(HWindow, FALSE, &activateOperDlg);
            if (activateOperDlg != NULL)
            {
                PostMessage(activateOperDlg, WM_USER_FOCUSPROGRDLG, 0, 0);
                NextForegroundWindow = NULL;
            }
        }
        IsInQueue = FALSE;
#ifdef SAM_UAC_THIN_COPY_TEST
        if (thinCompletionSelected)
        {
            // EndDialog can hide the progress window before WM_DESTROY. Try
            // while it is still foreground, after giving the queue priority.
            // Never defer this activation past a possible user focus switch.
            if (NextForegroundWindow != NULL &&
                ThinProgressIsActive(HWindow, thinCompletionInput) &&
                ThinProgressReturnTarget(HWindow, MainWindow ? MainWindow->HWindow : nullptr, true) == NextForegroundWindow)
            {
                const HWND progressWindow = HWindow;
                const HWND targetWindow = NextForegroundWindow;
                // A reentrant WM_DESTROY must not run the legacy deferred
                // activation while this guarded handoff is in flight.
                NextForegroundWindow = NULL;
                ThinHandoffInProgress = true;
                ThinSendMainForegroundHandoff(progressWindow, targetWindow, thinCompletionInput, false);
                ThinHandoffInProgress = false;
                // A sent message can reenter and destroy this dialog. Its C++
                // object stays on the dialog thread's stack until Execute ends.
                if (!IsWindow(progressWindow) || HWindow != progressWindow)
                    return TRUE;
            }
            NextForegroundWindow = NULL;
        }
#endif
        break;
    }

    case WM_COMMAND:
    {
        int command = LOWORD(wParam);
        if (command == IDC_PROGRESS_CONFLICT_SCAN_LINK)
        {
            SetConflictPanelExpanded(!ConflictPanelExpanded);
            return TRUE;
        }
        if (command == IDC_PROGRESS_SOLVE || command == IDC_PROGRESS_SKIP)
        {
            int index = GetConflictActionIndex();
            const int selectedRow = ListView_GetNextItem(HConflictOperations, -1, LVNI_SELECTED);
            const BOOL selectedAction = selectedRow >= 0 && index == GetSelectedConflictIndex();
            BOOL retainedPrompt = index >= 0 && index == ConflictPromptIndex;
            if (index >= 0)
            {
                CCopyMoveConflictDecisionSnapshot conflict;
                if (Script->GetConflictDecisionSnapshot(index, conflict))
                {
                    COperations* const promptScript = Script;
                    const HWND promptWindow = HWindow;
                    CCopyMoveConflictDecision decision = cmcdSkip;
                    if (command == IDC_PROGRESS_SOLVE)
                    {
                        int ret = IDCANCEL;
                        char targetInfo[101], sourceInfo[101];
                        COperation& operation = Script->At(index);
                        const std::string targetName = operation.TargetName != NULL ? operation.TargetName : "";
                        const std::string sourceName = operation.SourceName != NULL ? operation.SourceName : "";
                        std::wstring targetPath = operation.TargetNameWValid ? operation.TargetNameW :
                            SalMultiByteToWidePath(targetName.c_str(), IsValidPathUtf8Text(targetName.c_str()) ? CP_UTF8 : CP_ACP);
                        std::wstring sourcePath = operation.SourceNameWValid ? operation.SourceNameW :
                            SalMultiByteToWidePath(sourceName.c_str(), IsValidPathUtf8Text(sourceName.c_str()) ? CP_UTF8 : CP_ACP);
                        if (targetPath.empty() || sourcePath.empty())
                            return TRUE;
                        targetPath = SalPathAddExtendedPrefixW(targetPath.c_str());
                        sourcePath = SalPathAddExtendedPrefixW(sourcePath.c_str());
                        BOOL failed = FALSE;
                        HANDLE target = HANDLES_Q(CreateFileW(targetPath.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
                        HANDLE source = HANDLES_Q(CreateFileW(sourcePath.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
                        GetFileOverwriteInfo(targetInfo, _countof(targetInfo), target, targetName.c_str(), NULL, &failed);
                        GetFileOverwriteInfo(sourceInfo, _countof(sourceInfo), source, sourceName.c_str(), NULL, &failed);
                        if (target != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(target));
                        if (source != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(source));
                        COverwriteDlg dlg(promptWindow, targetName.c_str(), targetInfo, sourceName.c_str(),
                                          sourceInfo, FALSE, conflict.Conflict.Type == cmctDirectoryExists);
                        CConflictPromptPresentationGuard presentation(this);
                        ret = (int)dlg.Execute();
                        if (Script != promptScript || HWindow != promptWindow || !IsWindow(promptWindow) || CancelWorker ||
                            (CancelWorkerEvent != NULL && WaitForSingleObject(CancelWorkerEvent, 0) == WAIT_OBJECT_0))
                            return TRUE;
                        if (ret == IDYES || ret == IDB_ALL) decision = cmcdOverwrite;
                        else if (ret != IDB_SKIP && ret != IDB_SKIPALL)
                        {
                            return TRUE;
                        }
                        const BOOL resolved = Script == promptScript && !CancelWorker &&
                            Script->ResolveConflictSnapshot(conflict, decision, ret == IDB_ALL || ret == IDB_SKIPALL);
                        if (resolved && selectedAction)
                            ConflictSelectionRowAfterRemoval = selectedRow;
                        ConflictPromptIndex = -1;
                        if (!resolved && Script == promptScript && !CancelWorker)
                        {
                            CCopyMoveConflictSnapshot current;
                            if (Script->GetConflictSnapshot(index, current))
                            {
                                ConflictAutomaticPromptConsumed = FALSE;
                                PostMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0);
                            }
                        }
                        return TRUE;
                    }
                    const BOOL resolved = Script->ResolveConflictSnapshot(conflict, decision, FALSE);
                    if (resolved && selectedAction)
                        ConflictSelectionRowAfterRemoval = selectedRow;
                    if (retainedPrompt)
                        ConflictPromptIndex = -1;
                    else if (!resolved)
                        ConflictPromptIndex = -1;
                }
            }
            RefreshConflictOperations();
            return TRUE;
        }
        if (command == IDC_PROGRESS_OVERWRITE_ALL || command == IDC_PROGRESS_SKIP_ALL)
        {
            Script->SetOperationWideConflictDecision(
                command == IDC_PROGRESS_SKIP_ALL ? cmcdSkip : cmcdOverwrite);
            CCopyMoveConflictSnapshot retained;
            if (ConflictPromptIndex >= 0 &&
                (!Script->GetConflictSnapshot(ConflictPromptIndex, retained) ||
                 retained.State != cmisConflict))
                ConflictPromptIndex = -1;
            RefreshConflictOperations();
            return TRUE;
        }


        if (WorkerNotSuspended == NULL || Worker == NULL)
            return TRUE; // the dialog has not fully started yet, ignore the command

        switch (LOWORD(wParam))
        {
        case IDOK: // operation finished, called only by the worker, must not come from the dialog
        {
            if (WorkerOverwriteProbePromptActive)
            {
                // The worker cannot legitimately finish while it is blocked in
                // this synchronous prompt. Do not ReplyMessage or release its
                // stack/event handles from a reentrant IDOK.
                WorkerOverwriteProbePromptInvalidated = TRUE;
                if (!IsWindowEnabled(HWindow)) CloseAllOwnedEnabledDialogs(HWindow);
                return TRUE;
            }
            if (!IsWindowEnabled(HWindow)) // if a modal dialog is open we must locate and close it
                CloseAllOwnedEnabledDialogs(HWindow);
            if (InSendMessage())
                ReplyMessage(0);                   // let the worker continue
            for (auto& job : TransferJobs)
                job.Close();
            Script = NULL;                         // script is freed in the worker thread, so we must not use it here anymore
            SetEvent(WContinue);                   // worker may start deleting the script
            WaitForSingleObject(Worker, INFINITE); // wait until it finishes and exits
            HANDLES(CloseHandle(Worker));
            Worker = NULL;
            HANDLES(CloseHandle(WorkerNotSuspended));
            WorkerNotSuspended = NULL;
            HANDLES(CloseHandle(CancelWorkerEvent));
            CancelWorkerEvent = NULL;
            HANDLES(CloseHandle(WContinue));
            WContinue = NULL;
            if (RunningInOwnThread)
                ProgressDlgArray.ClearDlgWindow(HWindow);
            if (CancelWorker)
                wParam = IDCANCEL;

            if (!DoNotBeepOnClose && Configuration.MinBeepWhenDone && GetForegroundWindow() != HWindow)
                MessageBeep(0);
            PostMessage(HWindow, WM_USER_PROGRDLGEND, wParam, lParam); // probably needless on W2K+: delay ending the dialog a bit
            return TRUE;
        }

        case IDCANCEL: // abort
        {
            if (CanClose && !CancelWorker)
            {
                ResetEvent(WorkerNotSuspended);

                //            EndSuspendMode();  // work interruption, time to refresh
                //            MainWindow->RefreshDiskFreeSpace();

                // show the cache so it does not redraw under the message box
                FlushCachedData();

                if (Status != NULL)
                { // we must stop showing the status
                    KillTimer(HWindow, IDT_UPDATESTATUS);
                    StatusPaused = TRUE;                                 // so that time-left and speed are not displayed
                    PostMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0); // send one more timer so the "stopped" status is displayed
                }

                int ret = SalMessageBox(HWindow, LoadStr(IDS_CANCELOPERATION),
                                        LoadStr(IDS_QUESTION),
                                        MB_YESNO | MB_ICONQUESTION /*| MSGBOXEX_ESCAPEENABLED*/); // Escape key is not a good
                // idea -- Zarevak accidentally started deleting a large batch of files, then began hitting Escape (the machine was 
                // heavily loaded so it did not respond immediately) canceling the confirmation, therefore the confirmation can 
                // no longer be closed with Escape.

                //            BeginSuspendMode();  // we are doing something again ...

                StatusPaused = FALSE; // now time-left and speed can be displayed again

                if (ret == IDYES)
                {
                    for (auto& job : TransferJobs)
                        job.Close();
                    CancelWorker = TRUE; // set cancel of the worker
                    if (CancelWorkerEvent != NULL) SetEvent(CancelWorkerEvent);
                    EnableWindow(GetDlgItem(HWindow, IDB_PAUSERESUME), FALSE);
                }
                else
                {
                    if (Status != NULL && ShowPause)
                    { // the operation continues, show the status again
                        NextTimeLeftUpdateTime = GetTickCount();
                        SetTimer(HWindow, IDT_UPDATESTATUS, IDT_UPDATESTATUS_PERIOD, NULL);
                        if (Script != NULL)
                            Script->InitSpeedMeters(TRUE);
                    }
                }
                if ((CancelWorker || ShowPause) && // only if it's Cancel or the operation isn't paused
                    WorkerNotSuspended != NULL)
                {
                    SetEvent(WorkerNotSuspended); // may be NULL if the message box was closed from IDOK via WM_CLOSE
                }
            }
            return TRUE; // only the worker using IDOK will terminate the dialog ...
        }

        case CM_RESUMEOPER:   // resume posted from the operations queue
        case IDB_PAUSERESUME: // pause/resume
        {
            if (LOWORD(wParam) == IDB_PAUSERESUME && Script != NULL && Script->ProtectedTreeTransfer)
                return TRUE;
            if ((LOWORD(wParam) == CM_RESUMEOPER || AcceptCommands) && CanClose && !CancelWorker)
            {
                AutoPaused = FALSE; // this may be a manual pause/resume or an automatic resume
                QueueWaitReason = CSWR_NONE;
                BOOL speedMetersInitCalled = FALSE;
                if (LOWORD(wParam) != CM_RESUMEOPER || IsWindowEnabled(HWindow)) // nothing open above the dialog (a Cancel question may pop up)
                {
                    if (ShowPause)
                        ResetEvent(WorkerNotSuspended);
                    else
                    {
                        if (Status != NULL && Script != NULL)
                        {
                            Script->InitSpeedMeters(TRUE);
                            speedMetersInitCalled = TRUE;
                        }
                        SetEvent(WorkerNotSuspended);
                    }
                    ShowPause = !ShowPause;
                }
                if (IsInQueue)
                    OperationsQueue.SetPaused(HWindow, !ShowPause ? 2 /* manually paused */ : 0 /* running */);
                SetDlgItemText(HWindow, IDB_PAUSERESUME, LoadStr(ShowPause ? IDS_PROGDLGPAUSE : IDS_PROGDLGRESUME));
                SetDlgTitle(IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow));

                if (Status != NULL)
                {
                    if (ShowPause)
                    {
                        NextTimeLeftUpdateTime = GetTickCount();
                        SetTimer(HWindow, IDT_UPDATESTATUS, IDT_UPDATESTATUS_PERIOD, NULL);
                        if (!speedMetersInitCalled && Script != NULL)
                            Script->InitSpeedMeters(TRUE);
                    }
                    else // we must stop showing the status
                    {
                        KillTimer(HWindow, IDT_UPDATESTATUS);
                        PostMessage(HWindow, WM_TIMER, IDT_UPDATESTATUS, 0); // send one more timer so that the "paused" status is displayed
                    }
                }
            }
            return TRUE;
        }

        case IDB_MINIMIZE:
        {
            if (!AcceptCommands)
                return TRUE;
            AcceptCommands = FALSE;

            ResetEvent(WorkerNotSuspended);
            // must drain messages from the Worker, otherwise
            // MinimizeApp calls them and the app behaves incorrectly
            MSG msg; // cannot be called recursively (AcceptCommands == FALSE) -> ok
            BOOL oldCanClose = CanClose;
            CanClose = FALSE; // do not allow closing, we are inside a method
            while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
            CanClose = oldCanClose;

            if (RunningInOwnThread)
                ShowWindow(HWindow, SW_MINIMIZE);
            else
                MinimizeApp(MainWindow->HWindow); // it has its own message loop (ShowWindow) !!!
            if (Worker != NULL)
                SetThreadPriority(Worker, THREAD_PRIORITY_BELOW_NORMAL);
            SetDlgTitle(TRUE);

            if (ShowPause)
                SetEvent(WorkerNotSuspended);

            return TRUE;
        }
        }
        break;
    }

    case WM_ACTIVATEAPP:
    {
        if (wParam == TRUE && IsIconic(RunningInOwnThread ? HWindow : MainWindow->HWindow))
        {
            SetDlgTitle(FALSE);
            if (!RunningInOwnThread)
                RestoreApp(MainWindow->HWindow, HWindow);
            if (Worker != NULL)
                SetThreadPriority(Worker, THREAD_PRIORITY_NORMAL);
            AcceptCommands = TRUE;
        }
        if (wParam == FALSE) // when deactivated we leave directories shown in the panels,
        {                    // so they can be deleted, disconnected, etc. from other software
            if (!RunningInOwnThread && CanChangeDirectory())
                SetCurrentDirectoryToSystem();
        }
        break;
    }

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT:
    {
        LRESULT brush = 0;
        const bool handled = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
        DARKMODE_RETURN_IF_HANDLED(handled, brush);

        if (DarkModeShouldUseDarkColors())
        {
            HDC dc = reinterpret_cast<HDC>(wParam);
            HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
            if (dc != NULL)
            {
                const COLORREF background = DarkModeGetDialogBackgroundColor();
                const COLORREF text = DarkModeGetColors().readableText;
                SetTextColor(dc, text);
                SetBkColor(dc, background);
                SetBkMode(dc, uMsg == WM_CTLCOLOREDIT ? OPAQUE : TRANSPARENT);
            }
            return reinterpret_cast<INT_PTR>(dialogBrush);
        }

        if (handled)
            return brush;
        break;
    }

    case WM_DESTROY:
    {
        // Posted scan-ahead snapshots own their payload. Drain any that will no
        // longer be dispatched after this HWND is torn down.
        MSG pendingProgress;
        while (PeekMessage(&pendingProgress, HWindow, WM_USER_SETDIALOG,
                           WM_USER_SETDIALOG, PM_REMOVE))
            if (pendingProgress.lParam == 2)
                FreeParallelProgressMessage((CParallelProgressData*)pendingProgress.wParam);
            else if (pendingProgress.lParam == 3)
                FreeProgressMessage((CProgressData*)pendingProgress.wParam);
        if (DeferredParallelProgress != NULL)
        {
            FreeParallelProgressMessage(DeferredParallelProgress);
            DeferredParallelProgress = NULL;
        }
        if (TimerIsRunning)
        {
            KillTimer(HWindow, IDT_REPAINT);
            TimerIsRunning = FALSE;
        }

        // on XP service pack 1 with a top-most window open after closing this dialog
        // system may not pick the correct foreground window (according to Z-order) and instead
        // brings an illogical top-most window to the foreground - the following workaround satisfies users;
        // foreground is set only to Salamander windows that are "main" (without a parent, or
        // parent disabled)
        //
        // note: under Windows Vista the problem occurs if we copy and above the progress
        // window a question pops up (overwrite confirmation, cancel confirmation, etc.) -- this then
        // messes up the Z-order and the system without the following hack after closing the progress window
        // activates the top-most window that is the highest; see \Source\zorder and
        // \Source\windowtest utilities.
        // Issue reported here: https://forum.altap.cz/viewtopic.php?t=2922&start=15
        if (NextForegroundWindow != NULL && NextForegroundWindow != GetForegroundWindow())
        {
            DWORD pid;
            GetWindowThreadProcessId(NextForegroundWindow, &pid);
            HWND parent = ::GetParent(NextForegroundWindow);
            if (pid == GetCurrentProcessId() && (parent == NULL || !IsWindowEnabled(parent)) &&
                IsWindowVisible(NextForegroundWindow))
            {
                SetForegroundWindow(NextForegroundWindow);
            }
        }

        if (!RunningInOwnThread)
            MainWindow->SetWindowTitle();
        break;
    }

    default:
    {
        if (TaskbarBtnCreatedMsg != 0 && uMsg == TaskbarBtnCreatedMsg)
            TaskBarList3.Init(HWindow);
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CFileErrorDlg
//

static std::string FormatFileLockText(const char* format, const std::string& value)
{
    std::string text = format != NULL ? format : "";
    const size_t placeholder = text.find("%s");
    if (placeholder != std::string::npos)
        text.replace(placeholder, 2, value);
    return text;
}

CFileErrorDlg::CFileErrorDlg(HWND parent, const char* caption, const char* file, const char* error,
                             BOOL noSkip, int altRes, const wchar_t* lockPath) : CCommonDialog(HLanguage, altRes == 0 ? (noSkip ? IDD_CREATEDIRERR : IDD_CANNOTOPEN) : altRes, parent)
{
    Caption = caption;
    File = file;
    Error = error;
    LockPath = lockPath;
}

INT_PTR
CFileErrorDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CFileErrorDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT:
    {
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
                SetBkMode(dc, uMsg == WM_CTLCOLOREDIT ? OPAQUE : TRANSPARENT);
            }
            return reinterpret_cast<INT_PTR>(dialogBrush);
        }
        break;
    }

    case WM_INITDIALOG:
    {
        SetWindowText(HWindow, Caption);

        if (LockPath != NULL && GetFileLockingProcesses(LockPath, LockingProcesses))
        {
            BOOL canTerminate = FALSE;
            std::string names;
            size_t shown = 0;
            for (size_t i = 0; i < LockingProcesses.size(); ++i)
            {
                const CFileLockingProcess& process = LockingProcesses[i];
                if (shown == 6)
                {
                    names += ", ...";
                    break;
                }
                if (!process.IsService) canTerminate = TRUE;
                if (!names.empty()) names += ", ";
                char name[1024];
                if (WideCharToMultiByte(CP_ACP, 0, process.Name.c_str(), -1, name, sizeof(name), NULL, NULL) > 0)
                {
                    names += name;
                    ++shown;
                }
            }
            if (!names.empty())
            {
                DisplayError = Error != NULL ? Error : "";
                DisplayError += "\n";
                DisplayError += FormatFileLockText(LoadStr(IDS_FILELOCK_USED_BY), names);
            }
            if (canTerminate)
            {
                RECT rect = { 61, 57, 151, 71 };
                MapDialogRect(HWindow, &rect);
                HWND button = CreateWindowEx(0, "BUTTON", LoadStr(IDS_FILELOCK_TERMINATE_RETRY),
                    WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                    rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
                    HWindow, (HMENU)IDB_FILELOCK_TERMINATE_RETRY, HInstance, NULL);
                if (button != NULL)
                {
                    if (Uac::CanOfferElevation())
                        Button_SetElevationRequiredState(button, TRUE);
                    const int positions[][2] = { { 5, 50 }, { 156, 50 }, { 211, 60 }, { 277, 60 } };
                    const int ids[] = { IDRETRY, IDB_SKIP, IDB_SKIPALL, IDCANCEL };
                    for (int i = 0; i < 4; ++i)
                    {
                        RECT r = { positions[i][0], 57, positions[i][0] + positions[i][1], 71 };
                        MapDialogRect(HWindow, &r);
                        SetWindowPos(GetDlgItem(HWindow, ids[i]), NULL, r.left, r.top,
                                     r.right - r.left, r.bottom - r.top, SWP_NOZORDER);
                    }
                }
            }
        }

        CStaticText* name;
        if ((name = new CStaticText(HWindow, IDS_FILENAME, STF_PATH_ELLIPSIS)) != NULL)
            name->SetTextToDblQuotesIfNeeded(File);
        else
            TRACE_E(LOW_MEMORY);

        if (ResID == IDD_CANNOTOPENADS)
            new CButton(HWindow, IDB_IGNORE, BTF_DROPDOWN);

        SetWindowText(GetDlgItem(HWindow, IDS_ERROR), DisplayError.empty() ? Error : DisplayError.c_str());
        if (WinLib_DarkMode_ShouldApplyDialogTree(HWindow))
        {
            DarkModeApplyTree(HWindow);
            DarkModeApplyStaticTextColors(HWindow, NULL);
            WinLib_DarkMode_PostDeferredRedraw(HWindow);
        }
        break;
    }

    case WM_USER_BUTTONDROPDOWN:
    {
        if (wParam == IDB_IGNORE)
        {
            HWND hCtrl = GetDlgItem(HWindow, (int)wParam);
            RECT r;
            GetWindowRect(hCtrl, &r);

            CMenuPopup menu;
            MENU_ITEM_INFO mii;
            mii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID | MENU_MASK_STATE;
            mii.Type = MENU_TYPE_STRING;
            mii.State = 0;

            char buf[100];
            if (GetDlgItemText(HWindow, IDB_IGNORE, buf, 100))
            {
                /* used by the export_mnu.py script that generates salmenu.mnu for the Translator
   keep synchronized with the InsertItem() calls below...
MENU_TEMPLATE_ITEM FileErrorDlgMenu[] = 
{
  {MNTT_PB, 0
  // TRANSLATOR_INSERT: Control: IDD_CANNOTOPENADS IDB_IGNORE
  {MNTT_IT, IDS_ERROPENADS_IGNOREALL
  {MNTT_PE, 0
};
*/
                mii.String = buf;
                mii.ID = 1;
                menu.InsertItem(-1, TRUE, &mii);

                mii.String = LoadStr(IDS_ERROPENADS_IGNOREALL);
                mii.ID = 2;
                menu.InsertItem(-1, TRUE, &mii);

                BOOL selectMenuItem = LOWORD(lParam);
                DWORD flags = MENU_TRACK_RETURNCMD;
                if (selectMenuItem)
                {
                    menu.SetSelectedItemIndex(0);
                    flags |= MENU_TRACK_SELECT;
                }
                switch (menu.Track(flags, r.left, r.bottom, HWindow, &r))
                {
                case 1:
                    PostMessage(HWindow, WM_COMMAND, IDB_IGNORE, 0);
                    break;
                case 2:
                    PostMessage(HWindow, WM_COMMAND, IDB_IGNOREALL, 0);
                    break;
                }
            }
        }
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDB_FILELOCK_TERMINATE_RETRY)
        {
            std::string names;
            size_t shown = 0;
            for (size_t i = 0; i < LockingProcesses.size(); ++i)
            {
                if (LockingProcesses[i].IsService) continue;
                if (shown == 6)
                {
                    names += "\n...";
                    break;
                }
                char name[1024];
                if (WideCharToMultiByte(CP_ACP, 0, LockingProcesses[i].Name.c_str(), -1,
                                        name, sizeof(name), NULL, NULL) > 0)
                {
                    if (!names.empty()) names += "\n";
                    names += name;
                    ++shown;
                }
            }
            const std::string confirmation = FormatFileLockText(
                LoadStr(IDS_FILELOCK_CONFIRM_TERMINATE), names);
            if (SalMessageBox(HWindow, confirmation.c_str(), LoadStr(IDS_QUESTION), MB_YESNO | MB_ICONWARNING) == IDYES)
            {
                DWORD elevationError = ERROR_SUCCESS;
                if (TerminateFileLockingProcesses(HWindow, LockPath, LockingProcesses, &elevationError))
                {
                    if (Modal) EndDialog(HWindow, IDRETRY);
                    else DestroyWindow(HWindow);
                }
                else if (elevationError != ERROR_CANCELLED)
                    SalMessageBox(HWindow, LoadStr(IDS_FILELOCK_TERMINATE_FAILED), LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
            }
            return TRUE;
        }
        if (LOWORD(wParam) == IDB_SKIP || LOWORD(wParam) == IDB_SKIPALL ||
            LOWORD(wParam) == IDRETRY || LOWORD(wParam) == IDB_IGNORE ||
            LOWORD(wParam) == IDB_IGNOREALL)
        {
            if (Modal)
                EndDialog(HWindow, LOWORD(wParam));
            else
                DestroyWindow(HWindow);
            return TRUE;
        }
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// COverwriteDlg
//

COverwriteDlg::COverwriteDlg(HWND parent, const char* sourceName, const char* sourceAttr,
                             const char* targetName, const char* targetAttr, BOOL yesnocancel,
                             BOOL dirOverwrite) : CCommonDialog(HLanguage,
                                                                dirOverwrite ? IDD_DIROVERWRITE : (yesnocancel ? IDD_OVERWRITE2 : IDD_OVERWRITE),
                                                                parent)
{
    SourceName = sourceName;
    SourceAttr = sourceAttr;
    TargetName = targetName;
    TargetAttr = targetAttr;
}

INT_PTR
COverwriteDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("COverwriteDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        CStaticText *source, *target;
        if ((source = new CStaticText(HWindow, IDS_SOURCENAME, STF_PATH_ELLIPSIS)) != NULL)
            source->SetTextToDblQuotesIfNeeded(SourceName);
        else
            TRACE_E(LOW_MEMORY);
        if ((target = new CStaticText(HWindow, IDS_TARGETNAME, STF_PATH_ELLIPSIS)) != NULL)
            target->SetTextToDblQuotesIfNeeded(TargetName);
        else
            TRACE_E(LOW_MEMORY);

        SetWindowText(GetDlgItem(HWindow, IDS_SOURCEATTR), SourceAttr);
        SetWindowText(GetDlgItem(HWindow, IDS_TARGETATTR), TargetAttr);
        if (WinLib_DarkMode_ShouldApplyDialogTree(HWindow))
        {
            DarkModeApplyTree(HWindow);
            DarkModeApplyStaticTextColors(HWindow, NULL);
            WinLib_DarkMode_PostDeferredRedraw(HWindow);
        }
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDNO || LOWORD(wParam) == IDB_SKIP ||
            LOWORD(wParam) == IDB_SKIPALL || LOWORD(wParam) == IDB_ALL ||
            LOWORD(wParam) == IDYES)
        {
            if (Modal)
                EndDialog(HWindow, LOWORD(wParam));
            else
                DestroyWindow(HWindow);
            return TRUE;
        }
        break;
    }

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT:
    {
        LRESULT brush = 0;
        const bool handled = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
        DARKMODE_RETURN_IF_HANDLED(handled, brush);

        if (DarkModeShouldUseDarkColors())
        {
            HDC dc = reinterpret_cast<HDC>(wParam);
            HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
            if (dc != NULL)
            {
                const COLORREF background = DarkModeGetColors().background;
                const COLORREF text = DarkModeGetColors().readableText;
                SetTextColor(dc, text);
                SetBkColor(dc, background);
                SetBkMode(dc, uMsg == WM_CTLCOLOREDIT ? OPAQUE : TRANSPARENT);
            }
            return reinterpret_cast<INT_PTR>(dialogBrush);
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
// CHiddenOrSystemDlg
//

CHiddenOrSystemDlg::CHiddenOrSystemDlg(HWND parent, const char* caption, const char* name,
                                       const char* error, BOOL yesnocancel, BOOL yesallcancel) : CCommonDialog(HLanguage, yesnocancel ? (yesallcancel ? IDD_QUESTION3 : IDD_QUESTION2) : IDD_SYSTEMORHIDDEN, parent)
{
    Caption = caption;
    Name = name;
    Error = error;
}

INT_PTR
CHiddenOrSystemDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CHiddenOrSystemDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        SetWindowText(HWindow, Caption);

        CStaticText* name;
        if ((name = new CStaticText(HWindow, IDS_FILENAME, STF_PATH_ELLIPSIS)) != NULL)
            name->SetTextToDblQuotesIfNeeded(Name);
        else
            TRACE_E(LOW_MEMORY);

        SetWindowText(GetDlgItem(HWindow, IDS_ERROR), Error);
        if (WinLib_DarkMode_ShouldApplyDialogTree(HWindow))
        {
            DarkModeApplyTree(HWindow);
            DarkModeApplyStaticTextColors(HWindow, NULL);
            WinLib_DarkMode_PostDeferredRedraw(HWindow);
        }
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDB_SKIP || LOWORD(wParam) == IDB_SKIPALL ||
            LOWORD(wParam) == IDB_ALL || LOWORD(wParam) == IDYES || LOWORD(wParam) == IDNO)
        {
            if (Modal)
                EndDialog(HWindow, LOWORD(wParam));
            else
                DestroyWindow(HWindow);
            return TRUE;
        }
        break;
    }

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT:
    {
        LRESULT brush = 0;
        const bool handled = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
        DARKMODE_RETURN_IF_HANDLED(handled, brush);

        if (DarkModeShouldUseDarkColors())
        {
            HDC dc = reinterpret_cast<HDC>(wParam);
            HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
            if (dc != NULL)
            {
                const COLORREF background = DarkModeGetColors().background;
                const COLORREF text = DarkModeGetColors().readableText;
                SetTextColor(dc, text);
                SetBkColor(dc, background);
                SetBkMode(dc, uMsg == WM_CTLCOLOREDIT ? OPAQUE : TRANSPARENT);
            }
            return reinterpret_cast<INT_PTR>(dialogBrush);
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
// CCannotMoveDlg
//

CCannotMoveDlg::CCannotMoveDlg(HWND parent, int resID, char* sourceName,
                               char* targetName, char* error) : CCommonDialog(HLanguage, resID, parent)
{
    SourceName = sourceName;
    TargetName = targetName;
    Error = error;
}

INT_PTR
CCannotMoveDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CCannotMoveDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        CStaticText *source, *target;
        if ((source = new CStaticText(HWindow, IDS_SOURCENAME, STF_PATH_ELLIPSIS)) != NULL)
            source->SetTextToDblQuotesIfNeeded(SourceName);
        else
            TRACE_E(LOW_MEMORY);
        if ((target = new CStaticText(HWindow, IDS_TARGETNAME, STF_PATH_ELLIPSIS)) != NULL)
            target->SetTextToDblQuotesIfNeeded(TargetName);
        else
            TRACE_E(LOW_MEMORY);

        SetWindowText(GetDlgItem(HWindow, IDS_ERROR), Error);
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDB_SKIP || LOWORD(wParam) == IDB_SKIPALL ||
            LOWORD(wParam) == IDRETRY)
        {
            if (Modal)
                EndDialog(HWindow, LOWORD(wParam));
            else
                DestroyWindow(HWindow);
            return TRUE;
        }
        break;
    }
    }

    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CFileListDialog
//

void BrowseFileName(HWND hParent, int editlineResID, const char* name)
{
    CALL_STACK_MESSAGE3("BrowseFileName(, %d, %s)", editlineResID, name);
    char file[4 * SAL_MAX_PATH];
    lstrcpyn(file, name, _countof(file));
    OPENFILENAME ofn;
    memset(&ofn, 0, sizeof(OPENFILENAME));
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = hParent;
    char* s = LoadStr(IDS_ALLFILTER);
    ofn.lpstrFilter = s;
    while (*s != 0) // creating a double-null terminated list
    {
        if (*s == '|')
            *s = 0;
        s++;
    }
    ofn.lpstrFile = file;
    ofn.nMaxFile = _countof(file);
    ofn.nFilterIndex = 1;
    //  ofn.lpstrFileTitle = file;
    //  ofn.nMaxFileTitle = MAX_PATH;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_HIDEREADONLY;

    if (SafeGetSaveFileName(&ofn))
    {
        if (SalGetFullName(file, NULL, NULL, NULL, NULL, _countof(file)))
        {
            SendMessage(GetDlgItem(hParent, editlineResID), WM_SETTEXT, 0, (LPARAM)file);
        }
    }
}

CFileListDialog::CFileListDialog(HWND parent, BOOL recursiveAvailable)
    : CCommonDialog(HLanguage, IDD_FILELIST, IDD_FILELIST, parent)
{
    EditLine = new CComboboxEdit();
    RecursiveAvailable = recursiveAvailable;
    if (Configuration.FileListDestination < 0 ||
        Configuration.FileListDestination > 2)
        Configuration.FileListDestination = 0;
}

CFileListDialog::~CFileListDialog()
{
}

void CFileListDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CFileListDialog::Transfer()");
    ti.RadioButton(IDC_FL_CLIPBOARD, 0, Configuration.FileListDestination);
    ti.RadioButton(IDC_FL_VIEWER, 1, Configuration.FileListDestination);
    ti.RadioButton(IDC_FL_FILE, 2, Configuration.FileListDestination);
    ti.EditLine(IDC_FL_FILENAME, Configuration.FileListName, MAX_PATH);
    ti.CheckBox(IDC_FL_APPEND, Configuration.FileListAppend);
    if (RecursiveAvailable)
        ti.CheckBox(IDC_FL_RECURSE, Configuration.FileListRecursive);

    char** history = Configuration.FileListHistory;
    HWND hWnd;
    if (ti.GetControl(hWnd, IDC_FL_LINE))
    {
        if (ti.Type == ttDataToWindow)
        {
            LoadComboFromStdHistoryValues(hWnd, history, FILELIST_HISTORY_SIZE);
            SendMessage(hWnd, CB_LIMITTEXT, MAX_PATH - 1, 0);
            const char* text = "";
            if (history[0] != NULL)
                text = history[0];
            SendMessage(hWnd, WM_SETTEXT, 0, (LPARAM)text);
        }
        else
        {
            char buff[MAX_PATH];
            SendMessage(hWnd, WM_GETTEXT, MAX_PATH, (LPARAM)buff);
            AddValueToStdHistoryValues(history, FILELIST_HISTORY_SIZE, buff, FALSE);
        }
    }

    if (ti.Type == ttDataToWindow)
        EnableControls();
}

void CFileListDialog::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CFileListDialog::Validate()");
    HWND hWnd;
    if (ti.GetControl(hWnd, IDC_FL_LINE))
    {
        char buff[MAX_PATH];
        SendMessage(hWnd, WM_GETTEXT, MAX_PATH, (LPARAM)buff);
        int errorPos1, errorPos2;
        if (!ValidateMakeFileList(HWindow, buff, errorPos1, errorPos2))
        {
            ti.ErrorOn(IDC_FL_LINE);
            PostMessage(EditLine->HWindow, EM_SETSEL, errorPos1, errorPos2);
            return;
        }
    }

    BOOL file = IsDlgButtonChecked(HWindow, IDC_FL_FILE);
    if (file)
    {
        int fileNameControl = IDC_FL_FILENAME;
        if (ti.GetControl(hWnd, fileNameControl))
        {
            // DefaultDir restoration
            MainWindow->UpdateDefaultDir(TRUE);

            char buffFile[MAX_PATH];
            SendMessage(hWnd, WM_GETTEXT, MAX_PATH, (LPARAM)buffFile);
            int errTextID;
            if (!SalGetFullName(buffFile, &errTextID,
                                MainWindow->GetActivePanel()->Is(ptDisk)
                                    ? MainWindow->GetActivePanel()->GetPath()
                                    : NULL,
                                NULL, NULL, MAX_PATH))
            {
                SalMessageBox(HWindow, LoadStr(errTextID), LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(fileNameControl);
                return;
            }
            if (!ValidatePathIsNotEmpty(HWindow, buffFile))
            {
                ti.ErrorOn(fileNameControl);
                return;
            }

            BOOL append;
            ti.CheckBox(IDC_FL_APPEND, append);
            DWORD attr = SalGetFileAttributes(buffFile);

            if (attr != 0xFFFFFFFF && (attr & FILE_ATTRIBUTE_DIRECTORY))
            {
                SalMessageBox(HWindow, LoadStr(IDS_NAMEALREADYUSEDFORDIR),
                              LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(fileNameControl);
                return;
            }
            // if not appending, ask whether to overwrite
            if (!append && attr != 0xFFFFFFFF)
            {
                char text[300];
                sprintf(text, LoadStr(IDS_FILEALREADYEXIST), buffFile);
                if (SalMessageBox(HWindow, text, LoadStr(IDS_QUESTION),
                                  MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES)
                {
                    ti.ErrorOn(fileNameControl);
                    return;
                }
            }
        }
    }
}

void CFileListDialog::EnableControls()
{
    BOOL file = IsDlgButtonChecked(HWindow, IDC_FL_FILE);
    EnableWindow(GetDlgItem(HWindow, IDC_FL_FILENAME), file);
    EnableWindow(GetDlgItem(HWindow, IDC_FL_FNBROWSE), file);
    EnableWindow(GetDlgItem(HWindow, IDC_FL_APPEND), file);
}

INT_PTR
CFileListDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CFileListDialog::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        if (!RecursiveAvailable)
        {
            ShowWindow(GetDlgItem(HWindow, IDC_FL_RECURSE), SW_HIDE);

            RECT deltaRect = {0, 0, 0, 20};
            MapDialogRect(HWindow, &deltaRect);
            int delta = deltaRect.bottom;
            int buttons[] = {IDOK, IDCANCEL, IDHELP};
            for (int id : buttons)
            {
                HWND button = GetDlgItem(HWindow, id);
                RECT r;
                GetWindowRect(button, &r);
                MapWindowPoints(NULL, HWindow, reinterpret_cast<POINT*>(&r), 2);
                SetWindowPos(button, NULL, r.left, r.top - delta, 0, 0,
                             SWP_NOZORDER | SWP_NOSIZE);
            }

            HWND group = GetDlgItem(HWindow, IDC_STATIC_1);
            RECT groupRect;
            GetWindowRect(group, &groupRect);
            MapWindowPoints(NULL, HWindow, reinterpret_cast<POINT*>(&groupRect), 2);
            RECT groupDeltaRect = {0, 0, 0, 18};
            MapDialogRect(HWindow, &groupDeltaRect);
            SetWindowPos(group, NULL, 0, 0, groupRect.right - groupRect.left,
                         groupRect.bottom - groupRect.top - groupDeltaRect.bottom,
                         SWP_NOZORDER | SWP_NOMOVE);

            RECT windowRect;
            GetWindowRect(HWindow, &windowRect);
            SetWindowPos(HWindow, NULL, 0, 0, windowRect.right - windowRect.left,
                         windowRect.bottom - windowRect.top - delta,
                         SWP_NOZORDER | SWP_NOMOVE);
        }
        CHyperLink* hl = new CHyperLink(HWindow, IDC_FL_LINE_HINT, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_FILELISTLINE_HINT));

        InstallWordBreakProc(GetDlgItem(HWindow, IDC_FL_FILENAME)); // install WordBreakProc into the editline

        HWND hCombo = GetDlgItem(HWindow, IDC_FL_LINE);
        EditLine->AttachToWindow(GetWindow(hCombo, GW_CHILD));

        ChangeToArrowButton(HWindow, IDC_FL_LINEBROWSE);
        break;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == BN_CLICKED)
            EnableControls();

        switch (LOWORD(wParam))
        {
        case IDC_FL_FNBROWSE:
        {
            char buffFile[MAX_PATH];
            // DefaultDir restoration
            MainWindow->UpdateDefaultDir(TRUE);

            SendMessage(GetDlgItem(HWindow, IDC_FL_FILENAME), WM_GETTEXT, MAX_PATH, (LPARAM)buffFile);
            if (!SalGetFullName(buffFile, NULL, MainWindow->GetActivePanel()->Is(ptDisk) ? MainWindow->GetActivePanel()->GetPath() : NULL))
            { // we cannot do it, so let Windows Browse handle it however it wants...
                SendMessage(GetDlgItem(HWindow, IDC_FL_FILENAME), WM_GETTEXT, MAX_PATH, (LPARAM)buffFile);
            }

            BrowseFileName(HWindow, IDC_FL_FILENAME, buffFile);
            return 0;
        }

        case IDC_FL_LINEBROWSE:
        {
            TrackExecuteMenu(HWindow, IDC_FL_LINEBROWSE, IDC_FL_LINE,
                             TRUE, MakeFileListItems);
            return 0;
        }
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CBetaExpiredDialog
//

#ifdef USE_BETA_EXPIRATION_DATE

CBetaExpiredDialog::CBetaExpiredDialog(HWND parent)
    : CCommonDialog(HLanguage, IDD_BETAEXPIRED, parent)
{
    // our beta expired, but we will run for 14 more days with just a 3s wait; afterwards 30s
    SYSTEMTIME st;
    GetLocalTime(&st);
    __int64 currentFT;
    SystemTimeToFileTime(&st, (FILETIME*)&currentFT);

    __int64 expireFT;
    SystemTimeToFileTime(&BETA_EXPIRATION_DATE, (FILETIME*)&expireFT);

    if (currentFT > expireFT + (__int64)10000000 * 60 * 60 * 24 * 14) // 14 days
        Count = 30;
    else
        Count = 3;
}

void CBetaExpiredDialog::OnTimer()
{
    char buff[20];
    sprintf(buff, "%d", Count);
    SetDlgItemText(HWindow, IDOK, buff);
    Count--;
}

INT_PTR
CBetaExpiredDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CBetaExpiredDialog::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        CHyperLink* hl;
        hl = new CHyperLink(HWindow, IDC_BETAEXPIREDURL);
        if (hl != NULL)
        {
            // if the environment is Czech or Slovak, we will automatically show the Czech version of the web
            BOOL english = LanguageID != 0x405 /* Czech */ && LanguageID != 0x41B /* Slovak */;

            const char* url =
#ifndef THIS_IS_EAP_VERSION
                english ? "https://www.altap.cz/salamander/downloads/beta" : "https://www.altap.cz/cz/salamander/downloads/beta";
#else  // THIS_IS_EAP_VERSION
                english ? "https://www.altap.cz/salamander/downloads/eap" : "https://www.altap.cz/cz/salamander/downloads/eap";
#endif // THIS_IS_EAP_VERSION

            SetDlgItemText(HWindow, IDC_BETAEXPIREDURL, url + 8);
            hl->SetActionOpen(url);
        }
        char orig[200];
        GetDlgItemText(HWindow, IDC_BETAEXPIREDDATE, orig, 200);

        SYSTEMTIME st;
        GetLocalTime(&st);

        char buff[400];
        char today[100];
        char expired[100];
        if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, NULL, today, 100) == 0)
            sprintf(today, "%u.%u.%u", st.wDay, st.wMonth, st.wYear);
        if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_LONGDATE, &BETA_EXPIRATION_DATE, NULL, expired, 100) == 0)
            sprintf(expired, "%u.%u.%u", BETA_EXPIRATION_DATE.wDay, BETA_EXPIRATION_DATE.wMonth, BETA_EXPIRATION_DATE.wYear);

        sprintf(buff, orig, today, expired);
        SetDlgItemText(HWindow, IDC_BETAEXPIREDDATE, buff);

        // the OK button will show numbers counting down, store the original text
        GetDlgItemText(HWindow, IDOK, OldOK, 100);

        EnableWindow(GetDlgItem(HWindow, IDOK), FALSE);
        OnTimer();
        SetTimer(HWindow, 1, 1000, NULL);

        CCommonDialog::DialogProc(uMsg, wParam, lParam);
        return 0;
    }

    case WM_TIMER:
    {
        if (Count == 0)
        {
            KillTimer(HWindow, 1);
            SetDlgItemText(HWindow, IDOK, OldOK);
            EnableWindow(GetDlgItem(HWindow, IDOK), TRUE);
        }
        else
        {
            OnTimer();
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

#endif // USE_BETA_EXPIRATION_DATE

//
// ****************************************************************************
// CSetSpeedLimDialog
//

CSetSpeedLimDialog::CSetSpeedLimDialog(HWND parent, BOOL* useSpeedLim, DWORD* speedLimit)
    : CCommonDialog(HLanguage, IDD_SETSPEEDLIM, IDD_SETSPEEDLIM, parent)
{
    UseSpeedLim = useSpeedLim;
    SpeedLimit = speedLimit;
}

BOOL GetSpeedLimit(int sel, char* speedLimitText, DWORD* returnSpeedLimit); // is implemented in dialogs3.cpp

void CSetSpeedLimDialog::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CSetSpeedLimDialog::Validate()");
    BOOL useSpeedLim;
    ti.RadioButton(IDC_SETSPLIMDONTUSE, FALSE, useSpeedLim);
    ti.RadioButton(IDC_SETSPLIMUSE, TRUE, useSpeedLim);
    if (useSpeedLim)
    {
        int sel = (int)SendDlgItemMessage(HWindow, IDC_SETSPLIMUNITS, CB_GETCURSEL, 0, 0);
        char speedLimitText[20];
        GetDlgItemText(HWindow, IDE_SETSPLIMNUMBER, speedLimitText, 20);
        if (!GetSpeedLimit(sel, speedLimitText, NULL))
        {
            SalMessageBox(HWindow, LoadStr(IDS_SPEEDLIMITSIZE), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
            ti.ErrorOn(IDE_SETSPLIMNUMBER);
        }
    }
}

void CSetSpeedLimDialog::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CSetSpeedLimDialog::Transfer()");
    ti.RadioButton(IDC_SETSPLIMDONTUSE, FALSE, *UseSpeedLim);
    ti.RadioButton(IDC_SETSPLIMUSE, TRUE, *UseSpeedLim);

    if (ti.Type == ttDataToWindow)
    {
        DWORD speedLimNum = *SpeedLimit;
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
                if (speedLimNum == 0 || speedLimUnits > 3) // should not happen, just for peace of mind
                {
                    TRACE_E("CSetSpeedLimDialog::Transfer(): unexpected situation!");
                    speedLimNum = 4;
                    speedLimUnits = 3;
                    break;
                }
            }
        }

        HWND speedLimitUnits = GetDlgItem(HWindow, IDC_SETSPLIMUNITS);
        SendMessage(speedLimitUnits, CB_RESETCONTENT, 0, 0);
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_B_per_s));
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_KB_per_s));
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_MB_per_s));
        SendMessage(speedLimitUnits, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_SPEED_GB_per_s));
        SendMessage(speedLimitUnits, CB_SETCURSEL, speedLimUnits, 0);

        HWND speedLimit = GetDlgItem(HWindow, IDE_SETSPLIMNUMBER);
        char num[20];
        sprintf(num, "%u", speedLimNum);
        SetWindowText(speedLimit, num);
        SendMessage(speedLimit, EM_LIMITTEXT, 19, 0);

        EnableControls();
    }
    else
    {
        if (*UseSpeedLim)
        {
            int sel = (int)SendDlgItemMessage(HWindow, IDC_SETSPLIMUNITS, CB_GETCURSEL, 0, 0);
            char speedLimitText[20];
            GetDlgItemText(HWindow, IDE_SETSPLIMNUMBER, speedLimitText, 20);
            if (!GetSpeedLimit(sel, speedLimitText, SpeedLimit))
                *UseSpeedLim = FALSE;
        }
    }
}

void CSetSpeedLimDialog::EnableControls()
{
    BOOL speedLimit = IsDlgButtonChecked(HWindow, IDC_SETSPLIMUSE);
    EnableWindow(GetDlgItem(HWindow, IDE_SETSPLIMNUMBER), speedLimit);
    EnableWindow(GetDlgItem(HWindow, IDC_SETSPLIMUNITS), speedLimit);
}

INT_PTR
CSetSpeedLimDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
    {
        if (HIWORD(wParam) == BN_CLICKED &&
            (LOWORD(wParam) == IDC_SETSPLIMDONTUSE || LOWORD(wParam) == IDC_SETSPLIMUSE))
        {
            EnableControls();
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}
