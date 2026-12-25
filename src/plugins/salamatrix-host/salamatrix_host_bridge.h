// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Limit Sally incremental FS updates to existing rows. | Guessing host array layouts froze the main window and dropped listing rows. | | Grok 4.7 |
// | 2026-12-24 | Apply Salamatrix FS listing changes in place on Sally. | Sally rebuilds the whole plugin-FS panel on every refresh, so a live extension listing kept clearing. | | Grok 4.7 |
// | 2026-12-24 | Write released plugin-data pointers back through the Sally bridge. | Leaving a deleted PluginData pointer on the host item corrupted Sally when the Salamatrix FS panel closed. | | Grok 4.7 |
// | 2026-12-24 | Document the Samandarin MAX_PATH contract for GetPluginFSName. | The Sally bridge must not write a 32768-character FS name into the plugin MAX_PATH buffer. | | Grok 4.7 |
// | 2026-12-24 | Expose cached Sally general and drop the stack entry object. | Host entry methods are valid only during SalamanderPluginEntry. | | Grok 4.7 |
// | 2026-12-24 | Include CommCtrl for HIMAGELIST in the Sally host bridge. | UTF conversion sources include the bridge without the Sally precompiled header. | | Grok 4.7 |
// | 2026-12-24 | Expand the SDK-neutral Sally host bridge. | Plugin sources keep the Samandarin ABI while Sally-facing code uses SDK 109. | | Grok 4.7 |

#pragma once

#include <windows.h>
#include <commctrl.h>

