// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-14 | Track custom handler drafts against the selected row. | Let Configuration OK apply field edits that were not confirmed with the page Save button. | https://github.com/KRtkovo-eu-AI/salamander/issues/989 | meta/muse-ember-1.1:free |
// | 2026-12-05 | Store the custom panel tab-button height. | Let users choose tab-strip height in DPI-independent units. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Store the panel tooltip thumbnail preference. | Let tooltips preview supported files using the configured thumbnail size. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Remember where WSL sits while its order row is hidden. | Unchecking the option removes the row without forgetting its place. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Store the Change Drive block order, including WSL. | Plugin items, Hot Paths, and WSL can be arranged by the user. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Store the interrupted-operation recovery choice. | The journal stays off until File Operations enables it. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Store whether WSL distributions appear on the Drive Bar. | Change Drive always lists them; the bar stays optional. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-11-27 | Track custom-handler creation mode and actions. | Keep Add New separate from edits and expose delete-button behavior. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-27 | Name the Internal Viewer configuration route and page. | Keep its menu link separate from File Associations after the tree was reorganized. | https://github.com/KRtkovo-eu-AI/salamander/issues/861 | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-26 | Store the choice to display colored working directory history icons. | Keep the setting independent of history storage. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
// | 2026-11-14 | Keep user-association ownership on runtime handler rows. | Let file actions select the exact target shown in File Associations ahead of overlapping legacy masks. |  | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-10 | Declare the shared association status resolver. | Keep matrix status text, badge color, and conflict filtering on one provenance calculation. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Separate Apply's selected pattern key from editor field reads. | Prevent a stale or summary Pattern control from overwriting the matrix selection during Apply. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Allow Apply to read action fields without rereading the pattern editor. | Keep pattern keys from matrix selection separate from Action/Target/Target ID values. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Pass the selected matrix pattern as an Apply fallback. | Keep the action editor tied to its selected row when focus changes clear the pattern field. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Add the Change Drive block order setting. | Persist whether Plugin items or Hot Paths appear first in the Change Drive menu. | https://github.com/KRtkovo-eu-AI/salamander/issues/772 | GPT-6 (Codex) |
// | 2026-11-09 | Render conflict explanations through a dedicated status control subclass. | Ensure theme painting cannot overwrite the conflict text color. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Track conflict status text for contrast-aware rendering. | Keep conflict explanations highlighted independently of which competing row currently owns the editor selection. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Add direct painting support for the association matrix. | Render cell colors and status badges after the native list-view paint. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Replace association detail selectors with action tabs. | Keep editor state tied to one of five matrix actions and avoid category/operation combo races. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Expose the default editor on the universal pattern row. | Keep `*.*` showing the Category Edit target and present it in the Edit filter. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Split archive matrix operations and filters. | Show Pack and Unpack independently and expose operation-specific filtering from the archive tab. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Add custom viewer/editor association target choices. | Populate Target IDs from the saved custom handler catalogs. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Add extension target and conflict detail state. | Let users select extension viewers directly and inspect the overlapping patterns that cause conflicts. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Add all-associations matrix state and icon support. | Display every registered pattern with its category targets and plugin or extension icons. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Track sortable association matrix state. | Preserve the chosen column and direction as the list is refreshed. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Add category tabs and matrix source/status helpers. | Match the file-association page layout to the approved matrix and detail mockup. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Mark first-registration viewer rows during startup. | Preserve newly installed extension defaults without resurrecting rows removed from the saved configuration. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Use owned display strings for association matrix cells. | Preserve complete target and archive values instead of truncating them in fixed buffers. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Keep Internal Viewer accessible beside canonical associations. | Restore the existing viewer settings page after removing only the obsolete association pages. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-04 | Enlarge the persisted panel-toolbar layouts. | The shared button catalog no longer fits in the old 200-byte buffers. | https://github.com/KRtkovo-eu-AI/salamander/issues/777 | Grok 4.7 |
// | 2026-11-08 | Show provenance and support adding multiple canonical rows. | Make defaults, legacy conflicts, and user overrides visible while allowing the editor to build a complete association list. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Keep canonical association edits transactional until OK. | Prevent page validation followed by Cancel from publishing changes to the live runtime. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Add the canonical file-association configuration page. | Replace the legacy viewer/editor pages with one editable, provenance-aware association surface. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |

#pragma once

#include "fileassoc.h"

class CColorArrowButton;

#define WM_CFG_UPDATE_TABS_VISIBILITY (WM_APP + 105)

enum CWorkDirsHistoryScope
{
    wdhsShared = 0,
    wdhsPerTab = 1,
};

enum CCopyMoveTransferPreference
{
    CMTP_SEQUENTIAL = 0, // User-controlled; retain the persisted value.
    CMTP_STORAGE_AWARE = 1,
    CMTP_KEEP_LAST = 2,
};

enum CCopyMoveConflictPreference
{
    CMCP_CURRENT = 0,
    CMCP_SCAN_AHEAD = 1,
    CMCP_KEEP_LAST = 2,
};

enum CCopyMoveConflictMode
{
    CMCM_CURRENT = 0,
    CMCM_SCAN_AHEAD = 1,
};

//****************************************************************************
//
// CHighlightMasksItem
//

struct CHighlightMasksItem
{
    CMaskGroup* Masks;
    DWORD Attr;      // 1:include; 0:exclude
    DWORD ValidAttr; // bits in Attr that are valid =1; set to 0 when they are ignored

    SALCOLOR NormalFg; // colors in individual modes
    SALCOLOR NormalBk;
    SALCOLOR FocusedFg;
    SALCOLOR FocusedBk;
    SALCOLOR SelectedFg;
    SALCOLOR SelectedBk;
    SALCOLOR FocSelFg;
    SALCOLOR FocSelBk;
    SALCOLOR HighlightFg;
    SALCOLOR HighlightBk;

    CHighlightMasksItem();
    CHighlightMasksItem(CHighlightMasksItem& item);
    ~CHighlightMasksItem();

    BOOL Set(const char* masks);
    BOOL IsGood();
};

//****************************************************************************
//
// CHighlightMasks
//

class CHighlightMasks : public TIndirectArray<CHighlightMasksItem>
{
public:
    CHighlightMasks(DWORD base, DWORD delta, CDeleteType dt = dtDelete)
        : TIndirectArray<CHighlightMasksItem>(base, delta, dt) {}

    BOOL Load(CHighlightMasks& source);

    // searches all masks and if it finds a matching item, it returns a pointer to it
    // otherwise returns NULL; 'fileExt' is NULL for directories (the extension must be resolved)
    inline CHighlightMasksItem* AgreeMasks(const char* fileName, const char* fileExt, DWORD fileAttr)
    {
        int i;
        for (i = 0; i < Count; i++)
        {
            CHighlightMasksItem* item = At(i);
            if (((item->Attr & item->ValidAttr) == (fileAttr & item->ValidAttr)) &&
                item->Masks->AgreeMasks(fileName, fileExt))
                return At(i);
        }
        return NULL;
    }
};

//****************************************************************************
//
// CViewerMasksItem
//

#define VIEWER_EXTERNAL 0
#define VIEWER_INTERNAL 1

struct CViewerMasksItem
{
    CMaskGroup* Masks;
    char *Command,
        *Arguments,
        *InitDir,
        *ViewerLabel;

