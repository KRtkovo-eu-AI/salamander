// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | 2026-12-13 | Remember whether a closed tab's workspace was inherited. | Reopening a group member must preserve the workspace's lifetime. | https://github.com/KRtkovo-eu-AI/salamander/issues/999 | GPT-6 (Codex) |
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-07 | Expose the group menu button action. | Route the left-side group icon to its member menu. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-07 | Track detached members of tab groups. | Keep group settings available when the last docked member is detached. | | GPT-6 (Codex) |
// | 2026-12-05 | Share workspace location snapshots and group lock state. | Preserve a member's workspace and membership through tab lifecycle actions. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Model tab groups as movable spans in the strip order. | Preserve mixed tab and group positions on both sides. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Expose isolated profile-version migration. | Keep existing profiles readable after configuration-root version changes. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |
// | 2026-12-05 | Represent tab groups as permanent stacks. | Give each group one button with member actions and explicit drop targets. | | openrouter/openai/gpt-6.2-sol-pro |
// | 2026-12-05 | Preserve collapsed groups when activating their last tab. | Let the group chip activate its recent member without expanding the strip. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Keep group-menu drag helpers inside CMainWindow. | Preserve private tab-window access while resolving callback errors. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Expose group-menu tab selection and creation hooks. | Let the chip arrow access group members and create a tab in that group. | | openai/gpt-6-luna-pro |
// | 2026-12-05 | Allow tab-layout refreshes to resize their host windows. | Reflow panel layouts when the configured tab bar height changes. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Add the stackable-tab group model and command surface. | Group panel tabs into collapsible chips that coexist with project workspaces. | | openai/gpt-6-luna-pro |
// | 2026-11-28 | Preserve project-workspace settings in closed-tab snapshots. | Undo Close Tab must restore the fixed root and its active navigation restriction. | https://github.com/KRtkovo-eu-AI/salamander/issues/853 | openai/gpt-6-luna-pro |
// | 2026-11-08 | Identify explicit panel refresh commands. | Prompt for a fresh archive read only on user refresh. | | GPT-6.1 Sol (Codex) |
// | 2026-11-26 | Expose live history tab lookup and activation. | Route the original-tab command using the stable history ID. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Limit shared history reconstruction to legacy profiles. | Keep saved shared history authoritative when switching scope. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Expose source tab colors with history titles. | Use current colors while capturing closed sources. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Expose persistent tab identity and title lookup. | Carry the history identity through Undo Close Tab. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-26 | Expose a live tab name lookup by identity. | Resolve history sources in either panel and in detached tabs. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-15 | Explain protected panel refresh. | Keep background notifications noninteractive. | #731 | GPT-6 |
// | 2026-11-07 | Track the temporary Find notice separately from the normal caption. | Preserve custom and detached-window titles. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |

#pragma once

#include <memory>
#include <string>
#include <vector>

#include "fileswnd.h"
#include "branch_view.h"
#include "cfgdlg.h"

#define HOT_PATHS_COUNT 30

#define TASKBAR_ICON_ID 0x0000

extern const int SPLIT_LINE_WIDTH;
extern const int MIN_WIN_WIDTH;

struct CCommandLineParams;
class CSalamanderRegistryExAbstractA;
class CSalamanderRegistryExAbstractW;
#ifdef UNICODE
typedef CSalamanderRegistryExAbstractW CSalamanderRegistryExAbstractProfile;
#else
typedef CSalamanderRegistryExAbstractA CSalamanderRegistryExAbstractProfile;
#endif

// if the user disallows multiple instances, just activate the previous one
BOOL CheckOnlyOneInstance(const CCommandLineParams* cmdLineParams);
BOOL MCDMigrateProfileConfiguration(CSalamanderRegistryExAbstractProfile* profileRegistry,
                                    BOOL* hasConfiguration, BOOL* migrated);

// sends the WM_USER_CFGCHANGED message to open internal viewer and find windows
void BroadcastConfigChanged();

// universal callback for message boxes
void CALLBACK MessageBoxHelpCallback(LPHELPINFO helpInfo);

//
// ****************************************************************************

class CEditWindow;
class CFilesWindow;
struct CUserMenuItem;
class CUserMenuItems;
class CViewerMasks;
class CEditorMasks;
class CHighlightMasks;
class CMainToolBar;
class CPluginsBar;
class CExtensionBar;
class CBottomToolBar;
class CUserMenuBar;
class CHotPathsBar;
class CDriveBar;
class CMenuPopup;
class CMenuBar;
class CMenuNew;
class CToolTip;
class CAnimate;
class CTabWindow;
struct STabStripDropTarget;

struct CDetachedTabInfo
{
    CFilesWindow* Panel;
    CPanelSide OriginalSide;
    int OriginalIndex;
    HWND HWindow;
    HIMAGELIST HGrayToolBarImageList;
    HIMAGELIST HHotToolBarImageList;
    int WindowDPI;
    BOOL DPIRefreshPosted;
    BOOL RememberOperationTarget;
    ULONGLONG LastOperationTargetTabId;
    WINDOWPLACEMENT Placement;

    CDetachedTabInfo()
        : Panel(NULL), OriginalSide(cpsLeft), OriginalIndex(-1), HWindow(NULL),
          HGrayToolBarImageList(NULL), HHotToolBarImageList(NULL), WindowDPI(0),
          DPIRefreshPosted(FALSE), RememberOperationTarget(FALSE), LastOperationTargetTabId(0)
    {
        memset(&Placement, 0, sizeof(Placement));
    }
};

//****************************************************************************
//
// CToolTipWindow
//

class CToolTipWindow : public CWindow
{ // displays the tooltip independently of the cursor position
public:
    CToolTipWindow() : CWindow(ooStatic) { ToolWindow = NULL; }

    void SetToolWindow(HWND toolWindow) { ToolWindow = toolWindow; }

protected:
    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    HWND ToolWindow; // TTM_WINDOWFROMPOINT always returns this window
};

//****************************************************************************
//
// CHotPathItem
//

// used in the configuration dialog and specifies the maximum allowed length of CHotPathItem::Path
// we keep some margin because the path may contain long variables that will "shrink" to just a few characters after expansion,
// for example $[SystemDrive] -> C:
#define HOTPATHITEM_MAXPATH (2 * SAL_MAX_PATH)

struct CHotPathItem
{
    // Name and Path are allocated to save memory (people expect unlimited hot paths)
    // moreover, in the case of Path, MAX_PATH would be too small (escaping + variables)
    char* Name;   // name under which the path appears in the menu
    char* Path;   // path escaped (double '$' characters) for variables like $(SalDir), etc.
    BOOL Visible; // is the path present in the ChangeDrive menu

    CHotPathItem()
    {
        Name = NULL;
        Path = NULL;
        Visible = TRUE;
    }

    void CopyFrom(const CHotPathItem* src)
    {
        Empty();
        Name = DupStr(src->Name);
        Path = DupStr(src->Path);
        Visible = src->Visible;
    }

    void Empty()
    {
        if (Name != NULL)
        {
            free(Name);
            Name = NULL;
        }
        if (Path != NULL)
        {
            free(Path);
            Path = NULL;
        }
        Visible = TRUE;
    }
};

//****************************************************************************
//
// CHotPathItems
//

class CHotPathItems
{
protected:
    CHotPathItem Items[HOT_PATHS_COUNT];

public:
    ~CHotPathItems()
    {
        Empty();
    }

