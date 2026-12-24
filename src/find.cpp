// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-23 | List directories ahead of the Find traversal on several threads. | Name searches waited for one directory at a time. | | Claude Opus 5.6 |
// | 2026-12-02 | Name shared UAC operations by their current role. | Avoid historical pilot terminology without changing behavior. | | GPT-6 |
// | 2026-11-15 | Share Find and Refine read scopes across one consent. | Preserve exact selected roots and stop scope preparation on cancellation. | #731 | GPT-6 |
// | 2026-11-15 | Retain large protected result identities for Refine. | Decouple identity capture from the viewer snapshot limit. | #731 | GPT-6 |
// | 2026-11-15 | Clarify late Find consent accounting. | Distinguish the duplicate pass from the removed queue capacity. | #731 | GPT-6 |
// | 2026-11-15 | Document protected Find access and session ownership. | Explain authorization scope and the lifetime of verified results. | #731 | GPT-6 |
// | 2026-11-15 | Remove the fixed protected Find queue capacity. | Keep one scoped consent across large searches. | #731 | GPT-6 |
// | 2026-11-15 | Restrict nonrecursive Find consent. | Keep the broker inside the user-requested search depth. | #731 | GPT-6 |
// | 2026-11-15 | Reuse saved Find identities in refinement. | Preserve exact protected-file authorization on repeat searches. | #731 | GPT-6 |
// | 2026-11-15 | Share approved size and Find read scopes. | Reuse one consent while preserving selected object identities. | #731 | GPT-6 |
// | 2026-11-14 | Share scoped Find authorization. | Reuse approved reads without widening content rights. | #731 | GPT-6 |
// | 2026-11-14 | Reuse an approved search-root session for denied descendants. | Avoid repeated prompts while retaining the exact search scope. | #731 | GPT-6 |
// | 2026-11-14 | Use a metadata-only broker scope for name-only Find. | Keep content access exclusive to searches requesting it. | #731 | GPT-6 |
// | 2026-11-14 | Preserve Find consent refusal across queued scopes. | Avoid asking again for other denied paths in the same search. | #731 | GPT-6 |
// | 2026-11-14 | Handle Find dialog allocation failure. | Catch the standard allocation exception before restoring the cursor. | #731 | GPT-6 |
// | 2026-11-12 | Stream protected Find directory pages. | Search wide directories under one identity-bound consent. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Remove the aggregate protected Find tree entry cap. | Search independently bounded directories under one approved session. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Mark protected Find scans incomplete when branches are skipped. | Preserve existing limits and distinguish failed access from complete results. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Carry exact FindFile identity into a separate verified viewer request. | Prevent pathname-only identity recapture after Find. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Retain protected Find provenance through viewing and refinement. | Refuse pathname-only reads when identity cannot be preserved. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Display each incomplete Find reason without losing its origin. | Keep bounded logs and carried results truthful. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Preserve typed incomplete Find reasons across searches. | Keep different omissions distinct without changing current reports. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Report exhausted protected Find scope capacity. | Distinguish the current limit from an access failure. | #731 | GPT-6.1 Terra |
// | 2026-11-10 | Use the established UTF-8 or ACP decoding for Find roots. | Keep legacy configuration roots compatible. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Traverse ordinary Find with wide paths and a pending directory stack. | Keep long Unicode results and protected requests tied to the actual path. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Default the optional Find identity to null. | Keep the default explicit in the result publication entry point. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Capture exact viewer identities while publishing protected results. | Keep protected F3 possible without retaining a search broker. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Search a verified panel root through the Find broker. | Queue the exact root before ANSI traversal and keep existing Find consent and Stop. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Use upstream result publication and owned logs for protected searches | Integrate UAC with current upstream behavior. | #731 | Codex |
// | 2026-11-09 | Report declined Find file access as cancellation. | Keep the directory-skip message for actual directories. | | Codex |
// | 2026-11-09 | Make active Find broker reads cancellable. | Stop waiting on the scoped read pipe and discard incomplete replies. | | Codex |
// | 2026-11-09 | Cancel the protected Find broker handshake on Stop. | Release the read-only pipe while preserving the transfer cancellation contract. | | Codex |
// | 2026-11-09 | Bind queued Find notifications to the originating search. | Ignore old refresh and completion messages after a restart. | | Codex |
// | 2026-11-09 | Substitute Find error details as plain text. | Preserve localization without interpreting resource text as a printf format. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Stop Find work for disconnected protected scopes. | Keep scanning and comparing the other scopes without reporting artificial access errors. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Match protected duplicate predicates during hashing. | Evaluate text, tags and digest on one broker-opened file. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Bind duplicate hashing to the revision used by protected filters. | Reject changed files between the two passes. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Match protected text and tags through one file open. | Avoid combining results from separate file revisions. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Verify every content duplicate at comparison time. | Keep stale or unreadable entries out of duplicate groups, including zero-length files. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Allow protected text and tag checks when refining Find results. | Reuse exact-file consent and preserve the original wide paths and refine mode. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Queue unreadable files discovered by the ordinary Find traversal. | Require exact-file consent for denied text or keyword reads. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Request exact-file access for protected Find candidates. | Share the verified content reader across text, keywords and duplicate comparison. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Queue multiple independently authorized Find roots. | Serialize prompts and route duplicate reads to the original scope. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Match tags in the authorized Find subtree. | Read keywords through the host and require a verified broker close. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Include approved protected files in duplicate groups. | Use the same ordering and digest progress for both sources. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Search protected file contents with the existing matcher. | Consume bounded blocks after the ordinary traversal while retaining search options. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Resume metadata Find in one verified protected subtree. | Keep ordinary search running during consent and use one bounded read-only session. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Initialize COM on the Find window thread. | Allow the UI Automation provider to marshal its thread-safe interfaces. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Report Find as finalizing when only its worker has finished. | Reserve the final state for results the dialog has published. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Track Find heartbeat and worker progress separately. | Report a stalled Find window without waiting for its UI or result locks. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Separate worker completion from user Stop. | The dialog observes actual thread exit asynchronously. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Publish Find changes in batches and store logs in the worker. | Keep large searches independent of window message handling. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Post coalesced Find result refreshes asynchronously. | Keep the search worker from blocking the GUI thread during large searches. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | OpenAI GPT-5.6 Luna Pro |

#include "precomp.h"

#include <algorithm>
#include <memory>
#include <map>
#include <vector>

#include "cfgdlg.h"
#include "find.h"
#include "find_readahead.h"
#include "findtagstream.h"
#include "storagesched.h"
#include "md5.h"
#include "common/widepath.h"
#include "common/localizedtext.h"
#include "uacbroker/uacoperations.h"
#include <array>
#include <mutex>
#include <optional>

class CFindWatchdog
{
public:
    // The main window owns scheduling. Find and its worker publish scalar data only.
    std::atomic<UINT_PTR> Acknowledged{0};
    std::atomic<CFindActivity> Activity{CFindActivity::Idle};
    std::atomic<unsigned> ResultCount{0};
    std::atomic<bool> WorkerFinished{false};
    std::atomic<bool> Closed{false};
};

namespace
{
constexpr ULONGLONG FindHangThresholdMs = 5000;
constexpr UINT FindWatchdogPeriodMs = 750;

struct CFindWatchdogEntry
{
    HWND Window;
    std::shared_ptr<CFindWatchdog> State;
    UINT_PTR Request = 0;
    ULONGLONG SentAt = 0;
};

// Both registration and polling run on the main window thread.
std::vector<CFindWatchdogEntry> FindWatchdogs;
UINT_PTR NextFindHeartbeat = 0;

void TrackFindWatchdog(HWND mainWindow, HWND findWindow, const std::shared_ptr<CFindWatchdog>& state)
{
    if (!state || !findWindow || GetCurrentThreadId() != GetWindowThreadProcessId(mainWindow, NULL))
        return;

    if (FindWatchdogs.empty() && !SetTimer(mainWindow, IDT_FIND_WATCHDOG, FindWatchdogPeriodMs, NULL))
        return;

    try
    {
        FindWatchdogs.push_back({findWindow, state});
    }
    catch (const std::bad_alloc&)
    {
        TRACE_E(LOW_MEMORY);
        if (FindWatchdogs.empty())
            KillTimer(mainWindow, IDT_FIND_WATCHDOG);
    }
}

void RecordFindWatchdogResult(CFindWatchdog* watchdog, int index)
{
    if (watchdog != NULL && index >= 0)
        UpdateFindWatchdogResultCount(watchdog, static_cast<unsigned>(index) + 1);
}
}

void UpdateFindWatchdogActivity(CFindWatchdog* watchdog, CFindActivity activity)
{
    if (watchdog == NULL)
        return;
    if (activity == CFindActivity::Searching)
    {
        UpdateFindWatchdogResultCount(watchdog, 0);
        watchdog->WorkerFinished.store(false, std::memory_order_relaxed);
    }
    watchdog->Activity.store(activity, std::memory_order_release);
}

void UpdateFindWatchdogResultCount(CFindWatchdog* watchdog, unsigned count)
{
    if (watchdog != NULL)
        watchdog->ResultCount.store(count, std::memory_order_relaxed);
}

void AcknowledgeFindWatchdog(CFindWatchdog* watchdog, UINT_PTR request)
{
    if (watchdog != NULL)
        watchdog->Acknowledged.store(request, std::memory_order_release);
}

void CloseFindWatchdog(CFindWatchdog* watchdog)
{
    if (watchdog != NULL)
        watchdog->Closed.store(true, std::memory_order_release);
}

std::wstring PollFindWatchdogs(HWND mainWindow)
{
    FindWatchdogs.erase(std::remove_if(FindWatchdogs.begin(), FindWatchdogs.end(),
                                      [](const CFindWatchdogEntry& entry)
                                      {
                                          return entry.State->Closed.load(std::memory_order_acquire) || !IsWindow(entry.Window);
                                      }),
                        FindWatchdogs.end());
    if (FindWatchdogs.empty())
    {
        KillTimer(mainWindow, IDT_FIND_WATCHDOG);
        return {};
    }

    const ULONGLONG now = GetTickCount64();
    const CFindWatchdogEntry* stalled = NULL;
    for (CFindWatchdogEntry& entry : FindWatchdogs)
    {
        if (entry.Request == entry.State->Acknowledged.load(std::memory_order_acquire))
            entry.Request = 0;
        if (entry.Request == 0)
        {
            if (++NextFindHeartbeat == 0)
                ++NextFindHeartbeat;
            if (PostMessage(entry.Window, WM_USER_FIND_HEARTBEAT, NextFindHeartbeat, 0))
            {
                entry.Request = NextFindHeartbeat;
                entry.SentAt = now;
            }
        }
        else if (now - entry.SentAt >= FindHangThresholdMs &&
                 (stalled == NULL || entry.SentAt < stalled->SentAt))
        {
            stalled = &entry;
        }
    }
    if (stalled == NULL)
        return {};

    CFindActivity activity = stalled->State->Activity.load(std::memory_order_acquire);
    const bool workerFinished = stalled->State->WorkerFinished.load(std::memory_order_acquire);
    const unsigned resultCount = stalled->State->ResultCount.load(std::memory_order_relaxed);
    if (workerFinished && (activity == CFindActivity::Searching || activity == CFindActivity::Stopping))
        activity = CFindActivity::Finishing;

    wchar_t phase[128] = {};
    wchar_t format[256] = {};
    LoadStringW(HLanguage, GetFindActivityStringID(activity), phase, _countof(phase));
    int formatID = activity == CFindActivity::Idle ? IDS_FIND_ACTIVITY_HUNG_FORMAT : IDS_FIND_ACTIVITY_HUNG_COUNT_FORMAT;
    if (LoadStringW(HLanguage, formatID, format, _countof(format)) == 0)
        return {};

    std::wstring notice(format);
    const wchar_t* fields[] = {L"{0}", L"{1}", L"{2}"};
    const std::wstring values[] = {std::to_wstring((now - stalled->SentAt) / 1000), phase,
                                  std::to_wstring(resultCount)};
    for (size_t i = 0; i < _countof(fields); ++i)
    {
        size_t pos = notice.find(fields[i]);
        if (pos != std::wstring::npos)
            notice.replace(pos, 3, values[i]);
    }
    return notice;
}

static void AddFindLog(CGrepData* data, DWORD flags, const char* text, const char* path)
{
    // The worker owns the input buffers only for this call. Copy into bounded
    // dialog-owned storage without synchronously entering the Find UI thread.
    data->Log->Add(flags, text, path);
    InterlockedExchange(&data->RefreshPending, TRUE);
}

char* FindNamedHistory[FIND_NAMED_HISTORY_SIZE];
char* FindLookInHistory[FIND_LOOKIN_HISTORY_SIZE];
char* FindGrepHistory[FIND_GREP_HISTORY_SIZE];

CFindOptions FindOptions;
CFindIgnore FindIgnore;
CFindDialogQueue FindDialogQueue("Find Dialogs");

HANDLE FindDialogContinue = NULL;

HACCEL FindDialogAccelTable = NULL;

const char* FINDOPTIONSITEM_ITEMNAME_REG = "ItemName";
const char* FINDOPTIONSITEM_SUBDIRS_REG = "SubDirectories";
const char* FINDOPTIONSITEM_WHOLEWORDS_REG = "WholeWords";
const char* FINDOPTIONSITEM_CASESENSITIVE_REG = "CaseSensitive";
const char* FINDOPTIONSITEM_HEXMODE_REG = "HexMode";
const char* FINDOPTIONSITEM_REGULAR_REG = "RegularExpresions";
const char* FINDOPTIONSITEM_AUTOLOAD_REG = "AutoLoad";
const char* FINDOPTIONSITEM_NAMED_REG = "Named";
const char* FINDOPTIONSITEM_LOOKIN_REG = "LookIn";
const char* FINDOPTIONSITEM_GREP_REG = "Grep";

const char* FINDIGNOREITEM_PATH_REG = "Path";
const char* FINDIGNOREITEM_ENABLED_REG = "Enabled";

// following variable was used up to Altap Salamander 2.5,
// where we switched to CFilterCriteria with its Save/Load
const char* OLD_FINDOPTIONSITEM_EXCLUDEMASK_REG = "ExcludeMask";

static std::string FormatFindError(int messageId, DWORD error)
{
    std::string message = LoadStr(messageId);
    const size_t placeholder = message.find("%s");
    if (placeholder != std::string::npos)
        message.replace(placeholder, 2, GetErrorText(error));
    return message;
}

//*********************************************************************************
//
// InitializeFind, ReleaseFind
//

BOOL InitializeFind()
{
    int i;
    for (i = 0; i < FIND_NAMED_HISTORY_SIZE; i++)
        FindNamedHistory[i] = NULL;
    for (i = 0; i < FIND_LOOKIN_HISTORY_SIZE; i++)
        FindLookInHistory[i] = NULL;
    for (i = 0; i < FIND_GREP_HISTORY_SIZE; i++)
        FindGrepHistory[i] = NULL;

    FindDialogContinue = HANDLES(CreateEvent(NULL, FALSE, FALSE, NULL));
    if (FindDialogContinue == NULL)
    {
        TRACE_E("Unable to create FindDialogContinue event.");
        return FALSE;
    }

    FindDialogAccelTable = HANDLES(LoadAccelerators(HInstance, MAKEINTRESOURCE(IDA_FINDDIALOGACCELS)));
    if (FindDialogAccelTable == NULL)
    {
        TRACE_E("Unable to load accelerators for Find dialog.");
        return FALSE;
    }
    return TRUE;
}

void ClearFindHistory(BOOL dataOnly)
{
    int i;
    for (i = 0; i < FIND_NAMED_HISTORY_SIZE; i++)
    {
        if (FindNamedHistory[i] != NULL)
        {
            free(FindNamedHistory[i]);
            FindNamedHistory[i] = NULL;
        }
    }

    for (i = 0; i < FIND_LOOKIN_HISTORY_SIZE; i++)
    {
        if (FindLookInHistory[i] != NULL)
        {
            free(FindLookInHistory[i]);
            FindLookInHistory[i] = NULL;
        }
    }

    for (i = 0; i < FIND_GREP_HISTORY_SIZE; i++)
    {
        if (FindGrepHistory[i] != NULL)
        {
            free(FindGrepHistory[i]);
            FindGrepHistory[i] = NULL;
        }
    }

    // we should also clear the comboboxes of open windows
    if (!dataOnly)
    {
        FindDialogQueue.BroadcastMessage(WM_USER_CLEARHISTORY, 0, 0);
    }
}

void ReleaseFind()
{
    ClearFindHistory(TRUE); // we only release data
    if (FindDialogContinue != NULL)
        HANDLES(CloseHandle(FindDialogContinue));
}

//*********************************************************************************
//
// CFindOptionsItem
//

CFindOptionsItem::CFindOptionsItem()
{
    // Internal
    ItemName[0] = 0;

    // Find dialog
    SubDirectories = TRUE;
    WholeWords = FALSE;
    CaseSensitive = FALSE;
    HexMode = FALSE;
    RegularExpresions = FALSE;

    AutoLoad = FALSE;

    NamedText[0] = 0;
    LookInText[0] = 0;
    GrepText[0] = 0;
}