    int ViewerType;

    DWORD HandlerID; // unique ID (valid during the Salamander session)
                     // used to identify the editor when selecting from the history of the file - CFileHistory

    // helper variable for determining the type of data - TRUE = old -> 'Type' (0 viewer, 1 IE viewer, 2 external)
    BOOL OldType;

    // Transient marker used while plugin registrations are reconciled with saved viewers.
    BOOL RegisteredDuringStartup;

    // Transient provenance for an authoritative File Associations override.
    BOOL UserAssociationOverride;

    CViewerMasksItem(const char* masks, const char* command, const char* arguments, const char* initDir,
                     int viewerType, BOOL oldType);

    CViewerMasksItem();
    CViewerMasksItem(CViewerMasksItem& item);
    ~CViewerMasksItem();

    BOOL Set(const char* masks, const char* command, const char* arguments, const char* initDir);
    BOOL SetViewerLabel(const char* viewerLabel);
    BOOL IsGood();
};

//****************************************************************************
//
// CViewerMasks
//

class CViewerMasks : public TIndirectArray<CViewerMasksItem>
{
public:
    CViewerMasks(DWORD base, DWORD delta, CDeleteType dt = dtDelete)
        : TIndirectArray<CViewerMasksItem>(base, delta, dt) {}

    BOOL Load(CViewerMasks& source);
};

//****************************************************************************
//
// CEditorMasksItem
//

struct CEditorMasksItem
{
    CMaskGroup* Masks;
    char *Command,
        *Arguments,
        *InitDir;

    DWORD HandlerID; // unique ID (valid during the Salamander session)
                     // used to identify the editor when selecting from the history of the file - CFileHistory

    // Transient provenance for an authoritative File Associations override.
    BOOL UserAssociationOverride;

    CEditorMasksItem(char* masks, char* command, char* arguments, char* initDir);
    CEditorMasksItem();
    CEditorMasksItem(CEditorMasksItem& item);
    ~CEditorMasksItem();

    BOOL Set(const char* masks, const char* command, const char* arguments, const char* initDir);
    BOOL IsGood();
};

//****************************************************************************
//
// CEditorMasks
//

class CEditorMasks : public TIndirectArray<CEditorMasksItem>
{
public:
    CEditorMasks(DWORD base, DWORD delta, CDeleteType dt = dtDelete)
        : TIndirectArray<CEditorMasksItem>(base, delta, dt) {}

    BOOL Load(CEditorMasks& source);
};

//
// ****************************************************************************

extern const char* DefTopToolBar; // default values
extern const char* DefMiddleToolBar;
extern const char* DefLeftToolBar;
extern const char* DefRightToolBar;

#define TITLE_BAR_MODE_DIRECTORY 0 // must correspond to the array {IDS_TITLEBAR_DIRECTORY, IDS_TITLEBAR_COMPOSITE, IDS_TITLEBAR_FULLPATH}
#define TITLE_BAR_MODE_COMPOSITE 1
#define TITLE_BAR_MODE_FULLPATH 2
#define MOUNTED_VOLUME_PATH_MODE_NONE 3

#define TITLE_PREFIX_MAX 100 // size of the buffer for the title prefix

#define TAB_CAPTION_ALIGN_LEFT 0
#define TAB_CAPTION_ALIGN_CENTER 1

typedef struct
{
    int IconResID;
    int TextResID;
} CMainWindowIconItem;
#define MAINWINDOWICONS_COUNT 5
#define MAINWINDOWICON_DEFAULT_INDEX 4
#define CONFIG_COMMANDLINEARGS_MAXLEN 8192
extern CMainWindowIconItem MainWindowIcons[MAINWINDOWICONS_COUNT];

struct CConfiguration
{
    // ConfigVersion - version number of the loaded configuration (see comment in mainwnd2.cpp)
    DWORD ConfigVersion;

    int IncludeDirs,            // select/deselect (*, +, -) directories as well
        AutoSave,               // save on exit
        StorageType,            // configuration storage backend (CConfigurationStorageType)
        CloseShell,             // close the shell after launching the command line
        ShowGrepErrors,         // should the Find Files dialog show error messages?
        FindFullRowSelect,      // enable full row select in the Find dialog
        FindSortFilesAndDirsTogether, // Find dialog: sort files and directories as one list
        MinBeepWhenDone,        // beep when processing ends in an inactive window
        ClearReadOnly,          // remove the read-only flag during CD-ROM operations
        PrimaryContextMenu,     // is a context menu displayed on the right mouse button?
        NotHiddenSystemFiles,   // show hidden and system files?
        AlwaysOnTop,            // should the main window stay Always On Top?
                                //      FastDirectoryMove,     // is moving directories by renaming allowed?
        SortUsesLocale,         // sort according to regional settings
        SortDetectNumbers,      // detect numbers during sorting strings? (see StrCmpLogicalW)
        SortNewerOnTop,         // show newer items first -- Salamander 2.0 behavior
        SortDirsByName,         // sort directories by name
        SortDirsByExt,          // emulate extensions for directories (sort by extension + show in separated Ext column)
        SaveHistory,            // store histories into the configuration?
        SaveWorkDirs,           // store the List of Working Directories?
        SaveNavigatedDirs,      // store panel Back/Forward navigation history?
        WorkDirsHistoryScope;   // working directories history mode (shared / per-tab)
    BOOL WorkDirHistoryColoredIcons; // show colors in the List of Working Directories
    int EnableCmdLineHistory,   // keep history of the command line?
        SaveCmdLineHistory,     // store the command line history?
                                //      LantasticCheck,        // Lantastic 7.0 paranoid check (compare sizes after Copy)
        OnlyOneInstance,        // allow just a single instance
        ForceOnlyOneInstance,   // set from cmdline: Salamander should behave as if the OnlyOneInstance option is enabled
        StatusArea,             // Salamander lives in the tray and won't appear in the taskbar when minimized
        SingleClick,            // single click selects an item
        TopToolBarVisible,      // toolbar visibility
        PluginsBarVisible,      // toolbar visibility
        ExtensionBarVisible,    // toolbar visibility
        MiddleToolBarVisible,   // toolbar visibility
        BottomToolBarVisible,   // toolbar visibility
        UserMenuToolBarVisible, // toolbar visibility
        HotPathsBarVisible,     // toolbar visibility
        DriveBarVisible,        // drive bar visibility
        DriveBar2Visible,       // second drive bar visibility
        TreeViewVisible,        // active-panel tree visibility
        PanelTooltips,          // show rich tooltips for panel items
        PanelTooltipThumbnails, // show thumbnails in panel item tooltips
        UseSalOpen,             // should salopen.exe be used (otherwise association runs directly)
        NetwareFastDirMove,     // should fast-dir-move (rename directories) be used on the Novell Netware? (otherwise rename files only, directories are created + old empty ones deleted) (REASON: for some users, fast-dir-move works on Novell and they don’t want to wait)
        UseAsyncCopyAlg,        // Win7+ only (older OS: always FALSE): should asynchronous file copy algorithm be used on network drives?
        CopyMoveScheduling,     // legacy field name; CMTP_SEQUENTIAL / CMTP_STORAGE_AWARE / CMTP_KEEP_LAST
        CopyMoveLastTransferMode, // CMS_SEQUENTIAL / CMS_STORAGE_AWARE
        CopyMoveConflictPreference, // CMCP_CURRENT / CMCP_SCAN_AHEAD / CMCP_KEEP_LAST
        CopyMoveLastConflictMode, // CMCM_CURRENT / CMCM_SCAN_AHEAD
        CopyMoveSsdParallelFiles, // 1..4
        CopyMoveNvmeParallelFiles, // 1..8
        OperationJournal,       // record an interrupted copy, move, or delete and offer to finish it
        ReloadEnvVariables,     // should we perform regeneration when environment variables change??
        PathAutoComplete,       // enable file-system path auto completion in path input dialogs
        CreateDirAutoComplete,  // enable current-directory name suggestions in the Create Directory and Quick Rename dialogs
        QuickRenameSelectAll,   // Quick Rename/Pack selects everything (not just the name) (users disliked the new selection)
        EditNewSelectAll,       // EditNew should select everything (not just the name). users requested a separate option because some always create .TXT (and are fine with overwriting just the name) while others use different extensions and want to overwrite the entire filename
        ShiftForHotPaths,       // use Shift+1..0 for go to hot path?
        BackspaceAction,        // what Backspace does in panels (0 = parent directory, 1 = back in history)
        IconSpacingVert,        // vertical spacing in points between Icons/Thumbnails in the panel
        IconSpacingHorz,        // horizontal spacing in points between Icons in the panel
        TileSpacingVert,        // vertical spacing in points between Tiles in the panel
        ThumbnailSpacingHorz,   // horizontal spacing in points between Thumbnails in the panel
        ThumbnailSize,          // square dimensions of thumbnails in points
                                //      PanelTooltip,         // shortened texts in panels get tooltips
        KeepPluginsSorted,      // plugins will be sorted alphabetically (plugins manager, menu)
        ShowSLGIncomplete,      // TRUE = if IsSLGIncomplete is not empty, show message about incomplete translation (we are looking for a translator)