    // deallocates held data
    void Empty()
    {
        int i;
        for (i = 0; i < HOT_PATHS_COUNT; i++)
            Items[i].Empty();
    }

    // sets the attributes
    void Set(DWORD index, const char* name, const char* path)
    {
        if (Items[index].Name != NULL)
            free(Items[index].Name);
        if (Items[index].Path != NULL)
            free(Items[index].Path);
        Items[index].Name = DupStr(name);
        Items[index].Path = DupStr(path);
    }

    void Set(DWORD index, const char* name, const char* path, BOOL visible)
    {
        Set(index, name, path);
        Items[index].Visible = visible;
    }

    void SetPath(DWORD index, const char* path)
    {
        if (Items[index].Path != NULL)
            free(Items[index].Path);
        Items[index].Path = DupStr(path);
    }

    void SetVisible(DWORD index, BOOL visible)
    {
        Items[index].Visible = visible;
    }

    void GetName(int index, char* buffer, int bufferSize)
    {
        if (index < 0 || index >= HOT_PATHS_COUNT || Items[index].Name == NULL)
        {
            if (bufferSize > 0)
                *buffer = 0;
        }
        else
        {
            if (bufferSize > 0)
                lstrcpyn(buffer, Items[index].Name, bufferSize);
        }
    }

    void GetPath(int index, char* buffer, int bufferSize)
    {
        if (index < 0 || index >= HOT_PATHS_COUNT || Items[index].Path == NULL)
        {
            if (bufferSize > 0)
                *buffer = 0;
        }
        else
        {
            if (bufferSize > 0)
                lstrcpyn(buffer, Items[index].Path, bufferSize);
        }
    }

    int GetNameLen(int index)
    {
        if (index >= 0 && index < HOT_PATHS_COUNT && Items[index].Name != NULL)
            return lstrlen(Items[index].Name);
        else
            return 0;
    }

    int GetPathLen(int index)
    {
        if (index >= 0 && index < HOT_PATHS_COUNT && Items[index].Path != NULL)
            return lstrlen(Items[index].Path);
        else
            return 0;
    }

    // returns the index of an unassigned hot path or -1 if all are assigned
    int GetUnassignedHotPathIndex();

    BOOL GetVisible(int index) { return Items[index].Visible; }
    BOOL CleanName(char* name); // trims spaces and returns TRUE if the name is valid

    BOOL SwapItems(int index1, int index2); // swaps two items in the array

    // 'emptyItems' - also add unassigned paths (for assignment)
    // 'emptyEcho' - if the menu is empty, it outputs information that it is empty
    // 'customize' - append a separator and customize option
    // 'topSeparator' - if it inserts some path, it puts a separator above it
    // 'forAssign' - called from Assign Hot Path in the directory line context menu
    void FillHotPathsMenu(CMenuPopup* menu, int minCommand, BOOL emptyItems = FALSE, BOOL emptyEcho = TRUE,
                          BOOL customize = TRUE, BOOL topSeparator = FALSE, BOOL forAssign = FALSE);

    BOOL Save(HKEY hKey);     // saves the entire array
    BOOL Load(HKEY hKey);     // loads the entire array
    BOOL Load1_52(HKEY hKey); // loads the entire array from version 1.52

    void Load(CHotPathItems& source)
    {
        int i;
        for (i = 0; i < HOT_PATHS_COUNT; i++)
            Items[i].CopyFrom(&source.Items[i]);
    }
};

//*****************************************************************************
//
// UM_GetNextFileName - function type that gradually returns file names for U.M.
//
// index - order of the next name (starting from zero and increasing by one)
// path  - buffer for the path [MAX_PATH]
// name  - buffer for the file name [MAX_PATH]
// param - helper pointer for user data
//
// returns success - continue retrieving more names? (returns FALSE - ends the enumeration)

typedef BOOL (*UM_GetNextFileName)(int index, char* path, char* name, void* param);

struct CUMDataFromPanel
{
    CFilesWindow* Window;
    int* Index;
    int Count;

    CUMDataFromPanel(CFilesWindow* window)
    {
        Count = -1;
        Index = NULL;
        Window = window;
    }
    ~CUMDataFromPanel()
    {
        if (Index != NULL)
            delete[] (Index);
    }
};

BOOL GetNextFileFromPanel(int index, char* path, char* name, void* param);

struct CUserMenuAdvancedData;
struct IContextMenu2;

class CMainWindowAncestor : public CWindow
{
private:
    CFilesWindow* ActivePanel; // either LeftPanel or RightPanel

public:
    // NOTE: call this only when the request cannot be handled via FocusPanel
    // and ChangePanel (useful when EditMode is TRUE). When calling, verify that
    // the panel is wide enough and so on (see FocusPanel)
    void SetActivePanel(CFilesWindow* active)
    {
        ActivePanel = active;
    }
    CFilesWindow* GetActivePanel()
    {
        return ActivePanel;
    }
};

//class CTipOfTheDayDialog;
class CDetachedFSList;
class CPathHistory;
struct CWorkingDirectorySource;

enum CMainWindowsHitTestEnum
{
    mwhteNone,
    mwhteTopRebar,      // it's in the rebar but on no band
    mwhteMenu,          // in the rebar on the Menu band
    mwhteTopToolbar,    // in the rebar on the TopToolbar band
    mwhtePluginsBar,    // in the rebar on the PluginsBar band
    mwhteExtensionBar,  // in the rebar on the ExtensionBar band
    mwhteMiddleToolbar, // Middle Bar on the split bar
    mwhteUMToolbar,     // in the rebar on the UserMenuBar band
    mwhteHPToolbar,     // in the rebar on the HotPathsBar band
    mwhteDriveBar,      // in the rebar on the Drive Bar band
    mwhteWorker,        // in the rebar on the Worker band
    mwhteCmdLine,
    mwhteBottomToolbar,
    mwhteSplitLine,
    mwhteLeftDirLine,
    mwhteLeftHeaderLine,
    mwhteLeftStatusLine,
    mwhteLeftWorkingArea,
    mwhteRightDirLine,
    mwhteRightHeaderLine,
    mwhteRightStatusLine,
    mwhteRightWorkingArea,
};

struct CChangeNotifData
{
    std::string Path; // owned: queued notifications must not truncate long UTF-8 disk paths
    BOOL IncludingSubdirs;
};

typedef std::vector<CChangeNotifData> CChangeNotifArray;

//
// ****************************************************************************
// CDynString
//
// helper object for a dynamically allocated string

struct CDynString
{
    char* Buffer;
    int Length;
    int Allocated;

    CDynString()
    {
        Buffer = NULL;
        Length = 0;
        Allocated = 0;
    }

    ~CDynString()
    {
        if (Buffer != NULL)
            free(Buffer);
    }

    BOOL Append(const char* str, int len); // returns TRUE on success; if 'len' is -1 the length is calculated using "len = strlen(str)"

    const char* GetString() const { return Buffer; }
};

// flags for CompareDirectories methods
#define COMPARE_DIRECTORIES_BYTIME 0x00000001       // compare by date and time
#define COMPARE_DIRECTORIES_BYCONTENT 0x00000002    // compare file contents
#define COMPARE_DIRECTORIES_BYATTR 0x00000004       // compare attributes
#define COMPARE_DIRECTORIES_SUBDIRS 0x00000008      // include subdirectories
#define COMPARE_DIRECTORIES_SUBDIRS_ATTR 0x00000010 // subdirectory attributes
#define COMPARE_DIRECTORIES_BYSIZE 0x00000020       // compare file sizes
#define COMPARE_DIRECTORIES_ONEPANELDIRS 0x00000040 // mark directories that exist only in one panel (does not check subdirectories)
#define COMPARE_DIRECTORIES_IGNFILENAMES 0x00000080 // ignore file names matching Configuration.CompareIgnoreFilesMasks
#define COMPARE_DIRECTORIES_IGNDIRNAMES 0x00000100  // ignore directory names matching Configuration.CompareIgnoreDirsMasks