#ifdef __cplusplus
extern "C" {
#endif

enum
{
    SALAMATRIX_HOST_PATH_CHARS = 32768,
    SALAMATRIX_PANEL_ITEM_FOCUSED = 0,
    SALAMATRIX_PANEL_ITEM_INDEXED = 1,
    SALAMATRIX_PANEL_ITEM_SELECTED = 2
};

typedef struct SalamatrixBridgeFile
{
    char* NameUtf8;
    char* DosNameUtf8;
    wchar_t* NameW;
    unsigned NameLen;
    unsigned Hidden;
    unsigned IsLink;
    unsigned IsOffline;
    unsigned IconOverlayIndex;
    DWORD Attr;
    FILETIME LastWrite;
    unsigned __int64 Size;
    DWORD_PTR PluginData;
} SalamatrixBridgeFile;

typedef struct SalamatrixBridgeMenuItem
{
    DWORD Mask;
    DWORD Type;
    DWORD State;
    DWORD ID;
    void* SubMenu;
    HBITMAP HBmpChecked;
    HBITMAP HBmpUnchecked;
    HBITMAP HBmpItem;
    const char* StringUtf8;
    DWORD StringLen;
    int ImageIndex;
    HICON HIcon;
    HICON HOverlay;
    ULONG_PTR CustomData;
    DWORD SkillLevel;
    DWORD* Enabler;
    DWORD Flags;
} SalamatrixBridgeMenuItem;

typedef struct SalamatrixBridgeColumn
{
    char Name[30];
    char Description[100];
    void* GetText;
    DWORD CustomData;
    unsigned SupportSorting;
    unsigned LeftAlignment;
    unsigned ID;
    unsigned Width;
    unsigned FixedWidth;
} SalamatrixBridgeColumn;

int SalamatrixUtf8ToWide(const char* utf8, wchar_t* out, int outChars);
int SalamatrixWideToUtf8(const wchar_t* wide, char* out, int outBytes);
char* SalamatrixDupUtf8(const char* utf8);
wchar_t* SalamatrixDupWideFromUtf8(const char* utf8);
char* SalamatrixDupUtf8FromWide(const wchar_t* wide);
void SalamatrixFreeUtf8(char* text);
void SalamatrixFreeWide(wchar_t* text);

void SalamatrixHostSetSallyEntry(void* sallyEntry);
void SalamatrixHostDropSallyEntryObject(void);
void* SalamatrixHostGetSallyEntry(void);
void* SalamatrixSallyGetGeneral(void);
void SalamatrixHostSetCompatPlugin(void* plugin);
void* SalamatrixHostGetCompatPlugin(void);
HINSTANCE SalamatrixSallyGetPluginModule(void);

int SalamatrixSallyGetVersion(void);
HWND SalamatrixSallyGetParentWindow(void);
DWORD SalamatrixSallyGetLoadInformation(void);
WORD SalamatrixSallyGetLanguageID(void);
BOOL SalamatrixSallySetBasicPluginData(const char* pluginName, DWORD functions,
                                       const char* version, const char* copyright,
                                       const char* description, const char* regKeyName,
                                       const char* extensions, const char* fsName);
void SalamatrixSallySetPluginHomePageURL(const char* url);
BOOL SalamatrixSallyAddFSName(const char* fsName, int* newFSNameIndex);

HWND SalamatrixSallyGetMainWindowHWND(void);
HWND SalamatrixSallyGetMsgBoxParent(void);
int SalamatrixSallySalMessageBox(HWND parent, const char* text, const char* caption, UINT type);
void* SalamatrixSallyAlloc(int size);
void SalamatrixSallyFree(void* ptr);
void* SalamatrixSallyRealloc(void* ptr, int size);
char* SalamatrixSallyDupStr(const char* str);
BOOL SalamatrixSallyGetPanelPath(int panel, char* buffer, int bufferSize, int* type,
                                 char** archiveOrFS, BOOL convertFSPathToExternal);
void SalamatrixSallyGetPluginFSName(char* buf, int fsNameIndex);
BOOL SalamatrixSallyGetPanelItem(int kind, int panel, int* index, BOOL* isDir,
                                 SalamatrixBridgeFile* file, void** sallyFile);
int SalamatrixSallyGetSourcePanel(void);
DWORD SalamatrixSallyGetIconLRFlags(void);
BOOL SalamatrixSallyLoadStr(HINSTANCE module, int resID, char* buffer, int bufferSize);
BOOL SalamatrixSallyLoadStrW(HINSTANCE module, int resID, wchar_t* buffer, int bufferChars);
BOOL SalamatrixSallyGetConfigParameter(int paramID, void* buffer, int bufferSize, int* type);
COLORREF SalamatrixSallyGetCurrentColor(int color);
BOOL SalamatrixSallyGetSalamanderCommand(int salCmd, char* nameBuf, int nameBufSize, BOOL* enabled, int* type);
BOOL SalamatrixSallySetFlagLoadOnSalamanderStart(BOOL loadOnStart);
BOOL SalamatrixSallyChangePanelPath(int panel, const char* path, int* failReason);
BOOL SalamatrixSallyChangePanelPathToDisk(int panel, const char* path, int* failReason);
BOOL SalamatrixSallyChangePanelPathToPluginFS(int panel, const char* fsName,
                                              const char* fsUserPart, int* failReason,
                                              int suggestedTopIndex, const char* suggestedFocusName,
                                              BOOL forceUpdate, BOOL convertPathToInternal);
BOOL SalamatrixSallyCloseDetachedFS(HWND parent, void* pluginFS);
void SalamatrixSallyPostRefreshPanelFS(void* pluginFS, BOOL focusFirstNewItem);
void SalamatrixSallyPostPluginMenuChanged(void);
void SalamatrixSallyRefreshPanelPath(int panel, BOOL forceRefresh, BOOL focusFirstNewItem);
int SalamatrixSallyStartThrobber(int panel, const char* tooltip, int delay);
BOOL SalamatrixSallyStopThrobber(int id);
BOOL SalamatrixSallyAddPluginFSTimer(int timeout, void* pluginFS, DWORD param);
BOOL SalamatrixSallyDuplicateAmpersands(char* buffer, int bufferSize);
char* SalamatrixSallyPrintDiskSize(char* buffer, unsigned __int64 size, int printMode);
BOOL SalamatrixSallyCopyTextToClipboard(const char* text, int textLen, BOOL showEcho, HWND echoParent);
BOOL SalamatrixSallyCopyTextToClipboardW(const wchar_t* text, int textLen, BOOL showEcho, HWND echoParent);
BOOL SalamatrixSallySafeGetOpenFileName(void* params);
BOOL SalamatrixSallySafeGetSaveFileName(void* params);
BOOL SalamatrixSallyAgreeMask(const char* fileName, const char* mask, BOOL hasExtension);
BOOL SalamatrixSallyGetPanelSelection(int panel, int* selectedFiles, int* selectedDirs);
void SalamatrixSallySelectPanelItem(int panel, void* sallyFile, BOOL select);
void SalamatrixSallySelectAllPanelItems(int panel, BOOL select, BOOL repaint);
void SalamatrixSallySetPanelFocusedItem(int panel, void* sallyFile, BOOL partVis);
void SalamatrixSallyRepaintChangedItems(int panel);
void SalamatrixSallyPostSalamanderCommand(int command);
void SalamatrixSallyPostChangeOnPathNotification(const char* path, BOOL includingSubdirs);
BOOL SalamatrixSallyFileExists(const char* fileName);
DWORD SalamatrixSallySalGetFileAttributes(const char* fileName);
void SalamatrixSallyToLowerCase(char* str);
void SalamatrixSallyToUpperCase(char* str);
BOOL SalamatrixSallySalPathAppend(char* path, const char* name, int pathSize);
const char* SalamatrixSallySalPathFindFileName(const char* path);
char* SalamatrixSallyGetErrorText(int err, char* buf, int bufSize);
void SalamatrixSallyMultiMonCenterWindow(HWND window, HWND byWnd, BOOL findTopWindow);
void* SalamatrixSallyGetPanelPluginFS(int panel);
void* SalamatrixSallyGetPanelPluginData(int panel);
BOOL SalamatrixSallyRefreshPanelPathQuery(int panel);
BOOL SalamatrixSallyGetPanelWithPluginFS(void* sallyFS, int* panel);

typedef struct SalamatrixSallyIncrementalItem
{
    const char* Id;
    const char* Name;
    BOOL Directory;
    DWORD Attr;
    DWORD_PTR PluginData;
} SalamatrixSallyIncrementalItem;

void SalamatrixSallyRememberListedDirectory(void* compatFS, void* sallyDirectory, void* sallyPluginData);
void SalamatrixSallyForgetListedDirectory(void* compatFS);
BOOL SalamatrixSallyApplyIncrementalListing(
    void* compatFS,
    const SalamatrixSallyIncrementalItem* items,
    int count,
    BOOL listingComplete);

BOOL SalamatrixSallyRegistryClearKey(HKEY key);
BOOL SalamatrixSallyRegistryCreateKey(HKEY key, const char* name, HKEY* createdKey);
BOOL SalamatrixSallyRegistryOpenKey(HKEY key, const char* name, HKEY* openedKey);
void SalamatrixSallyRegistryCloseKey(HKEY key);
BOOL SalamatrixSallyRegistryDeleteKey(HKEY key, const char* name);
BOOL SalamatrixSallyRegistryGetValue(HKEY key, const char* name, DWORD type, void* buffer, DWORD bufferSize);
BOOL SalamatrixSallyRegistrySetValue(HKEY key, const char* name, DWORD type, const void* data, DWORD dataSize);
BOOL SalamatrixSallyRegistryDeleteValue(HKEY key, const char* name);
BOOL SalamatrixSallyRegistryGetSize(HKEY key, const char* name, DWORD type, DWORD* bufferSize);
void SalamatrixSallySetCurrentRegistry(void* sallyRegistry);

void SalamatrixSallyConnectAddViewer(const char* masks, BOOL force);
void SalamatrixSallyConnectAddViewerWithLabel(const char* masks, BOOL force, const char* viewerLabel);
void SalamatrixSallyConnectAddMenuItem(int iconIndex, const char* name, DWORD hotKey, int id,
                                       BOOL callGetState, DWORD stateOr, DWORD stateAnd, DWORD skillLevel);
void SalamatrixSallyConnectAddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState,
                                           DWORD stateOr, DWORD stateAnd, DWORD skillLevel);