CFindOptionsItem&
CFindOptionsItem::operator=(const CFindOptionsItem& s)
{
    // Internal
    lstrcpy(ItemName, s.ItemName);

    memmove(&Criteria, &s.Criteria, sizeof(Criteria));

    // Find dialog
    SubDirectories = s.SubDirectories;
    WholeWords = s.WholeWords;
    CaseSensitive = s.CaseSensitive;
    HexMode = s.HexMode;
    RegularExpresions = s.RegularExpresions;

    AutoLoad = s.AutoLoad;

    lstrcpy(NamedText, s.NamedText);
    lstrcpy(LookInText, s.LookInText);
    lstrcpy(GrepText, s.GrepText);

    return *this;
}

void CFindOptionsItem::BuildItemName()
{
    sprintf(ItemName, "\"%s\" %s \"%s\"",
            NamedText, LoadStr(IDS_FF_IN), LookInText);
}

BOOL CFindOptionsItem::Save(HKEY hKey)
{
    // optimize registry size by storing only non-default values;
    // before saving, we need to clear the key we’re going to save into
    CFindOptionsItem def;

    if (strcmp(ItemName, def.ItemName) != 0)
        SetValue(hKey, FINDOPTIONSITEM_ITEMNAME_REG, REG_SZ, ItemName, -1);
    if (SubDirectories != def.SubDirectories)
        SetValue(hKey, FINDOPTIONSITEM_SUBDIRS_REG, REG_DWORD, &SubDirectories, sizeof(DWORD));
    if (WholeWords != def.WholeWords)
        SetValue(hKey, FINDOPTIONSITEM_WHOLEWORDS_REG, REG_DWORD, &WholeWords, sizeof(DWORD));
    if (CaseSensitive != def.CaseSensitive)
        SetValue(hKey, FINDOPTIONSITEM_CASESENSITIVE_REG, REG_DWORD, &CaseSensitive, sizeof(DWORD));
    if (HexMode != def.HexMode)
        SetValue(hKey, FINDOPTIONSITEM_HEXMODE_REG, REG_DWORD, &HexMode, sizeof(DWORD));
    if (RegularExpresions != def.RegularExpresions)
        SetValue(hKey, FINDOPTIONSITEM_REGULAR_REG, REG_DWORD, &RegularExpresions, sizeof(DWORD));
    if (AutoLoad != def.AutoLoad)
        SetValue(hKey, FINDOPTIONSITEM_AUTOLOAD_REG, REG_DWORD, &AutoLoad, sizeof(DWORD));
    if (strcmp(NamedText, def.NamedText) != 0)
        SetValue(hKey, FINDOPTIONSITEM_NAMED_REG, REG_SZ, NamedText, -1);
    if (strcmp(LookInText, def.LookInText) != 0)
        SetValue(hKey, FINDOPTIONSITEM_LOOKIN_REG, REG_SZ, LookInText, -1);
    if (strcmp(GrepText, def.GrepText) != 0)
        SetValue(hKey, FINDOPTIONSITEM_GREP_REG, REG_SZ, GrepText, -1);

    // advanced options
    Criteria.Save(hKey);
    return TRUE;
}

BOOL CFindOptionsItem::Load(HKEY hKey, DWORD cfgVersion)
{
    GetValue(hKey, FINDOPTIONSITEM_ITEMNAME_REG, REG_SZ, ItemName, ITEMNAME_TEXT_LEN);
    GetValue(hKey, FINDOPTIONSITEM_SUBDIRS_REG, REG_DWORD, &SubDirectories, sizeof(DWORD));
    GetValue(hKey, FINDOPTIONSITEM_WHOLEWORDS_REG, REG_DWORD, &WholeWords, sizeof(DWORD));
    GetValue(hKey, FINDOPTIONSITEM_CASESENSITIVE_REG, REG_DWORD, &CaseSensitive, sizeof(DWORD));
    GetValue(hKey, FINDOPTIONSITEM_HEXMODE_REG, REG_DWORD, &HexMode, sizeof(DWORD));
    GetValue(hKey, FINDOPTIONSITEM_REGULAR_REG, REG_DWORD, &RegularExpresions, sizeof(DWORD));
    GetValue(hKey, FINDOPTIONSITEM_AUTOLOAD_REG, REG_DWORD, &AutoLoad, sizeof(DWORD));
    GetValue(hKey, FINDOPTIONSITEM_NAMED_REG, REG_SZ, NamedText, NAMED_TEXT_LEN);
    GetValue(hKey, FINDOPTIONSITEM_LOOKIN_REG, REG_SZ, LookInText, LOOKIN_TEXT_LEN);
    GetValue(hKey, FINDOPTIONSITEM_GREP_REG, REG_SZ, GrepText, GREP_TEXT_LEN);

    if (cfgVersion <= 13)
    {
        // conversion of old values

        // exclude mask
        BOOL excludeMask = FALSE;
        GetValue(hKey, OLD_FINDOPTIONSITEM_EXCLUDEMASK_REG, REG_DWORD, &excludeMask, sizeof(DWORD));
        if (excludeMask)
        {
            memmove(NamedText + 1, NamedText, NAMED_TEXT_LEN - 1);
            NamedText[0] = '|';
        }

        Criteria.LoadOld(hKey);
    }
    else
        Criteria.Load(hKey);

    return TRUE;
}

//*********************************************************************************
//
// CFindOptions
//

CFindOptions::CFindOptions()
    : Items(20, 10)
{
}

BOOL CFindOptions::Save(HKEY hKey)
{
    ClearKey(hKey);

    HKEY subKey;
    char buf[30];
    int i;
    for (i = 0; i < Items.Count; i++)
    {
        itoa(i + 1, buf, 10);
        if (CreateKey(hKey, buf, subKey))
        {
            Items[i]->Save(subKey);
            CloseKey(subKey);
        }
        else
            break;
    }
    return TRUE;
}

BOOL CFindOptions::Load(HKEY hKey, DWORD cfgVersion)
{
    HKEY subKey;
    char buf[30];
    int i = 1;
    strcpy(buf, "1");
    Items.DestroyMembers();
    while (OpenKey(hKey, buf, subKey))
    {
        CFindOptionsItem* item = new CFindOptionsItem();
        if (item == NULL)
        {
            TRACE_E(LOW_MEMORY);
            break;
        }
        item->Load(subKey, cfgVersion);
        Items.Add(item);
        if (!Items.IsGood())
        {
            Items.ResetState();
            delete item;
            break;
        }
        itoa(++i, buf, 10);
        CloseKey(subKey);
    }

    return TRUE;
}

BOOL CFindOptions::Load(CFindOptions& source)
{
    CFindOptionsItem* item;
    Items.DestroyMembers();
    int i;
    for (i = 0; i < source.Items.Count; i++)
    {
        item = new CFindOptionsItem();
        if (item == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return FALSE;
        }
        *item = *source.Items[i];
        Items.Add(item);
        if (!Items.IsGood())
        {
            delete item;
            Items.ResetState();
            return FALSE;
        }
    }
    return TRUE;
}

BOOL CFindOptions::Add(CFindOptionsItem* item)
{
    Items.Add(item);
    if (!Items.IsGood())
    {
        Items.ResetState();
        return FALSE;
    }
    return TRUE;
}

//*********************************************************************************
//
// CFindIgnoreItem
//

CFindIgnoreItem::CFindIgnoreItem()
{
    Enabled = TRUE;
    Path = NULL;
    Type = fiitUnknow;
}

CFindIgnoreItem::~CFindIgnoreItem()
{
    if (Path != NULL)
        free(Path);
}

//*********************************************************************************
//
// CFindIgnore
//

CFindIgnore::CFindIgnore()
    : Items(5, 5)
{
    Reset();
}

void CFindIgnore::Reset()
{
    Items.DestroyMembers();

    Add(TRUE, "\\System Volume Information");
    Add(FALSE, "Local Settings\\Temporary Internet Files");
}

BOOL CFindIgnore::Save(HKEY hKey)
{
    ClearKey(hKey);

    HKEY subKey;
    char buf[30];
    int i;
    for (i = 0; i < Items.Count; i++)
    {
        itoa(i + 1, buf, 10);
        if (CreateKey(hKey, buf, subKey))
        {
            SetValue(subKey, FINDIGNOREITEM_PATH_REG, REG_SZ, Items[i]->Path, -1);
            if (!Items[i]->Enabled) // save only if it is FALSE
                SetValue(subKey, FINDIGNOREITEM_ENABLED_REG, REG_DWORD, &Items[i]->Enabled, sizeof(DWORD));
            CloseKey(subKey);
        }
        else
            break;
    }
    return TRUE;
}

BOOL CFindIgnore::Load(HKEY hKey, DWORD cfgVersion)
{
    HKEY subKey;
    char buf[30];
    int i = 1;
    strcpy(buf, "1");
    Items.DestroyMembers();
    while (OpenKey(hKey, buf, subKey))
    {
        CFindIgnoreItem* item = new CFindIgnoreItem;
        if (item == NULL)
        {
            TRACE_E(LOW_MEMORY);
            break;
        }
        char path[MAX_PATH];
        if (!GetValue(subKey, FINDIGNOREITEM_PATH_REG, REG_SZ, path, MAX_PATH))
            path[0] = 0;
        item->Path = DupStr(path);
        if (!GetValue(subKey, FINDIGNOREITEM_ENABLED_REG, REG_DWORD, &item->Enabled, sizeof(DWORD)))
            item->Enabled = TRUE; // saved only if it is FALSE
        if (Configuration.ConfigVersion < 32)
        {
            // users were confused that this folder was not searched
            // so we keep it listed but uncheck the checkbox
            // anyone interested can manually enable it
            if (strcmp(item->Path, "Local Settings\\Temporary Internet Files") == 0)
                item->Enabled = FALSE;
        }
        Items.Add(item);
        if (!Items.IsGood())
        {
            Items.ResetState();
            delete item;
            break;
        }
        itoa(++i, buf, 10);
        CloseKey(subKey);
    }

    return TRUE;
}

BOOL CFindIgnore::Load(CFindIgnore* source)
{
    Items.DestroyMembers();
    int i;
    for (i = 0; i < source->Items.Count; i++)
    {
        CFindIgnoreItem* item = source->At(i);
        if (!Add(item->Enabled, item->Path))
            return FALSE;
    }
    return TRUE;
}

BOOL CFindIgnore::Prepare(CFindIgnore* source)
{
    Items.DestroyMembers();
    int i;
    for (i = 0; i < source->Items.Count; i++)
    {
        CFindIgnoreItem* item = source->At(i);
        if (item->Enabled) // we are only interested in enabled items
        {
            const char* path = item->Path;
            while (*path == ' ')
                path++;
            CFindIgnoreItemType type = fiitRelative;
            if (path[0] == '\\' && path[1] != '\\')
                type = fiitRooted;
            else if ((path[0] == '\\' && path[1] == '\\') ||
                     LowerCase[path[0]] >= 'a' && LowerCase[path[0]] <= 'z' && path[1] == ':')
                type = fiitFull;

            char buff[3 * MAX_PATH];
            if (strlen(path) >= 2 * MAX_PATH)
            {
                TRACE_E("CFindIgnore::Prepare() Path too long!");
                return FALSE;
            }
            if (type == fiitFull)
            {
                strcpy(buff, path);
            }
            else
            {
                if (path[0] == '\\')
                    strcpy(buff, path);
                else
                {
                    buff[0] = '\\';
                    strcpy(buff + 1, path);
                }
            }
            if (buff[strlen(buff) - 1] != '\\')
                strcat(buff, "\\");
            if (!Add(TRUE, buff))
                return FALSE;
            item = Items[Items.Count - 1];
            item->Type = type;
            item->Len = (int)strlen(buff);
        }
    }
    return TRUE;
}

const char* SkipRoot(const char* path)
{
    if (path[0] == '\\' && path[1] == '\\') // UNC
    {
        const char* s = path + 2;
        while (*s != 0 && *s != '\\')
            s++;
        if (*s != 0)
            s++; // '\\'
        while (*s != 0 && *s != '\\')
            s++;
        return s;
    }
    else
    {
        return path + 2;
    }
}

BOOL CFindIgnore::Contains(const char* path, int startPathLen)
{
    // full path
    int i;
    for (i = 0; i < Items.Count; i++)
    {
        // startPathLen is the path length entered in the Find dialog (search root);
        // only its subpaths are ignored, see https://forum.altap.cz/viewtopic.php?f=7&t=7434
        CFindIgnoreItem* item = Items[i];
        switch (item->Type)
        {
        case fiitFull:
        {
            if (item->Len > startPathLen && StrNICmp(path, item->Path, item->Len) == 0)
                return TRUE;
            break;
        }

        case fiitRooted:
        {
            const char* noRoot = SkipRoot(path);
            if ((noRoot - path) + item->Len > startPathLen && StrNICmp(noRoot, item->Path, item->Len) == 0)
                return TRUE;
            break;
        }

        case fiitRelative:
        {
            const char* m = path;
            while (m != NULL)
            {
                m = StrIStr(m, item->Path);
                if (m != NULL) // found
                {
                    if ((m - path) + item->Len > startPathLen) // is it a subpath? then ignore it
                        return TRUE;
                    m++; // look for another occurrence, maybe it will be in a subpath
                }
            }
            break;
        }
        }
    }
    return FALSE;
}

BOOL CFindIgnore::Move(int srcIndex, int dstIndex)
{
    CFindIgnoreItem* tmp = Items[srcIndex];
    if (srcIndex < dstIndex)
    {
        int i;
        for (i = srcIndex; i < dstIndex; i++)
            Items[i] = Items[i + 1];
    }
    else
    {
        int i;
        for (i = srcIndex; i > dstIndex; i--)
            Items[i] = Items[i - 1];
    }
    Items[dstIndex] = tmp;
    return TRUE;
}

BOOL CFindIgnore::Add(BOOL enabled, const char* path)
{
    CFindIgnoreItem* item = new CFindIgnoreItem;
    if (item == NULL)
    {
        TRACE_E(LOW_MEMORY);
        return FALSE;
    }
    item->Enabled = enabled;
    item->Path = DupStr(path);
    if (item->Path == NULL)
    {
        TRACE_E(LOW_MEMORY);
        delete item;
        return FALSE;
    }
    Items.Add(item);
    if (!Items.IsGood())
    {
        Items.ResetState();
        delete item;
        return FALSE;
    }
    return TRUE;
}

BOOL CFindIgnore::AddUnique(BOOL enabled, const char* path)
{
    int len = (int)strlen(path);
    if (len < 1)
        return FALSE;
    if (path[len - 1] == '\\') // compare without trailing backslashes
        len--;
    int i;
    for (i = 0; i < Items.Count; i++)
    {
        CFindIgnoreItem* item = Items[i];
        int itemLen = (int)strlen(item->Path);
        if (itemLen < 1)
            continue;
        if (item->Path[itemLen - 1] == '\\') // compare without a trailing backslash
            itemLen--;
        if (len != itemLen)
            continue;
        if (StrNICmp(path, item->Path, len) == 0)
        {
            item->Enabled = TRUE; // always enable this item
            return TRUE;
        }
    }
    // not found -- add it
    return Add(enabled, path);
}

BOOL CFindIgnore::Set(int index, BOOL enabled, const char* path)
{
    if (index < 0 || index >= Items.Count)
    {
        TRACE_E("Index is out of range");
        return FALSE;
    }
    char* p = DupStr(path);
    if (p == NULL)
    {
        TRACE_E(LOW_MEMORY);
        return FALSE;
    }
    CFindIgnoreItem* item = Items[index];
    if (item->Path != NULL)
        free(item->Path);
    item->Path = p;
    item->Enabled = enabled;
    return TRUE;
}

//*********************************************************************************
//
// CDuplicateCandidates
//
// Container for CFoundFilesData when searching for duplicate files.
// 1) In the first phase, all files matching the Find criteria are added
//    to the CDuplicateCandidates object using the Add method.
// 2) Then the Examine() method is called which sorts the array using data->FindDupFlags criteria. If file contents
//    are compared, MD5 digests are calculated for potentially identical files.
//    Then, the array is sorted again and single files are removed so
//    Only files that appear at least twice remain in the array.
//    These get a Group variable so that sets can be distinguished in the result window.
//

constexpr size_t legacyFindProtectedScopes = 32; // only for historical carried incomplete results
using FindProtectedSessions = std::vector<Uac::ListingSession*>;

enum class FindQueueResult { Added, Stopped, Limit, Failed, OutOfMemory };

// The later duplicate-content pass may request access only if the search has
// not already used its operation-wide consent allowance.
static bool FindFileConsentLimit(DWORD error, DWORD attributes, size_t remaining)
{
    return error == ERROR_ACCESS_DENIED && !remaining &&
           !(attributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_ENCRYPTED));
}