class CMainWindow : public CMainWindowAncestor
{
public:
    BOOL EditMode;             // the edit window is active, the rest just simulates
    BOOL EditPermanentVisible; // the edit window is always visible
    BOOL HelpMode;             // if TRUE, then Shift+F1 help mode is active

    CFilesWindow *LeftPanel,
        *RightPanel;
    TIndirectArray<CFilesWindow> LeftPanelTabs;
    TIndirectArray<CFilesWindow> RightPanelTabs;
    // Group metadata is side-local. Members of each non-default group form
    // one contiguous range in the tab array, shown as one button in that order.
    // The locked index-0 tab is always standalone (zero group id).
    struct SPanelTabGroup
    {
        GUID Id = GUID{};
        std::wstring Name;
        COLORREF Color = 0;
        bool HasColor = false;
        GUID ActiveTabId = {}; // history identity of the last displayed member
    };
    std::vector<SPanelTabGroup> LeftTabGroups;
    std::vector<SPanelTabGroup> RightTabGroups;
    struct SPanelTabDisplayItem
    {
        int ModelIndex; // -1 for a group button
        GUID GroupId;   // zero for a standalone tab
    };
    std::vector<SPanelTabDisplayItem> LeftTabDisplayMap;
    std::vector<SPanelTabDisplayItem> RightTabDisplayMap;
    struct SPanelTabLocation
    {
        std::wstring DiskPathW;
        std::string GeneralPath;
        std::string ArchiveFile;
        std::string ArchiveDirectory;
    };
    struct SClosedPanelTab
    {
        int InsertIndex;
        GUID HistoryTabId;
        SPanelTabGroup Group;
        int GroupMemberIndex = 0;
        SPanelTabLocation Location;
        CBranchViewRestoreState BranchState;
        int ViewTemplateIndex;
        CSortType SortType;
        DWORD SortCustomData;
        BOOL ReverseSort;
        BOOL StatusLineVisible;
        BOOL DirectoryLineVisible;
        BOOL HeaderLineVisible;
        bool FilterEnabled;
        std::string FilterMasks;
        bool FilterExtendedMode;
        bool HasCustomColor;
        COLORREF CustomColor;
        bool HasCustomPrefix;
        std::wstring CustomPrefix;
        std::wstring ProjectWorkspaceRoot;
        bool ProjectWorkspaceRestricted;
        bool ProjectWorkspaceInheritedFromGroup;
        bool UserWorkedOnPath;
        std::unique_ptr<CPathHistory> PathHistory;
        std::unique_ptr<CPathHistory> WorkDirHistory;
    };
    std::vector<SClosedPanelTab> ClosedPanelTabs[2];
    CEditWindow* EditWindow;
    CMainToolBar* TopToolBar;
    CPluginsBar* PluginsBar;
    CExtensionBar* ExtensionBar;
    CMainToolBar* MiddleToolBar;
    CUserMenuBar* UMToolBar;
    CHotPathsBar* HPToolBar;
    CDriveBar* DriveBar;
    CDriveBar* DriveBar2;
    CBottomToolBar* BottomToolBar;
    //CAnimate       *AnimateBar;

    HWND HTopRebar;
    CMenuBar* MenuBar;
    UINT TaskbarRestartMsg; // sent by Explorer when taskbar icons need to be restored

    CToolTip* ToolTip; // always exists and is created-all controls use this single tooltip
    std::wstring MainWindowBaseTitle;
    std::wstring FindWatchdogNotice;
    void UpdateMainWindowCaption();

    BOOL Created;
    BOOL RestoringPanelPaths; // suppress repeated Tree View rebuilds while LoadConfig restores panels
    BOOL StartupWindowCloaked; // TRUE while the fully initialized startup UI is hidden behind the splash
    int StartupShowCmd;       // persisted startup state after command-line override processing
    BOOL DetachedPanels;      // TRUE = left and right sides are hosted in separate top-level windows
    BOOL CreatingDetachedChrome; // suppress detached-window activation while its child chrome is being built
    BOOL DetachedPanelsSwapFixNeeded; // TRUE after Swap Sides while detached; reattach replays a double swap to refresh layout state
    BOOL WindowPosSizeUpdatePending; // TRUE when WM_WINDOWPOSCHANGED posted a deferred WM_SIZE
    BOOL LayoutWindowsInProgress; // blocks synchronous rebar/layout notification recursion
    BOOL MainWindowSizeInProgress; // blocks a reentrant WM_SIZE while child controls are being laid out
    BOOL DetachedDPIRefreshInProgress;
    BOOL DetachedDPIRefreshPosted;
    BOOL DetachedTabDPIRefreshPosted;

    CHotPathItems HotPaths;
    CViewTemplates ViewTemplates;

    CUserMenuItems* UserMenuItems;
    CViewerMasks* ViewerMasks;
    CRITICAL_SECTION ViewerMasksCS; // section used only for synchronizing access to 'ViewerMasks' (writes anywhere and reads outside the main thread)
    CViewerMasks* AltViewerMasks;
    CEditorMasks* EditorMasks;
    CHighlightMasks* HighlightMasks;

    CDetachedFSList* DetachedFSList; // list of "detached" FS for Alt+F1/F2 (for reattachment)

    CFileHistory* FileHistory; // history of files that were viewed or edited

    CPathHistory* DirHistory; // history of visited directories
    BOOL CanAddToDirHistory;  // TRUE only after Salamander starts (to avoid registering path changes while loading the configuration)

    CMenuNew* ContextMenuNew;          // handles commands from the New menu
    IContextMenu2* ContextMenuChngDrv; // handles commands from the Change Drive Menu

    char SelectionMask[MAX_PATH]; // mask for select/deselect

    BOOL CanClose;                    // can the main window be closed? (has the application fully started?)
    BOOL CanCloseButInEndSuspendMode; // TRUE if CanClose was TRUE but is temporarily FALSE because a message loop is running while processing WM_USER_END_SUSPMODE
    BOOL SaveCfgInEndSession;         // TRUE = configuration should be saved in WM_ENDSESSION
    BOOL WaitInEndSession;            // TRUE = WM_ENDSESSION should wait for disk operations to finish
    BOOL DisableIdleProcessing;       // TRUE = skip idle processing (the app is shutting down and it would only slow things down)
                                      //    CTipOfTheDayDialog *TipOfTheDayDialog;

    BOOL PanelConfigPathsRestoredLeft;
    BOOL PanelConfigPathsRestoredRight;

    BOOL DragMode;
    int DragSplitX;

    // this function is disabled for now-the implementation would require modifying the displayed menu
    //    HWND           DrivesControlHWnd;   // handle of the Alt+F1/F2 window if displayed, otherwise NULL

    HWND HDisabledKeyboard; // handle of the window that disabled keyboard processing
                            // if the Escape key is pressed this window
                            // receives the WM_CANCELMODE message

    int CmdShow; // value received in WinMain

    int ActivateSuspMode; // counter of WM_ACTIVATEAPP activations/deactivations; some messages may get lost

    RECT WindowRect; // current window position