        // Confirmation
        CnfrmFileDirDel,         // files or directory delete
        CnfrmNEDirDel,           // non-empty directory delete
        CnfrmFileOver,           // file overwrite
        CnfrmDirOver,            // directory overwrite (Copy/Move: join with existing directory if target directory already exists)
        CnfrmSHFileDel,          // system or hidden file delete
        CnfrmSHDirDel,           // system or hidden directory delete
        CnfrmSHFileOver,         // system or hidden file overwrite
        CnfrmNTFSPress,          // NTFS Compress, Uncompress
        CnfrmNTFSCrypt,          // NTFS Encrypt, Decrypt
        CnfrmDragDrop,           // Drag and Drop operations
        CnfrmCloseArchive,       // Show information before closing edited archive
        CnfrmCloseFind,          // Show information before closing Find dialog box
        CnfrmStopFind,           // Show information before stopping searching in Find dialog box
        CnfrmCreatePath,         // Show "do you want to create target path?" in Copy/Move operations
        CnfrmAlwaysOnTop,        // Show "Always on Top information"
        CnfrmOnSalClose,         // Show "do you want to close SS?"
        CnfrmDetachClose,        // Show prompt when closing detached window
        CnfrmDetachTabClose,     // Show prompt when closing a detached tab window
        CnfrmSendEmail,          // Show "Do you want to Email selected files?"
        CnfrmAddToArchive,       // Show "Do you want to update existing archive?"
        CnfrmCreateDir,          // Show "The directory doesn't exist. Do you want to create it?"
        CnfrmChangeDirTC,        // user is trying to change path via the command line
        CnfrmShowNamesToCompare, // User Menu: show the  dialog to enter names for Compare even if both names are already provided
        CnfrmDSTShiftsIgnored,   // Compare Directories: file pairs were found with timestamps differing by exactly one or two hours; show warning that these differences were ignored?
        CnfrmDSTShiftsOccured,   // Compare Directories: file pairs were found with timestamps differing by exactly one or two hours; show hint that these differences can be ignored?
        CnfrmCopyMoveOptionsNS,  // Copy/Move: some Options are set but the target is FS/archive (options are NotSupported)
        CnfrmChangeDirHistoryErr, // Show error when browsing history and the target path no longer exists
        CnfrmConfirmDeleteExtInfo, // Show extended file information in Confirm Delete for multi-selection

        // Drive specific
        DrvSpecFloppyMon,    // Use automatic refresh
        DrvSpecFloppySimple, // Use simple icons
        DrvSpecRemovableMon,
        DrvSpecRemovableSimple,
        DrvSpecFixedMon,
        DrvSpecFixedSimple,
        DrvSpecRemoteMon,
        DrvSpecRemoteSimple,
        DrvSpecRemoteDoNotRefreshOnAct, // remote drives/do not refresh on activate of Salamander
        DrvSpecCDROMMon,
        DrvSpecCDROMSimple;

    // Free-space probes for optional drive types: 0 = off, 1 = once per session, 2 = keep updated.
    int RemovableFreeSpacePolicy;
    int RemoteFreeSpacePolicy;

    char CommandLineApplication[SAL_MAX_PATH];
    char CommandLineArguments[CONFIG_COMMANDLINEARGS_MAXLEN];

    // options for Compare Directories dialog box / functions
    int CompareByTime;
    int CompareBySize;
    int CompareByContent;
    int CompareByAttr;
    int CompareSubdirs;
    int CompareSubdirsAttr;
    int CompareOnePanelDirs; // mark names of directories that exist only in one panel
    int CompareMoreOptions;  // is the dialog displayed in extended mode?
    int CompareIgnoreFiles;  // should specified filenames be ignored?
    int CompareIgnoreDirs;   // should specified names of directories be ignored?
    CMaskGroup CompareIgnoreFilesMasks;
    CMaskGroup CompareIgnoreDirsMasks;

    BOOL IfPathIsInaccessibleGoToIsMyDocs;   // TRUE = ignore IfPathIsInaccessibleGoTo and fetch Documents from the system directly
    char IfPathIsInaccessibleGoTo[SAL_MAX_PATH]; // path used when the current one becomes inaccessible (network outage, media removed from the removable drive, ...)

    DWORD LastUsedSpeedLimit; // remembers the last used speed limit (users often repeat one number)

    BOOL QuickSearchEnterAlt; // if it is TRUE, Quick Search is activated via Alt+letter

    // for displaying the items in the panel
    int FullRowSelect;    // in detailed/brief view clicking anywhere selects the item
    int FullRowHighlight; // in detailed view highlight continues past the focused column
    BOOL BranchViewRelativePaths; // display preference only; file identities remain absolute
    int UseIconTincture;  // for hidden/system/selected/focused items
    int UsePanelTabs;     // pouzivat panelove taby?
    int ShowPanelCaption; // should the panel caption be shown in color in the directory line?
    int ShowPanelZoom;    // should the Zoom button be shown in the directory line?
    int UseWindowsDarkMode; // enable native Windows dark mode when available

    char InfoLineContent[200];

    int FileNameFormat; // how to adjust filename after reading from disk

    int SizeFormat; // how to display values in the Size column: SIZE_FORMAT_xxx