void SalamatrixSallyConnectAddSubmenuEnd(void);
void SalamatrixSallyConnectSetChangeDriveMenuItem(const char* title, int iconIndex);
void SalamatrixSallyConnectSetPluginIcon(int iconIndex);
void SalamatrixSallyConnectSetPluginMenuAndToolbarIcon(int iconIndex);
void SalamatrixSallyConnectSetIconListForGUI(void* iconList);
void SalamatrixSallySetCurrentConnect(void* sallyConnect);

void SalamatrixSallyDirectoryClear(void* sallyDirectory, void* pluginData);
void SalamatrixSallyDirectorySetValidData(void* sallyDirectory, DWORD validData);
void SalamatrixSallyDirectorySetFlags(void* sallyDirectory, DWORD flags);
BOOL SalamatrixSallyDirectoryAddFile(void* sallyDirectory, const char* path,
                                     const SalamatrixBridgeFile* file, void* pluginData);
BOOL SalamatrixSallyDirectoryAddDir(void* sallyDirectory, const char* path,
                                    const SalamatrixBridgeFile* file, void* pluginData);
int SalamatrixSallyDirectoryGetFilesCount(void* sallyDirectory);
int SalamatrixSallyDirectoryGetDirsCount(void* sallyDirectory);
BOOL SalamatrixSallyDirectoryGetFile(void* sallyDirectory, int index, SalamatrixBridgeFile* file);
BOOL SalamatrixSallyDirectoryGetDir(void* sallyDirectory, int index, SalamatrixBridgeFile* file);
void SalamatrixSallyDirectorySetApproximateCount(void* sallyDirectory, int files, int dirs);