    BOOL CaptionIsActive; // is the main window caption active?

    // variables related to sending notifications about path changes (both FS and disk paths)
    CChangeNotifArray ChangeNotifArray;    // array of messages about path changes
    CRITICAL_SECTION DispachChangeNotifCS; // critical section for work with ChangeNotifArray
    int LastDispachChangeNotifTime;        // time of the last message dispatch
    BOOL NeedToResentDispachChangeNotif;   // TRUE = WM_USER_DISPACHCHANGENOTIF must be posted again

    BOOL DoNotLoadAnyPlugins; // TRUE = do not load any plugins (e.g. thumbnail loaders); WARNING: modify via SetDoNotLoadAnyPlugins()

    DWORD SHChangeNotifyRegisterID; // returned by SHChangeNotifyRegister
    BOOL IgnoreWM_SETTINGCHANGE;
    BOOL SettingChangeInProgress;

    BOOL LockedUI;
    HWND LockedUIToolWnd;
    char* LockedUIReason;

    CITaskBarList3 TaskBarList3; // controls progress on the taskbar since Windows 7

protected:
    int WindowWidth, // due to split change
        WindowHeight,
        TopRebarHeight,
        BottomToolBarHeight,
        EditHeight,
        PanelsHeight,
        SplitPositionPix,
        DragAnchorX;
    double SplitPosition,              // current split position (0..1)
        BeforeZoomSplitPosition,       // split position before panel zoom
        BeforeZoomVisibleLeftRatio,    // visible left panel ratio before panel zoom (tree view aware)
        DragSplitPosition;             // shown in the tooltip
    CToolTipWindow ToolTipWindow;
    BOOL KeepSplitPositionCenteredOnVisiblePanes;
    int PanelZoomedState; // 0 = none, 1 = left panel, 2 = right panel
    HWND HLeftDetachedWindow;
    HWND HRightDetachedWindow;
    HWND HDetachedTopRebar;
    CMenuBar* DetachedMenuBar;
    CMainToolBar* DetachedTopToolBar;
    CPluginsBar* DetachedPluginsBar;
    CExtensionBar* DetachedExtensionBar;
    CUserMenuBar* DetachedUMToolBar;
    CHotPathsBar* DetachedHPToolBar;
    CDriveBar* DetachedDriveBar;
    CDriveBar* DetachedDriveBar2;
    CBottomToolBar* DetachedBottomToolBar;
    CEditWindow* DetachedEditWindow;
    HIMAGELIST HDetachedGrayToolBarImageList;
    HIMAGELIST HDetachedHotToolBarImageList;
    HIMAGELIST HDetachedBottomTBImageList;
    HIMAGELIST HDetachedHotBottomTBImageList;
    int DetachedWindowDPI;
    BOOL PreserveDetachedPanelsOnShutdown;
    CFilesWindow* DetachedTabPanel;
    CPanelSide DetachedTabOriginalSide;
    int DetachedTabOriginalIndex;
    HWND HDetachedTabWindow;
    HIMAGELIST HDetachedTabGrayToolBarImageList;
    HIMAGELIST HDetachedTabHotToolBarImageList;
    int DetachedTabWindowDPI;
    CFilesWindow* MainWindowTitlePanel;
    std::vector<CDetachedTabInfo> DetachedTabs;
    CRITICAL_SECTION DetachedTabsCS;

    BOOL FirstActivateApp; // WM_ACTIVATEAPP uses this variable during startup

    BOOL IdleStatesChanged;    // set by the CheckAndSet() method
    BOOL PluginsStatesChanged; // the plugin bar needs to be rebuilt

    CTabWindow* LeftTabWindow;
    CTabWindow* RightTabWindow;

    HWND HTreeView;
    HWND HTreeSplit;
    BOOL TreeViewActive;
    BOOL TreeViewDisableNotify;
    BOOL TreeViewSplitDragging;
    int TreeViewSplitOffset;
    int TreeViewWidth;

    bool PanelTabCrossDragActive;
    CPanelSide PanelTabCrossDragSourceSide;
    int PanelTabCrossDragSourceIndex; // -1 when dragging a whole group
    int PanelTabCrossDragStoredInsertIndex;
    UINT PendingPanelTabContextCommand;
    ULONGLONG PendingPanelTabContextTabId;
    CPanelSide PendingPanelTabContextSide;
    HWND HPanelTabDetachPreview;

public:
    CMainWindow();
    ~CMainWindow();

    void EnterViewerMasksCS() { HANDLES(EnterCriticalSection(&ViewerMasksCS)); }
    void LeaveViewerMasksCS() { HANDLES(LeaveCriticalSection(&ViewerMasksCS)); }
    BOOL GetViewersAssoc(int wantedViewerType, CDynString* strViewerMasks); // helper: collects all masks associated with the given viewer type "wantedViewerType"; returns TRUE on success (when enough memory for the string)

    void ClearHistory(); // clears all histories

    void GetSplitRect(RECT& r);
    void GetPanelWidthsFromSplitPosition(double splitPosition, int& leftWidth, int& rightWidth);
    double GetVisibleLeftPanelRatio();
    double GetSplitPositionForVisibleLeftPanelRatio(double leftVisibleRatio);
    double GetVisiblePanesCenteredSplitPosition();
    void UpdateCenteredSplitPosition();
    void RestoreVisiblePanelRatio(double visibleLeftRatio);

    BOOL IsGood();

    // sends information about a change on the path 'path' (if 'includingSubdirs' is TRUE,
    // changes may occur in subdirectories as well); the information is distributed to panels
    // and to all opened FS from plugins (both panels and FS can respond by refreshing their content);
    // can be called from any thread
    void PostChangeOnPathNotification(const char* path, BOOL includingSubdirs);

    // these functions have no effect if CFilesWindow::CanBeFocused is not satisfied
    void ChangePanel(BOOL force = FALSE);                                   // respects EditMode; activates the inactive panel; (ignores ZOOM if force is TRUE)
    void FocusPanel(CFilesWindow* focus, BOOL testIfMainWndActive = FALSE); // clears EditMode because focus is put into the panel
    void FocusLeftPanel();                                                  // calls FocusPanel for the left panel

