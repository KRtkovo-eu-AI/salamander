// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | 2026-12-13 | Keep group workspace inheritance through tab creation and reopening. | End the inherited workspace on a membership change while preserving explicitly set workspaces. | https://github.com/KRtkovo-eu-AI/salamander/issues/999 | GPT-6 (Codex) |
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Show every valid newsletter annotation in Help. | Each entry keeps its own title, link and validity, in the published order. | | Grok 4.7 |
// | 2026-12-10 | Add a Help item for a valid newsletter annotation. | The title and link come from the update notifier, which owns the download. | | Grok 4.7 |
// | 2026-12-09 | Mark generated names while scanning Manage Configurations. | Sync name was hidden for Open Samandarin 0.16 (x64) because that scan left the flag unset. | | Grok 4.7 |
// | 2026-12-08 | Normalize imported-configuration version labels. | Display Samandarin versions in their canonical form without changing historic releases. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-08 | Target Manage Configurations imports at the selected profile. | Keep profile saves and restart selection aligned without rewriting global storage. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-07 | Route the left group-icon button to its member menu. | Match the new group-chip menu affordance. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-07 | Keep group metadata while members are detached. | Preserve group appearance and keep destination menus tied to docked tabs. | | GPT-6 (Codex) |
// | 2026-12-07 | Confirm closing a tab group and support its middle-click shortcut. | Avoid accidental bulk tab closure and match the normal tab-button gesture. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Integrate project workspaces and tab locks with groups. | Preserve individual workspaces and group membership and make group moves respect locked members. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Preserve mixed strip order and move whole tab groups. | Distinguish joining a group from placing a tab next to it. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Receive profile-scoped activation requests. | Route panel arguments only to the matching named-profile window. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |
// | 2026-12-05 | Keep tabs stacked behind one live group button with editable member rows. | Show the recent member in the strip and reuse normal per-tab actions from the arrow menu. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Activate the recent group member from its chip. | Keep group members collapsed in the strip when the chip is clicked. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Run group-menu drag handling through CMainWindow members. | Resolve private tab-window access errors without exposing internals. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Add group-menu tab dragging and projected drop handling. | Keep model indices, group membership, and visible insertion positions aligned. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Reflow panel windows after tab-bar height changes. | Keep tabs, tree headers and panels aligned with the configured height. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Replace the primary-tab flag glyph with the Salamander hand icon. | Use the existing artwork in both appearance schemes. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Add stackable tabs (tab groups) with collapsible chips. | Group related panel tabs and coexist with project-workspace tabs. | | openai/gpt-6-luna-pro |
// | 2026-12-02 | Move the Backspace menu shortcut and add Extensions. | Go To follows the Keyboard setting, and Extensions mirrors the Salamatrix Change Drive menu. | | Grok 4.7 |
// | 2026-12-02 | Show operation recovery after the main window. | The prompt no longer opens while startup is still hidden. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Offer recovery for an interrupted file operation. | The main window shows pending, verified, and failed items once. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Refresh drives when WSL distributions change and route tree file commands. | Install or removal updates the bars, and a focused tree uses the selected path. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-11-28 | Show a distinct briefcase badge for restricted project workspaces. | Separate workspace state from generic tab locking. | https://github.com/KRtkovo-eu-AI/salamander/issues/853 | openai/gpt-6-luna-pro |
// | 2026-11-28 | Add project-workspace tab actions and preserve their state through tab lifecycle operations. | Expose fixed-root navigation while keeping project settings independent from tab locking. | https://github.com/KRtkovo-eu-AI/salamander/issues/853 | openai/gpt-6-luna-pro |
// | 2026-11-08 | Route explicit Refresh to protected archives. | Leave background refresh noninteractive. | | GPT-6.1 Sol (Codex) |
// | 2026-12-02 | Name shared UAC operations by their current role. | Avoid historical pilot terminology without changing behavior. | | GPT-6 |
// | 2026-11-29 | Dispatch FS viewer enumeration on the main thread. | Enable viewer navigation from plug-in file systems. | | gpt-6.2-sol |
// | 2026-11-27 | Use the named Internal Viewer configuration entry point. | Avoid coupling viewer navigation to a reassigned numeric page mode. | https://github.com/KRtkovo-eu-AI/salamander/issues/861 | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-26 | Activate the live source of a working directory history entry. | Select the correct tab even across panels and detached windows. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Resolve the history source's current custom color. | Keep colored icons in sync with the source tab. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Resolve and preserve history origins by tab GUID. | Capture the title before a tab closes and restore identity on undo. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Reuse undecorated live tab names in working directory history. | Keep tab state indicators separate from source labels. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-25 | Dispatch protected copy tests and generated-report opens together. | The main window keeps both the laboratory F5 gate and UnISO report navigation. | https://github.com/KRtkovo-eu-AI/salamander/pull/843 | Grok 4.7 |
// | 2026-11-20 | Reopen the exact enumerated source image on the plug-in UI thread. | Preserve UnISO report navigation from its source list. | | gpt-6.2-sol |
// | 2026-11-20 | Admit bundled PictView in Branch View. | Preserve panel image identity and existing viewer restrictions. |  | gpt-6.2-sol |
// | 2026-11-15 | Explain administrator shell foreground ownership. | Keep cancellation separate from successful shell activation. | #731 | GPT-6 |
// | 2026-11-15 | Explain explicit protected ZIP refresh. | Avoid starting an interactive read from background refresh. | #731 | GPT-6 |
// | 2026-11-12 | Handle thin F5 focus handoff on the main UI thread. | Complete foreground activation before progress closes. | #731 | GPT-6 |
// | 2026-11-12 | Gate laboratory copy dispatch by explicit mode and scope. | Exercise native F5 in isolated sync and async peer tests. | #731 | GPT-6 |
// | 2026-11-12 | Reject repeated test-only copy dispatch. | Prevent reentrant or duplicate test requests from invoking F5 twice. | #731 | GPT-6 |
// | 2026-11-12 | Gate test-only Retry copy on current panel selection. | Verify the exact fixture in the UI thread immediately before the native copy command. | #731 | GPT-6 |
// | 2026-11-11 | Route Branch Stop through its explicit user action. | Keep initial results while preserving refresh cancellation semantics. | #731 | GPT-6.1 Terra |
// | 2026-11-10 | Return to the invoking window when admin shell consent is cancelled. | Keep a successful visible shell in the foreground. | #731 | GPT-6.1 Sol |
// | 2026-11-14 | Show a flag on the primary panel tab. | Distinguish the primary tab from tabs locked by the user. | | openai/gpt-6-luna-pro |
// | 2026-11-10 | Enable clipboard copy from plugin file systems. | The staged-file clipboard path supports plugin FS sources with copy-from-FS service. | https://github.com/KRtkovo-eu-AI/salamander/issues/741 | GPT-6 |
// | 2026-11-08 | Remove the standalone ZIP recovery command route. | Limit UAC to existing ZIP commands. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Dispatch explicit ZIP recovery from a disk panel. | Use the normal guarded command route for attached and detached panels. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Pump main-window messages while Find closes. | Let Find defer destruction until its workers release their data. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Check Find responsiveness on the main window timer. | Use the independent main message loop during a Find stall. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
// | 2026-11-07 | Allow Ctrl+H in Branch View. | Send the hidden and system file toggle through its existing panel refresh. | | GPT-6 (Codex) |
// | 2026-11-05 | Survive faulty shell extension SEH in main-window menus. | New/Change-Drive HandleMenuMsg and InvokeCommand must not terminate. | https://github.com/KRtkovo-eu-AI/salamander/issues/773 | Composer |
// | 2026-11-04 | Re-ensure the active tab is visible after rebuild/show. | Startup overflow scroll must run again after the tab strip gets its final width. | | Composer |
// | 2026-11-04 | Open panel-toolbar Hot Paths in that panel. | The button sits beside Change Drive, so it must change the panel that owns the toolbar. | https://github.com/KRtkovo-eu-AI/salamander/issues/777 | Grok 4.7 |
// | 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |

#include "precomp.h"
#ifdef SAM_UAC_THIN_COPY_TEST
#include "uac_thin_foreground.h"
#endif
#include "common/widepath.h"
#include "common/winlibdpi.h"
#include "branch_view.h"

void ReleaseDPIAwareWindowIcons(HWND hWindow);

void ReleaseDPIAwareWindowIcons(HWND hWindow);

#include <memory>
#include <algorithm>
#include <new>
#include <string>
#include <utility>
#include <cwctype>
#include <commdlg.h>

#include <shlwapi.h>
#undef PathIsPrefix // otherwise conflicts with CSalamanderGeneral::PathIsPrefix

#include "htmlhelp.h"
#include "stswnd.h"
#include "editwnd.h"
#include "usermenu.h"
#include "execute.h"
#include "plugins.h"
#include "fileswnd.h"
#include "toolbar.h"
#include "mainwnd.h"
#include "configstorage.h"
#include "tabwnd.h"
#include "cfgdlg.h"
#include "dialogs.h"
#include "snooper.h"
#include "shellib.h"
#include "menu.h"
#include "pack.h"
#include "filesbox.h"
#include "drivelst.h"
#include "wslnav.h"
#include "pathops.h"
#include "opjournal.h"
#include "drivefreespace.h"
#include "cache.h"
#include "gui.h"
#include <uxtheme.h>

#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif

#ifndef WM_WTSSESSION_CHANGE
#define WM_WTSSESSION_CHANGE 0x02B1
#endif
#ifndef NOTIFY_FOR_THIS_SESSION
#define NOTIFY_FOR_THIS_SESSION 0
#endif
#ifndef WTS_REMOTE_CONNECT
#define WTS_REMOTE_CONNECT 0x3
#endif
#ifndef WTS_SESSION_LOGON
#define WTS_SESSION_LOGON 0x5
#endif
#ifndef WTS_SESSION_UNLOCK
#define WTS_SESSION_UNLOCK 0x8
#endif

#include "zip.h"
#include "tasklist.h"
#include "jumplist.h"
#include "darkmode.h"
extern "C"
{
#include "shexreg.h"
}
#include "salshlib.h"
#include "worker.h"
#include "find.h"
#include "viewer.h"

// critical shutdown: the maximum time we can spend in WM_QUERYENDSESSION (after that,
// KILL comes from Windows). It is 5s (5s with an open message box, 10s without pumping
// messages). I left a 500ms reserve. Tested on Vista, Win7, Win8, Win10.
#define QUERYENDSESSION_TIMEOUT 4500

// variables used when saving configuration during shutdown, log-off or restart
// we must pump messages so the system does not kill us as "not responding"
CWaitWindow* GlobalSaveWaitWindow = NULL; // if a global wait window for Save exists, it's here (otherwise NULL)
int GlobalSaveWaitWindowProgress = 0;     // current progress value of the global wait window for Save

class CShutdownProgressService : public CSalamanderShutdownProgressAbstract
{
private:
    CWaitWindow* Window;
    DWORD LastVisualUpdate;
    int LastPhase;

    static int PhaseText(CSalamanderShutdownProgressPhase phase)
    {
        switch (phase)
        {
        case ssdpUnloadingPlugins:
            return IDS_SHUTDOWN_UNLOADINGPLUGIN;
        case ssdpNotifyingExtensions:
            return IDS_SHUTDOWN_NOTIFYINGEXTENSIONS;
        case ssdpUnregisteringToolbarButtons:
            return IDS_SHUTDOWN_UNREGISTERINGTOOLBARS;
        case ssdpUnregisteringExtensions:
            return IDS_SHUTDOWN_UNREGISTERINGEXTENSIONS;
        case ssdpStoppingExtensionRuntimes:
            return IDS_SHUTDOWN_STOPPINGRUNTIMES;
        case ssdpClosingExtensionWindows:
            return IDS_SHUTDOWN_CLOSINGEXTENSIONWINDOWS;
        case ssdpStoppingExtensionServices:
            return IDS_SHUTDOWN_STOPPINGSERVICES;
        case ssdpClosingPanels:
            return IDS_CLOSINGPANELS;
        case ssdpSavingConfiguration:
            return ConfigurationStorage.GetStorageType() == cstRegFile
                       ? IDS_SAVINGCONFIGURATION_FILE_STORAGE
                       : IDS_SAVINGCONFIGURATION;
        case ssdpFinishingShutdown:
            return IDS_FINISHINGSHUTDOWN;
        }
        return IDS_CLOSINGEXTENSIONS;
    }

    static void DetailToAnsi(const char* detail, char* buffer, int capacity)
    {
        if (capacity <= 0)
            return;
        buffer[0] = 0;
        if (detail == NULL || detail[0] == 0)
            return;

        int wideLength = MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, detail, -1, NULL, 0);
        if (wideLength > 0)
        {
            std::vector<wchar_t> wide(wideLength);
            if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, detail, -1,
                                    &wide[0], wideLength) != 0 &&
                WideCharToMultiByte(CP_ACP, 0, &wide[0], -1, buffer, capacity,
                                    NULL, NULL) != 0)
                return;
        }
        lstrcpyn(buffer, detail, capacity);
    }

public:
    CShutdownProgressService(CWaitWindow* window)
        : Window(window), LastVisualUpdate(0), LastPhase(-1)
    {
    }

    virtual void WINAPI ReportShutdownProgress(
        CSalamanderShutdownProgressPhase phase, const char* detail,
        int current, int total)
    {
        char detailAnsi[700];
        char text[1000];
        DetailToAnsi(detail, detailAnsi, _countof(detailAnsi));
        if (detailAnsi[0] != 0)
            _snprintf_s(text, _TRUNCATE, "%s\n%s",
                        LoadStr(PhaseText(phase)), detailAnsi);
        else
            _snprintf_s(text, _TRUNCATE, "%s\n",
                        LoadStr(PhaseText(phase)));
        // Extension shutdown can emit many fine-grained reports. The wait
        // window paints synchronously, so throttle detail-only updates while
        // preserving every phase transition and completion immediately.
        DWORD now = GetTickCount();
        BOOL force = LastPhase != (int)phase ||
                     (total > 0 && current >= total) ||
                     now - LastVisualUpdate >= 50;
        if (force)
        {
            Window->SetText(text);
            if (Window->HWindow != NULL)
                UpdateWindow(Window->HWindow);
            LastVisualUpdate = now;
            LastPhase = (int)phase;
        }
    }
};

// borrow constants from a newer SDK
#define WM_APPCOMMAND 0x0319
#define FAPPCOMMAND_MOUSE 0x8000
#define FAPPCOMMAND_KEY 0
#define FAPPCOMMAND_OEM 0x1000
#define FAPPCOMMAND_MASK 0xF000
#define GET_APPCOMMAND_LPARAM(lParam) ((short)(HIWORD(lParam) & ~FAPPCOMMAND_MASK))
#define APPCOMMAND_BROWSER_BACKWARD 1
#define APPCOMMAND_BROWSER_FORWARD 2
/* not supported yet
#define APPCOMMAND_BROWSER_SEARCH         5
#define APPCOMMAND_HELP                   27
#define APPCOMMAND_BROWSER_REFRESH        3
#define APPCOMMAND_FIND                   28
#define APPCOMMAND_COPY                   36
#define APPCOMMAND_CUT                    37
#define APPCOMMAND_PASTE                  38
*/

const int SPLIT_LINE_WIDTH = 3; // width of the split line in points
// if the middle toolbar is visible, the composition will be SPLIT_LINE_WIDTH + toolbar + SPLIT_LINE_WIDTH

const int MIN_WIN_WIDTH = 2; // minimal panel width

extern BOOL CacheNextSetFocus;

namespace
{
    constexpr size_t kMaxStoredClosedTabs = 10;

    // insertIndex is a boundary in the original array, before removing [first, end).
    bool RotatePanelTabRange(CFilesWindow** items, int first, int end, int insertIndex)
    {
        if (insertIndex < first)
            std::rotate(items + insertIndex, items + first, items + end);
        else if (insertIndex > end)
            std::rotate(items + first, items + end, items + insertIndex);
        else
            return false;
        return true;
    }

    CFilesWindow* FindPanelTabByStableId(CMainWindow* mainWindow, CPanelSide side,
                                         ULONGLONG tabId, int* modelIndex = NULL)
    {
        if (modelIndex != NULL)
            *modelIndex = -1;
        if (mainWindow == NULL || tabId == 0)
            return NULL;
        for (int i = 0; i < mainWindow->GetPanelTabCount(side); ++i)
        {
            CFilesWindow* panel = mainWindow->GetPanelTabAt(side, i);
            if (panel != NULL && panel->GetPanelTabId() == tabId)
            {
                if (modelIndex != NULL)
                    *modelIndex = i;
                return panel;
            }
        }
        return NULL;
    }
}

CFilesWindow* CMainWindow::AddPanelTab(CPanelSide side, int index, const GUID& groupId)
{
    CALL_STACK_MESSAGE2("CMainWindow::AddPanelTab(%d)", side);
#ifdef new
#undef new
#define RESTORE_ADD_PANEL_TAB_DEBUG_NEW_MACRO
#endif
    CFilesWindow* panel = new (std::nothrow) CFilesWindow(this, side);
#ifdef RESTORE_ADD_PANEL_TAB_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_ADD_PANEL_TAB_DEBUG_NEW_MACRO
#endif
    if (panel == NULL)
        return NULL;

    panel->SetTabGroupId(groupId);
    if (!InsertPanelTabInstance(side, index, panel, false))
    {
        delete panel;
        return NULL;
    }

    // Creating a tab and making it active are deliberately separate operations.
    // Callers must first finish initializing the new panel (in particular, copy
    // the source tab's path) and activate it only afterwards.  Activating here
    // loses the source-side current-tab context while the caller is still using
    // it, which can make tab creation, duplication, and configuration restore
    // persist or reuse the wrong location.
    return panel;
}

BOOL CMainWindow::CreatePanelTab(CPanelSide side, const char* path, int insertIndex,
                                 ULONGLONG* tabId)
{
    if (!Configuration.UsePanelTabs || (side != cpsLeft && side != cpsRight) ||
        tabId == NULL || insertIndex < -1 || insertIndex == 0)
        return FALSE;

    *tabId = 0;
    CFilesWindow* previous = (side == cpsLeft) ? LeftPanel : RightPanel;

    // The caller may pass a pointer owned by the currently visible panel.
    // Creating a child window can synchronously run focus/layout handlers, so
    // keep an owned copy before any operation which can alter that panel.
    char targetPath[2 * MAX_PATH];
    targetPath[0] = 0;
    if (path != NULL && path[0] != 0)
        lstrcpyn(targetPath, path, _countof(targetPath));
    else if (previous != NULL)
    {
        if (!previous->GetGeneralPath(targetPath, _countof(targetPath), TRUE))
        {
            const char* previousPath = previous->GetPath();
            if (previousPath != NULL)
                lstrcpyn(targetPath, previousPath, _countof(targetPath));
        }
    }

    CFilesWindow* panel = AddPanelTab(side, insertIndex);
    if (panel == NULL)
        return FALSE;

    DWORD style = WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    if (!panel->Create(CWINDOW_CLASSNAME2, "", style, 0, 0, 0, 0, HWindow, NULL, HInstance, panel))
    {
        int index = GetPanelTabIndex(side, panel);
        TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
        if (index >= 0)
        {
            tabs.Detach(index);
            RebuildPanelTabGroups(side);
            RebuildPanelTabs(side);
        }
        delete panel;
        if (previous != NULL)
            SwitchPanelTab(previous);
        else
            UpdatePanelTabVisibility(side);
        return FALSE;
    }

    if (targetPath[0] != 0 && !panel->ChangeDir(targetPath))
    {
        ClosePanelTab(panel, false);
        if (previous != NULL)
            SwitchPanelTab(previous);
        return FALSE;
    }

    UpdatePanelTabTitle(panel);
    SwitchPanelTab(panel);
    *tabId = panel->GetPanelTabId();
    Plugins.Event(PLUGINEVENT_TABCHANGED, side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
    return *tabId != 0;
}

BOOL CMainWindow::ClosePanelTabById(ULONGLONG tabId)
{
    if (!Configuration.UsePanelTabs || tabId == 0)
        return FALSE;
    const CPanelSide sides[] = {cpsLeft, cpsRight};
    for (int i = 0; i < _countof(sides); ++i)
    {
        int count = GetPanelTabCount(sides[i]);
        for (int index = 1; index < count; ++index)
        {
            CFilesWindow* panel = GetPanelTabAt(sides[i], index);
            if (panel != NULL && panel->GetPanelTabId() == tabId)
            {
                if (panel->IsTabLocked())
                    return FALSE;
                ClosePanelTab(panel);
                return GetPanelTabAt(sides[i], index) != panel;
            }
        }
    }
    for (int i = 0; i < GetDetachedTabCount(); ++i)
    {
        CFilesWindow* panel = GetDetachedTabAt(i);
        if (panel != NULL && panel->GetPanelTabId() == tabId)
        {
            if (panel->IsTabLocked())
                return FALSE;
            CloseDetachedTab(panel);
            return !IsDetachedTabPanel(panel);
        }
    }
    return FALSE;
}

BOOL CMainWindow::ReorderPanelTab(ULONGLONG tabId, int newIndex)
{
    if (!Configuration.UsePanelTabs || tabId == 0)
        return FALSE;
    const CPanelSide sides[] = {cpsLeft, cpsRight};
    for (int i = 0; i < _countof(sides); ++i)
    {
        CPanelSide side = sides[i];
        int count = GetPanelTabCount(side);
        for (int index = 1; index < count; ++index)
        {
            CFilesWindow* panel = GetPanelTabAt(side, index);
            if (panel == NULL || panel->GetPanelTabId() != tabId)
                continue;
            if (newIndex <= 0 || newIndex >= count || newIndex == index)
                return FALSE;
            CFilesWindow* targetPanel = GetPanelTabAt(side, newIndex);
            return targetPanel != NULL &&
                   MovePanelTabToModelPosition(side, index, newIndex + (index < newIndex ? 1 : 0),
                                               targetPanel->GetTabGroupId());
        }
    }
    return FALSE;
}

BOOL CMainWindow::MovePanelTab(ULONGLONG tabId, CPanelSide targetSide, int targetIndex)
{
    if (!Configuration.UsePanelTabs || tabId == 0 || (targetSide != cpsLeft && targetSide != cpsRight))
        return FALSE;
    const CPanelSide sides[] = {cpsLeft, cpsRight};
    for (int i = 0; i < _countof(sides); ++i)
    {
        CPanelSide sourceSide = sides[i];
        int count = GetPanelTabCount(sourceSide);
        for (int index = 1; index < count; ++index)
        {
            CFilesWindow* panel = GetPanelTabAt(sourceSide, index);
            if (panel == NULL || panel->GetPanelTabId() != tabId)
                continue;
            if (panel->IsTabLocked())
                return FALSE;
            if (sourceSide == targetSide)
                return ReorderPanelTab(tabId, targetIndex);
            return CommandMoveTabToOtherSide(sourceSide, panel, targetIndex) >= 0;
        }
    }
    return FALSE;
}

bool CMainWindow::InsertPanelTabInstance(CPanelSide side, int index, CFilesWindow* panel, bool preserveLockState,
                                         const SPanelTabGroup* copyGroup)
{
    if (panel == NULL)
        return false;

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    const GUID groupId = tabs.Count > 0 ? panel->GetTabGroupId() : GUID{};
    index = GetPanelTabInsertionIndex(side, index, groupId);
    const bool addGroup = copyGroup != NULL && !IsEqualGUID(groupId, GUID{}) &&
                          FindPanelTabGroup(side, groupId) == NULL;
    if (addGroup)
    {
        try
        {
            EnsurePanelTabGroups(side);
            GetPanelTabGroups(side).push_back(*copyGroup);
        }
        catch (...)
        {
            return false;
        }
    }

    int originalCount = tabs.Count;
    tabs.Insert(index, panel);
    if (tabs.Count == originalCount)
    {
        if (addGroup)
            GetPanelTabGroups(side).pop_back();
        return false;
    }

    panel->SetTabGroupId(groupId);
    panel->SetPanelSide(side);
    if (!preserveLockState)
    {
        if (tabs.Count == 1)
            panel->SetTabLocked(true);
        else
            panel->SetTabLocked(false);
    }

    if (!IsEqualGUID(groupId, GUID{}) && FindPanelTabGroup(side, groupId) == NULL)
        RebuildPanelTabGroups(side); // Older profiles may lack the saved group record.
    RebuildPanelTabs(side);
    if (panel->HWindow != NULL)
        ShowWindow(panel->HWindow, SW_HIDE);

    return true;
}

void CMainWindow::RequestPanelRefresh(CFilesWindow* panel, bool rebuildDriveBars,
                                      bool postRefreshMessage, bool explicitRefresh)
{
    if (panel == NULL || panel->HWindow == NULL)
        return;

    panel->NextFocusName[0] = 0;

    while (SnooperSuspended)
        EndSuspendMode();
    while (StopRefresh)
        EndStopRefresh(FALSE);
    while (StopIconRepaint)
        EndStopIconRepaint(FALSE);

    HANDLES(EnterCriticalSection(&TimeCounterSection));
    int refreshId = MyTimeCounter++;
    HANDLES(LeaveCriticalSection(&TimeCounterSection));

    // Only an explicit refresh may initiate a protected ZIP read; background
    // notifications must not unexpectedly ask the user for elevation.
    if (explicitRefresh && panel->IsProtectedZip())
        panel->RefreshDirectory(FALSE, FALSE, FALSE, true);
    else if (postRefreshMessage)
        PostMessage(panel->HWindow, WM_USER_REFRESH_DIR, 0, (LPARAM)refreshId);
    else
        SendMessage(panel->HWindow, WM_USER_REFRESH_DIR, 0, (LPARAM)refreshId);

    if (rebuildDriveBars)
        RebuildDriveBarsIfNeeded(FALSE, 0, FALSE, 0);
}

void CMainWindow::EnsurePanelAutomaticRefresh(CFilesWindow* panel)
{
    if (panel == NULL)
        return;

    const bool isDiskLike = panel->Is(ptDisk) || panel->Is(ptZIPArchive);
    const char* path = panel->GetPath();
    if (isDiskLike && path != NULL && path[0] != 0)
    {
        BOOL registerDevNotification = panel->GetPathDriveType() == DRIVE_REMOVABLE ||
                                       panel->GetPathDriveType() == DRIVE_FIXED;
        if (panel->GetMonitorChanges())
            EnsureWatching(panel, registerDevNotification);
    }

    // Tab activation is not navigation.  The actual refresh is requested by
    // EnsurePanelRefreshAndRequest() below.  Calling ChangePathToDisk() here
    // used the navigation path for a refresh, which may shorten an inaccessible
    // path or select a rescue drive and therefore changed an already-existing
    // tab's location when another tab was closed, duplicated, or restored.
    if (panel == GetActivePanel())
        panel->NeedsRefreshOnActivation = FALSE;
}

void CMainWindow::EnsurePanelRefreshAndRequest(CFilesWindow* panel, bool rebuildDriveBars,
                                               bool postRefreshMessage)
{
    EnsurePanelAutomaticRefresh(panel);
    if (panel != NULL && Created)
        RequestPanelRefresh(panel, rebuildDriveBars, postRefreshMessage);
}

static void SetPanelTabVisible(CFilesWindow* panel, BOOL visible)
{
    if (panel == NULL || panel->HWindow == NULL)
        return;

    CStatusWindow* directoryLine = panel->DirectoryLine;
    HWND toolBar = directoryLine != NULL && directoryLine->ToolBar != NULL ?
                       directoryLine->ToolBar->HWindow :
                       NULL;

    if (visible)
    {
        ShowWindow(panel->HWindow, SW_SHOW);
        if (toolBar != NULL)
            ShowWindow(toolBar, SW_SHOW);
    }
    else
    {
        if (toolBar != NULL)
            ShowWindow(toolBar, SW_HIDE);
        ShowWindow(panel->HWindow, SW_HIDE);
    }
}

void CMainWindow::SwitchPanelTab(CFilesWindow* panel, bool postRefreshMessage)
{
    CALL_STACK_MESSAGE1("CMainWindow::SwitchPanelTab()");
    if (panel == NULL)
        return;

    CPanelSide side = panel->GetPanelSide();
    const int index = GetPanelTabIndex(side, panel);
    if (index < 0)
        return;

    CFilesWindow* previousPanel = (side == cpsLeft) ? LeftPanel : RightPanel;

    if (side == cpsLeft)
        LeftPanel = panel;
    else
        RightPanel = panel;

    SPanelTabGroup* group = FindPanelTabGroup(side, panel->GetTabGroupId());
    if (group != NULL)
        group->ActiveTabId = panel->GetHistoryTabId();

    panel->SetPanelSide(side);
    if (DetachedPanels && side == cpsRight && HRightDetachedWindow != NULL && panel->HWindow != NULL &&
        GetParent(panel->HWindow) != HRightDetachedWindow)
    {
        SetParent(panel->HWindow, HRightDetachedWindow);
    }

    if (UsingSharedWorkDirHistory())
        UpdateAllDirectoryLineHistoryStates();
    else
        UpdateDirectoryLineHistoryState(panel);

    CFilesWindow* active = GetActivePanel();
    bool activateSameSide = (active == NULL || active->GetPanelSide() == side);
    bool canFocusNow = (Created && panel->HWindow != NULL);
    if (activateSameSide && !canFocusNow)
    {
        SetActivePanel(panel);
        if (Created)
            EditWindowSetDirectory();
    }

    CTabWindow* tabWnd = GetPanelTabWindow(side);
    if (tabWnd != NULL && tabWnd->HWindow != NULL)
    {
        const int displayIndex = group != NULL ? GetPanelTabGroupChipDisplayIndex(side, panel->GetTabGroupId())
                                               : GetPanelTabDisplayIndex(side, index);
        if (displayIndex >= 0 && tabWnd->GetCurSel() != displayIndex)
            tabWnd->SetCurSel(displayIndex);
    }

    UpdatePanelTabTitle(panel);
    if (previousPanel != panel)
        UpdatePanelTabTitle(previousPanel);

    HWND previousToolBar = NULL;
    HWND newToolBar = NULL;
    if (canFocusNow)
    {
        if (previousPanel != panel)
        {
            // Tree-view windows belong to individual host tabs but are children of their
            // top-level host window. Prepare the incoming tree while it is hidden and keep
            // the outgoing one alive until the complete new layout is ready; otherwise the
            // host window is briefly exposed across the reserved tree-view width.
            if ((side == cpsLeft || (DetachedPanels && side == cpsRight)) && Configuration.TreeViewVisible)
            {
                panel->TreeViewActive = TRUE;
                panel->CreateTreeView();
                panel->RefreshTreeView();
            }

            // Panel toolbars are children of the main window rather than their panels. Keep
            // their current pixels intact while layout and visibility are switched, then redraw
            // only the completed incoming toolbar.
            if (previousPanel->DirectoryLine != NULL && previousPanel->DirectoryLine->ToolBar != NULL)
                previousToolBar = previousPanel->DirectoryLine->ToolBar->HWindow;
            if (panel->DirectoryLine != NULL && panel->DirectoryLine->ToolBar != NULL)
            {
                newToolBar = panel->DirectoryLine->ToolBar->HWindow;
                // A hidden tab can outlive a host-specific image-list rebuild.
                // Always bind the incoming toolbar to the lists currently
                // owned by its top-level window before it is painted.
                panel->DirectoryLine->ToolBar->SetImageList(
                    GetToolbarImageListForWindow(panel->DirectoryLine->HWindow, FALSE));
                panel->DirectoryLine->ToolBar->SetHotImageList(
                    GetToolbarImageListForWindow(panel->DirectoryLine->HWindow, TRUE));
            }
            if (previousToolBar != NULL)
                SendMessage(previousToolBar, WM_SETREDRAW, FALSE, 0);
            if (newToolBar != NULL && newToolBar != previousToolBar)
                SendMessage(newToolBar, WM_SETREDRAW, FALSE, 0);
        }
        if (DetachedPanels && side == cpsRight)
            LayoutDetachedPanels();
        else if (DetachedPanels && side == cpsLeft)
            LayoutMainWindow();
        else
            LayoutWindows();
    }

    UpdatePanelTabVisibility(side);

    if (previousToolBar != NULL)
        SendMessage(previousToolBar, WM_SETREDRAW, TRUE, 0);
    if (newToolBar != NULL && newToolBar != previousToolBar)
    {
        SendMessage(newToolBar, WM_SETREDRAW, TRUE, 0);
        RedrawWindow(newToolBar, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
    }

    if (canFocusNow)
    {
        FocusPanel(panel);
    }

    bool refreshActive = (panel == GetActivePanel());
    EnsurePanelRefreshAndRequest(panel, refreshActive, postRefreshMessage);
}

void CMainWindow::ClosePanelTab(CFilesWindow* panel, bool storeForReopen)
{
    CALL_STACK_MESSAGE1("CMainWindow::ClosePanelTab()");
    if (panel == NULL || panel->FilesActionInProgress)
        return;

    CPanelSide side = panel->GetPanelSide();
    int index = GetPanelTabIndex(side, panel);
    if (index <= 0)
        return; // implicitni tab nelze zavrit
    if (storeForReopen && panel->IsTabLocked())
        return;

    RememberWorkingDirectoryTabSource(panel);
    if (storeForReopen)
        RememberClosedTab(side, panel, index);

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);

    BOOL isActive = (side == cpsLeft ? LeftPanel : RightPanel) == panel;

    tabs.Detach(index);
    // The strip is group-projected, so rebuild it from the model instead of
    // removing a single display item (which would desync chip/member indices).
    RebuildPanelTabGroups(side);
    RebuildPanelTabs(side);

    HWND panelWindow = panel->HWindow;
    bool destroyWindow = panelWindow != NULL;

    if (tabs.Count == 0)
    {
        if (side == cpsLeft)
            LeftPanel = NULL;
        else
            RightPanel = NULL;
        if (destroyWindow)
            DestroyWindow(panelWindow);
        else
            delete panel;
        Plugins.Event(
            PLUGINEVENT_TABCHANGED,
            side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
        if (Created)
            RefreshCommandStates();
        return;
    }

    if (isActive)
    {
        if (index >= tabs.Count)
            index = tabs.Count - 1;
        CFilesWindow* newPanel = tabs[index];
        SwitchPanelTab(newPanel);
    }

    UpdatePanelTabVisibility(side);
    if (Created)
        LayoutWindows();

    if (destroyWindow)
        DestroyWindow(panelWindow);
    else
        delete panel;

    if (Created)
    {
        RefreshCommandStates();
        CFilesWindow* activePanel = GetActivePanel();
        if (activePanel != NULL)
            EnsurePanelRefreshAndRequest(activePanel, true, true);
    }
    Plugins.Event(
        PLUGINEVENT_TABCHANGED,
        side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
}

bool CMainWindow::HasClosedTab(CPanelSide side) const
{
    size_t vectorIndex = (side == cpsLeft) ? 0 : 1;
    return !ClosedPanelTabs[vectorIndex].empty();
}

CMainWindow::SPanelTabLocation CMainWindow::CapturePanelTabLocation(CFilesWindow* panel)
{
    SPanelTabLocation location;
    if (panel == NULL)
        return location;
    if (panel->Is(ptDisk) && panel->GetPathW() != NULL && panel->GetPathW()[0] != 0)
    {
        location.DiskPathW = panel->GetPathW();
        return location;
    }
    if (panel->Is(ptZIPArchive))
    {
        // Keep the real archive filename separate from its internal path for
        // the normal project-boundary check in ChangePathToArchive.
        location.ArchiveFile = panel->GetZIPArchive();
        location.ArchiveDirectory = panel->GetZIPPath();
    }

    CPathBuffer path(4 * SAL_MAX_PATH);
    if (panel->GetGeneralPath(path.Data(), path.Capacity(), TRUE) && path.Data()[0] != 0)
        location.GeneralPath = path.Data();
    else if (panel->GetPath() != NULL)
        location.GeneralPath = panel->GetPath();
    return location;
}

void CMainWindow::RememberClosedTab(CPanelSide side, CFilesWindow* panel, int insertIndex)
{
    if (panel == NULL)
        return;
    if (!Configuration.UsePanelTabs)
        return;

    size_t vectorIndex = (side == cpsLeft) ? 0 : 1;
    SClosedPanelTab info;
    info.InsertIndex = insertIndex;
    info.HistoryTabId = panel->GetHistoryTabId();

    const SPanelTabGroup* group = FindPanelTabGroup(side, panel->GetTabGroupId());
    int first, end;
    if (group != NULL && GetPanelTabGroupRange(side, group->Id, first, end))
    {
        info.Group = *group;
        info.GroupMemberIndex = insertIndex - first;
    }
    info.Location = CapturePanelTabLocation(panel);

    info.BranchState = panel->CaptureBranchViewState();
    info.ViewTemplateIndex = panel->GetViewTemplateIndex();
    info.SortType = panel->SortType;
    info.SortCustomData = panel->SortCustomData;
    info.ReverseSort = panel->ReverseSort;
    info.StatusLineVisible = panel->StatusLineVisible;
    info.DirectoryLineVisible = panel->DirectoryLineVisible;
    info.HeaderLineVisible = panel->HeaderLineVisible;
    info.FilterEnabled = panel->FilterEnabled != FALSE;
    const char* filterMasks = panel->Filter.GetMasksString();
    if (filterMasks != NULL)
        info.FilterMasks.assign(filterMasks);
    info.FilterExtendedMode = panel->Filter.GetExtendedMode() != FALSE;
    info.HasCustomColor = panel->HasCustomTabColor();
    if (info.HasCustomColor)
        info.CustomColor = panel->GetCustomTabColor();
    info.HasCustomPrefix = panel->HasCustomTabPrefix();
    if (info.HasCustomPrefix)
        info.CustomPrefix = panel->GetCustomTabPrefix();
    info.ProjectWorkspaceRoot = panel->GetProjectWorkspaceRoot();
    info.ProjectWorkspaceRestricted = panel->IsProjectWorkspaceRestricted();
    info.ProjectWorkspaceInheritedFromGroup = panel->IsProjectWorkspaceInheritedFromGroup();
    info.UserWorkedOnPath = panel->UserWorkedOnThisPath != FALSE;

    if (panel->PathHistory != NULL)
    {
        info.PathHistory.reset(new CPathHistory());
        if (info.PathHistory != NULL)
            info.PathHistory->CopyFrom(*panel->PathHistory);
    }

    if (panel->WorkDirHistory != NULL)
    {
        info.WorkDirHistory.reset(new CPathHistory(TRUE));
        if (info.WorkDirHistory != NULL)
            info.WorkDirHistory->CopyFrom(*panel->WorkDirHistory);
    }

    ClosedPanelTabs[vectorIndex].push_back(std::move(info));

    if (ClosedPanelTabs[vectorIndex].size() > kMaxStoredClosedTabs)
        ClosedPanelTabs[vectorIndex].erase(ClosedPanelTabs[vectorIndex].begin());
}

BOOL MainFrameIsActive = FALSE;

void CMainWindow::RegisterStatusWindow(CStatusWindow* window)
{
    if (window == NULL)
        return;
    if (std::find(StatusWindows.begin(), StatusWindows.end(), window) == StatusWindows.end())
        StatusWindows.push_back(window);
}

void CMainWindow::UnregisterStatusWindow(CStatusWindow* window)
{
    if (window == NULL)
        return;
    std::vector<CStatusWindow*>::iterator it =
        std::find(StatusWindows.begin(), StatusWindows.end(), window);
    if (it != StatusWindows.end())
        StatusWindows.erase(it);
}

bool CMainWindow::IsStatusWindowRegistered(const CStatusWindow* window) const
{
    if (window == NULL)
        return false;
    return std::find(StatusWindows.begin(), StatusWindows.end(), window) != StatusWindows.end();
}

void CMainWindow::InvalidateDirectoryLine(CFilesWindow* panel, BOOL update)
{
    if (panel == NULL)
        return;
    CStatusWindow* dirLine = panel->DirectoryLine;
    if (dirLine != NULL && IsStatusWindowRegistered(dirLine))
        dirLine->InvalidateAndUpdate(update);
}

static std::wstring Utf8OrAnsiToWide(const char* text)
{
    if (text == NULL)
        return std::wstring();

    int textLen = (int)strlen(text);
    if (textLen == 0)
        return std::wstring();

    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    int length = MultiByteToWideChar(codePage, flags, text, textLen, NULL, 0);
    if (length <= 0)
    {
        codePage = CP_ACP;
        flags = 0;
        length = MultiByteToWideChar(codePage, flags, text, textLen, NULL, 0);
    }
    if (length <= 0)
        return std::wstring();

    std::wstring result(length, L'\0');
    MultiByteToWideChar(codePage, flags, text, textLen, &result[0], length);
    return result;
}

static void BuildTabCaption(CFilesWindow* panel, char* buffer, int bufferSize)
{
    CALL_STACK_MESSAGE_NONE
    if (buffer == NULL || bufferSize <= 0)
        return;

    buffer[0] = 0;
    if (panel == NULL)
        return;

    int mode = Configuration.TabCaptionMode;
    CMainWindow::FormatPanelPathForDisplay(panel, mode, buffer, bufferSize);
}

static std::wstring BuildTabName(CFilesWindow* panel)
{
    CPathBuffer text;
    BuildTabCaption(panel, text.Data(), text.Capacity());
    std::wstring caption = Utf8OrAnsiToWide(text.Data());
    if (!panel->HasCustomTabPrefix())
        return caption;

    std::wstring name = panel->GetCustomTabPrefix();
    if (!caption.empty())
        name += L" " + caption;
    return name;
}

static std::wstring BuildTabStateBadges(bool locked, bool projectWorkspace)
{
    std::wstring result;
    if (locked)
        result = L"\U0001F512";
    if (projectWorkspace)
    {
        if (!result.empty())
            result += L" ";
        result += L"\U0001F4BC";
    }
    return result;
}

static std::wstring BuildTabDisplayText(CFilesWindow* panel, int index)
{
    std::wstring result = BuildTabStateBadges(index > 0 && panel->IsTabLocked(), panel->HasProjectWorkspace());
    std::wstring name = BuildTabName(panel);
    if (!name.empty())
    {
        if (!result.empty())
            result += L" ";
        result += name;
    }
    return result;
}

TIndirectArray<CFilesWindow>& CMainWindow::GetPanelTabs(CPanelSide side)
{
    return (side == cpsLeft) ? LeftPanelTabs : RightPanelTabs;
}

CTabWindow* CMainWindow::GetPanelTabWindow(CPanelSide side) const
{
    return (side == cpsLeft) ? LeftTabWindow : RightTabWindow;
}

int CMainWindow::GetPanelTabIndex(CPanelSide side, CFilesWindow* panel) const
{
    if (panel == NULL)
        return -1;
    TIndirectArray<CFilesWindow>& tabs = const_cast<CMainWindow*>(this)->GetPanelTabs(side);
    for (int i = 0; i < tabs.Count; i++)
        if (tabs[i] == panel)
            return i;
    return -1;
}

int CMainWindow::GetPanelTabCount(CPanelSide side) const
{
    return const_cast<CMainWindow*>(this)->GetPanelTabs(side).Count;
}

CFilesWindow* CMainWindow::GetPanelTabAt(CPanelSide side, int index) const
{
    TIndirectArray<CFilesWindow>& tabs = const_cast<CMainWindow*>(this)->GetPanelTabs(side);
    if (index < 0 || index >= tabs.Count)
        return NULL;
    return tabs[index];
}

// ---------------------------------------------------------------------------
// Stackable tabs (tab groups)
// ---------------------------------------------------------------------------

std::vector<CMainWindow::SPanelTabGroup>& CMainWindow::GetPanelTabGroups(CPanelSide side)
{
    return (side == cpsLeft) ? LeftTabGroups : RightTabGroups;
}

const std::vector<CMainWindow::SPanelTabGroup>& CMainWindow::GetPanelTabGroups(CPanelSide side) const
{
    return (side == cpsLeft) ? LeftTabGroups : RightTabGroups;
}

int CMainWindow::GetPanelTabGroupCount(CPanelSide side) const
{
    return (int)GetPanelTabGroups(side).size();
}

const CMainWindow::SPanelTabGroup* CMainWindow::FindPanelTabGroup(CPanelSide side, const GUID& id) const
{
    if (IsEqualGUID(id, GUID{}))
        return NULL;
    const std::vector<SPanelTabGroup>& groups = GetPanelTabGroups(side);
    for (const SPanelTabGroup& group : groups)
        if (IsEqualGUID(group.Id, id))
            return &group;
    return NULL;
}

CMainWindow::SPanelTabGroup* CMainWindow::FindPanelTabGroup(CPanelSide side, const GUID& id)
{
    return const_cast<SPanelTabGroup*>(
        static_cast<const CMainWindow*>(this)->FindPanelTabGroup(side, id));
}

int CMainWindow::GetPanelTabGroupIndex(CPanelSide side, CFilesWindow* panel) const
{
    if (panel == NULL)
        return -1;
    const GUID& id = panel->GetTabGroupId();
    if (IsEqualGUID(id, GUID{}))
        return 0; // default group
    const std::vector<SPanelTabGroup>& groups = GetPanelTabGroups(side);
    for (int i = 0; i < (int)groups.size(); ++i)
        if (IsEqualGUID(groups[i].Id, id))
            return i;
    return 0;
}

const CMainWindow::SPanelTabGroup* CMainWindow::GetPanelTabGroupForPanel(CPanelSide side, CFilesWindow* panel) const
{
    int index = GetPanelTabGroupIndex(side, panel);
    const std::vector<SPanelTabGroup>& groups = GetPanelTabGroups(side);
    if (index < 0 || index >= (int)groups.size())
        return NULL;
    return &groups[index];
}

void CMainWindow::EnsurePanelTabGroups(CPanelSide side)
{
    std::vector<SPanelTabGroup>& groups = GetPanelTabGroups(side);
    if (groups.empty())
    {
        SPanelTabGroup def;
        def.Id = GUID{};
        def.Name = L"";
        groups.push_back(def);
    }
}

bool CMainWindow::HasDetachedPanelTabGroupMember(CPanelSide side, const GUID& id) const
{
    for (const CDetachedTabInfo& info : DetachedTabs)
    {
        if (info.OriginalSide == side && info.Panel != NULL && IsEqualGUID(info.Panel->GetTabGroupId(), id))
            return true;
    }
    return false;
}

void CMainWindow::RebuildPanelTabGroups(CPanelSide side)
{
    // Keep custom groups while either a docked or detached tab refers to them.
    EnsurePanelTabGroups(side);
    std::vector<SPanelTabGroup>& groups = GetPanelTabGroups(side);
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);

    // Collect referenced group ids in first-seen order.
    std::vector<GUID> referenced;
    for (int i = 0; i < tabs.Count; ++i)
    {
        const GUID& id = tabs[i]->GetTabGroupId();
        if (IsEqualGUID(id, GUID{}))
            continue;
        bool seen = false;
        for (const GUID& r : referenced)
            if (IsEqualGUID(r, id)) { seen = true; break; }
        if (!seen)
            referenced.push_back(id);
    }

    // During startup, saved detached windows are loaded after both panels.
    if (!RestoringPanelPaths)
    {
        for (int g = (int)groups.size() - 1; g >= 1; --g)
        {
            bool used = false;
            for (const GUID& r : referenced)
                if (IsEqualGUID(r, groups[g].Id)) { used = true; break; }
            if (!used && !HasDetachedPanelTabGroupMember(side, groups[g].Id))
                groups.erase(groups.begin() + g);
        }
    }

    // Any referenced id without a group gets a placeholder (defensive).
    for (const GUID& r : referenced)
    {
        if (FindPanelTabGroup(side, r) == NULL)
        {
            SPanelTabGroup g;
            g.Id = r;
            groups.push_back(g);
        }
    }
}

bool CMainWindow::GetPanelTabGroupRange(CPanelSide side, const GUID& group, int& first, int& end) const
{
    if (IsEqualGUID(group, GUID{}))
        return false;
    const int count = GetPanelTabCount(side);
    for (int i = 1; i < count; ++i)
    {
        if (!IsEqualGUID(GetPanelTabAt(side, i)->GetTabGroupId(), group))
            continue;
        first = i;
        end = i + 1;
        while (end < count && IsEqualGUID(GetPanelTabAt(side, end)->GetTabGroupId(), group))
            ++end;
        return true;
    }
    return false;
}

int CMainWindow::GetPanelTabInsertionIndex(CPanelSide side, int index, const GUID& group) const
{
    const int count = GetPanelTabCount(side);
    const int insertIndex = index < 0 ? count : min(count, max(count > 0 ? 1 : 0, index));
    int first, end;
    if (GetPanelTabGroupRange(side, group, first, end))
        return min(end, max(first, insertIndex));

    // Inserting something beside a group cannot split its members. Snap an
    // interior request (e.g. New Tab after the active member) past its end.
    if (insertIndex > 0 && insertIndex < count)
    {
        const GUID nextGroup = GetPanelTabAt(side, insertIndex)->GetTabGroupId();
        if (!IsEqualGUID(nextGroup, GUID{}) &&
            IsEqualGUID(GetPanelTabAt(side, insertIndex - 1)->GetTabGroupId(), nextGroup))
        {
            int boundary = insertIndex + 1;
            while (boundary < count && IsEqualGUID(GetPanelTabAt(side, boundary)->GetTabGroupId(), nextGroup))
                ++boundary;
            return boundary;
        }
    }
    return insertIndex;
}

void CMainWindow::NormalizePanelTabGroupOrder(CPanelSide side)
{
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (tabs.Count == 0)
        return;
    tabs[0]->SetTabGroupId(GUID{});

    // Older configurations could interleave members with other tabs. Keep the
    // position of each group's first member and the relative order of all members.
    CFilesWindow** items = tabs.GetData();
    for (int first = 1; first < tabs.Count;)
    {
        const GUID group = items[first]->GetTabGroupId();
        int end = first + 1;
        if (!IsEqualGUID(group, GUID{}))
        {
            while (end < tabs.Count && IsEqualGUID(items[end]->GetTabGroupId(), group))
                ++end;
            for (int i = end + 1; i < tabs.Count; ++i)
            {
                if (IsEqualGUID(items[i]->GetTabGroupId(), group))
                {
                    RotatePanelTabRange(items, i, i + 1, end);
                    ++end;
                }
            }
        }
        first = end;
    }
}

GUID CMainWindow::CreatePanelTabGroup(CPanelSide side)
{
    EnsurePanelTabGroups(side);
    SPanelTabGroup group;
    if (FAILED(CoCreateGuid(&group.Id)))
        return GUID{};
    GetPanelTabGroups(side).push_back(group);
    return group.Id;
}

void CMainWindow::AssignPanelTabToGroup(CPanelSide side, CFilesWindow* panel, const GUID& group)
{
    const int index = GetPanelTabIndex(side, panel);
    if (index <= 0 || IsEqualGUID(group, panel->GetTabGroupId()))
        return;

    // Add to an existing group at its end. A new group replaces a standalone
    // tab in place, or appears after the old group if the tab came from one.
    int first, end;
    int insertIndex = index + 1;
    if (GetPanelTabGroupRange(side, group, first, end))
        insertIndex = end;
    MovePanelTabToModelPosition(side, index, insertIndex, group);
}

void CMainWindow::RemovePanelTabFromGroup(CPanelSide side, CFilesWindow* panel)
{
    AssignPanelTabToGroup(side, panel, GUID{});
}

CFilesWindow* CMainWindow::GetPanelTabGroupRepresentedMember(CPanelSide side, const SPanelTabGroup& group,
                                                            SPanelTabGroupState* state) const
{
    if (state != NULL)
        *state = {};
    int first, end;
    if (!GetPanelTabGroupRange(side, group.Id, first, end))
        return NULL;

    CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
    CFilesWindow* remembered = NULL;
    CFilesWindow* visible = NULL;
    for (int i = first; i < end; ++i)
    {
        CFilesWindow* panel = GetPanelTabAt(side, i);
        if (state != NULL)
        {
            ++state->MemberCount;
            if (panel->IsTabLocked())
                ++state->LockedCount;
            else if (!panel->FilesActionInProgress)
                ++state->ClosableCount;
        }
        if (panel == current)
            visible = panel;
        else if (!IsEqualGUID(group.ActiveTabId, GUID{}) && IsEqualGUID(panel->GetHistoryTabId(), group.ActiveTabId))
            remembered = panel;
    }
    return visible != NULL ? visible : (remembered != NULL ? remembered : GetPanelTabAt(side, first));
}

std::wstring CMainWindow::BuildPanelTabGroupChipText(CPanelSide side, const SPanelTabGroup& group) const
{
    SPanelTabGroupState state;
    CFilesWindow* member = GetPanelTabGroupRepresentedMember(side, group, &state);
    std::wstring text = BuildTabStateBadges(state.LockedCount > 0, member != NULL && member->HasProjectWorkspace());
    if (!group.Name.empty())
    {
        if (!text.empty())
            text += L' ';
        text += group.Name;
    }
    if (member != NULL)
    {
        std::wstring title = BuildTabName(member);
        if (!title.empty())
        {
            if (!text.empty())
                text += L' ';
            text += title;
        }
    }
    if (!text.empty())
        text += L' ';
    text += L"(" + std::to_wstring(state.MemberCount) + L")";
    return text;
}

void CMainWindow::UpdatePanelTabGroupChipTitle(CPanelSide side, const SPanelTabGroup& group)
{
    CTabWindow* tabWnd = GetPanelTabWindow(side);
    const int chipIndex = GetPanelTabGroupChipDisplayIndex(side, group.Id);
    if (tabWnd != NULL && tabWnd->HWindow != NULL && chipIndex >= 0)
        tabWnd->SetTabText(chipIndex, BuildPanelTabGroupChipText(side, group).c_str());
}

int CMainWindow::GetPanelTabModelIndex(CPanelSide side, int displayIndex) const
{
    const auto& map = (side == cpsLeft) ? LeftTabDisplayMap : RightTabDisplayMap;
    if (displayIndex < 0 || displayIndex >= (int)map.size())
        return -1;
    return map[displayIndex].ModelIndex;
}

int CMainWindow::GetPanelTabDisplayIndex(CPanelSide side, int modelIndex) const
{
    if (modelIndex < 0)
        return -1;
    const auto& map = (side == cpsLeft) ? LeftTabDisplayMap : RightTabDisplayMap;
    for (int d = 0; d < (int)map.size(); ++d)
        if (map[d].ModelIndex == modelIndex)
            return d;
    return -1;
}

std::wstring CMainWindow::GetPanelTabDisplayText(CFilesWindow* panel) const
{
    if (panel == NULL)
        return std::wstring();

    int index = GetPanelTabIndex(panel->GetPanelSide(), panel);
    if (index < 0)
    {
        const CDetachedTabInfo* info = FindDetachedTab(panel);
        if (info != NULL)
            index = info->OriginalIndex;
    }
    std::wstring text = BuildTabDisplayText(panel, index);
    if (panel->IsBranchView())
        text += L" [" + SalMultiByteToWidePath(LoadStr(IDS_BRANCH_VIEW), CP_UTF8) + L"]";
    return text;
}

const CMainWindow::SPanelTabGroup* CMainWindow::GetPanelTabGroupByChipIndex(CPanelSide side, int chipIndex) const
{
    return FindPanelTabGroup(side, GetPanelTabGroupIdAt(side, chipIndex));
}

GUID CMainWindow::GetPanelTabGroupIdAt(CPanelSide side, int displayIndex) const
{
    const auto& map = (side == cpsLeft) ? LeftTabDisplayMap : RightTabDisplayMap;
    return displayIndex >= 0 && displayIndex < (int)map.size() ? map[displayIndex].GroupId : GUID{};
}

int CMainWindow::GetPanelTabGroupChipDisplayIndex(CPanelSide side, const GUID& group) const
{
    if (IsEqualGUID(group, GUID{}))
        return -1;
    const auto& map = (side == cpsLeft) ? LeftTabDisplayMap : RightTabDisplayMap;
    for (int displayIndex = 0; displayIndex < (int)map.size(); ++displayIndex)
        if (IsEqualGUID(map[displayIndex].GroupId, group))
            return displayIndex;
    return -1;
}

void CMainWindow::OnPanelTabGroupChipClicked(CPanelSide side, int chipIndex)
{
    const SPanelTabGroup* group = GetPanelTabGroupByChipIndex(side, chipIndex);
    if (group == NULL)
        return;

    CFilesWindow* targetPanel = GetPanelTabGroupRepresentedMember(side, *group);
    if (targetPanel != NULL)
        SwitchPanelTab(targetPanel, false);
}

void CMainWindow::OnPanelTabGroupChipContextMenu(CPanelSide side, int chipIndex, const POINT& screenPt)
{
    const SPanelTabGroup* group = GetPanelTabGroupByChipIndex(side, chipIndex);
    if (group == NULL)
        return;
    const GUID groupId = group->Id;
    SPanelTabGroupState state;
    CFilesWindow* represented = GetPanelTabGroupRepresentedMember(side, *group, &state);
    const ULONGLONG workspaceTabId = represented != NULL && represented->HasProjectWorkspace()
                                         ? represented->GetPanelTabId()
                                         : 0;

    CMenuPopup popup;
    popup.SetStyle(MENU_POPUP_UPDATESTATES);
    popup.SetImageList(HGrayToolBarImageList);
    popup.SetHotImageList(HHotToolBarImageList);

    auto appendMenuItem = [&](UINT id, UINT textResID, BOOL enabled) {
        MENU_ITEM_INFO mii;
        ZeroMemory(&mii, sizeof(mii));
        mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
        mii.Type = MENU_TYPE_STRING;
        mii.ID = id;
        mii.String = const_cast<char*>(LoadStr(textResID));
        mii.State = enabled ? 0 : MENU_STATE_GRAYED;
        popup.InsertItem(-1, TRUE, &mii);
    };

    appendMenuItem(CM_TABGROUP_RENAME, IDS_MENU_TABGROUP_RENAME, TRUE);
    appendMenuItem(CM_TABGROUP_SETCOLOR, IDS_MENU_TABGROUP_SETCOLOR, TRUE);
    if (workspaceTabId != 0)
        appendMenuItem(CM_TAB_GO_TO_PROJECT_ROOT, IDS_MENU_TAB_PROJECT_GO_ROOT, TRUE);
    appendMenuItem(CM_TABGROUP_LOCK, IDS_MENU_TABGROUP_LOCK, state.LockedCount < state.MemberCount);
    appendMenuItem(CM_TABGROUP_UNLOCK, IDS_MENU_TABGROUP_UNLOCK, state.LockedCount > 0);
    appendMenuItem(CM_TABGROUP_CLOSE, IDS_MENU_TABGROUP_CLOSE, state.ClosableCount > 0);

    DWORD command = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON | MENU_TRACK_HIDEACCEL,
                                screenPt.x, screenPt.y, HWindow, NULL);
    if (command == 0)
        return;

    switch (command)
    {
    case CM_TABGROUP_RENAME:
        CommandRenameTabGroup(side, groupId);
        break;
    case CM_TABGROUP_SETCOLOR:
        CommandSetTabGroupColor(side, groupId);
        break;
    case CM_TAB_GO_TO_PROJECT_ROOT:
        CommandGoToPanelProjectRoot(side, workspaceTabId, &groupId);
        break;
    case CM_TABGROUP_LOCK:
    case CM_TABGROUP_UNLOCK:
        SetPanelTabGroupLockState(side, groupId, command == CM_TABGROUP_LOCK);
        break;
    case CM_TABGROUP_CLOSE:
        CommandCloseTabGroup(side, groupId);
        break;
    }
}

namespace
{
    struct SPanelTabGroupMenuDragContext
    {
        CMainWindow* MainWindow;
        CPanelSide Side;
        GUID GroupId;
        const std::vector<ULONGLONG>* MemberIds;
        CMenuPopup* Popup;
    };

    constexpr UINT kPanelTabGroupMenuMemberCommandBase = 0xE000;
    constexpr UINT kPanelTabGroupMenuContextCommandBase = 0xF000;
    constexpr UINT kPanelTabGroupMenuMaxMembers =
        kPanelTabGroupMenuContextCommandBase - kPanelTabGroupMenuMemberCommandBase;

    std::string BuildPanelTabMenuLabel(const std::wstring& title)
    {
        std::wstring label;
        label.reserve(title.size());
        for (wchar_t ch : title)
        {
            if (ch == L'&')
                label += L'&'; // literal ampersand, not a menu accelerator
            if (ch == L'\t' || ch == L'\r' || ch == L'\n')
                ch = L' ';
            label += ch;
        }
        return SalWideToMultiBytePath(label.c_str(), CP_UTF8);
    }

    bool IsPanelTabGroupMenuMemberCommand(const SPanelTabGroupMenuDragContext* context, DWORD command)
    {
        return context != NULL && context->MemberIds != NULL &&
               command >= kPanelTabGroupMenuMemberCommandBase &&
               command < kPanelTabGroupMenuMemberCommandBase + context->MemberIds->size();
    }

    bool IsPointerInPanelTabGroupMenu(const SPanelTabGroupMenuDragContext* context, POINT screenPt)
    {
        if (context == NULL || context->Popup == NULL || context->Popup->HWindow == NULL)
            return false;
        RECT popupRect;
        return GetWindowRect(context->Popup->HWindow, &popupRect) && PtInRect(&popupRect, screenPt);
    }
}

bool CMainWindow::ResolvePanelTabGroupDropPosition(CPanelSide side, const STabStripDropTarget& target,
                                                   int& modelInsertIndex, GUID& group) const
{
    using Placement = STabStripDropTarget::Placement;
    modelInsertIndex = -1;
    group = GUID{};

    const int targetModelIndex = GetPanelTabModelIndex(side, target.Index);
    if (targetModelIndex >= 0)
    {
        modelInsertIndex = max(1, targetModelIndex + (target.Position == Placement::After ? 1 : 0));
        return true;
    }

    const GUID targetGroup = GetPanelTabGroupIdAt(side, target.Index);
    int first, end;
    if (!GetPanelTabGroupRange(side, targetGroup, first, end))
        return false;
    // Inserting next to a group preserves the boundary but doesn't join it.
    if (target.Position == Placement::IntoGroup)
        group = targetGroup;
    modelInsertIndex = target.Position == Placement::Before ? first : end;
    return true;
}

bool CMainWindow::ResolvePanelTabStripDrop(POINT screenPt, bool allowGroupJoin, CPanelSide& side,
                                           int& insertIndex, GUID& group) const
{
    for (CPanelSide candidate : {cpsLeft, cpsRight})
    {
        CTabWindow* strip = GetPanelTabWindow(candidate);
        if (strip != NULL && ResolvePanelTabGroupDropPosition(candidate, strip->ComputeExternalDropTarget(screenPt, allowGroupJoin),
                                                               insertIndex, group))
        {
            side = candidate;
            return true;
        }
    }
    return false;
}

bool CMainWindow::MovePanelTabToModelPosition(CPanelSide side, int sourceIndex, int insertIndex,
                                             const GUID& targetGroup)
{
    if (!Configuration.UsePanelTabs || sourceIndex <= 0)
        return false;
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (sourceIndex >= tabs.Count)
        return false;
    CFilesWindow* panel = tabs[sourceIndex];
    const GUID groupId = targetGroup;
    SPanelTabGroup* group = FindPanelTabGroup(side, groupId);
    if (panel == NULL || panel->IsTabLocked() || (!IsEqualGUID(groupId, GUID{}) && group == NULL))
        return false;

    const int boundary = GetPanelTabInsertionIndex(side, insertIndex, groupId);
    const bool moved = RotatePanelTabRange(tabs.GetData(), sourceIndex, sourceIndex + 1, boundary);
    const bool changedGroup = !IsEqualGUID(panel->GetTabGroupId(), groupId);
    if (!moved && !changedGroup)
        return true;

    if (changedGroup)
    {
        panel->SetTabGroupId(groupId);
        IdleRefreshStates = TRUE;
        if (group != NULL && panel == (side == cpsLeft ? LeftPanel : RightPanel))
            group->ActiveTabId = panel->GetHistoryTabId();
        RebuildPanelTabGroups(side);
    }
    RebuildPanelTabs(side);
    Plugins.Event(PLUGINEVENT_TABCHANGED, side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
    return true;
}

BOOL CMainWindow::PanelTabGroupMenuItemDragCallback(void* callbackContext, DWORD itemID,
                                                    DWORD targetItemID, UINT phase,
                                                    BOOL afterTarget, POINT screenPt)
{
    SPanelTabGroupMenuDragContext* context =
        static_cast<SPanelTabGroupMenuDragContext*>(callbackContext);
    if (context == NULL || context->MainWindow == NULL || context->MemberIds == NULL)
        return FALSE;
    CMainWindow* mainWindow = context->MainWindow;
    if (!IsPanelTabGroupMenuMemberCommand(context, itemID))
        return FALSE;
    ULONGLONG tabId = (*context->MemberIds)[itemID - kPanelTabGroupMenuMemberCommandBase];
    int sourceModelIndex = -1;
    CFilesWindow* sourcePanel = FindPanelTabByStableId(mainWindow, context->Side,
                                                        tabId, &sourceModelIndex);
    const bool canDrag = sourceModelIndex > 0 && sourcePanel != NULL && !sourcePanel->IsTabLocked() &&
                         IsEqualGUID(sourcePanel->GetTabGroupId(), context->GroupId);

    if (phase == MENU_POPUP_ITEM_DRAG_QUERY)
        return canDrag;

    if (phase == MENU_POPUP_ITEM_DRAG_START)
    {
        if (!canDrag)
            return FALSE;
        mainWindow->OnPanelTabDragStarted(context->Side, sourceModelIndex);
        return TRUE;
    }

    if (phase == MENU_POPUP_ITEM_DRAG_CANCEL)
    {
        mainWindow->CancelPanelTabDrag();
        return TRUE;
    }

    const bool inMenu = IsPointerInPanelTabGroupMenu(context, screenPt);
    int targetModelIndex = -1;
    bool memberDrop = false;
    if (canDrag && inMenu && IsPanelTabGroupMenuMemberCommand(context, targetItemID))
    {
        const ULONGLONG targetTabId = (*context->MemberIds)[targetItemID - kPanelTabGroupMenuMemberCommandBase];
        CFilesWindow* targetPanel = FindPanelTabByStableId(mainWindow, context->Side, targetTabId, &targetModelIndex);
        memberDrop = targetModelIndex > 0 && targetPanel != NULL &&
                     IsEqualGUID(targetPanel->GetTabGroupId(), context->GroupId);
    }

    if (phase == MENU_POPUP_ITEM_DRAG_UPDATE)
    {
        if (inMenu || !canDrag)
        {
            mainWindow->ClearPanelTabDragTargetIndicator();
            mainWindow->HidePanelTabDetachPreview();
            mainWindow->PanelTabCrossDragStoredInsertIndex = -1;
        }
        else
            mainWindow->OnPanelTabDragUpdated(context->Side, sourceModelIndex, screenPt);

        // The popup only paints a reorder marker over a live member of this group.
        return memberDrop;
    }

    if (phase == MENU_POPUP_ITEM_DRAG_DROP)
    {
        bool completed = false;
        if (memberDrop)
        {
            const int insertion = targetModelIndex + (afterTarget ? 1 : 0);
            completed = mainWindow->MovePanelTabToModelPosition(context->Side, sourceModelIndex,
                                                               insertion, context->GroupId);
        }
        else if (canDrag && !inMenu)
            completed = mainWindow->TryCompletePanelTabDrag(context->Side, sourceModelIndex, screenPt);

        mainWindow->CancelPanelTabDrag();
        return completed;
    }

    return FALSE;
}

void CMainWindow::OnPanelTabGroupChipMenuClicked(CPanelSide side, int chipIndex,
                                                 const RECT& chipRect)
{
    const SPanelTabGroup* group = GetPanelTabGroupByChipIndex(side, chipIndex);
    if (group == NULL)
        return;

    const GUID groupId = group->Id;
    CFilesWindow* represented = GetPanelTabGroupRepresentedMember(side, *group);
    std::vector<ULONGLONG> memberIds;
    POINT contextPoint = {chipRect.left, chipRect.bottom};
    CMenuPopup popup;
    SPanelTabGroupMenuDragContext dragContext = {this, side, groupId, &memberIds, &popup};
    popup.SetItemDragCallback(CMainWindow::PanelTabGroupMenuItemDragCallback, &dragContext);
    popup.UseSecondaryActionsForContextMenu(contextPoint);
    popup.SetStyle(MENU_POPUP_UPDATESTATES);
    popup.SetSelectedItemIndex(0);

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    for (int i = 0; i < tabs.Count && memberIds.size() < kPanelTabGroupMenuMaxMembers; ++i)
    {
        CFilesWindow* panel = tabs[i];
        if (panel == NULL || !IsEqualGUID(panel->GetTabGroupId(), groupId))
            continue;

        const UINT row = (UINT)memberIds.size();
        const std::string label = BuildPanelTabMenuLabel(GetPanelTabDisplayText(panel));
        MENU_ITEM_INFO mii = {};
        mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
        mii.Type = MENU_TYPE_STRING;
        mii.ID = kPanelTabGroupMenuMemberCommandBase + row;
        mii.String = const_cast<char*>(label.c_str());
        mii.State = panel == represented ? MENU_STATE_DEFAULT : 0;
        if (!popup.InsertItem(-1, TRUE, &mii))
            continue;

        memberIds.push_back(panel->GetPanelTabId());
        if (panel == represented)
            popup.SetSelectedItemIndex(row);
        if (panel->HasCustomTabColor())
            popup.SetItemColorSwatch(row, panel->GetCustomTabColor());
        popup.SetSecondaryAction(mii.ID, kPanelTabGroupMenuContextCommandBase + row,
                                 LoadStr(IDS_TBTT_CONTEXTMENU));
    }

    if (!memberIds.empty())
    {
        MENU_ITEM_INFO separator = {};
        separator.Mask = MENU_MASK_TYPE;
        separator.Type = MENU_TYPE_SEPARATOR;
        popup.InsertItem(-1, TRUE, &separator);
    }

    MENU_ITEM_INFO newTab = {};
    newTab.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
    newTab.Type = MENU_TYPE_STRING;
    newTab.ID = CM_TABGROUP_NEWTAB;
    newTab.String = LoadStr(IDS_MENU_TABGROUP_NEWTAB);
    popup.InsertItem(-1, TRUE, &newTab);

    // Keep the group button and its neighbours available as drop targets.
    DWORD command = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_SELECT | MENU_TRACK_HIDEACCEL | MENU_TRACK_VERTICAL,
                                chipRect.left, chipRect.bottom, HWindow, &chipRect);
    if (command == CM_TABGROUP_NEWTAB)
    {
        CommandNewTab(side, false, &groupId);
        return;
    }
    const bool contextAction = command >= kPanelTabGroupMenuContextCommandBase;
    if (contextAction)
        command -= kPanelTabGroupMenuContextCommandBase - kPanelTabGroupMenuMemberCommandBase;
    if (!IsPanelTabGroupMenuMemberCommand(&dragContext, command))
        return;

    const ULONGLONG panelId = memberIds[command - kPanelTabGroupMenuMemberCommandBase];
    CFilesWindow* panel = FindPanelTabByStableId(this, side, panelId);
    if (panel == NULL || !IsEqualGUID(panel->GetTabGroupId(), groupId))
        return;

    if (contextAction)
        ShowPanelTabContextMenu(side, panelId, contextPoint);
    else
        SwitchPanelTab(panel, false);
}

CFilesWindow* CMainWindow::FindPanelTabByHistoryId(const GUID& tabId) const
{
    if (IsEqualGUID(tabId, GUID{}))
        return NULL;

    for (CPanelSide side : {cpsLeft, cpsRight})
    {
        const int count = GetPanelTabCount(side);
        for (int i = 0; i < count; ++i)
        {
            CFilesWindow* panel = GetPanelTabAt(side, i);
            if (panel != NULL && IsEqualGUID(panel->GetHistoryTabId(), tabId))
                return panel;
        }
    }
    for (int i = 0; i < GetDetachedTabCount(); ++i)
    {
        CFilesWindow* panel = GetDetachedTabAt(i);
        if (panel != NULL && IsEqualGUID(panel->GetHistoryTabId(), tabId))
            return panel;
    }
    return NULL;
}

CFilesWindow* CMainWindow::ActivatePanelTabByHistoryId(const GUID& tabId)
{
    CFilesWindow* panel = FindPanelTabByHistoryId(tabId);
    if (panel == NULL || panel->HWindow == NULL || HasLockedUI())
        return NULL;

    const HWND host = GetAncestor(panel->HWindow, GA_ROOT);
    if (host == NULL || !IsWindowEnabled(host))
        return NULL;
    if (IsIconic(host))
        ShowWindow(host, SW_RESTORE);
    if (GetForegroundWindow() != host)
        SetForegroundWindow(host);

    panel = FindPanelTabByHistoryId(tabId);
    if (panel == NULL || panel->HWindow == NULL || GetAncestor(panel->HWindow, GA_ROOT) != host)
        return NULL;

    if (IsDetachedTabPanel(panel))
    {
        if (GetActivePanel() != panel || GetForegroundWindow() != host)
            return NULL;
        SetFocus(panel->GetListBoxHWND());
    }
    else
    {
        if (!DetachedPanels && IsPanelZoomed(panel->GetPanelSide() == cpsRight))
        {
            RestoreVisiblePanelRatio(BeforeZoomVisibleLeftRatio);
            panel = FindPanelTabByHistoryId(tabId);
            if (panel == NULL)
                return NULL;
        }
        SwitchPanelTab(panel);
    }
    // A detached tab's window activates its own panel. Activation can notify plugins,
    // so resolve the identity again before handing the target to the caller.
    panel = FindPanelTabByHistoryId(tabId);
    return panel == GetActivePanel() && GetForegroundWindow() == host ? panel : NULL;
}

void CMainWindow::RestorePanelTabHistoryId(CFilesWindow* panel, const GUID& tabId)
{
    if (IsEqualGUID(tabId, GUID{}) || FindPanelTabByHistoryId(tabId) != NULL)
        return;

    panel->SetHistoryTabId(tabId);
}

CWorkingDirectorySource CMainWindow::GetWorkingDirectoryTabSource(CFilesWindow* panel) const
{
    if (panel == NULL)
        return {};
    return {panel->GetHistoryTabId(), BuildTabName(panel),
            panel->HasCustomTabColor() ? panel->GetCustomTabColor() : CLR_NONE};
}

CWorkingDirectorySource CMainWindow::GetWorkingDirectoryTabSourceById(const GUID& tabId) const
{
    return GetWorkingDirectoryTabSource(FindPanelTabByHistoryId(tabId));
}

void CMainWindow::UpdatePanelTabTitle(CFilesWindow* panel)
{
    if (panel == NULL)
        return;
    if (IsDetachedTabPanel(panel))
    {
        SetWindowTitle();
        return;
    }
    CPanelSide side = panel->GetPanelSide();
    CTabWindow* tabWnd = GetPanelTabWindow(side);
    if (tabWnd == NULL || tabWnd->HWindow == NULL)
        return;
    int modelIndex = GetPanelTabIndex(side, panel);
    int displayIndex = GetPanelTabDisplayIndex(side, modelIndex);
    if (modelIndex < 0)
        return;
    if (displayIndex >= 0)
    {
        std::wstring text = GetPanelTabDisplayText(panel);
        tabWnd->SetTabText(displayIndex, text.c_str());
    }
    else
    {
        const SPanelTabGroup* group = FindPanelTabGroup(side, panel->GetTabGroupId());
        if (group != NULL && GetPanelTabGroupRepresentedMember(side, *group) == panel)
            UpdatePanelTabGroupChipTitle(side, *group);
    }
}

void CMainWindow::RefreshPanelTabLayout(bool resizePanelWindows)
{
    for (int sideIndex = 0; sideIndex < 2; ++sideIndex)
    {
        CPanelSide side = (sideIndex == 0) ? cpsLeft : cpsRight;
        CTabWindow* tabWnd = GetPanelTabWindow(side);
        if (tabWnd != NULL && tabWnd->HWindow != NULL)
            tabWnd->RefreshLayout();

        int tabCount = GetPanelTabCount(side);
        for (int i = 0; i < tabCount; ++i)
        {
            CFilesWindow* panel = GetPanelTabAt(side, i);
            if (panel != NULL)
                UpdatePanelTabTitle(panel);
        }

        if (tabWnd != NULL && tabWnd->HWindow != NULL)
        {
            RECT rc;
            GetClientRect(tabWnd->HWindow, &rc);
            SendMessage(tabWnd->HWindow, WM_SIZE, SIZE_RESTORED,
                        MAKELPARAM(rc.right, rc.bottom));
        }
    }

    if (resizePanelWindows)
    {
        auto requestLayout = [](HWND window) {
            if (window == NULL)
                return;
            RECT clientRect;
            if (!GetClientRect(window, &clientRect))
                return;
            PostMessage(window, WM_SIZE, SIZE_RESTORED,
                        MAKELPARAM(clientRect.right - clientRect.left,
                                   clientRect.bottom - clientRect.top));
        };
        requestLayout(HWindow);
        if (DetachedPanels)
            requestLayout(HRightDetachedWindow);
    }
}

void CMainWindow::UpdatePanelTabColor(CFilesWindow* panel)
{
    if (panel == NULL)
        return;
    if (!Configuration.UsePanelTabs)
        return;

    CPanelSide side = panel->GetPanelSide();
    CTabWindow* tabWnd = GetPanelTabWindow(side);
    if (tabWnd == NULL || tabWnd->HWindow == NULL)
        return;

    int modelIndex = GetPanelTabIndex(side, panel);
    int displayIndex = GetPanelTabDisplayIndex(side, modelIndex);
    if (modelIndex < 0 || displayIndex < 0)
        return;

    if (panel->HasCustomTabColor())
        tabWnd->SetTabColor(displayIndex, panel->GetCustomTabColor());
    else
        tabWnd->ClearTabColor(displayIndex);
}

void CMainWindow::ReloadPanelToolBars(CPanelSide side, HWND exceptToolBar)
{
    // Every tab owns a separate toolbar window, but toolbar configuration is shared per side.
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    CFilesWindow* active = side == cpsLeft ? LeftPanel : RightPanel;
    const char* configuration = side == cpsLeft ? Configuration.LeftToolBar : Configuration.RightToolBar;
    for (int i = 0; i < tabs.Count; i++)
    {
        CStatusWindow* directoryLine = tabs[i]->DirectoryLine;
        if (directoryLine == NULL || directoryLine->ToolBar == NULL ||
            directoryLine->ToolBar->HWindow == exceptToolBar)
            continue;

        // Loading removes and reinserts buttons one by one. Suppress redraw instead of hiding
        // the window, because hiding a visible toolbar would expose the directory line beneath it.
        HWND toolBar = directoryLine->ToolBar->HWindow;
        if (toolBar != NULL)
            SendMessage(toolBar, WM_SETREDRAW, FALSE, 0);
        directoryLine->ToolBar->Load(configuration);
        directoryLine->LayoutWindow();
        if (toolBar != NULL)
        {
            SendMessage(toolBar, WM_SETREDRAW, TRUE, 0);
            if (tabs[i] == active)
                RedrawWindow(toolBar, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
        }
    }
}

void CMainWindow::UpdatePanelTabVisibility(CPanelSide side)
{
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    CFilesWindow* active = (side == cpsLeft) ? LeftPanel : RightPanel;
    CTabWindow* tabWnd = GetPanelTabWindow(side);
    for (int i = 0; i < tabs.Count; i++)
    {
        CFilesWindow* panel = tabs[i];
        if (panel->HWindow == NULL)
            continue;
        BOOL show = (panel == active);
        SetPanelTabVisible(panel, show);
        if ((side == cpsLeft || (DetachedPanels && side == cpsRight)) && !show)
        {
            // Keep per-tab tree-view windows allocated so switching tabs can prepare the next
            // tree before replacing the currently visible one. Destroying them here exposes a
            // blank strip (or the full pinned tree width) between layouts.
            panel->TreeViewActive = FALSE;
            if (panel->HTreeView != NULL)
                ShowWindow(panel->HTreeView, SW_HIDE);
            if (panel->HTreeHeader != NULL)
                ShowWindow(panel->HTreeHeader, SW_HIDE);
            if (panel->HTreeSplit != NULL)
                ShowWindow(panel->HTreeSplit, SW_HIDE);
        }
        if (show)
            panel->NeedsRefreshOnActivation = FALSE;
        else if (panel->Is(ptDisk) || panel->Is(ptZIPArchive))
            panel->NeedsRefreshOnActivation = TRUE;
    }
    if (tabWnd != NULL && tabWnd->HWindow != NULL)
    {
        BOOL hasTabs = tabs.Count > 0 && Configuration.UsePanelTabs;
        ShowWindow(tabWnd->HWindow, hasTabs ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
}

void CMainWindow::RebuildPanelTabs(CPanelSide side)
{
    auto& display = (side == cpsLeft) ? LeftTabDisplayMap : RightTabDisplayMap;
    display.clear();
    CTabWindow* tabWnd = GetPanelTabWindow(side);
    if (tabWnd == NULL || tabWnd->HWindow == NULL)
        return;
    tabWnd->RemoveAllTabs();
    EnsurePanelTabGroups(side);
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);

    // Preserve model order: every standalone tab and every contiguous group
    // occupies one position in the bar.
    for (int i = 0; i < tabs.Count;)
    {
        CFilesWindow* panel = tabs[i];
        const SPanelTabGroup* group = FindPanelTabGroup(side, panel->GetTabGroupId());
        const int displayIndex = (int)display.size();
        if (group != NULL)
        {
            const std::wstring text = BuildPanelTabGroupChipText(side, *group);
            if (tabWnd->AddTab(displayIndex, text.c_str(), CTabWindow::GroupChipParam) >= 0)
            {
                display.push_back({-1, group->Id});
                if (group->HasColor)
                    tabWnd->SetTabColor(displayIndex, group->Color);
            }
            do
                ++i;
            while (i < tabs.Count && IsEqualGUID(tabs[i]->GetTabGroupId(), group->Id));
        }
        else
        {
            const std::wstring text = GetPanelTabDisplayText(panel);
            if (tabWnd->AddTab(displayIndex, text.c_str(), (LPARAM)panel) >= 0)
            {
                display.push_back({i, GUID{}});
                UpdatePanelTabColor(panel);
            }
            ++i;
        }
    }

    // Select the active panel's tab (find its display position).
    CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
    int sel = -1;
    if (current != NULL)
    {
        int modelIndex = GetPanelTabIndex(side, current);
        if (modelIndex >= 0)
            sel = IsEqualGUID(current->GetTabGroupId(), GUID{}) ? GetPanelTabDisplayIndex(side, modelIndex)
                                                              : GetPanelTabGroupChipDisplayIndex(side, current->GetTabGroupId());
    }
    if (sel < 0 && !display.empty())
        sel = 0;
    if (sel >= 0)
        tabWnd->SetCurSel(sel);
    UpdatePanelTabVisibility(side);
    // SetCurSel may run before the tab strip has its final width/overflow
    // control. Re-assert visibility after ShowWindow so an active overflow tab
    // is fully scrolled into view on startup/rebuild.
    tabWnd->EnsureSelectedTabVisible();
}

void CMainWindow::OnPanelTabSelected(CPanelSide side, int index)
{
    if (!Configuration.UsePanelTabs)
    {
        UpdatePanelTabVisibility(side);
        return;
    }
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    // The tab control reports a display index; translate it to a model index
    // (group chips are filtered out before this call).
    index = GetPanelTabModelIndex(side, index);
    if (index < 0 || index >= tabs.Count)
    {
        UpdatePanelTabVisibility(side);
        return;
    }
    CFilesWindow* panel = tabs[index];
    if (panel != NULL)
        // A direct tab-control selection exposes the panel immediately.  Finish
        // its refresh before returning so the newly visible tab cannot retain
        // the previous tab's listing until another message-loop turn.
        SwitchPanelTab(panel, false);
}

void CMainWindow::OnPanelTabContextMenu(CPanelSide side, int index, const POINT& screenPt)
{
    CFilesWindow* panel = GetPanelTabAt(side, GetPanelTabModelIndex(side, index));
    if (panel != NULL)
        ShowPanelTabContextMenu(side, panel->GetPanelTabId(), screenPt);
}

void CMainWindow::ShowPanelTabContextMenu(CPanelSide side, ULONGLONG tabId, const POINT& screenPt)
{
    if (!Configuration.UsePanelTabs)
        return;
    int index = -1;
    CFilesWindow* targetPanel = FindPanelTabByStableId(this, side, tabId, &index);
    if (targetPanel == NULL)
        return;
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    UINT newCmd, closeCmd, closeAllCmd, closeExceptThisCmd, nextCmd, prevCmd;
    UINT colorCmd, clearCmd;
    UINT prefixCmd, clearPrefixCmd;
    UINT duplicateSameCmd, duplicateOtherCmd, moveCmd;
    UINT reopenCmd, lockCmd, unlockCmd;
    UINT newText, closeText, closeAllText, closeExceptThisText, nextText, prevText;
    UINT reopenText, lockText, unlockText;
    UINT colorText, clearText;
    UINT prefixText, clearPrefixText;
    UINT duplicateSameText, duplicateOtherText, moveText;
    if (side == cpsLeft)
    {
        newCmd = CM_LEFT_NEWTAB;
        closeCmd = CM_LEFT_CLOSETAB;
        closeAllCmd = CM_LEFT_CLOSEALLBUTDEFAULT;
        closeExceptThisCmd = CM_LEFT_CLOSEALLEXCEPTTHISANDDEFAULT;
        nextCmd = CM_LEFT_NEXTTAB;
        prevCmd = CM_LEFT_PREVTAB;
        colorCmd = CM_LEFT_SETTABCOLOR;
        clearCmd = CM_LEFT_CLEARTABCOLOR;
        prefixCmd = CM_LEFT_SETTABPREFIX;
        clearPrefixCmd = CM_LEFT_CLEARTABPREFIX;
        duplicateSameCmd = CM_LEFT_DUPLICATETAB;
        duplicateOtherCmd = CM_LEFT_DUPLICATETABTORIGHT;
        moveCmd = CM_LEFT_MOVETABTORIGHT;
        reopenCmd = CM_LEFT_REOPENTAB;
        lockCmd = CM_LEFT_LOCKTAB;
        unlockCmd = CM_LEFT_UNLOCKTAB;
        newText = IDS_MENU_LEFT_NEWTAB;
        closeText = IDS_MENU_LEFT_CLOSETAB;
        closeAllText = IDS_MENU_LEFT_CLOSEALLEXCEPTDEFAULT;
        closeExceptThisText = IDS_MENU_LEFT_CLOSEALLEXCEPTTHISANDDEFAULT;
        nextText = IDS_MENU_LEFT_NEXTTAB;
        prevText = IDS_MENU_LEFT_PREVTAB;
        colorText = IDS_MENU_LEFT_SETTABCOLOR;
        clearText = IDS_MENU_LEFT_CLEARTABCOLOR;
        prefixText = IDS_MENU_LEFT_SETTABPREFIX;
        clearPrefixText = IDS_MENU_LEFT_CLEARTABPREFIX;
        duplicateSameText = IDS_MENU_LEFT_DUPLICATETAB;
        duplicateOtherText = IDS_MENU_LEFT_DUPLICATETABRIGHT;
        moveText = IDS_MENU_LEFT_MOVETABTORIGHT;
        reopenText = IDS_MENU_LEFT_REOPENTAB;
        lockText = IDS_MENU_LEFT_LOCKTAB;
        unlockText = IDS_MENU_LEFT_UNLOCKTAB;
    }
    else
    {
        newCmd = CM_RIGHT_NEWTAB;
        closeCmd = CM_RIGHT_CLOSETAB;
        closeAllCmd = CM_RIGHT_CLOSEALLBUTDEFAULT;
        closeExceptThisCmd = CM_RIGHT_CLOSEALLEXCEPTTHISANDDEFAULT;
        nextCmd = CM_RIGHT_NEXTTAB;
        prevCmd = CM_RIGHT_PREVTAB;
        colorCmd = CM_RIGHT_SETTABCOLOR;
        clearCmd = CM_RIGHT_CLEARTABCOLOR;
        prefixCmd = CM_RIGHT_SETTABPREFIX;
        clearPrefixCmd = CM_RIGHT_CLEARTABPREFIX;
        duplicateSameCmd = CM_RIGHT_DUPLICATETAB;
        duplicateOtherCmd = CM_RIGHT_DUPLICATETABTOLEFT;
        moveCmd = CM_RIGHT_MOVETABTOLEFT;
        reopenCmd = CM_RIGHT_REOPENTAB;
        lockCmd = CM_RIGHT_LOCKTAB;
        unlockCmd = CM_RIGHT_UNLOCKTAB;
        newText = IDS_MENU_RIGHT_NEWTAB;
        closeText = IDS_MENU_RIGHT_CLOSETAB;
        closeAllText = IDS_MENU_RIGHT_CLOSEALLEXCEPTDEFAULT;
        closeExceptThisText = IDS_MENU_RIGHT_CLOSEALLEXCEPTTHISANDDEFAULT;
        nextText = IDS_MENU_RIGHT_NEXTTAB;
        prevText = IDS_MENU_RIGHT_PREVTAB;
        colorText = IDS_MENU_RIGHT_SETTABCOLOR;
        clearText = IDS_MENU_RIGHT_CLEARTABCOLOR;
        prefixText = IDS_MENU_RIGHT_SETTABPREFIX;
        clearPrefixText = IDS_MENU_RIGHT_CLEARTABPREFIX;
        duplicateSameText = IDS_MENU_RIGHT_DUPLICATETAB;
        duplicateOtherText = IDS_MENU_RIGHT_DUPLICATETABTOLEFT;
        moveText = IDS_MENU_RIGHT_MOVETABTOLEFT;
        reopenText = IDS_MENU_RIGHT_REOPENTAB;
        lockText = IDS_MENU_RIGHT_LOCKTAB;
        unlockText = IDS_MENU_RIGHT_UNLOCKTAB;
    }

    CMenuPopup popup;
    popup.SetStyle(MENU_POPUP_UPDATESTATES);
    popup.SetImageList(HGrayToolBarImageList);
    popup.SetHotImageList(HHotToolBarImageList);

    auto appendMenuItem = [&](UINT id, UINT textResID, int imageIndex, BOOL enabled) {
        MENU_ITEM_INFO mii;
        ZeroMemory(&mii, sizeof(mii));
        mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
        if (imageIndex >= 0)
        {
            mii.Mask |= MENU_MASK_IMAGEINDEX;
            mii.ImageIndex = imageIndex;
        }
        mii.Type = MENU_TYPE_STRING;
        mii.ID = id;
        mii.String = const_cast<char*>(LoadStr(textResID));
        mii.State = enabled ? 0 : MENU_STATE_GRAYED;
        popup.InsertItem(-1, TRUE, &mii);
    };

    auto appendSeparator = [&]() {
        MENU_ITEM_INFO mii;
        ZeroMemory(&mii, sizeof(mii));
        mii.Mask = MENU_MASK_TYPE;
        mii.Type = MENU_TYPE_SEPARATOR;
        popup.InsertItem(-1, TRUE, &mii);
    };

    if (FindPanelTabGroup(side, targetPanel->GetTabGroupId()) != NULL)
        appendMenuItem(CM_TABGROUP_NEWTAB, IDS_MENU_TABGROUP_NEWTAB, IDX_TB_TABSNEW, TRUE);
    else
        appendMenuItem(newCmd, newText, IDX_TB_TABSNEW, TRUE);

    BOOL canClose = (index > 0 && targetPanel != NULL && !targetPanel->IsTabLocked() && !targetPanel->FilesActionInProgress);
    appendMenuItem(closeCmd, closeText, IDX_TB_TABSCLOSE, canClose);

    int tabCount = GetPanelTabCount(side);
    BOOL canCloseAll = FALSE;
    BOOL canCloseExceptThis = FALSE;
    if (tabCount > 1)
    {
        for (int i = 1; i < tabCount; ++i)
        {
            CFilesWindow* candidate = tabs[i];
            if (candidate == NULL || candidate->IsTabLocked() || candidate->FilesActionInProgress)
                continue;
            canCloseAll = TRUE;
            if (index <= 0 || i != index)
                canCloseExceptThis = TRUE;
        }
    }
    appendMenuItem(closeExceptThisCmd, closeExceptThisText, -1, canCloseExceptThis);
    appendMenuItem(closeAllCmd, closeAllText, -1, canCloseAll);

    appendSeparator();

    BOOL tabSettingsEditable = targetPanel != NULL &&
                              (!targetPanel->IsTabLocked() || targetPanel->HasProjectWorkspace());
    BOOL canSetColor = (index >= 0 && index < tabs.Count && tabSettingsEditable);
    BOOL hasCustomColor = (targetPanel != NULL && targetPanel->HasCustomTabColor() && tabSettingsEditable);
    BOOL canSetPrefix = tabSettingsEditable;
    BOOL hasCustomPrefix = (targetPanel != NULL && targetPanel->HasCustomTabPrefix() && tabSettingsEditable);
    appendMenuItem(colorCmd, colorText, -1, canSetColor);
    appendMenuItem(clearCmd, clearText, -1, hasCustomColor);

    appendMenuItem(prefixCmd, prefixText, -1, canSetPrefix);
    appendMenuItem(clearPrefixCmd, clearPrefixText, -1, hasCustomPrefix);

    if (targetPanel != NULL && (targetPanel->Is(ptDisk) || targetPanel->HasProjectWorkspace()))
    {
        appendSeparator();
        if (targetPanel->Is(ptDisk))
            appendMenuItem(CM_TAB_SET_PROJECT_WORKSPACE,
                           targetPanel->HasProjectWorkspace() ? IDS_MENU_TAB_PROJECT_ROOT_HERE : IDS_MENU_TAB_PROJECT_SET,
                           -1, TRUE);
        if (targetPanel->HasProjectWorkspace())
        {
            appendMenuItem(CM_TAB_GO_TO_PROJECT_ROOT, IDS_MENU_TAB_PROJECT_GO_ROOT, -1, TRUE);
            appendMenuItem(CM_TAB_TOGGLE_PROJECT_RESTRICTION,
                           targetPanel->IsProjectWorkspaceRestricted() ? IDS_MENU_TAB_PROJECT_RELAX : IDS_MENU_TAB_PROJECT_RESTRICT,
                           -1, TRUE);
            appendMenuItem(CM_TAB_CLEAR_PROJECT_WORKSPACE, IDS_MENU_TAB_PROJECT_CLEAR, -1, TRUE);
        }
    }

    std::vector<GUID> addToGroups;
    // Stackable-tab group actions (coexist with project-workspace tabs).
    if (targetPanel != NULL && index > 0 && !targetPanel->IsTabLocked())
    {
        appendSeparator();
        appendMenuItem(CM_TABGROUP_CREATE, IDS_MENU_TABGROUP_CREATE, -1, TRUE);
        const std::vector<SPanelTabGroup>& groups = GetPanelTabGroups(side);
        const SPanelTabGroup* currentGroup = GetPanelTabGroupForPanel(side, targetPanel);
        int visibleGroupNumber = 0;
        for (int g = 1; g < (int)groups.size() && addToGroups.size() < 63; ++g)
        {
            int first, end;
            if (!GetPanelTabGroupRange(side, groups[g].Id, first, end))
                continue;
            ++visibleGroupNumber;
            if (currentGroup != NULL && IsEqualGUID(currentGroup->Id, groups[g].Id))
                continue;
            MENU_ITEM_INFO mii;
            ZeroMemory(&mii, sizeof(mii));
            mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
            mii.Type = MENU_TYPE_STRING;
            mii.ID = CM_TABGROUP_ADD_TO_BASE + 1 + (UINT)addToGroups.size();
            std::wstring label = groups[g].Name.empty()
                ? L"(" + std::to_wstring(visibleGroupNumber) + L")"
                : groups[g].Name;
            std::string utf8 = BuildPanelTabMenuLabel(label);
            mii.String = const_cast<char*>(utf8.c_str());
            mii.State = 0;
            if (popup.InsertItem(-1, TRUE, &mii))
                addToGroups.push_back(groups[g].Id);
        }
        if (currentGroup != NULL && !IsEqualGUID(currentGroup->Id, GUID{}))
            appendMenuItem(CM_TABGROUP_REMOVE, IDS_MENU_TABGROUP_REMOVE, -1, TRUE);
    }

    appendSeparator();

    BOOL canDuplicateSame = index >= 0 && index < tabs.Count;
    BOOL canDuplicateOther = canDuplicateSame;
    BOOL canMove = (index > 0 && index < tabs.Count && targetPanel != NULL && !targetPanel->IsTabLocked());
    BOOL canReopen = HasClosedTab(side);
    BOOL canLock = (index > 0 && targetPanel != NULL && !targetPanel->IsTabLocked());
    BOOL canUnlock = (index > 0 && targetPanel != NULL && targetPanel->IsTabLocked());
    appendMenuItem(duplicateSameCmd, duplicateSameText, IDX_TB_TABSDUPLICATE, canDuplicateSame);
    appendMenuItem(reopenCmd, reopenText, -1, canReopen);
    appendMenuItem(lockCmd, lockText, -1, canLock);
    appendMenuItem(unlockCmd, unlockText, -1, canUnlock);
    appendMenuItem(duplicateOtherCmd, duplicateOtherText, IDX_TB_TABSDUPLICATE, canDuplicateOther);
    appendMenuItem(moveCmd, moveText, -1, canMove);
    appendMenuItem(CM_DETACHTAB, IDS_MENU_DETACH_TAB, -1,
                   canMove);

    appendSeparator();

    BOOL canNavigate = GetPanelTabCount(side) > 1;
    appendMenuItem(nextCmd, nextText, IDX_TB_TABSNEXT, canNavigate);
    appendMenuItem(prevCmd, prevText, IDX_TB_TABSPREV, canNavigate);

    DWORD command = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON | MENU_TRACK_HIDEACCEL,
                                screenPt.x, screenPt.y, HWindow, NULL);

    if (command == 0)
        return;

    // Either popup can dispatch messages while tracking. Resolve the chosen tab
    // again instead of using a panel pointer or index captured before Track.
    targetPanel = FindPanelTabByStableId(this, side, tabId, &index);
    if (targetPanel == NULL)
        return;

    if (targetPanel != NULL && command == CM_TAB_SET_PROJECT_WORKSPACE)
    {
        CommandSetPanelProjectWorkspace(targetPanel);
        return;
    }
    if (targetPanel != NULL && command == CM_TAB_TOGGLE_PROJECT_RESTRICTION)
    {
        CommandTogglePanelProjectWorkspaceRestriction(targetPanel);
        return;
    }
    if (targetPanel != NULL && command == CM_TAB_CLEAR_PROJECT_WORKSPACE)
    {
        CommandClearPanelProjectWorkspace(targetPanel);
        return;
    }
    if (command == CM_TAB_GO_TO_PROJECT_ROOT)
    {
        CommandGoToPanelProjectRoot(side, tabId);
        return;
    }
    if (command == CM_TABGROUP_NEWTAB)
    {
        const GUID groupId = targetPanel->GetTabGroupId();
        CommandNewTab(side, false, &groupId, tabId);
        return;
    }

    if (targetPanel != NULL && command == CM_TABGROUP_CREATE)
    {
        CommandCreateTabGroup(side, index);
        return;
    }
    if (targetPanel != NULL && command == CM_TABGROUP_REMOVE)
    {
        RemovePanelTabFromGroup(side, targetPanel);
        return;
    }
    if (command > CM_TABGROUP_ADD_TO_BASE &&
        command <= CM_TABGROUP_ADD_TO_BASE + addToGroups.size())
    {
        AssignPanelTabToGroup(side, targetPanel, addToGroups[command - CM_TABGROUP_ADD_TO_BASE - 1]);
        return;
    }

    if (command == CM_DETACHTAB || command == moveCmd)
    {
        // This function runs inside the tab control's NM_RCLICK notification.
        // Removing or moving the clicked item before the notification unwinds
        // makes the control finish the same right-click over the newly empty
        // bar and open the new-tab-area menu.  Preserve the stable tab ID and
        // execute the mutation from the main message loop instead.
        if (targetPanel != NULL)
        {
            PendingPanelTabContextCommand = command;
            PendingPanelTabContextTabId = targetPanel->GetPanelTabId();
            PendingPanelTabContextSide = side;
            if (!PostMessage(HWindow, WM_USER_PANELTAB_CONTEXTCOMMAND, 0, 0))
            {
                PendingPanelTabContextCommand = 0;
                PendingPanelTabContextTabId = 0;
                TRACE_E("Unable to post deferred panel-tab context command");
            }
        }
        return;
    }

    switch (command)
    {
    case CM_LEFT_NEWTAB:
    case CM_RIGHT_NEWTAB:
        if (index >= 0 && index < tabs.Count)
            SwitchPanelTab(tabs[index]);
        CommandNewTab(side);
        break;

    case CM_LEFT_CLOSETAB:
    case CM_RIGHT_CLOSETAB:
        ClosePanelTab(targetPanel);
        break;

    case CM_LEFT_CLOSEALLEXCEPTTHISANDDEFAULT:
    case CM_RIGHT_CLOSEALLEXCEPTTHISANDDEFAULT:
        if (index >= 0 && index < tabs.Count)
            SwitchPanelTab(tabs[index]);
        CommandCloseAllTabsExceptThisAndDefault(side, targetPanel);
        break;

    case CM_LEFT_CLOSEALLBUTDEFAULT:
    case CM_RIGHT_CLOSEALLBUTDEFAULT:
        if (index >= 0 && index < tabs.Count)
            SwitchPanelTab(tabs[index]);
        CommandCloseAllTabsExceptDefault(side);
        break;

    case CM_LEFT_NEXTTAB:
    case CM_RIGHT_NEXTTAB:
        if (index >= 0 && index < tabs.Count)
            SwitchPanelTab(tabs[index]);
        CommandNextTab(side);
        break;

    case CM_LEFT_PREVTAB:
    case CM_RIGHT_PREVTAB:
        if (index >= 0 && index < tabs.Count)
            SwitchPanelTab(tabs[index]);
        CommandPrevTab(side);
        break;

    case CM_LEFT_SETTABCOLOR:
    case CM_RIGHT_SETTABCOLOR:
        CommandSetPanelTabColor(targetPanel);
        break;

    case CM_LEFT_CLEARTABCOLOR:
    case CM_RIGHT_CLEARTABCOLOR:
        CommandClearPanelTabColor(targetPanel);
        break;

    case CM_LEFT_SETTABPREFIX:
    case CM_RIGHT_SETTABPREFIX:
        CommandSetPanelTabPrefix(targetPanel);
        break;

    case CM_LEFT_CLEARTABPREFIX:
    case CM_RIGHT_CLEARTABPREFIX:
        CommandClearPanelTabPrefix(targetPanel);
        break;

    case CM_LEFT_DUPLICATETAB:
    case CM_RIGHT_DUPLICATETAB:
        CommandDuplicateTab(side, index);
        break;

    case CM_LEFT_REOPENTAB:
    case CM_RIGHT_REOPENTAB:
        CommandReopenClosedTab(side);
        break;

    case CM_LEFT_LOCKTAB:
    case CM_RIGHT_LOCKTAB:
        CommandLockTab(targetPanel);
        break;

    case CM_LEFT_UNLOCKTAB:
    case CM_RIGHT_UNLOCKTAB:
        CommandUnlockTab(targetPanel);
        break;

    case CM_LEFT_DUPLICATETABTORIGHT:
    case CM_RIGHT_DUPLICATETABTOLEFT:
        CommandDuplicateTabToOtherSide(side, index);
        break;

    }
}

void CMainWindow::OnPanelTabNewTabAreaContextMenu(CPanelSide side, const POINT& screenPt)
{
    if (!Configuration.UsePanelTabs)
        return;

    UINT newCmd, reopenCmd;
    UINT newText, reopenText;
    if (side == cpsLeft)
    {
        newCmd = CM_LEFT_NEWTAB;
        reopenCmd = CM_LEFT_REOPENTAB;
        newText = IDS_MENU_LEFT_NEWTAB;
        reopenText = IDS_MENU_LEFT_REOPENTAB;
    }
    else
    {
        newCmd = CM_RIGHT_NEWTAB;
        reopenCmd = CM_RIGHT_REOPENTAB;
        newText = IDS_MENU_RIGHT_NEWTAB;
        reopenText = IDS_MENU_RIGHT_REOPENTAB;
    }

    CMenuPopup popup;
    popup.SetStyle(MENU_POPUP_UPDATESTATES);
    popup.SetImageList(HGrayToolBarImageList);
    popup.SetHotImageList(HHotToolBarImageList);

    MENU_ITEM_INFO mii;
    ZeroMemory(&mii, sizeof(mii));
    mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE | MENU_MASK_IMAGEINDEX;
    mii.Type = MENU_TYPE_STRING;
    mii.ID = newCmd;
    mii.String = const_cast<char*>(LoadStr(newText));
    mii.ImageIndex = IDX_TB_TABSNEW;
    mii.State = 0;
    popup.InsertItem(-1, TRUE, &mii);

    ZeroMemory(&mii, sizeof(mii));
    mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
    mii.Type = MENU_TYPE_STRING;
    mii.ID = reopenCmd;
    mii.String = const_cast<char*>(LoadStr(reopenText));
    mii.State = HasClosedTab(side) ? 0 : MENU_STATE_GRAYED;
    popup.InsertItem(-1, TRUE, &mii);

    DWORD command = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON | MENU_TRACK_HIDEACCEL,
                                screenPt.x, screenPt.y, HWindow, NULL);

    if (command == 0)
        return;

    switch (command)
    {
    case CM_LEFT_NEWTAB:
    case CM_RIGHT_NEWTAB:
        CommandNewTab(side);
        break;

    case CM_LEFT_REOPENTAB:
    case CM_RIGHT_REOPENTAB:
        CommandReopenClosedTab(side);
        break;
    }
}

void CMainWindow::OnPanelTabDragStarted(CPanelSide side, int index)
{
    if (!Configuration.UsePanelTabs)
        return;

    CancelPanelTabDrag();
    PanelTabCrossDragActive = true;
    PanelTabCrossDragSourceSide = side;
    PanelTabCrossDragSourceIndex = index;
}

void CMainWindow::OnPanelTabDragUpdated(CPanelSide side, int index, POINT screenPt)
{
    if (!PanelTabCrossDragActive || side != PanelTabCrossDragSourceSide || index != PanelTabCrossDragSourceIndex)
        return;

    using Placement = STabStripDropTarget::Placement;
    const bool allowGroupJoin = index > 0;
    bool overStrip = false;
    for (CPanelSide candidate : {cpsLeft, cpsRight})
    {
        CTabWindow* strip = GetPanelTabWindow(candidate);
        if (strip == NULL)
            continue;
        const STabStripDropTarget target = strip->ComputeExternalDropTarget(screenPt, allowGroupJoin);
        strip->UpdateExternalDragFeedback(target, screenPt);
        if (target.Index < 0)
            continue;
        overStrip = true;

        // Only a live drop may join a group. Remember an ordinary insertion
        // boundary for the existing single-tab drop into the opposite panel.
        PanelTabCrossDragStoredInsertIndex = -1;
        if (allowGroupJoin && candidate != side && target.Position != Placement::IntoGroup)
        {
            GUID ignoredGroup;
            ResolvePanelTabGroupDropPosition(candidate, target, PanelTabCrossDragStoredInsertIndex, ignoredGroup);
        }
    }

    CFilesWindow* panel = allowGroupJoin ? GetPanelTabAt(side, index) : NULL;
    if (!overStrip && panel != NULL && !panel->IsTabLocked() && !IsPointInPanelTabDragWindow(screenPt))
        ShowPanelTabDetachPreview(screenPt);
    else
        HidePanelTabDetachPreview();
}

bool CMainWindow::IsPointInPanelTabDragWindow(POINT screenPt) const
{
    auto contains = [screenPt](HWND hwnd) {
        RECT r;
        return hwnd != NULL && IsWindowVisible(hwnd) && GetWindowRect(hwnd, &r) && PtInRect(&r, screenPt);
    };
    if (contains(HWindow) || contains(HRightDetachedWindow))
        return true;
    for (int i = 0; i < GetDetachedTabCount(); ++i)
    {
        const CDetachedTabInfo* info = FindDetachedTab(GetDetachedTabAt(i));
        if (info != NULL && contains(info->HWindow))
            return true;
    }
    return false;
}

bool CMainWindow::TryCompletePanelTabDrag(CPanelSide side, int index, POINT screenPt)
{
    CFilesWindow* panel = GetPanelTabAt(side, index);
    if (!Configuration.UsePanelTabs || index <= 0 || panel == NULL || panel->IsTabLocked())
        return false;
    HidePanelTabDetachPreview();
    ClearPanelTabDragTargetIndicator();

    CPanelSide targetSide;
    int insertIndex;
    GUID dropGroup;
    if (ResolvePanelTabStripDrop(screenPt, true, targetSide, insertIndex, dropGroup))
    {
        if (side == targetSide)
            return MovePanelTabToModelPosition(side, index, insertIndex, dropGroup);
        return CommandMoveTabToOtherSide(side, index, insertIndex, &dropGroup) >= 0;
    }

    // A release outside our windows detaches the tab regardless of anything
    // hovered earlier in the drag.
    if (!IsPointInPanelTabDragWindow(screenPt))
        return DetachPanelTab(panel, &screenPt) != FALSE;

    targetSide = side == cpsLeft ? cpsRight : cpsLeft;
    CTabWindow* sourceTabWnd = GetPanelTabWindow(side);
    CTabWindow* targetTabWnd = GetPanelTabWindow(targetSide);
    if (targetTabWnd == NULL || targetTabWnd->HWindow == NULL ||
        targetTabWnd->IsPointOverStrip(screenPt) || (sourceTabWnd != NULL && sourceTabWnd->IsPointOverStrip(screenPt)))
        return false;

    bool pointerOnTargetSide = false;
    RECT targetRect;
    if (GetWindowRect(targetTabWnd->HWindow, &targetRect))
    {
        InflateRect(&targetRect, EnvFontCharHeight * 2, max(12, EnvFontCharHeight));
        pointerOnTargetSide = PtInRect(&targetRect, screenPt) != FALSE;
    }

    if (!pointerOnTargetSide && HWindow != NULL)
    {
        POINT clientPt = screenPt;
        if (ScreenToClient(HWindow, &clientPt))
        {
            RECT splitRect;
            GetSplitRect(splitRect);
            if (targetSide == cpsRight)
                pointerOnTargetSide = (clientPt.x >= splitRect.right);
            else
                pointerOnTargetSide = (clientPt.x <= splitRect.left);
        }
    }

    if (!pointerOnTargetSide)
        return false;
    const bool usesCrossDragState = PanelTabCrossDragActive && side == PanelTabCrossDragSourceSide &&
                                    index == PanelTabCrossDragSourceIndex;
    const GUID standalone = {};
    return CommandMoveTabToOtherSide(side, index, usesCrossDragState ? PanelTabCrossDragStoredInsertIndex : -1,
                                     &standalone) >= 0;
}

bool CMainWindow::CanMovePanelTabGroup(CPanelSide side, const GUID& groupId) const
{
    const SPanelTabGroup* group = FindPanelTabGroup(side, groupId);
    if (group == NULL)
        return false;

    SPanelTabGroupState state;
    GetPanelTabGroupRepresentedMember(side, *group, &state);
    return state.MemberCount != 0 && state.LockedCount == 0;
}

bool CMainWindow::TryCompletePanelTabGroupDrag(CPanelSide side, const GUID& groupId, POINT screenPt)
{
    if (!Configuration.UsePanelTabs || !CanMovePanelTabGroup(side, groupId))
        return false;
    ClearPanelTabDragTargetIndicator();

    int first, end;
    const SPanelTabGroup* group = FindPanelTabGroup(side, groupId);
    if (group == NULL || !GetPanelTabGroupRange(side, groupId, first, end))
        return false;

    // Moving a group always inserts it beside a button, including other groups.
    CPanelSide targetSide;
    int insertIndex;
    GUID ignoredGroup;
    if (!ResolvePanelTabStripDrop(screenPt, false, targetSide, insertIndex, ignoredGroup))
        return false;
    if (targetSide == side)
    {
        TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
        if (!tabs.IsGood())
            return false;
        if (RotatePanelTabRange(tabs.GetData(), first, end, insertIndex))
        {
            RebuildPanelTabs(side);
            Plugins.Event(PLUGINEVENT_TABCHANGED, side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
        }
        return true;
    }

    // A single-tab context move may have created a group with the same id on
    // the other side. Keep the whole group separate in that case.
    GUID destinationId = groupId;
    if (FindPanelTabGroup(targetSide, destinationId) != NULL && FAILED(CoCreateGuid(&destinationId)))
        return false;
    CFilesWindow* representative = GetPanelTabGroupRepresentedMember(side, *group);
    return TransferPanelTabRange(side, first, end - first, insertIndex, destinationId, group, representative) >= 0;
}

void CMainWindow::CancelPanelTabDrag()
{
    HidePanelTabDetachPreview();
    if (!PanelTabCrossDragActive)
        return;
    ClearPanelTabDragTargetIndicator();
    PanelTabCrossDragActive = false;
    PanelTabCrossDragSourceIndex = -1;
    PanelTabCrossDragStoredInsertIndex = -1;
}

void CMainWindow::ClearPanelTabDragTargetIndicator()
{
    for (CPanelSide side : {cpsLeft, cpsRight})
    {
        CTabWindow* strip = GetPanelTabWindow(side);
        if (strip != NULL)
            strip->ClearExternalDragFeedback();
    }
}

void CMainWindow::CommandNewTab(CPanelSide side, bool addAtEnd, const GUID* targetGroup,
                               ULONGLONG sourceTabId)
{
    if (!Configuration.UsePanelTabs)
        return;
    SPanelTabGroup* requestedGroup = NULL;
    GUID requestedGroupId = GUID{};
    if (targetGroup != NULL)
    {
        requestedGroup = FindPanelTabGroup(side, *targetGroup);
        if (requestedGroup == NULL || IsEqualGUID(requestedGroup->Id, GUID{}))
            return;
        requestedGroupId = requestedGroup->Id;
    }

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    int insertIndex;
    CFilesWindow* active = side == cpsLeft ? LeftPanel : RightPanel;
    const ULONGLONG activeId = active != NULL ? active->GetPanelTabId() : 0;
    CFilesWindow* source = active;
    if (requestedGroup != NULL)
    {
        // Create after the group's last member in model order, using the group's
        // remembered active member as the source location when available.
        int first;
        if (!GetPanelTabGroupRange(side, requestedGroupId, first, insertIndex))
            return;
        source = sourceTabId != 0 ? FindPanelTabByStableId(this, side, sourceTabId)
                                  : GetPanelTabGroupRepresentedMember(side, *requestedGroup);
        if (source == NULL || !IsEqualGUID(source->GetTabGroupId(), requestedGroupId))
            return;
    }
    else if (addAtEnd)
    {
        insertIndex = tabs.Count;
    }
    else
    {
        insertIndex = GetPanelTabIndex(side, side == cpsLeft ? LeftPanel : RightPanel);
        if (insertIndex < 0)
            insertIndex = tabs.Count;
        else
            insertIndex++;
    }

    const int templateIndex = source != NULL ? source->GetViewTemplateIndex() : -1;
    // Only the explicit group command creates a workspace member. Initialize
    // its own root and restriction from its source, just as for duplication.
    const bool inheritWorkspace = requestedGroup != NULL && source->HasProjectWorkspace();
    const std::wstring workspaceRoot = inheritWorkspace ? source->GetProjectWorkspaceRoot() : std::wstring();
    const bool workspaceRestricted = inheritWorkspace && source->IsProjectWorkspaceRestricted();
    const SPanelTabLocation location = CapturePanelTabLocation(source);

    CFilesWindow* panel = AddPanelTab(side, insertIndex, requestedGroupId);
    if (panel == NULL)
        return;

    DWORD style = WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    if (!panel->Create(CWINDOW_CLASSNAME2, "", style, 0, 0, 0, 0, HWindow, NULL, HInstance, panel))
    {
        TRACE_E("AddPanelTab: Create failed");
        int idx = GetPanelTabIndex(side, panel);
        if (idx >= 0)
            tabs.Detach(idx);
        RebuildPanelTabGroups(side);
        RebuildPanelTabs(side);
        delete panel;
        CFilesWindow* previous = FindPanelTabByStableId(this, side, activeId);
        if (previous != NULL)
            SwitchPanelTab(previous);
        else
            UpdatePanelTabVisibility(side);
        return;
    }

    if (panel->IsViewTemplateValid(templateIndex))
        panel->SelectViewTemplate(templateIndex, TRUE, FALSE);

    if (inheritWorkspace)
        panel->SetProjectWorkspace(workspaceRoot.c_str(), workspaceRestricted, inheritWorkspace);
    RestorePanelTabLocation(panel, location);

    UpdatePanelTabTitle(panel);
    SwitchPanelTab(panel);
    Plugins.Event(
        PLUGINEVENT_TABCHANGED,
        side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
}

void CMainWindow::CommandCloseTab(CPanelSide side)
{
    if (!Configuration.UsePanelTabs)
        return;
    CFilesWindow* panel = (side == cpsLeft) ? LeftPanel : RightPanel;
    if (panel != NULL && !panel->IsTabLocked())
        ClosePanelTab(panel);
}

void CMainWindow::CommandCloseAllTabsExceptDefault(CPanelSide side)
{
    if (!Configuration.UsePanelTabs)
        return;

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (tabs.Count <= 1)
        return;

    CFilesWindow* defaultPanel = tabs[0];
    if (defaultPanel != NULL)
        SwitchPanelTab(defaultPanel);

    for (int i = tabs.Count - 1; i >= 1; --i)
    {
        CFilesWindow* panel = tabs[i];
        if (panel != NULL && !panel->IsTabLocked())
            ClosePanelTab(panel);
    }
}

void CMainWindow::CommandCloseAllTabsExceptThisAndDefault(CPanelSide side, CFilesWindow* keepPanel)
{
    if (!Configuration.UsePanelTabs)
        return;

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (tabs.Count <= 1)
        return;

    if (keepPanel != NULL && (keepPanel->GetPanelSide() != side || GetPanelTabIndex(side, keepPanel) < 0))
        keepPanel = NULL;

    CFilesWindow* defaultPanel = tabs[0];
    if (keepPanel == NULL)
        keepPanel = (side == cpsLeft) ? LeftPanel : RightPanel;

    if (keepPanel != NULL)
        SwitchPanelTab(keepPanel);
    else if (defaultPanel != NULL)
        SwitchPanelTab(defaultPanel);

    for (int i = tabs.Count - 1; i >= 1; --i)
    {
        CFilesWindow* panel = tabs[i];
        if (panel != NULL && panel != keepPanel && !panel->IsTabLocked())
            ClosePanelTab(panel);
    }
}

void CMainWindow::CommandNextTab(CPanelSide side)
{
    if (!Configuration.UsePanelTabs)
        return;
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (tabs.Count <= 1)
        return;
    CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
    int index = GetPanelTabIndex(side, current);
    if (index < 0)
        return;
    index = (index + 1) % tabs.Count;
    SwitchPanelTab(tabs[index]);
}

void CMainWindow::CommandPrevTab(CPanelSide side)
{
    if (!Configuration.UsePanelTabs)
        return;
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (tabs.Count <= 1)
        return;
    CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
    int index = GetPanelTabIndex(side, current);
    if (index < 0)
        return;
    index = (index - 1 + tabs.Count) % tabs.Count;
    SwitchPanelTab(tabs[index]);
}

bool CMainWindow::TrySwitchPanelTabByMouseWheel(POINT screenPt, WPARAM wParam)
{
    if (!Configuration.UsePanelTabs || HasLockedUI())
        return false;

    if ((LOWORD(wParam) & MK_RBUTTON) == 0 && (GetAsyncKeyState(VK_RBUTTON) & 0x8000) == 0)
    {
        PanelTabMouseWheelAccumulator = 0;
        return false;
    }

    auto pointInWindow = [](HWND hwnd, POINT pt) {
        if (hwnd == NULL || !IsWindowVisible(hwnd))
            return false;
        RECT rect;
        return GetWindowRect(hwnd, &rect) && PtInRect(&rect, pt) != FALSE;
    };

    CPanelSide side;
    if ((LeftTabWindow != NULL && pointInWindow(LeftTabWindow->HWindow, screenPt)) ||
        (LeftPanel != NULL && pointInWindow(LeftPanel->HWindow, screenPt)) ||
        (LeftPanel != NULL &&
         (pointInWindow(LeftPanel->HTreeView, screenPt) ||
          pointInWindow(LeftPanel->HTreeHeader, screenPt) ||
          pointInWindow(LeftPanel->HTreeSplit, screenPt))))
    {
        side = cpsLeft;
    }
    else if ((RightTabWindow != NULL && pointInWindow(RightTabWindow->HWindow, screenPt)) ||
             (RightPanel != NULL && pointInWindow(RightPanel->HWindow, screenPt)))
    {
        side = cpsRight;
    }
    else
    {
        PanelTabMouseWheelAccumulator = 0;
        return false;
    }

    short zDelta = (short)HIWORD(wParam);
    if (zDelta == 0)
        return true;

    if ((zDelta < 0 && PanelTabMouseWheelAccumulator > 0) ||
        (zDelta > 0 && PanelTabMouseWheelAccumulator < 0))
    {
        PanelTabMouseWheelAccumulator = 0;
    }

    PanelTabMouseWheelAccumulator += zDelta;
    int steps = PanelTabMouseWheelAccumulator / WHEEL_DELTA;
    if (steps != 0)
    {
        TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
        CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
        int index = GetPanelTabIndex(side, current);
        if (tabs.Count > 1 && index >= 0)
        {
            // Once the RMB+wheel gesture starts, the original right-button owner must not keep
            // tab-control/list-box mouse tracking while SwitchPanelTab() hides and shows panels.
            // Canceling capture here prevents stale tab hits or pending context-menu/drag state
            // from being applied to a panel that is no longer active.
            HWND capture = GetCapture();
            if (capture != NULL)
            {
                SendMessage(capture, WM_CANCELMODE, 0, 0);
                if (GetCapture() == capture)
                    ReleaseCapture();
            }

            PanelTabMouseWheelSwitchTime = GetTickCount();
            PanelTabMouseWheelAccumulator -= steps * WHEEL_DELTA;

            int target = (index - steps) % tabs.Count;
            if (target < 0)
                target += tabs.Count;
            CFilesWindow* targetPanel = tabs[target];
            if (target != index && targetPanel != NULL)
                SwitchPanelTab(targetPanel);
        }
        else
            PanelTabMouseWheelAccumulator = 0;
    }

    return true;
}

BOOL CMainWindow::ShouldSuppressPanelTabMouseWheelContextMenu(POINT screenPt)
{
    if (PanelTabMouseWheelSwitchTime == 0)
        return FALSE;

    DWORD elapsed = GetTickCount() - PanelTabMouseWheelSwitchTime;
    if (elapsed > 1000)
    {
        ResetPanelTabMouseWheelContextMenuSuppression();
        return FALSE;
    }

    auto pointInWindow = [](HWND hwnd, POINT pt) {
        if (hwnd == NULL || !IsWindowVisible(hwnd))
            return false;
        RECT rect;
        return GetWindowRect(hwnd, &rect) && PtInRect(&rect, pt) != FALSE;
    };

    BOOL suppress =
        (LeftTabWindow != NULL && pointInWindow(LeftTabWindow->HWindow, screenPt)) ||
        (RightTabWindow != NULL && pointInWindow(RightTabWindow->HWindow, screenPt)) ||
        (LeftPanel != NULL && pointInWindow(LeftPanel->HWindow, screenPt)) ||
        (LeftPanel != NULL &&
         (pointInWindow(LeftPanel->HTreeView, screenPt) ||
          pointInWindow(LeftPanel->HTreeHeader, screenPt) ||
          pointInWindow(LeftPanel->HTreeSplit, screenPt))) ||
        (RightPanel != NULL && pointInWindow(RightPanel->HWindow, screenPt));

    if (suppress)
        ResetPanelTabMouseWheelContextMenuSuppression();

    return suppress;
}

void CMainWindow::ResetPanelTabMouseWheelContextMenuSuppression()
{
    PanelTabMouseWheelSwitchTime = 0;
    PanelTabMouseWheelAccumulator = 0;
}

void CMainWindow::CommandSetPanelTabColor(CFilesWindow* panel)
{
    if (panel == NULL)
        return;
    if (panel->IsTabLocked() && !panel->HasProjectWorkspace())
        return;

    static COLORREF customColors[16] = {0};

    CHOOSECOLOR cc;
    ZeroMemory(&cc, sizeof(cc));
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = HWindow;
    cc.lpCustColors = customColors;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    cc.rgbResult = panel->HasCustomTabColor() ? panel->GetCustomTabColor() : GetSysColor(COLOR_BTNFACE);
    DarkModePrepareChooseColor(&cc);
    if (ChooseColor(&cc))
    {
        panel->SetCustomTabColor(cc.rgbResult);
        UpdatePanelTabColor(panel);
    }
}

void CMainWindow::CommandClearPanelTabColor(CFilesWindow* panel)
{
    if (panel == NULL)
        return;
    if (panel->IsTabLocked() && !panel->HasProjectWorkspace())
        return;
    if (!panel->HasCustomTabColor())
        return;

    panel->ClearCustomTabColor();
    UpdatePanelTabColor(panel);
}

void CMainWindow::CommandSetPanelTabPrefix(CFilesWindow* panel)
{
    if (panel == NULL)
        return;
    if (panel->IsTabLocked() && !panel->HasProjectWorkspace())
        return;

    char buffer[SAL_MAX_PATH];
    buffer[0] = 0;

    if (panel->HasCustomTabPrefix())
    {
        const std::wstring& existing = panel->GetCustomTabPrefix();
        if (!existing.empty())
            WideCharToMultiByte(CP_ACP, 0, existing.c_str(), -1, buffer, _countof(buffer), NULL, NULL);
        buffer[_countof(buffer) - 1] = 0;
    }

    char caption[SAL_MAX_PATH];
    BuildTabCaption(panel, caption, _countof(caption));

    CTruncatedString subject;
    subject.Set(LoadStr(IDS_SETTABPREFIX_PROMPT), caption);

    CCopyMoveDialog dlg(HWindow, buffer, _countof(buffer), LoadStr(IDS_SETTABPREFIX_TITLE),
                        &subject, IDD_RENAMEDIALOG, NULL, 0, FALSE);

    dlg.SetSelectionEnd(-1);

    if ((int)dlg.Execute() != IDOK)
        return;

    std::wstring prefix = Utf8OrAnsiToWide(buffer);
    size_t start = 0;
    while (start < prefix.length() && iswspace(prefix[start]))
        ++start;
    size_t end = prefix.length();
    while (end > start && iswspace(prefix[end - 1]))
        --end;
    if (start > 0 || end < prefix.length())
        prefix = prefix.substr(start, end - start);

    if (prefix.empty())
        panel->ClearCustomTabPrefix();
    else
        panel->SetCustomTabPrefix(prefix.c_str());

    UpdatePanelTabTitle(panel);
}

void CMainWindow::CommandClearPanelTabPrefix(CFilesWindow* panel)
{
    if (panel == NULL)
        return;
    if (panel->IsTabLocked() && !panel->HasProjectWorkspace())
        return;
    if (!panel->HasCustomTabPrefix())
        return;

    panel->ClearCustomTabPrefix();
    UpdatePanelTabTitle(panel);
}

void CMainWindow::CommandSetPanelProjectWorkspace(CFilesWindow* panel)
{
    if (panel == NULL || !panel->Is(ptDisk))
        return;
    if (panel->SetProjectWorkspaceFromCurrentPath())
        RefreshCommandStates();
}

void CMainWindow::CommandClearPanelProjectWorkspace(CFilesWindow* panel)
{
    if (panel == NULL || !panel->HasProjectWorkspace())
        return;
    panel->ClearProjectWorkspace();
    RefreshCommandStates();
}

void CMainWindow::CommandGoToPanelProjectRoot(CPanelSide side, ULONGLONG tabId, const GUID* groupId)
{
    auto findWorkspace = [&]() -> CFilesWindow* {
        CFilesWindow* panel = FindPanelTabByStableId(this, side, tabId);
        if (panel != NULL && panel->HasProjectWorkspace() &&
            (groupId == NULL || IsEqualGUID(panel->GetTabGroupId(), *groupId)))
            return panel;
        return NULL;
    };
    CFilesWindow* panel = findWorkspace();
    if (panel == NULL)
        return;
    if (panel != GetActivePanel())
        SwitchPanelTab(panel, false);
    // Activation can dispatch callbacks; keep the command on the original member.
    panel = findWorkspace();
    if (panel != NULL && !panel->IsAtProjectWorkspaceRoot())
        panel->GotoRoot();
}

void CMainWindow::CommandTogglePanelProjectWorkspaceRestriction(CFilesWindow* panel)
{
    if (panel == NULL || !panel->HasProjectWorkspace())
        return;

    if (panel->IsProjectWorkspaceRestricted())
        panel->SetProjectWorkspaceRestricted(false);
    else
    {
        if (!panel->IsCurrentPathInProjectWorkspace())
            panel->GotoRoot();
        if (panel->IsCurrentPathInProjectWorkspace())
            panel->SetProjectWorkspaceRestricted(true);
    }
    RefreshCommandStates();
}

// ---------------------------------------------------------------------------
// Stackable-tab group commands
// ---------------------------------------------------------------------------

void CMainWindow::CommandCreateTabGroup(CPanelSide side, int index)
{
    if (!Configuration.UsePanelTabs)
        return;
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (index <= 0 || index >= tabs.Count || tabs[index]->IsTabLocked())
        return;

    GUID group = CreatePanelTabGroup(side);
    if (IsEqualGUID(group, GUID{}))
        return;
    AssignPanelTabToGroup(side, tabs[index], group);
    CommandRenameTabGroup(side, group);
}

void CMainWindow::CommandRenameTabGroup(CPanelSide side, const GUID& group)
{
    SPanelTabGroup* g = FindPanelTabGroup(side, group);
    if (g == NULL)
        return;

    char buffer[SAL_MAX_PATH];
    buffer[0] = 0;
    if (!g->Name.empty())
        WideCharToMultiByte(CP_ACP, 0, g->Name.c_str(), -1, buffer, _countof(buffer), NULL, NULL);
    buffer[_countof(buffer) - 1] = 0;

    CTruncatedString subject;
    subject.Set(LoadStr(IDS_TABGROUP_NAME_PROMPT), NULL);

    CCopyMoveDialog dlg(HWindow, buffer, _countof(buffer), LoadStr(IDS_TABGROUP_NAME_TITLE),
                        &subject, IDD_RENAMEDIALOG, NULL, 0, FALSE);
    dlg.SetSelectionEnd(-1);
    if ((int)dlg.Execute() != IDOK)
        return;

    std::wstring name = Utf8OrAnsiToWide(buffer);
    size_t start = 0;
    while (start < name.length() && iswspace(name[start]))
        ++start;
    size_t end = name.length();
    while (end > start && iswspace(name[end - 1]))
        --end;
    if (start > 0 || end < name.length())
        name = name.substr(start, end - start);

    g->Name = name;
    RebuildPanelTabs(side);
}

void CMainWindow::CommandSetTabGroupColor(CPanelSide side, const GUID& group)
{
    SPanelTabGroup* g = FindPanelTabGroup(side, group);
    if (g == NULL)
        return;

    static COLORREF customColors[16] = {0};
    CHOOSECOLOR cc;
    ZeroMemory(&cc, sizeof(cc));
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = HWindow;
    cc.lpCustColors = customColors;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    cc.rgbResult = g->HasColor ? g->Color : GetSysColor(COLOR_BTNFACE);
    DarkModePrepareChooseColor(&cc);
    if (ChooseColor(&cc))
    {
        g->Color = cc.rgbResult;
        g->HasColor = true;
        RebuildPanelTabs(side);
    }
}

void CMainWindow::CommandCloseTabGroup(CPanelSide side, const GUID& group)
{
    const GUID groupId = group;
    const SPanelTabGroup* groupInfo = FindPanelTabGroup(side, groupId);
    if (groupInfo == NULL)
        return;

    SPanelTabGroupState state;
    GetPanelTabGroupRepresentedMember(side, *groupInfo, &state);
    if (state.ClosableCount == 0)
        return;

    if (SalMessageBox(HWindow, LoadStr(IDS_TABGROUP_CLOSE_CONFIRM), LoadStr(IDS_QUESTION),
                      MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_DEFBUTTON2 | MB_ICONQUESTION) != IDYES)
        return;

    // The confirmation pumps messages; resolve the group and its member range again.
    groupInfo = FindPanelTabGroup(side, groupId);
    if (groupInfo == NULL)
        return;
    GetPanelTabGroupRepresentedMember(side, *groupInfo, &state);
    if (state.ClosableCount == 0)
        return;

    int first, end;
    if (!GetPanelTabGroupRange(side, groupId, first, end))
        return;

    // Close back to front, so reopening restores the original member order.
    // A close may run plug-in callbacks; don't keep member pointers across it.
    std::vector<ULONGLONG> memberIds;
    memberIds.reserve(end - first);
    for (int i = end - 1; i >= first; --i)
        memberIds.push_back(GetPanelTabAt(side, i)->GetPanelTabId());
    for (ULONGLONG tabId : memberIds)
    {
        CFilesWindow* panel = FindPanelTabByStableId(this, side, tabId);
        if (panel != NULL && IsEqualGUID(panel->GetTabGroupId(), groupId))
            ClosePanelTab(panel);
    }
}

CFilesWindow* CMainWindow::CreateDuplicatePanelTab(CPanelSide targetSide, CFilesWindow* sourcePanel, int insertIndex)
{
    if (!Configuration.UsePanelTabs)
        return NULL;
    if (sourcePanel == NULL)
        return NULL;

    TIndirectArray<CFilesWindow>& targetTabs = GetPanelTabs(targetSide);
    if (insertIndex < 0 || insertIndex > targetTabs.Count)
        insertIndex = targetTabs.Count;

    CFilesWindow* previousTarget = targetSide == cpsLeft ? LeftPanel : RightPanel;
    const ULONGLONG previousTargetId = previousTarget != NULL ? previousTarget->GetPanelTabId() : 0;
    const CPanelSide sourceSide = sourcePanel->GetPanelSide();
    const ULONGLONG sourceId = sourcePanel->GetPanelTabId();
    const GUID groupId = sourceSide == targetSide ? sourcePanel->GetTabGroupId() : GUID{};

    // A grouped source can be hidden and window creation can dispatch messages.
    const std::wstring workspaceRoot = sourcePanel->GetProjectWorkspaceRoot();
    const bool workspaceRestricted = sourcePanel->IsProjectWorkspaceRestricted();
    // A cross-panel duplicate is an independent copy of the workspace.
    const bool workspaceInheritedFromGroup = !IsEqualGUID(groupId, GUID{}) &&
                                             sourcePanel->IsProjectWorkspaceInheritedFromGroup();
    const SPanelTabLocation location = CapturePanelTabLocation(sourcePanel);
    const CBranchViewRestoreState sourceBranchView = sourcePanel->CaptureBranchViewState();
    const CSortType sortType = sourcePanel->SortType;
    const DWORD sortCustomData = sourcePanel->SortCustomData;
    const BOOL reverseSort = sourcePanel->ReverseSort;

    CFilesWindow* newPanel = AddPanelTab(targetSide, insertIndex, groupId);
    if (newPanel == NULL)
        return NULL;

    DWORD style = WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    if (!newPanel->Create(CWINDOW_CLASSNAME2, "", style, 0, 0, 0, 0, HWindow, NULL, HInstance, newPanel))
    {
        TRACE_E("Unable to create panel window while duplicating tab");
        int idx = GetPanelTabIndex(targetSide, newPanel);
        if (idx >= 0)
            targetTabs.Detach(idx);
        RebuildPanelTabGroups(targetSide);
        RebuildPanelTabs(targetSide);
        delete newPanel;
        previousTarget = FindPanelTabByStableId(this, targetSide, previousTargetId);
        if (previousTarget != NULL)
            SwitchPanelTab(previousTarget);
        else
            UpdatePanelTabVisibility(targetSide);
        return NULL;
    }

    sourcePanel = FindPanelTabByStableId(this, sourceSide, sourceId);
    if (sourcePanel != NULL)
    {
        int viewTemplate = sourcePanel->GetViewTemplateIndex();
        if (newPanel->IsViewTemplateValid(viewTemplate))
            newPanel->SelectViewTemplate(viewTemplate, TRUE, FALSE);

        if ((sourcePanel->DirectoryLine != NULL && sourcePanel->DirectoryLine->HWindow != NULL) !=
            (newPanel->DirectoryLine != NULL && newPanel->DirectoryLine->HWindow != NULL))
            newPanel->ToggleDirectoryLine();
        if ((sourcePanel->StatusLine != NULL && sourcePanel->StatusLine->HWindow != NULL) !=
            (newPanel->StatusLine != NULL && newPanel->StatusLine->HWindow != NULL))
            newPanel->ToggleStatusLine();
        if (newPanel->HeaderLineVisible != sourcePanel->HeaderLineVisible)
            newPanel->ToggleHeaderLine();

        newPanel->FilterEnabled = sourcePanel->FilterEnabled;
        newPanel->Filter.SetMasksString(sourcePanel->Filter.GetMasksString(), sourcePanel->Filter.GetExtendedMode());
        int errPos;
        if (!newPanel->Filter.PrepareMasks(errPos))
        {
            newPanel->Filter.SetMasksString("*.*");
            newPanel->Filter.PrepareMasks(errPos);
        }
        newPanel->UpdateFilterSymbol();

        if (sourcePanel->HasCustomTabColor())
            newPanel->SetCustomTabColor(sourcePanel->GetCustomTabColor());
        else
            newPanel->ClearCustomTabColor();

        if (sourcePanel->HasCustomTabPrefix())
            newPanel->SetCustomTabPrefix(sourcePanel->GetCustomTabPrefix().c_str());
        else
            newPanel->ClearCustomTabPrefix();

        if (newPanel->PathHistory != NULL && sourcePanel->PathHistory != NULL)
            newPanel->PathHistory->CopyFrom(*sourcePanel->PathHistory);

        if (sourcePanel->WorkDirHistory != NULL)
        {
            CPathHistory* history = newPanel->EnsureWorkDirHistory();
            if (history != NULL)
                history->CopyFrom(*sourcePanel->WorkDirHistory);
        }
        else
            newPanel->ClearWorkDirHistory();
        newPanel->UserWorkedOnThisPath = sourcePanel->UserWorkedOnThisPath;
    }

    if (sortType == stCustom)
        newPanel->ChangeCustomSortType(sortCustomData, reverseSort, TRUE);
    else
        newPanel->ChangeSortType(sortType, reverseSort, TRUE);

    newPanel->SetProjectWorkspace(workspaceRoot.c_str(), workspaceRestricted, workspaceInheritedFromGroup);
    RestorePanelTabLocation(newPanel, location);
    if (sourceBranchView.Enabled && newPanel->Is(ptDisk) && location.DiskPathW == newPanel->GetPathW())
    {
        newPanel->RestoreBranchViewState(sourceBranchView);
        if (sortType == stCustom)
            newPanel->ChangeCustomSortType(sortCustomData, reverseSort, TRUE);
    }

    UpdatePanelTabColor(newPanel);
    UpdatePanelTabTitle(newPanel);
    UpdatePanelTabVisibility(targetSide);
    if (UsingSharedWorkDirHistory())
        UpdateAllDirectoryLineHistoryStates();
    else
        UpdateDirectoryLineHistoryState(newPanel);
    SwitchPanelTab(newPanel);

    return newPanel;
}

void CMainWindow::CommandDuplicateTab(CPanelSide side, int index)
{
    if (!Configuration.UsePanelTabs)
        return;

    if (index < 0)
    {
        CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
        index = GetPanelTabIndex(side, current);
    }

    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    if (index < 0 || index >= tabs.Count)
        return;

    CFilesWindow* sourcePanel = tabs[index];
    if (sourcePanel == NULL)
        return;

    CreateDuplicatePanelTab(side, sourcePanel, index + 1);
}

void CMainWindow::CommandDuplicateTabToOtherSide(CPanelSide side, int index)
{
    if (!Configuration.UsePanelTabs)
        return;

    if (index < 0)
    {
        CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
        index = GetPanelTabIndex(side, current);
    }

    TIndirectArray<CFilesWindow>& sourceTabs = GetPanelTabs(side);
    if (index < 0 || index >= sourceTabs.Count)
        return;

    CFilesWindow* sourcePanel = sourceTabs[index];
    if (sourcePanel == NULL)
        return;

    CPanelSide targetSide = (side == cpsLeft) ? cpsRight : cpsLeft;
    CreateDuplicatePanelTab(targetSide, sourcePanel, -1);
}

bool CMainWindow::CommandReopenClosedTab(CPanelSide side)
{
    if (!Configuration.UsePanelTabs)
        return false;

    size_t vectorIndex = (side == cpsLeft) ? 0 : 1;
    if (ClosedPanelTabs[vectorIndex].empty())
        return false;

    SClosedPanelTab entry = std::move(ClosedPanelTabs[vectorIndex].back());
    ClosedPanelTabs[vectorIndex].pop_back();
    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
    int insertIndex = entry.InsertIndex;
    if (insertIndex < 0 || insertIndex > tabs.Count)
        insertIndex = tabs.Count;
    if (tabs.Count > 0 && insertIndex <= 0)
        insertIndex = 1;

    const GUID groupId = entry.Group.Id;
    bool restoreGroup = false;
    if (!IsEqualGUID(groupId, GUID{}))
    {
        int first, end;
        if (GetPanelTabGroupRange(side, groupId, first, end))
            insertIndex = first + min(entry.GroupMemberIndex, end - first);
        else if (FindPanelTabGroup(side, groupId) == NULL)
        {
            try
            {
                EnsurePanelTabGroups(side);
                GetPanelTabGroups(side).push_back(entry.Group);
                restoreGroup = true;
            }
            catch (const std::bad_alloc&)
            {
                ClosedPanelTabs[vectorIndex].push_back(std::move(entry));
                return false;
            }
        }
    }

    CFilesWindow* previous = side == cpsLeft ? LeftPanel : RightPanel;
    const ULONGLONG previousId = previous != NULL ? previous->GetPanelTabId() : 0;

    CFilesWindow* panel = AddPanelTab(side, insertIndex, groupId);
    if (panel == NULL)
    {
        if (restoreGroup)
            RebuildPanelTabGroups(side);
        ClosedPanelTabs[vectorIndex].push_back(std::move(entry));
        return false;
    }

    DWORD style = WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    if (!panel->Create(CWINDOW_CLASSNAME2, "", style, 0, 0, 0, 0, HWindow, NULL, HInstance, panel))
    {
        int idx = GetPanelTabIndex(side, panel);
        if (idx >= 0)
            tabs.Detach(idx);
        RebuildPanelTabGroups(side);
        RebuildPanelTabs(side);
        delete panel;
        previous = FindPanelTabByStableId(this, side, previousId);
        if (previous != NULL)
            SwitchPanelTab(previous);
        else
            UpdatePanelTabVisibility(side);
        ClosedPanelTabs[vectorIndex].push_back(std::move(entry));
        return false;
    }

    RestorePanelTabHistoryId(panel, entry.HistoryTabId);

    if (panel->IsViewTemplateValid(entry.ViewTemplateIndex))
        panel->SelectViewTemplate(entry.ViewTemplateIndex, TRUE, FALSE);

    if (entry.SortType == stCustom)
        panel->ChangeCustomSortType(entry.SortCustomData, entry.ReverseSort, TRUE);
    else
        panel->ChangeSortType(entry.SortType, entry.ReverseSort, TRUE);

    if (!!panel->StatusLineVisible != !!entry.StatusLineVisible)
        panel->ToggleStatusLine();
    if (!!panel->DirectoryLineVisible != !!entry.DirectoryLineVisible)
        panel->ToggleDirectoryLine();
    if (!!panel->HeaderLineVisible != !!entry.HeaderLineVisible)
        panel->ToggleHeaderLine();

    panel->FilterEnabled = entry.FilterEnabled ? TRUE : FALSE;
    const char* filterMasks = entry.FilterMasks.empty() ? "*.*" : entry.FilterMasks.c_str();
    panel->Filter.SetMasksString(filterMasks, entry.FilterExtendedMode ? TRUE : FALSE);
    int errPos;
    if (!panel->Filter.PrepareMasks(errPos))
    {
        panel->Filter.SetMasksString("*.*");
        panel->Filter.PrepareMasks(errPos);
    }
    panel->UpdateFilterSymbol();

    if (entry.HasCustomColor)
        panel->SetCustomTabColor(entry.CustomColor);
    else
        panel->ClearCustomTabColor();

    if (entry.HasCustomPrefix)
        panel->SetCustomTabPrefix(entry.CustomPrefix.c_str());
    else
        panel->ClearCustomTabPrefix();

    panel->SetProjectWorkspace(entry.ProjectWorkspaceRoot.c_str(), entry.ProjectWorkspaceRestricted,
                               entry.ProjectWorkspaceInheritedFromGroup);

    if (panel->PathHistory != NULL)
    {
        if (entry.PathHistory != NULL)
            panel->PathHistory->CopyFrom(*entry.PathHistory);
        else
            panel->PathHistory->ClearHistory();
    }

    if (entry.WorkDirHistory != NULL)
    {
        CPathHistory* history = panel->EnsureWorkDirHistory();
        if (history != NULL)
            history->CopyFrom(*entry.WorkDirHistory);
    }
    else
        panel->ClearWorkDirHistory();

    panel->UserWorkedOnThisPath = entry.UserWorkedOnPath;

    RestorePanelTabLocation(panel, entry.Location);
    if (entry.BranchState.Enabled && panel->Is(ptDisk) && entry.Location.DiskPathW == panel->GetPathW())
    {
        panel->RestoreBranchViewState(entry.BranchState);
        if (entry.SortType == stCustom)
            panel->ChangeCustomSortType(entry.SortCustomData, entry.ReverseSort, TRUE);
    }

    UpdatePanelTabColor(panel);
    UpdatePanelTabTitle(panel);
    UpdatePanelTabVisibility(side);
    if (UsingSharedWorkDirHistory())
        UpdateAllDirectoryLineHistoryStates();
    else
        UpdateDirectoryLineHistoryState(panel);
    SwitchPanelTab(panel);
    RefreshCommandStates();
    return true;
}

int CMainWindow::CommandMoveTabToOtherSide(CPanelSide side, int index, int targetInsertIndex,
                                           const GUID* dropGroup)
{
    if (!Configuration.UsePanelTabs)
        return -1;

    if (index < 0)
    {
        CFilesWindow* current = (side == cpsLeft) ? LeftPanel : RightPanel;
        index = GetPanelTabIndex(side, current);
    }

    CFilesWindow* panel = GetPanelTabAt(side, index);
    if (index <= 0 || panel == NULL || panel->IsTabLocked())
        return -1;

    CPanelSide targetSide = (side == cpsLeft) ? cpsRight : cpsLeft;
    const GUID destinationGroup = dropGroup != NULL ? *dropGroup : panel->GetTabGroupId();
    const SPanelTabGroup* copyGroup = NULL;
    if (!IsEqualGUID(destinationGroup, GUID{}) && FindPanelTabGroup(targetSide, destinationGroup) == NULL)
    {
        // A context/SDK move keeps the existing membership; a drag uses the
        // exact destination chosen in the strip.
        if (dropGroup != NULL)
            return -1;
        copyGroup = FindPanelTabGroup(side, destinationGroup);
    }
    return TransferPanelTabRange(side, index, 1, targetInsertIndex, destinationGroup, copyGroup, panel);
}

int CMainWindow::TransferPanelTabRange(CPanelSide side, int first, int count, int targetInsertIndex,
                                     GUID destinationGroup, const SPanelTabGroup* copyGroup,
                                     CFilesWindow* activatePanel)
{
    const CPanelSide targetSide = side == cpsLeft ? cpsRight : cpsLeft;
    TIndirectArray<CFilesWindow>& fromTabs = GetPanelTabs(side);
    TIndirectArray<CFilesWindow>& targetTabs = GetPanelTabs(targetSide);
    if (first <= 0 || count <= 0 || count > fromTabs.Count - first || !fromTabs.IsGood() ||
        targetTabs.Count == 0 || count > INT_MAX - targetTabs.Count || activatePanel == NULL)
        return -1;

    const int currentIndex = GetPanelTabIndex(side, side == cpsLeft ? LeftPanel : RightPanel);
    const bool wasActive = currentIndex >= first && currentIndex < first + count;
    const int insertIndex = GetPanelTabInsertionIndex(targetSide, targetInsertIndex, destinationGroup);
    const int oldTargetCount = targetTabs.Count;

    // Reserve storage and copy the metadata while the source still owns the
    // entire range. Do not commit a partial group move on allocation failure.
    if (!targetTabs.Reserve(oldTargetCount + count))
        return -1;

    auto& targetGroups = GetPanelTabGroups(targetSide);
    const bool addGroup = !IsEqualGUID(destinationGroup, GUID{}) &&
                          FindPanelTabGroup(targetSide, destinationGroup) == NULL;
    if (addGroup)
    {
        try
        {
            EnsurePanelTabGroups(targetSide);
            SPanelTabGroup group;
            if (copyGroup != NULL)
                group = *copyGroup;
            group.Id = destinationGroup;
            group.ActiveTabId = activatePanel->GetHistoryTabId();
            targetGroups.push_back(std::move(group));
        }
        catch (...)
        {
            return -1;
        }
    }

    targetTabs.Insert(insertIndex, fromTabs.GetData() + first, count);
    if (targetTabs.Count != oldTargetCount + count)
    {
        if (addGroup)
            targetGroups.pop_back();
        return -1;
    }

    fromTabs.Detach(first, count);
    for (int i = insertIndex; i < insertIndex + count; ++i)
    {
        CFilesWindow* panel = targetTabs[i];
        panel->SetTabGroupId(destinationGroup);
        panel->SetPanelSide(targetSide);
    }

    RebuildPanelTabGroups(side);
    RebuildPanelTabs(side);
    RebuildPanelTabs(targetSide);

    HWND targetHost = DetachedPanels && targetSide == cpsRight && HRightDetachedWindow != NULL
                          ? HRightDetachedWindow
                          : HWindow;
    for (int i = insertIndex; i < insertIndex + count; ++i)
    {
        CFilesWindow* panel = targetTabs[i];
        const bool reparent = panel->HWindow != NULL && GetParent(panel->HWindow) != targetHost;
        if (reparent || (targetSide == cpsRight && !DetachedPanels))
        {
            // Tree controls are siblings of the panel window. Release them
            // when leaving the tree's side or moving to a different host.
            panel->TreeViewActive = FALSE;
            panel->DestroyTreeView();
        }
        if (reparent)
        {
            SetParent(panel->HWindow, targetHost);
            SendMessage(panel->HWindow, WM_DPICHANGED_AFTERPARENT, 0, 0);
            if (panel->DirectoryLine != NULL)
                panel->DirectoryLine->SetFont(); // Rebind even when the host DPI is unchanged.
        }
    }

    if (wasActive)
    {
        CFilesWindow* newPanel = fromTabs[min(first, fromTabs.Count - 1)];
        // Load the exposed source tab before target activation can defer it.
        SwitchPanelTab(newPanel, false);
    }
    SwitchPanelTab(activatePanel);
    Plugins.Event(PLUGINEVENT_TABCHANGED, side == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
    Plugins.Event(PLUGINEVENT_TABCHANGED, targetSide == cpsRight ? PANEL_RIGHT : PANEL_LEFT);
    return insertIndex;
}

int CMainWindow::CommandMoveTabToOtherSide(CPanelSide side, CFilesWindow* panel, int targetInsertIndex)
{
    if (panel == NULL)
        return -1;
    int index = GetPanelTabIndex(side, panel);
    if (index < 0)
        return -1;
    return CommandMoveTabToOtherSide(side, index, targetInsertIndex);
}

void CMainWindow::CommandLockTab(CFilesWindow* panel)
{
    SetPanelTabLockState(panel, true);
}

void CMainWindow::CommandUnlockTab(CFilesWindow* panel)
{
    SetPanelTabLockState(panel, false);
}

void CMainWindow::SetPanelTabLockState(CFilesWindow* panel, bool locked)
{
    if (panel == NULL || panel->IsTabLocked() == locked)
        return;
    CPanelSide side = panel->GetPanelSide();
    if (GetPanelTabIndex(side, panel) <= 0)
        return;

    panel->SetTabLocked(locked);
    const SPanelTabGroup* group = FindPanelTabGroup(side, panel->GetTabGroupId());
    if (group != NULL)
        UpdatePanelTabGroupChipTitle(side, *group); // a hidden member can lock the group in place
    else
        UpdatePanelTabTitle(panel);
    RefreshCommandStates();
}

void CMainWindow::SetPanelTabGroupLockState(CPanelSide side, const GUID& groupId, bool locked)
{
    const SPanelTabGroup* group = FindPanelTabGroup(side, groupId);
    int first, end;
    if (group == NULL || !GetPanelTabGroupRange(side, groupId, first, end))
        return;

    for (int i = first; i < end; ++i)
        GetPanelTabAt(side, i)->SetTabLocked(locked);
    UpdatePanelTabGroupChipTitle(side, *group);
    RefreshCommandStates();
}

void CMainWindow::HandlePanelTabsEnabledChange(BOOL previouslyEnabled)
{
    BOOL enabled = Configuration.UsePanelTabs != 0;
    UpdateTabbedPanelMenuItems(enabled);
    if (previouslyEnabled && !enabled)
    {
        while (GetDetachedTabCount() > 0)
        {
            CFilesWindow* panel = GetDetachedTabAt(GetDetachedTabCount() - 1);
            ReattachDetachedTab(panel, GetDetachedTabOriginalSide(panel), FALSE);
        }
        if (LeftPanelTabs.Count > 0)
        {
            SwitchPanelTab(LeftPanelTabs[0]);
            while (LeftPanelTabs.Count > 1)
            {
                CFilesWindow* panel = LeftPanelTabs[LeftPanelTabs.Count - 1];
                ClosePanelTab(panel, false);
            }
        }
        if (RightPanelTabs.Count > 0)
        {
            SwitchPanelTab(RightPanelTabs[0]);
            while (RightPanelTabs.Count > 1)
            {
                CFilesWindow* panel = RightPanelTabs[RightPanelTabs.Count - 1];
                ClosePanelTab(panel, false);
            }
        }
    }

    UpdatePanelTabVisibility(cpsLeft);
    UpdatePanelTabVisibility(cpsRight);

    if (Created)
    {
        RefreshCommandStates();
        LayoutWindows();
    }
}

// kod pro testovani casovych ztrat
/*
  const char *s1 = "aj hjka sakjSJKAHS AJKSH JKDSHFJSDH FJS HDFJSD HFJS";
  const char *s2 = "Aj hjka sakjSJKAHS AJKSH JKDSHFJSDH FJS HDFJSD HFJS";

  LARGE_INTEGER t1, t2, t3, f;

  int len1 = strlen(s1);
  int count = 100000;
  QueryPerformanceCounter(&t1);
  int c = 0;
  int i;
  for (i = 0; i < count; i++)
    c += MemICmp(s1, s2, len1);
  QueryPerformanceCounter(&t2);
  c = 0;
  for (i = 0; i < count; i++)
    c += StrICmp(s1, len1, s2, len1);
  QueryPerformanceCounter(&t3);

  QueryPerformanceFrequency(&f);

  char buff[200];
  double a = (double)(t2.QuadPart - t1.QuadPart) / f.QuadPart;
  double b = (double)(t3.QuadPart - t2.QuadPart) / f.QuadPart;
  sprintf(buff, "t1=%1.4lg\nt2=%1.4lg", a, b);
  MessageBox(HWindow, buff, "Results", MB_OK);
*/

//****************************************************************************
//
// HtmlHelp support
//

// universal callback for our MessageBox when the user clicks the HELP button
// should be called, for example, like this:
//    MSGBOXEX_PARAMS params;
//    params.Flags = MSGBOXEX_OK | MSGBOXEX_HELP | MSGBOXEX_ICONEXCLAMATION;
//    params.ContextHelpId = IDH_LICENSE;
//    params.HelpCallback = MessageBoxHelpCallback;
void CALLBACK MessageBoxHelpCallback(LPHELPINFO helpInfo)
{
    OpenHtmlHelp(NULL, MainWindow->HWindow, HHCDisplayContext, (UINT)helpInfo->dwContextId, FALSE); // MSGBOXEX_PARAMS::ContextHelpId
}

CSalamanderHelp SalamanderHelp;

void CSalamanderHelp::OnHelp(HWND hWindow, UINT helpID, HELPINFO* helpInfo,
                             BOOL ctrlPressed, BOOL shiftPressed)
{
    if (!ctrlPressed && !shiftPressed)
    {
        OpenHtmlHelp(NULL, hWindow, HHCDisplayContext, helpID, FALSE);
    }
}

void CSalamanderHelp::OnContextMenu(HWND hWindow, WORD xPos, WORD yPos)
{
}

typedef struct tagHH_LAST_ERROR
{
    int cbStruct;
    HRESULT hr;
    BSTR description;
} HH_LAST_ERROR;

BOOL OpenHtmlHelp(char* helpFileName, HWND parent, CHtmlHelpCommand command, DWORD_PTR dwData, BOOL quiet)
{
    //  SalMessageBox(parent, "This beta version doesn't contain help.\nPlease wait for the next beta version.",
    //                "Open Salamander Help", MB_OK | MB_ICONINFORMATION);

    HANDLES(EnterCriticalSection(&OpenHtmlHelpCS));

    char helpPath[SAL_MAX_PATH + 50];
    if (CurrentHelpDir[0] == 0)
    {
        char helpSubdir[SAL_MAX_PATH];
        helpSubdir[0] = 0;
        CLanguage language;
        if (language.Init(Configuration.LoadedSLGName, NULL))
        {
            lstrcpyn(helpSubdir, language.HelpDir, MAX_PATH);
            language.Free();
        }
        if (helpSubdir[0] == 0)
        {
            TRACE_E("OpenHtmlHelp(): unable to get (or empty) SLGHelpDir!");
            strcpy(helpSubdir, "english");
        }
        BOOL ok = FALSE;
        if (GetModuleFileName(HInstance, CurrentHelpDir, SAL_MAX_PATH) != 0 &&
            CutDirectory(CurrentHelpDir) &&
            SalPathAppend(CurrentHelpDir, "help", SAL_MAX_PATH) &&
            DirExists(CurrentHelpDir))
        {
            lstrcpyn(helpPath, CurrentHelpDir, SAL_MAX_PATH);
            if (!SalPathAppend(helpPath, helpSubdir, SAL_MAX_PATH) ||
                !DirExists(helpPath))
            { // the directory from the current .slg file does not exist
                lstrcpyn(helpPath, CurrentHelpDir, SAL_MAX_PATH);
                if (_stricmp(helpSubdir, "english") == 0 || // we already tested "english" and it does not exist so no point in trying again
                    !SalPathAppend(helpPath, "english", SAL_MAX_PATH) ||
                    !DirExists(helpPath))
                { // the ENGLISH directory does not exist
                    lstrcpyn(helpPath, CurrentHelpDir, SAL_MAX_PATH);
                    if (SalPathAppend(helpPath, "*", SAL_MAX_PATH))
                    { // try to find at least some other directory
                        WIN32_FIND_DATA data;
                        HANDLE find = HANDLES_Q(FindFirstFile(helpPath, &data));
                        if (find != INVALID_HANDLE_VALUE)
                        {
                            do
                            {
                                if (strcmp(data.cFileName, ".") != 0 && strcmp(data.cFileName, "..") != 0 &&
                                    (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) // only if it is a directory
                                {
                                    lstrcpyn(helpPath, CurrentHelpDir, SAL_MAX_PATH);
                                    if (SalPathAppend(helpPath, data.cFileName, SAL_MAX_PATH))
                                    {
                                        ok = TRUE;
                                        break;
                                    }
                                }
                            } while (FindNextFile(find, &data));
                            HANDLES(FindClose(find));
                        }
                    }
                }
                else
                    ok = TRUE;
            }
            else
                ok = TRUE;
            if (ok)
                lstrcpyn(CurrentHelpDir, helpPath, SAL_MAX_PATH);
        }
        if (!ok)
        {
            CurrentHelpDir[0] = 0;

            HANDLES(LeaveCriticalSection(&OpenHtmlHelpCS));

            if (!quiet)
            {
                SalMessageBox(parent, LoadStr(IDS_FAILED_TO_FIND_HELP),
                              LoadStr(IDS_HELPERROR), MB_OK | MB_ICONEXCLAMATION);
            }
            return FALSE;
        }
    }

    HANDLES(LeaveCriticalSection(&OpenHtmlHelpCS));

    HH_FTS_QUERY query;
    DWORD uCommand = 0;
    switch (command)
    {
    case HHCDisplayTOC:
    {
        uCommand = HH_DISPLAY_TOC;
        break;
    }

    case HHCDisplayIndex:
    {
        uCommand = HH_DISPLAY_INDEX;
        if (dwData == 0)
            dwData = 0;
        break;
    }

    case HHCDisplaySearch:
    {
        uCommand = HH_DISPLAY_SEARCH;
        if (dwData == 0)
        {
            ZeroMemory(&query, sizeof(query));
            query.cbStruct = sizeof(query);
            dwData = (DWORD_PTR)&query;
        }
        break;
    }

    case HHCDisplayContext:
    {
        uCommand = HH_HELP_CONTEXT;
        break;
    }

    default:
    {
        TRACE_E("OpenHtmlHelp(): unknown command = " << command);
        return FALSE;
    }
    }

    if (helpFileName != NULL) // plugin help: to open the window in the right position
    {                         // with remembered Favorites, we must open "salamand.chm" first (then
                              // the plugin help opens in this same window)
        lstrcpyn(helpPath, CurrentHelpDir, SAL_MAX_PATH);
        if (SalPathAppend(helpPath, "salamand.chm", SAL_MAX_PATH) &&
            FileExists(helpPath))
        {
            HtmlHelp(NULL, helpPath, HH_DISPLAY_TOC, 0); // ignore potential error
        }
    }

    BOOL ret = FALSE;

    lstrcpyn(helpPath, CurrentHelpDir, SAL_MAX_PATH);
    if (SalPathAppend(helpPath, helpFileName == NULL ? "salamand.chm" : helpFileName, SAL_MAX_PATH) &&
        FileExists(helpPath))
    {
        if (HtmlHelp(NULL, helpPath, uCommand, dwData) == NULL)
        {
            BOOL errorHandled = FALSE;
            HH_LAST_ERROR lasterror;
            lasterror.cbStruct = sizeof(lasterror);
            if (HtmlHelp(NULL, NULL, HH_GET_LAST_ERROR, (DWORD_PTR)&lasterror) != NULL)
            {
                // Only report an error if we found one:
                if (FAILED(lasterror.hr))
                {
                    // Is there a text message to display...
                    if (lasterror.description)
                    {
                        if (!quiet)
                        {
                            char buff[5000];
                            // Convert the String to ANSI
                            WideCharToMultiByte(CP_ACP, 0, lasterror.description, -1, buff, 5000, NULL, NULL);
                            buff[5000 - 1] = 0;
                            SysFreeString(lasterror.description);

                            // Display
                            SalMessageBox(parent, buff, LoadStr(IDS_HELPERROR), MB_OK);
                        }
                        errorHandled = TRUE;
                    }
                }
            }
            if (!errorHandled && !quiet)
            {
                SalMessageBox(parent, LoadStr(IDS_FAILED_TO_LAUNCH_HELP),
                              LoadStr(IDS_HELPERROR), MB_OK | MB_ICONEXCLAMATION);
            }
        }
        else
        {
            ret = TRUE;
        }
    }
    else
    {
        if (!quiet)
        {
            SalMessageBox(parent, LoadStr(IDS_FAILED_TO_FIND_HELP),
                          LoadStr(IDS_HELPERROR), MB_OK | MB_ICONEXCLAMATION);
        }
    }
    return ret;
}

//****************************************************************************
//
// CMWDropTarget
//
// used only for moving dragged images
//

class CMWDropTarget : public IDropTarget
{
private:
    long RefCount; // object lifetime

public:
    CMWDropTarget()
    {
        RefCount = 1;
    }

    virtual ~CMWDropTarget()
    {
        if (RefCount != 0)
            TRACE_E("Preliminary destruction of object");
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
            return 0; // cannot touch the object anymore, it no longer exists
        }
        return RefCount;
    }

    STDMETHOD(DragEnter)
    (IDataObject* pDataObject, DWORD grfKeyState,
     POINTL pt, DWORD* pdwEffect)
    {
        if (ImageDragging)
            ImageDragEnter(pt.x, pt.y);
        *pdwEffect = DROPEFFECT_NONE;
        return S_OK;
    }

    STDMETHOD(DragOver)
    (DWORD grfKeyState, POINTL pt, DWORD* pdwEffect)
    {
        if (ImageDragging)
            ImageDragMove(pt.x, pt.y);
        *pdwEffect = DROPEFFECT_NONE;
        return S_OK;
    }

    STDMETHOD(DragLeave)
    ()
    {
        if (ImageDragging)
            ImageDragLeave();
        return E_UNEXPECTED;
    }

    STDMETHOD(Drop)
    (IDataObject* pDataObject, DWORD grfKeyState, POINTL pt,
     DWORD* pdwEffect)
    {
        *pdwEffect = DROPEFFECT_NONE;
        return E_UNEXPECTED;
    }
};

//
// ****************************************************************************
// MyShutdownBlockReasonCreate a MyShutdownBlockReasonDestroy
//
// Vista+: dynamically obtain functions for setting/clearing shutdown block reasons
//

BOOL MyShutdownBlockReasonCreate(HWND hWnd, LPCWSTR pwszReason)
{
    typedef BOOL(WINAPI * FT_ShutdownBlockReasonCreate)(HWND hWnd, LPCWSTR pwszReason);
    static FT_ShutdownBlockReasonCreate shutdownBlockReasonCreate = NULL;
    if (shutdownBlockReasonCreate == NULL && User32DLL != NULL && WindowsVistaAndLater)
    {
        shutdownBlockReasonCreate = (FT_ShutdownBlockReasonCreate)GetProcAddress(User32DLL,
                                                                                 "ShutdownBlockReasonCreate"); // Min: Vista
    }
    if (shutdownBlockReasonCreate != NULL)
        return shutdownBlockReasonCreate(hWnd, pwszReason);
    SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
    return FALSE;
}

BOOL MyShutdownBlockReasonDestroy(HWND hWnd)
{
    typedef BOOL(WINAPI * FT_ShutdownBlockReasonDestroy)(HWND hWnd);
    static FT_ShutdownBlockReasonDestroy shutdownBlockReasonDestroy = NULL;
    if (shutdownBlockReasonDestroy == NULL && User32DLL != NULL && WindowsVistaAndLater)
    {
        shutdownBlockReasonDestroy = (FT_ShutdownBlockReasonDestroy)GetProcAddress(User32DLL,
                                                                                   "ShutdownBlockReasonDestroy"); // Min: Vista
    }
    if (shutdownBlockReasonDestroy != NULL)
        return shutdownBlockReasonDestroy(hWnd);
    SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
    return FALSE;
}

//
// ****************************************************************************
// CMainWindow
//

VOID CALLBACK SkipOneARTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime)
{
    SkipOneActivateRefresh = FALSE;
    KillTimer(hwnd, idEvent);
}

void CMainWindow::SafeHandleMenuNewMsg2(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult)
{
    __try
    {
        IContextMenu3* contextMenu3 = NULL;
        *plResult = 0;
        if (SUCCEEDED(ContextMenuNew->GetMenu2()->QueryInterface(IID_IContextMenu3, (void**)&contextMenu3)))
        {
            HRESULT hr = contextMenu3->HandleMenuMsg2(uMsg, wParam, lParam, plResult);
            contextMenu3->Release();
            if (SUCCEEDED(hr))
                return;
        }
        // the menu is destroyed directly from the menu it was attached to
        ContextMenuNew->GetMenu2()->HandleMenuMsg(uMsg, wParam, lParam); // this call occasionally crashes
    }
    __except (SHELL_EXTENSION_EXCEPTION_FILTER)
    {
        TRACE_E("Faulty shell extension threw an exception in HandleMenuMsg (main New menu).");
        MenuNewExceptionHasOccured++;
        if (ContextMenuNew != NULL)
            ContextMenuNew->Release(); // substitute for calling ReleaseMenuNew
                                       //    ReleaseMenuNew();
    }
}

void CMainWindow::PostChangeOnPathNotification(const char* path, BOOL includingSubdirs)
{
    CALL_STACK_MESSAGE3("CMainWindow::PostChangeOnPathNotification(%s, %d)", path, includingSubdirs);

    HANDLES(EnterCriticalSection(&DispachChangeNotifCS));

    // add this notification to the array (for later processing)
    try
    {
        ChangeNotifArray.push_back(CChangeNotifData{path, includingSubdirs});
    }
    catch (const std::bad_alloc&)
    {
        // Notifications are best effort; preserve the existing low-memory
        // behavior and always release the dispatch lock below.
        TRACE_E(LOW_MEMORY);
    }

    // post a request to distribute path change notifications
    HANDLES(EnterCriticalSection(&TimeCounterSection));
    int t1 = MyTimeCounter++;
    HANDLES(LeaveCriticalSection(&TimeCounterSection));
    PostMessage(HWindow, WM_USER_DISPACHCHANGENOTIF, 0, t1);

    HANDLES(LeaveCriticalSection(&DispachChangeNotifCS));
}

void CMainWindowWindowProcAux(IContextMenu* menu2, CMINVOKECOMMANDINFO& ici)
{
    CALL_STACK_MESSAGE_NONE

    // temporarily lower the thread priority so a misbehaving shell extension does not hog the CPU
    HANDLE hThread = GetCurrentThread(); // pseudo-handle, no need to release
    int oldThreadPriority = GetThreadPriority(hThread);
    SetThreadPriority(hThread, THREAD_PRIORITY_NORMAL);

    __try
    {
        menu2->InvokeCommand(&ici);
    }
    __except (SHELL_EXTENSION_EXCEPTION_FILTER)
    {
        TRACE_E("Faulty shell extension threw an exception in InvokeCommand (main window).");
        ICExceptionHasOccured++;
    }

    SetThreadPriority(hThread, oldThreadPriority);
}

void BroadcastConfigChanged()
{
    // Internal Viewer and Find: refresh all windows (for example after global font change)
    ViewerWindowQueue.BroadcastMessage(WM_USER_CFGCHANGED, 0, 0);
    FindDialogQueue.BroadcastMessage(WM_USER_CFGCHANGED, 0, 0);
}

void CMainWindow::FillViewModeMenu(CMenuPopup* popup, int firstIndex, int type)
{
    char buff[VIEW_NAME_MAX + 10];

    DWORD fistCMID;
    DWORD extraCMID;
    CFilesWindow* panel;

    switch (type)
    {
    case 0:
    {
        fistCMID = CM_ACTIVEMODE_1;
        extraCMID = CM_ACTIVEEXTRAMODE_MIN;
        panel = GetActivePanel();
        break;
    }

    case 1:
    {
        fistCMID = CM_LEFTMODE_1;
        extraCMID = CM_LEFTEXTRAMODE_MIN;
        panel = LeftPanel;
        break;
    }

    case 2:
    {
        fistCMID = CM_RIGHTMODE_1;
        extraCMID = CM_RIGHTEXTRAMODE_MIN;
        panel = RightPanel;
        break;
    }

    default:
    {
        TRACE_E("Uknown type=" << type);
        return;
    }
    }

    MENU_ITEM_INFO mii;
    mii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_STATE |
               MENU_MASK_ID /*| MENU_MASK_SKILLLEVEL*/;
    mii.Type = MENU_TYPE_STRING | MENU_TYPE_RADIOCHECK;
    mii.String = buff;
    int i;
    for (i = 0; i < ViewTemplates.GetCount(); i++)
    {
        if (i == 0) // tree view is not shown yet
            continue;

        CViewTemplate* tmpl = ViewTemplates.Get(i);
        if (tmpl->Name[0] != 0)
        {
            if (i < VIEW_TEMPLATES_COUNT)
                sprintf(buff, "%s\tAlt+%d", tmpl->Name, i < VIEW_TEMPLATES_COUNT - 1 ? i + 1 : 0);
            else
                lstrcpyn(buff, tmpl->Name, _countof(buff));

            if (i < VIEW_TEMPLATES_COUNT)
                mii.ID = fistCMID + i;
            else
            {
                int extraIndex = i - VIEW_TEMPLATES_COUNT;
                if (extraIndex > CM_ACTIVEEXTRAMODE_MAX - CM_ACTIVEEXTRAMODE_MIN)
                    break;
                mii.ID = extraCMID + extraIndex;
            }

            //      mii.SkillLevel = MENU_LEVEL_INTERMEDIATE | MENU_LEVEL_ADVANCED;
            //      if (i > 2)
            //        mii.SkillLevel |= MENU_LEVEL_BEGINNER;

            mii.State = panel->ViewTemplate == tmpl ? MENU_STATE_CHECKED : 0;

            popup->InsertItem(firstIndex, TRUE, &mii);
            firstIndex++;
        }
    }
}

void CMainWindow::SetDoNotLoadAnyPlugins(BOOL doNotLoad)
{
    if (doNotLoad)
    {
        DoNotLoadAnyPlugins = TRUE;
    }
    else
    {
        DoNotLoadAnyPlugins = FALSE;
        if (!CriticalShutdown)
        {
            HANDLES(EnterCriticalSection(&TimeCounterSection));
            int t1 = MyTimeCounter++;
            int t2 = MyTimeCounter++;
            HANDLES(LeaveCriticalSection(&TimeCounterSection));

            if (LeftPanel->GetViewMode() == vmThumbnails)
            {
                PostMessage(LeftPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1); // ensure the icon cache is refilled (thumbnails can be shown again)
            }
            if (RightPanel->GetViewMode() == vmThumbnails)
            {
                PostMessage(RightPanel->HWindow, WM_USER_REFRESH_DIR, 0, t2); // ensure the icon cache is refilled (thumbnails can be shown again)
            }
        }
    }
}

void CMainWindow::ShowHideTwoDriveBarsInternal(BOOL show)
{
    LockWindowUpdate(HWindow);

    if (show)
    {
        REBARBANDINFO rbi;
        rbi.cbSize = sizeof(REBARBANDINFO);

        int count = (int)SendMessage(HTopRebar, RB_GETBANDCOUNT, 0, 0);
        // drive bar 1
        int index = (int)SendMessage(HTopRebar, RB_IDTOINDEX, BANDID_DRIVEBAR, 0);
        SendMessage(HTopRebar, RB_MOVEBAND, (WPARAM)index, (LPARAM)count - 1);
        rbi.fMask = RBBIM_STYLE;
        rbi.fStyle = RBBS_NOGRIPPER | RBBS_BREAK;
        SendMessage(HTopRebar, RB_SETBANDINFO, count - 1, (LPARAM)&rbi);

        // drive bar 2
        index = (int)SendMessage(HTopRebar, RB_IDTOINDEX, BANDID_DRIVEBAR2, 0);
        SendMessage(HTopRebar, RB_MOVEBAND, (WPARAM)index, (LPARAM)count - 1);
        rbi.fMask = RBBIM_STYLE;
        rbi.fStyle = RBBS_NOGRIPPER;
        SendMessage(HTopRebar, RB_SETBANDINFO, count - 1, (LPARAM)&rbi);
    }
    else
    {
        int index = (int)SendMessage(HTopRebar, RB_IDTOINDEX, BANDID_DRIVEBAR, 0);
        SendMessage(HTopRebar, RB_SHOWBAND, index, FALSE);

        index = (int)SendMessage(HTopRebar, RB_IDTOINDEX, BANDID_DRIVEBAR2, 0);
        SendMessage(HTopRebar, RB_SHOWBAND, index, FALSE);
    }

    LockWindowUpdate(NULL);
}

int CMainWindow::GetSplitBarWidth()
{
    if (MiddleToolBar != NULL && MiddleToolBar->HWindow != NULL)
        return 2 * SPLIT_LINE_WIDTH + MiddleToolBar->GetNeededWidth();
    else
        return SPLIT_LINE_WIDTH;
}

BOOL CMainWindow::IsPanelZoomed(BOOL leftPanel)
{
    if (PanelZoomedState == 1)
        return leftPanel;
    if (PanelZoomedState == 2)
        return !leftPanel;

    if (leftPanel)
        return SplitPosition >= 0.99;
    else
    {
        double minSplitForTree = 0.0;
        if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
        {
            int splitWidth = GetSplitBarWidth();
            int totalPanelsWidth = WindowWidth - 2 - splitWidth;
            if (totalPanelsWidth > 0)
            {
                int treeHeaderH = LeftPanel->GetTreeViewHeaderHeight();
                if (LeftTabWindow != NULL)
                    treeHeaderH = LeftTabWindow->GetNeededHeight();
                int treeLeftWidth = 0;
                if (LeftPanel->TreeViewAutoHide)
                    treeLeftWidth = treeHeaderH;
                else
                    treeLeftWidth = LeftPanel->GetTreeViewWidth(totalPanelsWidth) + 4;
                if (treeLeftWidth > 0)
                {
                    int splitPosNum = treeLeftWidth + 1 - splitWidth;
                    if (splitPosNum < 1)
                        splitPosNum = 1;
                    minSplitForTree = (double)splitPosNum / (totalPanelsWidth + 1);
                }
            }
        }
        return SplitPosition <= 0.001 || (minSplitForTree > 0.001 && SplitPosition <= minSplitForTree + 0.0001);
    }
}

void CMainWindow::ToggleSmartColumnMode(CFilesWindow* panel)
{
    if (panel->GetViewMode() == vmDetailed) // the panel must be running in detailed mode
    {
        if (panel->Columns.Count < 1)
            return;
        CColumn* column = &panel->Columns[0];
        BOOL leftPanel = (panel == LeftPanel);
        BOOL smartMode = !(!column->FixedWidth &&
                           (leftPanel && panel->ViewTemplate->LeftSmartMode ||
                            !leftPanel && panel->ViewTemplate->RightSmartMode));
        if (smartMode && column->FixedWidth)
        { // smart mode works only for elastic columns (must be changed in the view template)
            if (leftPanel)
                panel->ViewTemplate->Columns[0].LeftFixedWidth = 0;
            else
                panel->ViewTemplate->Columns[0].RightFixedWidth = 0;
        }
        if (leftPanel)
        {
            panel->ViewTemplate->LeftSmartMode = smartMode;
            LeftPanel->SelectViewTemplate(LeftPanel->GetViewTemplateIndex(), TRUE, FALSE, VALID_DATA_ALL, TRUE);
        }
        else
        {
            panel->ViewTemplate->RightSmartMode = smartMode;
            RightPanel->SelectViewTemplate(RightPanel->GetViewTemplateIndex(), TRUE, FALSE, VALID_DATA_ALL, TRUE);
        }
    }
}

BOOL CMainWindow::GetSmartColumnMode(CFilesWindow* panel)
{
    if (panel->Columns.Count < 1)
        return FALSE;
    CColumn* column = &panel->Columns[0];
    BOOL smartMode = (!column->FixedWidth &&
                      (panel == LeftPanel && panel->ViewTemplate->LeftSmartMode ||
                       panel == RightPanel && panel->ViewTemplate->RightSmartMode));
    return smartMode;
}

void CMainWindow::SafeHandleMenuChngDrvMsg2(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult)
{
    CALL_STACK_MESSAGE_NONE
    __try
    {
        IContextMenu3* contextMenu3 = NULL;
        *plResult = 0;
        if (SUCCEEDED(ContextMenuChngDrv->QueryInterface(IID_IContextMenu3, (void**)&contextMenu3)))
        {
            HRESULT hr = contextMenu3->HandleMenuMsg2(uMsg, wParam, lParam, plResult);
            contextMenu3->Release();
            if (SUCCEEDED(hr))
                return;
        }
        ContextMenuChngDrv->HandleMenuMsg(uMsg, wParam, lParam);
    }
    __except (SHELL_EXTENSION_EXCEPTION_FILTER)
    {
        TRACE_E("Faulty shell extension threw an exception in HandleMenuMsg (Change Drive menu).");
    }
}

void CMainWindow::ApplyCommandLineParams(const CCommandLineParams* cmdLineParams, BOOL setActivePanelAndPanelPaths)
{
    if (setActivePanelAndPanelPaths)
    {
        // first set the active panel
        if (cmdLineParams->ActivatePanel == 1 && GetActivePanel() == RightPanel ||
            cmdLineParams->ActivatePanel == 2 && GetActivePanel() == LeftPanel)
        {
            ChangePanel(FALSE);
        }
        // then we can set the path in the active panel
        if (cmdLineParams->LeftPath[0] == 0 && cmdLineParams->RightPath[0] == 0 && cmdLineParams->ActivePath[0] != 0)
            GetActivePanel()->ChangeDir(cmdLineParams->ActivePath); // makes no sense to combine with setting the left/right panel
        else
        {
            if (cmdLineParams->LeftPath[0] != 0)
                LeftPanel->ChangeDir(cmdLineParams->LeftPath);
            if (cmdLineParams->RightPath[0] != 0)
                RightPanel->ChangeDir(cmdLineParams->RightPath);
        }
    }

    if (cmdLineParams->SetMainWindowIconIndex)
    {
        Configuration.MainWindowIconIndexForced = cmdLineParams->MainWindowIconIndex;
        SetWindowIcon();
    }
    if (cmdLineParams->SetTitlePrefix)
    {
        Configuration.UseTitleBarPrefixForced = TRUE;
        lstrcpyn(Configuration.TitleBarPrefixForced, cmdLineParams->TitlePrefix, TITLE_PREFIX_MAX);
        SetWindowTitle();
    }
}

BOOL CMainWindow::SHChangeNotifyInitialize()
{
    if (SHChangeNotifyRegisterID != 0)
    {
        TRACE_E("SHChangeNotifyRegisterID != 0");
        return FALSE;
    }

    LPITEMIDLIST pidl;
    if (!SUCCEEDED(SHGetSpecialFolderLocation(HWindow, CSIDL_DESKTOP, &pidl)))
    {
        TRACE_E("SHGetSpecialFolderLocation failed on CSIDL_DESKTOP");
        return FALSE;
    }

    SHChangeNotifyEntry entry;
    entry.pidl = pidl;
    entry.fRecursive = TRUE;

    // message WM_USER_SHCHANGENOTIFY, which will be delivered to us on notifications, crosses process boundaries
    // by using the constant SHCNRF_NewDelivery (also known as SHCNF_NO_PROXY) we assume responsibility
    // for accessing the memory passed with the message (via SHChangeNotification_Lock) and tell the OS not to
    // create proxy windows (note: a bug has been reported on XP where the proxy window is created but not destroyed):
    // http://groups.google.com/groups?selm=3CDFD449.6BA0CDB4%40ic.ac.uk&output=gplain
    //
    // through SHCNE_ASSOCCHANGED we receive notifications about association changes
    SHChangeNotifyRegisterID = SHChangeNotifyRegister(HWindow, SHCNRF_ShellLevel | SHCNRF_NewDelivery,
                                                      SHCNE_MEDIAINSERTED | SHCNE_MEDIAREMOVED | SHCNE_DRIVEREMOVED |
                                                          SHCNE_DRIVEADD | SHCNE_NETSHARE | SHCNE_NETUNSHARE |
                                                          SHCNE_DRIVEADDGUI | SHCNE_ASSOCCHANGED | SHCNE_UPDATEITEM,
                                                      WM_USER_SHCHANGENOTIFY,
                                                      1, &entry);

    // dealokace pidl
    IMalloc* alloc;
    if (SUCCEEDED(CoGetMalloc(1, &alloc)))
    {
        alloc->Free(pidl);
        alloc->Release();
    }

    return TRUE;
}

BOOL CMainWindow::SHChangeNotifyRelease()
{
    if (SHChangeNotifyRegisterID != 0)
    {
        SHChangeNotifyDeregister(SHChangeNotifyRegisterID);
        SHChangeNotifyRegisterID = 0;
    }
    return TRUE;
}

typedef WINSHELLAPI BOOL(WINAPI* FT_FileIconInit)(
    BOOL bFullInit);

BOOL CMainWindow::OnAssociationsChangedNotification(BOOL showWaitWnd)
{
    // tweak the icon size

    LoadSaveToRegistryMutex.Enter(); // users reported shrunken icons, see https://forum.altap.cz/viewtopic.php?t=638
    // this synchronization ensures that two Salamanders do not interfere with each other
    // unfortunately the trick with changing "Shell Icon Size" to rebuild the cache is used by many tools (including Tweak UI),
    // so if they refresh at the same time as Salamander, conflicts occur
    // we try to avoid this by postponing the following mess using IDT_ASSOCIATIONSCHNG

    HKEY hKey;
    if (HANDLES(RegOpenKeyEx(HKEY_CURRENT_USER, "Control Panel\\Desktop\\WindowMetrics", 0, KEY_READ | KEY_WRITE, &hKey)) == ERROR_SUCCESS)
    {
        // older SHELL32.DLL versions may not export this, fileIconInit will be NULL
        FT_FileIconInit fileIconInit = NULL;
        fileIconInit = (FT_FileIconInit)GetProcAddress(Shell32DLL, MAKEINTRESOURCE(660)); // no header available

        char size[50];
        BOOL deleteVal = FALSE;
        if (!GetValueAux(NULL, hKey, "Shell Icon Size", REG_SZ, size, 50))
        {
            // The values for the icon size are Shell Icon Size and
            // Shell Small Icon Size (both are stored as strings - not
            // DWORDs). You only need to change one of them to cause
            // the refresh to happen (typically the large icon size). If those
            // values don't exist, the shell uses the SM_CXICON metric
            // (GetSystemMetrics) as the default size for large icons, and
            // half of that for the small icon size. If you're trying to cause
            // a refresh and the registry entry doesn't exist, you can just
            // assume that the size is set to SM_CXICON.
            sprintf(size, "%d", GetSystemMetrics(SM_CXICON));
            deleteVal = TRUE;
        }
        int val = atoi(size);
        if (val > 0) // unfortunately (according to net) users set icon sizes randomly (72, 96, 128, etc.) so we cannot filter out "strange" sizes
        {
            IgnoreWM_SETTINGCHANGE = TRUE;

            sprintf(size, "%d", val - 1);
            SetValueAux(NULL, hKey, "Shell Icon Size", REG_SZ, size, -1);
            SendMessage(MainWindow->HWindow, WM_SETTINGCHANGE, SPI_SETICONMETRICS, (LPARAM) "WindowMetrics");
            if (fileIconInit != NULL)
                fileIconInit(FALSE);
            sprintf(size, "%d", val);
            SetValueAux(NULL, hKey, "Shell Icon Size", REG_SZ, size, -1);
            SendMessage(MainWindow->HWindow, WM_SETTINGCHANGE, SPI_SETICONMETRICS, (LPARAM) "WindowMetrics");
            if (fileIconInit != NULL)
                fileIconInit(TRUE);
            if (deleteVal)
                RegDeleteValue(hKey, "Shell Icon Size"); // clean up after ourselves
            HANDLES(RegCloseKey(hKey));

            IgnoreWM_SETTINGCHANGE = FALSE;
        }
    }

    LoadSaveToRegistryMutex.Leave();

    /*
  if (fileIconInit != NULL)
    fileIconInit(TRUE);

  // debug icon display
  SHFILEINFO shi;
  HIMAGELIST systemIL = (HIMAGELIST)SHGetFileInfo("C:\\TEST.QWE", 0, &shi, sizeof(shi),
                                       SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_SHELLICONSIZE);
  TRACE_I("systemIL="<<hex<<systemIL <<" index="<<dec<<shi.iIcon);
  if (systemIL != NULL)
  {
    HDC hDC = GetWindowDC(MainWindow->HWindow);
    ImageList_Draw(systemIL, shi.iIcon, hDC, 0, 0, ILD_NORMAL);
    ImageList_Draw(systemIL, shi.iIcon, hDC, 0, 25, ILD_NORMAL);
    ReleaseDC(MainWindow->HWindow, hDC);
  }
  */

    // our own associations refresh
    BOOL lCanDrawItems = LeftPanel->CanDrawItems;
    LeftPanel->CanDrawItems = FALSE;
    BOOL rCanDrawItems = RightPanel->CanDrawItems;
    RightPanel->CanDrawItems = FALSE;
    Associations.Release();
    Associations.ReadAssociations(showWaitWnd);
    LeftPanel->CanDrawItems = lCanDrawItems;
    RightPanel->CanDrawItems = rCanDrawItems;
    HANDLES(EnterCriticalSection(&TimeCounterSection));
    int t1 = MyTimeCounter++;
    int t2 = MyTimeCounter++;
    HANDLES(LeaveCriticalSection(&TimeCounterSection));
    SendMessage(LeftPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
    SendMessage(RightPanel->HWindow, WM_USER_REFRESH_DIR, 0, t2);

    return TRUE;
}

void CMainWindow::RebuildDriveBarsIfNeeded(BOOL useDrivesMask, DWORD drivesMask, BOOL checkCloudStorages,
                                           DWORD cloudStoragesMask)
{
    if ((DriveBar != NULL && DriveBar->HWindow != NULL) || (DriveBar2 != NULL && DriveBar2->HWindow != NULL))
    {
        if (!useDrivesMask)
        {
            DWORD netDrives; // bit array of network drives
            GetNetworkDrives(netDrives, NULL);
            drivesMask = GetLogicalDrives() | netDrives;
        }

        CDriveBar* copyDrivesListFrom = NULL;
        char* liveWslSignature = BuildWslDistributionSignatureAlloc();
        const char* liveWsl = liveWslSignature != NULL ? liveWslSignature : "";
        if (DriveBar != NULL && DriveBar->HWindow != NULL)
        {
            if (DriveBar->GetCachedDrivesMask() != drivesMask ||
                checkCloudStorages && DriveBar->GetCachedCloudStoragesMask() != cloudStoragesMask ||
                strcmp(DriveBar->GetCachedWslSignature(), liveWsl) != 0)
            {
                // notifications about drive changes or cloud storage availability do not work; rebuild the drive bar manually
                TRACE_I("Forced drives rebuild for DriveBar!");
                DriveBar->RebuildDrives();
                copyDrivesListFrom = DriveBar;
            }
        }
        if (DriveBar2 != NULL && DriveBar2->HWindow != NULL)
        {
            if (DriveBar2->GetCachedDrivesMask() != drivesMask ||
                checkCloudStorages && DriveBar2->GetCachedCloudStoragesMask() != cloudStoragesMask ||
                strcmp(DriveBar2->GetCachedWslSignature(), liveWsl) != 0)
            {
                // notifications about drive changes or cloud storage availability do not work; rebuild the drive bar manually
                TRACE_I("Forced drives rebuild for DriveBar2!");
                DriveBar2->RebuildDrives(copyDrivesListFrom);
            }
        }
        if (liveWslSignature != NULL)
            free(liveWslSignature);
    }
}

void CMainWindow::UpdateRebarVisuals()
{
    if (HTopRebar == NULL)
        return;

    const BOOL useDark = DarkModeShouldUseDarkColors();

    // The rebar is created before the user can switch the color scheme. When
    // switching from a light scheme to Windows Dark Mode in Configuration, it
    // may still keep the light/classic theme and border colors until restart.
    // Re-apply the same theme/style choices used during creation every time
    // colors are refreshed.
    // Reset the previous explicit theme first. The light scheme disables visual
    // styles with SetWindowTheme(" ", " "), and switching directly from that
    // state to DarkMode_Explorer can leave the old light non-client/border
    // colors cached until restart.
    SetWindowTheme(HTopRebar, nullptr, nullptr);
    if (useDark)
    {
        SetWindowTheme(HTopRebar, L"DarkMode_Explorer", nullptr);
        SendMessage(HTopRebar, RB_SETBKCOLOR, 0, (LPARAM)DarkModeGetColors().background);
        SendMessage(HTopRebar, RB_SETTEXTCOLOR, 0, (LPARAM)DarkModeGetColors().readableText);
        COLORSCHEME colorScheme = {0};
        colorScheme.dwSize = sizeof(colorScheme);
        colorScheme.clrBtnHighlight = RGB(0x38, 0x38, 0x38);
        colorScheme.clrBtnShadow = RGB(0x38, 0x38, 0x38);
        SendMessage(HTopRebar, RB_SETCOLORSCHEME, 0, (LPARAM)&colorScheme);
    }
    else
    {
        SetWindowTheme(HTopRebar, (L" "), (L" "));
        SendMessage(HTopRebar, RB_SETBKCOLOR, 0, (LPARAM)CLR_DEFAULT);
        SendMessage(HTopRebar, RB_SETTEXTCOLOR, 0, (LPARAM)CLR_DEFAULT);
        COLORSCHEME colorScheme = {0};
        colorScheme.dwSize = sizeof(colorScheme);
        colorScheme.clrBtnHighlight = CLR_DEFAULT;
        colorScheme.clrBtnShadow = CLR_DEFAULT;
        SendMessage(HTopRebar, RB_SETCOLORSCHEME, 0, (LPARAM)&colorScheme);
    }
    DarkModeApplyWindow(HTopRebar);

    const int bandCount = (int)SendMessage(HTopRebar, RB_GETBANDCOUNT, 0, 0);
    for (int i = 0; i < bandCount; ++i)
    {
        REBARBANDINFO rbi = {0};
        rbi.cbSize = sizeof(rbi);
        rbi.fMask = RBBIM_CHILD | RBBIM_ID;
        if (SendMessage(HTopRebar, RB_GETBANDINFO, i, (LPARAM)&rbi) != 0 && rbi.hwndChild != NULL)
        {
            int neededHeight = 0;
            switch (rbi.wID)
            {
            case BANDID_MENU:
                if (MenuBar != NULL)
                    neededHeight = MenuBar->GetNeededHeight();
                break;
            case BANDID_TOPTOOLBAR:
                if (TopToolBar != NULL)
                    neededHeight = TopToolBar->GetNeededHeight();
                break;
            case BANDID_PLUGINSBAR:
                if (PluginsBar != NULL)
                    neededHeight = PluginsBar->GetNeededHeight();
                break;
            case BANDID_UMTOOLBAR:
                if (UMToolBar != NULL)
                    neededHeight = UMToolBar->GetNeededHeight();
                break;
            case BANDID_HPTOOLBAR:
                if (HPToolBar != NULL)
                    neededHeight = HPToolBar->GetNeededHeight();
                break;
            case BANDID_DRIVEBAR:
                if (DriveBar != NULL)
                    neededHeight = DriveBar->GetNeededHeight();
                break;
            case BANDID_DRIVEBAR2:
                if (DriveBar2 != NULL)
                    neededHeight = DriveBar2->GetNeededHeight();
                break;
            }

            if (neededHeight > 0)
            {
                // Native RBS_BANDBORDERS used to reserve vertical pixels between
                // toolbar rows.  It is disabled in dark mode because it paints a
                // white border after switching schemes at runtime, so reserve the
                // same row separator space ourselves and draw it in darkmode.cpp.
                REBARBANDINFO sizeInfo = {0};
                sizeInfo.cbSize = sizeof(sizeInfo);
                sizeInfo.fMask = RBBIM_CHILDSIZE;
                sizeInfo.cxMinChild = 10;
                sizeInfo.cyMinChild = neededHeight + (useDark ? 2 : 0);
                SendMessage(HTopRebar, RB_SETBANDINFO, i, (LPARAM)&sizeInfo);
            }

            DarkModeApplyTree(rbi.hwndChild);
            RedrawWindow(rbi.hwndChild, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        }
    }

    DWORD style = (DWORD)GetWindowLongPtr(HTopRebar, GWL_STYLE);
    DWORD desiredStyle = style;
    if (useDark)
        desiredStyle &= ~(WS_BORDER | RBS_BANDBORDERS);
    else
        desiredStyle |= WS_BORDER | RBS_BANDBORDERS;

    if (desiredStyle != style)
    {
        SetWindowLongPtr(HTopRebar, GWL_STYLE, desiredStyle);
        SetWindowPos(HTopRebar, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    DarkModeApplyRebarSeparators(HTopRebar);
    RedrawWindow(HTopRebar, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
}


static HANDLE SetThreadDPIAwarenessForRefresh()
{
    typedef HANDLE(WINAPI * FSetThreadDpiAwarenessContext)(HANDLE dpiContext);
    static FSetThreadDpiAwarenessContext setThreadDpiAwarenessContext = NULL;
    static BOOL loaded = FALSE;
    if (!loaded)
    {
        HMODULE user32 = GetModuleHandle("user32.dll");
        if (user32 != NULL)
            setThreadDpiAwarenessContext = (FSetThreadDpiAwarenessContext)GetProcAddress(user32, "SetThreadDpiAwarenessContext");
        loaded = TRUE;
    }
    if (setThreadDpiAwarenessContext != NULL)
        return setThreadDpiAwarenessContext((HANDLE)-4 /* DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 */);
    return NULL;
}

static void RestoreThreadDPIAwarenessAfterRefresh(HANDLE oldContext)
{
    typedef HANDLE(WINAPI * FSetThreadDpiAwarenessContext)(HANDLE dpiContext);
    static FSetThreadDpiAwarenessContext setThreadDpiAwarenessContext = NULL;
    static BOOL loaded = FALSE;
    if (!loaded)
    {
        HMODULE user32 = GetModuleHandle("user32.dll");
        if (user32 != NULL)
            setThreadDpiAwarenessContext = (FSetThreadDpiAwarenessContext)GetProcAddress(user32, "SetThreadDpiAwarenessContext");
        loaded = TRUE;
    }
    if (setThreadDpiAwarenessContext != NULL && oldContext != NULL)
        setThreadDpiAwarenessContext(oldContext);
}

static BOOL DPIRefreshInProgress = FALSE;
static BOOL DPIRefreshPosted = FALSE;
static BOOL DPIInSizeMove = FALSE;
static int PendingDPI = 0;
static BOOL PendingDPIWindowRectApplied = FALSE;
static BOOL DPIWindowRectAlreadyApplied = FALSE;
static int MainWindowContentDPI = 0;
static int InitialSessionDPI = 0;
static BOOL DPIChangePromptShown = FALSE;
static WINDOWPLACEMENT PreSuspendWindowPlacement = {sizeof(WINDOWPLACEMENT)};
static BOOL PreSuspendWindowPlacementValid = FALSE;
static BOOL ResumeWindowPlacementPending = FALSE;

static void ScheduleDPIReconciliation(HWND hWindow)
{
    if (DPIRefreshPosted || hWindow == NULL)
        return;

    // Query only after the broadcast handler unwinds. During WM_SETTINGCHANGE
    // GetDpiForWindow can still report the old value.
    PendingDPI = 0;
    PendingDPIWindowRectApplied = FALSE;
    DPIRefreshPosted = TRUE;
    PostMessage(hWindow, WM_USER_APPLY_DPI_CHANGE, 0, 0);
}

static void ScheduleResumeWindowPlacementRestore(HWND hWindow)
{
    if (!PreSuspendWindowPlacementValid)
        return;

    ResumeWindowPlacementPending = TRUE;
    KillTimer(hWindow, IDT_RESTOREWINDOWPLACEMENT);
    SetTimer(hWindow, IDT_RESTOREWINDOWPLACEMENT, 1000, NULL);
}

static void RestorePreSuspendWindowPlacement(HWND hWindow)
{
    KillTimer(hWindow, IDT_RESTOREWINDOWPLACEMENT);
    ResumeWindowPlacementPending = FALSE;
    if (!PreSuspendWindowPlacementValid)
        return;

    WINDOWPLACEMENT placement = PreSuspendWindowPlacement;
    PreSuspendWindowPlacementValid = FALSE;
    MultiMonEnsureRectVisible(&placement.rcNormalPosition, FALSE);
    SetWindowPlacement(hWindow, &placement);
}

static BOOL DWMInteractiveMoveActive = FALSE;

static void FlushDWMForInteractiveMove()
{
    typedef HRESULT(WINAPI * FDwmFlush)();
    static FDwmFlush dwmFlush = NULL;
    static BOOL loaded = FALSE;
    if (!loaded)
    {
        HMODULE dwmApi = GetModuleHandleW(L"dwmapi.dll");
        if (dwmApi != NULL)
            dwmFlush = reinterpret_cast<FDwmFlush>(GetProcAddress(dwmApi, "DwmFlush"));
        loaded = TRUE;
    }
    if (dwmFlush != NULL)
        dwmFlush();
}

void CMainWindow::RefreshDPI(BOOL force, int dpi, const RECT* suggestedRect)
{
    if (DPIRefreshInProgress)
        return;

    DPIRefreshInProgress = TRUE;

    int oldDPI = MainWindowContentDPI > 0 ? MainWindowContentDPI : GetSystemDPI();
    int newDPI = dpi > 0 ? dpi : GetDPIForWindow(HWindow);
    SetSystemDPI(newDPI);

    if (!force && newDPI == oldDPI)
    {
        DPIRefreshInProgress = FALSE;
        return;
    }

    TraceDPIState("RefreshDPI", HWindow);
    HANDLE oldThreadDPIContext = SetThreadDPIAwarenessForRefresh();

    if (suggestedRect != NULL)
    {
        SetWindowPos(HWindow, NULL, suggestedRect->left, suggestedRect->top,
                     suggestedRect->right - suggestedRect->left,
                     suggestedRect->bottom - suggestedRect->top,
                     SWP_NOACTIVATE | SWP_NOZORDER);
    }
    else if (DPIWindowRectAlreadyApplied)
    {
        DPIWindowRectAlreadyApplied = FALSE;
    }
    else if (oldDPI > 0 && newDPI > 0 && oldDPI != newDPI)
    {
        RECT windowRect;
        if (GetWindowRect(HWindow, &windowRect))
        {
            int width = windowRect.right - windowRect.left;
            int height = windowRect.bottom - windowRect.top;
            SetWindowPos(HWindow, NULL, windowRect.left, windowRect.top,
                         MulDiv(width, newDPI, oldDPI), MulDiv(height, newDPI, oldDPI),
                         SWP_NOACTIVATE | SWP_NOZORDER);
        }
    }

    if (LeftPanel == NULL || RightPanel == NULL)
    {
        RestoreThreadDPIAwarenessAfterRefresh(oldThreadDPIContext);
        DPIRefreshInProgress = FALSE;
        return;
    }

    ColorsChanged(TRUE, FALSE, TRUE);
    SetFont(newDPI);
    SetEnvFont();

    // SetFont()/SetEnvFont() normally post WM_SIZE and panel refresh messages.
    // During a DPI transition we must complete the layout synchronously before
    // any follow-up WM_SETTINGCHANGE/WM_DISPLAYCHANGE can repaint the old-sized
    // controls and make the window appear to snap back to the previous DPI.
    RECT clientRect;
    if (GetClientRect(HWindow, &clientRect))
        SendMessage(HWindow, WM_SIZE, SIZE_RESTORED,
                    MAKELONG(clientRect.right - clientRect.left, clientRect.bottom - clientRect.top));
    LayoutWindows();

    GetShortcutOverlay();

    // Force all file-panel icon sources to be rebuilt at the new pixel size.
    // Panel icon caches hold per-directory icons, while Associations owns shared
    // extension/default icons used by the listboxes.  CAssociations::Release()
    // keeps its old image lists alive, so use Destroy() here; otherwise the
    // same ICONSIZE_16/32 enum can keep reusing old-DPI bitmaps after the
    // IconSizes[] pixel values changed.
    BOOL leftCanDrawItems = LeftPanel->CanDrawItems;
    BOOL rightCanDrawItems = RightPanel->CanDrawItems;
    LeftPanel->CanDrawItems = FALSE;
    RightPanel->CanDrawItems = FALSE;

    LeftPanel->SleepIconCacheThread();
    LeftPanel->IconCache->Destroy();
    LeftPanel->IconCacheValid = FALSE;
    LeftPanel->EndOfIconReadingTime = GetTickCount() - 10000;
    LeftPanel->UseThumbnails = FALSE;
    RightPanel->SleepIconCacheThread();
    RightPanel->IconCache->Destroy();
    RightPanel->IconCacheValid = FALSE;
    RightPanel->EndOfIconReadingTime = GetTickCount() - 10000;
    RightPanel->UseThumbnails = FALSE;

    Associations.Destroy();
    Associations.ReadAssociations(FALSE);

    LeftPanel->CanDrawItems = leftCanDrawItems;
    RightPanel->CanDrawItems = rightCanDrawItems;

    LeftPanel->RefreshDirectory(FALSE, TRUE);
    RightPanel->RefreshDirectory(FALSE, TRUE);
    PostMessage(HWindow, WM_USER_REPAINTALLICONS, 0, 0);
    RefreshDiskFreeSpace();
    RedrawWindow(HWindow, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
    Plugins.Event(PLUGINEVENT_SETTINGCHANGE, 0);
    MainWindowContentDPI = newDPI;
    InitialSessionDPI = newDPI;
    DPIChangePromptShown = FALSE;
    RestoreThreadDPIAwarenessAfterRefresh(oldThreadDPIContext);
    DPIRefreshInProgress = FALSE;
}


static BOOL RegisterSessionNotification(HWND hWindow)
{
    typedef BOOL(WINAPI * FWTSRegisterSessionNotification)(HWND hWnd, DWORD dwFlags);
    HMODULE wtsapi32 = LoadLibrary("wtsapi32.dll");
    if (wtsapi32 == NULL)
        return FALSE;

    FWTSRegisterSessionNotification registerSessionNotification =
        (FWTSRegisterSessionNotification)GetProcAddress(wtsapi32, "WTSRegisterSessionNotification");
    if (registerSessionNotification == NULL)
        return FALSE;

    return registerSessionNotification(hWindow, NOTIFY_FOR_THIS_SESSION);
}

static void UnregisterSessionNotification(HWND hWindow)
{
    typedef BOOL(WINAPI * FWTSUnRegisterSessionNotification)(HWND hWnd);
    HMODULE wtsapi32 = GetModuleHandle("wtsapi32.dll");
    if (wtsapi32 == NULL)
        return;

    FWTSUnRegisterSessionNotification unregisterSessionNotification =
        (FWTSUnRegisterSessionNotification)GetProcAddress(wtsapi32, "WTSUnRegisterSessionNotification");
    if (unregisterSessionNotification != NULL)
        unregisterSessionNotification(hWindow);
}

static void RelaunchAfterDPIChange(HWND hWindow)
{
    if (MainWindow != NULL)
        MainWindow->SaveConfig(hWindow, FALSE);

    char cmdLine[32768];
    lstrcpyn(cmdLine, GetCommandLine(), _countof(cmdLine));

    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    if (CreateProcess(NULL, cmdLine, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
    {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        PostMessage(hWindow, WM_CLOSE, 0, 0);
    }
}

static void ShowDPIChangePrompt(HWND hWindow)
{
    if (DPIChangePromptShown)
        return;

    DPIChangePromptShown = TRUE;
    if (SalMessageBox(hWindow, LoadStr(IDS_DPI_CHANGE_RESTART), LoadStr(IDS_DPI_CHANGE_TITLE),
                      MB_OK | MB_ICONINFORMATION) == IDOK)
    {
        RelaunchAfterDPIChange(hWindow);
    }
}

static void PromptIfSessionDPIChanged(HWND hWindow)
{
    int dpi = GetCurrentSessionDPI();
    if (InitialSessionDPI == 0)
    {
        InitialSessionDPI = dpi;
        return;
    }
    if (dpi != InitialSessionDPI)
        ShowDPIChangePrompt(hWindow);
}

void CMainWindow::OnConfiguration(int mode, int param)
{
    if (!SalamanderBusy)
    {
        SalamanderBusy = TRUE; // now BUSY
        LastSalamanderIdleTime = GetTickCount();
    }

    BeginStopRefresh(); // snooper takes a break

    BOOL oldStatusArea = Configuration.StatusArea;
    BOOL oldPanelCaption = Configuration.ShowPanelCaption;
    BOOL oldPanelZoom = Configuration.ShowPanelZoom;
    BOOL oldBranchViewRelativePaths = Configuration.BranchViewRelativePaths;
    BOOL oldTreeViewVisible = Configuration.TreeViewVisible;
    double visibleLeftRatio = GetVisibleLeftPanelRatio();

    UserMenuIconBkgndReader.ResetSysColorsChanged(); // now, we start watching system color changes (icon reload required)
    BOOL readingUMIcons = UserMenuIconBkgndReader.IsReadingIcons();
    if (readingUMIcons) // new icons are on their way to the user menu; show them after configuration is done (on OK reload icons again so newly added ones are read as well)
        UserMenuIconBkgndReader.BeginUserMenuIconsInUse();
    BOOL oldUseCustomPanelFont = UseCustomPanelFont;
    LOGFONT oldLogFont = LogFont;
    BOOL oldUseCustomMenuFont = UseCustomMenuFont;
    LOGFONT oldMenuLogFont = MenuLogFont;
    BOOL oldUsePanelFontForMenu = UsePanelFontForMenu;
    BOOL oldUseCustomPanelContextMenuFont = UseCustomPanelContextMenuFont;
    LOGFONT oldPanelContextMenuLogFont = PanelContextMenuLogFont;
    BOOL oldUsePanelFontForPanelContextMenu = UsePanelFontForPanelContextMenu;
    CConfigurationDlg dlg(GetDetachedAwareDialogParent(HWindow), UserMenuItems, mode, param);
    int res = dlg.Execute(LoadStr(IDS_BUTTON_OK), LoadStr(IDS_BUTTON_CANCEL),
                          LoadStr(IDS_BUTTON_HELP));
    if (readingUMIcons)
        UserMenuIconBkgndReader.EndUserMenuIconsInUse();

    // dialog closed - the user could have changed the clipboard, check it
    IdleRefreshStates = TRUE;  // force status variable check on next Idle
    IdleCheckClipboard = TRUE; // also check the clipboard

    if (res == IDOK) // values changed -> refresh everything possible
    {
        if (dlg.PageView.IsDirty())
        {
            // user changed something in the view configuration - rebuild the columns
            LeftPanel->SelectViewTemplate(LeftPanel->GetViewTemplateIndex(), TRUE, FALSE);
            RightPanel->SelectViewTemplate(RightPanel->GetViewTemplateIndex(), TRUE, FALSE);
        }
        if (memcmp(&oldLogFont, &LogFont, sizeof(LogFont)) != 0 ||
            oldUseCustomPanelFont != UseCustomPanelFont)
        {
            SetFont();
            // if the header line is shown, we must set its correct size
            LeftPanel->LayoutListBoxChilds();
            RightPanel->LayoutListBoxChilds();
        }
        if (oldUseCustomMenuFont != UseCustomMenuFont ||
            memcmp(&oldMenuLogFont, &MenuLogFont, sizeof(MenuLogFont)) != 0 ||
            oldUsePanelFontForMenu != UsePanelFontForMenu ||
            oldUseCustomPanelContextMenuFont != UseCustomPanelContextMenuFont ||
            memcmp(&oldPanelContextMenuLogFont, &PanelContextMenuLogFont,
                   sizeof(PanelContextMenuLogFont)) != 0 ||
            oldUsePanelFontForPanelContextMenu != UsePanelFontForPanelContextMenu ||
            ((oldUseCustomPanelFont != UseCustomPanelFont ||
              memcmp(&oldLogFont, &LogFont, sizeof(LogFont)) != 0) &&
             (UsePanelFontForMenu || UsePanelFontForPanelContextMenu)))
        {
            // The menu bar owns its font; panel context menus read theirs
            // when they are opened.  Refresh the already visible menu bar.
            SetEnvFont();
        }

        if (Configuration.ThumbnailSize != LeftPanel->GetThumbnailSize() ||
            Configuration.ThumbnailSize != RightPanel->GetThumbnailSize())
        {
            // if the thumbnail size changed, it must be propagated to the panels
            LeftPanel->SetThumbnailSize(Configuration.ThumbnailSize);
            RightPanel->SetThumbnailSize(Configuration.ThumbnailSize);
        }

        if (oldStatusArea != Configuration.StatusArea)
        {
            if (Configuration.StatusArea)
                AddTrayIcon();
            else
                RemoveTrayIcon();
        }

        if (UMToolBar != NULL && UMToolBar->HWindow != NULL)
            UMToolBar->CreateButtons();

        if (HPToolBar != NULL && HPToolBar->HWindow != NULL)
            HPToolBar->CreateButtons();

        if (Windows7AndLater)
            CreateJumpList();

        // the user could have enabled/disabled Documents
        CDriveBar* copyDrivesListFrom = NULL;
        if (DriveBar != NULL && DriveBar->HWindow != NULL)
        {
            DriveBar->RebuildDrives(DriveBar); // we don't need slow drive enumeration
            copyDrivesListFrom = DriveBar;
        }
        if (DriveBar2 != NULL && DriveBar2->HWindow != NULL)
            DriveBar2->RebuildDrives(copyDrivesListFrom);

        if (oldPanelCaption != Configuration.ShowPanelCaption || oldPanelZoom != Configuration.ShowPanelZoom)
        {
            if (LeftPanel->DirectoryLine != NULL && LeftPanel->DirectoryLine->HWindow != NULL)
                LeftPanel->DirectoryLine->Repaint();
            if (RightPanel->DirectoryLine != NULL && RightPanel->DirectoryLine->HWindow != NULL)
                RightPanel->DirectoryLine->Repaint();
        }

        // main window icon
        SetWindowIcon();
        // icon in progress windows
        ProgressDlgArray.PostIconChange();

        if (oldBranchViewRelativePaths != Configuration.BranchViewRelativePaths)
        {
            // Branch automatic refresh is deferred; a display-only preference still needs repainting.
            InvalidateRect(LeftPanel->GetListBoxHWND(), NULL, FALSE);
            InvalidateRect(RightPanel->GetListBoxHWND(), NULL, FALSE);
        }

        // tell both panels they need to refresh
        LeftPanel->RefreshForConfig();
        RightPanel->RefreshForConfig();

        if (oldTreeViewVisible != Configuration.TreeViewVisible)
        {
            if (KeepSplitPositionCenteredOnVisiblePanes)
                UpdateCenteredSplitPosition();
            else
                SplitPosition = GetSplitPositionForVisibleLeftPanelRatio(visibleLeftRatio);
            LayoutWindows();
        }

        // clear stored data in SalShExtPastedData (the archiver may have changed)
        SalShExtPastedData.ReleaseStoredArchiveData();

        // Internal Viewer and Find: refresh all windows (font already changed)
        BroadcastConfigChanged();

        // distribute this news among plugins as well
        Plugins.Event(PLUGINEVENT_CONFIGURATIONCHANGED, 0);
    }

    EndStopRefresh(); // snooper starts again now
}

// S26 transition gate: commands not exercised for a collection remain unavailable.
static bool BranchReadOnlyCommandAllowed(UINT command)
{
    // S28: existing display templates and property sorts use the same identity-safe workers.
    if ((command >= CM_ACTIVEMODE_1 && command <= CM_ACTIVEMODE_10) ||
        (command >= CM_LEFTMODE_1 && command <= CM_LEFTMODE_10) ||
        (command >= CM_RIGHTMODE_1 && command <= CM_RIGHTMODE_10) ||
        (command >= CM_ACTIVEEXTRAMODE_MIN && command <= CM_ACTIVEEXTRAMODE_MAX) ||
        (command >= CM_LEFTEXTRAMODE_MIN && command <= CM_LEFTEXTRAMODE_MAX) ||
        (command >= CM_RIGHTEXTRAMODE_MIN && command <= CM_RIGHTEXTRAMODE_MAX) ||
        (command >= CM_LEFTSORTBY_MIN && command <= CM_LEFTSORTBY_MAX) ||
        (command >= CM_RIGHTSORTBY_MIN && command <= CM_RIGHTSORTBY_MAX) ||
        (command >= CM_VIEWWITH_MIN && command <= CM_VIEWWITH_MAX))
        return true;
    // S29: existing tab/history handlers restore owned full-identity snapshots.
    if ((command >= CM_LEFTHISTORYPATH_MIN && command <= CM_LEFTHISTORYPATH_MAX) ||
        (command >= CM_RIGHTHISTORYPATH_MIN && command <= CM_RIGHTHISTORYPATH_MAX))
        return true;
    if (command >= CM_HELP_NEWSLETTER_MIN && command <= CM_HELP_NEWSLETTER_MAX)
        return true;
    switch (command)
    {
    case CM_BRANCHVIEW:
    case CM_LEFT_BRANCHVIEW:
    case CM_RIGHT_BRANCHVIEW:
    case CM_CONFIGURATION: // S28a: normal guarded Configuration dialog also owns Branch display preferences.
    case CM_COPYFILES:
    case CM_MOVEFILES:
    case CM_DELETEFILES:
    case CM_PROPERTIES:
    case CM_CLIPCOPY:
    case CM_CLIPCUT:
    case CM_CLIPPASTE:
    case CM_LAST_PLUGIN_CMD: // router; OnLastCommand validates the current plugin/ID
    case CM_PACK:
    case CM_UNPACK: // S31b6c5a: controller qualifies bundled ZIP and ordinary disk target.
    case CM_CONTEXTMENU:
    case CM_RENAMEFILE:
    case CM_OPEN:
    case CM_VIEW:
    case CM_ALTVIEW:
    case CM_VIEW_WITH: // ViewFileInt admits only the qualified explicit viewer.
    case CM_EDIT:
    case CM_COMPRESS: // S31b3a4b: NTFS confirmation and exact selection guards.
    case CM_UNCOMPRESS:
    case CM_ENCRYPT:
    case CM_DECRYPT:
    case CM_EDITPROPERTIES: // S31b3b2: owned paths and guarded metadata writes.
    case CM_CHANGEATTR: // S31b3a3: exact selection guarded attribute dialog.
    case CM_AFOCUSSHORTCUT: // S31b2: exact wide shortcut/link target navigation.
    case CM_BRANCH_OPENPARENT:
    case CM_BRANCH_STOP:
    case CM_TOGGLEHIDDENFILES:
    case CM_ACTIVEREFRESH:
    case CM_LEFTREFRESH:
    case CM_RIGHTREFRESH:
    case CM_ACTIVESELECT:
    case CM_ACTIVESELECTALL:
    case CM_ACTIVEUNSELECT:
    case CM_ACTIVEUNSELECTALL:
    case CM_ACTIVEINVERTSEL:
    case CM_ACTIVEINVERTSELALL:
    case CM_SELECTBYFOCUSEDNAME:
    case CM_UNSELECTBYFOCUSEDNAME:
    case CM_SELECTBYFOCUSEDEXT:
    case CM_UNSELECTBYFOCUSEDEXT:
    case CM_RESELECT:
    case CM_CLIPCOPYFULLNAME:
    case CM_CLIPCOPYNAME:
    case CM_CLIPCOPYFULLPATH:
    case CM_CLIPCOPYUNCNAME:
    case CM_ACTIVEPARENTDIR:
    case CM_LPARENTDIR:
    case CM_RPARENTDIR:
    case CM_DUPLICATETAB:
    case CM_LEFT_DUPLICATETAB:
    case CM_RIGHT_DUPLICATETAB:
    case CM_LEFT_DUPLICATETABTORIGHT:
    case CM_RIGHT_DUPLICATETABTOLEFT:
    case CM_REOPENTAB:
    case CM_LEFT_REOPENTAB:
    case CM_RIGHT_REOPENTAB:
    case CM_ACTIVEBACK:
    case CM_ACTIVEFORWARD:
    case CM_LBACK:
    case CM_LFORWARD:
    case CM_RBACK:
    case CM_RFORWARD:
    case CM_CLOSETAB:
    case CM_LEFT_CLOSETAB:
    case CM_RIGHT_CLOSETAB:
    case CM_NEXTTAB:
    case CM_PREVTAB:
    case CM_LEFT_NEXTTAB:
    case CM_LEFT_PREVTAB:
    case CM_RIGHT_NEXTTAB:
    case CM_RIGHT_PREVTAB:
    case CM_HELP_CHECKUPDATES:
    case CM_HELP_PLUGINUPDATES:
    case CM_EXIT:
    case CM_LEFTNAME:
    case CM_LEFTEXT:
    case CM_LEFTTIME:
    case CM_LEFTSIZE:
    case CM_LEFTATTR:
    case CM_LEFTTYPE:
    case CM_RIGHTNAME:
    case CM_RIGHTEXT:
    case CM_RIGHTTIME:
    case CM_RIGHTSIZE:
    case CM_RIGHTATTR:
    case CM_RIGHTTYPE:
    case CM_ACTIVENAME:
    case CM_ACTIVEEXT:
    case CM_ACTIVETIME:
    case CM_ACTIVESIZE:
    case CM_ACTIVEATTR:
    case CM_ACTIVETYPE:
        return true;
    default:
        if (command >= CM_PLUGINCMD_MIN && command <= CM_PLUGINCMD_MAX)
        {
            for (int i = 0; i < Plugins.GetCount(); ++i)
            {
                CPluginData* plugin = Plugins.Get(i);
                if (plugin == NULL) continue;
                for (int j = 0; j < plugin->MenuItems.Count; ++j)
                {
                    const CPluginMenuItem* item = plugin->MenuItems[j];
                    if (item != NULL && item->Type == pmitItemOrSeparator && item->Name != NULL && item->SUID == static_cast<int>(command))
                        return plugin->IsBranchCommandAllowed(item->ID) != FALSE;
                }
            }
        }
        return false;
    }
}

static BOOL IsExtensionsMenuCommandId(DWORD commandId)
{
    return commandId == 0x61ffffff ||
           (commandId >= 0x62000001 && commandId < 0x63000000);
}

static CPluginData* FindSalamatrixPlugin()
{
    // GetPluginData(const char*) compares the stored pointer, not the text.
    for (int i = 0; i < Plugins.GetCount(); ++i)
    {
        CPluginData* plugin = Plugins.Get(i);
        if (plugin != NULL && plugin->DLLName != NULL &&
            _stricmp(plugin->DLLName, "salamatrix\\salamatrix.spl") == 0)
            return plugin;
    }
    return NULL;
}

static void ExecuteExtensionsMenuCommand(CMainWindow* window, DWORD commandId)
{
    if (window == NULL)
        return;
    CPluginData* pluginData = FindSalamatrixPlugin();
    if (pluginData == NULL || !pluginData->GetLoaded() || pluginData->GetPluginInterface() == NULL ||
        pluginData->GetPluginInterface()->GetInterface() == NULL)
        return;

    CFilesWindow* panel = window->GetActivePanel();
    HWND parent = panel != NULL ? panel->HWindow : window->HWindow;
    const int pluginIndex = Plugins.GetIndex(pluginData->GetPluginInterface()->GetInterface());
    if (pluginIndex < 0)
        return;

    BOOL unselect = FALSE;
    if (!pluginData->ExecuteMenuItem2(panel, parent, pluginIndex, (int)commandId, unselect))
        pluginData->ExecuteToolbarCommand(panel, parent, pluginIndex, (int)commandId, unselect);
    if (unselect && panel != NULL)
    {
        panel->StoreSelection();
        panel->SetSel(FALSE, -1, TRUE);
        PostMessage(panel->HWindow, WM_USER_SELCHANGED, 0, 0);
    }
}

static void ApplyBackspaceMenuShortcut(CMenuPopup* popup, DWORD parentCommand, DWORD backCommand)
{
    if (popup == NULL)
        return;

    char parentText[400];
    char backText[500];
    lstrcpyn(parentText, LoadStr(IDS_MENU_LEFT_GO_UPDIR), _countof(parentText));
    lstrcpyn(backText, LoadStr(IDS_MENU_LEFT_GO_BACK), _countof(backText));
    if (Configuration.BackspaceAction == 1)
    {
        char* tab = strchr(parentText, '\t');
        if (tab != NULL)
        {
            const char* shortcut = tab + 1;
            if (shortcut[0] != 0)
            {
                char* backTab = strchr(backText, '\t');
                const char* separator = backTab != NULL ? ", " : "\t";
                int used = (int)strlen(backText);
                int separatorLength = (int)strlen(separator);
                if (used + separatorLength < (int)_countof(backText))
                {
                    lstrcpyn(backText + used, separator, (int)_countof(backText) - used);
                    lstrcpyn(backText + used + separatorLength, shortcut,
                             (int)_countof(backText) - used - separatorLength);
                }
            }
            *tab = 0;
        }
    }

    MENU_ITEM_INFO info;
    ZeroMemory(&info, sizeof(info));
    info.Mask = MENU_MASK_STRING;
    info.String = parentText;
    popup->SetItemInfo(parentCommand, FALSE, &info);
    info.String = backText;
    popup->SetItemInfo(backCommand, FALSE, &info);
}

static const DWORD ExtensionsMenuSkillLevel =
    MENU_LEVEL_BEGINNER | MENU_LEVEL_INTERMEDIATE | MENU_LEVEL_ADVANCED;

static void SetExtensionsMenuSkillLevel(CGUIMenuPopupAbstract* popup)
{
    if (popup == NULL)
        return;
    int count = popup->GetItemCount();
    for (int i = 0; i < count; ++i)
    {
        MENU_ITEM_INFO skill;
        ZeroMemory(&skill, sizeof(skill));
        skill.Mask = MENU_MASK_SKILLLEVEL;
        skill.SkillLevel = ExtensionsMenuSkillLevel;
        popup->SetItemInfo((DWORD)i, TRUE, &skill);

        MENU_ITEM_INFO child;
        ZeroMemory(&child, sizeof(child));
        child.Mask = MENU_MASK_SUBMENU;
        if (popup->GetItemInfo((DWORD)i, TRUE, &child) && child.SubMenu != NULL)
            SetExtensionsMenuSkillLevel(child.SubMenu);
    }
}

static BOOL IsSharedToolbarImageList(HIMAGELIST images)
{
    return images != NULL &&
           (images == HGrayToolBarImageList || images == HHotToolBarImageList);
}

static void DestroyOwnedMenuImageList(HIMAGELIST images)
{
    if (images != NULL && !IsSharedToolbarImageList(images))
        ImageList_Destroy(images);
}

static void SetExtensionsMenuImageLists(CMenuPopup* popup, HIMAGELIST images, HIMAGELIST hotImages)
{
    if (popup == NULL)
        return;
    HIMAGELIST previous = popup->GetImageList();
    HIMAGELIST previousHot = popup->GetHotImageList();
    if (images == NULL && hotImages == NULL)
    {
        popup->SetImageList(HGrayToolBarImageList, TRUE);
        popup->SetHotImageList(HHotToolBarImageList, TRUE);
    }
    else
    {
        popup->SetImageList(images != NULL ? images : hotImages, TRUE);
        popup->SetHotImageList(hotImages != NULL ? hotImages : images, TRUE);
    }
    if (previous != previousHot)
        DestroyOwnedMenuImageList(previousHot);
    DestroyOwnedMenuImageList(previous);
}

static void FillExtensionsMenu(HWND parent, CMenuPopup* popup)
{
    if (popup == NULL)
        return;

    int count = popup->GetItemCount();
    if (count > 2)
        popup->RemoveItemsRange(2, count - 1);

    const int fixedCount = popup->GetItemCount();
    HIMAGELIST images = NULL;
    HIMAGELIST hotImages = NULL;
    CPluginData* pluginData = FindSalamatrixPlugin();
    if (pluginData != NULL)
        pluginData->BuildChangeDriveMenu(parent, popup, &images, &hotImages);
    if (popup->GetItemCount() > fixedCount)
    {
        MENU_ITEM_INFO separator;
        ZeroMemory(&separator, sizeof(separator));
        separator.Mask = MENU_MASK_TYPE | MENU_MASK_SKILLLEVEL;
        separator.Type = MENU_TYPE_SEPARATOR;
        separator.SkillLevel = ExtensionsMenuSkillLevel;
        popup->InsertItem(0xFFFFFFFF, TRUE, &separator);
    }

    char lastCommandText[800];
    lstrcpyn(lastCommandText, LoadStr(IDS_MENU_PLG_LASTCMD), _countof(lastCommandText));
    MENU_ITEM_INFO lastCommand;
    ZeroMemory(&lastCommand, sizeof(lastCommand));
    lastCommand.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID |
                       MENU_MASK_STATE | MENU_MASK_FLAGS | MENU_MASK_SKILLLEVEL;
    lastCommand.Type = MENU_TYPE_STRING;
    lastCommand.String = lastCommandText;
    lastCommand.ID = CM_LAST_PLUGIN_CMD;
    lastCommand.Flags = MENU_FLAG_NOHOTKEY;
    lastCommand.SkillLevel = ExtensionsMenuSkillLevel;
    popup->InsertItem(0xFFFFFFFF, TRUE, &lastCommand);

    SetExtensionsMenuSkillLevel(popup);
    Plugins.UpdateLastCommandItem(parent, popup);
    SetExtensionsMenuImageLists(popup, images, hotImages);
    popup->AssignHotKeys();
}

static CPluginData* FindLoadedSamandarinUpdateNotifier()
{
    int index;
    if (!Plugins.FindDLL("samandarin\\samandarin.spl", index))
        return NULL;
    CPluginData* plugin = Plugins.Get(index);
    if (plugin == NULL || !plugin->GetLoaded() || plugin->GetPluginDLL() == NULL)
        return NULL;
    return plugin;
}

typedef BOOL(WINAPI* FSamandarinQueryNewsletterMenuTitle)(wchar_t* title, int titleCch);
typedef int(WINAPI* FSamandarinQueryNewsletterMenuItems)(wchar_t* titles, int titleCapacity, int capacity);
typedef BOOL(WINAPI* FSamandarinOpenNewsletter)(HWND owner);
typedef BOOL(WINAPI* FSamandarinOpenNewsletterItem)(HWND owner, int index);

static const int kSamandarinNewsletterTitleCapacity = 260;
static const int kSamandarinNewsletterMenuCapacity = CM_HELP_NEWSLETTER_MAX - CM_HELP_NEWSLETTER_MIN + 1;
static wchar_t SamandarinNewsletterTitles[kSamandarinNewsletterMenuCapacity * kSamandarinNewsletterTitleCapacity];
static BOOL SamandarinNewsletterLegacyOpen = FALSE;

static FARPROC FindSamandarinExport(HMODULE module, const char* name, const char* decoratedName)
{
    if (module == NULL || name == NULL)
        return NULL;
    FARPROC proc = GetProcAddress(module, name);
#if defined(_M_IX86)
    if (proc == NULL && decoratedName != NULL)
        proc = GetProcAddress(module, decoratedName);
#else
    (void)decoratedName;
#endif
    return proc;
}

static int QuerySamandarinNewsletterItems(CPluginData* plugin)
{
    SamandarinNewsletterLegacyOpen = FALSE;
    if (plugin == NULL)
        return 0;
    const auto queryItems = reinterpret_cast<FSamandarinQueryNewsletterMenuItems>(FindSamandarinExport(
        plugin->GetPluginDLL(), "Samandarin_QueryNewsletterMenuItems",
        "_Samandarin_QueryNewsletterMenuItems@12"));
    if (queryItems != NULL)
    {
        const int count = queryItems(SamandarinNewsletterTitles, kSamandarinNewsletterTitleCapacity,
                                      kSamandarinNewsletterMenuCapacity);
        if (count <= 0)
            return 0;
        return count > kSamandarinNewsletterMenuCapacity ? kSamandarinNewsletterMenuCapacity : count;
    }

    const auto queryTitle = reinterpret_cast<FSamandarinQueryNewsletterMenuTitle>(FindSamandarinExport(
        plugin->GetPluginDLL(), "Samandarin_QueryNewsletterMenuTitle",
        "_Samandarin_QueryNewsletterMenuTitle@8"));
    if (queryTitle == NULL)
        return 0;
    wchar_t title[kSamandarinNewsletterTitleCapacity];
    title[0] = 0;
    if (!queryTitle(title, kSamandarinNewsletterTitleCapacity) || title[0] == 0)
        return 0;
    int length = 0;
    while (title[length] != 0 && length + 1 < kSamandarinNewsletterTitleCapacity)
    {
        SamandarinNewsletterTitles[length] = title[length];
        ++length;
    }
    SamandarinNewsletterTitles[length] = 0;
    SamandarinNewsletterLegacyOpen = TRUE;
    return 1;
}

static void OpenSamandarinNewsletterItem(CPluginData* plugin, HWND owner, int index)
{
    if (plugin == NULL)
        return;
    if (SamandarinNewsletterLegacyOpen)
    {
        const auto open = reinterpret_cast<FSamandarinOpenNewsletter>(FindSamandarinExport(
            plugin->GetPluginDLL(), "Samandarin_OpenNewsletter", "_Samandarin_OpenNewsletter@4"));
        if (open != NULL)
            open(owner);
        return;
    }
    const auto openItem = reinterpret_cast<FSamandarinOpenNewsletterItem>(FindSamandarinExport(
        plugin->GetPluginDLL(), "Samandarin_OpenNewsletterItem", "_Samandarin_OpenNewsletterItem@8"));
    if (openItem != NULL)
        openItem(owner, index);
}

static BOOL OperationRecoveryOffered = FALSE;
static BOOL OperationRecoveryWhenVisible = FALSE;

LRESULT
CMainWindow::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    // WindowProcImpl handles many commands and therefore has a large stack
    // frame.  Interactive window dragging sends these messages for every
    // pointer step, so keep them on this small, allocation-free path.
    switch (uMsg)
    {
    case WM_COPYDATA:
        if (ReceiveProfileActivation(HWindow, reinterpret_cast<HWND>(wParam),
                                     reinterpret_cast<const COPYDATASTRUCT*>(lParam)))
            return TRUE;
        return CWindow::WindowProc(uMsg, wParam, lParam);
#ifdef SAM_UAC_THIN_COPY_TEST
    case thinMainForegroundHandoffMessage:
        return ThinMainForegroundHandoff(HWindow, reinterpret_cast<HWND>(wParam), static_cast<ULONG_PTR>(lParam));
#endif
    case WM_GETMINMAXINFO:
    case WM_NCHITTEST:
    case WM_NCMOUSEMOVE:
    case WM_NCPAINT:
    case WM_SYNCPAINT:
    case WM_MOVE:
    case WM_MOVING:
    case WM_WINDOWPOSCHANGING:
        return CWindow::WindowProc(uMsg, wParam, lParam);

    case WM_SETCURSOR:
        return OnSetCursor(wParam, lParam);

    case WM_ERASEBKGND:
        return OnEraseBkgnd(wParam);

    case WM_PAINT:
        return OnPaint();

    case WM_WINDOWPOSCHANGED:
    {
        GetWindowRect(HWindow, &WindowRect);

        // DefWindowProc synchronously sends the authoritative WM_SIZE for a
        // real size change. Let it update WindowWidth/WindowHeight before
        // deciding whether the detach/reattach fallback is needed; checking
        // first posted a redundant second full-window layout at startup.
        LRESULT result = CWindow::WindowProc(uMsg, wParam, lParam);

        const WINDOWPOS* windowPos = reinterpret_cast<const WINDOWPOS*>(lParam);
        if (DPIInSizeMove && windowPos != NULL && (windowPos->flags & SWP_NOSIZE) != 0)
        {
            FlushDWMForInteractiveMove();
            DWMInteractiveMoveActive = TRUE;
        }

        // Some detach/reattach paths move tab HWNDs between top-level hosts while Windows
        // is also changing activation/z-order.  If the following maximize/resize does not
        // deliver a usable WM_SIZE, the chrome and panel children keep their old rectangle
        // and the newly exposed part of the main window remains empty.  Treat a changed,
        // visible client size observed in WM_WINDOWPOSCHANGED as authoritative and run the
        // same sizing path after the current position-change notification unwinds.  Do not
        // synthesize restored-size layout while minimized: Windows sends the real
        // SIZE_MINIMIZED WM_SIZE for that state, and laying out a 0x0 restored client area
        // can re-enter the rebar/control notification path until the stack overflows.
        if (Created && !DetachedPanels && !WindowPosSizeUpdatePending && !IsIconic(HWindow))
        {
            RECT clientRect;
            GetClientRect(HWindow, &clientRect);
            int clientWidth = clientRect.right - clientRect.left;
            int clientHeight = clientRect.bottom - clientRect.top;
            if (clientWidth > 0 && clientHeight > 0 &&
                (clientWidth != WindowWidth || clientHeight != WindowHeight))
            {
                WindowPosSizeUpdatePending = TRUE;
                PostMessage(HWindow, WM_SIZE, SIZE_RESTORED, MAKELPARAM(clientWidth, clientHeight));
            }
        }
        return result;
    }
    }

    return WindowProcImpl(uMsg, wParam, lParam);
}

LRESULT
CMainWindow::OnSetCursor(WPARAM wParam, LPARAM lParam)
{
    if (!HasLockedUI())
    {
        if (HelpMode)
        {
            SetCursor(HHelpCursor);
            return TRUE;
        }
        POINT p, p2;
        GetCursorPos(&p);
        p2 = p;
        ScreenToClient(HWindow, &p);
        RECT r;
        GetSplitRect(r);
        if (IsWindowEnabled(HWindow) && PtInRect(&r, p) && GetCapture() == NULL)
        {
            BOOL aboveMiddle = FALSE;
            if (MiddleToolBar != NULL && MiddleToolBar->HWindow != NULL)
            {
                GetWindowRect(MiddleToolBar->HWindow, &r);
                aboveMiddle = PtInRect(&r, p2);
            }
            if (!aboveMiddle)
            {
                SetCursor(LoadCursor(NULL, IDC_SIZEWE));
                return TRUE;
            }
        }
    }
    return CWindow::WindowProc(WM_SETCURSOR, wParam, lParam);
}

LRESULT
CMainWindow::OnEraseBkgnd(WPARAM wParam)
{
    if (DarkModeIsWindowsDarkSchemeSelected())
    {
        HDC dc = (HDC)wParam;
        RECT clientRect;
        GetClientRect(HWindow, &clientRect);
        COLORREF oldColor = SetDCBrushColor(dc, DarkModeGetColors().background);
        FillRect(dc, &clientRect, (HBRUSH)GetStockObject(DC_BRUSH));
        SetDCBrushColor(dc, oldColor);
    }
    return TRUE;
}

LRESULT
CMainWindow::OnPaint()
{
    PAINTSTRUCT ps;

    HDC dc = HANDLES(BeginPaint(HWindow, &ps));
    RECT paintRect = ps.rcPaint;
    if (DarkModeIsWindowsDarkSchemeSelected())
    {
        COLORREF oldColor = SetDCBrushColor(dc, DarkModeGetColors().background);
        FillRect(dc, &paintRect, (HBRUSH)GetStockObject(DC_BRUSH));
        SetDCBrushColor(dc, oldColor);
    }
    else
        FillRect(dc, &paintRect, HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE));
    HPEN oldPen = (HPEN)SelectObject(dc, BtnShadowPen);

    RECT r;
    if (TopToolBar->HWindow != NULL)
    {
        MoveToEx(dc, 0, 0, NULL);
        LineTo(dc, WindowWidth + 1, 0);
        SelectObject(dc, BtnHilightPen);
        MoveToEx(dc, 0, 1, NULL);
        LineTo(dc, WindowWidth + 1, 1);
    }

    if (PanelsHeight > 0)
    {
        r.left = SplitPositionPix;
        r.top = TopRebarHeight;
        r.right = SplitPositionPix + MainWindow->GetSplitBarWidth();
        r.bottom = r.top + PanelsHeight;
        FillRect(dc, &r, HDialogBrush);

        SelectObject(dc, BtnFacePen);
        MoveToEx(dc, 0, 0, NULL);
        LineTo(dc, 0, WindowHeight - 1);
        LineTo(dc, WindowWidth - 1, WindowHeight - 1);
        LineTo(dc, WindowWidth - 1, 0);
    }

    if (EditWindow->HWindow != NULL)
    {
        r.left = 0;
        r.top = TopRebarHeight + PanelsHeight;
        r.right = WindowWidth;
        r.bottom = r.top + 2;
        FillRect(dc, &r, HDialogBrush);
    }

    if (BottomToolBar->HWindow != NULL)
    {
        r.left = 0;
        r.top = TopRebarHeight + PanelsHeight + EditHeight;
        r.right = WindowWidth;
        r.bottom = r.top + 2;
        FillRect(dc, &r, HDialogBrush);
    }

    SelectObject(dc, oldPen);
    HANDLES(EndPaint(HWindow, &ps));
    return 0;
}

static BOOL ToolBarBelongsToPanel(CFilesWindow* panel, CToolBar* toolBar)
{
    return panel != NULL && panel->DirectoryLine != NULL &&
           panel->DirectoryLine->ToolBar == toolBar;
}

// Middle-toolbar Hot Paths follow the active panel. A panel toolbar is tied to
// one panel, including a background or detached tab, so its menu must use that
// panel's command range.
static int HotPathMenuCommandForToolBar(CMainWindow* window, CToolBar* toolBar)
{
    if (window == NULL || toolBar == NULL)
        return CM_ACTIVEHOTPATH_MIN;

    if (ToolBarBelongsToPanel(window->LeftPanel, toolBar))
        return CM_LEFTHOTPATH_MIN;
    if (ToolBarBelongsToPanel(window->RightPanel, toolBar))
        return CM_RIGHTHOTPATH_MIN;

    int i;
    for (i = 0; i < window->LeftPanelTabs.Count; i++)
    {
        if (ToolBarBelongsToPanel(window->LeftPanelTabs[i], toolBar))
            return CM_LEFTHOTPATH_MIN;
    }
    for (i = 0; i < window->RightPanelTabs.Count; i++)
    {
        if (ToolBarBelongsToPanel(window->RightPanelTabs[i], toolBar))
            return CM_RIGHTHOTPATH_MIN;
    }
    for (i = 0; i < window->GetDetachedTabCount(); i++)
    {
        CFilesWindow* panel = window->GetDetachedTabAt(i);
        if (ToolBarBelongsToPanel(panel, toolBar))
            return panel->IsLeftPanel() ? CM_LEFTHOTPATH_MIN : CM_RIGHTHOTPATH_MIN;
    }
    return CM_ACTIVEHOTPATH_MIN;
}

LRESULT
CMainWindow::WindowProcImpl(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    SLOW_CALL_STACK_MESSAGE4("CMainWindow::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_USER_ENUMFILENAMES:
        HandleFSViewerEnumeration(static_cast<int>(wParam));
        return 0;
#ifdef SAM_UAC_THIN_COPY_TEST
    case WM_APP + 512:
    {
        // Test-only: no queued UI message can change the selection between
        // this check and the synchronous native WM_COMMAND dispatch.
        auto signal = [](const wchar_t* variable) -> bool
        {
            wchar_t name[256]{};
            const DWORD length = GetEnvironmentVariableW(variable, name, _countof(name));
            if (!length || length >= _countof(name)) return false;
            HANDLE event = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
            if (!event) return false;
            const BOOL result = SetEvent(event);
            CloseHandle(event);
            return result != FALSE;
        };
        // This process accepts at most one request, including reentrant requests.
        // Consume even rejected requests; a stale caller must never trigger F5.
        static bool requested = false;
        if (requested)
        {
            signal(L"SAM_UAC_TEST_COPY_REJECT_EVENT");
            return 0;
        }
        requested = true;
        bool allowed = false;
        if (wParam == 0 && lParam == 0)
        {
            try
            {
                auto environment = [](const wchar_t* variable, std::wstring& value) -> bool
                {
                    const DWORD size = GetEnvironmentVariableW(variable, nullptr, 0);
                    if (!size || size > 32768) return false;
                    std::vector<wchar_t> buffer(size);
                    const DWORD length = GetEnvironmentVariableW(variable, buffer.data(), size);
                    if (!length || length >= size) return false;
                    value.assign(buffer.data(), length);
                    return true;
                };
                std::wstring source, target, name, mode, fault, laboratory, denied;
                const bool knownMode = environment(L"SAM_UAC_TEST_COPY_MODE", mode);
                const bool knownFault = environment(L"SAM_UAC_TEST_FAIL", fault);
                const bool ordinaryRetry = knownMode && mode == L"sync" && knownFault && fault == L"read";
                const bool laboratoryCopy = knownMode && (mode == L"sync" || mode == L"async") &&
                    knownFault && fault == L"none" &&
                    environment(L"SAM_UAC_THIN_UNELEVATED_TEST", laboratory) && laboratory == L"1" &&
                    environment(L"SAM_UAC_TEST_DENY_OPEN", denied) &&
                    (denied == L"source" || denied == L"target" || denied == L"both");
                CFilesWindow* panel = GetActivePanel();
                CFilesWindow* other = GetNonActivePanel();
                if (environment(L"SAM_UAC_TEST_READY_PATH", source) &&
                    environment(L"SAM_UAC_TEST_TARGET_PATH", target) &&
                    environment(L"SAM_UAC_TEST_READY_NAME", name) &&
                    (ordinaryRetry || laboratoryCopy) &&
                    panel && panel == LeftPanel && panel->Is(ptDisk) && other &&
                    other == RightPanel && other->Is(ptDisk) && EnablerFilesCopy &&
                    panel->GetPathW() && other->GetPathW() &&
                    wcscmp(panel->GetPathW(), source.c_str()) == 0 &&
                    wcscmp(other->GetPathW(), target.c_str()) == 0 && panel->GetSelCount() == 1)
                {
                    for (int i = 0; i < panel->Files->Count; ++i)
                    {
                        const auto& item = panel->Files->At(i);
                        const std::wstring itemName = item.UseWideName() ? std::wstring(item.NameW) :
                            SalMultiByteToWidePath(item.Name, IsValidPathUtf8Text(item.Name) ? CP_UTF8 : CP_ACP);
                        if (itemName == name && panel->GetSel(panel->Dirs->Count + i))
                        {
                            allowed = true;
                            break;
                        }
                    }
                }
            }
            catch (const std::bad_alloc&) { allowed = false; }
        }
        if (!allowed || !signal(L"SAM_UAC_TEST_COPY_DISPATCH_EVENT"))
        {
            signal(L"SAM_UAC_TEST_COPY_REJECT_EVENT");
            return 0;
        }
        SendMessage(HWindow, WM_COMMAND, CM_COPYFILES, 0);
        return 0;
    }
#endif
    case WM_USER_OPEN_VIEWER_REPORT:
    {
        std::unique_ptr<CViewerReportRequest> request(reinterpret_cast<CViewerReportRequest*>(lParam));
        if (request == NULL)
            return 0;
        HWND viewer = request->ViewerWindow;
        if (GetPropW(viewer, ViewerReportRequestProperty) != request->Ticket)
            return 0;

        BOOL opened = FALSE;
        if (CanClose && !HasLockedUI() && IsWindowEnabled(HWindow) && IsViewerFileSourceAvailable(request->SourceUID))
        {
            const int pluginIndex = Plugins.FindByStableId(request->PluginID.c_str());
            CPluginData* plugin = pluginIndex >= 0 ? Plugins.Get(pluginIndex) : NULL;
            if (plugin != NULL && plugin->SupportViewer)
            {
                WINDOWPLACEMENT placement = {sizeof(WINDOWPLACEMENT)};
                if (GetWindowPlacement(viewer, &placement))
                {
                    RECT bounds = placement.rcNormalPosition;
                    RECT monitor, work;
                    MultiMonGetClipRectByRect(&bounds, &work, &monitor);
                    OffsetRect(&bounds, work.left - monitor.left, work.top - monitor.top);
                    const std::string path = SalWideToMultiBytePath(request->SourcePath.c_str(), CP_UTF8);
                    HANDLE lock = NULL;
                    BOOL lockOwner = FALSE;
                    if (!path.empty())
                        opened = plugin->ViewFile(path.c_str(), bounds.left, bounds.top,
                                                  bounds.right - bounds.left, bounds.bottom - bounds.top,
                                                  placement.showCmd, Configuration.AlwaysOnTop,
                                                  FALSE, &lock, &lockOwner, request->SourceUID, request->SourceIndex);
                }
            }
        }
        PostMessage(viewer, WM_USER_OPEN_VIEWER_REPORT, opened, reinterpret_cast<LPARAM>(request->Ticket));
        return 0;
    }

    case WM_USER_SALAMANDER_MAIN_THREAD:
    {
        CSalamanderMainThreadCall* call =
            reinterpret_cast<CSalamanderMainThreadCall*>(lParam);
        if (call == NULL || call->StructSize < sizeof(CSalamanderMainThreadCall) ||
            call->Callback == NULL)
            return 0;
        return call->Callback(call->Context) ? 1 : 0;
    }

    case WM_CREATE:
    {
        SHChangeNotifyInitialize(); // request receiving Shell Notifications
        InitialSessionDPI = GetCurrentSessionDPI();
        MainWindowContentDPI = InitialSessionDPI;
        TraceDPIState("WM_CREATE", HWindow);
        RegisterSessionNotification(HWindow);

        SetTimer(HWindow, IDT_ADDNEWMODULES, 15000, NULL); // timer after 15 seconds for AddNewlyLoadedModulesToGlobalModulesStore()

        DarkModeApplyWindow(HWindow);
        DarkModeRefreshTitleBar(HWindow);
        DarkModeAllowDarkScrollbars(HWindow);

        CMWDropTarget* dropTarget = new CMWDropTarget();
        if (dropTarget != NULL)
        {
            HANDLES(RegisterDragDrop(HWindow, dropTarget));
            dropTarget->Release(); // RegisterDragDrop called AddRef()
        }

        HMENU h = GetSystemMenu(HWindow, FALSE);
        if (h != NULL)
        {
            int items = GetMenuItemCount(h);
            int pos = items; // append new items at the end of the menu

            // if the last two menu items are a separator and Close, insert above them
            // (users have long complained they accidentally click our AOT instead of the intended Close)
            if (items > 2)
            {
                UINT predLastCmd = GetMenuItemID(h, items - 2);
                UINT lastCmd = GetMenuItemID(h, items - 1);
                if (predLastCmd == 0 && lastCmd == SC_CLOSE)
                    pos = items - 2;
            }

            /* used by the export_mnu.py script which generates salmenu.mnu for Translator.
   Keep this synchronized with the InsertMenu() call below...
MENU_TEMPLATE_ITEM AddToSystemMenu[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_ALWAYSONTOP
  {MNTT_PE, 0
};
*/
            InsertMenu(h, pos, MF_BYPOSITION | MF_SEPARATOR, 0, NULL);
            InsertMenu(h, pos + 1, MF_BYPOSITION | MF_STRING | MF_ENABLED | (Configuration.AlwaysOnTop ? MF_CHECKED : MF_UNCHECKED),
                       CM_ALWAYSONTOP, LoadStr(IDS_ALWAYSONTOP));
        }
        SetWindowPos(HWindow,
                     Configuration.AlwaysOnTop ? HWND_TOPMOST : HWND_NOTOPMOST,
                     0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

        DWORD rebarStyle = WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS |
                           RBS_VARHEIGHT | CCS_NODIVIDER | CCS_NOPARENTALIGN | RBS_AUTOSIZE;
        if (!DarkModeShouldUseDarkColors())
            rebarStyle |= WS_BORDER | RBS_BANDBORDERS;

        HTopRebar = CreateWindowEx(WS_EX_TOOLWINDOW, REBARCLASSNAME, "",
                                   rebarStyle,
                                   0, 0, 0, 0, // dummy
                                   HWindow, (HMENU)0, HInstance, NULL);
        if (HTopRebar == NULL)
        {
            TRACE_E("CreateWindowEx on " << REBARCLASSNAME);
            return -1;
        }

        // explicit rebar theme selection for both modes
        if (DarkModeShouldUseDarkColors())
            SetWindowTheme(HTopRebar, L"DarkMode_Explorer", nullptr);
        else
            SetWindowTheme(HTopRebar, (L" "), (L" "));

        DarkModeApplyWindow(HTopRebar);
        UpdateRebarVisuals();

        MenuBar = new CMenuBar(&MainMenu, HWindow);
        if (MenuBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        if (!MenuBar->CreateWnd(HTopRebar))
            return -1;

        LeftTabWindow = new CTabWindow(this, cpsLeft);
        if (LeftTabWindow == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        if (!LeftTabWindow->Create(HWindow, IDC_LEFTTABCTRL))
        {
            TRACE_E("Unable to create left tab control");
            return -1;
        }

        RightTabWindow = new CTabWindow(this, cpsRight);
        if (RightTabWindow == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        if (!RightTabWindow->Create(HWindow, IDC_RIGHTTABCTRL))
        {
            TRACE_E("Unable to create right tab control");
            return -1;
        }

        CFilesWindow* leftPanel = AddPanelTab(cpsLeft);
        if (leftPanel == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        if (!leftPanel->Create(CWINDOW_CLASSNAME2, "",
                               WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
                               0, 0, 0, 0,
                               HWindow,
                               NULL,
                               HInstance,
                               leftPanel))
        {
            TRACE_E("LeftPanel->Create failed");
            ClosePanelTab(leftPanel, false);
            return -1;
        }
        SetActivePanel(leftPanel);
        //      ReleaseMenuNew();
        CFilesWindow* rightPanel = AddPanelTab(cpsRight);
        if (rightPanel == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        if (!rightPanel->Create(CWINDOW_CLASSNAME2, "",
                                WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
                                0, 0, 0, 0,
                                HWindow,
                                NULL,
                                HInstance,
                                rightPanel))
        {
            TRACE_E("RightPanel->Create failed");
            ClosePanelTab(rightPanel, false);
            return -1;
        }
        LeftPanel = leftPanel;
        RightPanel = rightPanel;
        // AddPanelTab creates inactive tabs; publish visibility only after both
        // initial panels have become the current panels for their sides.
        UpdatePanelTabVisibility(cpsLeft);
        UpdatePanelTabVisibility(cpsRight);

        EditWindow = new CEditWindow;
        if (EditWindow == NULL || !EditWindow->IsGood())
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }

        TopToolBar = new CMainToolBar(HWindow, mtbtTop);
        if (TopToolBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        TopToolBar->SetImageList(HGrayToolBarImageList);
        TopToolBar->SetHotImageList(HHotToolBarImageList);
        TopToolBar->SetStyle(TLB_STYLE_IMAGE | TLB_STYLE_ADJUSTABLE);
        TOOLBAR_PADDING padding;
        TopToolBar->GetPadding(&padding);
        padding.ToolBarVertical = 1;
        padding.IconLeft = 2;
        padding.IconRight = 3;
        TopToolBar->SetPadding(&padding);

        MiddleToolBar = new CMainToolBar(HWindow, mtbtMiddle);
        if (MiddleToolBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        MiddleToolBar->SetImageList(HGrayToolBarImageList);
        MiddleToolBar->SetHotImageList(HHotToolBarImageList);
        MiddleToolBar->SetStyle(TLB_STYLE_IMAGE | TLB_STYLE_ADJUSTABLE | TLB_STYLE_VERTICAL);
        MiddleToolBar->GetPadding(&padding);
        padding.ToolBarVertical = 1;
        padding.IconLeft = 2;
        padding.IconRight = 3;
        MiddleToolBar->SetPadding(&padding);

        PluginsBar = new CPluginsBar(HWindow);
        if (PluginsBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }

#ifdef new
#undef new
#define RESTORE_EXTENSION_BAR_DEBUG_NEW_MACRO
#endif
        ExtensionBar = new (std::nothrow) CExtensionBar(HWindow);
#ifdef RESTORE_EXTENSION_BAR_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_EXTENSION_BAR_DEBUG_NEW_MACRO
#endif
        if (ExtensionBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }

        //      AnimateBar = new CAnimate(HWorkerBitmap, 50, 0, RGB(255, 255, 255)); // 50 frames total, loop from 0, white background
        //      AnimateBar = new CAnimate(HWorkerBitmap, 43, 3, RGB(0, 0, 0)); // 43 frames total, loop from 3, black background
        //      if (AnimateBar == NULL)
        //      {
        //        TRACE_E(LOW_MEMORY);
        //        return -1;
        //      }
        //      if (!AnimateBar->IsGood())
        //        return -1;

        // User Menu Bar
        UMToolBar = new CUserMenuBar(HWindow);
        if (UMToolBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        UMToolBar->GetPadding(&padding);
        padding.IconLeft = 2;
        padding.IconRight = 3;
        padding.ButtonIconText = 2;
        padding.TextRight = 4;
        UMToolBar->SetPadding(&padding);

        // Hot Path Bar
        HPToolBar = new CHotPathsBar(HWindow);
        if (HPToolBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        HPToolBar->GetPadding(&padding);
        padding.IconLeft = 2;
        padding.IconRight = 3;
        padding.ButtonIconText = 2;
        padding.TextRight = 4;
        HPToolBar->SetPadding(&padding);

        // Drive Bar
        DriveBar = new CDriveBar(HWindow);
        if (DriveBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        DriveBar2 = new CDriveBar(HWindow);
        if (DriveBar2 == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }

        BottomToolBar = new CBottomToolBar(HWindow);
        if (BottomToolBar == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return -1;
        }
        BottomToolBar->SetImageList(HBottomTBImageList);
        BottomToolBar->SetHotImageList(HHotBottomTBImageList);

        TaskbarRestartMsg = RegisterWindowMessage(TEXT("TaskbarCreated"));

        DarkModeApplyTree(HWindow);
        Created = TRUE;
        return 0;
    }

    // case WM_CHANGEUISTATE: // it seems both messages always arrive
    case WM_UPDATEUISTATE:
    {
        if (MenuBar != NULL && MenuBar->HWindow != NULL)
            SendMessage(MenuBar->HWindow, WM_UPDATEUISTATE, wParam, lParam);
        // TRACE_I("KeyboardCuesAlwaysVisible="<<std::hex<<KeyboardCuesAlwaysVisible );
        break;
    }

    case WM_SYSCOLORCHANGE:
    {
        UserMenuIconBkgndReader.SetSysColorsChanged();

        // propagate the color change to the rebar
        if (HTopRebar != NULL)
            SendMessage(HTopRebar, uMsg, wParam, lParam);

        // the color depth may have changed - rebuild image lists to obtain new icons
        ColorsChanged(TRUE, FALSE, TRUE); // rebuild everything; we have enough time
        return 0;
    }

    case WM_THEMECHANGED:
    {
        DarkModeApplyTree(HWindow);
        DarkModeRefreshTitleBar(HWindow);
        if (HTopRebar != NULL)
            SendMessage(HTopRebar, uMsg, wParam, lParam);
        UpdateRebarVisuals();
        break;
    }

    case WM_ENTERSIZEMOVE:
    {
        DPIInSizeMove = TRUE;
        break;
    }

    case WM_EXITSIZEMOVE:
    {
        if (DWMInteractiveMoveActive)
        {
            FlushDWMForInteractiveMove();
            DWMInteractiveMoveActive = FALSE;
        }
        DPIInSizeMove = FALSE;
        if (!DPIRefreshPosted)
        {
            int windowDPI = GetDPIForWindow(HWindow);
            int contentDPI = MainWindowContentDPI > 0 ? MainWindowContentDPI : GetSystemDPI();
            if (windowDPI > 0 && windowDPI != contentDPI)
            {
                PendingDPI = windowDPI;
                PendingDPIWindowRectApplied = FALSE;
                DPIRefreshPosted = TRUE;
                PostMessage(HWindow, WM_USER_APPLY_DPI_CHANGE, (WPARAM)PendingDPI, 0);
            }
        }
        break;
    }

    case WM_DPICHANGED:
    {
        int dpi = HIWORD(wParam);
        const RECT* suggestedRect = lParam != 0 ? reinterpret_cast<const RECT*>(lParam) : NULL;

        // Per-monitor-v2 contract: update DPI-dependent resources and accept
        // the suggested top-level geometry in the WM_DPICHANGED handler. The
        // RefreshDPI reentrancy guard covers nested notifications produced by
        // SetWindowPos while PMv2 walks the child-window hierarchy.
        PendingDPI = 0;
        PendingDPIWindowRectApplied = FALSE;
        DPIWindowRectAlreadyApplied = FALSE;
        RefreshDPI(TRUE, dpi, suggestedRect);
        if (ResumeWindowPlacementPending)
            ScheduleResumeWindowPlacementRestore(HWindow);
        return 0;
    }

    case WM_USER_APPLY_DPI_CHANGE:
    {
        DPIRefreshPosted = FALSE;
        int dpi = PendingDPI > 0 ? PendingDPI : (int)wParam;
        BOOL windowRectAlreadyApplied = PendingDPIWindowRectApplied;
        int windowDPI = GetDPIForWindow(HWindow);
        if (windowDPI > 0 && windowDPI != dpi)
        {
            dpi = windowDPI;
            windowRectAlreadyApplied = FALSE;
        }
        DPIWindowRectAlreadyApplied = windowRectAlreadyApplied;
        PendingDPI = 0;
        PendingDPIWindowRectApplied = FALSE;
        int contentDPI = MainWindowContentDPI > 0 ? MainWindowContentDPI : GetSystemDPI();
        if (dpi > 0 && dpi != contentDPI)
            RefreshDPI(TRUE, dpi, NULL);
        return 0;
    }

    case WM_DISPLAYCHANGE:
    {
        TraceDPIState("WM_DISPLAYCHANGE", HWindow);
        ScheduleDPIReconciliation(HWindow);
        if (ResumeWindowPlacementPending)
            ScheduleResumeWindowPlacementRestore(HWindow);
        break;
    }

    case WM_POWERBROADCAST:
    {
        if (wParam == PBT_APMSUSPEND)
        {
            KillTimer(HWindow, IDT_RESTOREWINDOWPLACEMENT);
            ResumeWindowPlacementPending = FALSE;
            PreSuspendWindowPlacement.length = sizeof(WINDOWPLACEMENT);
            PreSuspendWindowPlacementValid = GetWindowPlacement(HWindow, &PreSuspendWindowPlacement);
        }
        else if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMECRITICAL ||
                 wParam == PBT_APMRESUMESUSPEND)
        {
            ScheduleResumeWindowPlacementRestore(HWindow);
        }
        return TRUE;
    }

    case WM_WTSSESSION_CHANGE:
    {
        TraceDPIState("WM_WTSSESSION_CHANGE", HWindow);
        return 0;
    }

    case WM_SETTINGCHANGE:
    {
        TraceDPIState("WM_SETTINGCHANGE", HWindow);
        if (SettingChangeInProgress)
            return 0;

        class CSettingChangeGuard
        {
        public:
            explicit CSettingChangeGuard(BOOL& flag) : Flag(flag) { Flag = TRUE; }
            ~CSettingChangeGuard() { Flag = FALSE; }

        private:
            BOOL& Flag;
        } settingChangeGuard(SettingChangeInProgress);

        BOOL darkChanged = DarkModeHandleSettingChange(uMsg, lParam) ? TRUE : FALSE;
        if (darkChanged)
        {
            DarkModeApplyTree(HWindow);
            DarkModeRefreshTitleBar(HWindow);
            UpdateRebarVisuals();
        }

        if (IgnoreWM_SETTINGCHANGE || LeftPanel == NULL || RightPanel == NULL) // a bug report showed that WM_SETTINGCHANGE can be delivered during WM_CREATE of the main window (the panels did not exist yet, so it crashed on NULL access)
            return 0;

        ScheduleDPIReconciliation(HWindow);

        if (darkChanged)
            ColorsChanged(TRUE, FALSE, TRUE);

        // detection based on EXPLORER.EXE on NT4
        if (lParam != 0 && stricmp((LPCTSTR)lParam, "Environment") == 0)
        {
            // environment variables changed, refresh them
            if (Configuration.ReloadEnvVariables)
                RegenEnvironmentVariables();
            return 0;
        }
        if (lParam != 0 && stricmp((LPCTSTR)lParam, "Extensions") == 0)
        {
            // file associations changed, refresh them
            // this path is probably no longer used, it's some old branch,
            // nowadays SHCNE_ASSOCCHANGED broadcasts the change, but NT4 Explorer
            // still handles this branch

            // delay one second so we don't collide with other software using the icon size change trick to reset the icon cache
            if (!SetTimer(HWindow, IDT_ASSOCIATIONSCHNG, 1000, NULL))
                OnAssociationsChangedNotification(FALSE);
            return 0;
        }

        // unknown change, rebuild everything

        GotMouseWheelScrollLines = FALSE; // reload number of lines for wheel scrolling
        InitLocales();
        SetFont(); // panel font follows the system font by default
        SetEnvFont();

        GetShortcutOverlay();
        // Internal Viewer and Find: refresh all windows (font already changed)
        BroadcastConfigChanged();
        if (!IsIconic(HWindow))
        {
            // ensure child windows are laid out again - toolbar sizes may have changed
            RECT wr;
            GetWindowRect(HWindow, &wr);
            int width = wr.right - wr.left;
            int height = wr.bottom - wr.top;
            SetWindowPos(HWindow, NULL, 0, 0, width + 1, height + 1,
                         SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);
            SetWindowPos(HWindow, NULL, 0, 0, width, height,
                         SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);
        }
        LeftPanel->RefreshListBox(-1, -1, LeftPanel->FocusedIndex, FALSE, FALSE);
        RightPanel->RefreshListBox(-1, -1, RightPanel->FocusedIndex, FALSE, FALSE);
        RefreshDiskFreeSpace();

        // the font changed; notify plugins so their toolbars and menu bars call SetFont()
        Plugins.Event(PLUGINEVENT_SETTINGCHANGE, 0);

        return 0;
    }

    case WM_USER_SHCHANGENOTIFY: // received thanks to SHChangeNotifyRegister
    {
        LONG wEventId;
        HANDLE hLock = NULL;

        //      TRACE_E("WM_USER_SHCHANGENOTIFY lParam="<<hex<<lParam<<" wParam="<<hex<<wParam);

        // with newer shell32.dll we must request access to mapped memory containing the parameters
        // (memory cannot be passed between processes and this message came from Explorer)
        // see doc\interesting.zip\Shell Notifications.mht (http://www.geocities.com/SiliconValley/4942/notify.html)

        LPITEMIDLIST* ppidl;
        hLock = SHChangeNotification_Lock((HANDLE)wParam, (DWORD)lParam, &ppidl, &wEventId); // FIXME_X64 - verify casting to (DWORD)
        if (hLock == NULL)
        {
            TRACE_E("SHChangeNotification_Lock failed");
            break;
        }

        // convert PIDL to a path
        char szPath[2 * MAX_PATH];
        szPath[0] = 0; // an empty path means everything changed
        if (ppidl != NULL)
        {
            switch (wEventId)
            {
            case SHCNE_CREATE:
            case SHCNE_DELETE:
            case SHCNE_MKDIR:
            case SHCNE_RMDIR:
            case SHCNE_MEDIAINSERTED:
            case SHCNE_MEDIAREMOVED:
            case SHCNE_DRIVEREMOVED:
            case SHCNE_DRIVEADD:
            case SHCNE_NETSHARE:
            case SHCNE_NETUNSHARE:
            case SHCNE_ATTRIBUTES:
            case SHCNE_UPDATEDIR:
            case SHCNE_UPDATEITEM:
            case SHCNE_SERVERDISCONNECT:
            case SHCNE_DRIVEADDGUI:
            case SHCNE_EXTENDED_EVENT:
            {
                if (!SHGetPathFromIDList(ppidl[0], szPath))
                    szPath[0] = 0;
                break;
            }
            }
        }
        SHChangeNotification_Unlock(hLock); // ppidl is translated, we can free the memory
        ppidl = NULL;

        if (wEventId == SHCNE_UPDATEITEM)
        {
            //        TRACE_I("SHCNE_UPDATEITEM: " << szPath);
            if (LeftPanel != NULL && RightPanel != NULL)
            {
                LeftPanel->IconOverlaysChangedOnPath(szPath);
                RightPanel->IconOverlaysChangedOnPath(szPath);
                if (CutDirectory(szPath))
                {
                    LeftPanel->IconOverlaysChangedOnPath(szPath);
                    RightPanel->IconOverlaysChangedOnPath(szPath);
                }
            }
        }
        else
        {
            if (wEventId == SHCNE_ASSOCCHANGED)
            {
                // change in associations
                // delay one second so we don't collide with other software using the icon size change trick to reset the icon cache
                if (!SetTimer(HWindow, IDT_ASSOCIATIONSCHNG, 1000, NULL))
                    OnAssociationsChangedNotification(FALSE);
            }
            else
            {
                // A device/media/target change must discard cached space and any
                // outstanding result for the former volume occupying this letter.
                const wchar_t changedDrive = szPath[0] && szPath[1] == ':'
                    ? static_cast<wchar_t>(szPath[0]) : 0;
                DriveFreeSpaceInvalidate(changedDrive);

                // after media insertion, automatically perform Retry in the "drive not ready" message box
                // (if it is displayed for the drive with inserted media)
                if (wEventId == SHCNE_MEDIAINSERTED)
                {
                    if (CheckPathRootWithRetryMsgBox[0] != 0 &&
                        HasTheSameRootPath(CheckPathRootWithRetryMsgBox, szPath))
                    {
                        if (LastDriveSelectErrDlgHWnd != NULL)
                            PostMessage(LastDriveSelectErrDlgHWnd, WM_COMMAND, IDRETRY, 0);
                    }
                }

                // if the Alt+F1/F2 menu is open, refresh (read the volume name)
                CFilesWindow* panel = GetActivePanel();
                if (panel != NULL)
                    PostMessage(MainWindow->HWindow, WM_USER_DRIVES_CHANGE, 0, 0);

                // if the panels show CD-ROM or removable media, refresh them
                while (1)
                {
                    if ((panel->Is(ptDisk) || panel->Is(ptZIPArchive)) && !IsUNCPath(panel->GetPath()))
                    {
                        UINT type = MyGetDriveType(panel->GetPath());
                        if (type == DRIVE_CDROM || type == DRIVE_REMOVABLE)
                        {
                            HANDLES(EnterCriticalSection(&TimeCounterSection)); // capture the time when a refresh is needed
                            int t1 = MyTimeCounter++;
                            HANDLES(LeaveCriticalSection(&TimeCounterSection));
                            PostMessage(panel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
                        }
                        if (type == DRIVE_NO_ROOT_DIR) // device disappeared (the drive is invalid)
                        {
                            if (LeftPanel == panel)
                            {
                                if (!ChangeLeftPanelToFixedWhenIdleInProgress)
                                    ChangeLeftPanelToFixedWhenIdle = TRUE;
                            }
                            else
                            {
                                if (!ChangeRightPanelToFixedWhenIdleInProgress)
                                    ChangeRightPanelToFixedWhenIdle = TRUE;
                            }
                        }
                    }
                    if (panel != GetNonActivePanel())
                        panel = GetNonActivePanel();
                    else
                        break;
                }
            }
        }
        break;
    }

        /*
    // WM_DEVICECHANGE didn't work well, for example under Win XP when connecting the DSC F707 camera.
    // A notification about device connection arrived, but the subsequent device name detection
    // (if the Alt+F1/2 menu was displayed) via SHGetFileInfo returned an empty string.
    // I found a thread on Google where someone complains about the same problem
    //
    // http://groups.google.com/groups?hl=en&lr=&ie=UTF-8&oe=UTF-8&threadm=99a435fa.0203280715.69a286a8%40posting.
    // google.com&rnum=1&prev=/groups%3Fhl%3Den%26lr%3D%26ie%3DUTF-8%26oe%3DUTF-8%26q%3Ddevice%2Bname%2Bshgetfileinfo
    //
    // and he solved it with a wait. People recommended abandoning WM_DEVICECHANGE and switching to
    // the undocumented function SHChangeNotifyRegister...
    // (http://www.geocities.com/SiliconValley/4942/notify.html)
    case WM_DEVICECHANGE:
    {
      if (wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE ||
          wParam == DBT_CONFIGCHANGED)  // CD-ROM media change
      {
        // if the Alt+F1/F2 menu is open, refresh (read volume name)
        CFilesWindow *panel = GetActivePanel();
        if (panel != NULL)
          PostMessage(MainWindow->HWindow, WM_USER_DRIVES_CHANGE, 0, 0);

        // if the panels show CD-ROM or removable media, refresh them
        while (1)
        {
          if (panel->Is(ptDisk) || panel->Is(ptZIPArchive))
          {
            UINT type = MyGetDriveType(panel->GetPath());
            if (type == DRIVE_CDROM || type == DRIVE_REMOVABLE)
            {
              HANDLES(EnterCriticalSection(&TimeCounterSection));  // capture the time when a refresh is needed
              int t1 = MyTimeCounter++;
              HANDLES(LeaveCriticalSection(&TimeCounterSection));
              PostMessage(panel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
            }
          }
          if (panel != GetNonActivePanel()) panel = GetNonActivePanel();
          else break;
        }
      }
      break;
    }
    */

    case WM_USER_PROCESSDELETEMAN:
    {
        // delay data processing due to the main window activation after ESC from the viewer on WinXP;
        // without this hack, it somehow did not catch up - the main window stayed inactive and the safe-wait window never appeared
        if (!SetTimer(HWindow, IDT_DELETEMNGR_PROCESS, 200, NULL))
            DeleteManager.ProcessData(); // if the timer fails, run immediately; forget about WinXP
        return 0;
    }

    case WM_DEVICECHANGE:
    {
        if ((wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE) && lParam != 0)
        {
            const DEV_BROADCAST_HDR* device = reinterpret_cast<const DEV_BROADCAST_HDR*>(lParam);
            if (device->dbch_devicetype == DBT_DEVTYP_VOLUME &&
                device->dbch_size >= sizeof(DEV_BROADCAST_VOLUME))
            {
                const DEV_BROADCAST_VOLUME* volume = reinterpret_cast<const DEV_BROADCAST_VOLUME*>(device);
                for (unsigned i = 0; i < 26; ++i)
                    if (volume->dbcv_unitmask & (1UL << i))
                        DriveFreeSpaceInvalidate(static_cast<wchar_t>(L'A' + i));
                if (Configuration.RemovableFreeSpacePolicy != 0 || Configuration.RemoteFreeSpacePolicy != 0)
                    PostMessage(HWindow, WM_USER_DRIVE_FREESPACE_READY, 0, 0);
            }
        }
        break;
    }

    case WM_USER_DRIVE_FREESPACE_READY:
    {
        if (LeftPanel != NULL && LeftPanel->OpenedDrivesList != NULL)
            LeftPanel->OpenedDrivesList->UpdateFreeSpace();
        if (RightPanel != NULL && RightPanel->OpenedDrivesList != NULL)
            RightPanel->OpenedDrivesList->UpdateFreeSpace();
        for (int i = 0; i < GetDetachedTabCount(); ++i)
        {
            CFilesWindow* panel = GetDetachedTabAt(i);
            if (panel != NULL && panel->OpenedDrivesList != NULL)
                panel->OpenedDrivesList->UpdateFreeSpace();
        }
        return 0;
    }

    case WM_USER_DRIVES_CHANGE:
    {
        CFilesWindow* panel = GetActivePanel();
        if (panel->OpenedDrivesList != NULL)
        {
            // rebuild the menu
            panel->OpenedDrivesList->RebuildMenu();
        }
        CDriveBar* copyDrivesListFrom = NULL;
        if (DriveBar != NULL && DriveBar->HWindow != NULL)
        {
            DriveBar->RebuildDrives();
            copyDrivesListFrom = DriveBar;
        }
        if (DriveBar2 != NULL && DriveBar2->HWindow != NULL)
            DriveBar2->RebuildDrives(copyDrivesListFrom);
        return 0;
    }

    case WM_USER_PANELTAB_CONTEXTCOMMAND:
    {
        UINT command = PendingPanelTabContextCommand;
        ULONGLONG tabId = PendingPanelTabContextTabId;
        CPanelSide side = PendingPanelTabContextSide;
        PendingPanelTabContextCommand = 0;
        PendingPanelTabContextTabId = 0;

        CFilesWindow* panel = NULL;
        TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(side);
        for (int i = 0; i < tabs.Count; ++i)
        {
            if (tabs[i] != NULL && tabs[i]->GetPanelTabId() == tabId)
            {
                panel = tabs[i];
                break;
            }
        }
        if (panel == NULL)
            return 0;

        if (command == CM_DETACHTAB)
            DetachPanelTab(panel);
        else if ((side == cpsLeft && command == CM_LEFT_MOVETABTORIGHT) ||
                 (side == cpsRight && command == CM_RIGHT_MOVETABTOLEFT))
        {
            SwitchPanelTab(panel);
            CommandMoveTabToOtherSide(side, panel);
        }
        return 0;
    }

    case WM_USER_ENTERMENULOOP:
    case WM_USER_LEAVEMENULOOP:
    {
        // turn off any tooltip
        SetCurrentToolTip(NULL, 0);

        // if someone is monitoring the mouse, end the monitoring
        TRACKMOUSEEVENT tme;
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_QUERY;
        if (TrackMouseEvent(&tme) && tme.hwndTrack != NULL)
            SendMessage(tme.hwndTrack, WM_MOUSELEAVE, 0, 0);

        // let the existing caret hide (or show again) so it does not distract the user
        CancelPanelsUI(); // cancel QuickSearch and QuickEdit
        if (EditMode)
        {
            if (uMsg == WM_USER_ENTERMENULOOP)
                EditWindow->HideCaret();
            else
                EditWindow->ShowCaret();
        }

        if (uMsg == WM_USER_ENTERMENULOOP)
            UserMenuIconBkgndReader.BeginUserMenuIconsInUse();
        else
            UserMenuIconBkgndReader.EndUserMenuIconsInUse();

        // Ensure the enablers are set correctly so enabled items in the menu reflect
        // the real state. Also update the bottom toolbar status.
        OnEnterIdle();
        return 0;
    }

    case WM_USER_TBDROPDOWN:
    {
        CToolBar* tlb = (CToolBar*)WindowsManager.GetWindowPtr((HWND)wParam);
        if (tlb == NULL)
            return 0;
        int index = (int)lParam;
        TLBI_ITEM_INFO2 tii;
        tii.Mask = TLBI_MASK_ID;
        if (!tlb->GetItemInfo2(index, TRUE, &tii))
            return 0;

        DWORD id = tii.ID;

        RECT r;
        tlb->GetItemRect(index, r);

        switch (id)
        {
        case CM_LCHANGEDRIVE:
        case CM_RCHANGEDRIVE:
        {
            SendMessage(HWindow, WM_COMMAND, id, 0);
            break;
        }

        case CM_OPENHOTPATHSDROP:
        {
            CMenuPopup menu;
            HotPaths.FillHotPathsMenu(&menu, HotPathMenuCommandForToolBar(this, tlb));
            menu.Track(0, r.left, r.bottom, HWindow, &r);
            break;
        }

        case CM_USERMENUDROP:
        {
            UserMenuIconBkgndReader.BeginUserMenuIconsInUse();
            CMenuPopup menu;
            FillUserMenu(&menu);
            // another lock/unlock cycle (BeginUserMenuIconsInUse + EndUserMenuIconsInUse)
            // will occur in WM_USER_ENTERMENULOOP + WM_USER_LEAVEMENULOOP, but
            // it is nested and lightweight, so we ignore it and do not fight it
            menu.Track(0, r.left, r.bottom, HWindow, &r);
            UserMenuIconBkgndReader.EndUserMenuIconsInUse();
            break;
        }

        case CM_NEWDROP:
        {
            CMenuPopup menu(CML_FILES_NEW);
            menu.Track(0, r.left, r.bottom, HWindow, &r);
            break;
        }

        case CM_OPEN_FOLDER_DROP:
        {
            CMenuPopup menu;

            CGUIMenuPopupAbstract* popup = MainMenu.GetSubMenu(CML_COMMANDS, FALSE);
            if (popup != NULL)
            {
                popup = popup->GetSubMenu(CML_COMMANDS_FOLDERS, FALSE);
                if (popup != NULL)
                    popup->Track(0, r.left, r.bottom, HWindow, &r);
            }
            break;
        }

        case CM_ACTIVEBACK:
        case CM_ACTIVEFORWARD:
        case CM_LBACK:
        case CM_LFORWARD:
        case CM_RBACK:
        case CM_RFORWARD:
        {
            BOOL forward = id == CM_ACTIVEFORWARD || id == CM_LFORWARD || id == CM_RFORWARD;

            CMenuPopup menu;
            CFilesWindow* panel = GetActivePanel();
            if (id == CM_LBACK || id == CM_LFORWARD)
                panel = LeftPanel;
            if (id == CM_RBACK || id == CM_RFORWARD)
                panel = RightPanel;
            panel->PathHistory->FillBackForwardPopupMenu(&menu, forward);
            DWORD cmd = menu.Track(MENU_TRACK_RETURNCMD,
                                   r.left, r.bottom,
                                   HWindow, &r);
            if (cmd != 0)
                panel->PathHistory->Execute(cmd, forward, panel);
            break;
        }

        case CM_ACTIVEVIEWMODE:
        case CM_LEFTVIEWMODE:
        case CM_RIGHTVIEWMODE:
        {
            CMenuPopup menu;
            int type = 0;
            if (id == CM_LEFTVIEWMODE)
                type = 1;
            else if (id == CM_RIGHTVIEWMODE)
                type = 2;
            FillViewModeMenu(&menu, 0, type);
            menu.Track(0, r.left, r.bottom, HWindow, &r);
            break;
        }

        case CM_VIEW:
        case CM_EDIT:
        {
            CFilesWindow* activePanel = GetActivePanel();
            if (activePanel == NULL)
                break;

            CMenuPopup popup(id == CM_VIEW ? CML_FILES_VIEWWITH : 0);

            if (id == CM_VIEW)
                activePanel->FillViewWithMenu(&popup);
            else
                activePanel->FillEditWithMenu(&popup);

            popup.Track(0, r.left, r.bottom, HWindow, &r);
            break;
        }
        }

        if (id >= CM_USERMENU_MIN && id <= CM_USERMENU_MAX)
        {
            // user clicked a group in the User Menu Toolbar
            int iterator = id - CM_USERMENU_MIN;
            int endIndex = UserMenuItems->GetSubmenuEndIndex(iterator);
            if (endIndex != -1)
            {
                UserMenuIconBkgndReader.BeginUserMenuIconsInUse();
                iterator++;
                CMenuPopup menu;
                FillUserMenu2(&menu, &iterator, endIndex);
                // another lock/unlock cycle (BeginUserMenuIconsInUse + EndUserMenuIconsInUse)
                // will occur in WM_USER_ENTERMENULOOP + WM_USER_LEAVEMENULOOP,
                // but it is nested and lightweight, so we ignore it
                menu.Track(0, r.left, r.bottom, HWindow, &r);
                UserMenuIconBkgndReader.EndUserMenuIconsInUse();
            }
        }

        if (id >= CM_PLUGINCMD_MIN && id <= CM_PLUGINCMD_MAX)
        {
            // user clicked on the plugin icon in the PluginsBar;
            int index2 = id - CM_PLUGINCMD_MIN; // index of the plugin in CPlugions::Data
            CMenuPopup menu(CML_PLUGINS_SUBMENU);
            if (Plugins.InitPluginMenuItemsForBar(HWindow, index2, &menu))
                menu.Track(0, r.left, r.bottom, HWindow, &r);
        }

        if (id >= CM_EXTTOOLBAR_MIN && id <= CM_EXTTOOLBAR_MAX)
        {
            CFilesWindow* panel = GetActivePanel();
            BOOL unselect = FALSE;
            if (panel != NULL &&
                Plugins.ExecuteToolbarButton(
                    panel, HWindow, id, unselect, &r) &&
                unselect)
            {
                panel->StoreSelection();
                panel->SetSel(FALSE, -1, TRUE);
                PostMessage(
                    panel->HWindow, WM_USER_SELCHANGED, 0, 0);
            }
        }

        if (id >= CM_DRIVEBAR_MIN && id <= CM_DRIVEBAR_MAX)
            DriveBar->Execute(id);
        if (id >= CM_DRIVEBAR2_MIN && id <= CM_DRIVEBAR2_MAX)
            DriveBar2->Execute(id);
        return 0;
    }

    case WM_USER_REPAINTALLICONS:
    {
        if (LeftPanel != NULL)
            LeftPanel->RepaintIconOnly(-1); // all
        if (RightPanel != NULL)
            RightPanel->RepaintIconOnly(-1); // all
        return 0;
    }

    case WM_USER_REPAINTSTATUSBARS:
    {
        for (size_t i = 0; i < StatusWindows.size(); i++)
        {
            CStatusWindow* window = StatusWindows[i];
            if (window != NULL)
                window->InvalidateAndUpdate(FALSE);
        }
        return 0;
    }

    case WM_USER_SHOWWINDOW:
    {
        if (!SalamanderBusy)
        {
            SalamanderBusy = TRUE; // now BUSY
            LastSalamanderIdleTime = GetTickCount();
            BringWindowToTop(HWindow); // probably not important, but I saw it in a sample so I am adding it here too
            if (IsIconic(HWindow))
            {
                // SetForegroundWindow: this is crucial. If we don't call it and
                // "only one instance" with the tray is active, Salamander sometimes
                // appears in the background and only later moves to the front.
                SetForegroundWindow(HWindow);
                ShowWindow(HWindow, SW_RESTORE);
            }
            else
                SetForegroundWindow(HWindow);
        }
        return 0;
    }

    case WM_USER_SKIPONEREFRESH:
    {
        if (!SetTimer(NULL, 0, 500, SkipOneARTimerProc))
        {
            SkipOneActivateRefresh = FALSE;
        }
        return 0;
    }

        /*
    case WM_USER_SETPATHS:
    {
      if (!SalamanderBusy && MainWindow != NULL && MainWindow->CanClose)  // not BUSY and already started, otherwise ignore requests from other processes
      {
        SalamanderBusy = TRUE;   // now BUSY
        LastSalamanderIdleTime = GetTickCount();
        CSetPathsParams params;
        ZeroMemory(&params, sizeof(params)); // default values
        HANDLE sendingProcess = HANDLES_Q(OpenProcess(PROCESS_DUP_HANDLE, FALSE, wParam));
        HANDLE sendingFM = (HGLOBAL)lParam;

        HANDLE fm;
        BOOL alreadyDone = FALSE;
        if (sendingProcess != NULL &&
            HANDLES(DuplicateHandle(sendingProcess, sendingFM,          // sending-process file-mapping
                                    GetCurrentProcess(), &fm,           // this process file-mapping
                                    0, FALSE, DUPLICATE_SAME_ACCESS)))
        {
          CSetPathsParams *unsafe = (CSetPathsParams *)HANDLES(MapViewOfFile(fm, FILE_MAP_WRITE, 0, 0, sizeof(CSetPathsParams))); // FIXME_X64 are we passing x86/x64 incompatible data?
          if (unsafe != NULL)
          {
            alreadyDone = unsafe->Received;
            if (!alreadyDone)
            {
              lstrcpyn(params.LeftPath, unsafe->LeftPath, MAX_PATH);
              lstrcpyn(params.RightPath, unsafe->RightPath, MAX_PATH - 1);

              if (unsafe->MagicSignature1 == 0x07f2ab13 && unsafe->MagicSignature2 == 0x471e0901)
              {
                // new features since 2.52
                // WORD version = unsafe->StructVersion; // not used yet, the first version is recognized by the presence of signatures
                lstrcpyn(params.ActivePath, unsafe->ActivePath, MAX_PATH);
                params.ActivatePanel = unsafe->ActivatePanel;
              }
              // we return the result value having taken over the data
              unsafe->Received = TRUE;
            }
            HANDLES(UnmapViewOfFile(unsafe));
          }
          HANDLES(CloseHandle(fm));
        }
        if (sendingProcess != NULL) HANDLES(CloseHandle(sendingProcess));

        if (!alreadyDone)
          ApplyCommandLineParams(&params);
      }
      return 0;
    }
*/

    case WM_USER_AUTOCONFIG:
    {
        PackAutoconfig(HWindow);
        return 0;
    }

    case WM_USER_VIEWERCONFIG:
    {
        if (GetForegroundWindow() != HWindow)
            SetForegroundWindow(HWindow); // so we rise above the viewer
        OnConfiguration(CCFG_MODE_INTERNAL_VIEWER, 0);
        HWND hCaller = (HWND)wParam;
        if (IsWindow(hCaller))
        {
            // If the window that invoked us still exists, try to bring it to
            // the foreground. This is a bit dirty because if it opens a modal
            // dialog in the meantime, it won't get activation. But I don't care,
            // the viewer will (hopefully) end up inside Salamander - in the plugin ;-)
            SetForegroundWindow(hCaller);
        }
        return 0;
    }

    case WM_USER_CONFIGURATION:
    {
        OnConfiguration((int)wParam, (int)lParam);
        return 0;
    }

    case WM_SYSCOMMAND:
    {
        if (HasLockedUI())
            break;

        // if the user pressed the Alt button while the initial splash window was shown,
        // the system menu could be entered before MainWindow appeared and the splash
        // window remained open until the user pressed Escape
        // if MainWindow is not yet visible, disable entering the Window menu
        if (wParam == SC_KEYMENU && !IsWindowVisible(HWindow))
            return 0;

        // set status bar as appropriate
        UINT nItemID = wParam != CM_ALWAYSONTOP ? ((UINT)wParam & 0xFFF0) : (UINT)wParam;

        // don't interfere with system commands if not in help mode
        if (HelpMode)
        {
            switch (nItemID)
            {
            case SC_SIZE:
            case SC_MOVE:
            case SC_MINIMIZE:
            case SC_MAXIMIZE:
            case SC_NEXTWINDOW:
            case SC_PREVWINDOW:
            case SC_CLOSE:
            case SC_RESTORE:
            case SC_TASKLIST:
            {
                OpenHtmlHelp(NULL, HWindow, HHCDisplayContext, IDH_SYSMENUCMDS, FALSE);
                return 0;
            }

            case CM_ALWAYSONTOP:
            {
                OpenHtmlHelp(NULL, HWindow, HHCDisplayContext, nItemID, FALSE);
                return 0;
            }
            }
        }

        if (wParam == CM_ALWAYSONTOP)
            WindowProc(WM_COMMAND, wParam, lParam); // pass it on

        if (Configuration.StatusArea && wParam == SC_MINIMIZE)
        {
            ShowWindow(HWindow, SW_MINIMIZE);
            ShowWindow(HWindow, SW_HIDE);
            return 0;
        }
        break;
    }

    case WM_USER_FLASHWINDOW:
    {
        FlashWindow(HWindow, TRUE);
        Sleep(100);
        FlashWindow(HWindow, FALSE);
        return 0;
    }

    case WM_APPCOMMAND:
    {
        // we catch messages coming especially from newer mice (4th button and above)
        // and multimedia keyboards
        // viz https://forum.altap.cz/viewtopic.php?t=192
        DWORD cmd = GET_APPCOMMAND_LPARAM(lParam);
        switch (cmd)
        {
        case APPCOMMAND_BROWSER_BACKWARD:
        {
            SendMessage(HWindow, WM_COMMAND, CM_ACTIVEBACK, 0);
            return TRUE;
        }

        case APPCOMMAND_BROWSER_FORWARD:
        {
            SendMessage(HWindow, WM_COMMAND, CM_ACTIVEFORWARD, 0);
            return TRUE;
        }
        }
        break;
    }

    case WM_COMMAND:
    {
        if (IsExtensionsMenuCommandId((DWORD)wParam))
        {
            ExecuteExtensionsMenuCommand(this, (DWORD)wParam);
            return 0;
        }

        CFilesWindow* branchCommandPanel = GetActivePanel();
        if (branchCommandPanel != NULL && branchCommandPanel->IsBranchView() &&
            !BranchReadOnlyCommandAllowed(LOWORD(wParam))) return 0;
        if (HelpMode && (HWND)lParam == NULL && LOWORD(wParam) != CM_HELP_CONTEXT)
        {
            DWORD id = LOWORD(wParam);

            if (id >= CM_PLUGINCMD_MIN && id <= CM_PLUGINCMD_MAX)
            { // command of a plugin (submenu of Plugins menu)
                if (Plugins.HelpForMenuItem(HWindow, LOWORD(wParam)))
                    return 0;
                else
                    id = CM_LAST_PLUGIN_CMD; // if the plugin has no help, show Salamander's help "Using Plugins"
            }

            // adjust ranges to their first value
            if (id > CM_USERMENU_MIN && id <= CM_USERMENU_MAX)
                id = CM_USERMENU_MIN;
            if (id > CM_DRIVEBAR_MIN && id <= CM_DRIVEBAR_MAX)
                id = CM_DRIVEBAR_MIN;
            if (id > CM_DRIVEBAR2_MIN && id <= CM_DRIVEBAR2_MAX)
                id = CM_DRIVEBAR2_MIN;
            if (id > CM_PLUGINCFG_MIN && id <= CM_PLUGINCFG_MAX)
                id = CM_PLUGINCFG_MIN;
            if (id > CM_PLUGINABOUT_MIN && id <= CM_PLUGINABOUT_MAX)
                id = CM_PLUGINABOUT_MIN;

            if (id > CM_ACTIVEMODE_1 && id <= CM_ACTIVEMODE_10)
                id = CM_ACTIVEMODE_1;
            if (id > CM_LEFTMODE_1 && id <= CM_LEFTMODE_10)
                id = CM_LEFTMODE_1;
            if (id > CM_RIGHTMODE_1 && id <= CM_RIGHTMODE_10)
                id = CM_RIGHTMODE_1;
            if (id >= CM_ACTIVEEXTRAMODE_MIN && id <= CM_RIGHTEXTRAMODE_MAX)
                id = CM_ACTIVEMODE_1;

            if (id > CM_LEFTSORTBY_MIN && id <= CM_LEFTSORTBY_MAX)
                id = CM_LEFTSORTBY_MIN;
            if (id > CM_RIGHTSORTBY_MIN && id <= CM_RIGHTSORTBY_MAX)
                id = CM_RIGHTSORTBY_MIN;

            if (id > CM_LEFTHOTPATH_MIN && id <= CM_LEFTHOTPATH_MAX)
                id = CM_LEFTHOTPATH_MIN;
            if (id > CM_RIGHTHOTPATH_MIN && id <= CM_RIGHTHOTPATH_MAX)
                id = CM_RIGHTHOTPATH_MIN;

            if (id > CM_LEFTHISTORYPATH_MIN && id <= CM_LEFTHISTORYPATH_MAX)
                id = CM_LEFTHISTORYPATH_MIN;
            if (id > CM_RIGHTHISTORYPATH_MIN && id <= CM_RIGHTHISTORYPATH_MAX)
                id = CM_RIGHTHISTORYPATH_MIN;

            if (id > CM_CODING_MIN && id <= CM_CODING_MAX)
                id = CM_CODING_MIN;

            if (id > CM_NEWMENU_MIN && id <= CM_NEWMENU_MAX)
                id = CM_NEWMENU_MIN;

            OpenHtmlHelp(NULL, HWindow, HHCDisplayContext, id, FALSE);

            return 0;
        }
        CFilesWindow* activePanel = GetActivePanel();
        if (activePanel == NULL || LeftPanel == NULL || RightPanel == NULL)
        {
            TRACE_E("activePanel == NULL || LeftPanel == NULL || RightPanel == NULL");
            return 0;
        }

        if (IsDetachedTabActive())
        {
            BOOL needsOppositePanel = FALSE;
            switch (LOWORD(wParam))
            {
            case CM_ACTIVE_AS_OTHER:
            case CM_SWAPPANELS:
                needsOppositePanel = TRUE;
                break;
            }
            if (needsOppositePanel)
            {
                SalMessageBox(HDetachedTabWindow != NULL ? HDetachedTabWindow : HWindow,
                              LoadStr(IDS_DETACHED_TAB_UNSUPPORTED), LoadStr(IDS_INFOTITLE),
                              MB_OK | MB_ICONINFORMATION);
                return 0;
            }
        }

        // exit quick-search mode
        if (LOWORD(wParam) != CM_ACTIVEREFRESH &&         // except refresh in the active panel
            LOWORD(wParam) != CM_LEFTREFRESH &&           // except refresh in the left panel
            LOWORD(wParam) != CM_RIGHTREFRESH &&          // except refresh in the right panel
            (HIWORD(wParam) == 0 || HIWORD(wParam) == 1)) // only from menu or accelerator
        {
            CancelPanelsUI(); // cancel QuickSearch and QuickEdit
        }

        if (LOWORD(wParam) >= CM_NEWMENU_MIN && LOWORD(wParam) <= CM_NEWMENU_MAX)
        { // command from the New menu
            if (ContextMenuNew->MenuIsAssigned() && activePanel->CheckPath(TRUE) == ERROR_SUCCESS)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                {
                    CALL_STACK_MESSAGE1("CMainWindow::WindowProc::menu_new");
                    IContextMenu* menu2 = ContextMenuNew->GetMenu2();
                    menu2->AddRef(); // just in case ContextMenuNew vanishes asynchronously (message loop)
                    CShellExecuteWnd shellExecuteWnd;
                    CMINVOKECOMMANDINFO ici;
                    ici.cbSize = sizeof(CMINVOKECOMMANDINFO);
                    ici.fMask = 0;
                    ici.hwnd = shellExecuteWnd.Create(HWindow, "SEW: CMainWindow::WindowProc cmd=%d", LOWORD(wParam) - CM_NEWMENU_MIN);
                    ici.lpVerb = MAKEINTRESOURCE((LOWORD(wParam) - CM_NEWMENU_MIN));
                    ici.lpParameters = NULL;
                    ici.lpDirectory = activePanel->GetPath();
                    ici.nShow = SW_SHOWNORMAL;
                    ici.dwHotKey = 0;
                    ici.hIcon = 0;
                    activePanel->FocusFirstNewItem = TRUE; // select the newly generated file/directory

                    CMainWindowWindowProcAux(menu2, ici);

                    menu2->Release();
                }
                //---  refresh directories that are not automatically refreshed
                // announce a change in the current directory (a new file or directory is most likely created there)
                MainWindow->PostChangeOnPathNotification(activePanel->GetPath(), FALSE);
            }
            else
                TRACE_E("ContextMenuNew is not valid anymore, it is not posible to invoke menu New command.");
            return 0;
        }

        if (LOWORD(wParam) >= CM_PLUGINABOUT_MIN && LOWORD(wParam) <= CM_PLUGINABOUT_MAX)
        {
            Plugins.OnPluginAbout(HWindow, LOWORD(wParam) - CM_PLUGINABOUT_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_PLUGINCFG_MIN && LOWORD(wParam) <= CM_PLUGINCFG_MAX)
        {
            Plugins.OnPluginConfiguration(HWindow, LOWORD(wParam) - CM_PLUGINCFG_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_EXTTOOLBAR_MIN &&
            LOWORD(wParam) <= CM_EXTTOOLBAR_MAX)
        {
            BOOL unselect = FALSE;
            if (Plugins.ExecuteToolbarButton(activePanel, HWindow,
                                              LOWORD(wParam), unselect) &&
                unselect)
            {
                activePanel->StoreSelection();
                activePanel->SetSel(FALSE, -1, TRUE);
                PostMessage(activePanel->HWindow, WM_USER_SELCHANGED, 0, 0);
            }
            UpdateWindow(HWindow);
            return 0;
        }

        if (LOWORD(wParam) >= CM_PLUGINCMD_MIN && LOWORD(wParam) <= CM_PLUGINCMD_MAX)
        { // command from a plugin menu
            // lower the thread priority to "normal" (so operations don't burden the system)
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

            if (Plugins.ExecuteMenuItem(activePanel, HWindow, LOWORD(wParam)))
            {
                activePanel->StoreSelection();                               // save selection for Restore Selection command
                activePanel->SetSel(FALSE, -1, TRUE);                        // explicit redraw
                PostMessage(activePanel->HWindow, WM_USER_SELCHANGED, 0, 0); // sel-change notify
            }

            // raise the thread priority again, the operation has finished
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

            // restoring the contents of non-automatic panels is up to plugins

            UpdateWindow(HWindow);
            return 0;
        }

        if (LOWORD(wParam) == CM_LAST_PLUGIN_CMD)
        { // Plugins/Last Command action
            // lower the thread priority to "normal" (so operations don't burden the system)
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

            if (Plugins.OnLastCommand(activePanel, HWindow))
            {
                activePanel->StoreSelection();                               // save selection for Restore Selection command
                activePanel->SetSel(FALSE, -1, TRUE);                        // explicit redraw
                PostMessage(activePanel->HWindow, WM_USER_SELCHANGED, 0, 0); // sel-change notify
            }

            // raise the thread priority again, the operation has finished
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

            // restoring the contents of non-automatic panels is up to plugins

            UpdateWindow(HWindow);
            return 0;
        }

        if (LOWORD(wParam) >= CM_USERMENU_MIN && LOWORD(wParam) <= CM_USERMENU_MAX)
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command

                CUserMenuAdvancedData userMenuAdvancedData;

                char* list = userMenuAdvancedData.ListOfSelNames;
                char* listEnd = list + USRMNUARGS_MAXLEN - 1;
                BOOL smallBuf = FALSE;
                if (activePanel->SelectedCount > 0)
                {
                    int count = activePanel->Files->Count + activePanel->Dirs->Count;
                    int i;
                    for (i = 0; i < count; i++)
                    {
                        CFileData* file = (i < activePanel->Dirs->Count) ? &activePanel->Dirs->At(i) : &activePanel->Files->At(i - activePanel->Dirs->Count);
                        if (file->Selected)
                        {
                            if (list > userMenuAdvancedData.ListOfSelNames)
                            {
                                if (list < listEnd)
                                    *list++ = ' ';
                                else
                                    break;
                            }
                            if (!AddToListOfNames(&list, listEnd, file->Name, file->NameLen))
                                break;
                        }
                    }
                    if (i < count)
                        smallBuf = TRUE;
                }
                else // take the focused item
                {
                    BOOL subDir;
                    if (activePanel->Dirs->Count > 0)
                        subDir = (strcmp(activePanel->Dirs->At(0).Name, "..") == 0);
                    else
                        subDir = FALSE;
                    int index = activePanel->GetCaretIndex();
                    if (index >= 0 && index < activePanel->Files->Count + activePanel->Dirs->Count &&
                        (index != 0 || !subDir))
                    {
                        CFileData* file = (index < activePanel->Dirs->Count) ? &activePanel->Dirs->At(index) : &activePanel->Files->At(index - activePanel->Dirs->Count);
                        if (!AddToListOfNames(&list, listEnd, file->Name, file->NameLen))
                            smallBuf = TRUE;
                    }
                }
                if (smallBuf)
                {
                    userMenuAdvancedData.ListOfSelNames[0] = 0; // small buffer for the list of selected names
                    userMenuAdvancedData.ListOfSelNamesIsEmpty = FALSE;
                }
                else
                {
                    *list = 0;
                    userMenuAdvancedData.ListOfSelNamesIsEmpty = userMenuAdvancedData.ListOfSelNames[0] == 0;
                }

                char* listFull = userMenuAdvancedData.ListOfSelFullNames;
                char* listFullEnd = listFull + USRMNUARGS_MAXLEN - 1;
                smallBuf = FALSE;
                std::string fullName;
                if (activePanel->SelectedCount > 0)
                {
                    int count = activePanel->Files->Count + activePanel->Dirs->Count;
                    int i;
                    for (i = 0; i < count; i++)
                    {
                        CFileData* file = (i < activePanel->Dirs->Count) ? &activePanel->Dirs->At(i) : &activePanel->Files->At(i - activePanel->Dirs->Count);
                        if (file->Selected)
                        {
                            if (listFull > userMenuAdvancedData.ListOfSelFullNames)
                            {
                                if (listFull < listFullEnd)
                                    *listFull++ = ' ';
                                else
                                    break;
                            }
                            fullName = SalWideToMultiBytePath(activePanel->GetItemFullPathW(*file).c_str(), CP_UTF8);
                            if (!AddToListOfNames(&listFull, listFullEnd, fullName.c_str(), (int)fullName.size()))
                                break;
                        }
                    }
                    if (i < count)
                        smallBuf = TRUE;
                }
                else // take the focused item
                {
                    BOOL subDir;
                    if (activePanel->Dirs->Count > 0)
                        subDir = (strcmp(activePanel->Dirs->At(0).Name, "..") == 0);
                    else
                        subDir = FALSE;
                    int index = activePanel->GetCaretIndex();
                    if (index >= 0 && index < activePanel->Files->Count + activePanel->Dirs->Count &&
                        (index != 0 || !subDir))
                    {
                        CFileData* file = (index < activePanel->Dirs->Count) ? &activePanel->Dirs->At(index) : &activePanel->Files->At(index - activePanel->Dirs->Count);
                        fullName = SalWideToMultiBytePath(activePanel->GetItemFullPathW(*file).c_str(), CP_UTF8);
                        if (!AddToListOfNames(&listFull, listFullEnd, fullName.c_str(), (int)fullName.size()))
                        {
                            smallBuf = TRUE;
                        }
                    }
                }
                if (smallBuf)
                {
                    userMenuAdvancedData.ListOfSelFullNames[0] = 0; // small buffer for the list of selected full names
                    userMenuAdvancedData.ListOfSelFullNamesIsEmpty = FALSE;
                }
                else
                {
                    *listFull = 0;
                    userMenuAdvancedData.ListOfSelFullNamesIsEmpty = userMenuAdvancedData.ListOfSelFullNames[0] == 0;
                }

                if (LeftPanel->Is(ptDisk))
                {
                    std::string panelPath = SalWideToMultiBytePath(LeftPanel->GetPathW(), CP_UTF8);
                    strcpy(userMenuAdvancedData.FullPathLeft, panelPath.c_str());
                    if (!SalPathAddBackslash(userMenuAdvancedData.FullPathLeft, CUserMenuAdvancedData::PathCapacity))
                        userMenuAdvancedData.FullPathLeft[0] = 0;
                }
                else
                    userMenuAdvancedData.FullPathLeft[0] = 0;
                if (RightPanel->Is(ptDisk))
                {
                    std::string panelPath = SalWideToMultiBytePath(RightPanel->GetPathW(), CP_UTF8);
                    strcpy(userMenuAdvancedData.FullPathRight, panelPath.c_str());
                    if (!SalPathAddBackslash(userMenuAdvancedData.FullPathRight, CUserMenuAdvancedData::PathCapacity))
                        userMenuAdvancedData.FullPathRight[0] = 0;
                }
                else
                    userMenuAdvancedData.FullPathRight[0] = 0;
                userMenuAdvancedData.FullPathInactive = (activePanel == LeftPanel) ? userMenuAdvancedData.FullPathRight : userMenuAdvancedData.FullPathLeft;

                userMenuAdvancedData.CompareName1[0] = 0;
                userMenuAdvancedData.CompareName2[0] = 0;
                userMenuAdvancedData.CompareNamesAreDirs = FALSE;
                userMenuAdvancedData.CompareNamesReversed = FALSE;
                CFilesWindow* inactivePanel = (activePanel == LeftPanel) ? RightPanel : LeftPanel;
                CFileData* f1 = NULL;
                CFileData* f2 = NULL;
                BOOL f2FromInactPanel = FALSE;
                int focus = activePanel->GetCaretIndex();
                BOOL focusOnUpDir = (focus == 0 && activePanel->Dirs->Count > 0 &&
                                     strcmp(activePanel->Dirs->At(0).Name, "..") == 0);
                int indexes[3];
                int selCount = activePanel->GetSelItems(3, indexes); // interested in: 0-2=number selected, 3=more than two
                int tgtIndexes[2];
                int tgtSelCount = inactivePanel->Is(ptDisk) ? inactivePanel->GetSelItems(2, tgtIndexes) : 0; // interested in: 0-1=number selected, 2=more than one
                if (selCount == 2)                                                                           // two selected items in the source panel
                {
                    if ((indexes[0] < activePanel->Dirs->Count) == (indexes[1] < activePanel->Dirs->Count)) // both items are files/directories
                    {
                        f1 = (indexes[0] < activePanel->Dirs->Count) ? &activePanel->Dirs->At(indexes[0]) : &activePanel->Files->At(indexes[0] - activePanel->Dirs->Count);
                        f2 = (indexes[1] < activePanel->Dirs->Count) ? &activePanel->Dirs->At(indexes[1]) : &activePanel->Files->At(indexes[1] - activePanel->Dirs->Count);
                        userMenuAdvancedData.CompareNamesAreDirs = (indexes[0] < activePanel->Dirs->Count);
                    }
                }
                else
                {
                    if (selCount == 1) // one selected item in the source panel
                    {
                        f1 = (indexes[0] < activePanel->Dirs->Count) ? &activePanel->Dirs->At(indexes[0]) : &activePanel->Files->At(indexes[0] - activePanel->Dirs->Count);
                        userMenuAdvancedData.CompareNamesAreDirs = (indexes[0] < activePanel->Dirs->Count);
                        if (!focusOnUpDir && focus != indexes[0] && tgtSelCount != 1)
                        {
                            if ((focus < activePanel->Dirs->Count) == userMenuAdvancedData.CompareNamesAreDirs) // both items are files/directories
                            {
                                f2 = (focus < activePanel->Dirs->Count) ? &activePanel->Dirs->At(focus) : &activePanel->Files->At(focus - activePanel->Dirs->Count);
                            }
                        }
                    }
                    else
                    {
                        if (selCount == 0) // no selected item in the source panel, take the focus
                        {
                            if (!focusOnUpDir)
                            {
                                if (focus >= 0 && focus < activePanel->Dirs->Count + activePanel->Files->Count)
                                {
                                    f1 = (focus < activePanel->Dirs->Count) ? &activePanel->Dirs->At(focus) : &activePanel->Files->At(focus - activePanel->Dirs->Count);
                                    userMenuAdvancedData.CompareNamesAreDirs = (focus < activePanel->Dirs->Count);
                                }
                            }
                        }
                    }
                }
                if (f1 != NULL && f2 == NULL)
                {
                    if (tgtSelCount == 1 &&
                        (tgtIndexes[0] < inactivePanel->Dirs->Count) == userMenuAdvancedData.CompareNamesAreDirs) // both items are files/directories
                    {
                        f2 = (tgtIndexes[0] < inactivePanel->Dirs->Count) ? &inactivePanel->Dirs->At(tgtIndexes[0]) : &inactivePanel->Files->At(tgtIndexes[0] - inactivePanel->Dirs->Count);
                        f2FromInactPanel = TRUE;
                    }
                    else
                    {
                        if (inactivePanel->Is(ptDisk))
                        {
                            int c = inactivePanel->Dirs->Count + inactivePanel->Files->Count;
                            int i;
                            for (i = 0; i < c; i++)
                            {
                                CFileData* f = (i < inactivePanel->Dirs->Count) ? &inactivePanel->Dirs->At(i) : &inactivePanel->Files->At(i - inactivePanel->Dirs->Count);
                                if (f->NameLen == f1->NameLen &&
                                    StrICmp(f->Name, f1->Name) == 0)
                                {
                                    if ((i < inactivePanel->Dirs->Count) == userMenuAdvancedData.CompareNamesAreDirs) // both items are files/directories
                                    {
                                        f2 = f;
                                        f2FromInactPanel = TRUE;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                if (f1 != NULL)
                {
                    std::string comparedName = SalWideToMultiBytePath(activePanel->GetItemFullPathW(*f1).c_str(), CP_UTF8);
                    strcpy(userMenuAdvancedData.CompareName1, comparedName.c_str());
                }
                if (f2 != NULL)
                {
                    std::string comparedName = SalWideToMultiBytePath(
                        (f2FromInactPanel ? inactivePanel : activePanel)->GetItemFullPathW(*f2).c_str(), CP_UTF8);
                    strcpy(userMenuAdvancedData.CompareName2, comparedName.c_str());
                    if (f2FromInactPanel && inactivePanel == LeftPanel)
                        userMenuAdvancedData.CompareNamesReversed = TRUE;
                }
                if (userMenuAdvancedData.CompareName1[0] != 0 &&
                    userMenuAdvancedData.CompareName2[0] == 0 && activePanel == RightPanel)
                {
                    userMenuAdvancedData.CompareNamesReversed = TRUE;
                }

                CUMDataFromPanel data(activePanel);
                SetCurrentDirectoryW(activePanel->GetPathW());
                UserMenu(HWindow, LOWORD(wParam) - CM_USERMENU_MIN, GetNextFileFromPanel,
                         &data, &userMenuAdvancedData);
                SetCurrentDirectoryToSystem();
            }
            return 0;
        }

        if (LOWORD(wParam) >= CM_VIEWWITH_MIN && LOWORD(wParam) <= CM_VIEWWITH_MAX)
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->OnViewFileWith(LOWORD(wParam) - CM_VIEWWITH_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_EDITWITH_MIN && LOWORD(wParam) <= CM_EDITWITH_MAX)
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->OnEditFileWith(LOWORD(wParam) - CM_EDITWITH_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_DRIVEBAR_MIN && LOWORD(wParam) <= CM_DRIVEBAR_MAX)
        {
            DriveBar->Execute(LOWORD(wParam));
            return 0;
        }

        if (LOWORD(wParam) >= CM_DRIVEBAR2_MIN && LOWORD(wParam) <= CM_DRIVEBAR2_MAX)
        {
            DriveBar2->Execute(LOWORD(wParam));
            return 0;
        }

        if (LOWORD(wParam) >= CM_ACTIVEHOTPATH_MIN && LOWORD(wParam) < CM_ACTIVEHOTPATH_MIN + HOT_PATHS_COUNT)
        {
            activePanel->GotoHotPath(LOWORD(wParam) - CM_ACTIVEHOTPATH_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_LEFTHOTPATH_MIN && LOWORD(wParam) < CM_LEFTHOTPATH_MIN + HOT_PATHS_COUNT)
        {
            LeftPanel->GotoHotPath(LOWORD(wParam) - CM_LEFTHOTPATH_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_RIGHTHOTPATH_MIN && LOWORD(wParam) < CM_RIGHTHOTPATH_MIN + HOT_PATHS_COUNT)
        {
            RightPanel->GotoHotPath(LOWORD(wParam) - CM_RIGHTHOTPATH_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_LEFTHISTORYPATH_MIN && LOWORD(wParam) <= CM_LEFTHISTORYPATH_MAX)
        {
            CPathHistory* history = GetDirHistory(LeftPanel, FALSE);
            if (history != NULL)
                history->Execute(LOWORD(wParam) - CM_LEFTHISTORYPATH_MIN + 1, FALSE, LeftPanel, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_RIGHTHISTORYPATH_MIN && LOWORD(wParam) <= CM_RIGHTHISTORYPATH_MAX)
        {
            CPathHistory* history = GetDirHistory(RightPanel, FALSE);
            if (history != NULL)
                history->Execute(LOWORD(wParam) - CM_RIGHTHISTORYPATH_MIN + 1, FALSE, RightPanel, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_ACTIVEMODE_1 && LOWORD(wParam) <= CM_ACTIVEMODE_10)
        {
            int index = LOWORD(wParam) - CM_ACTIVEMODE_1;
            if (activePanel->IsViewTemplateValid(index))
                activePanel->SelectViewTemplate(index, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_LEFTMODE_1 && LOWORD(wParam) <= CM_LEFTMODE_10)
        {
            int index = LOWORD(wParam) - CM_LEFTMODE_1;
            if (LeftPanel->IsViewTemplateValid(index))
                LeftPanel->SelectViewTemplate(index, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_RIGHTMODE_1 && LOWORD(wParam) <= CM_RIGHTMODE_10)
        {
            int index = LOWORD(wParam) - CM_RIGHTMODE_1;
            if (RightPanel->IsViewTemplateValid(index))
                RightPanel->SelectViewTemplate(index, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_ACTIVEEXTRAMODE_MIN && LOWORD(wParam) <= CM_ACTIVEEXTRAMODE_MAX)
        {
            int index = VIEW_TEMPLATES_COUNT + LOWORD(wParam) - CM_ACTIVEEXTRAMODE_MIN;
            if (activePanel->IsViewTemplateValid(index))
                activePanel->SelectViewTemplate(index, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_LEFTEXTRAMODE_MIN && LOWORD(wParam) <= CM_LEFTEXTRAMODE_MAX)
        {
            int index = VIEW_TEMPLATES_COUNT + LOWORD(wParam) - CM_LEFTEXTRAMODE_MIN;
            if (LeftPanel->IsViewTemplateValid(index))
                LeftPanel->SelectViewTemplate(index, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_RIGHTEXTRAMODE_MIN && LOWORD(wParam) <= CM_RIGHTEXTRAMODE_MAX)
        {
            int index = VIEW_TEMPLATES_COUNT + LOWORD(wParam) - CM_RIGHTEXTRAMODE_MIN;
            if (RightPanel->IsViewTemplateValid(index))
                RightPanel->SelectViewTemplate(index, TRUE, FALSE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_LEFTSORTBY_MIN && LOWORD(wParam) <= CM_LEFTSORTBY_MAX)
        {
            CFilesWindow* targetPanel = IsDetachedTabActive() && DetachedTabOriginalSide == cpsLeft ? activePanel : LeftPanel;
            int customIndex = targetPanel->GetCustomSortColumnByMenuIndex(LOWORD(wParam) - CM_LEFTSORTBY_MIN);
            if (customIndex >= 0)
                targetPanel->ChangeCustomSortType(customIndex, TRUE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_RIGHTSORTBY_MIN && LOWORD(wParam) <= CM_RIGHTSORTBY_MAX)
        {
            CFilesWindow* targetPanel = IsDetachedTabActive() && DetachedTabOriginalSide == cpsRight ? activePanel : RightPanel;
            int customIndex = targetPanel->GetCustomSortColumnByMenuIndex(LOWORD(wParam) - CM_RIGHTSORTBY_MIN);
            if (customIndex >= 0)
                targetPanel->ChangeCustomSortType(customIndex, TRUE);
            return 0;
        }

        if (LOWORD(wParam) >= CM_ACTIVEHOTPATH_MIN && LOWORD(wParam) < CM_ACTIVEHOTPATH_MIN + HOT_PATHS_COUNT)
        {
            activePanel->GotoHotPath(LOWORD(wParam) - CM_ACTIVEHOTPATH_MIN);
            return 0;
        }

        if (LOWORD(wParam) >= CM_HELP_NEWSLETTER_MIN && LOWORD(wParam) <= CM_HELP_NEWSLETTER_MAX)
        {
            OpenSamandarinNewsletterItem(FindLoadedSamandarinUpdateNotifier(), HWindow,
                                         LOWORD(wParam) - CM_HELP_NEWSLETTER_MIN);
            return 0;
        }

        switch (LOWORD(wParam))
        {
        case CM_HELP_CONTEXT:
        {
            OnContextHelp();
            return 0;
        }

            /*
        case CM_HELP_KEYBOARD:
        {
          ShellExecute(HWindow, "open", "https://www.altap.cz/salam_en/features/keyboard.html", NULL, NULL, SW_SHOWNORMAL);
          return 0;
        }
*/
        case CM_FORUM:
        {
            ShellExecute(HWindow, "open", "https://forum.altap.cz/", NULL, NULL, SW_SHOWNORMAL);
            return 0;
        }

        case CM_HELP_CREDITS:
        {
            static char thirdPartyDir[SAL_MAX_PATH];
            if (GetModuleFileName(NULL, thirdPartyDir, SAL_MAX_PATH) != 0 &&
                CutDirectory(thirdPartyDir) &&
                SalPathAppend(thirdPartyDir, "doc", SAL_MAX_PATH))
            {
                static char thirdPartyPath[SAL_MAX_PATH];
                const char* slgName = Configuration.LoadedSLGName;

                if (slgName[0] != 0)
                {
                    lstrcpyn(thirdPartyPath, thirdPartyDir, SAL_MAX_PATH);
                    const char* dot = strrchr(slgName, '.');
                    int nameLen = dot ? (int)(dot - slgName) : (int)strlen(slgName);
                    char langFile[64];
                    memcpy(langFile, "third_party_", 12);
                    strncpy(langFile + 12, slgName, nameLen);
                    langFile[12 + nameLen] = 0;
                    strcat(langFile, ".md");
                    if (SalPathAppend(thirdPartyPath, langFile, SAL_MAX_PATH) &&
                        GetFileAttributes(thirdPartyPath) != INVALID_FILE_ATTRIBUTES)
                    {
                        HANDLE lock;
                        BOOL lockOwner;
                        ViewFileInt(HWindow, thirdPartyPath, FALSE, 0xFFFFFFFF, FALSE,
                                    lock, lockOwner, FALSE, -1, -1);
                        return 0;
                    }
                }

                lstrcpyn(thirdPartyPath, thirdPartyDir, SAL_MAX_PATH);
                if (SalPathAppend(thirdPartyPath, "third_party.md", SAL_MAX_PATH))
                {
                    HANDLE lock;
                    BOOL lockOwner;
                    ViewFileInt(HWindow, thirdPartyPath, FALSE, 0xFFFFFFFF, FALSE,
                                lock, lockOwner, FALSE, -1, -1);
                }
            }
            return 0;
        }

        case CM_HELP_CHECKUPDATES:
        case CM_HELP_PLUGINUPDATES:
        {
            int samandarinIndex;
            if (Plugins.FindDLL("samandarin\\samandarin.spl", samandarinIndex))
            {
                CPluginData* samandarin = Plugins.Get(samandarinIndex);
                if (samandarin != NULL && samandarin->GetLoaded())
                {
                    int pluginCmd = (LOWORD(wParam) == CM_HELP_CHECKUPDATES) ? 1 : 2;
                    BOOL unselect;
                    samandarin->ExecuteMenuItem2(GetActivePanel(), HWindow, -1, pluginCmd, unselect);
                }
            }
            return 0;
        }

        case CM_HELP_CONTENTS:
        case CM_HELP_SEARCH:
        case CM_HELP_INDEX:
        case CM_HELP_KEYBOARD:
        {
            CHtmlHelpCommand command;
            DWORD_PTR dwData = 0;
            switch (LOWORD(wParam))
            {
            case CM_HELP_CONTENTS:
            {
                OpenHtmlHelp(NULL, HWindow, HHCDisplayTOC, 0, TRUE); // we don't want two message boxes in a row
                command = HHCDisplayContext;
                dwData = IDH_INTRODUCTION;
                break;
            }

            case CM_HELP_INDEX:
            {
                command = HHCDisplayIndex;
                break;
            }

            case CM_HELP_SEARCH:
            {
                command = HHCDisplaySearch;
                break;
            }

            case CM_HELP_KEYBOARD:
            {
                command = HHCDisplayContext;
                dwData = CM_HELP_KEYBOARD;
                break;
            }
            }

            OpenHtmlHelp(NULL, HWindow, command, dwData, FALSE);

            return 0;
        }

        case CM_HELP_ABOUT:
        {
            CAboutDialog dlg(GetDetachedAwareDialogParent(HWindow));
            dlg.Execute();
            return 0;
        }

            /*
        case CM_HELP_TIP:
        {
          BOOL openQuiet = lParam == 0xffffffff;
          if (TipOfTheDayDialog != NULL)
          {
            TipOfTheDayDialog->IncrementTipIndex();
            TipOfTheDayDialog->InvalidateTipWindow();
            SetForegroundWindow(TipOfTheDayDialog->HWindow);
          }
          else
          {
            TipOfTheDayDialog = new CTipOfTheDayDialog(openQuiet);
            if (TipOfTheDayDialog != NULL)
            {
              if (TipOfTheDayDialog->IsGood())
              {
                TipOfTheDayDialog->Create();
              }
              else
              {
                delete TipOfTheDayDialog;
                TipOfTheDayDialog = NULL;
                // the file probably does not exist - next time we won't even try at startup
                if (openQuiet)
                  Configuration.ShowTipOfTheDay = FALSE;
              }
            }
          }
          return 0;
        }
*/
        case CM_ALWAYSONTOP:
        {
            if (!Configuration.AlwaysOnTop && Configuration.CnfrmAlwaysOnTop)
            {
                BOOL dontShow = !Configuration.CnfrmAlwaysOnTop;

                MSGBOXEX_PARAMS params;
                memset(&params, 0, sizeof(params));
                params.HParent = HWindow;
                params.Flags = MSGBOXEX_OKCANCEL | MSGBOXEX_ICONINFORMATION | MSGBOXEX_SILENT | MSGBOXEX_HINT;
                params.Caption = LoadStr(IDS_INFOTITLE);
                params.Text = LoadStr(IDS_WANTALWAYSONTOP);
                params.CheckBoxText = LoadStr(IDS_DONTSHOWAGAINAT);
                params.CheckBoxValue = &dontShow;
                int ret = SalMessageBoxEx(&params);
                Configuration.CnfrmAlwaysOnTop = !dontShow;
                if (ret == IDCANCEL)
                    return 0;
            }

            Configuration.AlwaysOnTop = !Configuration.AlwaysOnTop;
            HMENU h = GetSystemMenu(HWindow, FALSE);
            if (h != NULL)
            {
                CheckMenuItem(h, CM_ALWAYSONTOP, MF_BYCOMMAND | (Configuration.AlwaysOnTop ? MF_CHECKED : MF_UNCHECKED));
            }

            SetWindowPos(HWindow,
                         Configuration.AlwaysOnTop ? HWND_TOPMOST : HWND_NOTOPMOST,
                         0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

            return 0;
        }

        case CM_MINIMIZE:
            MinimizeApp(MainWindow->HWindow);
            return 0;

        case CM_TASKLIST:
        {
            CTaskListDialog(HWindow).Execute();
            return 0;
        }

        case CM_CLIPCOPYFULLNAME:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CopyFocusedNameToClipboard(cfnmFull);
            return 0;
        }

        case CM_CLIPCOPYNAME:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CopyFocusedNameToClipboard(cfnmShort);
            return 0;
        }

        case CM_CLIPCOPYFULLPATH:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CopyCurrentPathToClipboard();
            return 0;
        }

        case CM_CLIPCOPYUNCNAME:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CopyFocusedNameToClipboard(cfnmUNC);
            return 0;
        }

        case CM_OPEN_IN_OTHER_PANEL:
        case CM_OPEN_IN_OTHER_PANEL_ACT:
        {
            activePanel->OpenFocusedInOtherPanel(LOWORD(wParam) == CM_OPEN_IN_OTHER_PANEL_ACT);
            return 0;
        }

        case CM_PLUGINS:
        {
            BeginStopRefresh(); // snooper takes a break

            CPluginsDlg dlg(GetDetachedAwareDialogParent(HWindow));
            dlg.Execute();
            if (dlg.GetRefreshPanels())
            {
                UpdateWindow(HWindow);

                if ((LeftPanel->Is(ptDisk) || LeftPanel->Is(ptZIPArchive)) &&
                    IsUNCPath(LeftPanel->GetPath()) &&
                    LeftPanel->DirectoryLine != NULL)
                {
                    LeftPanel->DirectoryLine->BuildHotTrackItems();
                }
                if ((RightPanel->Is(ptDisk) || RightPanel->Is(ptZIPArchive)) &&
                    IsUNCPath(RightPanel->GetPath()) &&
                    RightPanel->DirectoryLine != NULL)
                {
                    RightPanel->DirectoryLine->BuildHotTrackItems();
                }

                HANDLES(EnterCriticalSection(&TimeCounterSection));
                int t1 = MyTimeCounter++;
                int t2 = MyTimeCounter++;
                HANDLES(LeaveCriticalSection(&TimeCounterSection));
                SendMessage(LeftPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
                SendMessage(RightPanel->HWindow, WM_USER_REFRESH_DIR, 0, t2);
            }
            if (dlg.GetRefreshPanels() || // also refresh drive bars because of the Nethood plugin (Network Neighborhood icon appears/disappears)
                dlg.GetDrivesBarChange()) // change in visibility of the FS item in the Drive bars
            {
                PostMessage(HWindow, WM_USER_DRIVES_CHANGE, 0, 0);
            }

            const char* focusPlugin = dlg.GetFocusPlugin();
            if (focusPlugin[0] != 0)
            {
                char newPath[MAX_PATH];
                lstrcpyn(newPath, focusPlugin, MAX_PATH);
                const char* newName;
                char* p = strrchr(newPath, '\\');
                if (p != NULL)
                {
                    p++;
                    *p = 0;
                    newName = focusPlugin + int(p - newPath);
                }
                else
                    newName = "";
                SendMessage(GetActivePanel()->HWindow, WM_USER_FOCUSFILE, (WPARAM)newName, (LPARAM)newPath);
            }

            EndStopRefresh(); // snooper starts again now
            return 0;
        }

        case CM_SAVECONFIG:
        {
            // if an exported configuration already exists, show a warning
            if (ConfigurationStorage.GetStorageType() == cstRegFile && FileExists(ConfigurationName))
            {
                char buff[3000];
                _snprintf_s(buff, _TRUNCATE, LoadStr(IDS_SAVECFG_EXPFILEEXISTS), ConfigurationName);
                int ret = SalMessageBox(HWindow, buff, LoadStr(IDS_INFOTITLE),
                                        MB_ICONINFORMATION | MB_OKCANCEL);
                if (ret == IDCANCEL)
                {
                    // navigate the user to the correct directory and focus the configuration file to make it easier
                    static char path[SAL_MAX_PATH];
                    char* s = strrchr(ConfigurationName, '\\');
                    if (s != NULL)
                    {
                        memcpy(path, ConfigurationName, s - ConfigurationName);
                        path[s - ConfigurationName] = 0;
                        SendMessage(activePanel->HWindow, WM_USER_FOCUSFILE, (WPARAM)(s + 1), (LPARAM)path);
                    }
                    return 0;
                }
            }
            SaveConfig();
            return 0;
        }

        case CM_EXPORTCONFIG:
        {
            int ret = SalMessageBox(HWindow, LoadStr(IDS_PREDCONFIGEXPORT),
                                    LoadStr(IDS_QUESTION), MB_YESNOCANCEL | MB_ICONQUESTION);
            if (ret == IDCANCEL)
                return 0;

            if (ret == IDYES)
            {
                SaveConfig();
            }

            char file[MAX_PATH];
            char defDir[MAX_PATH];
            strcpy(file, "config_.reg");

            BOOL clearKeyBeforeImport = TRUE;

            MSGBOXEX_PARAMS params;
            memset(&params, 0, sizeof(params));
            params.HParent = HWindow;
            params.Flags = MSGBOXEX_OK | MSGBOXEX_ICONINFORMATION | MSGBOXEX_SILENT;
            params.Caption = LoadStr(IDS_INFOTITLE);
            params.Text = LoadStr(WindowsVistaAndLater ? IDS_CONFIGEXPVISTA : IDS_CONFIGEXPUPTOXP);
            params.CheckBoxText = LoadStr(IDS_CONFIGEXPCLEARKEY);
            params.CheckBoxValue = &clearKeyBeforeImport;
            SalMessageBoxEx(&params);

            if (WindowsVistaAndLater)
            {
                if (!CreateOurPathInRoamingAPPDATA(defDir))
                {
                    TRACE_E("CM_EXPORTCONFIG: unexpected situation: unable to get our directory under CSIDL_APPDATA");
                    return 0;
                }
            }
            else
            {
                GetModuleFileName(HInstance, defDir, MAX_PATH);
                *strrchr(defDir, '\\') = 0;
            }
            OPENFILENAME ofn;
            memset(&ofn, 0, sizeof(OPENFILENAME));
            ofn.lStructSize = sizeof(OPENFILENAME);
            ofn.hwndOwner = HWindow;
            char* s = LoadStr(IDS_REGFILTER);
            ofn.lpstrFilter = s;
            while (*s != 0) // create a double-null-terminated list
            {
                if (*s == '|')
                    *s = 0;
                s++;
            }
            ofn.nFilterIndex = 1;
            ofn.lpstrFile = file;
            ofn.nMaxFile = MAX_PATH;
            ofn.lpstrInitialDir = defDir;

            ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY;
            ofn.lpstrDefExt = "reg";

            if (SafeGetSaveFileName(&ofn))
            {
                if (SalGetFullName(file))
                {
                    // perform the export
                    if (ExportConfiguration(HWindow, file, clearKeyBeforeImport))
                    {
                        SalMessageBox(HWindow, LoadStr(IDS_CONFIGEXPORTED), LoadStr(IDS_INFOTITLE),
                                      MB_OK | MB_ICONINFORMATION);
                    }
                    else
                        DeleteFile(file);
                }
            }
            return 0;
        }

        case CM_IMPORTCONFIG:
        {
            if (ProfileCatalog.IsActiveProfileSelected() && !ProfileCatalog.IsActiveProfileLegacy())
            {
                SalMessageBox(HWindow, LoadStr(IDS_PROFILE_LEGACY_IMPORT_ONLY), LoadStr(IDS_INFOTITLE),
                              MB_OK | MB_ICONINFORMATION);
                return 0;
            }

            // Open Manage Configurations dialog
            CManageConfigsDialog dlg(HWindow);
            dlg.DeleteConfigurations = NULL; // no deletion from running app
            dlg.IndexOfConfigToLoad = -1;
            dlg.StorageType = (int)Configuration.StorageType;
            dlg.CanSaveBootstrap = ConfigurationStorage.CanSaveStorageTypeBootstrap();
            dlg.ManageMode = TRUE;
            dlg.ProfileSelectionEnabled = ProfileCatalog.GetProfileCount() > 0;
            dlg.SelectedProfileId = ProfileCatalog.GetActiveProfileId();

            // Scan for existing configurations
            extern const char* SalamanderConfigurationRoots[];
            extern const char* SalamanderConfigurationVersions[];
            extern BOOL ExportConfiguration(HWND hParent, const char* fileName, BOOL clearKeyBeforeImport);

            LoadSaveToRegistryMutex.Enter();

            int configCount = 0;

            // Add "Empty Configuration" as first item
            if (configCount < MCD_MAX_CONFIGS)
            {
                CFoundConfig& cfg = dlg.Configs[configCount];
                memset(&cfg, 0, sizeof(cfg));
                cfg.Exists = TRUE;
                cfg.IsCurrentVersion = FALSE;
                cfg.IsPortable = FALSE;
                cfg.RootIndex = -1;
                strncpy_s(cfg.DisplayName, LoadStr(IDS_MCD_CLEANCONFIG), _TRUNCATE);
                strncpy_s(cfg.Version, SalamanderConfigurationVersions[0], _TRUNCATE);
                MCDNormalizeConfigurationVersion(cfg.Version);
                strncpy_s(cfg.StorageTypeStr, "-", _TRUNCATE);
                strncpy_s(cfg.Language, "-", _TRUNCATE);
                strncpy_s(cfg.Location, "-", _TRUNCATE);
                configCount++;
            }

            // Scan registry configurations
            for (int rootIndex = 0; rootIndex < SALCFG_ROOTS_COUNT && configCount < MCD_MAX_CONFIGS; rootIndex++)
            {
                const char* root = SalamanderConfigurationRoots[rootIndex];
                HKEY hRootKey;
                if (RegOpenKeyEx(HKEY_CURRENT_USER, root, 0, KEY_READ, &hRootKey) == ERROR_SUCCESS)
                {
                    HKEY hCfgKey;
                    if (RegOpenKeyEx(hRootKey, SALAMANDER_CONFIG_REG, 0, KEY_READ, &hCfgKey) == ERROR_SUCCESS)
                    {
                        char customName[256];
                        customName[0] = 0;
                        DWORD customNameSize = sizeof(customName);
                        DWORD customNameType = 0;
                        RegQueryValueEx(hCfgKey, "ConfigDisplayName", NULL, &customNameType, (LPBYTE)customName, &customNameSize);
                        customName[SizeOf(customName) - 1] = 0;
                        RegCloseKey(hCfgKey);

                        CFoundConfig& cfg = dlg.Configs[configCount];
                        cfg.Exists = TRUE;
                        cfg.IsCurrentVersion = (rootIndex == 0);
                        cfg.IsPortable = FALSE;
                        cfg.RootIndex = rootIndex;

                        if (customName[0] != 0)
                            strncpy_s(cfg.DisplayName, customName, _TRUNCATE);
                        else
                            FormatConfigDisplayName(root, SalamanderConfigurationVersions[rootIndex], cfg.DisplayName, _countof(cfg.DisplayName));
                        cfg.IsGeneratedName = MCDIsGeneratedConfigDisplayName(root, SalamanderConfigurationVersions[rootIndex], cfg.DisplayName);
                        strncpy_s(cfg.Version, SalamanderConfigurationVersions[rootIndex], _TRUNCATE);
                        MCDNormalizeConfigurationVersion(cfg.Version);
                        strncpy_s(cfg.StorageTypeStr, LoadStr(IDS_MCD_STORAGE_REGISTRY), _TRUNCATE);

                        // Read language
                        cfg.Language[0] = 0;
                        {
                            HKEY hLangKey;
                            if (RegOpenKeyEx(hRootKey, "Configuration", 0, KEY_READ, &hLangKey) == ERROR_SUCCESS)
                            {
                                DWORD langBufSize = sizeof(cfg.Language);
                                DWORD langType = 0;
                                LONG res = RegQueryValueEx(hLangKey, "Language", NULL, &langType, (LPBYTE)cfg.Language, &langBufSize);
                                RegCloseKey(hLangKey);
                                if (res == ERROR_SUCCESS && langBufSize > 0)
                                {
                                    cfg.Language[langBufSize] = 0;
                                    // Odstranit priponu ".slg" (napr. "english.slg" -> "english")
                                    char* dot = strrchr(cfg.Language, '.');
                                    if (dot != NULL && _stricmp(dot, ".slg") == 0)
                                        *dot = 0;
                                }
                                else
                                {
                                    TRACE_I("ReadLang FAILED: root=" << root << " res=" << res << " langType=" << langType << " langBufSize=" << langBufSize);
                                    cfg.Language[0] = 0;
                                }
                            }
                            else
                            {
                                TRACE_I("ReadLang: RegOpenKeyEx Configuration FAILED for root=" << root);
                            }
                        }

                        _snprintf_s(cfg.Location, _TRUNCATE, "reg:\\HKEY_CURRENT_USER\\%s", root);

                        // Last update time
                        RegQueryInfoKey(hRootKey, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &cfg.LastUpdate);

                        configCount++;
                    }
                    RegCloseKey(hRootKey);
                }
            }


            // Scan default portable config.reg next to salamand.exe even when it is not in known paths yet.
            static char portableConfigPath[SAL_MAX_PATH];
            portableConfigPath[0] = 0;
            ConfigurationStorage.GetPortableConfigFilePath(portableConfigPath, SizeOf(portableConfigPath));
            if (portableConfigPath[0] != 0 && GetFileAttributes(portableConfigPath) != INVALID_FILE_ATTRIBUTES &&
                configCount < MCD_MAX_CONFIGS)
            {
                CFoundConfig& cfg = dlg.Configs[configCount];
                MCDReadFileConfigurationInfo(portableConfigPath, cfg, FALSE);
                configCount++;
            }

            // Scan known file storage paths
            static char knownPaths[20][SAL_MAX_PATH];
            int knownCount = 0;
            ConfigurationStorage.LoadKnownFileStoragePaths(knownPaths, &knownCount, 20);
            for (int k = 0; k < knownCount && configCount < MCD_MAX_CONFIGS; k++)
            {
                if (portableConfigPath[0] != 0 && _stricmp(knownPaths[k], portableConfigPath) == 0)
                    continue;
                if (GetFileAttributes(knownPaths[k]) != INVALID_FILE_ATTRIBUTES)
                {
                    CFoundConfig& cfg = dlg.Configs[configCount];
                    MCDReadFileConfigurationInfo(knownPaths[k], cfg, FALSE);
                    configCount++;
                }
            }

            LoadSaveToRegistryMutex.Leave();

            dlg.ConfigsCount = configCount;

            if (dlg.Execute() == IDOK)
            {
                const CNamedProfile* selectedProfile = NULL;
                if (dlg.ProfileSelectionEnabled &&
                    (!ProfileCatalog.FindProfileById(dlg.SelectedProfileId, selectedProfile) || selectedProfile == NULL))
                {
                    SalMessageBox(HWindow, LoadStr(IDS_PROFILE_UNKNOWN), LoadStr(IDS_ERRORTITLE),
                                  MB_OK | MB_ICONEXCLAMATION);
                    return 0;
                }
                const BOOL selectedNamedProfileTarget = dlg.ProfileSelectionEnabled && !selectedProfile->IsLegacy;
                HANDLE targetProfileLock = NULL;
                if (selectedNamedProfileTarget)
                {
                    DWORD lockError = ERROR_SUCCESS;
                    if (!ProfileCatalog.AcquireProfileLock(dlg.SelectedProfileId, targetProfileLock, lockError))
                    {
                        SalMessageBox(HWindow, LoadStr(IDS_PROFILE_LOCKED), LoadStr(IDS_ERRORTITLE),
                                      MB_OK | MB_ICONEXCLAMATION);
                        return 0;
                    }
                }
                if (!selectedNamedProfileTarget)
                    Configuration.StorageType = (CConfigurationStorageType)dlg.StorageType;

                const char* ignoredLoadConfiguration = NULL;
                if (!MCDApplyConfigurationSelection(HWindow, dlg, TRUE, ignoredLoadConfiguration))
                {
                    if (targetProfileLock != NULL)
                        CloseHandle(targetProfileLock);
                    return 0;
                }

                // Uložit configstorage.ini a file storage path
                BOOL bootstrapSaved = TRUE;
                if (!selectedNamedProfileTarget)
                    bootstrapSaved = ConfigurationStorage.SaveStorageTypeBootstrap((CConfigurationStorageType)Configuration.StorageType,
                                                                                   dlg.StorageType == cstRegFile ? dlg.RegFilePath : NULL);
                if (!bootstrapSaved && (dlg.CanSaveBootstrap || dlg.StorageType == cstRegFile))
                {
                    if (targetProfileLock != NULL)
                        CloseHandle(targetProfileLock);
                    SalMessageBox(HWindow, LoadStr(IDS_CFGSTORAGE_FILEWRITEERR), LoadStr(IDS_ERRORTITLE),
                                  MB_OK | MB_ICONEXCLAMATION);
                    return 0;
                }
                if (!selectedNamedProfileTarget && dlg.StorageType == cstRegFile && dlg.RegFilePath[0] != 0)
                {
                    ConfigurationStorage.AddKnownFileStoragePath(dlg.RegFilePath);
                }

                if (dlg.SelectedSourceIndex >= 0 && dlg.SelectedSourceIndex < dlg.ConfigsCount &&
                    dlg.Configs[dlg.SelectedSourceIndex].Exists &&
                    dlg.Configs[dlg.SelectedSourceIndex].RootIndex == -1 &&
                    !dlg.Configs[dlg.SelectedSourceIndex].IsPortable &&
                    DarkModeShouldUseDarkColors())
                {
                    DWORD scheme = 5; // Windows Dark Mode (experimental)
                    Configuration.UseWindowsDarkMode = (scheme == 5);
                    WindowsDarkModeBuildPalette(UserColors, ViewerColors);
                    CurrentColors = UserColors;
                }

                // For a shared legacy target, prevent shutdown from replacing the imported configuration with
                // the old in-memory copy. A named-profile target is separate, so the current profile can save.
                if (!selectedNamedProfileTarget)
                    Configuration.AutoSave = FALSE;

                // Spustit novou instanci Salamandera
                char exePath[MAX_PATH];
                GetModuleFileName(NULL, exePath, MAX_PATH);

                SHELLEXECUTEINFO se;
                memset(&se, 0, sizeof(SHELLEXECUTEINFO));
                se.cbSize = sizeof(SHELLEXECUTEINFO);
                se.nShow = SW_SHOWNORMAL;
                se.hwnd = HWindow;
                se.lpFile = exePath;

                // Ziskat init directory (adresar kde je salamand.exe)
                char initDir[MAX_PATH];
                strncpy_s(initDir, exePath, _TRUNCATE);
                char* slash = strrchr(initDir, '\\');
                if (slash != NULL)
                    *slash = 0;
                se.lpDirectory = initDir;

                char profileArguments[64];
                profileArguments[0] = 0;
                BOOL restartArgumentsValid = TRUE;
                if (selectedNamedProfileTarget)
                {
                    wchar_t profileId[40];
                    char profileIdA[40];
                    if (StringFromGUID2(dlg.SelectedProfileId, profileId, (int)SizeOf(profileId)) == 0 ||
                        WideCharToMultiByte(CP_ACP, 0, profileId, -1, profileIdA, SizeOf(profileIdA), NULL, NULL) == 0)
                        restartArgumentsValid = FALSE;
                    else
                    {
                        _snprintf_s(profileArguments, _TRUNCATE, "-profile-id %s", profileIdA);
                        se.lpParameters = profileArguments;
                    }
                }

                if (targetProfileLock != NULL)
                {
                    CloseHandle(targetProfileLock);
                    targetProfileLock = NULL;
                }
                BOOL started = restartArgumentsValid && ShellExecuteEx(&se);

                // Zavrit aplikaci bez ulozeni konfigurace
                if (started)
                {
                    PostMessage(HWindow, WM_USER_CLOSE_MAINWND, 0, 0);
                }
                else
                {
                    SalMessageBox(HWindow, LoadStr(IDS_MCD_RESTARTMSG),
                                  LoadStr(IDS_INFOTITLE), MB_OK | MB_ICONINFORMATION);
                }
            }
            return 0;
        }

        case CM_MANAGEPROFILES:
        {
            CProfilesDialog dlg(HWindow, FALSE);
            if (dlg.Execute() == IDOK && !IsEqualGUID(dlg.SelectedProfileId, ProfileCatalog.GetActiveProfileId()))
            {
                wchar_t profileId[40];
                if (StringFromGUID2(dlg.SelectedProfileId, profileId, (int)SizeOf(profileId)) != 0)
                {
                    std::vector<wchar_t> executable(512);
                    DWORD length = 0;
                    for (;;)
                    {
                        length = GetModuleFileNameW(NULL, &executable[0], (DWORD)executable.size());
                        if (length == 0 || length < executable.size() - 1)
                            break;
                        if (executable.size() >= 32768)
                        {
                            length = 0;
                            break;
                        }
                        executable.resize(executable.size() * 2);
                    }
                    if (length != 0)
                    {
                        std::wstring parameters = L"-profile-id ";
                        parameters += profileId;
                        SHELLEXECUTEINFOW execute;
                        ZeroMemory(&execute, sizeof(execute));
                        execute.cbSize = sizeof(execute);
                        execute.fMask = SEE_MASK_FLAG_NO_UI;
                        execute.hwnd = HWindow;
                        execute.lpFile = &executable[0];
                        execute.lpParameters = parameters.c_str();
                        execute.nShow = SW_SHOWNORMAL;
                        if (!ShellExecuteExW(&execute))
                            SalMessageBox(HWindow, LoadStr(IDS_PROFILE_LOCKED), LoadStr(IDS_ERRORTITLE),
                                          MB_OK | MB_ICONEXCLAMATION);
                    }
                }
            }
            return 0;
        }

        case CM_SHARES:
        {
            CSharesDialog dlg(HWindow);
            if (dlg.Execute() == IDOK)
            {
                // user chose Focus
                const char* path = dlg.GetFocusedPath();
                if (path != NULL)
                {
                    char newPath[MAX_PATH];
                    lstrcpyn(newPath, path, MAX_PATH);
                    const char* newName;
                    char* p = strrchr(newPath, '\\');
                    if (p != NULL)
                    {
                        p++;
                        *p = 0;
                        newName = path + int(p - newPath);
                    }
                    else
                        newName = "";
                    SendMessage(GetActivePanel()->HWindow, WM_USER_FOCUSFILE, (WPARAM)newName, (LPARAM)newPath);
                }
            }
            break;
        }

        case CM_SKILLLEVEL:
        {
            CSkillLevelDialog dlg(HWindow, &Configuration.SkillLevel);
            if (dlg.Execute() == IDOK)
                MainMenu.SetSkillLevel(CfgSkillLevelToMenu(Configuration.SkillLevel));
            break;
        }

        case CM_CONFIGURATION:
        {
            PostMessage(HWindow, WM_USER_CONFIGURATION, 0, 0); // standard configuration
            break;
        }

        case CM_AUTOCONFIG:
        {
            PostMessage(HWindow, WM_USER_AUTOCONFIG, 0, 0);
            break;
        }

        case CM_LCUSTOMIZEVIEW:
        {
            PostMessage(HWindow, WM_USER_CONFIGURATION, 4, LeftPanel->GetViewTemplateIndex());
            return 0;
        }

        case CM_RCUSTOMIZEVIEW:
        {
            PostMessage(HWindow, WM_USER_CONFIGURATION, 4, RightPanel->GetViewTemplateIndex());
            return 0;
        }

        case CM_LEFTNAME:
        {
            LeftPanel->ChangeSortType(stName, TRUE);
            return 0;
        }

        case CM_LEFTEXT:
        {
            LeftPanel->ChangeSortType(stExtension, TRUE);
            return 0;
        }

        case CM_LEFTTIME:
        {
            LeftPanel->ChangeSortType(stTime, TRUE);
            return 0;
        }

        case CM_LEFTSIZE:
        {
            LeftPanel->ChangeSortType(stSize, TRUE);
            return 0;
        }

        case CM_LEFTATTR:
        {
            LeftPanel->ChangeSortType(stAttr, TRUE);
            return 0;
        }
            // change sorting in the right panel
        case CM_RIGHTNAME:
        {
            RightPanel->ChangeSortType(stName, TRUE);
            return 0;
        }

        case CM_RIGHTEXT:
        {
            RightPanel->ChangeSortType(stExtension, TRUE);
            return 0;
        }

        case CM_RIGHTTIME:
        {
            RightPanel->ChangeSortType(stTime, TRUE);
            return 0;
        }

        case CM_RIGHTSIZE:
        {
            RightPanel->ChangeSortType(stSize, TRUE);
            return 0;
        }

        case CM_RIGHTATTR:
        {
            RightPanel->ChangeSortType(stAttr, TRUE);
            return 0;
        }
            // change sorting in the current panel
        case CM_ACTIVENAME:
            activePanel->ChangeSortType(stName, TRUE);
            return 0;
        case CM_ACTIVEEXT:
            activePanel->ChangeSortType(stExtension, TRUE);
            return 0;
        case CM_ACTIVETIME:
            activePanel->ChangeSortType(stTime, TRUE);
            return 0;
        case CM_ACTIVESIZE:
            activePanel->ChangeSortType(stSize, TRUE);
            return 0;
        case CM_ACTIVEATTR:
            activePanel->ChangeSortType(stAttr, TRUE);
            return 0;

        case CM_SORTOPTIONS:
        {
            PostMessage(HWindow, WM_USER_CONFIGURATION, 5, 0);
            return 0;
        }

        // toggle Smart Mode (Ctrl+N)
        case CM_ACTIVE_SMARTMODE:
            ToggleSmartColumnMode(activePanel);
            return 0;
        case CM_LEFT_SMARTMODE:
            ToggleSmartColumnMode(LeftPanel);
            return 0;
        case CM_RIGHT_SMARTMODE:
            ToggleSmartColumnMode(RightPanel);
            return 0;

            // change the current drive in the left panel
        case CM_LCHANGEDRIVE:
        {
            if (DetachedTabPanel != NULL && activePanel == DetachedTabPanel &&
                DetachedTabOriginalSide == cpsLeft)
            {
                if (DetachedTabPanel->DirectoryLine != NULL)
                    DetachedTabPanel->DirectoryLine->SetDrivePressed(TRUE);
                DetachedTabPanel->ChangeDrive();
                if (DetachedTabPanel->DirectoryLine != NULL)
                    DetachedTabPanel->DirectoryLine->SetDrivePressed(FALSE);
                return 0;
            }
            if (activePanel != LeftPanel)
            {
                ChangePanel();
                if (GetActivePanel() != LeftPanel)
                    return 0;          // the panel cannot be activated
                UpdateWindow(HWindow); // render the focus before the menu appears
            }
            if (LeftPanel->DirectoryLine != NULL)
                LeftPanel->DirectoryLine->SetDrivePressed(TRUE);
            LeftPanel->ChangeDrive();
            if (LeftPanel->DirectoryLine != NULL)
                LeftPanel->DirectoryLine->SetDrivePressed(FALSE);
            return 0;
        }
            // change of the current drive in the right panel
        case CM_RCHANGEDRIVE:
        {
            if (DetachedTabPanel != NULL && activePanel == DetachedTabPanel &&
                DetachedTabOriginalSide == cpsRight)
            {
                if (DetachedTabPanel->DirectoryLine != NULL)
                    DetachedTabPanel->DirectoryLine->SetDrivePressed(TRUE);
                DetachedTabPanel->ChangeDrive();
                if (DetachedTabPanel->DirectoryLine != NULL)
                    DetachedTabPanel->DirectoryLine->SetDrivePressed(FALSE);
                return 0;
            }
            if (activePanel != RightPanel)
            {
                ChangePanel();
                if (GetActivePanel() != RightPanel)
                    return 0;          // the panel cannot be activated
                UpdateWindow(HWindow); // render the focus before the menu appears
            }
            if (RightPanel->DirectoryLine != NULL)
                RightPanel->DirectoryLine->SetDrivePressed(TRUE);
            RightPanel->ChangeDrive();
            if (RightPanel->DirectoryLine != NULL)
                RightPanel->DirectoryLine->SetDrivePressed(FALSE);
            return 0;
        }
            // change the file filter
        case CM_LCHANGEFILTER:
        {
            LeftPanel->ChangeFilter();
            return 0;
        }

        case CM_RCHANGEFILTER:
        {
            RightPanel->ChangeFilter();
            return 0;
        }

        case CM_BRANCHVIEW:
        case CM_LEFT_BRANCHVIEW:
        case CM_RIGHT_BRANCHVIEW:
        {
            CFilesWindow* panel = LOWORD(wParam) == CM_LEFT_BRANCHVIEW ? LeftPanel :
                                  LOWORD(wParam) == CM_RIGHT_BRANCHVIEW ? RightPanel : activePanel;
            if (panel != NULL && panel->Is(ptDisk))
                panel->ToggleBranchView();
            return 0;
        }

        case CM_BRANCH_STOP:
            if (activePanel != NULL)
                activePanel->StopBranchViewScan();
            return 0;

        case CM_BRANCH_OPENPARENT:
            if (activePanel != NULL)
                activePanel->OpenBranchItemDirectory();
            return 0;

        case CM_CHANGEFILTER:
            activePanel->ChangeFilter();
            return 0;

        case CM_ACTIVEPARENTDIR:
        {
            activePanel->CtrlPageUpOrBackspace();
            return 0;
        }

        case CM_LPARENTDIR:
        {
            LeftPanel->CtrlPageUpOrBackspace();
            return 0;
        }

        case CM_RPARENTDIR:
        {
            RightPanel->CtrlPageUpOrBackspace();
            return 0;
        }

        case CM_ACTIVEROOTDIR:
        {
            activePanel->GotoRoot();
            return 0;
        }

        case CM_LROOTDIR:
        {
            LeftPanel->GotoRoot();
            return 0;
        }

        case CM_RROOTDIR:
        {
            RightPanel->GotoRoot();
            return 0;
        }
            // enabling/diabling the left panel status line
        case CM_LEFTSTATUS:
        {
            LeftPanel->ToggleStatusLine();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            return 0;
        }
            // enabling/disabling the right panel status line
        case CM_RIGHTSTATUS:
        {
            RightPanel->ToggleStatusLine();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            return 0;
        }
            // enabling/disabling the left panel directory line
        case CM_LEFTDIRLINE:
        {
            LeftPanel->ToggleDirectoryLine();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            return 0;
        }
            // enabling/disabling the right panel directory line
        case CM_RIGHTDIRLINE:
        {
            RightPanel->ToggleDirectoryLine();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            return 0;
        }

        case CM_LEFTHEADER:
        {
            LeftPanel->ToggleHeaderLine();
            LeftPanel->HeaderLineVisible = !LeftPanel->HeaderLineVisible;
            return 0;
        }

        case CM_RIGHTHEADER:
        {
            RightPanel->ToggleHeaderLine();
            RightPanel->HeaderLineVisible = !RightPanel->HeaderLineVisible;
            return 0;
        }

        case CM_LEFTREFRESH: // refresh the left panel
        {
            RequestPanelRefresh(LeftPanel, true, false, true); // maybe the user refreshed to update the drives list?
            return 0;
        }

        case CM_RIGHTREFRESH: // refresh the right panel
        {
            RequestPanelRefresh(RightPanel, true, false, true); // maybe the user refreshed to update the drives list?
            return 0;
        }

        case CM_NEWTAB:
        {
            CommandNewTab(activePanel->GetPanelSide());
            return 0;
        }

        case CM_CLOSETAB:
        {
            CommandCloseTab(activePanel->GetPanelSide());
            return 0;
        }

        case CM_NEXTTAB:
        {
            CommandNextTab(activePanel->GetPanelSide());
            return 0;
        }

    case CM_PREVTAB:
    {
        CommandPrevTab(activePanel->GetPanelSide());
        return 0;
    }

    case CM_DUPLICATETAB:
    {
        CommandDuplicateTab(activePanel->GetPanelSide());
        return 0;
    }

    case CM_REOPENTAB:
    {
        CommandReopenClosedTab(activePanel->GetPanelSide());
        return 0;
    }

    case CM_LOCKTAB:
    {
        CommandLockTab(activePanel);
        return 0;
    }

    case CM_UNLOCKTAB:
    {
        CommandUnlockTab(activePanel);
        return 0;
    }

        case CM_LEFT_NEWTAB:
        {
            CommandNewTab(cpsLeft);
            return 0;
        }

        case CM_LEFT_CLOSETAB:
        {
            CommandCloseTab(cpsLeft);
            return 0;
        }

        case CM_LEFT_REOPENTAB:
        {
            CommandReopenClosedTab(cpsLeft);
            return 0;
        }

        case CM_LEFT_LOCKTAB:
        {
            CommandLockTab(LeftPanel);
            return 0;
        }

        case CM_LEFT_UNLOCKTAB:
        {
            CommandUnlockTab(LeftPanel);
            return 0;
        }

        case CM_LEFT_CLOSEALLEXCEPTTHISANDDEFAULT:
        {
            CommandCloseAllTabsExceptThisAndDefault(cpsLeft);
            return 0;
        }

        case CM_LEFT_CLOSEALLBUTDEFAULT:
        {
            CommandCloseAllTabsExceptDefault(cpsLeft);
            return 0;
        }

        case CM_LEFT_NEXTTAB:
        {
            CommandNextTab(cpsLeft);
            return 0;
        }

    case CM_LEFT_PREVTAB:
    {
        CommandPrevTab(cpsLeft);
        return 0;
    }

    case CM_LEFT_DUPLICATETAB:
    {
        CommandDuplicateTab(cpsLeft);
        return 0;
    }

        case CM_LEFT_DUPLICATETABTORIGHT:
        {
            CommandDuplicateTabToOtherSide(cpsLeft, -1);
            return 0;
        }

        case CM_LEFT_MOVETABTORIGHT:
        {
            CommandMoveTabToOtherSide(cpsLeft, -1);
            return 0;
        }

        case CM_RIGHT_NEWTAB:
        {
            CommandNewTab(cpsRight);
            return 0;
        }

        case CM_RIGHT_CLOSETAB:
        {
            CommandCloseTab(cpsRight);
            return 0;
        }

        case CM_RIGHT_REOPENTAB:
        {
            CommandReopenClosedTab(cpsRight);
            return 0;
        }

        case CM_RIGHT_LOCKTAB:
        {
            CommandLockTab(RightPanel);
            return 0;
        }

        case CM_RIGHT_UNLOCKTAB:
        {
            CommandUnlockTab(RightPanel);
            return 0;
        }

        case CM_RIGHT_CLOSEALLEXCEPTTHISANDDEFAULT:
        {
            CommandCloseAllTabsExceptThisAndDefault(cpsRight);
            return 0;
        }

        case CM_RIGHT_CLOSEALLBUTDEFAULT:
        {
            CommandCloseAllTabsExceptDefault(cpsRight);
            return 0;
        }

        case CM_RIGHT_NEXTTAB:
        {
            CommandNextTab(cpsRight);
            return 0;
        }

    case CM_RIGHT_PREVTAB:
    {
        CommandPrevTab(cpsRight);
        return 0;
    }

    case CM_RIGHT_DUPLICATETAB:
    {
        CommandDuplicateTab(cpsRight);
        return 0;
    }

        case CM_RIGHT_DUPLICATETABTOLEFT:
        {
            CommandDuplicateTabToOtherSide(cpsRight, -1);
            return 0;
        }

        case CM_RIGHT_MOVETABTOLEFT:
        {
            CommandMoveTabToOtherSide(cpsRight, -1);
            return 0;
        }

        case CM_ACTIVEREFRESH: // refresh praveho panelu
        {
            RequestPanelRefresh(activePanel, true, false, true); // maybe the user refreshed to update the drives list?
            return 0;
        }

        case CM_ACTIVEFORWARD:
        {
            activePanel->PathHistory->Execute(1, TRUE, activePanel);
            return 0;
        }

        case CM_ACTIVEBACK:
        {
            activePanel->PathHistory->Execute(2, FALSE, activePanel);
            return 0;
        }

        case CM_LFORWARD:
        {
            LeftPanel->PathHistory->Execute(1, TRUE, LeftPanel);
            return 0;
        }

        case CM_LBACK:
        {
            LeftPanel->PathHistory->Execute(2, FALSE, LeftPanel);
            return 0;
        }

        case CM_RFORWARD:
        {
            RightPanel->PathHistory->Execute(1, TRUE, RightPanel);
            return 0;
        }

        case CM_RBACK:
        {
            RightPanel->PathHistory->Execute(2, FALSE, RightPanel);
            return 0;
        }

        case CM_REFRESHASSOC: // reload associations from the Registry
        {
            OnAssociationsChangedNotification(TRUE);
            return 0;
        }

        case CM_EMAILFILES: // emailing files and directories
        {
            if (!EnablerFilesOnDisk)
                return 0;
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->StoreSelection(); // save selection for Restore Selection command

            // if no item is selected, select the focused one and store its name
            CPanelTemporarySelection temporarySelected;
            activePanel->SelectFocusedItemAndGetName(temporarySelected);

            activePanel->EmailFiles();

            // if we selected an item, deselect it again
            activePanel->UnselectItemWithName(temporarySelected);

            return 0;
        }

        case CM_COPYTOSELECTEDDIRS: // copy files and directories to selected directories in the other panel
        case CM_COPYFILES:          // copy files and directories
        case CM_MOVEFILES:          // move/rename files and directories
        case CM_DELETEFILES:        // delete files and directories
        case CM_OCCUPIEDSPACE:      // calculate occupied disk space
        case CM_CHANGECASE:         // change case in names
        {
            UINT command = LOWORD(wParam);
            if ((command == CM_COPYFILES || command == CM_MOVEFILES || command == CM_DELETEFILES) &&
                SalTryTreeViewFileCommand(command))
                return 0;
            if (((command == CM_COPYTOSELECTEDDIRS || command == CM_COPYFILES) && !EnablerFilesCopy) ||
                (command == CM_MOVEFILES && !EnablerFilesMove) ||
                (command == CM_DELETEFILES && !EnablerFilesDelete) ||
                (command == CM_OCCUPIEDSPACE && !EnablerOccupiedSpace) ||
                (command == CM_CHANGECASE && !EnablerFilesOnDisk))
                return 0;

            CFilesWindow* operationTarget = NULL;
            BOOL detachedTargetOperation = FALSE;
            if (command == CM_COPYTOSELECTEDDIRS || command == CM_COPYFILES || command == CM_MOVEFILES)
            {
                detachedTargetOperation = IsDetachedTabPanel(activePanel);
                operationTarget = detachedTargetOperation
                                      ? SelectDetachedOperationTarget(activePanel, command)
                                      : GetNonActivePanel();
                if (operationTarget == NULL)
                    return 0;
            }
            if (command == CM_COPYTOSELECTEDDIRS &&
                (!activePanel->Is(ptDisk) || !operationTarget->Is(ptDisk)))
            {
                SalMessageBox(activePanel->HWindow, LoadStr(IDS_COPYTOSELECTEDDIRS_NEEDDISKPANELS),
                              LoadStr(IDS_INFOTITLE), MB_OK | MB_ICONINFORMATION);
                return 0;
            }

            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->StoreSelection(); // save selection for Restore Selection command

            // if no item is selected, select the focused one and store its name
            CPanelTemporarySelection temporarySelected;
            activePanel->SelectFocusedItemAndGetName(temporarySelected);

            BOOL changeTargetRequested;
            do
            {
                changeTargetRequested = FALSE;
                if (activePanel->Is(ptDisk)) // source is disk - all operations go here
                {
                    CActionType type;
                    switch (command)
                    {
                    case CM_COPYTOSELECTEDDIRS:
                    case CM_COPYFILES:
                        type = atCopy;
                        break;
                    case CM_MOVEFILES:
                        type = atMove;
                        break;
                    case CM_DELETEFILES:
                        type = atDelete;
                        break;
                    case CM_OCCUPIEDSPACE:
                        type = atCountSize;
                        break;
                    case CM_CHANGECASE:
                        type = atChangeCase;
                        break;
                    }

                    // perform the action
                    activePanel->FilesAction(
                        type, operationTarget, 0, command == CM_COPYTOSELECTEDDIRS,
                        detachedTargetOperation && command != CM_COPYTOSELECTEDDIRS
                            ? &changeTargetRequested
                            : NULL);
                }
                else
                {
                    if (activePanel->Is(ptZIPArchive)) // source is an archive - all operations go here
                    {
                        BOOL archMaybeUpdated;
                        activePanel->OfferArchiveUpdateIfNeeded(HWindow, IDS_ARCHIVECLOSEEDIT2, &archMaybeUpdated);
                        if (!archMaybeUpdated)
                        {
                            switch (command)
                            {
                            case CM_OCCUPIEDSPACE:
                                activePanel->CalculateOccupiedZIPSpace();
                                break;
                            case CM_COPYFILES:
                                activePanel->UnpackZIPArchive(
                                    operationTarget, FALSE, NULL,
                                    detachedTargetOperation ? &changeTargetRequested : NULL);
                                break;
                            case CM_DELETEFILES:
                                activePanel->DeleteFromZIPArchive();
                                break;
                            }
                        }
                    }
                    else
                    {
                        if (activePanel->Is(ptPluginFS)) // source is a FS - all operations go here
                        {
                            CPluginFSActionType type;
                            switch (command)
                            {
                            case CM_COPYFILES:
                                type = fsatCopy;
                                break;
                            case CM_MOVEFILES:
                                type = fsatMove;
                                break;
                            case CM_DELETEFILES:
                                type = fsatDelete;
                                break;
                            case CM_OCCUPIEDSPACE:
                                type = fsatCountSize;
                                break;
                            }
                            activePanel->PluginFSFilesAction(
                                type, operationTarget,
                                detachedTargetOperation ? &changeTargetRequested : NULL);
                        }
                    }
                }

                if (changeTargetRequested)
                {
                    operationTarget = SelectDetachedOperationTarget(activePanel, command, TRUE);
                    if (operationTarget == NULL)
                        changeTargetRequested = FALSE;
                }
            } while (changeTargetRequested);

            // if we selected an item temporarily, deselect it again
            activePanel->UnselectItemWithName(temporarySelected);

            return 0;
        }

        case CM_MENU:
        {
            MenuBar->EnterMenu();
            return 0;
        }

        case CM_DIRMENU:
        {
            ShellAction(activePanel, saContextMenu, FALSE, FALSE);
            return 0;
        }

        case CM_CONTEXTMENU:
        { // panel type checks are done later in ShellAction
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->StoreSelection(); // save selection for Restore Selection command
            ShellAction(activePanel, saContextMenu, TRUE, FALSE);
            return 0;
        }

        case CM_CALCDIRSIZES:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CalculateDirSizes();
            return 0;
        }

        case CM_RENAMEFILE:
        {
            if (SalTryTreeViewFileCommand(CM_RENAMEFILE))
                return 0;
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->RenameFile();
            return 0;
        }

        case CM_CHANGEATTR:
        {
            if (EnablerChangeAttrs)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ChangeAttr();
            }
            return 0;
        }

        case CM_EDITPROPERTIES:
        {
            if (SalTryTreeViewFileCommand(CM_EDITPROPERTIES))
                return 0;
            if (EnablerFilesOnDisk)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection();
                activePanel->EditWindowsProperties();
            }
            return 0;
        }

        case CM_CONVERTFILES:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command

                // if no item is selected, choose the one under the focus and store its name
                CPanelTemporarySelection temporarySelected;
                activePanel->SelectFocusedItemAndGetName(temporarySelected);

                activePanel->Convert();

                // if we selected an item temporarily, deselect it again
                activePanel->UnselectItemWithName(temporarySelected);
            }
            return 0;
        }

        case CM_COMPRESS:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ChangeAttr(TRUE, TRUE);
            }
            return 0;
        }

        case CM_UNCOMPRESS:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ChangeAttr(TRUE, FALSE);
            }
            return 0;
        }

        case CM_ENCRYPT:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ChangeAttr(FALSE, FALSE, TRUE, TRUE);
            }
            return 0;
        }

        case CM_DECRYPT:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ChangeAttr(FALSE, FALSE, TRUE, FALSE);
            }
            return 0;
        }

        case CM_PACK:
        {
            if (activePanel->Is(ptDisk))
            {
                CFilesWindow* target = IsDetachedTabPanel(activePanel)
                                           ? SelectDetachedOperationTarget(activePanel, CM_PACK)
                                           : GetNonActivePanel();
                if (target == NULL)
                    return 0;
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->Pack(target);
            }
            return 0;
        }

        case CM_UNPACK:
        {
            if (activePanel->Is(ptDisk))
            {
                CFilesWindow* target = IsDetachedTabPanel(activePanel)
                                           ? SelectDetachedOperationTarget(activePanel, CM_UNPACK)
                                           : GetNonActivePanel();
                if (target == NULL)
                    return 0;
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->Unpack(target);
            }
            return 0;
        }

        case CM_AFOCUSSHORTCUT:
        {
            if (EnablerFileOrDirLinkOnDisk) // enabler for activePanel
            {
                //            activePanel->UserWorkedOnThisPath = TRUE; // it's just navigation, don't mark the path dirty
                activePanel->FocusShortcutTarget(activePanel);
            }
            return 0;
        }

        case CM_PROPERTIES:
        {
            if (SalTryTreeViewFileCommand(CM_PROPERTIES))
                return 0;
            if (EnablerShowProperties)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                ShellAction(activePanel, saProperties, TRUE, FALSE);
            }
            return 0;
        }

        case CM_OPEN:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CtrlPageDnOrEnter(VK_RETURN);
            return 0;
        }

        case CM_VIEW:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->ViewFile(NULL, FALSE, 0xFFFFFFFF, activePanel->Is(ptDisk) ? activePanel->EnumFileNamesSourceUID : -1, -1);
            return 0;
        }

        case CM_ALTVIEW:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->ViewFile(NULL, TRUE, 0xFFFFFFFF, activePanel->Is(ptDisk) ? activePanel->EnumFileNamesSourceUID : -1, -1);
            return 0;
        }

        case CM_VIEW_WITH:
        {
            POINT menuPos;
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->GetContextMenuPos(&menuPos);
            activePanel->ViewFileWith(NULL, HWindow, &menuPos, NULL,
                                      activePanel->Is(ptDisk) ? activePanel->EnumFileNamesSourceUID : -1, -1);
            return 0;
        }

        case CM_EDIT:
        {
            if (EnablerFileOnDiskOrArchive)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                if (activePanel->Is(ptZIPArchive))
                {
                    int index = activePanel->GetCaretIndex();
                    if (index >= activePanel->Dirs->Count &&
                        index < activePanel->Dirs->Count + activePanel->Files->Count)
                    {
                        activePanel->ExecuteFromArchive(index, TRUE);
                    }
                }
                else
                    activePanel->EditFile(NULL);
            }
            return 0;
        }

        case CM_EDITNEW:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->EditNewFile();
            }
            return 0;
        }

        case CM_EDIT_WITH:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            POINT menuPos;
            activePanel->GetContextMenuPos(&menuPos);
            if (activePanel->Is(ptDisk))
            {
                activePanel->EditFileWith(NULL, HWindow, &menuPos);
            }
            else
            {
                if (activePanel->Is(ptZIPArchive))
                {
                    int index = activePanel->GetCaretIndex();
                    if (index >= activePanel->Dirs->Count &&
                        index < activePanel->Dirs->Count + activePanel->Files->Count)
                    {
                        activePanel->ExecuteFromArchive(index, TRUE, HWindow, &menuPos);
                    }
                }
            }
            return 0;
        }

        case CM_FINDFILE:
        {
            if (activePanel->Is(ptDisk)) // does Find relate to the current path? (archives and FS not yet)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
            }

            activePanel->FindFile();
            return 0;
        }

        case CM_DRIVEINFO:
        {
            activePanel->DriveInfo();
            return 0;
        }

        case CM_CREATEDIR:
        {
            if (SalTryTreeViewFileCommand(CM_CREATEDIR))
                return 0;
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->CreateDir(NULL);
            return 0;
        }

        case CM_ACTIVE_CHANGEDIR:
        {
            activePanel->ChangeDir();
            return 0;
        }

        case CM_LEFT_CHANGEDIR:
        {
            LeftPanel->ChangeDir();
            return 0;
        }

        case CM_RIGHT_CHANGEDIR:
        {
            RightPanel->ChangeDir();
            return 0;
        }

        case CM_ACTIVE_AS_OTHER:
        {
            activePanel->ChangePathToOtherPanelPath();
            return 0;
        }

        case CM_LEFT_AS_OTHER:
        {
            LeftPanel->ChangePathToOtherPanelPath();
            return 0;
        }

        case CM_RIGHT_AS_OTHER:
        {
            RightPanel->ChangePathToOtherPanelPath();
            return 0;
        }

        case CM_ACTIVESELECTALL:
        {
            activePanel->SelectUnselect(TRUE, TRUE, FALSE);
            return 0;
        }

        case CM_ACTIVEUNSELECTALL:
        {
            activePanel->SelectUnselect(TRUE, FALSE, FALSE);
            return 0;
        }

        case CM_ACTIVESELECT:
        {
            activePanel->SelectUnselect(FALSE, TRUE, TRUE);
            return 0;
        }

        case CM_ACTIVEUNSELECT:
        {
            activePanel->SelectUnselect(FALSE, FALSE, TRUE);
            return 0;
        }

        case CM_ACTIVEINVERTSEL:
        {
            activePanel->InvertSelection(FALSE);
            return 0;
        }

        case CM_ACTIVEINVERTSELALL:
        {
            activePanel->InvertSelection(TRUE);
            return 0;
        }

        case CM_RESELECT:
        {
            activePanel->Reselect();
            return 0;
        }

        case CM_SELECTBYFOCUSEDNAME:
        {
            activePanel->SelectUnselectByFocusedItem(TRUE, TRUE);
            return 0;
        }

        case CM_UNSELECTBYFOCUSEDNAME:
        {
            activePanel->SelectUnselectByFocusedItem(FALSE, TRUE);
            return 0;
        }

        case CM_SELECTBYFOCUSEDEXT:
        {
            activePanel->SelectUnselectByFocusedItem(TRUE, FALSE);
            return 0;
        }

        case CM_UNSELECTBYFOCUSEDEXT:
        {
            activePanel->SelectUnselectByFocusedItem(FALSE, FALSE);
            return 0;
        }

        case CM_HIDE_SELECTED_NAMES:
        {
            activePanel->ShowHideNames(1); // hide selected
            return 0;
        }

        case CM_HIDE_UNSELECTED_NAMES:
        {
            activePanel->ShowHideNames(2); // hide unselected
            return 0;
        }

        case CM_SHOW_ALL_NAME:
        {
            activePanel->ShowHideNames(0); // show all
            return 0;
        }

        case CM_STORESEL:
        {
            activePanel->StoreGlobalSelection();
            return 0;
        }

        case CM_RESTORESEL:
        {
            activePanel->RestoreGlobalSelection();
            return 0;
        }

        case CM_GOTO_PREV_SEL:
        case CM_GOTO_NEXT_SEL:
        {
            activePanel->GotoSelectedItem(LOWORD(wParam) == CM_GOTO_NEXT_SEL);
            return 0;
        }

        case CM_COMPAREDIRS:
        {
            // currently we support only ptDisk<->ptDisk, ptDisk<->ptZIPArchive and ptZIPArchive<->ptZIPArchive
            //if (LeftPanel->Is(ptPluginFS) || RightPanel->Is(ptPluginFS))
            //{
            //  SalMessageBox(HWindow, LoadStr(IDS_COMPARE_FS), LoadStr(IDS_COMPAREDIRSTITLE), MB_OK | MB_ICONINFORMATION);
            //  return 0;
            //}

            // if both panels point to the same path, exit
            char leftPath[2 * MAX_PATH];
            char rightPath[2 * MAX_PATH];
            LeftPanel->GetGeneralPath(leftPath, 2 * MAX_PATH);
            RightPanel->GetGeneralPath(rightPath, 2 * MAX_PATH);
            if (strcmp(leftPath, rightPath) == 0) // case sensitive; if this condition fails, it's fine
            {
                SalMessageBox(HWindow, LoadStr(IDS_COMPARE_SAMEPATH), LoadStr(IDS_COMPAREDIRSTITLE), MB_OK | MB_ICONINFORMATION);
                return 0;
            }

            BOOL enableByDateAndTime = (LeftPanel->ValidFileData & (VALID_DATA_DATE | VALID_DATA_PL_DATE)) &&
                                       (RightPanel->ValidFileData & (VALID_DATA_DATE | VALID_DATA_PL_DATE));
            BOOL enableBySize = (LeftPanel->ValidFileData & (VALID_DATA_SIZE | VALID_DATA_PL_SIZE)) &&
                                (RightPanel->ValidFileData & (VALID_DATA_SIZE | VALID_DATA_PL_SIZE));
            BOOL enableByAttrs = (LeftPanel->ValidFileData & VALID_DATA_ATTRIBUTES) &&
                                 (RightPanel->ValidFileData & VALID_DATA_ATTRIBUTES);
            BOOL enableByContent = LeftPanel->Is(ptDisk) && RightPanel->Is(ptDisk);
            BOOL enableSubdirs = !LeftPanel->Is(ptPluginFS) && !RightPanel->Is(ptPluginFS);
            BOOL enableCompAttrsOfSubdirs = enableSubdirs && enableByAttrs;
            CCompareDirsDialog dlg(HWindow, enableByDateAndTime, enableBySize, enableByAttrs,
                                   enableByContent, enableSubdirs, enableCompAttrsOfSubdirs,
                                   LeftPanel, RightPanel);
            if (dlg.Execute() == IDOK)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                DWORD flags = 0;
                if (enableByDateAndTime && Configuration.CompareByTime)
                    flags |= COMPARE_DIRECTORIES_BYTIME;
                if (enableBySize && Configuration.CompareBySize)
                    flags |= COMPARE_DIRECTORIES_BYSIZE;
                if (enableByContent && Configuration.CompareByContent)
                    flags |= COMPARE_DIRECTORIES_BYCONTENT;
                if (enableByAttrs && Configuration.CompareByAttr)
                    flags |= COMPARE_DIRECTORIES_BYATTR;
                if (enableSubdirs && Configuration.CompareSubdirs)
                    flags |= COMPARE_DIRECTORIES_SUBDIRS;
                else
                {
                    if (Configuration.CompareOnePanelDirs)
                    {
                        flags |= COMPARE_DIRECTORIES_ONEPANELDIRS;
                        Configuration.CompareSubdirs = FALSE; // handles case when CompareSubdirs is enabled and a compare is run for FS and the user toggles CompareOnePanelDirs - without this line, on the next open of the disk dialog, CompareSubdirs would take precedence over CompareOnePanelDirs, which isn’t quite right...
                    }
                }
                if (enableCompAttrsOfSubdirs && Configuration.CompareSubdirsAttr)
                    flags |= COMPARE_DIRECTORIES_SUBDIRS_ATTR;
                if (Configuration.CompareIgnoreFiles)
                    flags |= COMPARE_DIRECTORIES_IGNFILENAMES;
                if ((enableSubdirs && Configuration.CompareSubdirs || Configuration.CompareOnePanelDirs) &&
                    Configuration.CompareIgnoreDirs)
                    flags |= COMPARE_DIRECTORIES_IGNDIRNAMES;
                CompareDirectories(flags);
            }
            return 0;
        }

        case CM_EXIT:
        {
            PostMessage(HWindow, WM_USER_CLOSE_MAINWND, 0, 0);
            return 0;
        }

        case CM_CONNECTNET:
        {
            activePanel->ConnectNet(FALSE);
            return 0;
        }

        case CM_DISCONNECTNET:
        {
            activePanel->DisconnectNet();
            return 0;
        }

        case CM_FILEHISTORY:
        {
            if (!FileHistory->HasItem())
                return 0;
            MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit

            BeginStopRefresh(); // snooper takes a break

            RECT r;
            GetWindowRect(HWindow, &r);
            int x = r.left + (r.right - r.left) / 2;
            int y = r.top + (r.bottom - r.top) / 2;

            CMenuPopup menu;
            FileHistory->FillPopupMenu(&menu);
            DWORD cmd = menu.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_CENTERALIGN | MENU_TRACK_VCENTERALIGN,
                                   x, y, HWindow, NULL);
            if (cmd != 0)
                FileHistory->Execute(cmd);

            EndStopRefresh(); // snooper starts again now

            return 0;
        }

        case CM_DIRHISTORY:
        {
            activePanel->OpenDirHistory();
            return 0;
        }

        case CM_USERMENU:
        {
            if (activePanel->Is(ptDisk))
            {
                BeginStopRefresh(); // no refreshes needed

                MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit

                UserMenuIconBkgndReader.BeginUserMenuIconsInUse();
                CMenuPopup menu;
                FillUserMenu(&menu);
                POINT p;
                activePanel->GetContextMenuPos(&p);
                // another lock/unlock cycle (BeginUserMenuIconsInUse + EndUserMenuIconsInUse) will occur
                // in WM_USER_ENTERMENULOOP + WM_USER_LEAVEMENULOOP, but it is nested and lightweight,
                // so we ignore it and do not fight it
                menu.Track(0, p.x, p.y, HWindow, NULL);
                UserMenuIconBkgndReader.EndUserMenuIconsInUse();

                EndStopRefresh();
            }
            return 0;
        }

        case CM_OPENHOTPATHS:
        {
            BeginStopRefresh(); // no refreshes needed

            MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit

            RECT r;
            GetWindowRect(GetActivePanelHWND(), &r);
            int dirHeight = GetDirectoryLineHeight();

            CMenuPopup menu;
            HotPaths.FillHotPathsMenu(&menu, CM_ACTIVEHOTPATH_MIN);
            menu.Track(0, r.left, r.top + dirHeight, HWindow, NULL);

            EndStopRefresh();
            return 0;
        }

        case CM_CUSTOMIZE_HOTPATHS:
        {
            PostMessage(HWindow, WM_USER_CONFIGURATION, 1, -1);
            return 0;
        }

        case CM_CUSTOMIZE_USERMENU:
        {
            PostMessage(HWindow, WM_USER_CONFIGURATION, 2, 0);
            return 0;
        }

        case CM_EDITLINE:
        {
            if (SystemPolicies.GetNoRun())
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
            if (EditWindow->HWindow != NULL)
            {
                if (EditWindow->IsEnabled())
                    SetFocus(EditWindow->HWindow);
            }
            else
            {
                if (EditPermanentVisible || EditWindow->IsEnabled()) // there may be an archive in the panel
                    ShowCommandLine();
            }
            return 0;
        }

        case CM_TOGGLEEDITLINE:
        {
            if (SystemPolicies.GetNoRun())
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
            EditPermanentVisible = !EditPermanentVisible;
            if (EditWindow->HWindow != NULL && !EditPermanentVisible)
                HideCommandLine();
            else if (EditWindow->HWindow == NULL)
            {
                if (EditPermanentVisible)
                {
                    ShowCommandLine(lParam == 0);
                }
            }
            return 0;
        }

        case CM_TOGGLETOPTOOLBAR:
        {
            ToggleTopToolBar();
            //          LayoutWindows();
            break;
        }

        case CM_TOGGLEPLUGINSBAR:
        {
            TogglePluginsBar();
            break;
        }

        case CM_TOGGLEEXTENSIONBAR:
        {
            ToggleExtensionBar();
            break;
        }

        case CM_TOGGLEMIDDLETOOLBAR:
        {
            ToggleMiddleToolBar();
            InvalidateRect(HWindow, NULL, FALSE);
            LayoutWindows();
            break;
        }

        case CM_TOGGLEUSERMENUTOOLBAR:
        {
            ToggleUserMenuToolBar();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
                                      //          LayoutWindows();
            break;
        }

        case CM_TOGGLEHOTPATHSBAR:
        {
            ToggleHotPathsBar();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
                                      //          LayoutWindows();
            break;
        }

        case CM_TOGGLEDRIVEBAR:
        case CM_TOGGLEDRIVEBAR2:
        {
            ToggleDriveBar(LOWORD(wParam) == CM_TOGGLEDRIVEBAR2);
            //          LayoutWindows();
            break;
        }

        case CM_TOGGLEBOTTOMTOOLBAR:
        {
            ToggleBottomToolBar();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            LayoutWindows();
            break;
        }

        case CM_TOGGLETREEVIEW:
        {
            ToggleTreeView();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            LayoutWindows();
            break;
        }

        case CM_TOGGLEPANELTABS:
        {
            BOOL oldUseTabs = Configuration.UsePanelTabs != 0;
            Configuration.UsePanelTabs = !Configuration.UsePanelTabs;
            HandlePanelTabsEnabledChange(oldUseTabs);
            break;
        }

        case CM_DETACHPANELS:
        {
            TogglePanelsDetached();
            IdleRefreshStates = TRUE;
            break;
        }

        case CM_TOGGLE_UMLABELS:
        {
            UMToolBar->ToggleLabels();
            break;
        }

            //        case CM_TOGGLE_HPLABELS:
            //        {
            //          HPToolBar->ToggleLabels();
            //          break;
            //        }

        case CM_TOGGLE_GRIPS:
        {
            ToggleToolBarGrips();
            break;
        }

        case CM_CUSTOMIZETOP:
        {
            if (TopToolBar->HWindow == NULL)
            {
                ToggleTopToolBar();
                IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
                LayoutWindows();
            }
            TopToolBar->Customize();
            break;
        }

        case CM_CUSTOMIZEPLUGINS:
        {
            if (PluginsBar->HWindow == NULL)
            {
                TogglePluginsBar();
                LayoutWindows();
            }
            // let the Plugins Manager open
            PostMessage(MainWindow->HWindow, WM_COMMAND, CM_PLUGINS, 0);
            break;
        }

        case CM_CUSTOMIZEMIDDLE:
        {
            if (MiddleToolBar->HWindow == NULL)
            {
                ToggleMiddleToolBar();
                IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
                LayoutWindows();
            }
            MiddleToolBar->Customize();
            break;
        }

        case CM_CUSTOMIZEUM:
        {
            if (UMToolBar->HWindow == NULL)
            {
                ToggleUserMenuToolBar();
                IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
                LayoutWindows();
            }
            // expand the UserMenu page and edit the item at the given index
            PostMessage(HWindow, WM_USER_CONFIGURATION, 2, 0);
            break;
        }

        case CM_CUSTOMIZEHP:
        {
            if (HPToolBar->HWindow == NULL)
            {
                ToggleHotPathsBar();
                IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
                LayoutWindows();
            }
            // let the HotPaths page expand
            PostMessage(HWindow, WM_USER_CONFIGURATION, 1, -1);
            break;
        }

        case CM_CUSTOMIZELEFT:
        {
            if (LeftPanel->DirectoryLine->HWindow == NULL)
                LeftPanel->ToggleDirectoryLine();
            if (LeftPanel->DirectoryLine->ToolBar != NULL)
                LeftPanel->DirectoryLine->ToolBar->Customize();
            break;
        }

        case CM_CUSTOMIZERIGHT:
        {
            if (RightPanel->DirectoryLine->HWindow == NULL)
                RightPanel->ToggleDirectoryLine();
            if (RightPanel->DirectoryLine->ToolBar != NULL)
                RightPanel->DirectoryLine->ToolBar->Customize();
            break;
        }

        case CM_DOSSHELL:
        case CM_DOSSHELLASADMIN:
        {
            activePanel->UserWorkedOnThisPath = TRUE;

            CCommandLineLaunchInfo launchInfo;
            BuildCommandShellLine(&launchInfo);

            if (SystemPolicies.GetNoRun() ||
                (!launchInfo.TooLong && SystemPolicies.GetMyRunRestricted() &&
                 !SystemPolicies.GetMyCanRun(launchInfo.Application)))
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

            if (launchInfo.TooLong)
            {
                SalMessageBox(HWindow, LoadStr(IDS_TOOLONGPATH), LoadStr(IDS_ERROREXECPROMPT),
                              MB_OK | MB_ICONEXCLAMATION);
                return 0;
            }

            SetDefaultDirectories();

            BOOL runAsAdmin = LOWORD(wParam) == CM_DOSSHELLASADMIN;
            if (runAsAdmin)
            {
                char elevatedCommandLine[SALCMDLINE_MAXLEN + SAL_MAX_PATH];
                lstrcpyn(elevatedCommandLine, launchInfo.CommandLine, SALCMDLINE_MAXLEN + SAL_MAX_PATH);

                char* elevatedApplication = elevatedCommandLine;
                char* elevatedArguments = NULL;
                if (*elevatedApplication == '"')
                {
                    elevatedApplication++;
                    elevatedArguments = strchr(elevatedApplication, '"');
                    if (elevatedArguments != NULL)
                    {
                        *elevatedArguments++ = 0;
                    }
                }
                else
                {
                    elevatedArguments = elevatedApplication;
                    while (*elevatedArguments != 0 && *elevatedArguments != ' ' && *elevatedArguments != '\t')
                        elevatedArguments++;
                    if (*elevatedArguments != 0)
                    {
                        *elevatedArguments++ = 0;
                    }
                }
                if (elevatedArguments != NULL)
                {
                    while (*elevatedArguments == ' ' || *elevatedArguments == '\t')
                        elevatedArguments++;
                    if (*elevatedArguments == 0)
                        elevatedArguments = NULL;
                }

                SHELLEXECUTEINFO sei;
                memset(&sei, 0, sizeof(sei));
                sei.cbSize = sizeof(sei);
                sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
                // Associate Windows consent with the invoking window so a
                // cancelled elevation can restore that window's foreground.
                const Uac::ConsentForeground foreground(HWindow);
                sei.hwnd = foreground.Owner();
                sei.lpVerb = "runas";
                sei.lpFile = elevatedApplication;
                sei.lpParameters = elevatedArguments;
                sei.lpDirectory = (activePanel->Is(ptDisk) || activePanel->Is(ptZIPArchive)) ? activePanel->GetPath() : NULL;
                sei.nShow = SW_SHOWNORMAL;

                if (!ShellExecuteEx(&sei))
                {
                    DWORD err = GetLastError();
                    if (err == ERROR_CANCELLED)
                        foreground.Restore();
                    else
                    {
                        SalMessageBox(HWindow, GetErrorText(err), LoadStr(IDS_ERROREXECPROMPT),
                                      MB_OK | MB_ICONEXCLAMATION);
                    }
                }
                else if (sei.hProcess != NULL)
                {
                    HANDLES(CloseHandle(sei.hProcess));
                }
                return 0;
            }

            STARTUPINFO si;
            memset(&si, 0, sizeof(STARTUPINFO));
            si.cb = sizeof(STARTUPINFO);
            si.lpTitle = LoadStr(IDS_COMMANDSHELL);
            // There is an undocumented flag 0x400 where we can pass the monitor handle into si.hStdOutput
            // Unfortunately it works with SOL.EXE but not with CMD.EXE, so we use the old method
            // with a dummy window
            // On W2K the flag appears as #define STARTF_HASHMONITOR 0x00000400  // same as HASSHELLDATA
            // STARTF_MONITOR was mentioned online in an article about undocumented features
            si.dwFlags = STARTF_USESHOWWINDOW;
            POINT p;
            if (MultiMonGetDefaultWindowPos(MainWindow->GetDetachedAwareDialogParent(MainWindow->HWindow), &p))
            {
                // if the main window is on another monitor we should open
                // the new window there as well, preferably at the default position (same as on the primary)
                si.dwFlags |= STARTF_USEPOSITION;
                si.dwX = p.x;
                si.dwY = p.y;
                // TRACE_I("MultiMonGetDefaultWindowPos(): x = " << p.x << ", y = " << p.y);
            }
            si.wShowWindow = SW_SHOWNORMAL;

            PROCESS_INFORMATION pi;

            BOOL proc_ret = FALSE;
            DWORD err = 0;
            if (!launchInfo.TooLong)
            {
                proc_ret = HANDLES(CreateProcess(NULL, launchInfo.CommandLine, NULL, NULL, FALSE,
                                                 CREATE_DEFAULT_ERROR_MODE | NORMAL_PRIORITY_CLASS, NULL,
                                                 (activePanel->Is(ptDisk) || activePanel->Is(ptZIPArchive)) ? activePanel->GetPath() : NULL, &si, &pi));
                err = GetLastError();
            }
            if (launchInfo.TooLong || !proc_ret)
            {
                SalMessageBox(HWindow, launchInfo.TooLong ? LoadStr(IDS_TOOLONGPATH) : GetErrorText(err),
                              LoadStr(IDS_ERROREXECPROMPT), MB_OK | MB_ICONEXCLAMATION);
            }
            else
            {
                HANDLES(CloseHandle(pi.hProcess));
                HANDLES(CloseHandle(pi.hThread));
            }

            return 0;
        }

        case CM_FILELIST:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            activePanel->StoreSelection(); // save selection for Restore Selection command
            MakeFileList();
            return 0;
        }

        case CM_OPENACTUALFOLDER:
        {
            activePanel->OpenActiveFolder();
            return 0;
        }

        case CM_SWAPPANELS:
        {
            if (DetachedPanels)
                DetachedPanelsSwapFixNeeded = TRUE;

            CFilesWindow* oldLeftPanel = LeftPanel;
            CFilesWindow* oldRightPanel = RightPanel;

            int leftTabsCount = LeftPanelTabs.Count;
            int rightTabsCount = RightPanelTabs.Count;
            TDirectArray<CFilesWindow*> oldLeftTabs(leftTabsCount > 0 ? leftTabsCount : 1,
                                                   leftTabsCount > 0 ? leftTabsCount : 1);
            for (int i = 0; i < leftTabsCount; i++)
                oldLeftTabs.Add(LeftPanelTabs[i]);
            TDirectArray<CFilesWindow*> oldRightTabs(rightTabsCount > 0 ? rightTabsCount : 1,
                                                    rightTabsCount > 0 ? rightTabsCount : 1);
            for (int i = 0; i < rightTabsCount; i++)
                oldRightTabs.Add(RightPanelTabs[i]);

            if (leftTabsCount > 0)
                LeftPanelTabs.Detach(0, leftTabsCount);
            if (rightTabsCount > 0)
                RightPanelTabs.Detach(0, rightTabsCount);

            for (int i = 0; i < oldRightTabs.Count; i++)
            {
                CFilesWindow* panel = oldRightTabs[i];
                panel->SetPanelSide(cpsLeft);
                LeftPanelTabs.Add(panel);
            }
            for (int i = 0; i < oldLeftTabs.Count; i++)
            {
                CFilesWindow* panel = oldLeftTabs[i];
                panel->SetPanelSide(cpsRight);
                RightPanelTabs.Add(panel);
            }

            LeftPanel = oldRightPanel;
            RightPanel = oldLeftPanel;
            LeftTabGroups.swap(RightTabGroups);

            RebuildPanelTabs(cpsLeft);
            RebuildPanelTabs(cpsRight);

            // Swap the persisted toolbar layouts together with the panels.
            char buff[sizeof(Configuration.LeftToolBar)];
            lstrcpyn(buff, Configuration.LeftToolBar, sizeof(buff));
            lstrcpyn(Configuration.LeftToolBar, Configuration.RightToolBar, sizeof(Configuration.LeftToolBar));
            lstrcpyn(Configuration.RightToolBar, buff, sizeof(Configuration.RightToolBar));
            // Let every tab load the swapped toolbars.
            ReloadPanelToolBars(cpsLeft);
            ReloadPanelToolBars(cpsRight);
            // The drive icon has to change in the image list.
            if (LeftPanel != NULL)
                LeftPanel->UpdateDriveIcon(FALSE);
            if (RightPanel != NULL)
                RightPanel->UpdateDriveIcon(FALSE);

            // if the active panel was ZOOMed, after Ctrl+U, the minimized panel would remain active
            if (GetActivePanel() == LeftPanel && IsPanelZoomed(FALSE) ||
                GetActivePanel() == RightPanel && IsPanelZoomed(TRUE))
            {
                // so activate the visible one
                ChangePanel(TRUE);
            }

            CFilesWindow* activePanel = GetActivePanel();
            if (activePanel == oldLeftPanel)
                SetActivePanel(RightPanel);
            else if (activePanel == oldRightPanel)
                SetActivePanel(LeftPanel);

            if (Configuration.TreeViewVisible)
            {
                LeftPanel->UpdateTreeView(TRUE);
                RightPanel->UpdateTreeView(DetachedPanels);
            }

            if (DetachedPanels)
            {
                if (LeftTabWindow != NULL && LeftTabWindow->HWindow != NULL)
                    SetParent(LeftTabWindow->HWindow, HWindow);
                if (RightTabWindow != NULL && RightTabWindow->HWindow != NULL)
                    SetParent(RightTabWindow->HWindow, HRightDetachedWindow);
                for (int i = 0; i < LeftPanelTabs.Count; ++i)
                {
                    CFilesWindow* panel = LeftPanelTabs[i];
                    if (panel != NULL && panel->HWindow != NULL)
                        SetParent(panel->HWindow, HWindow);
                }
                for (int i = 0; i < RightPanelTabs.Count; ++i)
                {
                    CFilesWindow* panel = RightPanelTabs[i];
                    if (panel != NULL && panel->HWindow != NULL)
                        SetParent(panel->HWindow, HRightDetachedWindow);
                }
                UpdatePanelTabVisibility(cpsLeft);
                UpdatePanelTabVisibility(cpsRight);
            }

            LockWindowUpdate(HWindow);
            LayoutWindows();
            if (DetachedPanels)
            {
                RECT mainClient;
                GetClientRect(HWindow, &mainClient);
                LayoutMainWindowDetachedPanel(mainClient.right - mainClient.left, mainClient.bottom - mainClient.top);
                LayoutDetachedPanels();
            }

            // Tab panels keep their previous window rectangles while they move between hosts.
            // When Swap Sides moves tabs between the main and detached windows, those
            // stale rectangles may belong to the other top-level window size; make all
            // tabs on each side inherit the final active-panel rectangle so the visible
            // panel and the next tab activation both fit the current host immediately.
            for (int sideIndex = 0; sideIndex < 2; ++sideIndex)
            {
                CPanelSide side = sideIndex == 0 ? cpsLeft : cpsRight;
                CFilesWindow* activeSidePanel = side == cpsLeft ? LeftPanel : RightPanel;
                if (activeSidePanel == NULL || activeSidePanel->HWindow == NULL)
                    continue;

                RECT activeRect;
                GetWindowRect(activeSidePanel->HWindow, &activeRect);
                HWND parent = GetParent(activeSidePanel->HWindow);
                MapWindowPoints(NULL, parent, (POINT*)&activeRect, 2);

                TIndirectArray<CFilesWindow>& sideTabs = side == cpsLeft ? LeftPanelTabs : RightPanelTabs;
                for (int i = 0; i < sideTabs.Count; ++i)
                {
                    CFilesWindow* panel = sideTabs[i];
                    if (panel == NULL || panel->HWindow == NULL)
                        continue;

                    if (GetParent(panel->HWindow) != parent)
                        SetParent(panel->HWindow, parent);
                    SetWindowPos(panel->HWindow, NULL, activeRect.left, activeRect.top,
                                 activeRect.right - activeRect.left, activeRect.bottom - activeRect.top,
                                 SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER);
                    ::SendMessage(panel->HWindow, WM_SIZE, SIZE_RESTORED,
                                  MAKELPARAM(activeRect.right - activeRect.left, activeRect.bottom - activeRect.top));
                    panel->LayoutListBoxChilds();
                    if (panel == activeSidePanel)
                        RedrawWindow(panel->HWindow, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
                }
            }

            LockWindowUpdate(NULL);

            // reload columns again (column widths are not swapped)
            LeftPanel->SelectViewTemplate(LeftPanel->GetViewTemplateIndex(), TRUE, FALSE);
            RightPanel->SelectViewTemplate(RightPanel->GetViewTemplateIndex(), TRUE, FALSE);

            // distribute this news among plugins as well
            Plugins.Event(PLUGINEVENT_PANELSSWAPPED, 0);

            return 0;
        }

        case CM_OPENRECYCLEBIN:
        {
            OpenSpecFolder(HWindow, CSIDL_BITBUCKET);
            return 0;
        }

        case CM_OPENCONROLPANEL:
        {
            OpenSpecFolder(HWindow, CSIDL_CONTROLS);
            return 0;
        }

        case CM_OPENDESKTOP:
        {
            OpenSpecFolder(HWindow, CSIDL_DESKTOP);
            return 0;
        }

        case CM_OPENMYCOMP:
        {
            OpenSpecFolder(HWindow, CSIDL_DRIVES);
            return 0;
        }

        case CM_OPENFONTS:
        {
            OpenSpecFolder(HWindow, CSIDL_FONTS);
            return 0;
        }

        case CM_OPENNETNEIGHBOR:
        {
            OpenSpecFolder(HWindow, CSIDL_NETWORK);
            return 0;
        }

        case CM_OPENPRINTERS:
        {
            OpenSpecFolder(HWindow, CSIDL_PRINTERS);
            return 0;
        }

        case CM_OPENDESKTOPDIR:
        {
            OpenSpecFolder(HWindow, CSIDL_DESKTOPDIRECTORY);
            return 0;
        }

        case CM_OPENPERSONAL:
        {
            OpenSpecFolder(HWindow, CSIDL_PERSONAL);
            return 0;
        }

        case CM_OPENPROGRAMS:
        {
            OpenSpecFolder(HWindow, CSIDL_PROGRAMS);
            return 0;
        }

        case CM_OPENRECENT:
        {
            OpenSpecFolder(HWindow, CSIDL_RECENT);
            return 0;
        }

        case CM_OPENSENDTO:
        {
            OpenSpecFolder(HWindow, CSIDL_SENDTO);
            return 0;
        }

        case CM_OPENSTARTMENU:
        {
            OpenSpecFolder(HWindow, CSIDL_STARTMENU);
            return 0;
        }

        case CM_OPENSTARTUP:
        {
            OpenSpecFolder(HWindow, CSIDL_STARTUP);
            return 0;
        }

        case CM_OPENTEMPLATES:
        {
            OpenSpecFolder(HWindow, CSIDL_TEMPLATES);
            return 0;
        }

        case CM_CLIPCOPY:
        {
            if (activePanel->Is(ptDisk) || activePanel->Is(ptZIPArchive) ||
                activePanel->Is(ptPluginFS) && activePanel->GetPluginFS()->NotEmpty() &&
                    activePanel->GetPluginFS()->IsServiceSupported(FS_SERVICE_COPYFROMFS))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ClipboardCopy();
            }
            return 0;
        }

        case CM_CLIPCUT:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                activePanel->ClipboardCut();
            }
            return 0;
        }

        case CM_CLIPPASTE:
        {
            activePanel->UserWorkedOnThisPath = TRUE;
            if (!activePanel->Is(ptDisk) || !activePanel->ClipboardPaste()) // attempt to paste files to disk
            {
                if (!activePanel->Is(ptZIPArchive) && !activePanel->Is(ptPluginFS) ||
                    !activePanel->ClipboardPasteToArcOrFS(FALSE, NULL)) // attempt to paste files into an archive or the file system
                {
                    activePanel->ClipboardPastePath(); // or change the current path
                }
            }
            return 0;
        }

        case CM_CLIPPASTELINKS:
        {
            if (activePanel->Is(ptDisk))
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->ClipboardPasteLinks();
            }
            return 0;
        }

        case CM_TOGGLEELASTICSMART:
        {
            ToggleSmartColumnMode(activePanel);
            return 0;
        }

        case CM_TOGGLEHIDDENFILES:
        {
            Configuration.NotHiddenSystemFiles = !Configuration.NotHiddenSystemFiles;
            HANDLES(EnterCriticalSection(&TimeCounterSection));
            int t1 = MyTimeCounter++;
            int t2 = MyTimeCounter++;
            HANDLES(LeaveCriticalSection(&TimeCounterSection));
            SendMessage(LeftPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
            SendMessage(RightPanel->HWindow, WM_USER_REFRESH_DIR, 0, t2);

            // distribute this news among plug-ins as well
            Plugins.Event(PLUGINEVENT_CONFIGURATIONCHANGED, 0);
            return 0;
        }

        case CM_SEC_PERMISSIONS:
        {
            if (EnablerPermissions)
            {
                activePanel->UserWorkedOnThisPath = TRUE;
                activePanel->StoreSelection(); // save selection for Restore Selection command
                ShellAction(activePanel, saPermissions, TRUE, FALSE);
            }
            return 0;
        }

        case CM_ACTIVEZOOMPANEL:
        case CM_LEFTZOOMPANEL:
        case CM_RIGHTZOOMPANEL:
        {
            if (DetachedPanels &&
                (LOWORD(wParam) == CM_LEFTZOOMPANEL ||
                 LOWORD(wParam) == CM_RIGHTZOOMPANEL))
            {
                return 0;
            }
            if (IsPanelZoomed(TRUE) || IsPanelZoomed(FALSE))
            {
                if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
                    SplitPosition = GetSplitPositionForVisibleLeftPanelRatio(BeforeZoomVisibleLeftRatio);
                else
                    SplitPosition = BeforeZoomSplitPosition;
                KeepSplitPositionCenteredOnVisiblePanes = FALSE;
                // better protect ourselves against a bad value in the stored pre-zoom position
                if (SplitPosition <= 0.0 || SplitPosition >= 1.0)
                    SplitPosition = 0.5;
                PanelZoomedState = 0;
            }
            else
            {
                BeforeZoomSplitPosition = SplitPosition;
                BeforeZoomVisibleLeftRatio = GetVisibleLeftPanelRatio();
                KeepSplitPositionCenteredOnVisiblePanes = FALSE;
                int splitWidth = GetSplitBarWidth();
                int totalPanelsWidth = WindowWidth - 2 - splitWidth;
                int treeLeftWidth = 0;
                if (LOWORD(wParam) == CM_LEFTZOOMPANEL ||
                    (LOWORD(wParam) == CM_ACTIVEZOOMPANEL && activePanel == LeftPanel))
                    PanelZoomedState = 1;
                else
                    PanelZoomedState = 2;

                if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
                {
                    int treeHeaderH = LeftPanel->GetTreeViewHeaderHeight();
                    if (LeftTabWindow != NULL)
                        treeHeaderH = LeftTabWindow->GetNeededHeight();
                    if (LeftPanel->TreeViewAutoHide)
                        treeLeftWidth = treeHeaderH;
                    else
                        treeLeftWidth = LeftPanel->GetTreeViewWidth(totalPanelsWidth) + 4; // +TREEVIEW_SPLITTER_WIDTH
                }
                    if (LOWORD(wParam) == CM_ACTIVEZOOMPANEL)
                    {
                        if (activePanel == LeftPanel)
                            SplitPosition = 1.0;
                        else
                        {
                            if (totalPanelsWidth > 0)
                            {
                                SplitPosition = (double)(treeLeftWidth + 1 - splitWidth) / (totalPanelsWidth + 1);
                                if (SplitPosition < 0.001)
                                    SplitPosition = 0.001;
                            }
                            else
                                SplitPosition = 0.0;
                        }
                    }
                    else
                    {
                        if (LOWORD(wParam) == CM_LEFTZOOMPANEL)
                            SplitPosition = 1.0;
                        else
                        {
                            if (totalPanelsWidth > 0)
                            {
                                SplitPosition = (double)(treeLeftWidth + 1 - splitWidth) / (totalPanelsWidth + 1);
                                if (SplitPosition < 0.001)
                                    SplitPosition = 0.001;
                            }
                        else
                            SplitPosition = 0.0;
                    }
                }
            }
            LayoutWindows();
            FocusPanel(GetActivePanel());
            return 0;
        }

        case CM_FULLSCREEN:
        {
            if (IsZoomed(HWindow))
                ShowWindow(HWindow, SW_RESTORE);
            else
                ShowWindow(HWindow, SW_MAXIMIZE);
            return 0;
        }
        }
        break;
    }

    case WM_USER_DISPACHCHANGENOTIF:
    {
        if (LastDispachChangeNotifTime < lParam) // not an outdated message
        {
            if (AlreadyInPlugin || StopRefresh > 0)
                NeedToResentDispachChangeNotif = TRUE;
            else
            {
                std::string pathStorage;
                BOOL includingSubdirs;
                BOOL ok = TRUE;
                while (1)
                {
                    HANDLES(EnterCriticalSection(&DispachChangeNotifCS));
                    if (!ChangeNotifArray.empty())
                    {
                        CChangeNotifData& item = ChangeNotifArray.back();
                        pathStorage.swap(item.Path); // no allocation while detaching the queued path
                        includingSubdirs = item.IncludingSubdirs;
                        ChangeNotifArray.pop_back();
                    }
                    else
                        ok = FALSE;
                    if (!ok) // store the time of the last refresh (still in the critical section)
                    {
                        HANDLES(EnterCriticalSection(&TimeCounterSection));
                        LastDispachChangeNotifTime = MyTimeCounter++;
                        HANDLES(LeaveCriticalSection(&TimeCounterSection));
                    }
                    HANDLES(LeaveCriticalSection(&DispachChangeNotifCS));

                    const char* path = pathStorage.c_str(); // owned until every subscriber callback returns
                    if (ok) // distribute a notification about the change on 'path' with 'includingSubdirs'
                    {
                        // send the message to all loaded plugins
                        Plugins.AcceptChangeOnPathNotification(path, includingSubdirs);

                        BOOL notifiedLeft = FALSE;
                        BOOL notifiedRight = FALSE;

                        CFilesWindow* nonActivePanel = GetNonActivePanel();
                        if (nonActivePanel != NULL) // non-active panel first (due to timestamps of subdirectory changes on NTFS)
                        {
                            CPanelSide side = nonActivePanel->GetPanelSide();
                            if (side == cpsLeft)
                            {
                                notifiedLeft = TRUE;
                                TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(cpsLeft);
                                for (int i = 0; i < tabs.Count; i++)
                                {
                                    CFilesWindow* panel = tabs[i];
                                    if (panel != NULL)
                                        panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                                }
                            }
                            else if (side == cpsRight)
                            {
                                notifiedRight = TRUE;
                                TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(cpsRight);
                                for (int i = 0; i < tabs.Count; i++)
                                {
                                    CFilesWindow* panel = tabs[i];
                                    if (panel != NULL)
                                        panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                                }
                            }
                        }

                        CFilesWindow* activePanel = GetActivePanel();
                        if (activePanel != NULL) // then the active panel
                        {
                            CPanelSide side = activePanel->GetPanelSide();
                            if (side == cpsLeft)
                            {
                                if (!notifiedLeft)
                                {
                                    notifiedLeft = TRUE;
                                    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(cpsLeft);
                                    for (int i = 0; i < tabs.Count; i++)
                                    {
                                        CFilesWindow* panel = tabs[i];
                                        if (panel != NULL)
                                            panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                                    }
                                }
                            }
                            else if (side == cpsRight)
                            {
                                if (!notifiedRight)
                                {
                                    notifiedRight = TRUE;
                                    TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(cpsRight);
                                    for (int i = 0; i < tabs.Count; i++)
                                    {
                                        CFilesWindow* panel = tabs[i];
                                        if (panel != NULL)
                                            panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                                    }
                                }
                            }
                        }

                        if (!notifiedLeft)
                        {
                            TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(cpsLeft);
                            for (int i = 0; i < tabs.Count; i++)
                            {
                                CFilesWindow* panel = tabs[i];
                                if (panel != NULL)
                                    panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                            }
                        }

                        if (!notifiedRight)
                        {
                            TIndirectArray<CFilesWindow>& tabs = GetPanelTabs(cpsRight);
                            for (int i = 0; i < tabs.Count; i++)
                            {
                                CFilesWindow* panel = tabs[i];
                                if (panel != NULL)
                                    panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                            }
                        }

                        for (int i = 0; i < GetDetachedTabCount(); ++i)
                        {
                            CFilesWindow* panel = GetDetachedTabAt(i);
                            if (panel != NULL)
                                panel->AcceptChangeOnPathNotification(path, includingSubdirs);
                        }

                        if (DetachedFSList->Count > 0)
                        {
                            // for better input/output optimization with plugins, the EnterPlugin/LeavePlugin section
                            // is exported here (not inside the interface encapsulation)
                            EnterPlugin();
                            int i;
                            for (i = 0; i < DetachedFSList->Count; i++)
                            {
                                CPluginFSInterfaceEncapsulation* fs = DetachedFSList->At(i);
                                fs->AcceptChangeOnPathNotification(fs->GetPluginFSName(), path, includingSubdirs);
                            }
                            LeavePlugin();
                        }

                        // The active-panel tree view caches directory children once they are
                        // expanded.  Force-refresh the visible path after filesystem change
                        // notifications so created, moved, renamed, and deleted folders do
                        // not leave stale tree nodes behind.
                        if (Configuration.TreeViewVisible && LeftPanel != NULL)
                            LeftPanel->RefreshTreeView(TRUE);
                    }
                    else
                        break; // end of loop
                }
            }
        }
        return 0;
    }

    case WM_USER_DISPACHCFGCHANGE:
    {
        // broadcast a message about configuration changes to the plugins
        Plugins.Event(PLUGINEVENT_CONFIGURATIONCHANGED, 0);
        return 0;
    }

    case WM_USER_TBCHANGED:
    {
        HWND hToolBar = (HWND)wParam;
        if (TopToolBar != NULL && hToolBar == TopToolBar->HWindow)
        {
            TopToolBar->Save(Configuration.TopToolBar, sizeof(Configuration.TopToolBar));
        }
        if (MiddleToolBar != NULL && hToolBar == MiddleToolBar->HWindow)
        {
            MiddleToolBar->Save(Configuration.MiddleToolBar, sizeof(Configuration.MiddleToolBar));
        }
        if (LeftPanel->DirectoryLine->ToolBar != NULL && hToolBar == LeftPanel->DirectoryLine->ToolBar->HWindow)
        {
            LeftPanel->DirectoryLine->LayoutWindow();
            LeftPanel->DirectoryLine->ToolBar->Save(Configuration.LeftToolBar, sizeof(Configuration.LeftToolBar));
            ReloadPanelToolBars(cpsLeft, hToolBar);
        }
        if (RightPanel->DirectoryLine->ToolBar != NULL && hToolBar == RightPanel->DirectoryLine->ToolBar->HWindow)
        {
            RightPanel->DirectoryLine->LayoutWindow();
            RightPanel->DirectoryLine->ToolBar->Save(Configuration.RightToolBar, sizeof(Configuration.RightToolBar));
            ReloadPanelToolBars(cpsRight, hToolBar);
        }
        return FALSE; // we have no buttons
    }

    case WM_USER_TBENUMBUTTON2:
    {
        HWND hToolBar = (HWND)wParam;
        // we forward it to our toolbar
        if (TopToolBar != NULL && hToolBar == TopToolBar->HWindow)
            return TopToolBar->OnEnumButton(lParam);
        if (MiddleToolBar != NULL && hToolBar == MiddleToolBar->HWindow)
            return MiddleToolBar->OnEnumButton(lParam);
        if (LeftPanel->DirectoryLine->ToolBar != NULL && hToolBar == LeftPanel->DirectoryLine->ToolBar->HWindow)
            return LeftPanel->DirectoryLine->ToolBar->OnEnumButton(lParam);
        if (RightPanel->DirectoryLine->ToolBar != NULL && hToolBar == RightPanel->DirectoryLine->ToolBar->HWindow)
            return RightPanel->DirectoryLine->ToolBar->OnEnumButton(lParam);
        return FALSE; // we have no buttons
    }

    case WM_USER_TBRESET:
    {
        HWND hToolBar = (HWND)wParam;
        // forward to our toolbar
        if (TopToolBar != NULL && hToolBar == TopToolBar->HWindow)
            TopToolBar->OnReset();
        if (MiddleToolBar != NULL && hToolBar == MiddleToolBar->HWindow)
            MiddleToolBar->OnReset();
        if (LeftPanel->DirectoryLine->ToolBar != NULL && hToolBar == LeftPanel->DirectoryLine->ToolBar->HWindow)
            LeftPanel->DirectoryLine->ToolBar->OnReset();
        if (RightPanel->DirectoryLine->ToolBar != NULL && hToolBar == RightPanel->DirectoryLine->ToolBar->HWindow)
            RightPanel->DirectoryLine->ToolBar->OnReset();
        return FALSE; // we have no buttons
    }

    case WM_USER_TBGETTOOLTIP:
    {
        HWND hToolBar = (HWND)wParam;
        // we forward it to our toolbar
        if (TopToolBar != NULL && hToolBar == TopToolBar->HWindow)
            TopToolBar->OnGetToolTip(lParam);
        if (MiddleToolBar != NULL && hToolBar == MiddleToolBar->HWindow)
            MiddleToolBar->OnGetToolTip(lParam);
        if (PluginsBar != NULL && hToolBar == PluginsBar->HWindow)
            PluginsBar->OnGetToolTip(lParam);
        if (ExtensionBar != NULL && hToolBar == ExtensionBar->HWindow)
            ExtensionBar->OnGetToolTip(lParam);
        if (UMToolBar != NULL && hToolBar == UMToolBar->HWindow)
            UMToolBar->OnGetToolTip(lParam);
        if (HPToolBar != NULL && hToolBar == HPToolBar->HWindow)
            HPToolBar->OnGetToolTip(lParam);
        if (DriveBar != NULL && hToolBar == DriveBar->HWindow)
            DriveBar->OnGetToolTip(lParam);
        if (DriveBar2 != NULL && hToolBar == DriveBar2->HWindow)
            DriveBar2->OnGetToolTip(lParam);
        if (LeftPanel->DirectoryLine->ToolBar != NULL && hToolBar == LeftPanel->DirectoryLine->ToolBar->HWindow)
            LeftPanel->DirectoryLine->ToolBar->OnGetToolTip(lParam);
        if (RightPanel->DirectoryLine->ToolBar != NULL && hToolBar == RightPanel->DirectoryLine->ToolBar->HWindow)
            RightPanel->DirectoryLine->ToolBar->OnGetToolTip(lParam);
        if (BottomToolBar != NULL && hToolBar == BottomToolBar->HWindow)
            BottomToolBar->OnGetToolTip(lParam);
        return FALSE; // we have no buttons
    }

    case WM_USER_TBENDADJUST:
    {
        // some toolbar was configured - force an update
        IdleForceRefresh = TRUE;
        IdleRefreshStates = TRUE;
        return 0;
    }

    case WM_USER_LEAVEMENULOOP2:
    {
        // this message arrives after the command, so any New menu command has already been processed
        if (ContextMenuNew != NULL)
            ContextMenuNew->Release();
        return 0;
    }

    case WM_USER_UNINITMENUPOPUP:
    {
        CMenuPopup* popup = (CMenuPopup*)(CGUIMenuPopupAbstract*)wParam;
        WORD popupID = HIWORD(lParam);

        switch (popupID)
        {
        case CML_OPTIONS_PLUGINS:
        case CML_HELP_ABOUTPLUGINS:
        case CML_PLUGINS:
        case CML_PLUGINS_SUBMENU:
        case CML_FILES_VIEWWITH:
        {
            HIMAGELIST hIcons = popup->GetImageList();
            if (hIcons != NULL)
            {
                popup->SetImageList(NULL); // just to be safe, so the popup doesn't own an invalid handle
                ImageList_Destroy(hIcons);
            }
            hIcons = popup->GetHotImageList();
            if (hIcons != NULL)
            {
                popup->SetHotImageList(NULL); // just to be safe, so the popup doesn't own an invalid handle
                ImageList_Destroy(hIcons);
            }
            if (popupID == CML_PLUGINS) // closing the Plugins menu; dynamic icons can be freed (they are rebuilt before each next menu opening)
                Plugins.ReleasePluginDynMenuIcons();
            break;
        }

        case CML_EXTENSIONS:
        {
            HIMAGELIST images = popup->GetImageList();
            HIMAGELIST hotImages = popup->GetHotImageList();
            popup->SetImageList(HGrayToolBarImageList, TRUE);
            popup->SetHotImageList(HHotToolBarImageList, TRUE);
            if (images != hotImages)
                DestroyOwnedMenuImageList(hotImages);
            DestroyOwnedMenuImageList(images);
            break;
        }

        case CML_FILES_NEW:
        {
            popup->SetTemplateMenu(NULL);
            EndStopRefresh(); // closed in WM_USER_UNINITMENUPOPUP/WM_USER_INITMENUPOPUP
            break;
        }

        case CML_HELP:
        {
            int pos = popup->FindItemPosition(CM_HELP_CHECKUPDATES);
            if (pos > 0)
            {
                int end = pos + 1;
                const int pluginPos = popup->FindItemPosition(CM_HELP_PLUGINUPDATES);
                if (pluginPos > end)
                    end = pluginPos;
                for (int newsId = CM_HELP_NEWSLETTER_MIN; newsId <= CM_HELP_NEWSLETTER_MAX; ++newsId)
                {
                    const int newsPos = popup->FindItemPosition(newsId);
                    if (newsPos > end)
                        end = newsPos;
                }
                popup->RemoveItemsRange(pos - 1, end);
            }
            break;
        }
        }
        return 0;
    }

    case WM_USER_INITMENUPOPUP:
    {
        CMenuPopup* popup = (CMenuPopup*)(CGUIMenuPopupAbstract*)wParam;
        WORD popupID = HIWORD(lParam);

        switch (popupID)
        {
        case CML_LEFT:
        case CML_RIGHT:
        {
            BOOL left = popupID == CML_LEFT;
            CFilesWindow* branchPanel = left ? LeftPanel : RightPanel;
            popup->CheckItem(left ? CM_LEFT_BRANCHVIEW : CM_RIGHT_BRANCHVIEW, FALSE, branchPanel->IsBranchView());
            popup->EnableItem(left ? CM_LEFT_BRANCHVIEW : CM_RIGHT_BRANCHVIEW, FALSE,
                branchPanel->Is(ptDisk));


            popup->CheckItem(left ? CM_LCHANGEFILTER : CM_RCHANGEFILTER, FALSE,
                             (left ? LeftPanel : RightPanel)->FilterEnabled);

            popup->EnableItem(left ? CM_LEFTZOOMPANEL : CM_RIGHTZOOMPANEL,
                              FALSE,
                              !DetachedPanels);

            if (!left)
            {
                MENU_ITEM_INFO mii;
                mii.Mask = MENU_MASK_TYPE | MENU_MASK_STATE;
                mii.Type = MENU_TYPE_STRING | MENU_TYPE_RADIOCHECK;
                mii.State = DetachedPanels ? MENU_STATE_CHECKED : 0;
                popup->SetItemInfo(CM_DETACHPANELS, FALSE, &mii);
            }

            DWORD firstID = left ? CML_LEFT_VIEWS1 : CML_RIGHT_VIEWS1;
            DWORD lastID = left ? CML_LEFT_VIEWS2 : CML_RIGHT_VIEWS2;
            // find the separator above and below the views
            int firstIndex = popup->FindItemPosition(firstID);
            int lastIndex = popup->FindItemPosition(lastID);
            if (firstIndex == -1 || lastIndex == -1)
            {
                TRACE_E("Requested items were not found");
            }
            else
            {
                // remove the current contents
                if (firstIndex + 1 < lastIndex - 1)
                    popup->RemoveItemsRange(firstIndex + 1, lastIndex - 1);

                // populate the list of views
                FillViewModeMenu(popup, firstIndex + 1, left ? 1 : 2);
            }
            break;
        }

        case CML_LEFT_GO:
        case CML_RIGHT_GO:
        {
            ApplyBackspaceMenuShortcut(popup,
                                       popupID == CML_LEFT_GO ? CM_LPARENTDIR : CM_RPARENTDIR,
                                       popupID == CML_LEFT_GO ? CM_LBACK : CM_RBACK);

            static int GO_ITEMS_COUNT = -1;

            int count = popup->GetItemCount();
            if (GO_ITEMS_COUNT == -1)
                GO_ITEMS_COUNT = count;

            if (count > GO_ITEMS_COUNT)
            {
                // remove the existing contents
                popup->RemoveItemsRange(GO_ITEMS_COUNT, count - 1);
            }

            // append hot paths, if any exist
            DWORD firstID = popupID == CML_LEFT_GO ? CM_LEFTHOTPATH_MIN : CM_RIGHTHOTPATH_MIN;
            HotPaths.FillHotPathsMenu(popup, firstID, FALSE, FALSE, FALSE, TRUE);

            // append directory history, at most 10 items
            firstID = popupID == CML_LEFT_GO ? CM_LEFTHISTORYPATH_MIN : CM_RIGHTHISTORYPATH_MIN;
            CFilesWindow* targetPanel = (popupID == CML_LEFT_GO) ? LeftPanel : RightPanel;
            CPathHistory* history = GetDirHistory(targetPanel, FALSE);
            if (history != NULL)
                history->FillHistoryPopupMenu(popup, firstID, 10, TRUE);
            break;
        }

        case CML_LEFT_VISIBLE:
        {
            popup->CheckItem(CM_LEFTDIRLINE, FALSE, LeftPanel->DirectoryLine->HWindow != NULL);
            popup->EnableItem(CM_LEFTHEADER, FALSE, LeftPanel->GetViewMode() == vmDetailed);
            popup->CheckItem(CM_LEFTHEADER, FALSE, LeftPanel->GetViewMode() == vmDetailed && LeftPanel->HeaderLineVisible);
            popup->CheckItem(CM_LEFTSTATUS, FALSE, LeftPanel->StatusLine->HWindow != NULL);
            break;
        }

        case CML_RIGHT_VISIBLE:
        {
            popup->CheckItem(CM_RIGHTDIRLINE, FALSE, RightPanel->DirectoryLine->HWindow != NULL);
            popup->EnableItem(CM_RIGHTHEADER, FALSE, RightPanel->GetViewMode() == vmDetailed);
            popup->CheckItem(CM_RIGHTHEADER, FALSE, RightPanel->GetViewMode() == vmDetailed && RightPanel->HeaderLineVisible);
            popup->CheckItem(CM_RIGHTSTATUS, FALSE, RightPanel->StatusLine->HWindow != NULL);
            break;
        }

        case CML_LEFT_SORTBY:
        case CML_RIGHT_SORTBY:
        {
            BOOL left = popupID == CML_LEFT_SORTBY;
            CFilesWindow* targetPanel = left ? LeftPanel : RightPanel;
            if (IsDetachedTabActive() && DetachedTabOriginalSide == (left ? cpsLeft : cpsRight))
                targetPanel = GetActivePanel();
            targetPanel->FillSortByMenu(popup);
            break;
        }

        case CML_FILES:
        {
            CFilesWindow* branchPanel = GetActivePanel();
            popup->EnableItem(CM_BRANCH_OPENPARENT, FALSE, branchPanel != NULL && branchPanel->IsBranchView() && branchPanel->Files->Count > 0);
            popup->EnableItem(CM_BRANCH_STOP, FALSE, branchPanel != NULL && branchPanel->IsBranchViewScanning());

            break;
        }

        case CML_EDIT:
        {
            // If this is a "change directory" paste operation, show it in the Paste item
            char text[220];
            char tail[50];
            tail[0] = 0;

            strcpy(text, LoadStr(IDS_MENU_EDIT_PASTE));

            CFilesWindow* activePanel = GetActivePanel();
            BOOL activePanelIsDisk = (activePanel != NULL && activePanel->Is(ptDisk));
            if (EnablerPastePath &&
                (!activePanelIsDisk || !EnablerPasteFiles) && // PasteFiles has higher priority
                !EnablerPasteFilesToArcOrFS)                  // PasteFilesToArcOrFS has higher priority
            {
                char* p = strrchr(text, '\t');
                if (p != NULL)
                    strcpy(tail, p);
                else
                    p = text + strlen(text);

                sprintf(p, " (%s)%s", LoadStr(IDS_PASTE_CHANGE_DIRECTORY), tail);
            }

            MENU_ITEM_INFO mii;
            mii.Mask = MENU_MASK_STRING;
            mii.String = text;
            popup->SetItemInfo(CM_CLIPPASTE, FALSE, &mii);
            break;
        }

        case CML_FILES_NEW:
        {
            CFilesWindow* activePanel = GetActivePanel();
            if (activePanel == NULL)
                break;
            BeginStopRefresh(); // we close in WM_USER_UNINITMENUPOPUP/CML_FILES_NEW,
                                // which is guaranteed to pair with this entry

            // if the menu does not exist, let it be created
            if ((!ContextMenuNew->MenuIsAssigned()) && activePanel->Is(ptDisk) &&
                activePanel->CheckPath(FALSE) == ERROR_SUCCESS)
                GetNewOrBackgroundMenu(HWindow, activePanel->GetPath(), ContextMenuNew, CM_NEWMENU_MIN, CM_NEWMENU_MAX, FALSE);

            // if the menu exists, build our menu based on it
            if (ContextMenuNew->MenuIsAssigned())
                popup->SetTemplateMenu(ContextMenuNew->GetMenu());
            else
            {
                // otherwise insert a message that the New menu is unavailable
                popup->RemoveAllItems();
                MENU_ITEM_INFO mii;
                mii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_STATE;
                mii.Type = MENU_TYPE_STRING;
                mii.String = LoadStr(IDS_NEWISNOTAVAILABLE);
                mii.State = MENU_STATE_GRAYED;
                popup->InsertItem(0, TRUE, &mii);
            }
            break;
        }

        case CML_FILES_VIEWWITH:
        {
            CFilesWindow* activePanel = GetActivePanel();
            if (activePanel == NULL)
                break;

            HIMAGELIST hIcons = Plugins.CreateIconsList(FALSE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow); // the image list will be destroyed in WM_USER_UNINITMENUPOPUP
            HIMAGELIST hIconsGray = Plugins.CreateIconsList(TRUE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow);
            popup->SetImageList(hIconsGray);
            popup->SetHotImageList(hIcons);

            activePanel->FillViewWithMenu(popup);
            break;
        }

        case CML_FILES_EDITWITH:
        {
            CFilesWindow* activePanel = GetActivePanel();
            if (activePanel == NULL)
                break;
            activePanel->FillEditWithMenu(popup);
            break;
        }

        case CML_COMMANDS_USERMENU:
        {
            popup->RemoveAllItems();
            FillUserMenu(popup); // expanding the user menu here is handled via WM_USER_ENTERMENULOOP/WM_USER_LEAVEMENULOOP (UserMenuIconBkgndReader.BeginUserMenuIconsInUse / EndUserMenuIconsInUse)
            break;
        }

        case CML_PLUGINS:
        {
            // initialize the Plugins menu
            HIMAGELIST hIcons = Plugins.CreateIconsList(FALSE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow); // the image list will be destroyed in WM_USER_UNINITMENUPOPUP
            HIMAGELIST hIconsGray = Plugins.CreateIconsList(TRUE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow);
            popup->SetImageList(hIconsGray);
            popup->SetHotImageList(hIcons);

            Plugins.InitMenuItems(HWindow, popup);
            popup->AssignHotKeys();
            break;
        }

        case CML_EXTENSIONS:
        {
            HWND parent = GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow;
            FillExtensionsMenu(parent, popup);
            break;
        }

        case CML_PLUGINS_SUBMENU:
        {
            // initialize a submenu of one of the plugins
            Plugins.InitSubMenuItems(HWindow, popup);
            break;
        }

        case CML_OPTIONS:
        {
            popup->CheckItem(CM_ALWAYSONTOP, FALSE, Configuration.AlwaysOnTop);
            popup->CheckItem(CM_DETACHPANELS, FALSE, DetachedPanels);
            break;
        }

        case CML_OPTIONS_PLUGINS:
        {
            popup->RemoveAllItems();

            HIMAGELIST hIcons = Plugins.CreateIconsList(FALSE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow); // the image list will be destroyed in WM_USER_UNINITMENUPOPUP
            HIMAGELIST hIconsGray = Plugins.CreateIconsList(TRUE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow);
            popup->SetImageList(hIconsGray);
            popup->SetHotImageList(hIcons);
            // we want only plugins with configuration options
            if (Plugins.AddNamesToMenu(popup, CM_PLUGINCFG_MIN, CM_PLUGINCFG_MAX - CM_PLUGINCFG_MIN, TRUE))
                popup->AssignHotKeys();
            break;
        }

        case CML_OPTIONS_VISIBLE:
        {
            popup->CheckItem(CM_TOGGLETOPTOOLBAR, FALSE, TopToolBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEPLUGINSBAR, FALSE, PluginsBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEEXTENSIONBAR, FALSE, ExtensionBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEMIDDLETOOLBAR, FALSE, MiddleToolBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEUSERMENUTOOLBAR, FALSE, UMToolBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEHOTPATHSBAR, FALSE, HPToolBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEDRIVEBAR, FALSE, DriveBar->HWindow != NULL && DriveBar2->HWindow == NULL);
            popup->CheckItem(CM_TOGGLEDRIVEBAR2, FALSE, DriveBar2->HWindow != NULL);
            popup->CheckItem(CM_TOGGLEPANELTABS, FALSE, Configuration.UsePanelTabs != 0);
            popup->CheckItem(CM_TOGGLEEDITLINE, FALSE, EditPermanentVisible);
            popup->CheckItem(CM_TOGGLEBOTTOMTOOLBAR, FALSE, BottomToolBar->HWindow != NULL);
            popup->CheckItem(CM_TOGGLETREEVIEW, FALSE, Configuration.TreeViewVisible);
            popup->CheckItem(CM_TOGGLE_UMLABELS, FALSE, Configuration.UserMenuToolbarLabels);
            popup->CheckItem(CM_TOGGLE_GRIPS, FALSE, !Configuration.GripsVisible);
            break;
        }

        case CML_HELP_ABOUTPLUGINS:
        {
            popup->RemoveAllItems();

            HIMAGELIST hIcons = Plugins.CreateIconsList(FALSE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow); // the image list will be destroyed in WM_USER_UNINITMENUPOPUP
            HIMAGELIST hIconsGray = Plugins.CreateIconsList(TRUE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow);
            popup->SetImageList(hIconsGray);
            popup->SetHotImageList(hIcons);
            // we want all plugins
            if (Plugins.AddNamesToMenu(popup, CM_PLUGINABOUT_MIN, CM_PLUGINABOUT_MAX - CM_PLUGINABOUT_MIN, FALSE))
                popup->AssignHotKeys();
            break;
        }

        case CML_HELP:
        {
            int samandarinIndex;
            if (Plugins.FindDLL("samandarin\\samandarin.spl", samandarinIndex))
            {
                CPluginData* samandarin = Plugins.Get(samandarinIndex);
                if (samandarin != NULL && samandarin->GetLoaded())
                {
                    int taskListIndex = popup->FindItemPosition(CM_TASKLIST);
                    if (taskListIndex >= 0)
                    {
                        MENU_ITEM_INFO mii;
                        mii.Mask = MENU_MASK_TYPE;
                        mii.Type = MENU_TYPE_SEPARATOR;
                        popup->InsertItem(taskListIndex + 1, TRUE, &mii);

                        mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING;
                        mii.Type = MENU_TYPE_STRING;
                        mii.ID = CM_HELP_CHECKUPDATES;
                        mii.String = LoadStr(IDS_MENU_HELP_CHECKUPDATES);
                        popup->InsertItem(taskListIndex + 2, TRUE, &mii);

                        mii.ID = CM_HELP_PLUGINUPDATES;
                        mii.String = LoadStr(IDS_MENU_HELP_PLUGINUPDATES);
                        popup->InsertItem(taskListIndex + 3, TRUE, &mii);

                        const int newsletterCount = QuerySamandarinNewsletterItems(samandarin);
                        int insertAt = taskListIndex + 4;
                        BOOL separator = FALSE;
                        char newsletterTitle[768];
                        for (int index = 0; index < newsletterCount; ++index)
                        {
                            const wchar_t* title = SamandarinNewsletterTitles +
                                                   index * kSamandarinNewsletterTitleCapacity;
                            if (title[0] == 0)
                                continue;
                            if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, title, -1, newsletterTitle,
                                                    static_cast<int>(sizeof(newsletterTitle)), NULL, NULL) <= 1)
                                continue;
                            if (!separator)
                            {
                                mii.Mask = MENU_MASK_TYPE;
                                mii.Type = MENU_TYPE_SEPARATOR;
                                popup->InsertItem(insertAt, TRUE, &mii);
                                ++insertAt;
                                separator = TRUE;
                            }
                            mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING;
                            mii.Type = MENU_TYPE_STRING;
                            mii.ID = CM_HELP_NEWSLETTER_MIN + index;
                            mii.String = newsletterTitle;
                            popup->InsertItem(insertAt, TRUE, &mii);
                            ++insertAt;
                        }
                    }
                }
            }
            break;
        }
        }
        return 0;
    }

    case WM_INITMENUPOPUP: // note: similar code is also in CFilesBox
    case WM_DRAWITEM:
    case WM_MEASUREITEM:
    case WM_MENUCHAR:
    {
        LRESULT plResult = 0;
        if (ContextMenuChngDrv != NULL)
        {
            // if the user right-clicks HotPath in the ChangeDrive menu, it comes here
            CALL_STACK_MESSAGE1("CMainWindow::WindowProc::ContextMenuChngDrv");
            SafeHandleMenuChngDrvMsg2(uMsg, wParam, lParam, &plResult);
        }
        if (ContextMenuNew != NULL && ContextMenuNew->MenuIsAssigned())
        {
            CALL_STACK_MESSAGE1("CMainWindow::WindowProc::SafeHandleMenuMsg2");
            SafeHandleMenuNewMsg2(uMsg, wParam, lParam, &plResult);
        }
        return plResult;
    }

    case WM_CONTEXTMENU:
    {
        if (HasLockedUI())
            break;
        if (!DragMode)
        {
            OnWmContextMenu((HWND)wParam, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        }
        break;
    }

    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
    {
        if (HasLockedUI())
            break;

        POINT p;
        p.x = (short)LOWORD(lParam);
        p.y = (short)HIWORD(lParam);

        RECT r;
        GetSplitRect(r);

        if (PtInRect(&r, p))
        {
            if (uMsg == WM_LBUTTONDOWN) // click -> start dragging
            {
                UpdateWindow(HWindow);        // if Salamander is underneath, repaint all windows
                MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit
                BeginStopIconRepaint();       // we do not want any icon repaints
                if (!DragFullWindows)
                    BeginStopStatusbarRepaint(); // skip throbber repaints when dragging the XOR split bar

                DragMode = TRUE;
                DragAnchorX = p.x - r.left;
                SetCapture(HWindow);

                HWND toolTip = CreateWindowEx(0,
                                              TOOLTIPS_CLASS,
                                              NULL,
                                              TTS_ALWAYSTIP | TTS_NOPREFIX,
                                              CW_USEDEFAULT,
                                              CW_USEDEFAULT,
                                              CW_USEDEFAULT,
                                              CW_USEDEFAULT,
                                              NULL,
                                              NULL,
                                              HInstance,
                                              NULL);
                ToolTipWindow.AttachToWindow(toolTip);
                ToolTipWindow.SetToolWindow(HWindow);
                TOOLINFO ti;
                ti.cbSize = sizeof(TOOLINFO);
                ti.uFlags = TTF_SUBCLASS | TTF_ABSOLUTE | TTF_TRACK;
                ti.hwnd = HWindow;
                ti.uId = 1;
                GetClientRect(HWindow, &ti.rect);
                ti.hinst = HInstance;
                ti.lpszText = LPSTR_TEXTCALLBACK;
                SendMessage(ToolTipWindow.HWindow, TTM_ADDTOOL, 0, (LPARAM)&ti);

                int splitWidth = MainWindow->GetSplitBarWidth();
                DragSplitPosition = SplitPosition;
                POINT mp;
                GetCursorPos(&mp);
                POINT p2;
                p2.x = r.left;
                p2.y = 0;
                ClientToScreen(HWindow, &p2);
                mp.x = p2.x;
                SendMessage(ToolTipWindow.HWindow, TTM_TRACKPOSITION, 0, (LPARAM)(DWORD)MAKELONG(mp.x + splitWidth + 2, mp.y + 10));
                SendMessage(ToolTipWindow.HWindow, TTM_TRACKACTIVATE, TRUE, (LPARAM)&ti);

                GetWindowSplitRect(r);
                DragSplitX = p.x - DragAnchorX;
                DrawSplitLine(HWindow, DragSplitX, -1, r);
                return 0;
            }
            if (uMsg == WM_LBUTTONDBLCLK)
            {
                double targetSplitPosition = GetVisiblePanesCenteredSplitPosition();

                if (fabs(SplitPosition - targetSplitPosition) > 0.0001)
                {
                    KeepSplitPositionCenteredOnVisiblePanes = TRUE;
                    PanelZoomedState = 0;
                    SplitPosition = targetSplitPosition;
                    LayoutWindows();
                    FocusPanel(GetActivePanel());
                }
                else
                    KeepSplitPositionCenteredOnVisiblePanes = TRUE;
                return 0;
            }
        }
        break;
    }

    case WM_MOUSEMOVE:
    {
        if (HasLockedUI())
            break;
        if (DragMode && (wParam & MK_LBUTTON))
        {
            int x = (short)LOWORD(lParam);
            RECT r;
            GetWindowSplitRect(r);

            int splitWidth = MainWindow->GetSplitBarWidth();
            int treeReservedWidth = 0;
            if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
            {
                if (LeftPanel->TreeViewAutoHide)
                {
                    treeReservedWidth = LeftPanel->GetTreeViewHeaderHeight();
                    if (LeftTabWindow != NULL)
                        treeReservedWidth = LeftTabWindow->GetNeededHeight();
                }
                else
                    treeReservedWidth = LeftPanel->GetTreeViewWidth(WindowWidth) + 4;
            }

            int panelsSplitWidth = WindowWidth - 2 - splitWidth - treeReservedWidth;
            if (panelsSplitWidth < 0)
                panelsSplitWidth = 0;

            // Stopper at the center of the two file panels. Tree View is a
            // separate reservation on the left and must not affect the stored
            // panel ratio.
            int leftWidth = x - DragAnchorX - 1 - treeReservedWidth;
            double splitPosition = panelsSplitWidth > 0 ? (double)(leftWidth + 1) / (panelsSplitWidth + 1) : 0.5;

            if (splitPosition >= 0.49 && splitPosition <= 0.51)
            {
                splitPosition = 0.5;
                leftWidth = (int)((panelsSplitWidth + 1) * splitPosition) - 1;
            }

            if (splitPosition < 0)
                splitPosition = 0;
            if (splitPosition > 1)
                splitPosition = 1;

            if (leftWidth < MIN_WIN_WIDTH)
                leftWidth = MIN_WIN_WIDTH;
            int rightWidth = panelsSplitWidth - leftWidth;
            if (rightWidth < MIN_WIN_WIDTH)
            {
                rightWidth = MIN_WIN_WIDTH;
                leftWidth = panelsSplitWidth - rightWidth;
            }
            if (leftWidth < 0)
                leftWidth = 0;
            splitPosition = panelsSplitWidth > 0 ? (double)(leftWidth + 1) / (panelsSplitWidth + 1) : 0.5;
            if (splitPosition < 0)
                splitPosition = 0;
            if (splitPosition > 1)
                splitPosition = 1;
            int splitX = 1 + treeReservedWidth + leftWidth;

            TOOLINFO ti;
            ti.cbSize = sizeof(TOOLINFO);
            ti.uFlags = 0;
            ti.hwnd = HWindow;
            ti.uId = 1;
            GetClientRect(HWindow, &ti.rect);

            DragSplitPosition = splitPosition;

            POINT p;
            GetCursorPos(&p);
            POINT p2;
            p2.x = splitX;
            p2.y = 0;
            ClientToScreen(HWindow, &p2);
            p.x = p2.x;
            SendMessage(ToolTipWindow.HWindow, TTM_TRACKPOSITION, 0, (LPARAM)(DWORD)MAKELONG(p.x + splitWidth + 2, p.y + 10));
            UpdateWindow(HWindow);

            if (DragFullWindows)
            {
                if (DragSplitX != splitX)
                {
                    DragSplitX = splitX;
                    KeepSplitPositionCenteredOnVisiblePanes = FALSE;
                    PanelZoomedState = 0;
                    SplitPosition = DragSplitPosition;
                    LayoutWindows();
                }
            }
            else
            {
                DrawSplitLine(HWindow, splitX, DragSplitX, r);
                DragSplitX = splitX;
            }

            //        ti.hinst = HInstance;
            //        ti.lpszText = LPSTR_TEXTCALLBACK;
            //        SendMessage(ToolTipWindow.HWindow, TTM_UPDATETIPTEXT, 0, (LPARAM)&ti);
        }
        break;
    }

    case WM_CANCELMODE:
    case WM_LBUTTONUP:
    {
        if (HasLockedUI())
            break;
        if (DragMode)
        {
            RECT r;
            GetClientRect(HWindow, &r);
            RECT r2;
            GetSplitRect(r2);
            r2.left = r.left;
            r2.right = r.right;
            DrawSplitLine(HWindow, -1, DragSplitX, r2);
            SendMessage(ToolTipWindow.HWindow, TTM_ACTIVATE, FALSE, 0);
            DestroyWindow(ToolTipWindow.HWindow); // just detaches the tooltip from the control
            if (uMsg == WM_LBUTTONUP)
            {
                // accept the position only when the drag finishes legally
                //          int splitWidth = MainWindow->GetSplitBarWidth();
                //          SplitPosition = (double)DragSplitX / (WindowWidth - splitWidth);
                KeepSplitPositionCenteredOnVisiblePanes = FALSE;
                PanelZoomedState = 0;
                SplitPosition = DragSplitPosition;
                LayoutWindows();
            }
            DragMode = FALSE;
            ReleaseCapture();
            FocusPanel(GetActivePanel());
            EndStopIconRepaint(TRUE); // resume icon repainting and repaint them now
            if (!DragFullWindows)
                EndStopStatusbarRepaint(); // resume throbber repaints when dragging the XOR split bar
            return 0;
        }
        break;
    }

    case WM_NOTIFY:
    {
        if (!Created)
            break;
        if (HasLockedUI())
            break;
        LPNMHDR lphdr = (LPNMHDR)lParam;
        if (LeftTabWindow != NULL)
        {
            LRESULT notifyResult;
            if (LeftTabWindow->HandleNotify(lphdr, notifyResult))
                return notifyResult;
        }
        if (RightTabWindow != NULL)
        {
            LRESULT notifyResult;
            if (RightTabWindow->HandleNotify(lphdr, notifyResult))
                return notifyResult;
        }

        // Handle treeview notifications (treeview is now a child of the main window).
        // The visible tree belongs to the currently selected left tab, but hidden
        // tabs can still send cleanup notifications while their stale tree window
        // is being destroyed.  Resolve the owner by HWND so those notifications
        // are not ignored.
        CFilesWindow* treePanel = NULL;
        if (lphdr != NULL)
        {
            for (int sideIndex = 0; sideIndex < 2 && treePanel == NULL; ++sideIndex)
            {
                CPanelSide treeSide = sideIndex == 0 ? cpsLeft : cpsRight;
                TIndirectArray<CFilesWindow>& treeTabs = GetPanelTabs(treeSide);
                for (int i = 0; i < treeTabs.Count; i++)
                {
                    if (treeTabs[i] != NULL &&
                        (lphdr->hwndFrom == treeTabs[i]->HTreeView ||
                         lphdr->hwndFrom == treeTabs[i]->HTreeHeader ||
                         lphdr->hwndFrom == treeTabs[i]->HTreeSplit))
                    {
                        treePanel = treeTabs[i];
                        break;
                    }
                }
            }
        }
        if (treePanel != NULL)
        {
            if (lphdr->code == TVN_DELETEITEMA || lphdr->code == TVN_DELETEITEMW)
            {
                LPNMTREEVIEW pnmtv = (LPNMTREEVIEW)lParam;
                if (pnmtv->itemOld.lParam != 0)
                {
                    CTreeViewNodeData* itemData = (CTreeViewNodeData*)pnmtv->itemOld.lParam;
                    free(itemData->FullPath);
                    free(itemData->FocusPath);
                    free(itemData->FocusName);
                    free(itemData);
                }
                return 0;
            }

            if (treePanel->TreeViewDisableNotify)
                return 0;

            switch (lphdr->code)
            {
            case NM_CUSTOMDRAW:
            {
                LPNMTVCUSTOMDRAW pnmcd = (LPNMTVCUSTOMDRAW)lParam;
                if (pnmcd->nmcd.dwDrawStage == CDDS_PREPAINT)
                    return CDRF_NOTIFYITEMDRAW;

                if (pnmcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
                {
                    BOOL focused = (pnmcd->nmcd.uItemState & CDIS_SELECTED) != 0 ||
                                   (HTREEITEM)pnmcd->nmcd.dwItemSpec == TreeView_GetSelection(treePanel->HTreeView);
                    pnmcd->clrText = treePanel->GetTreeViewTextColor();
                    pnmcd->clrTextBk = treePanel->GetTreeViewBkColor();
                    if (focused)
                    {
                        HBRUSH hBrush = HANDLES(CreateSolidBrush(treePanel->GetTreeViewSelectionBkColor()));
                        if (hBrush != NULL)
                        {
                            FillRect(pnmcd->nmcd.hdc, &pnmcd->nmcd.rc, hBrush);
                            HANDLES(DeleteObject(hBrush));
                        }
                        pnmcd->clrText = treePanel->GetTreeViewSelectionTextColor();
                        pnmcd->clrTextBk = treePanel->GetTreeViewSelectionBkColor();
                        SetTextColor(pnmcd->nmcd.hdc, pnmcd->clrText);
                        SetBkColor(pnmcd->nmcd.hdc, pnmcd->clrTextBk);
                        pnmcd->nmcd.uItemState &= ~(CDIS_SELECTED | CDIS_FOCUS);
                    }
                    return CDRF_NEWFONT | CDRF_NOTIFYPOSTPAINT;
                }
                if (pnmcd->nmcd.dwDrawStage == CDDS_ITEMPOSTPAINT)
                {
                    BOOL focused = (pnmcd->nmcd.uItemState & CDIS_SELECTED) != 0 ||
                                   (HTREEITEM)pnmcd->nmcd.dwItemSpec == TreeView_GetSelection(treePanel->HTreeView);
                    if (focused)
                    {
                        treePanel->DrawTreeViewFocusedItem(pnmcd->nmcd.hdc,
                                                           (HTREEITEM)pnmcd->nmcd.dwItemSpec,
                                                           &pnmcd->nmcd.rc);
                    }
                    return CDRF_DODEFAULT;
                }
                return CDRF_DODEFAULT;
            }

            case TVN_ITEMEXPANDINGA:
            case TVN_ITEMEXPANDINGW:
            {
                LPNMTREEVIEW pnmtv = (LPNMTREEVIEW)lParam;
                if (pnmtv->action == TVE_EXPAND)
                    treePanel->PopulateTreeViewItem(pnmtv->itemNew.hItem, FALSE, TRUE);
                return 0;
            }

            case TVN_SELCHANGEDA:
            case TVN_SELCHANGEDW:
            {
                LPNMTREEVIEW pnmtv = (LPNMTREEVIEW)lParam;
                CTreeViewNodeData itemData;
                CFilesWindow* sourcePanel = treePanel->GetTreeViewSourcePanel();
                if (!treePanel->TreeViewActive || sourcePanel == NULL || !sourcePanel->Is(ptDisk))
                    return 0;

                TVITEM item;
                memset(&item, 0, sizeof(item));
                item.mask = TVIF_PARAM;
                item.hItem = pnmtv->itemNew.hItem;
                if (!TreeView_GetItem(treePanel->HTreeView, &item) || item.lParam == 0)
                    return 0;
                itemData = *(CTreeViewNodeData*)item.lParam;

                if (itemData.Type == tvntDirectory)
                {
                    if (itemData.FullPath != NULL && itemData.FullPath[0] != 0 &&
                        !IsTheSamePath(itemData.FullPath, sourcePanel->GetPath()))
                    {
                        std::wstring treePathW = Utf8OrAnsiToWide(itemData.FullPath);
                        if (treePathW.empty())
                            sourcePanel->ChangePathToDisk(sourcePanel->HWindow, itemData.FullPath);
                        else
                            sourcePanel->ChangePathToDiskW(sourcePanel->HWindow, treePathW.c_str());
                    }
                }
                else
                {
                    if (itemData.FocusPath != NULL && itemData.FocusPath[0] != 0 &&
                        itemData.FocusName != NULL && itemData.FocusName[0] != 0)
                    {
                        char focusPath[MAX_PATH + 200];
                        char focusName[MAX_PATH + 200];
                        lstrcpyn(focusPath, itemData.FocusPath, MAX_PATH + 200);
                        lstrcpyn(focusName, itemData.FocusName, MAX_PATH + 200);
                        PostFocusNameInPanel(sourcePanel == LeftPanel ? PANEL_LEFT : PANEL_RIGHT,
                                             focusPath, focusName);
                    }
                }
                InvalidateRect(treePanel->HTreeView, NULL, FALSE); // repaint after the selection state has settled
                return 0;
            }
            }
        }

        if (lphdr->code == TTN_NEEDTEXT && lphdr->hwndFrom == ToolTipWindow.HWindow)
        {
            char* text = ((LPTOOLTIPTEXT)lParam)->szText;
            sprintf(text, "%.1lf %%", DragSplitPosition * 100);
            PointToLocalDecimalSeparator(text, 15);
            return 0;
        }

        if (lphdr->code == NM_RCLICK &&
            (LeftPanel->DirectoryLine->ToolBar != NULL &&
             lphdr->hwndFrom == LeftPanel->DirectoryLine->ToolBar->HWindow))
        {
            CToolBar* toolBar = LeftPanel->DirectoryLine->ToolBar;
            DWORD pos = GetMessagePos();
            POINT p;
            p.x = GET_X_LPARAM(pos);
            p.y = GET_Y_LPARAM(pos);
            ScreenToClient(toolBar->HWindow, &p);
            int index = toolBar->HitTest(p.x, p.y);
            if (index >= 0)
            {
                TLBI_ITEM_INFO2 tii;
                tii.Mask = TLBI_MASK_ID;
                if (toolBar->GetItemInfo2(index, TRUE, &tii))
                {
                    if (tii.ID == CM_LCHANGEDRIVE)
                    {
                        LeftPanel->UserWorkedOnThisPath = TRUE;
                        ShellAction(LeftPanel, saContextMenu, FALSE);
                        return 1;
                    }
                }
            }
            break;
        }

        if (lphdr->code == NM_RCLICK &&
            (RightPanel->DirectoryLine->ToolBar != NULL &&
             lphdr->hwndFrom == RightPanel->DirectoryLine->ToolBar->HWindow))
        {
            CToolBar* toolBar = RightPanel->DirectoryLine->ToolBar;
            DWORD pos = GetMessagePos();
            POINT p;
            p.x = GET_X_LPARAM(pos);
            p.y = GET_Y_LPARAM(pos);
            ScreenToClient(toolBar->HWindow, &p);
            int index = toolBar->HitTest(p.x, p.y);
            if (index >= 0)
            {
                TLBI_ITEM_INFO2 tii;
                tii.Mask = TLBI_MASK_ID;
                if (toolBar->GetItemInfo2(index, TRUE, &tii))
                {
                    if (tii.ID == CM_RCHANGEDRIVE)
                    {
                        RightPanel->UserWorkedOnThisPath = TRUE;
                        ShellAction(RightPanel, saContextMenu, FALSE);
                        return 1;
                    }
                }
            }
            break;
        }

        if (lphdr->code == NM_RCLICK &&
            (DriveBar != NULL && DriveBar->HWindow != NULL &&
             lphdr->hwndFrom == DriveBar->HWindow))
        {
            if (DriveBar->OnContextMenu())
                return 1;
            break;
        }

        if (lphdr->code == NM_RCLICK &&
            (DriveBar2 != NULL && DriveBar2->HWindow != NULL &&
             lphdr->hwndFrom == DriveBar2->HWindow))
        {
            if (DriveBar2->OnContextMenu())
                return 1;
            break;
        }

        if (lphdr->code == TBN_TOOLBARCHANGE)
        {
            if (LeftPanel->DirectoryLine->ToolBar != NULL &&
                lphdr->hwndFrom == LeftPanel->DirectoryLine->ToolBar->HWindow)
                LeftPanel->DirectoryLine->LayoutWindow();
            if (RightPanel->DirectoryLine->ToolBar != NULL &&
                lphdr->hwndFrom == RightPanel->DirectoryLine->ToolBar->HWindow)
                RightPanel->DirectoryLine->LayoutWindow();
            IdleRefreshStates = TRUE; // on the next Idle, force a check of status variables
            return 0;
        }
        if (lphdr->code == RBN_AUTOSIZE)
        {
            LPNMRBAUTOSIZE lpnmas = (LPNMRBAUTOSIZE)lParam;
            LayoutWindows();
            return 0;
        }
        if (lphdr->code == RBN_LAYOUTCHANGED)
        {
            StoreBandsPos();
            return 0;
        }

        if (lphdr->code == RBN_BEGINDRAG && DriveBar2->HWindow != NULL)
        {
            // hide the drive bars while dragging bands
            ShowHideTwoDriveBarsInternal(FALSE);
            return 0;
        }

        if (lphdr->code == RBN_ENDDRAG && DriveBar2->HWindow != NULL)
        {
            // after dragging, show our two bands again and move them to the end
            ShowHideTwoDriveBarsInternal(TRUE);
            return 0;
        }

        break;
    }

    case WM_SIZE: // panel size adjustment
    {
        WindowPosSizeUpdatePending = FALSE;

        // at Tonda's, WM_SIZE arrives before WM_CREATE finishes
        // (bug report execution address = 0x004743C3)
        if (!Created)
        {
            PostMessage(HWindow, uMsg, wParam, lParam);
            break;
        }

        // Moving the top-level window to a monitor with another DPI resizes the
        // rebar and command-line combo synchronously. Common controls can send
        // RBN_AUTOSIZE from inside that operation; its LayoutWindows() call
        // sends another WM_SIZE to this window. Do not enter the same child
        // layout again while the outer WM_SIZE still owns its HDWP chain.
        if (MainWindowSizeInProgress)
            return 0;
        MainWindowSizeInProgress = TRUE;

        WindowWidth = LOWORD(lParam);
        WindowHeight = HIWORD(lParam);

        if (DetachedPanels)
        {
            LayoutMainWindowDetachedPanel(WindowWidth, WindowHeight);
            // The other top-level window can be on a monitor with a different
            // DPI. Its children are laid out by its own WM_SIZE/WM_DPICHANGED;
            // resizing the main window must not synchronously relayout it.
            MainWindowSizeInProgress = FALSE;
            break;
        }

        if (KeepSplitPositionCenteredOnVisiblePanes)
            UpdateCenteredSplitPosition();

        if (SplitPosition < 0)
            SplitPosition = 0;
        if (SplitPosition > 1)
            SplitPosition = 1;

        double layoutSplitPosition = SplitPosition;

        int splitWidth = GetSplitBarWidth();
        int middleToolbarWidth = 0;
        if (MiddleToolBar->HWindow != NULL)
            middleToolbarWidth = MiddleToolBar->GetNeededWidth();

        int totalPanelsWidth = WindowWidth - 2 - splitWidth;
        if (totalPanelsWidth < 0)
            totalPanelsWidth = 0;

        bool rightZoomed = IsPanelZoomed(FALSE);

        // Calculate Tree View dimensions first. An auto-hidden Tree View reserves only
        // its vertical header strip; while expanded, its full width floats over the panels.
        int treeWidth = 0;
        int treeDisplayWidth = 0;
        int treeSplitWidth = 0;
        int treeHeaderHeight = 0;
        BOOL treeAutoHideExpanded = FALSE;
        if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
        {
            treeHeaderHeight = LeftPanel->GetTreeViewHeaderHeight();
            if (LeftTabWindow != NULL)
                treeHeaderHeight = LeftTabWindow->GetNeededHeight();

            if (LeftPanel->TreeViewAutoHide)
                treeDisplayWidth = LeftPanel->GetTreeViewWidth(WindowWidth);
            else
                treeDisplayWidth = LeftPanel->GetTreeViewWidth(totalPanelsWidth);
            treeAutoHideExpanded = LeftPanel->TreeViewAutoHide && LeftPanel->TreeViewAutoHideExpanded;

            if (LeftPanel->TreeViewAutoHide)
                treeWidth = treeHeaderHeight;
            else
            {
                treeWidth = treeDisplayWidth;
                treeSplitWidth = 4; // TREEVIEW_SPLITTER_WIDTH
            }

            // Keep the user's split ratio independent of Tree View.  A zoomed
            // right panel is handled below by explicitly placing it at the
            // same left edge as the left tab/panel area, so Tree View remains
            // visible and no extra gap is left before the maximized panel.
        }

        // Tree View is reserved outside the user panel split.  The split ratio
        // applies only to the two file panels so a saved 50/50 stays 50/50
        // when Tree View is pinned, collapsed, activated, hidden, or the
        // main window is resized/restored.
        int panelsSplitWidth = totalPanelsWidth - treeWidth - treeSplitWidth;
        if (panelsSplitWidth < 0)
            panelsSplitWidth = 0;

        int panelLeftWidth = (int)((panelsSplitWidth + 1) * layoutSplitPosition) - 1;
        if (panelLeftWidth < MIN_WIN_WIDTH)
            panelLeftWidth = MIN_WIN_WIDTH;
        int rightWidth = panelsSplitWidth - panelLeftWidth;
        if (rightWidth < MIN_WIN_WIDTH)
        {
            rightWidth = MIN_WIN_WIDTH;
            panelLeftWidth = panelsSplitWidth - rightWidth;
        }
        if (panelLeftWidth < 0)
            panelLeftWidth = 0;

        // When left panel is zoomed (layoutSplitPosition >= 1.0), extend left panel content
        // to cover the split bar area and one extra pixel, preventing the split bar
        // from flickering at the right edge.
        if (layoutSplitPosition >= 1.0)
            panelLeftWidth += splitWidth + 1;

        // When right panel is zoomed, override the split bar position so the
        // right panel starts at the same x-coordinate as the left tab/panel
        // area.  With Tree View active this keeps Tree View visible, but avoids
        // an extra left-panel-width gap before the maximized right panel.
        if (rightZoomed)
        {
            SplitPositionPix = 1 + treeWidth + treeSplitWidth - splitWidth;
            rightWidth = totalPanelsWidth + splitWidth - treeWidth - treeSplitWidth;
            if (rightWidth < 0)
                rightWidth = 0;
            panelLeftWidth = 0;
        }
        else
        {
            SplitPositionPix = 1 + treeWidth + treeSplitWidth + panelLeftWidth;
        }

        TopRebarHeight = 0;
        BottomToolBarHeight = 0;
        EditHeight = 0;
        PanelsHeight = WindowHeight - 1;

        BOOL leftTabsVisible = FALSE;
        int leftTabHeight = 0;
        if (LeftTabWindow != NULL && LeftTabWindow->HWindow != NULL &&
            Configuration.UsePanelTabs && LeftPanelTabs.Count > 0)
        {
            leftTabsVisible = TRUE;
            leftTabHeight = LeftTabWindow->GetNeededHeight();
        }
        BOOL rightTabsVisible = FALSE;
        int rightTabHeight = 0;
        if (RightTabWindow != NULL && RightTabWindow->HWindow != NULL &&
            Configuration.UsePanelTabs && RightPanelTabs.Count > 0)
        {
            rightTabsVisible = TRUE;
            rightTabHeight = RightTabWindow->GetNeededHeight();
        }
        int maxTabHeight = max(leftTabHeight, rightTabHeight);

        int windowsCount = 1; // top rebar

        RECT rebRect;
        GetWindowRect(HTopRebar, &rebRect);
        TopRebarHeight = rebRect.bottom - rebRect.top;

        if (LeftTabWindow != NULL && LeftTabWindow->HWindow != NULL)
            windowsCount++;
        if (RightTabWindow != NULL && RightTabWindow->HWindow != NULL)
            windowsCount++;
        if (LeftPanel != NULL && LeftPanel->HWindow != NULL)
            windowsCount++;
        if (RightPanel != NULL && RightPanel->HWindow != NULL)
            windowsCount++;
        if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
            windowsCount += 3; // treeview + header + splitter
        if (MiddleToolBar->HWindow != NULL)
        {
            windowsCount++;
        }
        if (BottomToolBar->HWindow != NULL)
        {
            windowsCount++;
            BottomToolBarHeight = BottomToolBar->GetNeededHeight();
        }
        if (EditWindow->HWindow != NULL)
        {
            windowsCount++;
            EditHeight = EditWindow->GetNeededHeight() + 1;
        }

        PanelsHeight -= TopRebarHeight + BottomToolBarHeight + EditHeight;
        if (PanelsHeight < 0)
            PanelsHeight = 0;

        HDWP hdwp = HANDLES(BeginDeferWindowPos(windowsCount));
        if (hdwp != NULL)
        {
            if (HTopRebar != NULL)
                hdwp = HANDLES(DeferWindowPos(hdwp, HTopRebar, NULL,
                                              0, 0, WindowWidth, TopRebarHeight,
                                              SWP_NOACTIVATE | SWP_NOZORDER));

            // Position the Tree View on the left. The expanded auto-hide panel is
            // deliberately placed above the work panels without changing their layout.
            // Auto-hide Tree View floats above the panels while expanded/collapsed.
            // When the right panel is zoomed, keep Tree View above it as well;
            // the right panel starts at the left tab/panel edge, so this does not
            // overlap Tree View but preserves its visibility.
            BOOL treeOnTop = LeftPanel->TreeViewAutoHide || rightZoomed;
            int treeX = LeftPanel->TreeViewAutoHide ? 0 : 1;
            int treeWindowWidth = treeDisplayWidth + (LeftPanel->TreeViewAutoHide ? 1 : 0);
            if (LeftPanel != NULL && LeftPanel->HTreeHeader != NULL && LeftPanel->TreeViewActive)
            {
                BOOL collapsed = LeftPanel->TreeViewAutoHide && !treeAutoHideExpanded;
                int headerWidth = collapsed ? treeWidth + 1 : treeWindowWidth;
                int headerHeight = collapsed ? PanelsHeight : treeHeaderHeight;
                hdwp = HANDLES(DeferWindowPos(hdwp, LeftPanel->HTreeHeader,
                                              treeOnTop ? HWND_TOP : NULL,
                                              treeX, TopRebarHeight, headerWidth, headerHeight,
                                              SWP_NOACTIVATE | (treeOnTop ? 0 : SWP_NOZORDER) | SWP_SHOWWINDOW));
            }
            if (LeftPanel != NULL && LeftPanel->HTreeView != NULL && LeftPanel->TreeViewActive)
            {
                int treeViewHeight = PanelsHeight - treeHeaderHeight;
                if (treeViewHeight < 0)
                    treeViewHeight = 0;
                BOOL show = !LeftPanel->TreeViewAutoHide || treeAutoHideExpanded;
                hdwp = HANDLES(DeferWindowPos(hdwp, LeftPanel->HTreeView,
                                              treeOnTop ? HWND_TOP : NULL,
                                              treeX, TopRebarHeight + treeHeaderHeight, treeWindowWidth, treeViewHeight,
                                              SWP_NOACTIVATE | (treeOnTop ? 0 : SWP_NOZORDER) |
                                                  (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW)));
            }
            if (LeftPanel != NULL && LeftPanel->HTreeSplit != NULL && LeftPanel->TreeViewActive)
            {
                BOOL show = !LeftPanel->TreeViewAutoHide || treeAutoHideExpanded;
                int displaySplitWidth = show ? 4 : 0;
                hdwp = HANDLES(DeferWindowPos(hdwp, LeftPanel->HTreeSplit,
                                              treeOnTop ? HWND_TOP : NULL,
                                              1 + treeDisplayWidth, TopRebarHeight, displaySplitWidth, PanelsHeight,
                                              SWP_NOACTIVATE | (treeOnTop ? 0 : SWP_NOZORDER) |
                                                  (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW)));
            }

            if (LeftTabWindow != NULL && LeftTabWindow->HWindow != NULL)
            {
                UINT flags = SWP_NOACTIVATE | SWP_NOZORDER;
                flags |= leftTabsVisible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW;
                hdwp = HANDLES(DeferWindowPos(hdwp, LeftTabWindow->HWindow, NULL,
                                              1 + treeWidth + treeSplitWidth, TopRebarHeight, panelLeftWidth, leftTabHeight,
                                              flags));
            }

            if (RightTabWindow != NULL && RightTabWindow->HWindow != NULL)
            {
                UINT flags = SWP_NOACTIVATE | SWP_NOZORDER;
                flags |= rightTabsVisible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW;
                hdwp = HANDLES(DeferWindowPos(hdwp, RightTabWindow->HWindow, NULL,
                                              SplitPositionPix + splitWidth, TopRebarHeight,
                                              rightWidth, rightTabHeight,
                                              flags));
            }

            if (LeftPanel != NULL && LeftPanel->HWindow != NULL)
            {
                int leftPanelHeight = PanelsHeight - leftTabHeight;
                if (leftPanelHeight < 0)
                    leftPanelHeight = 0;
                hdwp = HANDLES(DeferWindowPos(hdwp, LeftPanel->HWindow, NULL,
                                              1 + treeWidth + treeSplitWidth, TopRebarHeight + leftTabHeight, panelLeftWidth, leftPanelHeight,
                                              SWP_NOACTIVATE | SWP_NOZORDER));
            }
            if (RightPanel != NULL && RightPanel->HWindow != NULL)
            {
                int rightPanelHeight = PanelsHeight - rightTabHeight;
                if (rightPanelHeight < 0)
                    rightPanelHeight = 0;
                hdwp = HANDLES(DeferWindowPos(hdwp, RightPanel->HWindow, NULL,
                                              SplitPositionPix + splitWidth, TopRebarHeight + rightTabHeight,
                                              rightWidth, rightPanelHeight,
                                              SWP_NOACTIVATE | SWP_NOZORDER));
            }

            if (MiddleToolBar->HWindow != NULL)
            {
                // move the toolbar down if any panel has a directory line
                int offset1 = 0;
                int offset2 = 0;
                if (LeftPanel != NULL && LeftPanel->DirectoryLine != NULL && LeftPanel->DirectoryLine->HWindow != NULL)
                    offset1 = LeftPanel->DirectoryLine->GetNeededHeight();
                if (RightPanel != NULL && RightPanel->DirectoryLine != NULL && RightPanel->DirectoryLine->HWindow != NULL)
                    offset2 = RightPanel->DirectoryLine->GetNeededHeight();
                int offset = max(offset1, offset2);
                int toolbarHeight = PanelsHeight - maxTabHeight - offset;
                if (toolbarHeight < 0)
                    toolbarHeight = 0;
                hdwp = HANDLES(DeferWindowPos(hdwp, MiddleToolBar->HWindow, NULL,
                                              SplitPositionPix + SPLIT_LINE_WIDTH, TopRebarHeight + maxTabHeight + offset,
                                              middleToolbarWidth, toolbarHeight,
                                              SWP_NOACTIVATE | SWP_NOZORDER));
            }

            // HWND_BOTTOM - prevents flickering during window resize
            // if the bottom toolbar ends up down there, it flickers when resizing
            if (EditWindow->HWindow != NULL)
                hdwp = HANDLES(DeferWindowPos(hdwp, EditWindow->HWindow, HWND_BOTTOM,
                                              0, TopRebarHeight + PanelsHeight + 2, WindowWidth, EditHeight + 150,
                                              SWP_NOACTIVATE /*| SWP_NOZORDER*/));

            if (BottomToolBar->HWindow != NULL)
                hdwp = HANDLES(DeferWindowPos(hdwp, BottomToolBar->HWindow, NULL,
                                              1, TopRebarHeight + PanelsHeight + EditHeight + 1, WindowWidth - 2, BottomToolBarHeight,
                                              SWP_NOACTIVATE | SWP_NOZORDER));
            HANDLES(EndDeferWindowPos(hdwp));
        }
        if (DriveBar2->HWindow != NULL)
        {
            REBARBANDINFO rbi;
            rbi.cbSize = sizeof(REBARBANDINFO);
            rbi.fMask = RBBIM_SIZE;

            RECT r;
            // at Tomas Jelinek the second band strip could stick to the right side after maximizing the main window
            // and refused to move; this might solve the problem
            GetClientRect(RightPanel->HWindow, &r);
            rbi.cx = r.right;
            int index = (int)SendMessage(HTopRebar, RB_IDTOINDEX, BANDID_DRIVEBAR2, 0);
            SendMessage(HTopRebar, RB_SETBANDINFO, index, (LPARAM)&rbi);

            GetClientRect(LeftPanel->HWindow, &r);
            rbi.cx = r.right + MainWindow->GetSplitBarWidth() / 2 - 1;
            index = (int)SendMessage(HTopRebar, RB_IDTOINDEX, BANDID_DRIVEBAR, 0);
            SendMessage(HTopRebar, RB_SETBANDINFO, index, (LPARAM)&rbi);
        }
        MainWindowSizeInProgress = FALSE;
        break;
    }

    case WM_NCACTIVATE:
    {
        // set the global variable indicating the main window frame state
        CaptionIsActive = (BOOL)wParam;

        // repaint the directory line of the active window
        // if selection is being lost, request an update quickly so we don't
        // destroy the buffer of the opening window with CS_SAVEBITS
        CFilesWindow* panel = GetActivePanel();
        InvalidateDirectoryLine(panel, !CaptionIsActive);

        if (!CaptionIsActive)
        {
            // let the bottom toolbar reset to its default position
            UpdateBottomToolBar();
        }
        break;
    }

    case WM_ENABLE:
    {
        if (WindowsVistaAndLater)
        {
            // Windows Vista UAC patch: when starting a file from the panels caused the UAC elevation prompt to appear
            // and then was closed using Cancel, Salamander would lose focus from the panel.
            // The main window is disabled at the time messages like WM_ACTIVATE or WM_SETFOCUS arrive, and the focus is received by Microsoft IME-supported popups.
            BOOL enabled = (BOOL)wParam;
            if (enabled)
            {
                HWND hFocused = GetFocus();
                HWND hPanelListbox = NULL;
                CFilesWindow* activePanel = GetActivePanel();
                if (activePanel != NULL && !EditMode)
                {
                    hPanelListbox = activePanel->GetListBoxHWND();
                    if (hFocused == NULL || hFocused != hPanelListbox)
                        FocusPanel(activePanel);
                }
            }
        }
        break;
    }

    case WM_USER_OPERATIONRECOVERY:
    {
        if (OperationRecoveryOffered)
            return 0;
        if (!IsWindowVisible(HWindow) || IsIconic(HWindow))
        {
            OperationRecoveryWhenVisible = TRUE;
            return 0;
        }
        OperationRecoveryOffered = TRUE;
        OperationRecoveryWhenVisible = FALSE;
        OperationJournalOfferRecovery(HWindow);
        return 0;
    }

    case WM_ACTIVATE:
    {
        int active = LOWORD(wParam);
        if (OperationRecoveryWhenVisible && active != WA_INACTIVE &&
            IsWindowVisible(HWindow) && !IsIconic(HWindow))
            PostMessage(HWindow, WM_USER_OPERATIONRECOVERY, 0, 0);
        if (active == WA_INACTIVE)
            CacheNextSetFocus = TRUE; // for a smooth switch to Salamander; otherwise focus would be drawn aggressively (like old versions)
        else
            SuppressToolTipOnCurrentMousePos(); // suppress an unwanted tooltip when switching to the window
        ExitHelpMode();

        // ensure hiding/showing the Wait window if it exists
        ShowSafeWaitWindow(active != WA_INACTIVE);

        if (active != WA_INACTIVE)
            BringLockedUIToolWnd();

        if (active == WA_ACTIVE || active == WA_CLICKACTIVE)
        {
            if (!EditMode)
            {
                if (DetachedPanels && LeftPanel != NULL)
                    SetActivePanel(LeftPanel);
                if (GetActivePanel() != NULL)
                {
                    FocusPanel(GetActivePanel());
                    return 0;
                }
            }
            else
            {
                if (EditWindow->HWindow != NULL)
                {
                    SetFocus(EditWindow->HWindow);
                    return 0;
                }
            }
        }
        break;
    }

    case WM_USER_POSTCMDORUNLOADPLUGIN:
    {
        CPluginData* data = Plugins.GetPluginData((CPluginInterfaceAbstract*)wParam);
        if (data != NULL && data->GetLoaded())
        {
            if (lParam == 0)
                data->ShouldUnload = TRUE; // set the flag to unload the plugin
            else
            {
                if (lParam == 1)
                    data->ShouldRebuildMenu = TRUE; // set the flag to rebuild the plugin menu
                else
                    data->Commands.Add(LOWORD(lParam - 2)); // add salCmd/menuCmd
            }
            ExecCmdsOrUnloadMarkedPlugins = TRUE; // inform Salamander to scan all plugin data
        }
        else
        {
            // may occur while waiting for Release(force==TRUE) method of the plugin to finish
            //        TRACE_E("Unexpected situation in WM_USER_POSTCMDORUNLOADPLUGIN.");
        }
        return 0;
    }

    case WM_USER_POSTMENUEXTCMD:
    {
        CPluginData* data = Plugins.GetPluginData((CPluginInterfaceAbstract*)wParam);
        if (data != NULL && data->GetLoaded())
        {
            if (data->GetPluginInterfaceForMenuExt()->NotEmpty())
            {
                CALL_STACK_MESSAGE4("CPluginInterfaceForMenuExt::ExecuteMenuItem(, , %d,) (%s v. %s)",
                                    (int)lParam, data->DLLName, data->Version);

                // lower the thread priority to "normal" (so operations don't burden the system)
                SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

                data->ExecutePostedMenuItem(GetActivePanel(), HWindow, (int)lParam, FALSE);

                // raise the thread priority again, the operation has finished
                SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
            }
            else
            {
                TRACE_E("Plugin must have PluginInterfaceForMenuExt when "
                        "calling CSalamanderGeneral::PostMenuExtCommand()!");
            }
        }
        else
        {
            // it must be loaded because post-menu-ext-cmd was invoked from a loaded plugin...
            // post-unload runs during "idle", so the unload couldn't have happened yet...
            TRACE_E("Unexpected situation in WM_USER_POSTMENUEXTCMD.");
        }
        return 0;
    }

    case WM_USER_SALSHEXT_TRYRELDATA:
    {
        //      TRACE_I("WM_USER_SALSHEXT_TRYRELDATA: begin");
        if (SalShExtSharedMemView != NULL) // shared memory is available (we cannot handle cut/copy&paste errors)
        {
            WaitForSingleObject(SalShExtSharedMemMutex, INFINITE);
            BOOL needRelease = TRUE;
            if (!SalShExtSharedMemView->BlockPasteDataRelease)
            {
                if (!SalShExtPastedData.IsLocked())
                {
                    BOOL isOnClipboard = FALSE;
                    if (SalShExtSharedMemView->DoPasteFromSalamander &&
                        SalShExtSharedMemView->SalamanderMainWndPID == GetCurrentProcessId() &&
                        SalShExtSharedMemView->SalamanderMainWndTID == GetCurrentThreadId() &&
                        SalShExtSharedMemView->PastedDataID == SalShExtPastedData.GetDataID())
                    {
                        ReleaseMutex(SalShExtSharedMemMutex);
                        needRelease = FALSE;

                        IDataObject* dataObj;
                        if (OleGetClipboard(&dataObj) == S_OK && dataObj != NULL)
                        {
                            if (IsFakeDataObject(dataObj, NULL, NULL, 0))
                            {
                                isOnClipboard = TRUE;
                            }
                            dataObj->Release();
                        }
                    }

                    if (!isOnClipboard)
                    {
                        if (needRelease)
                            ReleaseMutex(SalShExtSharedMemMutex);
                        needRelease = FALSE;

                        //TRACE_I("WM_USER_SALSHEXT_TRYRELDATA: clearing paste-data!");
                        SalShExtPastedData.Clear();
                    }
                    //            else TRACE_I("WM_USER_SALSHEXT_TRYRELDATA: fake-data-object is still on clipboard");
                }
                //          else TRACE_I("WM_USER_SALSHEXT_TRYRELDATA: paste-data is locked");
            }
            //        else TRACE_I("WM_USER_SALSHEXT_TRYRELDATA: release of paste-data is blocked");
            if (needRelease)
                ReleaseMutex(SalShExtSharedMemMutex);
        }
        //      TRACE_I("WM_USER_SALSHEXT_TRYRELDATA: end");
        return 0;
    }

    case WM_USER_SALSHEXT_PASTE:
    {
        //      TRACE_I("WM_USER_SALSHEXT_PASTE: begin");
        if (SalShExtSharedMemView != NULL) // shared memory is available (we cannot handle cut/copy&paste errors)
        {
            BOOL tmpPasteDone = FALSE;
            char tgtPath[MAX_PATH];
            tgtPath[0] = 0;
            int operation = 0;
            DWORD dataID = -1;
            WaitForSingleObject(SalShExtSharedMemMutex, INFINITE);
            if (SalShExtSharedMemView->PostMsgIndex == (int)wParam) // process only the "current" messages
            {
                if (SalamanderBusy)
                    SalShExtSharedMemView->SalBusyState = 2 /* Salamander is busy, postpone paste for later */;
                else
                {
                    SalamanderBusy = TRUE;
                    SalShExtPastedData.SetLock(TRUE);
                    LastSalamanderIdleTime = GetTickCount();
                    SalShExtSharedMemView->SalBusyState = 1 /* Salamander is not busy and now is waiting for a paste operation */;
                    SalShExtSharedMemView->PasteDone = FALSE;

                    int count = 0;
                    while (count++ < 50) // wait no longer than 5 seconds
                    {
                        ReleaseMutex(SalShExtSharedMemMutex);
                        Sleep(100); // give the copy hook 100 ms to respond
                        WaitForSingleObject(SalShExtSharedMemMutex, INFINITE);
                        if (SalShExtSharedMemView->PasteDone) // copy hook supplied the target path for Paste and other data
                        {
                            //                TRACE_I("WM_USER_SALSHEXT_PASTE: copy hook returned: paste done!");
                            lstrcpyn(tgtPath, SalShExtSharedMemView->TargetPath, MAX_PATH);
                            operation = SalShExtSharedMemView->Operation;
                            dataID = SalShExtSharedMemView->PastedDataID;
                            tmpPasteDone = TRUE;
                            break;
                        }
                    }
                    SalamanderBusy = FALSE;
                }
            }
            ReleaseMutex(SalShExtSharedMemMutex);

            if (tmpPasteDone && operation == SALSHEXT_COPY && SalShExtPastedData.GetDataID() == dataID) // perform the Paste operation
            {
                SalamanderBusy = TRUE;
                LastSalamanderIdleTime = GetTickCount();
                //          TRACE_I("WM_USER_SALSHEXT_PASTE: calling SalShExtPastedData.DoPasteOperation");
                ProgressDialogActivateDrop = LastWndFromPasteGetData;
                SalShExtPastedData.DoPasteOperation(operation == SALSHEXT_COPY, tgtPath);
                ProgressDialogActivateDrop = NULL; // clear global variable for next use of the progress dialog
                LastWndFromPasteGetData = NULL;    // reset for the next Paste operation here
                SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATH, tgtPath, NULL);
                SalamanderBusy = FALSE;
            }
            SalShExtPastedData.SetLock(FALSE);
            PostMessage(HWindow, WM_USER_SALSHEXT_TRYRELDATA, 0, 0); // after unlocking, optionally release the data
        }
        //      TRACE_I("WM_USER_SALSHEXT_PASTE: end");
        return 0;
    }

    case WM_USER_REFRESH_SHARES:
    {
        Shares.Refresh();
        HANDLES(EnterCriticalSection(&TimeCounterSection));
        int t1 = MyTimeCounter++;
        int t2 = MyTimeCounter++;
        HANDLES(LeaveCriticalSection(&TimeCounterSection));
        if (LeftPanel != NULL && LeftPanel->Is(ptDisk) && !LeftPanel->GetNetworkDrive())
        {
            PostMessage(LeftPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
        }
        if (RightPanel != NULL && RightPanel->Is(ptDisk) && !RightPanel->GetNetworkDrive())
        {
            PostMessage(RightPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
        }
        return 0;
    }

    case WM_USER_END_SUSPMODE:
    {
        // if the main window is minimized (slow restore or opening a context menu),
        // postpone panel content check ("retry" may occur when removing a disk, etc.)
        if (IsIconic(HWindow))
        {
            SetTimer(HWindow, IDT_POSTENDSUSPMODE, 500, NULL);
            //      originally instead of using a timer: PostMessage(HWindow, WM_USER_END_SUSPMODE, 0, 0);
            return 0;
        }

        if (--ActivateSuspMode < 0)
        {
            ActivateSuspMode = 0;
            // TRACE_E("WM_USER_END_SUSPMODE: problem 2");  // opening a message box with a NULL parent resends WM_ACTIVATEAPP "activate" (Salamander is already active)
            return 0; // the message was already cancelled
        }
        HCURSOR oldCur = SetCursor(LoadCursor(NULL, IDC_WAIT));

        // first we must finish activating the window
        static BOOL recursion = FALSE;
        if (!recursion)
        {
            recursion = TRUE;
            MSG msg;
            CanCloseButInEndSuspendMode = CanClose;
            BOOL oldCanClose = CanClose;
            CanClose = FALSE; // don't let ourselves be closed; we are inside the method
            BOOL postWM_USER_CLOSE_MAINWND = FALSE;
            BOOL postWM_USER_FORCECLOSE_MAINWND = FALSE;
            while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
            {
                if (msg.message == WM_USER_CLOSE_MAINWND && msg.hwnd == HWindow)
                    postWM_USER_CLOSE_MAINWND = TRUE;
                else
                {
                    if (msg.message == WM_USER_FORCECLOSE_MAINWND && msg.hwnd == HWindow)
                        postWM_USER_FORCECLOSE_MAINWND = TRUE;
                    else
                    {
                        TranslateMessage(&msg);
                        DispatchMessage(&msg);
                    }
                }
            }
            CanClose = oldCanClose;
            CanCloseButInEndSuspendMode = FALSE;

            if (postWM_USER_CLOSE_MAINWND)
                PostMessage(HWindow, WM_USER_CLOSE_MAINWND, 0, 0);
            if (postWM_USER_FORCECLOSE_MAINWND)
                PostMessage(HWindow, WM_USER_FORCECLOSE_MAINWND, 0, 0);

            recursion = FALSE;
        }
        //      else
        //      {
        //#pragma message (__FILE__ " (2120): remove")
        //        SalMessageBox(HWindow, "problem3", "problem3", MB_OK); // debug message
        //      }

        // window is activated, perform a refresh
        // EndSuspendMode();   // removed, we want to refresh even when the main window is inactive

        LeftPanel->Activate(FALSE);
        RightPanel->Activate(FALSE);

        // if OneDrive Personal/Business was connected or disconnected, refresh the Drive bars
        // so the icon or drop down menu disappears or appears
        BOOL oneDrivePersonal = OneDrivePath[0] != 0;
        int oneDriveBusinessStoragesCount = OneDriveBusinessStorages.Count;
        InitOneDrivePath();
        if (oneDrivePersonal != (OneDrivePath[0] != 0) ||
            oneDriveBusinessStoragesCount != OneDriveBusinessStorages.Count)
        {
            PostMessage(HWindow, WM_USER_DRIVES_CHANGE, 0, 0);
        }
        if (WslDistributionSignatureChanged())
            PostMessage(HWindow, WM_USER_DRIVES_CHANGE, 0, 0);

        SetCursor(oldCur);
        return 0;
    }

    case WM_TIMER:
    {
        switch (wParam)
        {
        case IDT_DELETEMNGR_PROCESS:
        {
            KillTimer(HWindow, IDT_DELETEMNGR_PROCESS);
            DeleteManager.ProcessData();
            break;
        }

        case IDT_POSTENDSUSPMODE:
        {
            KillTimer(HWindow, IDT_POSTENDSUSPMODE);
            PostMessage(HWindow, WM_USER_END_SUSPMODE, 0, 0); // if ActivateSuspMode < 1, nothing happens
            break;
        }

        case IDT_ADDNEWMODULES:
        {
            AddNewlyLoadedModulesToGlobalModulesStore();
            break;
        }

        case IDT_PLUGINFSTIMERS:
        {
            Plugins.HandlePluginFSTimers();
            break;
        }

        case IDT_ASSOCIATIONSCHNG:
        {
            KillTimer(HWindow, IDT_ASSOCIATIONSCHNG);
            OnAssociationsChangedNotification(FALSE);
            break;
        }

        case IDT_FINISHSTARTUPREVEAL:
        {
            KillTimer(HWindow, IDT_FINISHSTARTUPREVEAL);
            FinishStartupWindowReveal();
            break;
        }

        case IDT_RESTOREWINDOWPLACEMENT:
        {
            RestorePreSuspendWindowPlacement(HWindow);
            break;
        }

        case IDT_FIND_WATCHDOG:
        {
            SetFindWatchdogNotice(PollFindWatchdogs(HWindow));
            break;
        }

        default:
        {
            TRACE_E("Unknown WM_TIMER wParam=" << wParam);
            break;
        }
        }
        break;
    }

    case WM_USER_SLGINCOMPLETE:
    {
        char buff[1000];
        sprintf(buff, "%s\n", LoadStr(IDS_SLGINCOMPLETE_TEXT));
        Configuration.ShowSLGIncomplete = FALSE;
        CMessageBox(HWindow, MSGBOXEX_OK | MSGBOXEX_ESCAPEENABLED | MSGBOXEX_SILENT | MSGBOXEX_ICONINFORMATION,
                    LoadStr(IDS_SLGINCOMPLETE_TITLE), buff, NULL,
                    NULL, NULL, 0, NULL, NULL, IsSLGIncomplete, NULL)
            .Execute();
        break;
    }

    case WM_USER_USERMENUICONS_READY:
    {
        CUserMenuIconDataArr* bkgndReaderData = (CUserMenuIconDataArr*)wParam;
        DWORD threadID = (DWORD)lParam;
        if (bkgndReaderData != NULL && // "always true"
            UserMenuIconBkgndReader.EnterCSIfCanUpdateUMIcons(&bkgndReaderData, threadID))
        { // if the user menu still wants these icons:
            // if icons can be updated immediately, lock user menu access from Find and update them; otherwise
            // postpone the update until the menu with icons closes (we cannot pull the rug from under it) or after closing
            // configuration dialog: after OK the newly loaded icons would be overwritten and reloading wouldn't start, leaving icons unloaded
            for (int i = 0; i < UserMenuItems->Count; i++)
                UserMenuItems->At(i)->GetIconHandle(bkgndReaderData, TRUE);
            UserMenuIconBkgndReader.LeaveCSAfterUMIconsUpdate();
            if (UMToolBar != NULL && UMToolBar->HWindow != NULL) // refresh the user menu toolbar
                UMToolBar->CreateButtons();
        }
        if (bkgndReaderData != NULL)
            delete bkgndReaderData;
        break;
    }

    case WM_ACTIVATEAPP:
    {
        //      TRACE_I("WM_ACTIVATEAPP: " << (wParam == TRUE ? "activate" : "deactivate"));
        if (FirstActivateApp)
        {
            if (IsWindowVisible(HWindow))
                FirstActivateApp = FALSE;
            else
                break;
        }

        // do the work for lost and undelivered messages
        int actSusMode = (wParam == TRUE) ? 1 : 0; // ActivateSuspMode should be 1 when activating, otherwise 0
        if (ActivateSuspMode < 0)
        {
            ActivateSuspMode = 0;
            TRACE_E("WM_USER_END_SUSPMODE: problem 6");
        }
        else
        {
            if (ActivateSuspMode != actSusMode) // e.g. two deactivations in a row or missed activation
            {
                KillTimer(HWindow, IDT_POSTENDSUSPMODE); // if activation hasn't happened yet, cancel (it may start again)

                MSG msg; // pump WM_USER_END_SUSPMODE from the queue, otherwise suspend mode ends shortly (e.g. opening File Comparator triggers activation+deactivation after 10ms)
                while (PeekMessage(&msg, HWindow, WM_USER_END_SUSPMODE, WM_USER_END_SUSPMODE, PM_REMOVE))
                    ;

                while (ActivateSuspMode > actSusMode)
                {
                    // EndSuspendMode();  // removed, we want to refresh even when the main window is inactive
                    ActivateSuspMode--;
                }
            }
        }

        //      if (IsWindowVisible(HWindow))    // now handled by FirstActivateApp
        //      {
        if (wParam == TRUE) // activating the app
        {
            TraceDPIState("WM_ACTIVATEAPP", HWindow);
            ScheduleDPIReconciliation(HWindow);
            if (!LeftPanel->DontClearNextFocusName)
                LeftPanel->NextFocusName[0] = 0;
            else
                LeftPanel->DontClearNextFocusName = FALSE;
            if (!RightPanel->DontClearNextFocusName)
                RightPanel->NextFocusName[0] = 0;
            else
                RightPanel->DontClearNextFocusName = FALSE;
            if (Windows7AndLater && IsIconic(HWindow))
            {
                SetTimer(HWindow, IDT_POSTENDSUSPMODE, 200, NULL); // hopefully we'll never find out why this timer existed; commented out because it delays directory refresh by 200 ms after operations (e.g. moving a file into a subdirectory, it is visible on a local disk)
            }
            else
            {
                // until 2.53b1 only this branch existed and the timer version was commented out
                // on Windows 7 users reported activation issues when icon grouping was enabled
                // and Salamander was minimized; sometimes clicking its preview (or Alt+Tab)
                // would not restore Salamander, only a beep; see https://forum.altap.cz/viewtopic.php?f=6&t=3791
                //
                // so we enable the delayed variant (200ms) again, but only on W7 and only if the window is minimized
                PostMessage(HWindow, WM_USER_END_SUSPMODE, 0, 0); // if ActivateSuspMode is not >= 1, nothing happens
            }
            IdleRefreshStates = TRUE;  // on the next Idle, force a check of status variables
            IdleCheckClipboard = TRUE; // also let it check the clipboard
        }
        else // deactivating the app
        {
            // when the main window deactivates, cancel quick search and quick rename modes
            CancelPanelsUI();

            //        BeginSuspendMode();    // removed, we want refresh even with inactive main window
            ActivateSuspMode++;
            //        }
            //      }
            //      if (wParam == FALSE)  // when deactivating, leave directories displayed in panels
            //      {                     // so other software can delete or disconnect them
            if (CanChangeDirectory())
            {
                SetCurrentDirectoryToSystem();
            }
        }
        break;
    }

    case WM_CLOSE:
    {
        PostMessage(HWindow, WM_USER_CLOSE_MAINWND, 0, 0);
        return 0;
    }

    case WM_ENDSESSION:
    {
        if (!wParam)
            return 0; // no shutdown or log off requested, nothing to handle

        // normal shutdown/log off should not come here at all; it is handled when
        // WM_QUERYENDSESSION arrives, at its end the main window closes and Salamander
        // is killed. Theoretically, TRUE should be returned to call WM_ENDSESSION so this
        // could arrive, everything is already done, just return 0 according to MSDN, but so far all Windows versions prefer killing the app.
        //
        // here we handle so-called "critical shutdown" (including log off) which
        // has the ENDSESSION_CRITICAL flag in lParam; it can be triggered using calling (EWX_FORCE is crucial):
        // ExitWindowsEx(EWX_LOGOFF | EWX_FORCE, SHTDN_REASON_MAJOR_OPERATINGSYSTEM |
        //               SHTDN_REASON_MINOR_UPGRADE | SHTDN_REASON_FLAG_PLANNED);
        // the code is here (search for SE_SHUTDOWN_NAME): https://msdn.microsoft.com/en-us/library/windows/desktop/aa376871%28v=vs.85%29.aspx
        //
        // Vista+ only: we also handle shutdown with EWX_FORCEIFHUNG flag here; it doesn't have
        // the ENDSESSION_CRITICAL flag set but forces the application to exit regardless of the return value
        // WM_QUERYENDSESSION is followed by WM_ENDSESSION and after it completes the app is killed
        // (unless the user interrupts the action with Cancel from the system dialog shown after 5s):
        // - I call this mode "forced shutdown"
        // - the system won't kill our process, no timeout is running, we won't forcibly terminate anything
        // - we must notify the user if they want to interrupt the shutdown; if they cancel, after processing this WM_ENDSESSION, the software will continue running normally
        //
        // during a "critical shutdown" (including log off):
        // - on W2K the system kills our process without warning, nothing to handle
        // - on XP it's annoying that WM_QUERYENDSESSION doesn't reveal it's "critical shutdown",
        //   so unless something stops it we'll start saving the configuration and if we don't finish within 5s
        //   Windows kills the process and the configuration is lost; theoretically, making a copy each during every shutdown would solve it,
        //   but XP rarely loses configuration,
        //   on XP, regardless of WM_QUERYENDSESSION's return value (even if no response comes within 5s,
        //   e.g. a prompt asking to cancel ongoing disk operations), WM_ENDSESSION is still sent,
        //   so we don't save configuration in WM_ENDSESSION, only perform the worst-case cleanup
        //   (stop ongoing disk operations)
        // - on Vista+ we first back up the configuration registry key in WM_QUERYENDSESSION (5s limit),
        //   then return TRUE to continue shutdown, and the system gives us another 5s to finish in WM_ENDSESSION, which we dedicate to saving the configuration,
        //   it might not finish in time, then we get killed and the configuration is left broken;
        //   on the next start we delete it and copy the last configuration from the backup created in WM_QUERYENDSESSION;
        //   on Vista+ when closing without saving configuration, we first wait 5s in WM_QUERYENDSESSION
        //   for disk operations to finish and then another 5s here in WM_ENDSESSION

        // Experimentally determined behavior during three types of shutdowns:
        //
        // EWX_FORCE:  (since Vista the ENDSESSION_CRITICAL flag is set)
        // W2K: kill without anything
        // XP: WM_QUERYENDSESSION, without a reply: WM_ENDSESSION arrives after 5s and after another 5s a kill
        //     WM_QUERYENDSESSION returns TRUE/FALSE: WM_ENDSESSION follows, kill after 5s
        // Win7-10: WM_QUERYENDSESSION, if there is no response: in 5s -> kill
        // +Vista   WM_QUERYENDSESSION returns TRUE/FALSE: WM_ENDSESSION will follow, then a kill after 5s
        //
        // EWX_FORCEIFHUNG:  (when the ENDSESSION_CRITICAL flag is not set)
        // W2K: behaves like Log Off from the Start menu
        // XP: same as W2K: Log Off from the Start menu
        // Win7-10: WM_QUERYENDSESSION, if there is no response in 5s: a black screen and Kill/Cancel (Cancel aborts the shutdown)
        // +Vista   WARNING: if the main window is not disabled (no parent message box or wait window) it kills after 5s,
        //          WM_QUERYENDSESSION returns TRUE/FALSE: WM_ENDSESSION follows,
        //                                               after 5s a black screen Kill/Cancel (Cancel aborts the shutdown)
        //
        // Log Off from the Start menu:
        // W2K: WM_QUERYENDSESSION, after 5s a message box Kill/Cancel (Cancel aborts the shutdown),
        //      WM_QUERYENDSESSION returns TRUE -> WM_ENDSESSION arrives, after 5s a Kill/Cancel message box (Cancel acts like Kill)
        //      WM_QUERYENDSESSION returns FALSE - aborts shutdown
        // XP: same as W2K
        // Win7-10: WM_QUERYENDSESSION, if there is no response: after 5s a black screen with Kill/Cancel (Cancel aborts the shutdown),
        // +Vista   WM_QUERYENDSESSION returns TRUE: WM_ENDSESSION arrives,
        //                                         after 5s a black screen with Kill/Cancel (Cancel aborts the shutdown)
        //          WM_QUERYENDSESSION returns FALSE: immediately shows a black screen with Kill/Cancel (Cancel aborts the shutdown)

        // see above for "forced shutdown" description; give the user a chance to stop the shutdown manually,
        // if they refuse, they can at least cancel running disk operations and will only lose configuration saving
        if (!SaveCfgInEndSession && !WaitInEndSession && WindowsVistaAndLater &&
            (lParam & ENDSESSION_CRITICAL) == 0)
        {
            if (ProgressDlgArray.RemoveFinishedDlgs() > 0)
            {
                WCHAR blockReason[MAX_STR_BLOCKREASON];
                if (HLanguage != NULL &&
                    LoadStringW(HLanguage, IDS_BLOCKSHUTDOWNDISKOPER, blockReason, _countof(blockReason)))
                {
                    MyShutdownBlockReasonCreate(HWindow, blockReason);
                }

                if (SalMessageBox(HWindow, LoadStr(IDS_FORCEDSHUTDOWNDISKOPER),
                                  SALAMANDER_TEXT_VERSION, MB_YESNO | MB_ICONQUESTION) == IDYES)
                {
                    ProgressDlgArray.PostCancelToAllDlgs(); // dialogs and workers run in their own threads, they may exit
                    while (ProgressDlgArray.RemoveFinishedDlgs() > 0)
                        Sleep(200); // wait until disk operations cancel
                }

                MyShutdownBlockReasonDestroy(HWindow);
            }
            else
                SalMessageBox(HWindow, LoadStr(IDS_FORCEDSHUTDOWN), SALAMANDER_TEXT_VERSION, MB_OK | MB_ICONINFORMATION);
            // unfortunately there's no way to tell whether shutdown is still running or the user
            // has cancelled it (black full screen window on Win7). If not, the OS kills the app; we
            // already warned the user, nothing more to do.
            // Disk operations may still be running; if they don't get canceled, files remain in an
            // incomplete state, e.g. during copying the full file size is allocated but the content is not
            // copied, just filled with zeros, and the configuration won't be saved.
            return 0;
        }

        if (!SaveCfgInEndSession) // configuration should not be saved (handled later)
        {                         // WaitInEndSession or XP "critical shutdown": wait for disk operations to complete (if any are running)
            if (!WindowsVistaAndLater && ProgressDlgArray.RemoveFinishedDlgs() > 0)
                ProgressDlgArray.PostCancelToAllDlgs(); // dialogs and workers run in their own threads; there is a chance that they might exit

            while (ProgressDlgArray.RemoveFinishedDlgs() > 0)
                Sleep(200);
            return 0; // let the software close
        }

        if ((lParam & ENDSESSION_CRITICAL) == 0) // theoretically cannot happen (SaveCfgInEndSession is always TRUE)
        {
            TRACE_E("WM_ENDSESSION: unexpected SaveCfgInEndSession: it is not ENDSESSION_CRITICAL!");
            return 0;
        }

        // break; // this break is not missing! only "critical shutdown" (including log off) continues below to save configuration
    }
    case WM_QUERYENDSESSION:
    case WM_USER_CLOSE_MAINWND:
    case WM_USER_FORCECLOSE_MAINWND:
    {
        CALL_STACK_MESSAGE1("WM_USER_CLOSE_MAINWND::1");

        DWORD msgArrivalTime = GetTickCount(); // critical shutdown lasts 5s + 5s; if exceeded, we are killed, so we measure the time

        if (uMsg == WM_QUERYENDSESSION)
        {
            TRACE_I("WM_QUERYENDSESSION: message received");
            SaveCfgInEndSession = FALSE;
            WaitInEndSession = FALSE;

            if ((lParam & ENDSESSION_CRITICAL) != 0)
            {
                // precaution against WM_ENDSESSION being triggered from the code handling IdleCheckClipboard
                // when OnEnterIdle() and CannotCloseSalMainWnd were TRUE (WM_ENDSESSION would refuse to run)
                // the program is about to terminate; handling IDLE makes no sense here, and it only causes delays
                DisableIdleProcessing = TRUE;
            }
        }

        // Windows XP: during critical shutdown they don't set ENDSESSION_CRITICAL, W2K: during critical
        // shutdown they don't even send WM_QUERYENDSESSION, see above at WM_ENDSESSION

        // Vista+: endAfterCleanup: TRUE = critical shutdown (killed within 5s) cannot be refused, the app
        // will 100% terminate, so perform at least the worst-case cleanup: cancel ongoing disk operations
        // (stopping searches and closing Find windows and viewers is pointless, just read)
        BOOL endAfterCleanup = FALSE;
        BOOL detachedPanelsCloseConfirmed = FALSE;

        if (!CanClose)
        {
            if (CanCloseButInEndSuspendMode &&
                (uMsg == WM_QUERYENDSESSION || uMsg == WM_ENDSESSION))
            { // CanClose is FALSE only because of window activation; it doesn't prevent shutdown
            }
            else // "startup not completed" or "window close postponed until activation", exit now
            {
                if (uMsg == WM_QUERYENDSESSION)
                    TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: CanClose is FALSE");
                if (uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0)
                    endAfterCleanup = TRUE; // cannot be refused -> perform minimal cleanup
                else
                    return 0; // refuse close/shutdown/logoff; a forced shutdown will be detected in WM_ENDSESSION
            }
        }

        if (!endAfterCleanup && CannotCloseSalMainWnd)
        {
            TRACE_E("WM_USER_CLOSE_MAINWND: CannotCloseSalMainWnd == TRUE!");
            if (uMsg == WM_QUERYENDSESSION)
                TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: CannotCloseSalMainWnd is TRUE");
            if (uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0)
                endAfterCleanup = TRUE; // cannot be refused -> perform minimal cleanup
            else
                return 0; // refuse close/shutdown/logoff; a forced shutdown will be detected in WM_ENDSESSION
        }

        if (!endAfterCleanup && uMsg != WM_ENDSESSION)
        { // with WM_ENDSESSION the busy state was set in WM_QUERYENDSESSION, skip the test
            if (!SalamanderBusy)
            {
                SalamanderBusy = TRUE; // already BUSY, continue processing WM_USER_CLOSE_MAINWND
                LastSalamanderIdleTime = GetTickCount();
            }
            else
            {
                if (uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0)
                    endAfterCleanup = TRUE; // cannot be refused -> perform minimal cleanup
                else
                {
                    if (LockedUIReason != NULL && HasLockedUI())
                        SalMessageBox(HWindow, LockedUIReason, SALAMANDER_TEXT_VERSION, MB_OK | MB_ICONINFORMATION);
                    else
                        TRACE_E("WM_USER_CLOSE_MAINWND: SalamanderBusy == TRUE!");
                    if (uMsg == WM_QUERYENDSESSION)
                        TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: SalamanderBusy is TRUE");
                    return 0; // refuse close/shutdown/logoff; a forced shutdown will be detected in WM_ENDSESSION
                }
            }
        }

        if (!endAfterCleanup && AlreadyInPlugin > 0)
        {
            TRACE_E("WM_USER_CLOSE_MAINWND: AlreadyInPlugin > 0!");
            if (uMsg == WM_QUERYENDSESSION)
                TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: AlreadyInPlugin > 0");
            if (uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0)
                endAfterCleanup = TRUE; // cannot be refused -> perform minimal cleanup
            else                        // cannot unload the plugin while we are in it!
                return 0;               // refuse close/shutdown/logoff; a forced shutdown will be detected in WM_ENDSESSION
        }

        // Ask what to do with the detached panel window before stopping refreshes,
        // closing viewers, or unloading plug-ins.  Reattach is not an application
        // shutdown and must leave every plug-in and extension running.
        if (uMsg == WM_USER_CLOSE_MAINWND && DetachedPanels && wParam == 0)
        {
            BOOL closeSalamander = FALSE;
            if (!ConfirmDetachedWindowClose(HWindow, &closeSalamander))
                return 0;
            if (!closeSalamander)
            {
                SetPanelsDetached(FALSE);
                return 0;
            }
            detachedPanelsCloseConfirmed = TRUE;
        }

        // if OnClose confirmation is enabled, ask the user to confirm closing the program
        if (uMsg == WM_USER_CLOSE_MAINWND && Configuration.CnfrmOnSalClose)
        {
            MSGBOXEX_PARAMS params;
            memset(&params, 0, sizeof(params));
            params.HParent = HWindow;
            params.Flags = MSGBOXEX_YESNO | MSGBOXEX_ESCAPEENABLED | MSGBOXEX_ICONQUESTION | MSGBOXEX_SILENT | MSGBOXEX_HINT;
            params.Caption = LoadStr(IDS_QUESTION);
            params.Text = LoadStr(IDS_CANCLOSESALAMANDER);
            params.CheckBoxText = LoadStr(IDS_DONTSHOWAGAINCS);
            BOOL dontShow = !Configuration.CnfrmOnSalClose;
            params.CheckBoxValue = &dontShow;
            int ret = SalMessageBoxEx(&params);
            Configuration.CnfrmOnSalClose = !dontShow;

            if (ret != IDYES)
                return 0;
        }

        if (uMsg == WM_USER_CLOSE_MAINWND && Configuration.AutoSave &&
            ConfigurationStorage.GetStorageType() == cstRegFile && !ConfigurationStorage.CanWriteRegFile())
        {
            SalMessageBox(HWindow, LoadStr(IDS_CFGSTORAGE_FILEWRITEERR), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
        }

        // we have some dialogs with disk operations running
        WCHAR blockReason[MAX_STR_BLOCKREASON];
        if (ProgressDlgArray.RemoveFinishedDlgs() > 0)
        {
            if ((uMsg == WM_QUERYENDSESSION || uMsg == WM_ENDSESSION) && (lParam & ENDSESSION_CRITICAL) != 0)
            {                                               // "critical shutdown" (including log off) = no time to discuss, cancel everything so
                                                            // no "unfinished" mess remains on disk
                if (uMsg == WM_QUERYENDSESSION)             // cancel only upon the first critical shutdown message
                    ProgressDlgArray.PostCancelToAllDlgs(); // dialogs and workers run in their own threads, there is a chance that they may exit
            }
            else // report it in a window and wait for everything to finish; WM_ENDSESSION cannot arrive here
            {
                if (uMsg == WM_QUERYENDSESSION && HLanguage != NULL &&
                    LoadStringW(HLanguage, IDS_BLOCKSHUTDOWNDISKOPER, blockReason, _countof(blockReason)))
                {
                    MyShutdownBlockReasonCreate(HWindow, blockReason);
                }
                CExitingOpenSal dlg(HWindow);
                INT_PTR res = dlg.Execute();
                if (uMsg == WM_QUERYENDSESSION)
                    MyShutdownBlockReasonDestroy(HWindow);
                if (res == IDCANCEL)
                {
                    if (uMsg == WM_QUERYENDSESSION)
                        TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: user rejects to close all disk operation progress dialogs");
                    // the user does not want to exit yet
                    return 0; // refuse closing/shutdown/logoff; any "forced shutdown" will be detected later in WM_ENDSESSION
                }
                UpdateWindow(HWindow);
            }
        }

        // critical shutdown cannot be refused; alternative solution: don't save the configuration, do only
        // the bare minimum cleanup and then terminate the app (the system may kill us sooner, current mode: kill within 5s),
        // for simplicity we do not proceed with closing Find and viewer windows, the first is unnecessary,
        // the second would be nice (temporary files in TEMP would vanish)
        if (endAfterCleanup)
        { // always true: uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0
            // wait up to five seconds from receiving WM_QUERYENDSESSION for disk operations to finish
            while (ProgressDlgArray.RemoveFinishedDlgs() > 0 &&
                   GetTickCount() - msgArrivalTime <= QUERYENDSESSION_TIMEOUT - 200)
                Sleep(200);
            WaitInEndSession = TRUE;
            return TRUE; // continue to WM_ENDSESSION where we will either finish or be killed while waiting
        }

        int i = 0;
        TDirectArray<HWND> destroyArray(10, 5); // array of windows to destroy
        if (uMsg != WM_ENDSESSION)
        {
            BeginStopRefresh(); // we no longer want any panel refreshes

            // gather all Find windows
            FindDialogQueue.AddToArray(destroyArray);
        }

        CALL_STACK_MESSAGE1("WM_USER_CLOSE_MAINWND::2");

        if (uMsg != WM_ENDSESSION)
        {
            HCURSOR hOldCursor = NULL;
            CWaitWindow closingFindWin(HWindow, IDS_CLOSINGFINDWINDOWS, FALSE, ooStatic);
            BOOL showCloseFindWin = destroyArray.Count > 0;
            if (showCloseFindWin)
            {
                if (uMsg == WM_QUERYENDSESSION && HLanguage != NULL &&
                    LoadStringW(HLanguage, IDS_BLOCKSHUTDOWNFINDFILES, blockReason, _countof(blockReason)))
                {
                    MyShutdownBlockReasonCreate(HWindow, blockReason);
                }

                hOldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
                closingFindWin.Create();
                EnableWindow(HWindow, FALSE);
            }

            // ask whether Find windows can be closed; running searches will be stopped if requested
            BOOL endProcessing = FALSE;
            for (i = 0; i < destroyArray.Count; i++)
            {
                if (IsWindow(destroyArray[i])) // if the window still exists
                {
                    BOOL canclose = TRUE; // in case the upcoming SendMessage fails

                    WindowsManager.CS.Enter(); // we do not want any changes to WindowsManager
                    CFindDialog* findDlg = (CFindDialog*)WindowsManager.GetWindowPtr(destroyArray[i]);
                    if (findDlg != NULL) // if the window still exists, we send it a close query (otherwise it is pointless)
                    {
                        BOOL myPost = findDlg->StateOfFindCloseQuery == sofcqNotUsed;
                        if (myPost) // if this is not nesting (maybe possible, not verified but unlikely)
                        {
                            findDlg->StateOfFindCloseQuery = sofcqSentToFind;
                            PostMessage(destroyArray[i], WM_USER_QUERYCLOSEFIND, 0,
                                        uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0); // during critical shutdown we don't ask, we just cancel
                        }
                        BOOL cont = TRUE;
                        while (cont)
                        {
                            cont = FALSE;
                            WindowsManager.CS.Leave();
                            // pretend we are responding software by pumping messages
                            MSG msg;
                            while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
                            {
                                TranslateMessage(&msg);
                                DispatchMessage(&msg);
                            }
                            // give the Find thread some time to react
                            Sleep(50);
                            // time to check whether our query has been answered
                            WindowsManager.CS.Enter(); // no changes to WindowsManager allowed
                            findDlg = (CFindDialog*)WindowsManager.GetWindowPtr(destroyArray[i]);
                            if (findDlg != NULL) // handle only if the window still exists (otherwise it is pointless)
                            {
                                if (findDlg->StateOfFindCloseQuery == sofcqCanClose ||
                                    findDlg->StateOfFindCloseQuery == sofcqCannotClose)
                                { // decision made, we are done
                                    if (findDlg->StateOfFindCloseQuery == sofcqCannotClose)
                                        canclose = FALSE;
                                    if (myPost)
                                        findDlg->StateOfFindCloseQuery = sofcqNotUsed;
                                }
                                else
                                    cont = TRUE; // keep waiting for a response from the Find thread
                            }
                        }
                    }
                    WindowsManager.CS.Leave();

                    if (!canclose)
                    {
                        if (uMsg == WM_QUERYENDSESSION)
                        {
                            TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: unable to close all Find windows");
                            MyShutdownBlockReasonDestroy(HWindow);
                        }
                        if (uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0)
                        {
                            // EndStopRefresh(); // during critical shutdown we don't end stop-refresh (refreshes are sent to panels)
                            endAfterCleanup = TRUE; // cannot be refused -> perform minimal cleanup
                        }
                        else
                        {
                            EndStopRefresh();
                            endProcessing = TRUE;
                        }
                        break;
                    }
                }
            }

            if (showCloseFindWin)
            {
                EnableWindow(HWindow, TRUE);
                DestroyWindow(closingFindWin.HWindow);
                SetCursor(hOldCursor);
            }

            if (endProcessing)
                return 0; // refuse close/shutdown/logoff; a forced shutdown will be detected later in WM_ENDSESSION

            // let Find windows close in their own thread
            // not done during critical shutdown: closing Find windows is pointless (column widths,
            // window size and a few other minor things won't be saved, but we ignore that)
            // note: the !endAfterCleanup check here is unnecessary because outside critical shutdown
            // endAfterCleanup is always FALSE
            if (uMsg != WM_QUERYENDSESSION || (lParam & ENDSESSION_CRITICAL) == 0) // mimo criticky shutdown
            {
                for (i = 0; i < destroyArray.Count; i++)
                {
                    const HWND findWindow = destroyArray[i];
                    const DWORD findThread = GetWindowThreadProcessId(findWindow, NULL);
                    if (findThread == 0)
                        continue;

                    if (!PostMessage(findWindow, WM_USER_CLOSEFIND, 0, 0))
                        SendMessage(findWindow, WM_USER_CLOSEFIND, 0, 0);

                    // A Find dialog can defer destruction until its workers release its data.
                    // Keep dispatching main-window messages before continuing to plugin teardown.
                    while (GetWindowThreadProcessId(findWindow, NULL) == findThread)
                    {
                        MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
                        MSG msg;
                        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
                        {
                            TranslateMessage(&msg);
                            DispatchMessage(&msg);
                        }
                    }
                }
            }

            if (showCloseFindWin && !endAfterCleanup && uMsg == WM_QUERYENDSESSION)
                MyShutdownBlockReasonDestroy(HWindow);

            if (!endAfterCleanup)
            {
                // close viewer windows (they are not child windows -> WM_DESTROY is not sent automatically)
                // we also do this during critical shutdown so TEMP files get cleaned up,
                // which might otherwise be harmful (e.g. a viewer with a decrypted file starts
                // shredding the temporary file after closing and the system kills us during shredding).
                // A better approach is to shred properly after system restart, handled in DeleteTmpCopy() method;
                // shredding does not happen during critical shutdown
                ViewerWindowQueue.BroadcastMessage(WM_CLOSE, 0, 0);

                // add a delay before calling plugin unload  - if there are Find windows or the internal viewer
                // they have time to close here (they might hold Encrypt files)
                int winsCount = ViewerWindowQueue.GetWindowCount() + FindDialogQueue.GetWindowCount();
                int timeOut = 3;
                while (winsCount > 0 && timeOut--)
                {
                    Sleep(100);
                    int c = ViewerWindowQueue.GetWindowCount() + FindDialogQueue.GetWindowCount();
                    if (winsCount > c) // windows are still closing; wait at least another 300 ms
                    {
                        winsCount = c;
                        timeOut = 3;
                    }
                }
            }
        }

        // a critical shutdown cannot be refused; workaround: skip saving the configuration,
        // perform the bare minimum cleanup and then exit the software (the system may kill us earlier, current mode: kill within 5s),
        if (endAfterCleanup)
        {
            // always true: uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0
            // wait up to five seconds from WM_QUERYENDSESSION for disk operations to finish
            while (ProgressDlgArray.RemoveFinishedDlgs() > 0 &&
                   GetTickCount() - msgArrivalTime <= QUERYENDSESSION_TIMEOUT - 200)
                Sleep(200);

            WaitInEndSession = TRUE;
            return TRUE; // continue to WM_ENDSESSION where we finish or are killed if we wait longer
        }

        if (uMsg == WM_QUERYENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0) // this applies to Vista+
        {
            BOOL cfgOK = FALSE;
            if (SALAMANDER_ROOT_REG != NULL)
            {
                // ensure exclusive access to the configuration in the registry
                LoadSaveToRegistryMutex.Enter();

                HKEY salamander;
                if (OpenKeyAux(NULL, HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, salamander))
                {
                    DWORD saveInProgress;
                    if (!GetValueAux(NULL, salamander, SALAMANDER_SAVE_IN_PROGRESS, REG_DWORD, &saveInProgress, sizeof(DWORD)))
                    { // configuration is not corrupted
                        cfgOK = TRUE;
                    }
                    CloseKeyAux(salamander);
                }
                if (!cfgOK)
                    LoadSaveToRegistryMutex.Leave(); // done with the configuration; exit the section
                                                     // NOTE: LoadSaveToRegistryMutex.Leave() is called again in WM_ENDSESSION after saving the config (see below)
            }

            BOOL backupOK = FALSE;
            if (cfgOK) // old configuration seems OK; back it up in case saving the new configuration fails
            {
                char backup[200];
                sprintf_s(backup, "%s.backup.63A7CD13", SALAMANDER_ROOT_REG); // "63A7CD13" prevents the key name from matching a user key
                SHDeleteKey(HKEY_CURRENT_USER, backup);                       // delete the old backup if one exists
                HKEY salBackup;
                if (!OpenKeyAux(NULL, HKEY_CURRENT_USER, backup, salBackup)) // check that no backup exists
                {
                    if (CreateKeyAux(NULL, HKEY_CURRENT_USER, backup, salBackup)) // create a key for the backup
                    {
                        // I tried RegCopyTree (without KEY_ALL_ACCESS it failed) and it was as fast as SHCopyKey
                        if (SHCopyKey(HKEY_CURRENT_USER, SALAMANDER_ROOT_REG, salBackup, 0) == ERROR_SUCCESS)
                        { // creating the backup
                            DWORD copyIsOK = 1;
                            if (SetValueAux(NULL, salBackup, SALAMANDER_COPY_IS_OK, REG_DWORD, &copyIsOK, sizeof(DWORD)))
                                backupOK = TRUE;
                        }
                        CloseKeyAux(salBackup);
                    }
                }
                else
                    CloseKeyAux(salBackup);
                if (!backupOK)
                    LoadSaveToRegistryMutex.Leave(); // done with the configuration; exit the section
            }

            // wait up to five seconds from WM_QUERYENDSESSION for disk operations to finish
            while (ProgressDlgArray.RemoveFinishedDlgs() > 0 &&
                   GetTickCount() - msgArrivalTime <= QUERYENDSESSION_TIMEOUT - 200)
                Sleep(200);

            if (backupOK)                   // backup done, configuration will be saved in WM_ENDSESSION,
                SaveCfgInEndSession = TRUE; // if we get killed during it, the configuration will load from the backup
            else
            {
                // EndStopRefresh();  // during critical shutdown we don't end stop-refresh (refreshes are sent to panels)
                WaitInEndSession = TRUE; // backup failed, we won't risk saving the configuration
            }
            return TRUE; // we want 5s in WM_ENDSESSION, so return TRUE
        }

        if ((uMsg == WM_QUERYENDSESSION || uMsg == WM_ENDSESSION) && HLanguage != NULL &&
            LoadStringW(HLanguage, IDS_BLOCKSHUTDOWNSAVECFG, blockReason, _countof(blockReason)))
        {
            MyShutdownBlockReasonCreate(HWindow, blockReason);
        }

        HCURSOR hOldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
        CWaitWindow closingProgress(
            HWindow, IDS_CLOSINGEXTENSIONS, FALSE, ooStatic, TRUE);
        CShutdownProgressService shutdownProgressService(&closingProgress);
        CSalamanderGeneral shutdownProgressRegistry;
        BOOL shutdownProgressRegistered = FALSE;
        HWND oldPluginMsgBoxParent = PluginMsgBoxParent;
        BOOL shutdown = uMsg == WM_QUERYENDSESSION || uMsg == WM_ENDSESSION;
        if (shutdown)
        {
            // start a thread that will handle registry work while saving the configuration;
            // meanwhile this (main) thread will pump messages in the message loop
            RegistryWorkerThread.StartThread();
        }
        // SaveConfig performs the one complete plug-in/core save before any
        // panel or extension is torn down.  Unload must not repeat that work.
        closingProgress.SetProgressMax(
            7 /* number from CMainWindow::SaveConfig() -- MUST stay in sync! */);
        closingProgress.Create();
        shutdownProgressRegistered = shutdownProgressRegistry.RegisterService(
            SALAMANDER_SERVICE_SHUTDOWN_PROGRESS,
            SALAMANDER_SHUTDOWN_PROGRESS_VERSION_1_0,
            &shutdownProgressService, "Open Samandarin");
        GlobalSaveWaitWindow = &closingProgress;
        GlobalSaveWaitWindowProgress = 0;
        EnableWindow(HWindow, FALSE);

        // SaveConfiguration/Release of plug-ins may display a message box.
        PluginMsgBoxParent = closingProgress.HWindow;

        // declare a "critical shutdown" so all routines should respect it and terminate everything as quickly as possible
        CriticalShutdown = uMsg == WM_ENDSESSION && (lParam & ENDSESSION_CRITICAL) != 0;

        // Persist the complete live state before unloading a plug-in can
        // block, fail, or redirect its file systems to rescue paths.  This is
        // the only full shutdown save; CPluginData::Unload skips its duplicate
        // per-plug-in save while UnloadingPluginsForMainWindowClose is set.
        CapturePanelPathsForShutdown(Configuration.AutoSave);
        if (Configuration.AutoSave)
        {
            shutdownProgressService.ReportShutdownProgress(
                ssdpSavingConfiguration, NULL, 0, 0);
            const BOOL ordinaryClose =
                uMsg == WM_USER_CLOSE_MAINWND ||
                uMsg == WM_USER_FORCECLOSE_MAINWND;
            SaveConfig(closingProgress.HWindow, ordinaryClose);
        }

        // unload all plugins (paths in panels may point to fixed drives)
        SetDoNotLoadAnyPlugins(TRUE); // for now due to thumbnails
        UnloadingPluginsForMainWindowClose = TRUE;
        if (!Plugins.UnloadAll(closingProgress.HWindow,
                               &shutdownProgressService))
        {
            UnloadingPluginsForMainWindowClose = FALSE;
            SetDoNotLoadAnyPlugins(FALSE);

            if (uMsg == WM_QUERYENDSESSION)
                TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: unable to unload all plugins");

        EXIT_WM_USER_CLOSE_MAINWND:
            CapturePanelPathsForShutdown(FALSE);
            UnloadingPluginsForMainWindowClose = FALSE;
            PreserveDetachedPanelsOnShutdown = FALSE;
            if (shutdownProgressRegistered)
            {
                shutdownProgressRegistry.UnregisterService(
                    SALAMANDER_SERVICE_SHUTDOWN_PROGRESS,
                    &shutdownProgressService);
                shutdownProgressRegistered = FALSE;
            }
            GlobalSaveWaitWindow = NULL;
            GlobalSaveWaitWindowProgress = 0;
            EnableWindow(HWindow, TRUE);
            PluginMsgBoxParent = oldPluginMsgBoxParent;
            DestroyWindow(closingProgress.HWindow);
            SetCursor(hOldCursor);

            if (shutdown)
            {
                // stop the thread that handled registry work during configuration saving...
                RegistryWorkerThread.StopThread();
            }
            if (uMsg == WM_QUERYENDSESSION || uMsg == WM_ENDSESSION)
                MyShutdownBlockReasonDestroy(HWindow);

            if (uMsg != WM_ENDSESSION) // during critical shutdown we don't end stop-refresh (refreshes are sent to the panels)
            {
                EndStopRefresh();
                return 0; // refuse close/shutdown/logoff; any "forced shutdown" will be detected in WM_ENDSESSION
            }
            else
            {
                // wait for disk operations to finish; the drive system might kill our process before that
                while (ProgressDlgArray.RemoveFinishedDlgs() > 0)
                    Sleep(200);
                CriticalShutdown = FALSE; // just to be safe
                return 0;                 // application exit
            }
        }
        UnloadingPluginsForMainWindowClose = FALSE;
        shutdownProgressService.ReportShutdownProgress(
            ssdpClosingPanels, NULL, 0, 0);

        // if CShellExecuteWnd windows exist, offer to abort closing or send a bug report and terminate
        char reason[BUG_REPORT_REASON_MAX]; // problem reason + list of windows (multiline)
        strcpy(reason, "Some faulty shell extension has locked our main window.");
        if (EnumCShellExecuteWnd(closingProgress.HWindow,
                                 reason + (int)strlen(reason), BUG_REPORT_REASON_MAX - ((int)strlen(reason) + 1)) > 0)
        {
            // ask whether Salamander should continue or generate a bug report
            if (CriticalShutdown || // during critical shutdown there's no point in asking anything, let the system terminate us quietly
                SalMessageBox(closingProgress.HWindow,
                              LoadStr(IDS_SHELLEXTBREAK3), SALAMANDER_TEXT_VERSION,
                              MSGBOXEX_CONTINUEABORT | MB_ICONINFORMATION) != IDABORT)
            {
                if (uMsg == WM_QUERYENDSESSION)
                    TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: some faulty shell extension has locked our main window");
                goto EXIT_WM_USER_CLOSE_MAINWND; // we should continue
            }

            // and break here
            strcpy(BugReportReasonBreak, reason);
            TaskList.FireEvent(TASKLIST_TODO_BREAK, GetCurrentProcessId());
            // freeze this thread
            while (1)
                Sleep(1000);
        }

        CALL_STACK_MESSAGE1("WM_USER_CLOSE_MAINWND::3");

        if (DetachedPanels)
        {
            if (wParam == 0 && !detachedPanelsCloseConfirmed)
            {
                BOOL closeSalamander = FALSE;
                if (!ConfirmDetachedWindowClose(closingProgress.HWindow, &closeSalamander))
                    goto EXIT_WM_USER_CLOSE_MAINWND;
                if (!closeSalamander)
                {
                    SetPanelsDetached(FALSE);
                    goto EXIT_WM_USER_CLOSE_MAINWND;
                }
            }

            WINDOWPLACEMENT detachedPlace;
            memset(&detachedPlace, 0, sizeof(detachedPlace));
            detachedPlace.length = sizeof(WINDOWPLACEMENT);
            BOOL haveDetachedPlace = HRightDetachedWindow != NULL &&
                                     GetWindowPlacement(HRightDetachedWindow, &detachedPlace);
            PreserveDetachedPanelsOnShutdown = TRUE;
            SetPanelsDetached(FALSE);
            Configuration.DetachedPanels = TRUE;
            if (haveDetachedPlace)
                Configuration.DetachedWindowPlacement = detachedPlace;
        }

        // optame se panelu, jestli muzeme koncit
        int totalPanels = LeftPanelTabs.Count + RightPanelTabs.Count + GetDetachedTabCount();
        if (totalPanels > 0)
        {
            TDirectArray<CFilesWindow*> panels(totalPanels, totalPanels);
            TDirectArray<BOOL> detachFlags(totalPanels, totalPanels);
            for (int i = 0; i < LeftPanelTabs.Count; i++)
            {
                CFilesWindow* panel = LeftPanelTabs[i];
                if (panel != NULL && panel->HWindow != NULL && panel->ListBox != NULL)
                {
                    panels.Add(panel);
                    detachFlags.Add(FALSE);
                }
            }
            for (int i = 0; i < RightPanelTabs.Count; i++)
            {
                CFilesWindow* panel = RightPanelTabs[i];
                if (panel != NULL && panel->HWindow != NULL && panel->ListBox != NULL)
                {
                    panels.Add(panel);
                    detachFlags.Add(FALSE);
                }
            }
            for (int i = 0; i < GetDetachedTabCount(); ++i)
            {
                CFilesWindow* panel = GetDetachedTabAt(i);
                if (panel != NULL && panel->HWindow != NULL && panel->ListBox != NULL)
                {
                    panels.Add(panel);
                    detachFlags.Add(FALSE);
                }
            }

            BOOL canClose = TRUE;
            for (int i = 0; i < panels.Count; i++)
            {
                CFilesWindow* panel = panels[i];
                BOOL detachFS;
                if (!panel->PrepareCloseCurrentPath(closingProgress.HWindow, TRUE, FALSE, detachFS,
                                                    FSTRYCLOSE_UNLOADCLOSEFS /* zbytecne - pluginy (i FS) uz jsou unloadle */))
                {
                    canClose = FALSE;
                    for (int j = i - 1; j >= 0; j--)
                    {
                        CFilesWindow* preparedPanel = panels[j];
                        preparedPanel->CloseCurrentPath(closingProgress.HWindow, TRUE,
                                                        detachFlags[j], FALSE, FALSE, TRUE);
                    }
                    break;
                }
                detachFlags[i] = detachFS;
            }

            if (!canClose)
            {
                SetDoNotLoadAnyPlugins(FALSE);
                if (uMsg == WM_QUERYENDSESSION)
                    TRACE_I("WM_QUERYENDSESSION: cancelling shutdown: unable to close paths in panels");
                goto EXIT_WM_USER_CLOSE_MAINWND; // panels cannot be closed
            }

            for (int i = 0; i < panels.Count; i++)
            {
                CFilesWindow* panel = panels[i];
                if (panel->UseSystemIcons || panel->UseThumbnails)
                    panel->SleepIconCacheThread();
                panel->CloseCurrentPath(closingProgress.HWindow, FALSE, detachFlags[i], FALSE, FALSE, TRUE);

                panel->ListBox->SetItemsCount(0, 0, 0, TRUE);
                panel->SelectedCount = 0;
                PostMessage(panel->HWindow, WM_USER_UPDATEPANEL, 0, 0);
            }
        }

        CALL_STACK_MESSAGE1("WM_USER_CLOSE_MAINWND::4");

        // !!! WARNING: from this point (until DestroyWindow) no interruption must occur,
        // if the window opens up, the user would find both panels empty (listing released).
        // This is already violated during Shutdown / Log Off / Restart because we must distribute
        // messages, otherwise we are considered "not responding" and the system kills us prematurely.

        if (StrICmp(Configuration.SLGName, Configuration.LoadedSLGName) != 0) // if the user changed Salamander's language
        {
            Plugins.ClearLastSLGNames(); // so that a new fallback language will be selected for all plugins if needed
            Configuration.UseAsAltSLGInOtherPlugins = FALSE;
            Configuration.AltPluginSLGName[0] = 0;
        }

        shutdownProgressService.ReportShutdownProgress(
            ssdpFinishingShutdown, NULL, 0, 0);

        if (uMsg == WM_ENDSESSION)
            LoadSaveToRegistryMutex.Leave(); // pairs with Enter() called when WM_QUERYENDSESSION was received

        if (shutdown)
        {
            // stop the thread that handled registry work during configuration saving...
            RegistryWorkerThread.StopThread();
        }

        CALL_STACK_MESSAGE1("WM_USER_CLOSE_MAINWND::5");

        DiskCache.PrepareForShutdown(); // clean any empty tmp directories from disk

        //      if (TipOfTheDayDialog != NULL)
        //        DestroyWindow(TipOfTheDayDialog->HWindow);  // the dialog already saved its data (transfer happens there at runtime)

        MainWindowCS.SetClosed();

        CanDestroyMainWindow = TRUE; // it's now safe to call DestroyWindow on MainWindow

        if (LeftTabWindow != NULL && LeftTabWindow->HWindow != NULL)
            LeftTabWindow->DestroyWindow();
        if (RightTabWindow != NULL && RightTabWindow->HWindow != NULL)
            RightTabWindow->DestroyWindow();

        GlobalSaveWaitWindow = NULL;
        GlobalSaveWaitWindowProgress = 0;
        if (shutdownProgressRegistered)
        {
            shutdownProgressRegistry.UnregisterService(
                SALAMANDER_SERVICE_SHUTDOWN_PROGRESS,
                &shutdownProgressService);
            shutdownProgressRegistered = FALSE;
        }
        EnableWindow(HWindow, TRUE);
        PluginMsgBoxParent = oldPluginMsgBoxParent;
        DestroyWindow(closingProgress.HWindow);
        SetCursor(hOldCursor);

        DestroyWindow(HWindow);

        // WM_QUERYENDSESSION and WM_ENDSESSION: all Windows versions kill the process as soon as
        // the main window is destroyed during shutdown, so the following code is dead code in that case

        CriticalShutdown = FALSE; // just to be safe

        if (uMsg == WM_QUERYENDSESSION)
        {
            TRACE_I("WM_QUERYENDSESSION: allowing shutdown...");
            // main window already closed - nobody to deliver WM_ENDSESSION to, neither WaitInEndSession
            // and SaveCfgInEndSession needs to be set
            return TRUE; // if it gets this far, allow the shutdown
        }
        return 0; // return value for WM_USER_CLOSE_MAINWND, WM_USER_FORCECLOSE_MAINWND and WM_ENDSESSION
    }

    case WM_DESTROY:
    {
        if (!CanDestroyMainWindow)
        {
            // some crazy shell extension has just called DestroyWindow on Salamander's main window

            MSG msg; // flush the message queue (WMP9 buffered Enter and dismissed our OK)
            // while (PeekMessage(&msg, HWindow, 0, 0, PM_REMOVE));  // Petr: I replaced it by discarding key messages only; without TranslateMessage and DispatchMessage we risk an endless loop (discovered during unloading Automation with memory leaks; before showing the leak message box, an infinite loop occurred because WM_PAINT kept being added to the queue and we kept discarding it)
            while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE))
                ;

            // ask the user to send us a break report
            SalMessageBox(HWindow, LoadStr(IDS_SHELLEXTBREAK), SALAMANDER_TEXT_VERSION,
                          MB_OK | MB_ICONSTOP);

            // and break here
            strcpy(BugReportReasonBreak, "Some faulty shell extension destroyed our main window.");
            TaskList.FireEvent(TASKLIST_TODO_BREAK, GetCurrentProcessId());
            // freeze this thread
            // MainWindow no longer exists anyway; we would crash at the next opportunity
            while (1)
                Sleep(1000);
        }

        DriveFreeSpaceShutdown(); // stop notifications and bounded probes before HWND destruction
        UnregisterSessionNotification(HWindow);
        // CWindow detaches at WM_DESTROY, so its owner never sees WM_NCDESTROY.
        ReleaseDPIAwareWindowIcons(HWindow);
        KillTimer(HWindow, IDT_RESTOREWINDOWPLACEMENT);

        // notify the task list that we are exiting
        TaskList.SetProcessState(PROCESS_STATE_ENDING, NULL);

        UserMenuIconBkgndReader.EndProcessing();

        SHChangeNotifyRelease(); // we no longer accept Shell Notifications
        KillTimer(HWindow, IDT_ADDNEWMODULES);
        HANDLES(RevokeDragDrop(HWindow));
        if (Configuration.StatusArea)
            RemoveTrayIcon();
        //--- zruseni child-oken
        if (LeftTabWindow != NULL)
        {
            if (LeftTabWindow->HWindow != NULL)
                LeftTabWindow->DestroyWindow();
            delete LeftTabWindow;
            LeftTabWindow = NULL;
        }
        if (RightTabWindow != NULL)
        {
            if (RightTabWindow->HWindow != NULL)
                RightTabWindow->DestroyWindow();
            delete RightTabWindow;
            RightTabWindow = NULL;
        }
        if (EditWindow != NULL)
        {
            if (EditWindow->HWindow != NULL)
                DestroyWindow(EditWindow->HWindow);
            delete EditWindow;
            EditWindow = NULL;
        }
        if (TopToolBar != NULL)
        {
            if (TopToolBar->HWindow != NULL)
                DestroyWindow(TopToolBar->HWindow);
            delete TopToolBar;
            TopToolBar = NULL;
        }
        if (PluginsBar != NULL)
        {
            if (PluginsBar->HWindow != NULL)
                DestroyWindow(PluginsBar->HWindow);
            delete PluginsBar;
            PluginsBar = NULL;
        }
        if (ExtensionBar != NULL)
        {
            if (ExtensionBar->HWindow != NULL)
                DestroyWindow(ExtensionBar->HWindow);
            delete ExtensionBar;
            ExtensionBar = NULL;
        }
        if (MiddleToolBar != NULL)
        {
            if (MiddleToolBar->HWindow != NULL)
                DestroyWindow(MiddleToolBar->HWindow);
            delete MiddleToolBar;
            MiddleToolBar = NULL;
        }
        if (UMToolBar != NULL)
        {
            if (UMToolBar->HWindow != NULL)
                DestroyWindow(UMToolBar->HWindow);
            delete UMToolBar;
            UMToolBar = NULL;
        }
        if (HPToolBar != NULL)
        {
            if (HPToolBar->HWindow != NULL)
                DestroyWindow(HPToolBar->HWindow);
            delete HPToolBar;
            HPToolBar = NULL;
        }
        if (DriveBar != NULL)
        {
            if (DriveBar->HWindow != NULL)
                DestroyWindow(DriveBar->HWindow);
            delete DriveBar;
            DriveBar = NULL;
        }
        if (DriveBar2 != NULL)
        {
            if (DriveBar2->HWindow != NULL)
                DestroyWindow(DriveBar2->HWindow);
            delete DriveBar2;
            DriveBar2 = NULL;
        }
        if (BottomToolBar != NULL)
        {
            if (BottomToolBar->HWindow != NULL)
                DestroyWindow(BottomToolBar->HWindow);
            delete BottomToolBar;
            BottomToolBar = NULL;
        }
        if (MenuBar != NULL)
        {
            if (MenuBar->HWindow != NULL)
                DestroyWindow(MenuBar->HWindow);
            delete MenuBar;
            MenuBar = NULL;
        }
        SetMessagesParent(NULL);
        PostQuitMessage(0);
        break;
    }

    case WM_USER_ICON_NOTIFY:
    {
        UINT uID = (UINT)wParam;
        if (uID != TASKBAR_ICON_ID)
            break;
        UINT uMouseMsg = (UINT)lParam;
        if (uMouseMsg == WM_LBUTTONDOWN)
        {
            if (!IsWindowVisible(HWindow))
            {
                ShowWindow(HWindow, SW_SHOW);
                if (IsIconic(HWindow))
                    ShowWindow(HWindow, SW_RESTORE);
            }
            else
            {
                SetForegroundWindow(GetLastActivePopup(HWindow));
            }
        }
        if (uMouseMsg == WM_LBUTTONDBLCLK)
        {
            if (GetActiveWindow() == HWindow)
            {
                ShowWindow(HWindow, SW_MINIMIZE);
                ShowWindow(HWindow, SW_HIDE);
            }
        }
        if (uMouseMsg == WM_RBUTTONDOWN)
        {
            /* used by the export_mnu.py script which generates salmenu.mnu for the Translator;
               keep synchronized with the InsertMenu() call below...
MENU_TEMPLATE_ITEM TaskBarIconMenu[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_CONTEXTMENU_EXIT
  {MNTT_PE, 0
};
*/
            HMENU hMenu = CreatePopupMenu();
            InsertMenu(hMenu, 0, MF_BYPOSITION | MF_STRING, CM_EXIT, LoadStr(IDS_CONTEXTMENU_EXIT));

            POINT p;
            GetCursorPos(&p);

            DWORD cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_LEFTBUTTON | TPM_RIGHTBUTTON,
                                       p.x, p.y, 0, HWindow, NULL);
            DestroyMenu(hMenu);
            if (cmd != 0)
                PostMessage(HWindow, WM_COMMAND, CM_EXIT, 0);
        }
        break;
    }

#if (_MSC_VER < 1700)
    // handle messages sent from the file manager extension
    case FM_GETDRIVEINFOW:
    {
        TRACE_E("FM_GETDRIVEINFOW not implemented");
        break;
    }

    case FM_GETFILESELW:
    {
        TRACE_E("FM_GETFILESELW not implemented");
        break;
    }

    case FM_GETFILESELLFNW:
    {
        if (!GetActivePanel()->Is(ptDisk))
            return 0; // we operate only on the disk

        int index = (int)wParam;
        FMS_GETFILESELW* fs = (FMS_GETFILESELW*)lParam;
        CFilesWindow* activePanel = GetActivePanel();

        int count = activePanel->GetSelCount();
        if (count != 0)
        {
            // determine the index of the nth (index) selected item
            int totalCount = activePanel->Dirs->Count + activePanel->Files->Count;
            if (totalCount == 0 || index >= totalCount)
                return 0;
            int selectedCount = 0;
            int i;
            for (i = 0; i < totalCount; i++)
            {
                CFileData* f = (i < activePanel->Dirs->Count) ? &activePanel->Dirs->At(i) : &activePanel->Files->At(i - activePanel->Dirs->Count);
                if (f->Selected == 1)
                {
                    if (index == selectedCount)
                    {
                        index = i;
                        break;
                    }
                    selectedCount++;
                }
            }
        }
        else
        {
            index = GetActivePanel()->GetCaretIndex();
        }

        CFileData* f;
        f = (index < GetActivePanel()->Dirs->Count) ? &GetActivePanel()->Dirs->At(index) : &GetActivePanel()->Files->At(index - GetActivePanel()->Dirs->Count);

        char buff[MAX_PATH];
        strcpy(buff, GetActivePanel()->GetPath());
        if (buff[strlen(buff) - 1] != '\\')
            strcat(buff, "\\");
        strcat(buff, f->Name);
        MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, buff, -1, fs->szName, sizeof(fs->szName) / 2);
        fs->szName[sizeof(fs->szName) / 2 - 1] = 0;
        fs->ftTime = f->LastWrite;
        fs->dwSize = f->Size.LoDWord;
        fs->bAttr = (BYTE)(f->Attr & 0xFF);
        return 0;
    }

    case FM_GETFOCUS:
    {
        return FMFOCUS_DIR;
    }

    case FM_GETSELCOUNT:
    {
        TRACE_E("FM_GETSELCOUNT not implemented");
        return 0;
    }

    case FM_GETSELCOUNTLFN:
    {
        if (!GetActivePanel()->Is(ptDisk))
            return 0; // we operate only on the disk

        CFilesWindow* activePanel = GetActivePanel();

        if (activePanel->Dirs->Count + activePanel->Files->Count == 0)
            return 0;
        int count = GetActivePanel()->GetSelCount();
        if (count == 0)
        {
            int index = GetActivePanel()->GetCaretIndex();
            if (index == 0 && GetActivePanel()->Dirs->Count > 0 &&
                strcmp(GetActivePanel()->Dirs->At(0).Name, "..") == 0)
                count = 0;
            else
                count = 1;
        }
        return count;
    }

    case FM_REFRESH_WINDOWS:
    {
        CFilesWindow* panel = GetActivePanel();
        if (panel != NULL && panel->Is(ptDisk))
        {
            //--- refresh directories that are not automatically refreshed
            // a change in the directory shown in the panel and preferably its subdirectories (who knows what the system does)
            PostChangeOnPathNotification(panel->GetPath(), TRUE);
        }
        break;
    }

    case FM_RELOAD_EXTENSIONS:
    {
        break;
    }
#endif // _MSC_VER < 1700

    default:
    {
        if (uMsg == TaskbarRestartMsg && Configuration.StatusArea)
            AddTrayIcon();
        if (TaskbarBtnCreatedMsg != 0 && uMsg == TaskbarBtnCreatedMsg)
            TaskBarList3.Init(HWindow);
        break;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
}