DWORD SalamatrixSallyViewGetViewMode(void* sallyView);
void SalamatrixSallyViewSetViewMode(void* sallyView, DWORD viewMode, DWORD validData);
void SalamatrixSallyViewGetTransferVariables(void* sallyView);
int SalamatrixSallyViewGetColumnsCount(void* sallyView);
BOOL SalamatrixSallyViewGetColumn(void* sallyView, int index, SalamatrixBridgeColumn* column);
BOOL SalamatrixSallyViewInsertColumn(void* sallyView, int index, const SalamatrixBridgeColumn* column);
BOOL SalamatrixSallyViewInsertStandardColumn(void* sallyView, int index, DWORD id);
BOOL SalamatrixSallyViewSetColumnName(void* sallyView, int index, const char* name, const char* description);
BOOL SalamatrixSallyViewDeleteColumn(void* sallyView, int index);
BOOL SalamatrixSallyViewSetColumn(void* sallyView, int index, const SalamatrixBridgeColumn* column);
void SalamatrixSallyViewSetPluginSimpleIconCallback(void* sallyView, void* callback);
void SalamatrixSallyViewBindTransfer(void* sallyView, const void** file, int* isDir,
                                     char* buffer, int* len, DWORD* rowData, DWORD* customData);
void SalamatrixSallyViewSyncTransferOut(void);
void SalamatrixSallyViewResetColumnCallbacks(void);

void SalamatrixSallyOperationsOpenProgress(void* sallyOps, const char* title, BOOL twoProgressBars,
                                           HWND parent, BOOL fileProgress);
void SalamatrixSallyOperationsAddText(void* sallyOps, const char* text, BOOL delayedPaint);
void SalamatrixSallyOperationsSetTotalSize(void* sallyOps, unsigned __int64 size1, unsigned __int64 size2,
                                           BOOL size2Valid);
BOOL SalamatrixSallyOperationsSetSize(void* sallyOps, unsigned __int64 size1, BOOL size1Valid,
                                      unsigned __int64 size2, BOOL size2Valid, BOOL delayedPaint);
BOOL SalamatrixSallyOperationsAddSize(void* sallyOps, int size, BOOL delayedPaint);
void SalamatrixSallyOperationsEnableCancel(void* sallyOps, BOOL enable);
HWND SalamatrixSallyOperationsGetHWND(void* sallyOps);
void SalamatrixSallyOperationsCloseProgress(void* sallyOps);
BOOL SalamatrixSallyOperationsMoveFiles(void* sallyOps, const char* source, const char* target,
                                        const char* remapFrom, const char* remapTo);