    int SpaceSelCalcSpace; // when selecting with Space, calculate occupied space
    int CountSizeStayOnFileSystem; // do not follow directory links/reparse points when calculating occupied space

    int UseTimeResolution; // compare directories: use time resolution
    int TimeResolution;    // compare directories: time resolution <0..3600>s
    int IgnoreDSTShifts;   // compare directories: ignore time differences of exactly one or two hours? (handles daylight-saving shifts and NTFS/FAT32/FTP etc.)

    int UseDragDropMinTime;
    int DragDropMinTime; // minimum delay in ms between mouse down and up (otherwise it's not a drag&drop)

    int HotPathAutoConfig; // automatically open configuration after assigning from a panel

    // Comma-separated toolbar button indexes. Panel toolbars can store the same
    // catalog as the middle toolbar, including separators, so all four layouts
    // share one capacity.
    char TopToolBar[1024];
    char MiddleToolBar[1024];
    char LeftToolBar[1024];
    char RightToolBar[1024];

    int UseRecycleBin;       // 0 - do not use, 1 - for all, 2 - for RecycleMasks
    CMaskGroup RecycleMasks; // mask array determining what is sent to the Recycle Bin

    // how experienced the user feels -- menus will be reduced accordingly
    BOOL SkillLevel; // SKILL_LEVEL_BEGINNER, SKILL_LEVEL_INTERMEDIATE, SKILL_LEVEL_ADVANCED

    // the history arrays are destroyed in the ClearHistory() method
    char* SelectHistory[SELECT_HISTORY_SIZE];
    char* CopyHistory[COPY_HISTORY_SIZE];
    char* EditHistory[EDIT_HISTORY_SIZE];
    char* ChangeDirHistory[CHANGEDIR_HISTORY_SIZE];
    char* FileListHistory[FILELIST_HISTORY_SIZE];
    char* CreateDirHistory[CREATEDIR_HISTORY_SIZE];
    char* QuickRenameHistory[QUICKRENAME_HISTORY_SIZE];
    char* EditNewHistory[EDITNEW_HISTORY_SIZE];
    char* ConvertHistory[CONVERT_HISTORY_SIZE];
    char* FilterHistory[FILTER_HISTORY_SIZE];
    char* TagHistory[TAG_HISTORY_SIZE];

    char FileListName[MAX_PATH]; // file name
    BOOL FileListAppend;
    BOOL FileListRecursive;
    int FileListDestination; // 0=Clipboard 1=Viewer 2=File

    // Internal Viewer:
    int CopyFindText; // after F3 from Find Files dialog: copy find text to viewer?

    int EOL_CRLF, // various line endings (on/off)
        EOL_CR,
        EOL_LF,
        EOL_NULL;

    int DefViewMode,  // 0 = Auto-Select, 1 = Text, 2 = Hex
        TabSize,      // tab size (number of spaces per tab)
        SavePosition; // store window position / place relative to the main window

    CMaskGroup TextModeMasks; // mask array for files always shown in text mode
    CMaskGroup HexModeMasks;  // mask array for files always shown in hex mode

    WINDOWPLACEMENT WindowPlacement; // invalid unless SavePosition != TRUE

    BOOL WrapText; // text wrapping set via menu (here only for saving)
    BOOL ViewerShowLineNumbers;
    BOOL ViewerShowStatusBar;
    int ViewerZoomPercent;

    BOOL CodePageAutoSelect;  // automatically detect the code page
    char DefaultConvert[200]; // encoding name the user wants to use by default

    BOOL AutoCopySelection; // automatically copy selection to the clipboard

    BOOL GoToOffsetIsHex; // TRUE = offset entered as hex, otherwise decimal

    // rebar
    int MenuIndex; // zero-based order of the band in the rebar
    int MenuBreak; // is the band on a new line?
    int MenuWidth; // band width
    int TopToolbarIndex;
    int TopToolbarBreak;
    int TopToolbarWidth;
    int PluginsBarIndex;
    int PluginsBarBreak;
    int PluginsBarWidth;
    int ExtensionBarIndex;
    int ExtensionBarBreak;
    int ExtensionBarWidth;
    int UserMenuToolbarIndex;
    int UserMenuToolbarBreak;
    int UserMenuToolbarWidth;
    int UserMenuToolbarLabels;
    int HotPathsBarIndex;
    int HotPathsBarBreak;
    int HotPathsBarWidth;
    int DriveBarIndex;
    int DriveBarBreak;
    int DriveBarWidth;
    int TreeViewWidth;
    BOOL TreeViewAutoHide;
    int DetachedTreeViewWidth;
    BOOL DetachedTreeViewAutoHide;
    int GripsVisible;

    BOOL DetachedPanels;                    // TRUE = restore right side in a detached top-level window
    WINDOWPLACEMENT DetachedWindowPlacement; // invalid unless DetachedWindowPlacement.length != 0
    BOOL DetachedTab;                       // TRUE = restore at least one non-default tab in its own window
    WINDOWPLACEMENT DetachedTabWindowPlacement; // legacy single-window placement, invalid unless length != 0

    // Change drive
    int ChangeDriveShowMountFolders; // display volumes mounted into folders
    int ChangeDriveMountFoldersMode; // TITLE_BAR_MODE_xxx for mounted folder paths
    int ChangeDriveMountFoldersName; // display mounted volume caption
    int ChangeDriveMountFoldersDriveBar; // display mounted volumes in Drive Bar
    int ChangeDriveShowWindowsSandbox; // display Windows Sandbox mounted volumes
    int ChangeDriveShowMyDoc;     // display Documents item
    int ChangeDriveShow3DObjects; // display 3D Objects item
    int ChangeDriveShowDesktop;   // display Desktop item
    int ChangeDriveShowDownloads; // display Downloads item
    int ChangeDriveShowMusic;     // display Music item
    int ChangeDriveShowPictures;  // display Pictures item
    int ChangeDriveShowVideos;    // display Videos item
    int ChangeDriveShowAnother;   // display the Another panel path item
    int ChangeDriveShowNet;       // display the Network item
    int ChangeDriveCloudStorage;  // display items for cloud storage (Google Drive, etc.)
    int ChangeDriveHotPathsFirst; // derived: Hot Paths appear before plug-in items
    char ChangeDriveBlockOrder[8]; // permutation of 'p' plug-ins, 'h' Hot Paths, 'w' WSL
    int ChangeDriveShowWslDriveBar; // display installed WSL distributions in Change Drive and on the Drive Bar

    // Packers / Unpackers
    int UseAnotherPanelForPack;
    int UseAnotherPanelForUnpack;
    int UseSubdirNameByArchiveForUnpack;
    int UseSimpleIconsInArchives;

    BOOL UseEditNewFileDefault;        // should the EditNewFileDefault value be used? (if not, it is loaded from resources, thus language switching works)
    char EditNewFileDefault[MAX_PATH]; // used as the default for the EditNewFile command when UseEditNewFileDefault is enabled

    // Tip of the Day
    //  int  ShowTipOfTheDay;         // display Tip of the Day at program startup
    //  int  LastTipOfTheDay;         // index of the last displayed tip