    CFilesWindow* AddPanelTab(CPanelSide side, int index = -1, const GUID& groupId = GUID{});
    BOOL CreatePanelTab(CPanelSide side, const char* path, int insertIndex, ULONGLONG* tabId);
    BOOL ReorderPanelTab(ULONGLONG tabId, int newIndex);
    BOOL MovePanelTab(ULONGLONG tabId, CPanelSide targetSide, int targetIndex);
    BOOL ClosePanelTabById(ULONGLONG tabId);
    bool InsertPanelTabInstance(CPanelSide side, int index, CFilesWindow* panel, bool preserveLockState,
                                const SPanelTabGroup* copyGroup = NULL);
    void SwitchPanelTab(CFilesWindow* panel, bool postRefreshMessage = true);
    void ClosePanelTab(CFilesWindow* panel, bool storeForReopen = true);
    void EnsurePanelAutomaticRefresh(CFilesWindow* panel);
    void EnsurePanelRefreshAndRequest(CFilesWindow* panel, bool rebuildDriveBars,
                                      bool postRefreshMessage = false);
    // Only explicit refresh may request a new protected archive read.
    void RequestPanelRefresh(CFilesWindow* panel, bool rebuildDriveBars,
                             bool postRefreshMessage = false, bool explicitRefresh = false);
    std::wstring GetPanelTabDisplayText(CFilesWindow* panel) const;
    CWorkingDirectorySource GetWorkingDirectoryTabSource(CFilesWindow* panel) const;
    CWorkingDirectorySource GetWorkingDirectoryTabSourceById(const GUID& tabId) const;
    CFilesWindow* FindPanelTabByHistoryId(const GUID& tabId) const;
    CFilesWindow* ActivatePanelTabByHistoryId(const GUID& tabId);
    void RememberWorkingDirectoryTabSource(CFilesWindow* panel);
    void UpdatePanelTabTitle(CFilesWindow* panel);
    void UpdatePanelTabColor(CFilesWindow* panel);
    void RefreshPanelTabLayout(bool resizePanelWindows = false);
    void OnPanelTabSelected(CPanelSide side, int index);
    void OnPanelTabContextMenu(CPanelSide side, int index, const POINT& screenPt);
    void OnPanelTabNewTabAreaContextMenu(CPanelSide side, const POINT& screenPt);
    void OnPanelTabDragStarted(CPanelSide side, int index);
    bool IsPanelTabDragActive() const { return PanelTabCrossDragActive; }
    void OnPanelTabDragUpdated(CPanelSide side, int index, POINT screenPt);
    bool TryCompletePanelTabDrag(CPanelSide side, int index, POINT screenPt);
    bool TryCompletePanelTabGroupDrag(CPanelSide side, const GUID& groupId, POINT screenPt);
    bool CanMovePanelTabGroup(CPanelSide side, const GUID& groupId) const;
    void CancelPanelTabDrag();
    void GetDetachedTabWindowRect(const POINT* dropPoint, CFilesWindow* sourcePanel, RECT* windowRect) const;
    void ShowPanelTabDetachPreview(POINT screenPt);
    void HidePanelTabDetachPreview();
    BOOL DetachPanelTab(CFilesWindow* panel, const POINT* dropPoint = NULL, BOOL showWindow = TRUE);
    BOOL ReattachDetachedTab(CPanelSide targetSide, BOOL activate = TRUE);
    BOOL ReattachDetachedTab(CFilesWindow* panel, CPanelSide targetSide, BOOL activate = TRUE);
    void CloseDetachedTab();
    void CloseDetachedTab(CFilesWindow* panel);
    BOOL IsDetachedTabActive() { return DetachedTabPanel != NULL && GetActivePanel() == DetachedTabPanel; }
    CFilesWindow* GetDetachedTabPanel() const { return DetachedTabPanel; }
    CPanelSide GetDetachedTabOriginalSide() const { return DetachedTabOriginalSide; }
    int GetDetachedTabCount() const { return (int)DetachedTabs.size(); }
    CFilesWindow* GetDetachedTabAt(int index) const
    {
        return index >= 0 && index < (int)DetachedTabs.size() ? DetachedTabs[index].Panel : NULL;
    }
    BOOL IsDetachedTabPanel(CFilesWindow* panel) const { return FindDetachedTab(panel) != NULL; }
    CPanelSide GetDetachedTabOriginalSide(CFilesWindow* panel) const;
    CFilesWindow* SelectDetachedOperationTarget(CFilesWindow* sourcePanel, UINT command,
                                                 BOOL forceDialog = FALSE);
    CDetachedTabInfo* FindDetachedTab(CFilesWindow* panel);
    const CDetachedTabInfo* FindDetachedTab(CFilesWindow* panel) const;
    CDetachedTabInfo* FindDetachedTab(HWND hWnd);
    const CDetachedTabInfo* FindDetachedTab(HWND hWnd) const;
    BOOL SelectDetachedTab(HWND hWnd);
    CFilesWindow* FindDetachedTabPanelByPluginFS(CPluginFSInterfaceAbstract* pluginFS);
    int GetPanelTabIndex(CPanelSide side, CFilesWindow* panel) const;
    int GetPanelTabCount(CPanelSide side) const;
    CFilesWindow* GetPanelTabAt(CPanelSide side, int index) const;
    void CommandNewTab(CPanelSide side, bool addAtEnd = false, const GUID* targetGroup = NULL,
                       ULONGLONG sourceTabId = 0);
    void CommandCloseTab(CPanelSide side);
    void CommandCloseAllTabsExceptDefault(CPanelSide side);
    void CommandCloseAllTabsExceptThisAndDefault(CPanelSide side, CFilesWindow* keepPanel = NULL);
    void CommandNextTab(CPanelSide side);
    void CommandPrevTab(CPanelSide side);
    bool TrySwitchPanelTabByMouseWheel(POINT screenPt, WPARAM wParam);
    BOOL ShouldSuppressPanelTabMouseWheelContextMenu(POINT screenPt);
    void ResetPanelTabMouseWheelContextMenuSuppression();
    void CommandDuplicateTab(CPanelSide side, int index = -1);
    bool CommandReopenClosedTab(CPanelSide side);
    void CommandSetPanelTabColor(CFilesWindow* panel);
    void CommandClearPanelTabColor(CFilesWindow* panel);
    void CommandSetPanelTabPrefix(CFilesWindow* panel);
    void CommandClearPanelTabPrefix(CFilesWindow* panel);
    void CommandSetPanelProjectWorkspace(CFilesWindow* panel);
    void CommandClearPanelProjectWorkspace(CFilesWindow* panel);
    void CommandTogglePanelProjectWorkspaceRestriction(CFilesWindow* panel);
    void CommandDuplicateTabToOtherSide(CPanelSide side, int index);
    int CommandMoveTabToOtherSide(CPanelSide side, int index, int targetInsertIndex = -1,
                                  const GUID* dropGroup = NULL);
    int CommandMoveTabToOtherSide(CPanelSide side, CFilesWindow* panel, int targetInsertIndex = -1);
    void CommandLockTab(CFilesWindow* panel);
    void CommandUnlockTab(CFilesWindow* panel);

    // Stackable tabs (tab groups)
    std::vector<SPanelTabGroup>& GetPanelTabGroups(CPanelSide side);
    const std::vector<SPanelTabGroup>& GetPanelTabGroups(CPanelSide side) const;
    int GetPanelTabGroupCount(CPanelSide side) const;
    const SPanelTabGroup* FindPanelTabGroup(CPanelSide side, const GUID& id) const;
    SPanelTabGroup* FindPanelTabGroup(CPanelSide side, const GUID& id);
    int GetPanelTabGroupIndex(CPanelSide side, CFilesWindow* panel) const;
    const SPanelTabGroup* GetPanelTabGroupForPanel(CPanelSide side, CFilesWindow* panel) const;
    void EnsurePanelTabGroups(CPanelSide side);
    bool HasDetachedPanelTabGroupMember(CPanelSide side, const GUID& id) const;
    void RebuildPanelTabGroups(CPanelSide side);
    GUID CreatePanelTabGroup(CPanelSide side);
    void AssignPanelTabToGroup(CPanelSide side, CFilesWindow* panel, const GUID& group);
    void RemovePanelTabFromGroup(CPanelSide side, CFilesWindow* panel);
    void CommandCreateTabGroup(CPanelSide side, int index);
    void CommandRenameTabGroup(CPanelSide side, const GUID& group);
    void CommandSetTabGroupColor(CPanelSide side, const GUID& group);
    void CommandCloseTabGroup(CPanelSide side, const GUID& group);
    void OnPanelTabGroupChipClicked(CPanelSide side, int chipIndex);
    void OnPanelTabGroupChipContextMenu(CPanelSide side, int chipIndex, const POINT& screenPt);
    void OnPanelTabGroupChipMenuClicked(CPanelSide side, int chipIndex, const RECT& chipRect);
    GUID GetPanelTabGroupIdAt(CPanelSide side, int displayIndex) const;
    int GetPanelTabGroupChipDisplayIndex(CPanelSide side, const GUID& group) const;
    int GetPanelTabModelIndex(CPanelSide side, int displayIndex) const;
    int GetPanelTabDisplayIndex(CPanelSide side, int modelIndex) const;
    // compares directories in the left and right panels
    void CompareDirectories(DWORD flags); // flags are a combination of COMPARE_DIRECTORIES_xxx