void* SalamatrixSallyAttachStaticText(HWND parent, int ctrlID, DWORD flags);
void* SalamatrixSallyAttachHyperLink(HWND parent, int ctrlID, DWORD flags);
void* SalamatrixSallyAttachProgressBar(HWND parent, int ctrlID);
BOOL SalamatrixSallyChangeToArrowButton(HWND parent, int ctrlID);
void* SalamatrixSallyAttachButton(HWND parent, int ctrlID, DWORD flags);
void* SalamatrixSallyAttachColorArrowButton(HWND parent, int ctrlID, BOOL showArrow);
void* SalamatrixSallyAttachToolbarHeader(HWND parent, int ctrlID, HWND alignWindow, DWORD buttonMask);
BOOL SalamatrixSallyStaticTextSetText(void* obj, const char* text);
const char* SalamatrixSallyStaticTextGetText(void* obj);
void SalamatrixSallyStaticTextSetPathSeparator(void* obj, char separator);
BOOL SalamatrixSallyStaticTextSetToolTipText(void* obj, const char* text);
void SalamatrixSallyStaticTextSetToolTip(void* obj, HWND notify, DWORD id);
BOOL SalamatrixSallyHyperLinkSetText(void* obj, const char* text);
const char* SalamatrixSallyHyperLinkGetText(void* obj);
void SalamatrixSallyHyperLinkSetActionOpen(void* obj, const char* file);
void SalamatrixSallyHyperLinkSetActionPostCommand(void* obj, WORD command);
BOOL SalamatrixSallyHyperLinkSetActionShowHint(void* obj, const char* text);
BOOL SalamatrixSallyHyperLinkSetToolTipText(void* obj, const char* text);
void SalamatrixSallyHyperLinkSetToolTip(void* obj, HWND notify, DWORD id);
void SalamatrixSallyProgressSetProgress(void* obj, DWORD progress, const char* text);
void SalamatrixSallyProgressSetSelfMoveTime(void* obj, DWORD time);
void SalamatrixSallyProgressSetSelfMoveSpeed(void* obj, DWORD moveTime);
void SalamatrixSallyProgressStop(void* obj);
void SalamatrixSallyProgressSetProgress2(void* obj, unsigned __int64 current, unsigned __int64 total, const char* text);
BOOL SalamatrixSallyButtonSetToolTipText(void* obj, const char* text);
void SalamatrixSallyButtonSetToolTip(void* obj, HWND notify, DWORD id);
void SalamatrixSallyColorArrowSetColor(void* obj, COLORREF text, COLORREF background);
void SalamatrixSallyColorArrowSetTextColor(void* obj, COLORREF text);
void SalamatrixSallyColorArrowSetBkgndColor(void* obj, COLORREF background);
COLORREF SalamatrixSallyColorArrowGetTextColor(void* obj);
COLORREF SalamatrixSallyColorArrowGetBkgndColor(void* obj);
void SalamatrixSallyToolbarHeaderEnable(void* obj, DWORD mask);
void SalamatrixSallyToolbarHeaderCheck(void* obj, DWORD mask);
void SalamatrixSallyToolbarHeaderSetNotifyWindow(void* obj, HWND window);

void* SalamatrixSallyCreateIconList(void);
BOOL SalamatrixSallyDestroyIconList(void* iconList);
BOOL SalamatrixSallyIconListCreate(void* iconList, int width, int height, int count);
BOOL SalamatrixSallyIconListReplaceIcon(void* iconList, int index, HICON icon);
HICON SalamatrixSallyIconListGetIcon(void* iconList, int index);
HIMAGELIST SalamatrixSallyIconListGetImageList(void* iconList);

void* SalamatrixSallyCreateMenuPopup(void);
BOOL SalamatrixSallyDestroyMenuPopup(void* popup);
BOOL SalamatrixSallyMenuInsertItem(void* popup, DWORD position, BOOL byPosition,
                                   const SalamatrixBridgeMenuItem* item);
DWORD SalamatrixSallyMenuTrack(void* popup, DWORD flags, int x, int y, HWND window);
void SalamatrixSallyMenuSetImageList(void* popup, HIMAGELIST imageList, BOOL hot);
void SalamatrixSallyMenuSetPopupID(void* popup, DWORD id);
BOOL SalamatrixSallyIconListCreateAsCopy(void* dest, void* source, BOOL grayscale);

void SalamatrixSallyDebugTrace(int error, const char* file, int line, const char* text);

BOOL SalamatrixLookupLocalService(const char* serviceId, DWORD minimumVersion,
                                  void** iface, DWORD* version, const char** providerName);
BOOL SalamatrixRegisterLocalService(const char* serviceId, DWORD version, void* iface,
                                    const char* providerName, void* owner);
BOOL SalamatrixUnregisterLocalService(const char* serviceId, void* iface, void* owner);
BOOL SalamatrixAcquireLocalService(const char* serviceId, void* iface, void* owner);
BOOL SalamatrixReleaseLocalService(const char* serviceId, void* iface, void* owner);