    // plug-ins
    int LastPluginVer;   // ACTUAL_VERSION from plugins.ver (detect newly installed plugins)
    int LastPluginVerOP; // ACTUAL_VERSION from plugins.ver for the other platform (x86/x64); must be saved, otherwise we won't know if the configuration was overwritten by the other version.
                         // Example: start x64, auto-save x64 with added pictview, start x86, auto-save x86 with added winscp (x86 pictview not added because it was already in the x64 config), exit/save x86, WARNING: exit/save x64 would remove the record of winscp (x64 knows nothing about winscp and continues running)

    // globals
    BOOL ConfigWasImported; // from config.reg file

    // custom icon overlays
    BOOL EnableCustomIconOverlays;    // TRUE = icon overlays are used (see ShellIconOverlays)
    char* DisabledCustomIconOverlays; // allocated list of disabled icon overlay handlers (separator is ';', escape - sequence for ';' is ';;')

#ifndef _WIN64
    // FIXME_X64_WINSCP - this approach is not ideal. Find a better one (split x86 and x64 versions and share data)
    BOOL AddX86OnlyPlugins; // TRUE = the x86 version of Salamander has not yet been started; on first run add plugins missing in the x64 build
#endif                      // _WIN64

    CConfiguration();
    ~CConfiguration();

    void NormalizeChangeDriveBlockOrder(); // repair the order and keep HotPathsFirst in agreement

    void ClearHistory(); // clears all stored histories

    int GetMainWindowIconIndex(); // returns a valid index in the MainWindowIcons array

    BOOL PrepareRecycleMasks(int& errorPos); // prepare recycle-bin masks for use
    BOOL AgreeRecycleMasks(const char* fileName, const char* fileExt);

    DWORD LastFocusedPage;          // last visited page in the dialog
    DWORD ConfigurationHeight;      // height of the configuration dialog in points
    DWORD ConfigurationWidth;       // width of the configuration dialog in pixels
    DWORD ConfigurationTreeWidth;   // width of the configuration dialog tree in pixels
    DWORD ConfigurationViewsRightWidth; // width of Available Columns in the Views configuration page
    DWORD PluginsManagerWidth;      // last user-selected Plugin Manager width in pixels
    DWORD PluginsManagerHeight;     // last user-selected Plugin Manager height in pixels
    DWORD ExplorerColumnsDialogWidth;  // last user-selected Choose Custom Properties width in pixels
    DWORD ExplorerColumnsDialogHeight; // last user-selected Choose Custom Properties height in pixels
    BOOL ViewersAndEditorsExpanded; // expanded items in the tree
    BOOL PackersAndUnpackersExpanded;

    // Find dialog
    BOOL SearchFileContent;
    WINDOWPLACEMENT FindDialogWindowPlacement;
    int FindColNameWidth; // width of the Name column in the Find dialog

    // Language
    char LoadedSLGName[MAX_PATH];    // xxxxx.slg that was loaded at Salamander start
    char SLGName[MAX_PATH];          // xxxxx.slg to use next time Salamander starts
    int DoNotDispCantLoadPluginSLG;  // TRUE = suppress warning that an SLG with the same name cannot be loaded into the plugin as in Salamander
    int DoNotDispCantLoadPluginSLG2; // TRUE = suppress warning that the SLG plugin used last time (either user-selected or auto-selected) cannot be loaded
    int UseAsAltSLGInOtherPlugins;   // TRUE = try to use AltSLGName for plugins
    char AltPluginSLGName[MAX_PATH]; // only if UseAsAltSLGInOtherPlugins is TRUE: fallback SLG module for plugins (if LoadedSLGName for plugin does not exist)

    // Directory name convert\\XXX\\convert.cfg from which convert.cfg is loaded
    char ConversionTable[MAX_PATH];

    int TitleBarShowPath;                        // will we display the path in the title bar?
    int TitleBarMode;                            // title bar display mode (TITLE_BAR_MODE_xxx)
    int TabCaptionMode;                          // rezim zobrazeni nazvu tabu (TITLE_BAR_MODE_xxx)
    int TabButtonMinWidth;                       // minimalni sirka tlacitka tabu v device-independent pixelech (dp) (0 = bez omezeni)
    int TabButtonMaxWidth;                       // maximalni sirka tlacitka tabu v device-independent pixelech (dp) (0 = bez omezeni)
    int TabButtonCustomHeight;                   // vyska tlacitka tabu v device-independent pixelech (dp) (0 = vychozi vyska)
    int TabCaptionAlignment;                     // zarovnani titulku tlacitek tabu (TAB_CAPTION_ALIGN_xxx)
    int TabActiveBorder;                         // zobrazit barevnou linku na hornim okraji aktivniho tabu
    COLORREF TabActiveBorderColor;               // barva aktivniho okraje tabu (CLR_INVALID = automaticka z ACTIVE_CAPTION_BK)
    int TabCloseButtonActive;                    // zobrazit close button na aktivním tabu
    int TabCloseButtonAll;                       // zobrazit close button na všech tabech
    int UseTitleBarPrefix;                       // should prefix be shown in the title bar?
    char TitleBarPrefix[TITLE_PREFIX_MAX];       // prefix for the title bar
    int UseTitleBarPrefixForced;                 // command-line variant has priority and is not saved
    char TitleBarPrefixForced[TITLE_PREFIX_MAX]; // command-line variant has priority and is not saved
    int MainWindowIconIndex;                     // index of the icon in MainWindowIcons[], 0=default
    int MainWindowIconIndexForced;               // command-line variant, has priority and is not saved; -1 -- unset

    int ClickQuickRename; // clicking the focused item triggers Quick Rename

    // bit fields where individual bits represent drives A..Z
    // allowed values are 0 to 0x03FFFFFF (DRIVES_MASK)
    DWORD VisibleDrives;   // drives displayed by Salamander (independent from the NoDrives policy)
    DWORD SeparatedDrives; // drives after which separators are shown in the Alt+F1/F2 menu (for clarity)

    BOOL ShowSplashScreen; // show the splash screen during startup
};

//
// ****************************************************************************

class CLoadSaveToRegistryMutex
{
protected:
    HANDLE Mutex;
    int DebugCheck;

public:
    CLoadSaveToRegistryMutex();
    ~CLoadSaveToRegistryMutex();

    void Init();

    void Enter();
    void Leave();
};

extern CLoadSaveToRegistryMutex LoadSaveToRegistryMutex; // mutex for synchronizing load/save to the Registry (two processes at once cause problems)

//
// ****************************************************************************

class CCfgPageGeneral : public CCommonPropSheetPage
{
public:
    CCfgPageGeneral();

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void EnableControls();
    BOOL IsDefaultCommandShellApplication();
};

//
// ****************************************************************************

class CCfgPageFileOperations : public CCommonPropSheetPage
{
public:
    CCfgPageFileOperations();
    ~CCfgPageFileOperations();

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void UpdateCopyMoveParallelWarning();
    void LayoutCopyMoveControls();

    int CopyMoveSsdEditWidth;
    int CopyMoveNvmeEditWidth;
    HICON CopyMoveWarningIcon;
    HWND CopyMoveWarningToolTip;
};

//
// ****************************************************************************

class CCfgPageRegional : public CCommonPropSheetPage
{
public:
    char SLGName[MAX_PATH];
    char DirName[MAX_PATH];

public:
    CCfgPageRegional();

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void LoadControls();
};

//
// ****************************************************************************

class CToolbarHeader;