    // ensures DirHistory->AddPathUnique is called and correctly updates the panel's SetHistory
    BOOL UsingSharedWorkDirHistory() const;
    CPathHistory* GetDirHistory(CFilesWindow* panel, BOOL createIfNeeded = FALSE);
    BOOL HasDirHistory(CFilesWindow* panel) const;
    void UpdateDirectoryLineHistoryState(CFilesWindow* panel);
    void UpdateAllDirectoryLineHistoryStates();
    void CapturePanelPathsForShutdown(BOOL capture);
    void HandleWorkDirsHistoryScopeChange(CWorkDirsHistoryScope previousScope);
    void HandlePanelTabsEnabledChange(BOOL previouslyEnabled);
    void RestoreLegacySharedDirHistoryFromPanels();

    void DirHistoryAddPathUnique(CFilesWindow* panel, int type, const char* pathOrArchiveOrFSName,
                                 const char* archivePathOrFSUserPart, HICON hIcon,
                                 CPluginFSInterfaceAbstract* pluginFS,
                                 CPluginFSInterfaceEncapsulation* curPluginFS);

    // ensures DirHistory->RemoveActualPath is called and correctly updates the panel's SetHistory
    void DirHistoryRemoveActualPath(CFilesWindow* panel);

    // returns TRUE if the detached FS was successfully closed (calls TryCloseOrDetach, ReleaseObject, then CloseFS)
    // if the plugin does not want to close the FS, asks the user whether to close forcibly (as if canForce==TRUE)
    BOOL CloseDetachedFS(HWND parent, CPluginFSInterfaceEncapsulation* detachedFS);

    // returns TRUE if the plugin is no longer used by Salamander -> it can be unloaded
    BOOL CanUnloadPlugin(HWND parent, CPluginInterfaceAbstract* plugin);

    // called when closing a file system; the directory history stores FS
    // interfaces that must be set to NULL after closing (to prevent accidental match just because FS interfaces were allocated at the same address)
    void ClearPluginFSFromHistory(CPluginFSInterfaceAbstract* fs);

    void SaveConfig(HWND parent = NULL, BOOL showConfigFileSaveError = TRUE); // parent: NULL = MainWindow->HWindow
    BOOL LoadConfig(BOOL importingOldConfig, const CCommandLineParams* cmdLineParams);
    void RevealStartupWindow();
    void FinishStartupWindowReveal();
    void SavePanelConfig(CPanelSide side, HKEY hSalamander, const char* reg);
    void LoadPanelConfig(char* panelPath, CPanelSide side, HKEY hSalamander, const char* reg);
    void SaveDetachedTabConfig(HKEY hSalamander);
    void SaveDetachedTabConfigNow();
    void LoadDetachedTabConfig(HKEY hSalamander);
    void DeleteOldConfigurations(BOOL* deleteConfigurations, BOOL autoImportConfig,
                                 const char* autoImportConfigFromKey, BOOL doNotDeleteImportedCfg);

    void UserMenu(HWND parent, int itemIndex, UM_GetNextFileName getNextFile, void* data,
                  CUserMenuAdvancedData* userMenuAdvancedData);

    // sets the hot path 'path' with index 'index'; receives a valid path without doubled '$' or variables
    void SetUnescapedHotPath(int index, const char* path);

    // expands the hot path with index 'index' into 'buffer' of size 'bufferSize'
    // 'hParent' -- errors during path expansion will be shown for this window; if NULL, errors are suppressed
    // returns TRUE if the path was successfully obtained, otherwise FALSE
    BOOL GetExpandedHotPath(HWND hParent, int index, char* buffer, int bufferSize);

    // returns the index of an unassigned hot path or -1 if all are assigned
    int GetUnassignedHotPathIndex();

    void SetFont(int attachedPanelDPI = 0);
    void SetEnvFont();
    void RefreshDPI(BOOL force, int dpi = 0, const RECT* suggestedRect = NULL);

    void RefreshDiskFreeSpace();
    void RefreshDirs();

    // restores DefaultDir based on the panel paths; if 'activePrefered' is TRUE the
    // active panel path is preferred (and later written to DefaultDir), otherwise
    // the non-active panel path has priority
    void UpdateDefaultDir(BOOL activePrefered);
    void SetDefaultDirectories(const char* curPath = NULL);

    HWND GetActivePanelHWND();
    int GetDirectoryLineHeight();

    CFilesWindow* GetOtherPanel(CFilesWindow* panel);

    BOOL EditWindowKnowHWND(HWND hwnd);
    void EditWindowSetDirectory(); // sets the text before the command line and enables/disables it at the same time
    HWND GetEditLineHWND(BOOL disableSkip = FALSE);

    bool HasClosedTab(CPanelSide side) const;
    void RememberClosedTab(CPanelSide side, CFilesWindow* panel, int insertIndex);

    // returns TRUE if the key was handled
    BOOL HandleCtrlLetter(char c); // Ctrl+letter hotkeys

    void LayoutMainWindow();
    void LayoutWindows();
    void RefreshExtensionToolbars();
    BOOL SetPanelsDetached(BOOL detached);
    BOOL TogglePanelsDetached();
    BOOL EnsureDetachedChrome();
    void DestroyDetachedChrome();
    BOOL RebuildDetachedToolbarImageLists(int dpi);
    BOOL RebuildDetachedTabToolbarImageLists(int dpi, HWND hWnd = NULL);
    HIMAGELIST GetToolbarImageListForWindow(HWND child, BOOL hot) const;
    void UpdateDetachedCommandLine();
    void LayoutDetachedPanelWindow(CPanelSide side, int width, int height);
    void LayoutDetachedPanels();
    void LayoutMainWindowDetachedPanel(int width, int height);
    HWND GetDetachedPanelWindow(CPanelSide side);
    static LRESULT CALLBACK DetachedPanelWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    BOOL ConfirmDetachedWindowClose(HWND hWndDetached, BOOL* closeSalamander);
    int ConfirmDetachedTabWindowClose(HWND hWndDetached);
    void LayoutDetachedTabWindow(HWND hWnd = NULL);
    void ShowDetachedTabWindowFromConfig();
    void ShowDetachedTabWindowsFromConfig();
    static LRESULT CALLBACK DetachedTabWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    BOOL ToggleTopToolBar(BOOL storePos = TRUE);
    BOOL TogglePluginsBar(BOOL storePos = TRUE);
    BOOL ToggleExtensionBar(BOOL storePos = TRUE);
    BOOL ToggleMiddleToolBar();
    BOOL ToggleBottomToolBar();
    BOOL ToggleTreeView();
    void CreateTreeView();
    void DestroyTreeView();
    void UpdateTreeView(BOOL active);
    void RefreshTreeView();
    BOOL PopulateTreeViewItem(HTREEITEM hItem, BOOL forceRefresh = FALSE);
    void UpdateTreeViewColors();
    int GetTreeViewWidth(int clientWidth);
    int GetTreeViewReservedWidth(int clientWidth);
    void SetTreeViewWidth(int width);
    CFilesWindow* GetTreeViewSourcePanel();
    COLORREF GetTreeViewTextColor();
    COLORREF GetTreeViewBkColor();
    COLORREF GetTreeViewSelectionTextColor();
    COLORREF GetTreeViewSelectionBkColor();
    BOOL ToggleUserMenuToolBar(BOOL storePos = TRUE);
    BOOL ToggleHotPathsBar(BOOL storePos = TRUE);
    // If 'twoDriveBars' is TRUE, the user wants two drive lists; otherwise only one
    BOOL ToggleDriveBar(BOOL twoDriveBars, BOOL storePos = TRUE);