void FindProtectedScopeLimitText(bool carried, char* output, size_t capacity) noexcept
{
    if (!output || !capacity)
        return;
    char limit[32]{};
    const int id = carried ? IDS_UAC_FIND_SCOPE_LIMIT_CARRIED : IDS_UAC_FIND_SCOPE_LIMIT;
    if (_ultoa_s(static_cast<unsigned long>(legacyFindProtectedScopes), limit, sizeof(limit), 10) != 0 ||
        !Salamander::LocalizedText::Write(output, capacity, LoadStr(id), limit))
        strncpy_s(output, capacity, GetErrorText(ERROR_BUFFER_OVERFLOW), _TRUNCATE);
}

int FindIncompleteStatusStringID(unsigned reasons)
{
    return reasons == FindIncompleteScopeCapacity ? IDS_FIND_ACTIVITY_INCOMPLETE : IDS_FIND_ACTIVITY_INCOMPLETE_OTHER;
}

int FindIncompleteReasonStringID(unsigned reason)
{
    switch (reason)
    {
    case FindIncompleteDirectoryCapacity: return IDS_FIND_INCOMPLETE_DIRECTORY_CAPACITY;
    case FindIncompleteScanBudget: return IDS_FIND_INCOMPLETE_SCAN_BUDGET;
    case FindIncompleteScanDepth: return IDS_FIND_INCOMPLETE_DEPTH;
    case FindIncompleteReparse: return IDS_FIND_INCOMPLETE_REPARSE;
    case FindIncompleteProtectedFailure: return IDS_FIND_INCOMPLETE_PROTECTED_FAILURE;
    default: return IDS_FIND_ACTIVITY_INCOMPLETE_OTHER;
    }
}

void FindIncompleteReasonText(unsigned reason, char* output, size_t capacity) noexcept
{
    if (!output || !capacity)
        return;
    if (reason == FindIncompleteScopeCapacity)
        FindProtectedScopeLimitText(true, output, capacity);
    else
        strncpy_s(output, capacity, LoadStr(FindIncompleteReasonStringID(reason)), _TRUNCATE);
}

static void ReportFindScopeLimit(CGrepData* data, const char* path)
{
    if (data->StopSearch)
        return;
    data->IncompleteReasons |= FindIncompleteScopeCapacity;
    char message[1024];
    FindProtectedScopeLimitText(false, message, sizeof(message));
    if (!data->StopSearch)
        AddFindLog(data, FLI_ERROR, message, path);
}

namespace
{
// A separate launch thread lets the ordinary search keep running while the
// Find dialog owns the consent prompt; the mutex prevents overlapping prompts.
struct FindConsent
{
    CGrepData* data;
    const std::wstring& path;
    Uac::ListingSession& session;
    FindConsentScope scope;
    DWORD result = ERROR_CANCELLED;

    static DWORD WINAPI Launch(void* context)
    {
#ifndef CALLSTK_DISABLE
        CCallStack stack;
#endif
        auto& request = *static_cast<FindConsent*>(context);
        if (request.data->StopSearch)
            return 0;
        static std::mutex consentMutex;
        const std::unique_lock<std::mutex> consent(consentMutex, std::try_to_lock);
        if (!consent.owns_lock())
            request.result = ERROR_BUSY;
        else if (SendMessage(request.data->ConsentWindow, WM_USER_FIND_PROTECTED_CONSENT,
                             reinterpret_cast<WPARAM>(&request.path), static_cast<LPARAM>(request.scope)) &&
                 !request.data->StopSearch)
            request.result = request.session.Start(request.data->ConsentWindow, request.data->StopEvent);
        return 0;
    }
};

// Duplicate hashing can discover denied content after traversal has ended.
// Prepare the actual search root so later eligible candidates share this grant.
DWORD AuthorizeFindFile(CGrepData* data, const std::wstring& path, Uac::ListingSession& session, bool recursive,
                        bool preparedSelection = false)
{
    if (data->StopSearch)
        return ERROR_CANCELLED;
    if (!preparedSelection && !session.PrepareFind(path, true, recursive))
        return ERROR_ACCESS_DENIED;
    const auto& description = preparedSelection ? session.GetSelectionDescription() : path;
    FindConsent consent{data, description, session, FindConsentScope::Content};
    HANDLE thread = HANDLES(CreateThread(nullptr, 0, FindConsent::Launch, &consent, 0, nullptr));
    if (!thread)
        return ERROR_NOT_ENOUGH_MEMORY;
    WaitForSingleObject(thread, INFINITE);
    HANDLES(CloseHandle(thread));
    return consent.result;
}
}

static bool FindDuplicateContent(const CGrepData& data)
{
    constexpr DWORD flags = FIND_DUPLICATES_SIZE | FIND_DUPLICATES_CONTENT;
    return data.FindDuplicates && (data.FindDupFlags & flags) == flags;
}

BOOL TestFileContentAux(BOOL& ok, CQuadWord& fileOffset, const CQuadWord& totalSize,
                        DWORD viewSize, const char* path, char* txt, CGrepData* data);

// Apply the same search criteria to broker-backed content without giving the
// property handler an elevated process or exposing files outside the session.
class ProtectedFindPredicates
{
public:
    void Prepare(const CGrepData* data)
    {
        if (data->Criteria.HasTags())
        {
            const auto text = SalMultiByteToWidePath(data->Criteria.GetTagsText(), CP_UTF8);
            ParseFileTagsW(text.c_str(), requestedTags);
        }
    }

    bool Match(CGrepData* data, Uac::ListingSession& session, const std::wstring& path,
               const std::string& display, const CQuadWord& size, DWORD& error)
    {
        return (requestedTags.empty() || MatchTags(data, session, path, size.Value, error)) &&
               (!data->Grep || MatchContent(data, session, display, size, error));
    }

private:
    struct TagRead
    {
        CGrepData* data;
        Uac::ListingSession& session;
    };

    bool MatchContent(CGrepData* data, Uac::ListingSession& session, const std::string& pathText, const CQuadWord& listedSize, DWORD& error)
    {
        if (content.empty())
        {
            try
            {
                content.resize(4 * Uac::archiveReadBlock);
            }
            catch (const std::bad_alloc&)
            {
                error = ERROR_NOT_ENOUGH_MEMORY;
                return false;
            }
        }

        CQuadWord offset(0, 0);
        BOOL found = FALSE;
        while (!error && !data->StopSearch && offset < listedSize)
        {
            const DWORD viewSize = static_cast<DWORD>(std::min<ULONGLONG>(content.size(), listedSize.Value - offset.Value));
            for (DWORD position = 0; position < viewSize && !error && !data->StopSearch;)
            {
                const DWORD count = std::min<DWORD>(Uac::archiveReadBlock, viewSize - position);
                error = session.ReadContent(offset.Value + position, content.data() + position, count);
                position += count;
            }
            if (error || data->StopSearch)
                break;
            const CQuadWord before(offset);
            if (!TestFileContentAux(found, offset, listedSize, viewSize, pathText.c_str(), content.data(), data) || found)
                break;
            if (!data->StopSearch && offset == before)
                error = ERROR_INVALID_DATA;
        }
        return found;
    }

    static DWORD ReadTagBlock(void* context, ULONGLONG offset, void* output, DWORD bytes)
    {
        auto& request = *static_cast<TagRead*>(context);
        return request.data->StopSearch ? ERROR_CANCELLED : request.session.ReadContent(offset, output, bytes);
    }

    bool MatchTags(CGrepData* data, Uac::ListingSession& session, const std::wstring& filePath, ULONGLONG size, DWORD& error)
    {
        // Keep the property handler in the host: only its bounded stream reads
        // are serviced by the approved broker session.
        TagRead request{data, session};
        auto* stream = CFindTagStream::Create(size, Uac::archiveReadBlock, ReadTagBlock, &request);
        if (!stream)
        {
            error = ERROR_NOT_ENOUGH_MEMORY;
            return false;
        }
        std::vector<std::wstring> tags;
        const HRESULT hr = ReadFileTagsFromStreamW(filePath.c_str(), stream, tags);
        error = stream->Detach();
        stream->Release();
        if (!error && FAILED(hr))
            error = static_cast<DWORD>(hr);
        return !error && FileTagValuesMatchW(tags, requestedTags, data->Criteria.GetTagsMode()) != FALSE;
    }

    std::vector<char> content;
    std::vector<std::wstring> requestedTags;
};

class CDuplicateCandidates : public TIndirectArray<CFoundFilesData>
{
public:
    CDuplicateCandidates() : TIndirectArray<CFoundFilesData>(2000, 4000) {}

    // - loading/calculating MD5 digests
    // - removing single files
    // - setting the Group variable
    // - setting the Different flag
    void Examine(CGrepData* data, const FindProtectedSessions& protectedSessions, size_t remainingFileConsents,
                 Uac::ListingSession* preparedSelection);
protected:
    // compares two records using criteria byName, bySize and byMD5
    // byPath is a criterium with the lowest priority and is used only for clearer output
    int CompareFunc(CFoundFilesData* f1, CFoundFilesData* f2, BOOL byName, BOOL bySize, BOOL byMD5, BOOL byPath);

    // sort stored files by byName, bySize and byMD5 criteria
    void QuickSort(int left, int right, BOOL byName, BOOL bySize, BOOL byMD5);

    // goes through all stored items and uses CompareFunc to identify those that
    // appear only once; those are then removed from the array
    // before calling this method, the array must be sorted with QuickSort
    void RemoveSingleFiles(BOOL byName, BOOL bySize, BOOL byMD5);

    // goes through all stored items and uses CompareFunc assign them
    // to groups; Alternates the Different bit for the groups  (0, 1, 0, 1, 0, 1, ...)
    // before calling this method, the array must be sorted with QuickSort
    void SetDifferentFlag(BOOL byName, BOOL bySize, BOOL byMD5);

    // goes through all stored items and uses the Different flag to assign
    // Group values; groups are numbered increasingly (0, 1, 2, 3, 4, 5, ...)
    void SetGroupByDifferentFlag();

    // compute MD5 from the file 'file'
    // 'progress' is the numeric value shown in the status bar (optimized so we do not
    // update the same porgress repeatedly)
    // 'readSize' holds the number of bytes read so far across all files
    // 'totalSize' is the total number of bytes of all files for which the MD5 digest
    // will be determined
    // the method returns TRUE, if the MD5 value was successfully read; the digest is stored at
    // (BYTE*)data->Group
    // the method returns FALSE on read errors or when the user aborts the operation
    // (then, the variable data->StopSearch is set to TRUE)
    BOOL GetMD5Digest(CGrepData* data, CFoundFilesData* file,
                      int* progress, CQuadWord* readSize, const CQuadWord* totalSize,
                      Uac::ListingSession* protectedSession, size_t& remainingFileConsents,
                      ProtectedFindPredicates& predicates, Uac::ListingSession& digestSession, bool preparedSelection);
};

int CDuplicateCandidates::CompareFunc(CFoundFilesData* f1, CFoundFilesData* f2,
                                      BOOL byName, BOOL bySize, BOOL byMD5, BOOL byPath)
{
    int res;
    if (bySize)
    {
        if (byName)
            res = CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE, f1->NameW.c_str(), -1, f2->NameW.c_str(), -1) - CSTR_EQUAL;
        else
            res = 0;
        if (res == 0)
        {
            if (f1->Size < f2->Size)
                res = -1;
            else
            {
                if (f1->Size == f2->Size)
                {
                    if (!byMD5 || f1->Size == CQuadWord(0, 0))
                        res = 0;
                    else
                        res = memcmp((void*)f1->Group, (void*)f2->Group, MD5_DIGEST_SIZE);
                }
                else
                    res = 1;
            }
        }
    }
    else
    {
        // byName && !bySize
        res = CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE, f1->NameW.c_str(), -1, f2->NameW.c_str(), -1) - CSTR_EQUAL;
    }
    if (byPath && res == 0)
        res = CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE, f1->PathW.c_str(), -1, f2->PathW.c_str(), -1) - CSTR_EQUAL;
    return res;
}

void CDuplicateCandidates::QuickSort(int left, int right, BOOL byName, BOOL bySize, BOOL byMD5)
{

LABEL_QuickSort:

    int i = left, j = right;
    CFoundFilesData* pivot = At((i + j) / 2);

    do
    {
        while (CompareFunc(At(i), pivot, byName, bySize, byMD5, TRUE) < 0 && i < right)
            i++;
        while (CompareFunc(pivot, At(j), byName, bySize, byMD5, TRUE) < 0 && j > left)
            j--;

        if (i <= j)
        {
            CFoundFilesData* swap = At(i);
            At(i) = At(j);
            At(j) = swap;
            i++;
            j--;
        }
    } while (i <= j);

    // the following "nice" code was replaced by a version that saves stack space (max. log(N) recursion depth)
    //  if (left < j) QuickSort(left, j, byName, bySize, byMD5);
    //  if (i < right) QuickSort(i, right, byName, bySize, byMD5);

    if (left < j)
    {
        if (i < right)
        {
            if (j - left < right - i) // both halves must be sorted: send the smaller half to recursion and handle the other via "goto"
            {
                QuickSort(left, j, byName, bySize, byMD5);
                left = i;
                goto LABEL_QuickSort;
            }
            else
            {
                QuickSort(i, right, byName, bySize, byMD5);
                right = j;
                goto LABEL_QuickSort;
            }
        }
        else
        {
            right = j;
            goto LABEL_QuickSort;
        }
    }
    else
    {
        if (i < right)
        {
            left = i;
            goto LABEL_QuickSort;
        }
    }
}

#define DUPLICATES_BUFFER_SIZE 16384 // buffer size for MD5 calculation

static bool FindListedIdentityMatches(const Uac::MoveFileIdentity* identity,
                                      const Uac::ArchiveRevision& revision)
{
    return !identity || (revision.serial == identity->serial &&
        memcmp(revision.fileId, identity->id, sizeof(identity->id)) == 0);
}

static std::wstring FindSearchRootForFile(CGrepData* data, const std::wstring& fullPath, bool& recursive)
{
    // A later duplicate-content read may only request a root the user searched;
    // use the most specific matching root and preserve nonrecursive searches.
    std::wstring searchRoot;
    for (int rootIndex = 0; rootIndex < data->Data->Count; ++rootIndex)
    {
        const auto* search = data->Data->At(rootIndex);
        const auto& directory = search->Dir;
        auto root = SalPathRemoveExtendedPrefixW(SalMultiByteToWidePath(directory.c_str(),
            IsValidPathUtf8Text(directory.c_str()) ? CP_UTF8 : CP_ACP).c_str());
        if (root.size() > 3 && root.back() == L'\\') root.pop_back();
        if (!root.empty() && fullPath.size() > root.size() && fullPath.compare(0, root.size(), root) == 0 &&
            (root.back() == L'\\' || fullPath[root.size()] == L'\\') && root.size() > searchRoot.size())
        {
            const size_t start = root.size() + (root.back() == L'\\' ? 0 : 1);
            if (!search->IncludeSubDirs && fullPath.find(L'\\', start) != std::wstring::npos) continue;
            recursive = search->IncludeSubDirs != FALSE;
            searchRoot = std::move(root);
        }
    }
    return searchRoot;
}