void* SalamatrixSallyLookupFS(void* compatFS);
void* SalamatrixSallyWrapPlugin(void* compatPlugin);
void SalamatrixCompatEnsureMainThreadWindow(void);
void* SalamatrixCompatWrapView(void* sallyView);
void SalamatrixCompatFlushView(void* compatView);
void* SalamatrixCompatWrapOperations(void* sallyOperations);
void* SalamatrixCompatWrapDirectory(void* sallyDirectory);
void SalamatrixCompatReleaseDirectory(void* compatDirectory);
void SalamatrixCompatReleaseOperations(void* compatOperations);
void* SalamatrixCompatUnwrapIconList(void* compatIconList);
void* SalamatrixSallyWrapPluginData(void* compat);
void SalamatrixCompatPrepareTransferFile(const wchar_t* nameW, DWORD_PTR pluginData, DWORD attr,
                                         unsigned __int64 size, const FILETIME* lastWrite);
const void* SalamatrixCompatTransferFile(void);
void SalamatrixSallySetCurrentBuildMenu(void* sallyBuildMenu);
void SalamatrixSallyBuildMenuAddItem(int iconIndex, const char* name, DWORD hotKey, int id,
                                     BOOL callGetState, DWORD stateOr, DWORD stateAnd, DWORD skillLevel);
void SalamatrixSallyBuildMenuAddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState,
                                             DWORD stateOr, DWORD stateAnd, DWORD skillLevel);
void SalamatrixSallyBuildMenuAddSubmenuEnd(void);
int SalamatrixCompatToolbarCommandCount(void);
BOOL SalamatrixCompatToolbarCommand(int index, int* commandId, char* title, int titleSize);

BOOL SalamatrixCompatPluginDataCallReleaseForFiles(void* compat);
BOOL SalamatrixCompatPluginDataCallReleaseForDirs(void* compat);
void SalamatrixCompatPluginDataRelease(void* compat, SalamatrixBridgeFile* file, BOOL isDir);
void SalamatrixCompatPluginDataGetFileDataForUpDir(void* compat, const char* archivePath, SalamatrixBridgeFile* file);
BOOL SalamatrixCompatPluginDataGetFileDataForNewDir(void* compat, const char* dirName, SalamatrixBridgeFile* file);
HIMAGELIST SalamatrixCompatPluginDataGetSimplePluginIcons(void* compat, int iconSize);
BOOL SalamatrixCompatPluginDataHasSimplePluginIcon(void* compat, SalamatrixBridgeFile* file, BOOL isDir);
HICON SalamatrixCompatPluginDataGetPluginIcon(void* compat, const SalamatrixBridgeFile* file, int iconSize, BOOL* destroyIcon);
int SalamatrixCompatPluginDataCompareFilesFromFS(void* compat, const SalamatrixBridgeFile* file1, const SalamatrixBridgeFile* file2);
void SalamatrixCompatPluginDataSetupView(void* compat, BOOL leftPanel, void* sallyView,
                                         const char* archivePath, const SalamatrixBridgeFile* upperDir);
void SalamatrixCompatPluginDataColumnFixedWidthShouldChange(void* compat, BOOL leftPanel, const SalamatrixBridgeColumn* column, int newFixedWidth);
void SalamatrixCompatPluginDataColumnWidthWasChanged(void* compat, BOOL leftPanel, const SalamatrixBridgeColumn* column, int newWidth);
BOOL SalamatrixCompatPluginDataGetInfoLineContent(void* compat, int panel, const SalamatrixBridgeFile* file, BOOL isDir,
                                                  int selectedFiles, int selectedDirs, BOOL displaySize,
                                                  unsigned __int64 selectedSize, char* buffer, DWORD* hotTexts, int* hotCount);
BOOL SalamatrixCompatPluginDataCanBeCopiedToClipboard(void* compat);
BOOL SalamatrixCompatPluginDataGetByteSize(void* compat, const SalamatrixBridgeFile* file, BOOL isDir, unsigned __int64* size);
BOOL SalamatrixCompatPluginDataGetLastWriteDate(void* compat, const SalamatrixBridgeFile* file, BOOL isDir, SYSTEMTIME* date);
BOOL SalamatrixCompatPluginDataGetLastWriteTime(void* compat, const SalamatrixBridgeFile* file, BOOL isDir, SYSTEMTIME* time);