    void ToggleToolBarGrips();

    void UpdateRebarVisuals();

    BOOL InsertMenuBand();
    BOOL CreateAndInsertWorkerBand();
    BOOL InsertTopToolbarBand();
    BOOL InsertPluginsBarBand();
    BOOL InsertExtensionBarBand();
    BOOL InsertUMToolbarBand();
    BOOL InsertHPToolbarBand();
    BOOL InsertDriveBarBand(BOOL twoDriveBars);
    void StoreBandsPos();

    //    void ReleaseMenuNew();

    void UpdateBottomToolBar();

    void AddTrayIcon(BOOL updateIcon = FALSE);
    void RemoveTrayIcon();
    void SetTrayIconText(const char* text);

    // fills the menu with UserMenuItems items
    // customize specifies whether the configuration option should be added
    void FillUserMenu(CMenuPopup* menu, BOOL customize = TRUE);
    // internal recursive function used for filling
    void FillUserMenu2(CMenuPopup* menu, int* iterator, int max);

    // fills the View menu with modes
    // 'popup' is the popup we are going to be filling
    // 'firstIndex' index in 'popup' from which the items should be inserted
    // 'type' 0=TopToolbar||MiddleToolBar, 1=LeftMenu/LeftToolbar, 2=RightMenu/RightToolbar
    void FillViewModeMenu(CMenuPopup* popup, int firstIndex, int type);

    void MakeFileList();

    static void FormatPanelPathForDisplay(CFilesWindow* panel, int mode, char* text, int textSize);
    // helper method for SetTitle; 'textSize' is the size of 'text' in bytes
    void GetFormatedPathForTitle(char* text, int textSize);

    // if 'text' == NULL the default content will be set
    void SetWindowTitle(const char* text = NULL);
    void SetFindWatchdogNotice(std::wstring notice);
    void UpdateDetachedMenuLabels();

    // sets the main window icon according to MainWindowIconIndex
    void SetWindowIcon();

    void ShowCommandLine(BOOL focus = TRUE);
    void HideCommandLine(BOOL storeContent = FALSE, BOOL focusPanel = TRUE);

    void GetWindowSplitRect(RECT& r);
    BOOL PtInChild(HWND hChild, POINT p);
    void OnWmContextMenu(HWND hWnd, int xPos, int yPos);
    // Keep the heavyweight modal dialog outside WindowProc: Windows can synchronously
    // re-enter the main window while the dialog is closing.
    void OnConfiguration(int mode, int param);