BOOL CDuplicateCandidates::GetMD5Digest(CGrepData* data, CFoundFilesData* file,
                                        int* progress, CQuadWord* readSize, const CQuadWord* totalSize,
                                        Uac::ListingSession* protectedSession, size_t& remainingFileConsents,
                                        ProtectedFindPredicates& predicates, Uac::ListingSession& digestSession,
                                        bool preparedSelection)
{
    bool scoped = file->ProtectedScope != 0;
    const std::wstring fullPath = file->GetFullNameW();
    const std::string display = SalWideToMultiBytePath(fullPath.c_str(), CP_UTF8);
    data->SearchingText->Set(display.c_str());
    HANDLE local = INVALID_HANDLE_VALUE;
    DWORD error = ERROR_SUCCESS;
    ULONGLONG size = 0;
    FILE_BASIC_INFO initial{};
    bool opened = false;
    Uac::PreparedLeaf deniedFile;
    bool verifyDeniedFile = false;
    if (!scoped)
    {
        const std::wstring apiPath = SalPathAddExtendedPrefixW(fullPath.c_str());
        local = HANDLES_Q(CreateFileW(apiPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                      NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL));
        opened = local != INVALID_HANDLE_VALUE;
        if (opened)
        {
            LARGE_INTEGER length{};
            ULARGE_INTEGER listedWrite{};
            listedWrite.LowPart = file->LastWrite.dwLowDateTime;
            listedWrite.HighPart = file->LastWrite.dwHighDateTime;
            if (!GetFileSizeEx(local, &length) || !GetFileInformationByHandleEx(local, FileBasicInfo, &initial, sizeof(initial)))
                error = GetLastError();
            else if (length.QuadPart < 0 || static_cast<ULONGLONG>(length.QuadPart) != file->Size.Value ||
                     static_cast<ULONGLONG>(initial.LastWriteTime.QuadPart) != listedWrite.QuadPart)
                error = ERROR_FILE_INVALID;
            else
                size = static_cast<ULONGLONG>(length.QuadPart);
        }
        else
        {
            error = GetLastError();
            if (error == ERROR_ACCESS_DENIED &&
                !(file->Attr & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_ENCRYPTED)))
            {
                if (!deniedFile.PrepareView(fullPath))
                    error = ERROR_FILE_INVALID;
                else
                    verifyDeniedFile = true;
                if (!verifyDeniedFile) { /* preserve the original error path without opening another object */ }
                // Prefer a live session covering this candidate before asking
                // for the remaining operation's one content-read consent.
                else if (digestSession.IsOpen() && digestSession.Contains(fullPath))
                {
                    protectedSession = &digestSession;
                    error = ERROR_SUCCESS;
                    scoped = true;
                }
                else if (protectedSession && protectedSession->IsOpen() && protectedSession->Contains(fullPath))
                {
                    error = ERROR_SUCCESS;
                    scoped = true;
                }
                else if (FindFileConsentLimit(error, file->Attr, remainingFileConsents))
                    data->IncompleteReasons |= FindIncompleteProtectedFailure;
                else
                {
                    --remainingFileConsents;
                    bool recursive = false;
                    const auto searchRoot = FindSearchRootForFile(data, fullPath, recursive);
                    error = searchRoot.empty() ? ERROR_ACCESS_DENIED : AuthorizeFindFile(data, searchRoot, digestSession, recursive, preparedSelection);
                    if (!error)
                    {
                        protectedSession = &digestSession;
                        scoped = true;
                    }
                }
            }
        }
    }
    bool match = true;
    if (scoped)
    {
        // Check size and timestamp, and recheck any captured listing or local
        // identity, before applying predicates or hashing broker bytes.
        FILETIME modified{};
        Uac::ArchiveRevision revision{};
        error = protectedSession ? protectedSession->OpenContent(fullPath, size, modified, revision) : ERROR_ACCESS_DENIED;
        opened = error == ERROR_SUCCESS;
        if (opened)
        {
            if (size != file->Size.Value || CompareFileTime(&modified, &file->LastWrite) != 0 ||
                !FindListedIdentityMatches(file->ProtectedListedIdentity.get(), revision) ||
                (verifyDeniedFile && !deniedFile.MatchesReadSource(revision)))
                error = ERROR_FILE_INVALID;
            else
                match = predicates.Match(data, *protectedSession, fullPath, display, file->Size, error);
        }
    }
    BYTE buffer[DUPLICATES_BUFFER_SIZE];
    MD5 context;
    ULONGLONG offset = 0;
    while (match && !error && !data->StopSearch && offset < size)
    {
        const DWORD requested = static_cast<DWORD>(std::min<ULONGLONG>(sizeof(buffer), size - offset));
        DWORD read = requested;
        if (scoped)
            error = protectedSession->ReadContent(offset, buffer, read);
        else if (!ReadFile(local, buffer, requested, &read, nullptr))
            error = GetLastError();
        else if (!read)
            error = ERROR_HANDLE_EOF;

        if (error || data->StopSearch)
            break;
        offset += read;
        context.update(buffer, read);
        *readSize += CQuadWord(read, 0);
        const int newProgress = *readSize >= *totalSize ? (totalSize->Value == 0 ? 0 : 100)
            : static_cast<int>(((*readSize * CQuadWord(100, 0)) / *totalSize).Value);
        if (newProgress != *progress)
        {
            *progress = newProgress;
            char value[] = {static_cast<char>(newProgress), 0};
            data->SearchingText2->Set(value);
        }
    }
    if (scoped && opened)
    {
        const DWORD closeError = protectedSession->CloseContent();
        if (!error)
            error = closeError;
    }
    if (local != INVALID_HANDLE_VALUE)
    {
        if (!error && !data->StopSearch)
        {
            FILE_BASIC_INFO current{};
            LARGE_INTEGER length{};
            if (!GetFileInformationByHandleEx(local, FileBasicInfo, &current, sizeof(current)) || !GetFileSizeEx(local, &length))
                error = GetLastError();
            else if (static_cast<ULONGLONG>(length.QuadPart) != size ||
                     current.LastWriteTime.QuadPart != initial.LastWriteTime.QuadPart ||
                     current.ChangeTime.QuadPart != initial.ChangeTime.QuadPart)
                error = ERROR_FILE_INVALID;
        }
        HANDLES(CloseHandle(local));
    }
    if (data->StopSearch)
        return FALSE;
    if (error)
    {
        data->IncompleteReasons |= FindIncompleteProtectedFailure;
        const auto message = error == ERROR_CANCELLED ? std::string(GetErrorText(error)) :
            FormatFindError(opened ? IDS_ERROR_READING_FILE2 : IDS_ERROR_OPENING_FILE2, error);
        const DWORD flags = error == ERROR_CANCELLED ? FLI_INFO : FLI_ERROR;
        FIND_LOG_ITEM log{flags, message.c_str(), display.c_str()};
        AddFindLog(data, log.Flags, log.Text, log.Path);
        return FALSE;
    }
    if (!match)
        return FALSE;
    if (file->Group)
    {
        context.finalize();
        memcpy(reinterpret_cast<BYTE*>(file->Group), context.digest, MD5_DIGEST_SIZE);
    }
    return TRUE;
}

void CDuplicateCandidates::RemoveSingleFiles(BOOL byName, BOOL bySize, BOOL byMD5)
{
    if (Count == 0)
        return;

    CFoundFilesData* lastData = Count > 0 ? At(Count - 1) : NULL;
    int lastDataIndex = Count - 1;
    BOOL lastIsSingle = TRUE;
    int i;
    for (i = Count - 2; i >= 0; i--)
    {
        if (CompareFunc(At(i), lastData, byName, bySize, byMD5, FALSE) == 0)
        {
            lastIsSingle = FALSE;
        }
        else
        {
            if (lastIsSingle)
            {
                // lastData points to an item that occurs only once; remove it
                Delete(lastDataIndex);
            }
            lastDataIndex = i;
            lastData = At(i);
            lastIsSingle = TRUE;
        }
    }
    if (lastIsSingle)
    {
        // lastData points to an item that occurs only once; remove it
        Delete(lastDataIndex);
    }
}

void CDuplicateCandidates::SetDifferentFlag(BOOL byName, BOOL bySize, BOOL byMD5)
{
    if (Count == 0)
        return;

    CFoundFilesData* lastData = NULL;
    int different = 0;
    if (Count > 0)
    {
        lastData = At(0);
        lastData->Different = different;
    }
    int i;
    for (i = 1; i < Count; i++)
    {
        CFoundFilesData* data = At(i);
        if (CompareFunc(data, lastData, byName, bySize, byMD5, FALSE) == 0)
        {
            data->Different = different;
        }
        else
        {
            different++;
            if (different > 1)
                different = 0;
            lastData = data;
            lastData->Different = different;
        }
    }
}

void CDuplicateCandidates::SetGroupByDifferentFlag()
{
    if (Count == 0)
        return;

    CFoundFilesData* lastData = NULL;
    DWORD custom = 0;
    if (Count > 0)
    {
        lastData = At(0);
        lastData->Group = custom;
    }
    int i;
    for (i = 1; i < Count; i++)
    {
        CFoundFilesData* data = At(i);
        if (data->Different == lastData->Different)
        {
            data->Group = custom;
        }
        else
        {
            custom++;
            lastData = data;
            lastData->Group = custom;
        }
    }
}

void CDuplicateCandidates::Examine(CGrepData* data, const FindProtectedSessions& protectedSessions,
                                   size_t remainingFileConsents, Uac::ListingSession* preparedSelection)
{
    if (Count == 0)
        return;

    // we received a list of found files matching the criteria

    // extract criteria for duplicate search
    BOOL byName = (data->FindDupFlags & FIND_DUPLICATES_NAME) != 0;
    BOOL bySize = (data->FindDupFlags & FIND_DUPLICATES_SIZE) != 0;
    const bool byContent = FindDuplicateContent(*data);
    Uac::ListingSession localDigestSession;
    auto& digestSession = preparedSelection ? *preparedSelection : localDigestSession;

    // search completed, preparing results (MD5 computation may still follow)
    data->SearchingText->Set(LoadStr(IDS_FIND_DUPS_RESULTS));

    // sort them according to selected criteria
    QuickSort(0, Count - 1, byName, bySize, FALSE);

    // remove items that occur only once
    RemoveSingleFiles(byName, bySize, FALSE);

    CMD5Digest* digest = NULL;
    if (byContent)
    {
        // for files larger than 0 bytes we'll compute MD5
        // allocate memory for MD5 digests at once

        // determine the number of files with size greater than 0 bytes
        DWORD count = 0;
        int i;
        for (i = 0; i < Count; i++)
        {
            CFoundFilesData* file = At(i);
            if (file->Size > CQuadWord(0, 0))
                count++;
        }

        if (count > 0)
        {
            // allocate memory for MD5 digests in one array
            digest = (CMD5Digest*)malloc(count * sizeof(CMD5Digest));
            if (digest == NULL)
            {
                TRACE_E(LOW_MEMORY);
                return;
            }

            // set up the pointers
            CMD5Digest* iterator = digest;
            for (i = 0; i < Count; i++)
            {
                CFoundFilesData* file = At(i);
                if (file->Size > CQuadWord(0, 0))
                {
                    file->Group = (DWORD_PTR)iterator;
                    iterator++;
                }
                else
                    file->Group = 0;
            }
        }

        // Zero-length candidates also need their size and revision verified.
        CQuadWord totalSize(0, 0);
        for (i = 0; i < Count; i++)
            totalSize += At(i)->Size;

        // retrieve the MD5 digest of files
        CQuadWord readSize(0, 0);
        int progress = -1;
        ProtectedFindPredicates predicates;
        predicates.Prepare(data);
        for (i = Count - 1; i >= 0; i--)
        {
            CFoundFilesData* file = At(i);
            const size_t scope = file->ProtectedScope;
            auto* session = scope && scope <= protectedSessions.size() ? protectedSessions[scope - 1] : nullptr;
            // Ordinary traversal can find a file within a separately approved
            // subtree; reuse that scope only if it actually contains the path.
            if (!scope)
            {
                const auto path = file->GetFullNameW();
                for (auto* approved : protectedSessions)
                    if (approved && approved->IsOpen() && approved->Contains(path)) { session = approved; break; }
            }
            if (scope && (!session || !session->IsOpen()))
            {
                // The operation that lost the connection already logged the error.
                Delete(i);
                continue;
            }
            if (!GetMD5Digest(data, file, &progress, &readSize, &totalSize, session, remainingFileConsents, predicates, digestSession, preparedSelection != nullptr))
            {
                if (data->StopSearch)
                {
                    // the user wants to stop searching
                    // trim the unprocessed items
                    int j;
                    for (j = 0; j <= i; j++)
                        Delete(0);
                    break; // show at least the duplicates that have been already found
                }
                // an error occurred during reading the file but the user wants to continue
                // exclude the file from candidates
                Delete(i);
            }
        }

        // search finished, preparing results
        data->SearchingText->Set(LoadStr(IDS_FIND_DUPS_RESULTS));

        // sort the files again
        if (Count > 0)
            QuickSort(0, Count - 1, byName, bySize, TRUE);

        // remove items that occur only once
        RemoveSingleFiles(byName, bySize, TRUE);
    }

    // set the Different bit
    SetDifferentFlag(byName, bySize, byContent);

    if (digest != NULL)
        free(digest);

    // assign numbers starting from 0 to the Group variable
    // files with the same Different bit will share the same value
    SetGroupByDifferentFlag();

    // add them to the listview
    int i;
    for (i = 0; i < Count; i++)
    {
        const int index = data->FoundFilesListView->Add(At(i));
        if (!data->FoundFilesListView->IsGood())
        {
            TRACE_E(LOW_MEMORY);
            data->FoundFilesListView->ResetState();
            // cut off items that were not added
            int j;
            for (j = Count - 1; j >= i; j--)
                Delete(j);
            // detach the already added ones
            DetachMembers();
            return;
        }
        RecordFindWatchdogResult(data->Watchdog, index);
    }
    DetachMembers();
    return;
}

//*********************************************************************************
//
// CSearchForData
//

void CSearchForData::Set(const char* dir, const char* masksGroup, BOOL includeSubDirs)
{
    Dir = dir;
    MasksGroup.SetMasksString(masksGroup);
    IncludeSubDirs = includeSubDirs;
}

//*********************************************************************************
//
// Search engine
//

#define SEARCH_SIZE 10000 // must be greater than the maximum string length

int SearchForward(CGrepData* data, char* txt, int size, int off)
{
    if (size < 0)
        return -1;
    int curOff = off, curSize = min(SEARCH_SIZE, size - curOff);
    int found;
    while (!data->StopSearch)
    {
        if (curSize >= data->SearchData.GetLength())
            found = data->SearchData.SearchForward(txt + curOff, curSize, 0); // find
        else
            break; // not found
        if (found == -1)
        {
            curOff += curSize - data->SearchData.GetLength() + 1;
            curSize = min(SEARCH_SIZE, size - curOff);
        }
        else
            return curOff + found;
    }
    return -1;
}

//
// ****************************************************************************

BOOL TestFileContentAux(BOOL& ok, CQuadWord& fileOffset, const CQuadWord& totalSize,
                        DWORD viewSize, const char* path, char* txt, CGrepData* data)
{
    __try
    {
        if (data->Regular)
        {
            char *beg, *end, *nextBeg, *totalEnd, *endLimit;
            //      BOOL EOL_NULL = TRUE;
            BOOL EOL_CR = data->EOL_CR;
            BOOL EOL_LF = data->EOL_LF;
            BOOL EOL_CRLF = data->EOL_CRLF;
            beg = txt;
            totalEnd = txt + viewSize;

            while (!data->StopSearch && beg < totalEnd)
            {
                end = beg;
                endLimit = beg + GREP_LINE_LEN;
                if (endLimit > totalEnd)
                    endLimit = totalEnd;
                nextBeg = NULL;
                do
                {
                    if (*end > '\r')
                        end++;
                    else
                    {
                        if (*end == '\r')
                        {
                            if (end + 1 < totalEnd && *(end + 1) == '\n' && EOL_CRLF)
                            {
                                nextBeg = end + 2;
                                break;
                            }
                            else
                            {
                                if (EOL_CR &&
                                    (end + 1 < totalEnd ||                              // it was able to test that there is no LF there
                                     !EOL_CRLF ||                                       // LF should not be considered an EOL
                                     fileOffset + CQuadWord(viewSize, 0) >= totalSize)) // it is the end of the file
                                {
                                    nextBeg = end + 1;
                                    break;
                                }
                            }
                        }
                        else
                        {
                            if (*end == '\n' && EOL_LF || *end == 0 /*&& EOL_NULL*/)
                            {
                                nextBeg = end + 1;
                                break;
                            }
                        }
                        end++;
                    }
                } while (end < endLimit);
                if (nextBeg == NULL)
                    nextBeg = end;

                if (end == endLimit && endLimit == totalEnd &&       // the line may continue beyond this view
                    fileOffset + CQuadWord(viewSize, 0) < totalSize) // the end of the file is not in the file view
                {                                                    // the line can continue beyond the boundary of the current view of the file
                    fileOffset += CQuadWord(DWORD(beg - txt), 0);
                    return TRUE; // continue with the next view segment
                }

                // line beg->end
                if (data->RegExp.SetLine(beg, end))
                {
                    int foundLen, start = 0;

                GREP_REGEXP_NEXT:

                    int found = data->RegExp.SearchForward(start, foundLen);
                    if (found != -1)
                    {
                        if (data->WholeWords)
                        {
                            if ((found == 0 || *(beg + found - 1) != '_' && IsNotAlphaNorNum[*(beg + found - 1)]) &&
                                (found + foundLen == (end - beg) ||
                                 *(beg + found + foundLen) != '_' && IsNotAlphaNorNum[*(beg + found + foundLen)]))
                            {
                                ok = TRUE; // found
                                break;
                            }
                            start = found + 1;
                            if (start < end - beg)
                                goto GREP_REGEXP_NEXT;
                        }
                        else
                        {
                            ok = TRUE; // found
                            break;
                        }
                    }
                }
                else
                {
                    FIND_LOG_ITEM log;
                    log.Flags = FLI_ERROR;
                    log.Text = data->RegExp.GetLastErrorText();
                    log.Path = NULL;
                    AddFindLog(data, log.Flags, log.Text, log.Path);
                    return FALSE; // do not search this file further
                }

                beg = nextBeg;
            }
            // line ends exactly at the end of the view segment (may also be the end of the file)
            if (beg >= totalEnd)
                fileOffset += CQuadWord(viewSize, 0); // advance the offset to continue searching
        }
        else
        {
            int off = 0;
            while (1)
            {
                off = SearchForward(data, txt, viewSize, off);
                if (off != -1)
                {
                    if (data->WholeWords)
                    {
                        if ((fileOffset + CQuadWord(off, 0) == CQuadWord(0, 0) ||                                        // beginning of the file
                             off > 0 && txt[off - 1] != '_' && IsNotAlphaNorNum[txt[off - 1]]) &&                        // not at the start of the buffer and no letter or digit before the pattern
                            (fileOffset + CQuadWord(off, 0) + CQuadWord(data->SearchData.GetLength(), 0) >= totalSize || // end of the file
                             (DWORD)(off + data->SearchData.GetLength()) < viewSize &&                                   // not at the end of the buffer
                                 txt[off + data->SearchData.GetLength()] != '_' &&
                                 IsNotAlphaNorNum[txt[off + data->SearchData.GetLength()]])) // no letter or digit after the pattern
                        {
                            ok = TRUE; // found
                            break;
                        }
                        off++;
                    }
                    else
                    {
                        ok = TRUE; // found
                        break;
                    }
                }
                else
                    break; // not found or terminated
            }
            if (!ok && !data->StopSearch) // not found and not interrupted
            {
                if (fileOffset + CQuadWord(viewSize, 0) < totalSize &&
                    CQuadWord(data->SearchData.GetLength() + 1, 0) < CQuadWord(viewSize, 0))
                {
                    fileOffset = fileOffset + CQuadWord(viewSize, 0) - CQuadWord(data->SearchData.GetLength() + 1, 0);
                }
                else
                    fileOffset = totalSize; // the pattern cannot be in the file anymore
            }
        }
        return TRUE; // continue searching (unless we are at the end of the file)
    }
    __except (HandleFileException(GetExceptionInformation(), txt, viewSize))
    {
        // file error
        FIND_LOG_ITEM log;
        log.Flags = FLI_ERROR;
        log.Text = LoadStr(IDS_FILEREADERROR2);
        log.Path = path;
        AddFindLog(data, log.Flags, log.Text, log.Path);
        ok = FALSE;   // not found
        return FALSE; // do not continue searching
    }
}