BOOL SalamatrixCompatFSGetCurrentPath(void* compat, char* path, int pathSize);
BOOL SalamatrixCompatFSGetFullName(void* compat, const SalamatrixBridgeFile* file, int isDir, char* buf, int bufSize);
BOOL SalamatrixCompatFSGetFullFSPath(void* compat, HWND parent, const char* fsName, char* path, int pathSize, BOOL* success);
BOOL SalamatrixCompatFSGetRootPath(void* compat, char* path, int pathSize);
BOOL SalamatrixCompatFSIsCurrentPath(void* compat, int currentFSNameIndex, int fsNameIndex, const char* userPart);
BOOL SalamatrixCompatFSIsOurPath(void* compat, int currentFSNameIndex, int fsNameIndex, const char* userPart);
BOOL SalamatrixCompatFSChangePath(void* compat, int currentFSNameIndex, char* fsName, int fsNameIndex,
                                  const char* userPart, char* cutFileName, BOOL* pathWasCut, BOOL forceRefresh, int mode);
BOOL SalamatrixCompatFSListCurrentPath(void* compat, void* sallyDirectory, void** pluginData, int* iconsType, BOOL forceRefresh);
BOOL SalamatrixCompatFSTryCloseOrDetach(void* compat, BOOL forceClose, BOOL canDetach, BOOL* detach, int reason);
void SalamatrixCompatFSEvent(void* compat, int event, DWORD param);
void SalamatrixCompatFSReleaseObject(void* compat, HWND parent);
DWORD SalamatrixCompatFSGetSupportedServices(void* compat);
BOOL SalamatrixCompatFSGetChangeDriveOrDisconnectItem(void* compat, const char* fsName, char** title, HICON* icon, BOOL* destroyIcon);
HICON SalamatrixCompatFSGetFSIcon(void* compat, BOOL* destroyIcon);
void SalamatrixCompatFSGetDropEffect(void* compat, const char* srcFSPath, const char* tgtFSPath, DWORD allowedEffects, DWORD keyState, DWORD* dropEffect);
void SalamatrixCompatFSGetFSFreeSpace(void* compat, unsigned __int64* value);
BOOL SalamatrixCompatFSGetNextDirectoryLineHotPath(void* compat, const char* text, int pathLen, int* offset);
void SalamatrixCompatFSCompleteDirectoryLineHotPath(void* compat, char* path, int pathSize);
BOOL SalamatrixCompatFSGetPathForMainWindowTitle(void* compat, const char* fsName, int mode, char* buf, int bufSize);
void SalamatrixCompatFSShowInfoDialog(void* compat, const char* fsName, HWND parent);
BOOL SalamatrixCompatFSExecuteCommandLine(void* compat, HWND parent, char* command, int* selFrom, int* selTo);
BOOL SalamatrixCompatFSQuickRename(void* compat, const char* fsName, int mode, HWND parent, SalamatrixBridgeFile* file, int isDir, char* newName, BOOL* cancel);
void SalamatrixCompatFSAcceptChangeOnPathNotification(void* compat, const char* fsName, const char* path, BOOL includingSubdirs);
BOOL SalamatrixCompatFSCreateDir(void* compat, const char* fsName, int mode, HWND parent, char* newName, BOOL* cancel);
void SalamatrixCompatFSViewFile(void* compat, const char* fsName, HWND parent, void* sallyViewFile, const SalamatrixBridgeFile* file);
BOOL SalamatrixCompatFSDelete(void* compat, const char* fsName, int mode, HWND parent, int panel, int selectedFiles, int selectedDirs, BOOL* cancelOrError);
BOOL SalamatrixCompatFSCopyOrMoveFromFS(void* compat, BOOL copy, int mode, const char* fsName, HWND parent, int panel,
                                        int selectedFiles, int selectedDirs, char* targetPath, BOOL* operationMask,
                                        BOOL* cancelOrHandlePath, HWND dropTarget);
BOOL SalamatrixCompatFSCopyOrMoveFromDiskToFS(void* compat, BOOL copy, int mode, const char* fsName, HWND parent,
                                              const char* sourcePath, void* sallyNext, void* nextParam, int sourceFiles,
                                              int sourceDirs, char* targetPath, BOOL* invalidPathOrCancel);
BOOL SalamatrixCompatFSChangeAttributes(void* compat, const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs);
void SalamatrixCompatFSShowProperties(void* compat, const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs);
void SalamatrixCompatFSContextMenu(void* compat, const char* fsName, HWND parent, int menuX, int menuY, int type, int panel, int selectedFiles, int selectedDirs);
BOOL SalamatrixCompatFSHandleMenuMsg(void* compat, UINT msg, WPARAM wParam, LPARAM lParam, LRESULT* result);
BOOL SalamatrixCompatFSOpenFindDialog(void* compat, const char* fsName, int panel);
void SalamatrixCompatFSOpenActiveFolder(void* compat, const char* fsName, HWND parent);
void SalamatrixCompatFSGetAllowedDropEffects(void* compat, int mode, const char* tgtFSPath, DWORD* allowedEffects);
BOOL SalamatrixCompatFSGetNoItemsInPanelText(void* compat, char* text, int textSize);
void SalamatrixCompatFSShowSecurityInfo(void* compat, HWND parent);