    CFilesWindow* GetNonActivePanel()
    {
        CFilesWindow* activePanel = GetActivePanel();
        if (activePanel == DetachedTabPanel)
            return DetachedTabOriginalSide == cpsLeft ? RightPanel : LeftPanel;
        if (activePanel != NULL && IsDetachedTabPanel(activePanel))
        {
            CDetachedTabInfo* info = FindDetachedTab(activePanel);
            if (info != NULL)
                return info->OriginalSide == cpsLeft ? RightPanel : LeftPanel;
        }
        if (activePanel != NULL)
            return activePanel->GetPanelSide() == cpsLeft ? RightPanel : LeftPanel;
        return activePanel == LeftPanel ? RightPanel : LeftPanel;
    }

    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT WindowProcImpl(UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT OnSetCursor(WPARAM wParam, LPARAM lParam);
    LRESULT OnEraseBkgnd(WPARAM wParam);
    LRESULT OnPaint();

    void SafeHandleMenuNewMsg2(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult);

    void OnEnterIdle();
    void RefreshCommandStates();
    inline void CheckAndSet(DWORD* target, DWORD source)
    {
        if (*target != source)
        {
            *target = source;
            IdleStatesChanged = TRUE;
        }
    }

    // The color palette or color depth changed; new image lists for toolbars
    // have already been created and must be assigned to the controls that use them.
    // reloadUMIcons determines whether the UserMenu icons are reloaded. WARNING:
    // if the items are on a network drive, this can be extremely slow
    // (for example about 1500 ms per icon).
    void OnColorsChanged(BOOL reloadUMIcons);

    // Notifies the main window that plugins have changed (loading, adding or
    // removing plugins, or any action that modifies the Plugin Bar). The method
    // only marks the variable; the toolbar is rebuilt later in the idle handler.
    void OnPluginsStateChanged()
    {
        PluginsStatesChanged = TRUE;
    }

    // Context Help (Shift+F1) support
    BOOL CanEnterHelpMode();
    void OnContextHelp();
    HWND SetHelpCapture(POINT point, BOOL* pbDescendant);
    BOOL ProcessHelpMsg(MSG& msg, DWORD* pContext, HWND* hDirtyWindow); // hDirtyWindow: returns the window to which we sent WM_USER_HELP_MOUSEMOVE and that needs to receive WM_USER_HELP_MOUSELEAVE
    void ExitHelpMode();
    DWORD MapClientArea(POINT point);
    DWORD MapNonClientArea(int iHit);

    CMainWindowsHitTestEnum HitTest(int xPos, int yPos); // screen coordinates

    // Presses drive bar buttons according to the panel paths
    void UpdateDriveBars();

    // if the drive bar has a different disk bitmask than 'drivesMask' or if 'checkCloudStorages' is TRUE
    // and the drive bar has a different cloud bitmask than 'cloudStoragesMask', it will be regenerated
    void RebuildDriveBarsIfNeeded(BOOL useDrivesMask, DWORD drivesMask, BOOL checkCloudStorages,
                                  DWORD cloudStoragesMask);

    // it sets DoNotLoadAnyPlugins and when it is FALSE, it sends refreshes to panels loading thumbnails
    void SetDoNotLoadAnyPlugins(BOOL doNotLoad);

    // based on 'show', shows or hides two drive bars
    void ShowHideTwoDriveBarsInternal(BOOL show);

    // returns the width of the split bar in pixels (expanded if the Middle Bar is visible)
    int GetSplitBarWidth();

    void StartAnimate();
    void StopAnimate();

    void CancelPanelsUI();          // cancels any QuickSearch or QuickRename
    BOOL QuickRenameWindowActive(); // returns TRUE if QuickRenameWindow is active in any panel

    // rename according to QuickRenameWindow; returns TRUE on success or when no renaming is in progress
    // if it returns FALSE, do not close the window (do not call CancelPanelsUI) and do not change focus (focus is in the edit line)
    BOOL DoQuickRename();

    // returns TRUE if a panel is maximized at the expense of the other panel
    // and the Zoom command would set both panels to a 50/50 ratio
    BOOL IsPanelZoomed(BOOL leftPanel);

    // toggles Smart Column mode for the given panel
    void ToggleSmartColumnMode(CFilesWindow* panel);
    // returns Smart Column mode (TRUE/FALSE) for the given panel
    BOOL GetSmartColumnMode(CFilesWindow* panel);

    // attach or detach the main window from shell change notifications (adding/removing drives)
    BOOL SHChangeNotifyInitialize();
    BOOL SHChangeNotifyRelease();
    BOOL OnAssociationsChangedNotification(BOOL showWaitWnd);

    void SafeHandleMenuChngDrvMsg2(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult);

    void ApplyCommandLineParams(const CCommandLineParams* params, BOOL setActivePanelAndPanelPaths = TRUE);

    HWND GetRightDetachedWindowHWND() const { return HRightDetachedWindow; }
    HWND GetDetachedAwareDialogParent(HWND parent)
    {
        HWND root = parent != NULL ? GetAncestor(parent, GA_ROOT) : NULL;
        for (size_t i = 0; i < DetachedTabs.size(); ++i)
        {
            const CDetachedTabInfo& info = DetachedTabs[i];
            if (info.HWindow != NULL && IsWindowVisible(info.HWindow) &&
                (parent == info.HWindow || root == info.HWindow || GetActivePanel() == info.Panel))
                return info.HWindow;
        }
        if (parent == HWindow && DetachedPanels &&
            HRightDetachedWindow != NULL && IsWindowVisible(HRightDetachedWindow))
        {
            // The active panel is shared process state and can change while a
            // menu command is being forwarded. Prefer the top-level window
            // from which the user actually invoked the command.
            HWND foreground = GetForegroundWindow();
            root = foreground != NULL ? GetAncestor(foreground, GA_ROOT) : NULL;
            if (root == HRightDetachedWindow)
                return HRightDetachedWindow;
            if (root == HWindow)
                return HWindow;
            if (GetActivePanel() == RightPanel)
                return HRightDetachedWindow;
        }
        return parent;
    }

    void LockUI(BOOL lock, HWND hToolWnd, const char* lockReason);
    BOOL HasLockedUI() { return LockedUI; }
    void BringLockedUIToolWnd();

    CFilesWindow* GetPanel(int panel);
    void PostFocusNameInPanel(int panel, const char* path, const char* name);
    BOOL FindPluginFSPanel(CPluginFSInterfaceAbstract* pluginFS, int& panel);

private:
    friend class CStatusWindow;

    void RegisterStatusWindow(CStatusWindow* window);
    void UnregisterStatusWindow(CStatusWindow* window);
    bool IsStatusWindowRegistered(const CStatusWindow* window) const;
    void InvalidateDirectoryLine(CFilesWindow* panel, BOOL update);

    TIndirectArray<CFilesWindow>& GetPanelTabs(CPanelSide side);
    CTabWindow* GetPanelTabWindow(CPanelSide side) const;
    const SPanelTabGroup* GetPanelTabGroupByChipIndex(CPanelSide side, int chipIndex) const;
    bool GetPanelTabGroupRange(CPanelSide side, const GUID& group, int& first, int& end) const;
    int GetPanelTabInsertionIndex(CPanelSide side, int index, const GUID& group) const;
    void NormalizePanelTabGroupOrder(CPanelSide side);
    struct SPanelTabGroupState
    {
        int MemberCount = 0;
        int LockedCount = 0;
        int ClosableCount = 0;
    };
    CFilesWindow* GetPanelTabGroupRepresentedMember(CPanelSide side, const SPanelTabGroup& group,
                                                    SPanelTabGroupState* state = NULL) const;
    std::wstring BuildPanelTabGroupChipText(CPanelSide side, const SPanelTabGroup& group) const;
    void UpdatePanelTabGroupChipTitle(CPanelSide side, const SPanelTabGroup& group);
    void SetPanelTabLockState(CFilesWindow* panel, bool locked);
    void SetPanelTabGroupLockState(CPanelSide side, const GUID& groupId, bool locked);
    void CommandGoToPanelProjectRoot(CPanelSide side, ULONGLONG tabId, const GUID* groupId = NULL);
    static SPanelTabLocation CapturePanelTabLocation(CFilesWindow* panel);
    static void RestorePanelTabLocation(CFilesWindow* panel, const SPanelTabLocation& location);
    void ShowPanelTabContextMenu(CPanelSide side, ULONGLONG tabId, const POINT& screenPt);
    void UpdatePanelTabVisibility(CPanelSide side);
    void ReloadPanelToolBars(CPanelSide side, HWND exceptToolBar = NULL);
    void RebuildPanelTabs(CPanelSide side);
    bool ResolvePanelTabGroupDropPosition(CPanelSide side, const STabStripDropTarget& target,
                                          int& modelInsertIndex, GUID& group) const;
    bool ResolvePanelTabStripDrop(POINT screenPt, bool allowGroupJoin, CPanelSide& side,
                                  int& insertIndex, GUID& group) const;
    bool IsPointInPanelTabDragWindow(POINT screenPt) const;
    bool MovePanelTabToModelPosition(CPanelSide side, int sourceIndex, int insertIndex, const GUID& targetGroup);
    int TransferPanelTabRange(CPanelSide side, int first, int count, int targetInsertIndex,
                              GUID destinationGroup, const SPanelTabGroup* copyGroup,
                              CFilesWindow* activatePanel);
    static BOOL PanelTabGroupMenuItemDragCallback(void* callbackContext, DWORD itemID,
                                                  DWORD targetItemID, UINT phase,
                                                  BOOL afterTarget, POINT screenPt);
    void ClearPanelTabDragTargetIndicator();
    CFilesWindow* CreateDuplicatePanelTab(CPanelSide targetSide, CFilesWindow* sourcePanel, int insertIndex);
    void RestorePanelTabHistoryId(CFilesWindow* panel, const GUID& tabId);
    void LoadPanelTabHistoryId(CFilesWindow* panel, HKEY key);

    int PanelTabMouseWheelAccumulator;
    DWORD PanelTabMouseWheelSwitchTime;

    friend void CMainWindow_RefreshCommandStates(CMainWindow* obj);

    std::vector<CStatusWindow*> StatusWindows;
};

//
// ****************************************************************************
// C__MainWindowCS
//
// ensures access to the MainWindow variable outside the main thread, usage:
// if (MainWindowCS.LockIfNotClosed())
// {
//
//   we can work with MainWindow here (no blocking actions-preferably just grab the data and leave)...
//
//   MainWindowCS.Unlock();
// }

class C__MainWindowCS
{
protected:
    CRITICAL_SECTION cs;
    BOOL IsClosed;

public:
    C__MainWindowCS()
    {
        HANDLES(InitializeCriticalSection(&cs));
        IsClosed = FALSE;
    }
    ~C__MainWindowCS() { HANDLES(DeleteCriticalSection(&cs)); }

    void SetClosed()
    {
        HANDLES(EnterCriticalSection(&cs));
        IsClosed = TRUE;
        HANDLES(LeaveCriticalSection(&cs));
    }

    BOOL LockIfNotClosed()
    {
        HANDLES(EnterCriticalSection(&cs));
        if (!IsClosed)
            return TRUE;
        HANDLES(LeaveCriticalSection(&cs));
        return FALSE;
    }

    void Unlock() { HANDLES(LeaveCriticalSection(&cs)); }
};

extern C__MainWindowCS MainWindowCS;

//
// ****************************************************************************

// Protection against ShellExtensions that try to destroy MainWindow via DestroyWindow
// if CanDestroyMainWindow==FALSE and MainWindow receives WM_DESTROY, the reporting mechanism starts.
extern BOOL CanDestroyMainWindow;

extern CMainWindow* MainWindow;