class CExplorerColumnsDialog : public CCommonDialog
{
protected:
    CViewTemplates* Config;
    BYTE Available[EXPLORER_COLUMNS_COUNT];
    BYTE PluginAvailable[PLUGIN_COLUMNS_COUNT];
    BYTE Favorite[EXPLORER_COLUMNS_COUNT];
    WORD SelectedOrder[EXPLORER_COLUMNS_COUNT + PLUGIN_COLUMNS_COUNT];
    int SelectedCount;
    int ViewIndex;
    BOOL DisableNotification;
    int Category;
    int MinWidth;
    int MinHeight;
    int DetailsExplorerIndex;
    HIMAGELIST HCategoryImages;
    HIMAGELIST HPropertySpacingImages;
    HIMAGELIST HSelectedSpacingImages;
    HIMAGELIST HSelectedImages;
    int PluginColumnImageIndices[PLUGIN_COLUMNS_COUNT];
    HWND HFavoriteToolTip;

    void FillCategories();
    void FillProperties();
    void FillSelected(int explorerIndex = -1);
    void NormalizeSelectedOrder();
    void UpdateDetails(HWND sourceList = NULL);
    void UpdateSelectedCount();
    void UpdateSelectedButtons();
    void SetAvailable(int explorerIndex, BOOL available);
    void MoveSelected(BOOL up);
    void ApplySelectedOrder();
    BOOL IsInCategory(int explorerIndex) const;
    BOOL MatchesSearch(int explorerIndex) const;
    void LayoutControls();
    void UpdateMoveButtonIcons();
    void UpdateFavoriteButton();
    int GetDetailsExplorerIndex(HWND sourceList = NULL) const;
    int GetPluginColumnImageIndex(int pluginColumnIndex);

public:
    CExplorerColumnsDialog(HWND parent, CViewTemplates* config, int viewIndex,
                           const BYTE* available);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

class CCfgPageView : public CCommonPropSheetPage
{
protected:
    BOOL Dirty;
    CToolbarHeader* Header;
    HWND HListView;
    CToolbarHeader* Header2;
    HWND HListView2;
    HIMAGELIST HAvailableColumnsImageList;
    int PluginColumnImageIndices[PLUGIN_COLUMNS_COUNT];
    HWND HAvailableColumnsFilter;
    BOOL AvailableColumnsFilterVisible;
    char AvailableColumnsFilterText[100];
    CViewTemplates Config;
    BOOL DisableNotification;
    BOOL LabelEdit;
    int SelectIndex;
    int AvailableColumnsWidth;
    int AvailableColumnsRightMargin;
    int ViewsListGap;
    BOOL ViewsSplitterDrag;

public:
    CCfgPageView(int index);

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

    void OnModify();
    void OnNew();
    void OnDelete();
    void OnMove(BOOL up);

    void LoadControls();
    void StoreControls();
    void EnableControls();
    void EnableHeader();
    void ApplyAvailableColumnsFilter();
    BOOL IsAvailableColumnsFilterActive();
    BOOL AvailableColumnMatchesFilter(const char* text);
    void ToggleAvailableColumnsFilter();
    int GetPluginColumnImageIndex(int pluginColumnIndex);
    void SyncExplorerColumnAvailabilityFromList(int viewIndex, BYTE* available);
    void LayoutViewsListControls();
    DWORD GetEnabledFunctions();