BOOL TestFileContent(DWORD sizeLow, DWORD sizeHigh, const char* path, CGrepData* data, BOOL isLink,
                     bool* openDenied = nullptr, const wchar_t* pathW = nullptr)
{
    if (openDenied)
        *openDenied = false;
    CQuadWord totalSize(sizeLow, sizeHigh);
    CQuadWord fileOffset(0, 0);
    DWORD viewSize = 0;

    BOOL ok = FALSE;
    if (totalSize > CQuadWord(0, 0) || isLink)
    {
        DWORD err = ERROR_SUCCESS;
        data->SearchingText->Set(path); // set the current file
        HANDLE hFile = pathW
            ? HANDLES_Q(CreateFileW(pathW, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                    OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr))
            : HANDLES_Q(CreateFile(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                   OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
        BOOL getLinkFileSizeErr = FALSE;
        if (hFile != INVALID_HANDLE_VALUE)
        {
            // links have zero file size; size of the target file must be obtained separately
            if (!isLink || SalGetFileSize(hFile, totalSize, err))
            {
                HANDLE mFile = HANDLES(CreateFileMapping(hFile, NULL, PAGE_READONLY,
                                                         0, 0, NULL));
                if (mFile != NULL)
                {
                    CQuadWord allocGran(AllocationGranularity, 0);
                    while (!data->StopSearch && fileOffset < totalSize)
                    {
                        // ensure the offset matches the granularity
                        CQuadWord mapFileOffset(fileOffset);
                        mapFileOffset = (mapFileOffset / allocGran) * allocGran;

                        // calculate the size of the view segment
                        if (CQuadWord(VOF_VIEW_SIZE, 0) <= totalSize - mapFileOffset)
                            viewSize = VOF_VIEW_SIZE;
                        else
                            viewSize = (DWORD)(totalSize - mapFileOffset).Value;

                        // map the file view
                        char* txt = (char*)HANDLES(MapViewOfFile(mFile, FILE_MAP_READ,
                                                                 mapFileOffset.HiDWord, mapFileOffset.LoDWord,
                                                                 viewSize));
                        if (txt != NULL)
                        {
                            // let the file view be examined
                            DWORD diff = (DWORD)(fileOffset - mapFileOffset).Value;
                            BOOL err2 = !TestFileContentAux(ok, fileOffset, totalSize, viewSize - diff,
                                                            path, txt + diff, data);
                            HANDLES(UnmapViewOfFile(txt));
                            if (err2 || ok)
                                break;
                        }
                        else
                            err = GetLastError();
                    }

                    HANDLES(CloseHandle(mFile));
                }
                else
                    err = GetLastError();
            }
            else
                getLinkFileSizeErr = TRUE;
            HANDLES(CloseHandle(hFile));
        }
        else
        {
            err = GetLastError();
            if (openDenied && !isLink && err == ERROR_ACCESS_DENIED)
            {
                *openDenied = true;
                return FALSE;
            }
        }

        if (err != ERROR_SUCCESS || getLinkFileSizeErr)
        {
            const auto errorText = FormatFindError(getLinkFileSizeErr ? IDS_GETLINKTGTFILESIZEERROR : IDS_ERROR_OPENING_FILE2, err);
            FIND_LOG_ITEM log{FLI_ERROR, errorText.c_str(), path};
            AddFindLog(data, log.Flags, log.Text, log.Path);
        }
    }

    return ok;
}

static void RequestFindResultsRefresh(CGrepData* data)
{
    // Let the dialog timer publish batches without filling its input queue.
    InterlockedExchange(&data->RefreshPending, TRUE);
}

BOOL AddFoundItem(const char* path, const char* name, DWORD sizeLow, DWORD sizeHigh,
                  DWORD attr, const FILETIME* lastWrite, BOOL isDir, CGrepData* data,
                  CDuplicateCandidates* duplicateCandidates,
                  const wchar_t* pathW = nullptr, const wchar_t* nameW = nullptr,
                  size_t protectedScope = 0, std::shared_ptr<const Uac::PreparedLeaf> foundView = nullptr,
                  bool protectedOrigin = false, std::shared_ptr<const Uac::MoveFileIdentity> listedIdentity = nullptr)
{
    if (duplicateCandidates != NULL && isDir) // directories are irrelevant to us when searching for duplicates
        return TRUE;

    CFoundFilesData* foundData = new CFoundFilesData;
    if (foundData != NULL)
    {
        const CQuadWord size(sizeLow, sizeHigh);
        const BOOL good = pathW ? foundData->SetW(pathW, nameW, size, attr, lastWrite, isDir)
                               : foundData->Set(path, name, size, attr, lastWrite, isDir);
        if (good)
        {
            // Carry verified provenance with the result so later View and
            // Refine actions do not silently reopen a replacement by pathname.
            foundData->FoundView = std::move(foundView);
            foundData->ProtectedListedIdentity = std::move(listedIdentity);
            foundData->ProtectedOrigin = protectedOrigin;
            if (duplicateCandidates == NULL)
            {
                // duplicateCandidates == NULL, adding the item to data->FoundFilesListView
                const int index = data->FoundFilesListView->Add(foundData);
                if (!data->FoundFilesListView->IsGood())
                {
                    data->FoundFilesListView->ResetState();
                    delete foundData;
                    foundData = NULL;
                }
                else
                {
                    RecordFindWatchdogResult(data->Watchdog, index);
                    RequestFindResultsRefresh(data);
                }
            }
            else
            {
                // duplicateCandidates != NULL, adding the item to duplicateCandidates
                foundData->ProtectedScope = protectedScope;
                duplicateCandidates->Add(foundData);
                if (!duplicateCandidates->IsGood())
                {
                    duplicateCandidates->ResetState();
                    delete foundData;
                    foundData = NULL;
                }
            }
        }
        else
        {
            delete foundData;
            foundData = NULL;
        }
    }
    if (foundData == NULL)
    {
        FIND_LOG_ITEM log;
        log.Flags = FLI_ERROR;
        log.Text = LoadStr(IDS_CANTSHOWRESULTS);
        log.Path = NULL;
        AddFindLog(data, log.Flags, log.Text, log.Path);

        data->StopSearch = TRUE;
        return FALSE;
    }
    return TRUE;
}

namespace
{
bool IncludeRefinedFindResult(int mode, bool match)
{
    return (mode == 1 && match) || (mode == 2 && !match);
}

// Each deferred request retains its own path, criteria and captured identity;
// the queue may later lend it the first request's already-approved session.
class FindProtectedRequest
{
public:
    ~FindProtectedRequest()
    {
        if (launchThread)
        {
            WaitForSingleObject(launchThread, INFINITE);
            HANDLES(CloseHandle(launchThread));
        }
    }

    bool Prepare(CGrepData* search, std::wstring deniedPath, CMaskGroup* masksGroup,
                 BOOL recursive, int searchRootLength, const std::shared_ptr<CFindIgnore>& ignore,
                 size_t scope, const WIN32_FIND_DATAW* file, const std::wstring& searchRoot = {},
                 std::shared_ptr<const Uac::PreparedLeaf> known = {}, bool scopeRecursive = true)
    {
        path = std::move(deniedPath);
        singleFile = file != nullptr;
        // Metadata-only searches must not acquire content access; refined
        // exact-file requests instead retain their earlier viewer identity.
        readContent = singleFile || search->Grep || search->Criteria.HasTags() || FindDuplicateContent(*search);
        verifyCapturedFile = singleFile && !searchRoot.empty();
        if (verifyCapturedFile && !capturedFile.PrepareView(path))
            return false;
        const auto& root = search->ProtectedRoot;
        const std::wstring& consentRoot = searchRoot.empty() ? path : searchRoot;
        const bool prepared = known ? session.PrepareFileFromView(path, *known) :
            singleFile && searchRoot.empty() ? session.PrepareFile(path) :
            root && consentRoot == root->path ? session.PrepareFindRoot(*root, readContent, scopeRecursive) :
            session.PrepareFind(consentRoot, readContent, scopeRecursive);
        if (!prepared)
            return false;

        data = search;
        knownFile = std::move(known);
        masks = masksGroup;
        includeSubDirs = recursive != FALSE;
        rootLength = searchRootLength;
        ignoreSnapshot = ignore;
        scopeId = scope;
        if (file)
        {
            const auto* name = SalPathFindFileNameW(path.c_str());
            if (wcscpy_s(fileEntry.cFileName, name) != 0)
                return false;
            fileEntry.dwFileAttributes = file->dwFileAttributes;
            fileEntry.nFileSizeLow = file->nFileSizeLow;
            fileEntry.nFileSizeHigh = file->nFileSizeHigh;
            fileEntry.ftLastWriteTime = file->ftLastWriteTime;
        }
        return true;
    }

    bool Matches(const std::wstring& deniedPath, const CMaskGroup* masksGroup, bool file) const
    {
        return singleFile == file && masks == masksGroup && path == deniedPath;
    }

    bool MergeRefinedRow(const WIN32_FIND_DATAW& file)
    {
        if (fileEntry.dwFileAttributes != file.dwFileAttributes || fileEntry.nFileSizeLow != file.nFileSizeLow ||
            fileEntry.nFileSizeHigh != file.nFileSizeHigh || CompareFileTime(&fileEntry.ftLastWriteTime, &file.ftLastWriteTime) != 0)
            return false;
        ++rows;
        return true;
    }

    bool Start(Uac::ListingSession* selection = nullptr)
    {
        borrowedSession = selection;
        auto& approved = ActiveSession();
        const bool exactFile = singleFile && !selection && approved.GetRoot() == path;
        const auto& description = selection ? selection->GetSelectionDescription() : approved.GetRoot();
        consent.emplace(FindConsent{data, description, approved, exactFile ? FindConsentScope::File :
                                    readContent ? FindConsentScope::Content : FindConsentScope::Metadata});
        launchThread = HANDLES(CreateThread(NULL, 0, FindConsent::Launch, &*consent, 0, nullptr));
        return launchThread != nullptr;
    }

    Uac::ListingSession* Finish(CDuplicateCandidates* candidates)
    {
        if (!launchThread && (data->StopSearch || !Start()))
        {
            if (!data->StopSearch)
            {
                data->IncompleteReasons |= FindIncompleteProtectedFailure;
                Log(path, ERROR_NOT_ENOUGH_MEMORY);
                if (singleFile && data->Refine == 2)
                    PublishSingleFile(nullptr, false);
            }
            return nullptr;
        }
        if (!data->StopSearch && WaitForSingleObject(launchThread, 0) == WAIT_TIMEOUT)
            data->SearchingText->Set(LoadStr(IDS_UAC_FIND_WAIT));
        WaitForSingleObject(launchThread, INFINITE);
        HANDLES(CloseHandle(launchThread));
        launchThread = nullptr;
        if (data->StopSearch)
            return nullptr;
        if (consent->result != ERROR_SUCCESS)
        {
            data->IncompleteReasons |= FindIncompleteProtectedFailure;
            Log(path, consent->result, singleFile);
            if (singleFile && data->Refine == 2)
                PublishSingleFile(nullptr, false);
            return nullptr;
        }

        return Process(candidates);
    }

    Uac::ListingSession* FinishWithSession(Uac::ListingSession& approved, CDuplicateCandidates* candidates)
    {
        // A shared consent is not a global administrator grant: never process
        // a queued path that is outside the first session's approved scope.
        if (!approved.Contains(path))
        {
            OmitAfterFailure(ERROR_ACCESS_DENIED);
            return nullptr;
        }
        borrowedSession = &approved;
        return Process(candidates);
    }

    Uac::ListingSession& ActiveSession() { return borrowedSession ? *borrowedSession : session; }

    Uac::ListingSession* Process(CDuplicateCandidates* candidates)
    {
        data->SearchingText->Set(LoadStr(IDS_UAC_FIND_SCOPE));
        if (!candidates || !FindDuplicateContent(*data))
            predicates.Prepare(data);
        if (singleFile)
            PublishSingleFile(candidates, true);
        else
        {
            Scan(path, 0, candidates);
        }
        return ActiveSession().IsOpen() && !data->Refine && FindDuplicateContent(*data) ? &ActiveSession() : nullptr;
    }

    DWORD BatchFailure()
    {
        if (data->StopSearch) return ERROR_CANCELLED;
        if (!consent) return ERROR_NOT_ENOUGH_MEMORY;
        if (consent->result != ERROR_SUCCESS) return consent->result;
        return ActiveSession().IsOpen() ? ERROR_SUCCESS : ERROR_BROKEN_PIPE;
    }

    void OmitAfterFailure(DWORD error)
    {
        if (data->StopSearch) return;
        data->IncompleteReasons |= FindIncompleteProtectedFailure;
        Log(path, error, singleFile);
        if (singleFile && data->Refine == 2)
            PublishSingleFile(nullptr, false);
    }

private:
    void Log(const std::wstring& entryPath, DWORD error, bool isFile = false)
    {
        if (error == ERROR_CANCELLED && data->StopSearch)
            return;
        const std::string pathText = SalWideToMultiBytePath(entryPath.c_str(), CP_UTF8);
        const std::string text = error == ERROR_CANCELLED && !isFile ? LoadStr(IDS_FINDLOG_SKIP) : GetErrorText(error);
        const DWORD flags = error == ERROR_CANCELLED ? FLI_INFO : FLI_ERROR;
        FIND_LOG_ITEM log{flags, text.c_str(), pathText.c_str()};
        AddFindLog(data, log.Flags, log.Text, log.Path);
    }

    bool MatchFile(const std::wstring& directory, const WIN32_FIND_DATAW& file, const CQuadWord& listedSize,
                   const Uac::MoveFileIdentity* listedIdentity = nullptr)
    {
        std::wstring filePath = directory;
        SalPathAppendW(filePath, file.cFileName);
        const auto pathText = SalWideToMultiBytePath(filePath.c_str(), CP_UTF8);
        data->SearchingText->Set(pathText.c_str());

        ULONGLONG size = 0;
        FILETIME modified{};
        Uac::ArchiveRevision revision{};
        DWORD error = ActiveSession().OpenContent(filePath, size, modified, revision);
        if (error)
        {
            if (!data->StopSearch)
            {
                data->IncompleteReasons |= FindIncompleteProtectedFailure;
                Log(filePath, error, true);
            }
            return false;
        }

        // Apply all predicates to the opened file only after binding it to the
        // listing or captured identity that produced this result.
        if (size != listedSize.Value || CompareFileTime(&modified, &file.ftLastWriteTime) != 0 ||
            !FindListedIdentityMatches(listedIdentity, revision) ||
            (verifyCapturedFile && !capturedFile.MatchesReadSource(revision)) ||
            (knownFile && !knownFile->MatchesReadSource(revision)))
            error = ERROR_FILE_INVALID;
        const bool match = !error && predicates.Match(data, ActiveSession(), filePath, pathText, listedSize, error);
        const DWORD closeError = ActiveSession().CloseContent();
        if (!data->StopSearch && (error || closeError))
        {
            data->IncompleteReasons |= FindIncompleteProtectedFailure;
            Log(filePath, error ? error : closeError, true);
        }
        return match && !error && !closeError && !data->StopSearch;
    }

    bool IsIgnored(const std::wstring& directory)
    {
        if (!ignoreSnapshot)
            return false;
        const std::string legacyPath = SalWideToMultiBytePath(directory.c_str(), GetACP()) + "\\";
        return ignoreSnapshot->Contains(legacyPath.c_str(), rootLength) != FALSE;
    }

    bool CanContinue(const std::wstring& directory)
    {
        if (data->StopSearch)
            return false;
        if (ActiveSession().IsOpen())
            return true;
        if (!data->StopSearch)
        {
            data->IncompleteReasons |= FindIncompleteProtectedFailure;
            Log(directory, ERROR_NOT_READY);
        }
        return false;
    }

    // Capture the starting directory identity before walking brokered pages;
    // the cursor checks it before enumerating that directory.
    void Scan(const std::wstring& directory, unsigned depth, CDuplicateCandidates* candidates)
    {
        if (data->StopSearch) return;
        if (IsIgnored(directory)) { Log(directory, ERROR_CANCELLED); return; }
        if (!CanContinue(directory)) return;
        Uac::MoveFileIdentity rootIdentity{};
        Uac::FindRootIdentity verified;
        const DWORD identityError = ActiveSession().CaptureFindRoot(directory, verified, data->StopEvent);
        if (identityError)
        {
            if (!data->StopSearch) { data->IncompleteReasons |= FindIncompleteProtectedFailure; Log(directory, identityError); }
            return;
        }
        rootIdentity.serial = verified.serial;
        memcpy(rootIdentity.id, verified.id.Identifier, sizeof(rootIdentity.id));
        try
        {
            ScanPaged(directory, depth, candidates, rootIdentity);
        }
        catch (const std::bad_alloc&)
        {
            if (!data->StopSearch) { data->IncompleteReasons |= FindIncompleteProtectedFailure; Log(directory, ERROR_NOT_ENOUGH_MEMORY); }
        }
    }

    void ScanLegacy(const std::wstring& directory, unsigned depth, CDuplicateCandidates* candidates,
                    const Uac::MoveFileIdentity* expected = nullptr)
    {
        if (data->StopSearch) return;
        if (IsIgnored(directory)) { Log(directory, ERROR_CANCELLED); return; }
        if (!CanContinue(directory)) return;
        if (depth > 32) { data->IncompleteReasons |= FindIncompleteScanDepth; Log(directory, ERROR_BUFFER_OVERFLOW); return; }
        std::vector<WIN32_FIND_DATAW> entries;
        const DWORD error = ActiveSession().List(directory, entries, expected);
        if (data->StopSearch) return;
        if (error) { data->IncompleteReasons |= FindIncompleteProtectedFailure; Log(directory, error); return; }
        for (const auto& file : entries)
        {
            if (!CanContinue(directory)) return;
            AddCandidate(directory, file, candidates);
            if (data->StopSearch) return;
            if (includeSubDirs && (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            {
                std::wstring child = directory;
                SalPathAppendW(child, file.cFileName);
                if (file.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                {
                    if (IsIgnored(child)) Log(child, ERROR_CANCELLED);
                    else { data->IncompleteReasons |= FindIncompleteReparse; Log(child, ERROR_NOT_SUPPORTED); }
                }
                else ScanLegacy(child, depth + 1, candidates);
            }
        }
    }

    void ScanPaged(const std::wstring& directory, unsigned depth, CDuplicateCandidates* candidates,
                   const Uac::MoveFileIdentity& expected)
    {
        if (data->StopSearch) return;
        if (IsIgnored(directory)) { Log(directory, ERROR_CANCELLED); return; }
        if (!CanContinue(directory)) return;
        if (depth > 32) { data->IncompleteReasons |= FindIncompleteScanDepth; Log(directory, ERROR_BUFFER_OVERFLOW); return; }
        Uac::MoveFileIdentity actual{};
        ULONGLONG lease = 0;
        DWORD error = ActiveSession().OpenDirectoryCursor(directory, expected, actual, lease, data->StopEvent);
        if (error)
        {
            if (data->StopSearch) return;
            if (error == ERROR_NOT_SUPPORTED || error == ERROR_INVALID_FUNCTION || error == ERROR_INVALID_PARAMETER)
                ScanLegacy(directory, depth, candidates, directory == ActiveSession().GetRoot() ? nullptr : &expected); // legacy 4096 limit remains
            else { data->IncompleteReasons |= FindIncompleteProtectedFailure; Log(directory, error); }
            return;
        }
        // Pin each paged directory to its listed identity and release the
        // broker cursor on every exit, including cancellation or read errors.
        struct CursorGuard
        {
            Uac::ListingSession& session;
            ULONGLONG& lease;
            ~CursorGuard() { if (lease) session.CloseDirectoryCursor(lease); }
        } guard{ActiveSession(), lease};
        bool done = false;
        bool publishedPage = false;
        while (!done && !data->StopSearch)
        {
            std::vector<Uac::PagedListingEntry> page;
            error = ActiveSession().NextDirectoryPage(lease, page, done, data->StopEvent);
            if (!error && done) lease = 0;
            if (error)
            {
                // Restart through the older listing only before publishing a
                // page; otherwise restarting would duplicate visible results.
                if (!data->StopSearch && !publishedPage &&
                    (error == ERROR_NOT_SUPPORTED || error == ERROR_INVALID_FUNCTION || error == ERROR_INVALID_PARAMETER))
                {
                    ActiveSession().CloseDirectoryCursor(lease);
                    lease = 0;
                    ScanLegacy(directory, depth, candidates, directory == ActiveSession().GetRoot() ? nullptr : &expected);
                    return;
                }
                if (!data->StopSearch) { data->IncompleteReasons |= FindIncompleteProtectedFailure; Log(directory, error); }
                return;
            }
            publishedPage = publishedPage || !page.empty();
            for (const auto& row : page)
            {
                if (!CanContinue(directory)) return;
                const auto& file = row.data;
                Uac::MoveFileIdentity listed{};
                listed.serial = actual.serial;
                memcpy(listed.id, row.id, sizeof(listed.id));
                AddCandidate(directory, file, candidates, &listed);
                if (data->StopSearch) return;
                if (includeSubDirs && (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    std::wstring child = directory;
                    SalPathAppendW(child, file.cFileName);
                    if (file.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                    {
                        if (IsIgnored(child)) Log(child, ERROR_CANCELLED);
                        else { data->IncompleteReasons |= FindIncompleteReparse; Log(child, ERROR_NOT_SUPPORTED); }
                    }
                    else ScanPaged(child, depth + 1, candidates, listed);
                }
            }
        }
    }

    bool MatchesCandidate(const std::wstring& directory, const WIN32_FIND_DATAW& file, CDuplicateCandidates* candidates,
                          const Uac::MoveFileIdentity* listedIdentity = nullptr)
    {
        CQuadWord size(file.nFileSizeLow, file.nFileSizeHigh);
        const bool isDir = (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (!masks->AgreeMasksW(file.cFileName, nullptr) ||
            !data->Criteria.Test(file.dwFileAttributes, &size, &file.ftLastWriteTime))
            return false;
        if (isDir)
            return !data->Criteria.HasTags() && !data->Grep && !candidates;
        if (data->Grep && !size.Value)
            return false;
        // Content-duplicate candidates are grouped by metadata first. Match
        // their predicates later while the same file remains open for hashing.
        if ((candidates && FindDuplicateContent(*data)) || (!data->Grep && !data->Criteria.HasTags()))
            return true;
        return MatchFile(directory, file, size, listedIdentity);
    }

    void PublishCandidate(const std::wstring& directory, const WIN32_FIND_DATAW& file, CDuplicateCandidates* candidates,
                          const Uac::MoveFileIdentity* listedIdentity = nullptr)
    {
        std::shared_ptr<const Uac::MoveFileIdentity> duplicateIdentity;
        if (candidates && FindDuplicateContent(*data) && listedIdentity)
            duplicateIdentity = std::make_shared<Uac::MoveFileIdentity>(*listedIdentity);
        constexpr DWORD excluded = FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT |
                                   FILE_ATTRIBUTE_ENCRYPTED | FILE_ATTRIBUTE_OFFLINE;
        // Save the verified identity before the session closes for F3 and
        // Refine. Snapshot size is checked when F3 reads, not when Refine
        // captures an identity for streaming content.
        std::shared_ptr<const Uac::PreparedLeaf> foundView = singleFile ? knownFile : nullptr;
        if (!foundView && !(file.dwFileAttributes & excluded))
        {
            try
            {
                std::wstring filePath = directory;
                SalPathAppendW(filePath, file.cFileName);
                auto identity = std::make_shared<Uac::PreparedLeaf>();
                const bool prepared = singleFile ?
                    (ActiveSession().PrepareExactFindViewer(filePath, file.dwFileAttributes, *identity) ||
                     !ActiveSession().PrepareViewer(filePath, *identity, file.dwFileAttributes)) :
                    !ActiveSession().PrepareViewer(filePath, *identity, file.dwFileAttributes);
                if (prepared && (!listedIdentity || identity->MatchesFileIdentity(*listedIdentity)))
                    foundView = std::move(identity);
            }
            catch (const std::bad_alloc&)
            {
                // Preserve the search result even when its optional viewer identity cannot be stored.
            }
        }
        AddFoundItem(nullptr, nullptr, file.nFileSizeLow, file.nFileSizeHigh, file.dwFileAttributes,
                     &file.ftLastWriteTime, (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0,
                     data, candidates, directory.c_str(), file.cFileName, scopeId, std::move(foundView), true,
                     std::move(duplicateIdentity));
    }

    void AddCandidate(const std::wstring& directory, const WIN32_FIND_DATAW& file, CDuplicateCandidates* candidates,
                      const Uac::MoveFileIdentity* listedIdentity = nullptr)
    {
        if (MatchesCandidate(directory, file, candidates, listedIdentity))
            PublishCandidate(directory, file, candidates, listedIdentity);
    }

    void PublishSingleFile(CDuplicateCandidates* candidates, bool authorized)
    {
        const auto slash = path.find_last_of(L'\\');
        const auto directory = path.substr(0, slash == 2 ? 3 : slash);
        const bool match = authorized && MatchesCandidate(directory, fileEntry, candidates);
        if (data->Refine ? IncludeRefinedFindResult(data->Refine, match) : match)
            for (size_t i = 0; i < rows && !data->StopSearch; ++i)
                PublishCandidate(directory, fileEntry, candidates);
    }

    Uac::ListingSession session;
    Uac::ListingSession* borrowedSession = nullptr; // queue retains its owning request
    Uac::PreparedLeaf capturedFile;
    std::shared_ptr<const Uac::PreparedLeaf> knownFile;
    ProtectedFindPredicates predicates;
    std::wstring path;
    std::shared_ptr<CFindIgnore> ignoreSnapshot;
    CGrepData* data = nullptr;
    CMaskGroup* masks = nullptr;
    HANDLE launchThread = nullptr;
    std::optional<FindConsent> consent;
    WIN32_FIND_DATAW fileEntry{};
    size_t rows = 1;
    int rootLength = 0;
    size_t scopeId = 0;
    bool includeSubDirs = false;
    bool readContent = false;
    bool singleFile = false;
    bool verifyCapturedFile = false;
};

// Defer protected work while ordinary traversal continues. The first request
// owns the sole approved session until duplicate content checks are finished.
class FindProtectedQueue
{
public:
    // Freeze the user's complete set of search roots before the first denied
    // branch can start consent; ordinary traversal can then continue in parallel.
    void PrepareSearchSelection(CGrepData* search)
    {
        try
        {
            std::vector<std::unique_ptr<Uac::ListingSession>> scopes;
            const bool content = search->Grep || search->Criteria.HasTags() || FindDuplicateContent(*search);
            for (int i = 0; i < search->Data->Count && !search->StopSearch; ++i)
            {
                const auto* item = search->Data->At(i);
                std::wstring root = SalPathRemoveExtendedPrefixW(
                    SalMultiByteToWidePath(item->Dir.c_str(), IsValidPathUtf8Text(item->Dir.c_str()) ? CP_UTF8 : CP_ACP).c_str());
                if (root.size() > 3 && root.back() == L'\\') root.pop_back();
                auto scope = std::make_unique<Uac::ListingSession>();
                const bool ready = !root.empty() && (search->ProtectedRoot && root == search->ProtectedRoot->path ?
                    scope->PrepareFindRoot(*search->ProtectedRoot, content, item->IncludeSubDirs != FALSE) :
                    scope->PrepareFind(root, content, item->IncludeSubDirs != FALSE));
                if (ready) scopes.push_back(std::move(scope));
                else unavailableScopes.push_back(std::move(root));
            }
            if (!search->StopSearch) PrepareSelection(std::move(scopes));
        }
        catch (const std::bad_alloc&) { selection.reset(); }
    }

    // Refine approves only the exact files from its original results, retaining
    // the captured protected identity instead of trusting a later pathname.
    void PrepareRefineSelection(CGrepData* search)
    {
        try
        {
            std::vector<std::unique_ptr<Uac::ListingSession>> scopes;
            const int refineCount = search->FoundFilesListView->GetDataForRefineCount();
            for (int i = 0; i < refineCount && !search->StopSearch; ++i)
            {
                const auto* item = search->FoundFilesListView->GetDataForRefine(i);
                if (item->IsDir || (item->Attr & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
                const auto path = item->GetFullNameW();
                auto scope = std::make_unique<Uac::ListingSession>();
                const bool ready = item->FoundView ? scope->PrepareFileFromView(path, *item->FoundView) :
                    !item->ProtectedOrigin && scope->PrepareFile(path);
                if (ready) scopes.push_back(std::move(scope));
                else unavailableScopes.push_back(path);
            }
            if (!search->StopSearch) PrepareSelection(std::move(scopes));
        }
        catch (const std::bad_alloc&) { selection.reset(); }
    }

    FindQueueResult Add(CGrepData* search, const std::wstring& deniedPath, CMaskGroup* masks,
             BOOL recursive, int rootLength, const std::shared_ptr<CFindIgnore>& ignore,
             const WIN32_FIND_DATAW* file = nullptr, const std::wstring& searchRoot = {}, bool scopeRecursive = true)
    {
        if (search->StopSearch)
            return FindQueueResult::Stopped;
        try
        {
            auto path = SalPathRemoveExtendedPrefixW(deniedPath.c_str());
            return AddPath(search, std::move(path), masks, recursive, rootLength, ignore, file, searchRoot, {}, scopeRecursive);
        }
        catch (const std::bad_alloc&)
        {
            search->IncompleteReasons |= FindIncompleteProtectedFailure;
            return FindQueueResult::OutOfMemory;
        }
    }

    FindQueueResult AddPanelRoot(CGrepData* search, CMaskGroup* masks, BOOL recursive, int rootLength,
                      const std::shared_ptr<CFindIgnore>& ignore)
    {
        try
        {
            return AddPath(search, search->ProtectedRoot->path, masks, recursive, rootLength, ignore, nullptr, search->ProtectedRoot->path, {}, recursive != FALSE);
        }
        catch (const std::bad_alloc&)
        {
            search->IncompleteReasons |= FindIncompleteProtectedFailure;
            return FindQueueResult::OutOfMemory;
        }
    }

    FindQueueResult AddRefined(CGrepData* search, const std::wstring& path, CMaskGroup* masks, const CFoundFilesData& item)
    {
        WIN32_FIND_DATAW file{};
        file.dwFileAttributes = item.Attr;
        file.nFileSizeLow = item.Size.LoDWord;
        file.nFileSizeHigh = item.Size.HiDWord;
        file.ftLastWriteTime = item.LastWrite;
        try
        {
            return AddPath(search, SalPathRemoveExtendedPrefixW(path.c_str()), masks, FALSE, 0, {}, &file, {}, item.FoundView, false);
        }
        catch (const std::bad_alloc&)
        {
            search->IncompleteReasons |= FindIncompleteProtectedFailure;
            return FindQueueResult::OutOfMemory;
        }
    }

    bool HadProtectedRequests() const { return count != 0; }
    Uac::ListingSession* PreparedSelection() const { return selection.get(); }

    const FindProtectedSessions& Finish(CDuplicateCandidates* candidates)
    {
        // Refusal or a lost session applies to the remaining requests; do not
        // restart the broker or turn a partial search into a complete result.
        DWORD batchFailure = ERROR_SUCCESS;
        Uac::ListingSession* approved = nullptr;
        for (size_t i = 0; i < count; ++i)
        {
            if (batchFailure)
            {
                requests[i]->OmitAfterFailure(batchFailure);
                requests[i].reset();
                continue;
            }
            if (i == 0)
            {
                sessions[i] = requests[i]->Finish(candidates);
                batchFailure = requests[i]->BatchFailure();
                if (!batchFailure) approved = &requests[i]->ActiveSession();
                continue; // retain the owning request while other paths and duplicate checks use its pipe
            }
            sessions[i] = requests[i]->FinishWithSession(*approved, candidates);
            if (!approved->IsOpen()) batchFailure = ERROR_BROKEN_PIPE;
            if (!sessions[i])
                requests[i].reset();
        }
        return sessions;
    }

private:
    void PrepareSelection(std::vector<std::unique_ptr<Uac::ListingSession>>&& scopes)
    {
        if (scopes.empty()) return;
        auto prepared = std::make_unique<Uac::ListingSession>();
        if (prepared->PrepareReadSelection(std::move(scopes))) selection = std::move(prepared);
    }

    FindQueueResult AddPath(CGrepData* search, std::wstring path, CMaskGroup* masks, BOOL recursive, int rootLength,
                 const std::shared_ptr<CFindIgnore>& ignore, const WIN32_FIND_DATAW* file, const std::wstring& searchRoot,
                 std::shared_ptr<const Uac::PreparedLeaf> known, bool scopeRecursive)
    {
        if (search->StopSearch)
            return FindQueueResult::Stopped;
        // An unprepared selected root cannot be replaced by a wider ancestor
        // or silently authorized as a separate operation.
        const auto& scopePath = searchRoot.empty() ? path : searchRoot;
        if (!selection || std::find(unavailableScopes.begin(), unavailableScopes.end(), scopePath) != unavailableScopes.end())
        {
            search->IncompleteReasons |= FindIncompleteProtectedFailure;
            return FindQueueResult::Failed;
        }
        // Index exact paths without merging distinct masks or protected
        // identities; each retained entry still receives its own scope index.
        if (!known)
        {
            const auto previous = pathIndex.find(path);
            if (previous != pathIndex.end())
                for (size_t i : previous->second)
                    if (requests[i]->Matches(path, masks, file != nullptr) &&
                        (!search->Refine || (file && requests[i]->MergeRefinedRow(*file))))
                        return FindQueueResult::Added;
        }
        auto request = std::make_unique<FindProtectedRequest>();
        if (!request->Prepare(search, path, masks, recursive, rootLength, ignore,
                              count + 1, file, searchRoot, std::move(known), scopeRecursive))
        {
            if (!search->StopSearch) search->IncompleteReasons |= FindIncompleteProtectedFailure;
            return search->StopSearch ? FindQueueResult::Stopped : FindQueueResult::Failed;
        }
        if (search->StopSearch)
            return FindQueueResult::Stopped;
        // Reserve all owning structures before a launch can start an async UAC prompt.
        auto inserted = pathIndex.try_emplace(path);
        try { inserted.first->second.push_back(count); }
        catch (...) { if (inserted.second) pathIndex.erase(inserted.first); throw; }
        try { requests.push_back(std::move(request)); }
        catch (...) { inserted.first->second.pop_back(); if (inserted.first->second.empty()) pathIndex.erase(inserted.first); throw; }
        try { sessions.push_back(nullptr); }
        catch (...) { requests.pop_back(); inserted.first->second.pop_back(); if (inserted.first->second.empty()) pathIndex.erase(inserted.first); throw; }
        // Let ordinary traversal continue during the first consent.
        bool started = true;
        try { if (count == 0) started = requests.back()->Start(selection.get()); }
        catch (...)
        {
            sessions.pop_back(); requests.pop_back(); inserted.first->second.pop_back();
            if (inserted.first->second.empty()) pathIndex.erase(inserted.first);
            throw;
        }
        if (!started)
        {
            sessions.pop_back(); requests.pop_back(); inserted.first->second.pop_back();
            if (inserted.first->second.empty()) pathIndex.erase(inserted.first);
            if (!search->StopSearch) search->IncompleteReasons |= FindIncompleteProtectedFailure;
            return search->StopSearch ? FindQueueResult::Stopped : FindQueueResult::Failed;
        }
        ++count;
        return FindQueueResult::Added;
    }

    std::unique_ptr<Uac::ListingSession> selection;
    std::vector<std::unique_ptr<FindProtectedRequest>> requests;
    FindProtectedSessions sessions;
    std::vector<std::wstring> unavailableScopes;
    std::map<std::wstring, std::vector<size_t>> pathIndex;
    size_t count = 0;
};
}

// Traverse ordinary directories without consuming one thread stack frame per component.
void SearchDirectory(std::wstring directory, int startPathLen, CMaskGroup* masksGroup, BOOL includeSubDirs,
                     CGrepData* data, CDuplicateCandidates* duplicateCandidates,
                     const std::shared_ptr<CFindIgnore>& ignoreList, FindProtectedQueue& protectedQueue,
                     CFindReadAhead* readAhead = nullptr)
{
    const std::wstring searchRoot = directory;
    struct PendingDirectory
    {
        std::wstring name;
        size_t parentLength;
        CFindReadAhead::CNodePtr node;
    };
    CFindReadAhead::CNodePtr node;
    if (readAhead)
        node = readAhead->Root();
    try
    {
        std::vector<PendingDirectory> pending;
        do
        {
            const auto display = SalWideToMultiBytePath(directory.c_str(), CP_UTF8);
            const auto searchDirectory = [&]()
            {
                if (ignoreList)
                {
                    std::wstring prefix = directory;
                    SalPathAppendW(prefix, L"");
                    const auto legacyPath = SalWideToMultiBytePath(prefix.c_str(), GetACP());
                    if (ignoreList->Contains(legacyPath.c_str(), startPathLen))
                    {
                        AddFindLog(data, FLI_INFO, LoadStr(IDS_FINDLOG_SKIP), display.c_str());
                        return;
                    }
                }
                auto pattern = SalPathAddExtendedPrefixW(directory.c_str());
                SalPathAppendW(pattern, L"*");
                if (pattern.size() >= SAL_MAX_PATH)
                {
                    AddFindLog(data, FLI_ERROR, LoadStr(IDS_TOOLONGNAME), display.c_str());
                    return;
                }

                WIN32_FIND_DATAW file;
                // The listing may be ready already; otherwise list the directory here.
                const auto listing = readAhead ? readAhead->Take(node, [data] { return data->StopSearch ? true : false; }) : nullptr;
                if (data->StopSearch)
                    return;
                const HANDLE raw = listing ? nullptr : HANDLES_Q(FindFirstFileW(pattern.c_str(), &file));
                if (listing ? !listing->Next(file) : raw == INVALID_HANDLE_VALUE)
                {
                    DWORD error = listing ? listing->OpenError : GetLastError();
                    // Preserve ordinary traversal and defer only the denied
                    // subtree for a consent scoped to this search root.
                    if (error == ERROR_ACCESS_DENIED)
                    {
                        const auto queued = protectedQueue.Add(data, directory, masksGroup, includeSubDirs, startPathLen, ignoreList, nullptr, searchRoot, includeSubDirs != FALSE);
                        if (queued == FindQueueResult::Added || queued == FindQueueResult::Stopped)
                            return;
                        if (queued == FindQueueResult::Limit)
                        {
                            ReportFindScopeLimit(data, display.c_str());
                            return;
                        }
                        if (queued == FindQueueResult::OutOfMemory)
                            error = ERROR_NOT_ENOUGH_MEMORY;
                    }
                    if (!data->StopSearch && error != ERROR_FILE_NOT_FOUND && error != ERROR_NO_MORE_FILES)
                    {
                        const auto message = FormatFindError(IDS_DIRERRORFORMAT, error);
                        AddFindLog(data, FLI_ERROR | FLI_IGNORE, message.c_str(), display.c_str());
                    }
                    return;
                }
                const auto close = [](HANDLE handle) { HANDLES(FindClose(handle)); };
                const std::unique_ptr<void, decltype(close)> find(raw, close);
                data->SearchingText->Set(display.c_str());
                const size_t firstChild = pending.size();
                size_t childIndex = 0;
                do
                {
                    if (data->StopSearch)
                        return;
                    const wchar_t* leaf = file.cFileName;
                    if (!*leaf || wcscmp(leaf, L".") == 0 || wcscmp(leaf, L"..") == 0)
                        continue;
                    const bool isDir = (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                    if (isDir && includeSubDirs)
                    {
                        pending.push_back({leaf, directory.size(), readAhead ? readAhead->Child(node, childIndex, leaf) : nullptr});
                        childIndex++;
                    }

                    const CQuadWord size(file.nFileSizeLow, file.nFileSizeHigh);
                    if (!data->Criteria.Test(file.dwFileAttributes, &size, &file.ftLastWriteTime) ||
                        !masksGroup->AgreeMasksW(leaf, nullptr))
                        continue;

                    BOOL match = TRUE;
                    bool openDenied = false;
                    if (data->Criteria.HasTags() || data->Grep)
                    {
                        if (isDir)
                            continue;
                        std::wstring fullPath = directory;
                        SalPathAppendW(fullPath, leaf);
                        const auto ioPath = SalPathAddExtendedPrefixW(fullPath.c_str());
                        const auto fileText = SalWideToMultiBytePath(fullPath.c_str(), CP_UTF8);
                        const bool canQueueFile = !(file.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT |
                                                                            FILE_ATTRIBUTE_ENCRYPTED));
                        if (data->Criteria.HasTags())
                        {
                            if (canQueueFile)
                            {
                                // An unreadable file can appear to have empty keywords in the property store.
                                const HANDLE readable = HANDLES_Q(CreateFileW(ioPath.c_str(), FILE_READ_DATA,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                    FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
                                if (readable != INVALID_HANDLE_VALUE)
                                    HANDLES(CloseHandle(readable));
                                else
                                    openDenied = GetLastError() == ERROR_ACCESS_DENIED;
                            }
                            match = !openDenied && data->Criteria.TestTags(fullPath.c_str());
                        }
                        if (match && data->Grep)
                            match = TestFileContent(file.nFileSizeLow, file.nFileSizeHigh, fileText.c_str(), data,
                                (file.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0,
                                canQueueFile ? &openDenied : nullptr, ioPath.c_str());
                        if (openDenied)
                        {
                            const auto queued = protectedQueue.Add(data, fullPath, masksGroup, FALSE, startPathLen, ignoreList, &file, searchRoot, includeSubDirs != FALSE);
                            if (queued == FindQueueResult::Limit)
                                ReportFindScopeLimit(data, fileText.c_str());
                            else if (queued == FindQueueResult::OutOfMemory && !data->StopSearch)
                                AddFindLog(data, FLI_ERROR, GetErrorText(ERROR_NOT_ENOUGH_MEMORY), fileText.c_str());
                            else if (queued == FindQueueResult::Failed && !data->StopSearch)
                                AddFindLog(data, FLI_ERROR, GetErrorText(ERROR_ACCESS_DENIED), fileText.c_str());
                        }
                    }
                    if (match)
                        AddFoundItem(nullptr, nullptr, file.nFileSizeLow, file.nFileSizeHigh, file.dwFileAttributes,
                                     &file.ftLastWriteTime, isDir, data, duplicateCandidates, directory.c_str(), leaf);
                } while (listing ? listing->Next(file) : FindNextFileW(find.get(), &file) != FALSE);
                const DWORD error = listing ? listing->EndError : GetLastError();
                if (!data->StopSearch && error != ERROR_NO_MORE_FILES)
                {
                    const auto message = FormatFindError(IDS_DIRERRORFORMAT, error);
                    AddFindLog(data, FLI_ERROR, message.c_str(), display.c_str());
                }
                // Process siblings in enumeration order after closing the directory handle.
                std::reverse(pending.begin() + firstChild, pending.end());
            };
            searchDirectory();
            if (pending.empty() || data->StopSearch)
                break;
            // The next directory is a child of this directory or of one of its ancestors.
            const auto& next = pending.back();
            directory.resize(next.parentLength);
            SalPathAppendW(directory, next.name.c_str());
            node = next.node;
            pending.pop_back();
        } while (!data->StopSearch);
    }
    catch (const std::bad_alloc&)
    {
        data->IncompleteReasons |= FindIncompleteProtectedFailure;
        AddFindLog(data, FLI_ERROR, GetErrorText(ERROR_NOT_ENOUGH_MEMORY), "");
    }
}

// How many threads list directories ahead of the search in 'directory'. A disk with moving
// heads gets none, it is fastest with one directory at a time. Many virtual and RAID disks do
// not tell what they are; they get a few threads, except on USB, where it may be a hard disk.
static int GetFindReadAheadThreads(const std::wstring& directory)
{
    COperationStorageUse storage;
    StorageUse_Reset(&storage);
    AddPathToStorageUse(&storage, SalWideToMultiBytePath(directory.c_str(), CP_UTF8).c_str(), SACCESS_READ);
    if (storage.ClaimCount == 0)
        return 0;
    bool fast = true;
    for (int i = 0; i < storage.ClaimCount; i++)
    {
        const CStorageClaim& claim = storage.Claims[i];
        if (claim.Kind == SRES_LOCAL && (claim.Media == SMEDIA_SSD || claim.Media == SMEDIA_NVME))
            continue;
        if (claim.Kind == SRES_LOCAL && (claim.Media == SMEDIA_HDD || claim.Bus == SBUS_USB))
            return 0;
        if (claim.Kind != SRES_LOCAL && claim.Kind != SRES_NETWORK &&
            (directory.size() < 2 || directory[1] != L':' ||
             GetDriveTypeW((directory.substr(0, 2) + L"\\").c_str()) != DRIVE_FIXED))
            return 0;
        fast = false; // network or unknown
    }
    return fast ? std::clamp(static_cast<int>(std::thread::hardware_concurrency()), 2, 8) : 4;
}

void RefineData(CMaskGroup* masksGroup, CGrepData* data)
{
    int refineCount = data->FoundFilesListView->GetDataForRefineCount();
    int oldProgress = -1;
    FindProtectedQueue protectedQueue;
    if (data->Grep || data->Criteria.HasTags())
        protectedQueue.PrepareRefineSelection(data);

    int i;
    for (i = 0; i < refineCount && !data->StopSearch; i++)
    {
        if (!data->Grep)
        {
            // if grepping is disabled, show progress in percent
            int progress = (int)((double)i / (double)refineCount * 100.0);
            if (progress != oldProgress)
            {
                char buf[20];
                sprintf(buf, "%d%%", progress);
                data->SearchingText->Set(buf); // set the current path
                oldProgress = progress;
            }
        }

        CFoundFilesData* refineData = data->FoundFilesListView->GetDataForRefine(i);

        // test the criteria
        BOOL ok = TRUE;

        // attributes, size, date, time
        if (ok && !data->Criteria.Test(refineData->Attr, &refineData->Size, &refineData->LastWrite))
            ok = FALSE;

        // file name (let the extension be resolved if ext==NULL)
        if (ok && !( !refineData->NameW.empty() ? masksGroup->AgreeMasksW(refineData->NameW.c_str(), NULL) : masksGroup->AgreeMasks(refineData->Name, NULL)))
            ok = FALSE;

        // Reuse the saved identity, not a fresh pathname lookup, for protected results.
        if (ok && refineData->ProtectedOrigin && !refineData->IsDir && (data->Criteria.HasTags() || data->Grep))
        {
            if (refineData->FoundView)
            {
                const auto path = refineData->GetFullNameW();
                const auto queued = protectedQueue.AddRefined(data, path, masksGroup, *refineData);
                if (queued == FindQueueResult::Added || queued == FindQueueResult::Stopped)
                    continue;
            }
            ok = FALSE;
            if (!data->StopSearch)
            {
                data->IncompleteReasons |= FindIncompleteProtectedFailure;
                if (!data->StopSearch)
                    AddFindLog(data, FLI_ERROR, LoadStr(IDS_UAC_FIND_REFINE_IDENTITY_UNAVAILABLE), nullptr);
            }
        }

        const bool canRequest = !refineData->IsDir && !(refineData->Attr & FILE_ATTRIBUTE_REPARSE_POINT);
        bool openDenied = false;
        std::wstring fullPath;
        if (ok && (data->Criteria.HasTags() || data->Grep) && !refineData->IsDir)
            fullPath = refineData->GetFullNameW();
        const auto apiPath = fullPath.empty() ? std::wstring{} : SalPathAddExtendedPrefixW(fullPath.c_str());
        if (ok && data->Criteria.HasTags())
        {
            if (refineData->IsDir)
                ok = FALSE;
            else
            {
                if (canRequest)
                {
                    HANDLE readable = HANDLES_Q(CreateFileW(apiPath.c_str(), FILE_READ_DATA,
                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                        FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
                    if (readable != INVALID_HANDLE_VALUE)
                        HANDLES(CloseHandle(readable));
                    else
                        openDenied = GetLastError() == ERROR_ACCESS_DENIED;
                }
                ok = !openDenied && data->Criteria.TestTags(fullPath.c_str());
            }
        }

        // content
        if (ok && data->Grep)
        {
            if (refineData->IsDir)
                ok = FALSE; // a directory cannot be grepped
            else
            {
                const auto display = SalWideToMultiBytePath(fullPath.c_str(), CP_UTF8);
                const BOOL isLink = (refineData->Attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
                ok = TestFileContent(refineData->Size.LoDWord, refineData->Size.HiDWord,
                    display.c_str(), data, isLink, canRequest ? &openDenied : nullptr, apiPath.c_str());
            }
        }

        if (openDenied)
        {
            const auto queued = protectedQueue.AddRefined(data, fullPath, masksGroup, *refineData);
            if (queued == FindQueueResult::Added || queued == FindQueueResult::Stopped)
                continue;
            if (queued == FindQueueResult::Limit)
            {
                const auto display = SalWideToMultiBytePath(fullPath.c_str(), CP_UTF8);
                ReportFindScopeLimit(data, display.c_str());
            }
            else if (!data->StopSearch)
            {
                const auto display = SalWideToMultiBytePath(fullPath.c_str(), CP_UTF8);
                FIND_LOG_ITEM log{FLI_ERROR, GetErrorText(queued == FindQueueResult::OutOfMemory ? ERROR_NOT_ENOUGH_MEMORY : ERROR_ACCESS_DENIED), display.c_str()};
                AddFindLog(data, log.Flags, log.Text, log.Path);
            }
        }
        if (!data->StopSearch && IncludeRefinedFindResult(data->Refine, ok != FALSE))
        {
            const bool wide = !refineData->PathW.empty() && !refineData->NameW.empty();
            AddFoundItem(refineData->Path, refineData->Name,
                         refineData->Size.LoDWord, refineData->Size.HiDWord,
                         refineData->Attr, &refineData->LastWrite, refineData->IsDir, data, nullptr,
                         wide ? refineData->PathW.c_str() : nullptr, wide ? refineData->NameW.c_str() : nullptr,
                         0, refineData->FoundView, refineData->ProtectedOrigin, refineData->ProtectedListedIdentity);
        }
    }
    RequestFindResultsRefresh(data);
    protectedQueue.Finish(nullptr);
}

unsigned GrepThreadFBody(void* ptr)
{
    CALL_STACK_MESSAGE1("GrepThreadFBody()");

    SetThreadNameInVCAndTrace("Grep");
    TRACE_I("Begin");
    //  Sleep(200);  // give the dialog a moment to redraw...
    CGrepData* data = (CGrepData*)ptr;
    HRESULT tagsCOM = data->Criteria.HasTags() ? CoInitializeEx(NULL, COINIT_MULTITHREADED) : S_FALSE;
    data->Criteria.PrepareForTest();
    if (data->Refine != 0)
    {
        if (data->Data->Count > 0)
        {
            CMaskGroup* mg = &data->Data->At(0)->MasksGroup;
            int errorPos;
            if (mg->PrepareMasks(errorPos))
            {
                RefineData(mg, data);
            }
            else
            {
                TRACE_E("PrepareMasks failed errorPos=" << errorPos);
                data->StopSearch = TRUE;
            }
        }
    }
    else
    {
        FindProtectedQueue protectedQueue;
        protectedQueue.PrepareSearchSelection(data);
        // if we search for duplicates, data are primarily placed into this array
        // after scanning all directories, the array is sorted (by name or by size)
        // if content is checked, MD5 is calculated for ambiguous cases
        // afterwards the data are passed to FoundFilesListView
        CDuplicateCandidates* duplicateCandidates = NULL;
        if (data->FindDuplicates)
        {
            duplicateCandidates = new CDuplicateCandidates;
            if (duplicateCandidates == NULL)
            {
                TRACE_E(LOW_MEMORY); // the algorithm will run even without the stack
                data->StopSearch = TRUE;
            }
        }

        if (!data->StopSearch)
        {
            int i;
            for (i = 0; i < data->Data->Count; i++)
            {
                auto* search = data->Data->At(i);
                const auto& directory = search->Dir;
                const auto& protectedRoot = data->ProtectedRoot;
                std::wstring wideDirectory = SalPathRemoveExtendedPrefixW(
                    SalMultiByteToWidePath(directory.c_str(), IsValidPathUtf8Text(directory.c_str()) ? CP_UTF8 : CP_ACP).c_str());
                if (wideDirectory.size() > 3 && wideDirectory.back() == L'\\')
                    wideDirectory.pop_back();
                const bool findInPanelRoot = protectedRoot && wideDirectory == protectedRoot->path;
                const auto legacyRoot = SalWideToMultiBytePath(wideDirectory.c_str(), GetACP());
                const int len = static_cast<int>(legacyRoot.size()) +
                                (!legacyRoot.empty() && legacyRoot.back() == '\\' ? 0 : 1);
                CMaskGroup* mg = &search->MasksGroup;
                int errorPos;
                if (!mg->PrepareMasks(errorPos))
                {
                    TRACE_E("PrepareMasks failed errorPos=" << errorPos);
                    data->StopSearch = TRUE;
                    break;
                }

                BOOL includeSubDirs = search->IncludeSubDirs;
                // create a local copy of the ignore list since it has to be processed anyway
                // and as a bonus the user can edit the ignore list while searching
                std::shared_ptr<CFindIgnore> ignoreList;
                try
                {
                    ignoreList = std::make_shared<CFindIgnore>();
                    if (!ignoreList->Prepare(&FindIgnore))
                        ignoreList.reset();
                }
                catch (const std::bad_alloc&)
                {
                    ignoreList.reset();
                    TRACE_E(LOW_MEMORY); // the algorithm will run even without the ignore list
                }

                // A protected panel supplied a captured root identity; start
                // through that root rather than losing it in path traversal.
                if (findInPanelRoot)
                {
                    const auto queued = protectedQueue.AddPanelRoot(data, mg, includeSubDirs, len, ignoreList);
                    if (queued == FindQueueResult::Limit)
                        ReportFindScopeLimit(data, directory.c_str());
                    else if ((queued == FindQueueResult::Failed || queued == FindQueueResult::OutOfMemory) && !data->StopSearch)
                    {
                        const auto errorText = FormatFindError(IDS_DIRERRORFORMAT, queued == FindQueueResult::OutOfMemory ? ERROR_NOT_ENOUGH_MEMORY : ERROR_NOT_READY);
                        AddFindLog(data, FLI_ERROR, errorText.c_str(), directory.c_str());
                    }
                }
                else if (!wideDirectory.empty())
                {
                    std::unique_ptr<CFindReadAhead> readAhead;
                    try
                    {
                        const int threads = includeSubDirs ? GetFindReadAheadThreads(wideDirectory) : 0;
                        if (threads > 0)
                            readAhead = std::make_unique<CFindReadAhead>(
                                wideDirectory, threads,
                                [ignoreList, len](const std::wstring& path)
                                {
                                    if (!ignoreList)
                                        return false;
                                    std::wstring prefix = path;
                                    SalPathAppendW(prefix, L"");
                                    return ignoreList->Contains(SalWideToMultiBytePath(prefix.c_str(), GetACP()).c_str(), len) != FALSE;
                                });
                    }
                    catch (const std::bad_alloc&)
                    {
                        readAhead.reset(); // search without it
                    }
                    SearchDirectory(std::move(wideDirectory), len, mg, includeSubDirs, data,
                                    duplicateCandidates, ignoreList, protectedQueue, readAhead.get());
                }

                if (data->StopSearch)
                    break;
            }
        }
        RequestFindResultsRefresh(data); // publish ordinary results before waiting for consent
        const auto& protectedSessions = protectedQueue.Finish(duplicateCandidates);
        if (duplicateCandidates != NULL)
        {
            if (!data->StopSearch)
                duplicateCandidates->Examine(data, protectedSessions,
                    protectedQueue.HadProtectedRequests() || !protectedQueue.PreparedSelection() ? 0 : 1,
                    protectedQueue.PreparedSelection());
            delete duplicateCandidates;
        }
    }

    data->SearchStopped = data->StopSearch;
    RequestFindResultsRefresh(data); // update the listview
    if (data->Criteria.HasTags() && SUCCEEDED(tagsCOM))
        CoUninitialize();
    TRACE_I("End");
    if (data->Watchdog != NULL)
        data->Watchdog->WorkerFinished.store(true, std::memory_order_release);
    return 0;
}

unsigned GrepThreadFEH(void* param)
{
#ifndef CALLSTK_DISABLE
    __try
    {
#endif // CALLSTK_DISABLE
        return GrepThreadFBody(param);
#ifndef CALLSTK_DISABLE
    }
    __except (CCallStack::HandleException(GetExceptionInformation()))
    {
        TRACE_I("Thread Grep: calling ExitProcess(1).");
        //    ExitProcess(1);
        TerminateProcess(GetCurrentProcess(), 1); // harder exit (this call still performs some operations)
        return 1;
    }
#endif // CALLSTK_DISABLE
}

DWORD WINAPI GrepThreadF(void* param)
{
#ifndef CALLSTK_DISABLE
    CCallStack stack;
#endif // CALLSTK_DISABLE
    return GrepThreadFEH(param);
}

//*********************************************************************************
//
// CSearchingString
//

CSearchingString::CSearchingString()
{
    HANDLES(InitializeCriticalSection(&Section));
    Buffer[0] = 0;
    BaseLen = 0;
    Dirty = FALSE;
}

CSearchingString::~CSearchingString()
{
    HANDLES(DeleteCriticalSection(&Section));
}

void CSearchingString::SetBase(const char* buf)
{
    HANDLES(EnterCriticalSection(&Section));
    lstrcpyn(Buffer, buf, MAX_PATH + 50);
    BaseLen = (int)strlen(Buffer);
    HANDLES(LeaveCriticalSection(&Section));
}

void CSearchingString::Set(const char* buf)
{
    HANDLES(EnterCriticalSection(&Section));
    lstrcpyn(Buffer + BaseLen, buf, MAX_PATH + 50 - BaseLen);
    Dirty = TRUE;
    HANDLES(LeaveCriticalSection(&Section));
}

void CSearchingString::Get(char* buf, int bufSize)
{
    HANDLES(EnterCriticalSection(&Section));
    lstrcpyn(buf, Buffer, bufSize);
    HANDLES(LeaveCriticalSection(&Section));
}

void CSearchingString::SetDirty(BOOL dirty)
{
    HANDLES(EnterCriticalSection(&Section));
    Dirty = dirty;
    HANDLES(LeaveCriticalSection(&Section));
}

BOOL CSearchingString::GetDirty()
{
    BOOL r;
    HANDLES(EnterCriticalSection(&Section));
    r = Dirty;
    HANDLES(LeaveCriticalSection(&Section));
    return r;
}

//*********************************************************************************
//
// Find Dialog Thread functions
//

struct CTFDData
{
    CFindDialog* FindDialog;
    BOOL Success;
    HWND DialogWindow;
};

unsigned ThreadFindDialogMessageLoopBody(void* parameter)
{
    CALL_STACK_MESSAGE1("ThreadFindDialogMessageLoopBody()");
    BOOL ok;

    { // this block ensures destructors are called properly before calling _end_thread() (see below)
        SetThreadNameInVCAndTrace("FindDialog");
        const HRESULT automationCom = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
        TRACE_I("Begin");
        CTFDData* data = (CTFDData*)parameter;
        CFindDialog* findDialog = data->FindDialog;
        findDialog->SetZeroOnDestroy(&findDialog); // on WM_DESTROY the pointer is zeroed
                                                   // protection against accessing an invalid pointer
                                                   // from the message loop after the window is destroyed

        data->Success = TRUE;

        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

        if (findDialog->Create() != NULL)
        {
            data->DialogWindow = findDialog->HWindow;
            SetForegroundWindow(findDialog->HWindow);
            UpdateWindow(findDialog->HWindow);
        }
        else
            data->Success = FALSE;

        ok = data->Success;
        data = NULL;                  // no longer valid afterwards
        SetEvent(FindDialogContinue); // let the main thread continue

        if (ok) // if the window was created, run the message loop
        {
            CALL_STACK_MESSAGE1("ThreadFindDialogMessageLoopBody::message_loop");

            MSG msg;
            HWND findDialogHWindow = findDialog->HWindow; // because of WM_QUIT, when the window will no longer be allocated
            BOOL haveMSG = FALSE;                         // FALSE means GetMessage() should be called in the loop condition
            while (haveMSG || GetMessage(&msg, NULL, 0, 0))
            {
                haveMSG = FALSE;
                if ((msg.message == WM_SYSKEYDOWN || msg.message == WM_KEYDOWN) &&
                    msg.wParam != VK_MENU && msg.wParam != VK_CONTROL && msg.wParam != VK_SHIFT)
                    SetCurrentToolTip(NULL, 0); // turn off the tooltip
                // ensure messages reach our menu (avoids the need for a keyboard hook)
                if (findDialog == NULL || !findDialog->IsMenuBarMessage(&msg))
                {
                    if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE && findDialog != NULL)
                        findDialog->SetProcessingEscape(TRUE);
                    if (findDialog == NULL ||
                        (!TranslateAccelerator(findDialogHWindow, FindDialogAccelTable, &msg)) &&
                            (!findDialog->ManageHiddenShortcuts(&msg)) &&
                            (!IsDialogMessage(findDialogHWindow, &msg)))
                    {
                        TranslateMessage(&msg); // prevent generating WM_CHAR -> would cause a beep on Cancel
                        DispatchMessage(&msg);
                    }
                    if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE && findDialog != NULL)
                        findDialog->SetProcessingEscape(FALSE);
                }

                if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
                {
                    if (msg.message == WM_QUIT)
                        break;      // equivalent to the situation when GetMessage() is returning FALSE
                    haveMSG = TRUE; // a message is pending; process it without calling GetMessage()
                }
                else // if there is no message in the queue, perform Idle processing
                {
                    if (findDialog != NULL)
                        findDialog->OnEnterIdle();
                }
            }
        }

        if (SUCCEEDED(automationCom))
            CoUninitialize();
        TRACE_I("End");
    }

#ifndef CALLSTK_DISABLE
    CCallStack::ReleaseBeforeExitThread(); // before exiting the thread, we must release call-stack data (still in protected section - generating our bug report)
#endif                                     // CALLSTK_DISABLE
    _endthreadex(ok ? 0 : 1);
    return ok ? 0 : 1; // dead code to keep the compiler happy
}

unsigned ThreadFindDialogMessageLoopEH(void* param)
{
#ifndef CALLSTK_DISABLE
    __try
    {
#endif // CALLSTK_DISABLE
        return ThreadFindDialogMessageLoopBody(param);
#ifndef CALLSTK_DISABLE
    }
    __except (CCallStack::HandleException(GetExceptionInformation()))
    {
        TRACE_I("Thread FindDialogMessageLoop: calling ExitProcess(1).");
        //    ExitProcess(1);
        TerminateProcess(GetCurrentProcess(), 1); // harder exit (this call still performs some operations)
        return 1;
    }
#endif // CALLSTK_DISABLE
}

DWORD WINAPI ThreadFindDialogMessageLoop(void* param)
{
    CCallStack stack;
    return ThreadFindDialogMessageLoopEH(param);
}

BOOL OpenFindDialog(HWND hCenterAgainst, const char* initPath,
                    std::shared_ptr<const Uac::FindRootIdentity> protectedRoot)
{
    CALL_STACK_MESSAGE3("OpenFindDialog(0x%p, %s)", hCenterAgainst, initPath);

    HCURSOR hOldCur = SetCursor(LoadCursor(NULL, IDC_WAIT));

    CFindDialog* findDlg = nullptr;
    try
    {
        findDlg = new CFindDialog(hCenterAgainst, initPath, std::move(protectedRoot));
    }
    catch (const std::bad_alloc&)
    {
        TRACE_E(LOW_MEMORY);
        SetCursor(hOldCur);
        return FALSE;
    }
    if (findDlg->IsGood())
    {
        std::shared_ptr<CFindWatchdog> watchdog;
        try
        {
            watchdog = std::make_shared<CFindWatchdog>();
        }
        catch (const std::bad_alloc&)
        {
            TRACE_E(LOW_MEMORY);
        }
        findDlg->SetWatchdog(watchdog);

        CTFDData data = {};
        data.FindDialog = findDlg;

        DWORD ThreadID;
        HANDLE loop = HANDLES(CreateThread(NULL, 0, ThreadFindDialogMessageLoop, &data, 0, &ThreadID));
        if (loop == NULL)
        {
            TRACE_E("Unable to start ThreadFindDialogMessageLoop thread.");
            goto ERROR_TFD_CREATE;
        }

        WaitForSingleObject(FindDialogContinue, INFINITE); // wait until the thread starts
        if (!data.Success)
        {
            HANDLES(CloseHandle(loop));
            goto ERROR_TFD_CREATE;
        }
        AddAuxThread(loop); // add the thread among existing viewers (killed on exit)
        TrackFindWatchdog(hCenterAgainst, data.DialogWindow, watchdog);
        SetCursor(hOldCur);
        return TRUE;
    }
    else
    {
        TRACE_E(LOW_MEMORY);

    ERROR_TFD_CREATE:

        delete findDlg;

        SetCursor(hOldCur);
        return FALSE;
    }
    SetCursor(hOldCur);
    return TRUE;
}