void* SalamatrixCompatFSInterfaceOpenFS(void* compat, const char* fsName, int fsNameIndex);
void SalamatrixCompatFSInterfaceCloseFS(void* compat, void* fs);
void SalamatrixCompatFSInterfaceExecuteChangeDriveMenuItem(void* compat, int panel);
BOOL SalamatrixCompatFSInterfaceChangeDriveMenuItemContextMenu(void* compat, HWND parent, int panel, int x, int y,
                                                              void* pluginFS, const char* pluginFSName, int pluginFSNameIndex,
                                                              BOOL isDetachedFS, BOOL* refreshMenu, BOOL* closeMenu,
                                                              int* postCmd, void** postCmdParam);
void SalamatrixCompatFSInterfaceExecuteChangeDrivePostCommand(void* compat, int panel, int postCmd, void* postCmdParam);
void SalamatrixCompatFSInterfaceExecuteOnFS(void* compat, int panel, void* pluginFS, const char* pluginFSName,
                                            int pluginFSNameIndex, SalamatrixBridgeFile* file, int isDir);
BOOL SalamatrixCompatFSInterfaceDisconnectFS(void* compat, HWND parent, BOOL isInPanel, int panel, void* pluginFS,
                                            const char* pluginFSName, int pluginFSNameIndex);
void SalamatrixCompatFSInterfaceConvertPathToInternal(void* compat, const char* fsName, int fsNameIndex, char* path, int pathSize);
void SalamatrixCompatFSInterfaceConvertPathToExternal(void* compat, const char* fsName, int fsNameIndex, char* path, int pathSize);
void SalamatrixCompatFSInterfaceEnsureShareExistsOnServer(void* compat, int panel, const char* server, const char* share);

BOOL SalamatrixCompatViewerViewFile(void* compat, const char* name, int left, int top, int width, int height, UINT showCmd,
                                    BOOL alwaysOnTop, BOOL returnLock, HANDLE* lock, BOOL* lockOwner, void* sallyViewerData,
                                    int enumFilesSourceUID, int enumFilesCurrentIndex);
BOOL SalamatrixCompatViewerCanViewFile(void* compat, const char* name);
DWORD SalamatrixCompatMenuGetMenuItemState(void* compat, int id, DWORD eventMask);
BOOL SalamatrixCompatMenuExecuteMenuItem(void* compat, void* sallyOperations, HWND parent, int id, DWORD eventMask);
BOOL SalamatrixCompatMenuHelpForMenuItem(void* compat, HWND parent, int id);
void SalamatrixCompatMenuBuildMenu(void* compat, HWND parent);

void SalamatrixCompatPluginAbout(void* compat, HWND parent);
BOOL SalamatrixCompatPluginRelease(void* compat, HWND parent, BOOL force);
void SalamatrixCompatPluginLoadConfiguration(void* compat, HWND parent, HKEY regKey);
void SalamatrixCompatPluginSaveConfiguration(void* compat, HWND parent, HKEY regKey);
void SalamatrixCompatPluginConfiguration(void* compat, HWND parent);
void SalamatrixCompatPluginConnect(void* compat, HWND parent);
void SalamatrixCompatPluginReleasePluginDataInterface(void* compat, void* pluginData);
void* SalamatrixCompatPluginGetInterfaceForViewer(void* compat);
void* SalamatrixCompatPluginGetInterfaceForMenuExt(void* compat);
void* SalamatrixCompatPluginGetInterfaceForFS(void* compat);
void SalamatrixCompatPluginEvent(void* compat, int event, DWORD param);
void SalamatrixCompatPluginClearHistory(void* compat, HWND parent);
void SalamatrixCompatPluginAcceptChangeOnPathNotification(void* compat, const char* path, BOOL includingSubdirs);
void SalamatrixCompatPluginPasswordManagerEvent(void* compat, HWND parent, int event);

#ifdef __cplusplus
}
#endif