    BOOL IsDirty();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageIconOvrls : public CCommonPropSheetPage
{
protected:
    HWND HListView;

public:
    CCfgPageIconOvrls();

    virtual void Transfer(CTransferInfo& ti);

    void EnableControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageSecurity : public CCommonPropSheetPage
{
public:
    CCfgPageSecurity();

    virtual void Transfer(CTransferInfo& ti);

    void EnableControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

//class CColorButton;

class CCfgPageViewer : public CCommonPropSheetPage
{
protected:
    HFONT HFont;
    BOOL LocalUseCustomViewerFont;
    LOGFONT LocalViewerLogFont;
    CColorArrowButton* NormalText;
    CColorArrowButton* SelectedText;
    SALCOLOR TmpColors[NUMBER_OF_VIEWERCOLORS];

public:
    CCfgPageViewer();
    ~CCfgPageViewer();

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

    void LoadControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};
//
// ****************************************************************************

class CUserMenuItems;
class CEditListBox;
/*
class CSmallIconWindow : public CWindow
{
  protected:
    HICON HIcon;

  public:
    CSmallIconWindow(HWND hDlg, int ctrlID) : CWindow(hDlg, ctrlID)
    {
      HIcon = NULL;
    }

    void SetIcon(HICON hIcon);

  protected:
    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};
*/

class CCfgPageUserMenu : public CCommonPropSheetPage
{
public:
    CCfgPageUserMenu(CUserMenuItems* userMenuItems);
    ~CCfgPageUserMenu();

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableButtons();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void DeleteSubmenuEnd(int index); // for opening the selected submenu ('index') remove the closing item

    void RefreshGroupIconInUMItems(); // after changing colors, HGroupIcon changes; we must update it in UserMenuItems as well

    CUserMenuItems* UserMenuItems;
    CUserMenuItems* SourceUserMenuItems;
    CEditListBox* EditLB;
    //    CSmallIconWindow *SmallIcon;
    BOOL DisableNotification;
};

//
// ****************************************************************************

class CHotPathItems;

class CCfgPageHotPath : public CCommonPropSheetPage
{
protected:
    BOOL Dirty;
    CToolbarHeader* Header;
    HWND HListView;
    CHotPathItems* Config;
    BOOL DisableNotification;
    BOOL EditMode;
    int EditIndex;
    BOOL LabelEdit; // we are editing a label

public:
    CCfgPageHotPath(BOOL editMode, int editIndex);
    ~CCfgPageHotPath();

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);

    void OnModify();
    void OnDelete();
    void OnMove(BOOL up);

    void LoadControls();
    void StoreControls();
    void EnableControls();
    void EnableHeader();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageSystem : public CCommonPropSheetPage
{
public:
    CCfgPageSystem();

    virtual void Validate(CTransferInfo& ti);
    virtual void Transfer(CTransferInfo& ti);
    void EnableControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

#define CFG_COLORS_BUTTONS 5

class CCfgPageColors : public CCommonPropSheetPage
{
protected:
    CColorArrowButton* Items[CFG_COLORS_BUTTONS];
    CColorArrowButton* Masks[CFG_COLORS_BUTTONS];

    HWND HScheme;
    HWND HItem;
    COLORREF TmpColors[NUMBER_OF_COLORS];

    CEditListBox* EditLB;
    BOOL DisableNotification;
    CHighlightMasks HighlightMasks;
    CHighlightMasks* SourceHighlightMasks;

    BOOL Dirty;

public:
    CCfgPageColors();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void LoadColors();
    void LoadMasks();
    void StoreMasks();
    void EnableControls();
    void LayoutMaskControls();
};

//
// ****************************************************************************

struct CConfirmationItem
{
    HTREEITEM HTreeItem;
    int* Variable;
    int Checked;
};

class CCfgPageConfirmations : public CCommonPropSheetPage
{
protected:
    HWND HTreeView;
    HTREEITEM HConfirmOn;
    HTREEITEM HShowMessage;
    HTREEITEM HErrorsAndFailures;
    HIMAGELIST HImageList;
    TDirectArray<CConfirmationItem> List;
    BOOL DisableNotification;

public:
    CCfgPageConfirmations();

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void InitTree();
    HIMAGELIST CreateImageList();
    HTREEITEM AddItem(HTREEITEM hParent, int iImage, int textResID, int* value, int sectionIcon = -1);
    int FindInList(HTREEITEM hTreeItem);
};

//
// ****************************************************************************

class CCfgPageDrives : public CCommonPropSheetPage
{
protected:
    BOOL IfPathIsInaccessibleGoToChanged; // TRUE = the user edited the IfPathIsInaccessibleGoTo path
    BOOL FocusIfPathIsInaccessibleGoTo;   // TRUE = to set focus to the "If Path Is Inaccessible Go To" edit box
    BOOL Win32LongPathsEnabled;           // cached HKLM\...\FileSystem\LongPathsEnabled value
    BOOL Win32LongPathsCanWrite;          // TRUE = this process can change LongPathsEnabled
    HWND HWin32LongPathsToolTip;          // tooltip explaining disabled Win32 long paths checkbox

public:
    CCfgPageDrives(BOOL focusIfPathIsInaccessibleGoTo);

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageViewEdit : public CCommonPropSheetPage
{
public:
    CCfgPageViewEdit();
};

//****************************************************************************
//
// CCfgPageFileAssociations
//

class CCfgPageFileAssociations : public CCommonPropSheetPage
{
protected:
    struct MatrixRow
    {
        std::string Pattern;
        int View;
        int AlternateView;
        int Edit;
        int ListUnpack;
        int DeletePack;
        bool Conflict;

        MatrixRow()
            : View(-1), AlternateView(-1), Edit(-1), ListUnpack(-1), DeletePack(-1), Conflict(false) {}
    };

    struct TargetCatalogItem
    {
        std::string StableId;
        std::string DisplayName;
        Salamander::FileAssociations::TargetKind Kind;
        std::string DisplayLabel;

        TargetCatalogItem(const std::string& stableId, const std::string& displayName,
                          Salamander::FileAssociations::TargetKind kind,
                          const std::string& displayLabel = std::string())
            : StableId(stableId), DisplayName(displayName), Kind(kind), DisplayLabel(displayLabel) {}
    };

    struct TargetIconItem
    {
        std::string Key;
        int ImageIndex;
    };

    std::vector<Salamander::FileAssociations::Association> Rows;
    std::vector<MatrixRow> MatrixRows;
    std::vector<TargetCatalogItem> TargetCatalog;
    std::vector<TargetIconItem> TargetIcons;
    HIMAGELIST MatrixImageList;
    int Selected;
    int SelectedCategory;
    int SelectedOperation;
    int SelectedMatrixRow;
    int FilterCategory;
    int FilterArchiveOperation;
    int FilterProvenance;
    int FilterSource;
    BOOL ConflictsOnly;
    BOOL Updating;
    BOOL StatusConflict;
    int SortColumn;
    BOOL SortAscending;

    void RebuildMatrix();
    void PopulateTargetKindChoices();
    void PopulateTargetCatalog();
    void RefreshList();
    void LoadSelectedControls();
    BOOL BuildCandidate(Salamander::FileAssociations::CFileAssociationModel& candidate,
                        std::string* error = NULL);
    BOOL ReadControls(Salamander::FileAssociations::Association& item,
                      std::string* error = NULL,
                      const std::string* fallbackPattern = NULL,
                      BOOL readPatternControl = TRUE);
    const char* CategoryText(Salamander::FileAssociations::Category category) const;
    const char* OperationText(Salamander::FileAssociations::PanelOperation operation) const;
    const char* TargetText(Salamander::FileAssociations::TargetKind target) const;
    const char* ProvenanceText(Salamander::FileAssociations::Provenance provenance) const;
    void SetStatus(const char* text, BOOL conflict = FALSE);
    std::string MatrixCellText(int index, bool archive) const;
    std::string MatrixEditCellText(const MatrixRow& row) const;
    Salamander::FileAssociations::Provenance MatrixStatusProvenance(const MatrixRow& row) const;
    std::string MatrixStatusText(const MatrixRow& row) const;
    void PaintMatrix(HDC hdc);
    static LRESULT CALLBACK MatrixListSubclassProc(HWND window, UINT message, WPARAM wParam,
                                                   LPARAM lParam, UINT_PTR subclassId,
                                                   DWORD_PTR referenceData);
    bool MatrixRowVisible(const MatrixRow& row) const;
    int SelectedAssociationIndex(const MatrixRow& row) const;
    void UpdateActionTabSelection();
    int MatrixTargetIconIndex(int associationIndex);
    bool IsExtensionViewerLabel(const std::string& label) const;
    std::string MatrixConflictDetails(const Salamander::FileAssociations::Association& item) const;
    static LRESULT CALLBACK ConflictStatusSubclassProc(HWND window, UINT message, WPARAM wParam,
                                                        LPARAM lParam, UINT_PTR subclassId,
                                                        DWORD_PTR referenceData);
    int MatrixSourceKind(const MatrixRow& row) const;
    std::string MatrixSourceText(const MatrixRow& row) const;
    void UpdateCategoryTabs();

public:
    CCfgPageFileAssociations();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageViewers : public CCommonPropSheetPage
{
protected:
    BOOL Alternative;

public:
    CCfgPageViewers(BOOL alternative = FALSE);

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    BOOL Dirty;
    CViewerMasks ViewerMasks;
    CViewerMasks* SourceViewerMasks;
    CEditListBox* EditLB;
    BOOL DisableNotification;
};

//
// ****************************************************************************

class CCfgPageEditors : public CCommonPropSheetPage
{
public:
    CCfgPageEditors();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    BOOL Dirty;
    CEditorMasks EditorMasks;
    CEditorMasks* SourceEditorMasks;
    CEditListBox* EditLB;
    BOOL DisableNotification;
};

class CCfgPageCustomHandlers : public CCommonPropSheetPage
{
public:
    explicit CCfgPageCustomHandlers(BOOL viewers);
    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
    void RefreshList();
    void LoadSelected();
    void BeginNew();
    void DeleteCurrent();
    void UpdateButtons();
    BOOL SaveCurrent();
    bool DraftDiffersFromSelectedHandler();
    void SaveDraftIfModified();

    BOOL Viewers;
    int SelectedRow;
    BOOL AddingNew;
    std::vector<Salamander::FileAssociations::CustomHandler> Handlers;
};

//
// ****************************************************************************

class CCfgPageKeyboard : public CCommonPropSheetPage
{
public:
    CCfgPageKeyboard();

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CConfigurationPageStats : public CCommonPropSheetPage
{
public:
    CConfigurationPageStats();

    virtual void Transfer(CTransferInfo& ti);

protected:
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageArchivers : public CCommonPropSheetPage
{
public:
    CCfgPageArchivers();

    virtual void Transfer(CTransferInfo& ti);
};

//
// ****************************************************************************

class CPackerConfig;

class CCfgPagePackers : public CCommonPropSheetPage
{
protected:
    CPackerConfig* Config;
    CEditListBox* EditLB;
    BOOL DisableNotification;

public:
    CCfgPagePackers();
    ~CCfgPagePackers();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CUnpackerConfig;

class CCfgPageUnpackers : public CCommonPropSheetPage
{
protected:
    CUnpackerConfig* Config;
    CEditListBox* EditLB;
    BOOL DisableNotification;

public:
    CCfgPageUnpackers();
    ~CCfgPageUnpackers();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CArchiverConfig;

class CCfgPageExternalArchivers : public CCommonPropSheetPage
{
protected:
    CArchiverConfig* Config;
    BOOL DisableNotification;
    HWND HListbox;

public:
    CCfgPageExternalArchivers();
    ~CCfgPageExternalArchivers();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CPackerFormatConfig;

class CCfgPageArchivesAssoc : public CCommonPropSheetPage
{
protected:
    CPackerFormatConfig* Config;
    CEditListBox* EditLB;
    BOOL DisableNotification;

public:
    CCfgPageArchivesAssoc();
    ~CCfgPageArchivesAssoc();

    virtual void Transfer(CTransferInfo& ti);

protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************
/*
class CCfgPageShellExt: public CCommonPropSheetPage
{
  protected:
    CEditListBox        *EditLB;
    BOOL                DisableNotification;

  public:
    CCfgPageShellExt();
    ~CCfgPageShellExt();

    virtual void Transfer(CTransferInfo &ti);
    virtual void Validate(CTransferInfo &ti);

  protected:
    void LoadControls();
    void StoreControls();
    void EnableControls();
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};
*/
//
// ****************************************************************************

class CCfgPageAppearance : public CCommonPropSheetPage
{
protected:
    HFONT HPanelFont;
    HFONT HDialogFont;
    HFONT HMenuFont;
    HFONT HPanelContextMenuFont;
    BOOL LocalUseCustomPanelFont;
    LOGFONT LocalPanelLogFont;
    int LocalDialogFontMode;
    LOGFONT LocalDialogLogFont;
    int LocalDialogFontPointSize;
    BOOL LocalUseCustomMenuFont;
    LOGFONT LocalMenuLogFont;
    BOOL LocalUsePanelFontForMenu;
    BOOL LocalUseCustomPanelContextMenuFont;
    LOGFONT LocalPanelContextMenuLogFont;
    BOOL LocalUsePanelFontForPanelContextMenu;
    LOGFONT OriginalEffectiveDialogFont;
    BOOL DialogFontRestartMessageShown;
    BOOL NotificationEnabled;

public:
    CCfgPageAppearance();
    ~CCfgPageAppearance();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

    void LoadControls();
    void LoadFontPreview(int editID, HFONT* previewFont, LOGFONT logFont, int pointSize, int descriptionID);
    void EnableControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageMainWindow : public CCommonPropSheetPage
{
protected:
    HIMAGELIST HIconsList;
    HFONT HCommandShellPlaceholderFont;

public:
    CCfgPageMainWindow();
    ~CCfgPageMainWindow();

    virtual void Transfer(CTransferInfo& ti);
    virtual void Validate(CTransferInfo& ti);

    void LoadControls();
    void EnableControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    BOOL InitIconCombobox();
    void InitCommandShellPlaceholders();
    void ApplyCommandShellTemplate(int templateNameResID);
};

//
// ****************************************************************************

class CCfgPageChangeDrive : public CCommonPropSheetPage
{
protected:
    SIZE CharSize;
    HWND HBlockList;
    CToolbarHeader* BlockHeader;
    int HiddenWslOrder; // index to restore for 'w' while that row is not shown; -1 while it is visible

public:
    CCfgPageChangeDrive();

    virtual void Transfer(CTransferInfo& ti);

protected:
    void SetDrivesToListbox(int redID, DWORD drives);
    DWORD GetDrivesFromListbox(int redID);
    void InitList(int resID); // setup listbox
    void EnableMountFolderControls();
    void ApplyMountFoldersCaptionFontAndSize();
    void FillBlockOrderList();
    void SyncWslBlockOrderRow();
    void EnableBlockOrderButtons();
    void MoveBlockOrder(BOOL up, BOOL toEnd);
    void ReadBlockOrder(char* order, int orderChars);

    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPagePanels : public CCommonPropSheetPage
{
public:
    CCfgPagePanels();

    virtual void Transfer(CTransferInfo& ti);

    void EnableControls();

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

class CCfgPageTabs : public CCommonPropSheetPage
{
public:
    CCfgPageTabs();

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    CColorArrowButton* activeBorderColorBtn;
    COLORREF tabActiveBorderColor;
    void UpdateColorButton();
};

//
// ****************************************************************************

class CCfgPageHistory : public CCommonPropSheetPage
{
public:
    CCfgPageHistory();

    virtual void Transfer(CTransferInfo& ti);

protected:
    virtual INT_PTR DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void EnableControls();

    // the user wants to clear histories
    void OnClearHistory();
};

//
// ****************************************************************************

enum
{
    CCFG_MODE_INTERNAL_VIEWER = 3,
    CCFG_PAGE_INTERNAL_VIEWER = 9
};

class CConfigurationDlg : public CTreePropDialog
{
public:
    // mode: 0 - normal
    //       1 - hot paths
    //       CCFG_MODE_INTERNAL_VIEWER - Internal Viewer settings
    CConfigurationDlg(HWND parent, CUserMenuItems* userMenuItems, int mode = 0, int param = 0);

public:
    CCfgPageGeneral PageGeneral;
    CCfgPageFileOperations PageFileOperations;
    CCfgPageView PageView;
    CCfgPageViewer PageViewer;
    CCfgPageUserMenu PageUserMenu;
    CCfgPageHotPath PageHotPath;
    CCfgPageSystem PageSystem;
    CCfgPageColors PageColors;
    CCfgPageConfirmations PageConfirmations;
    CCfgPageDrives PageDrives;
    CCfgPageViewEdit PageViewEdit;
    CCfgPageFileAssociations PageFileAssociations;
    CCfgPageCustomHandlers PageCustomViewers;
    CCfgPageCustomHandlers PageCustomEditors;
    CCfgPageViewers Page13;
    CCfgPageViewers Page14;
    CCfgPageEditors Page15;
    CCfgPageIconOvrls PageIconOvrls;
    CCfgPageAppearance PageAppear;
    CCfgPageMainWindow PageMainWindow;
    CCfgPageRegional PageRegional;
    CCfgPageHistory PageHistory;
    CCfgPageChangeDrive PageChangeDrive;
    CCfgPagePanels PagePanels;
    CCfgPageTabs PageTabs;
    CCfgPageKeyboard PageKeyboard;
    CCfgPageSecurity PageSecurity;

    //    CCfgPageShellExt              PageShellExtensions; // ShellExtensions

    CCfgPageArchivers PagePP;
    CCfgPagePackers PageP1;
    CCfgPageUnpackers PageP2;
    CCfgPageExternalArchivers PageP3;
    CCfgPageArchivesAssoc PageP4;

    HWND HOldPluginMsgBoxParent;

protected:
    BOOL TabsPageVisible;

    void EnsureTabsPageVisibility(BOOL showTabs);
    virtual void DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

//
// ****************************************************************************

BOOL ValidatePathIsNotEmpty(HWND hParent, const char* path);

extern CConfiguration Configuration;
