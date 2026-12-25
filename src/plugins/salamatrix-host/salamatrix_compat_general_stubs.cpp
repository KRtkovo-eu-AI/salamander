// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Resolve the Sally panel that owns a live plugin FS. | Incremental FS updates need the panel index before they can change only the rows that differ. | | Grok 4.7 |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated stubs for CSalamatrixCompatGeneral. Do not edit by hand.
#include "salamatrix_compat_precomp.h"

int WINAPI CSalamatrixCompatGeneral::SalMessageBoxEx(const MSGBOXEX_PARAMS* params)
{
    UNREFERENCED_PARAMETER(params);
    return 0;
}

void WINAPI CSalamatrixCompatGeneral::RestoreFocusInSourcePanel()
{
}

int WINAPI CSalamatrixCompatGeneral::DialogError(HWND parent, DWORD flags, const char* fileName, const char* error, const char* title)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(flags); UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(error); UNREFERENCED_PARAMETER(title);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::DialogOverwrite(HWND parent, DWORD flags, const char* fileName1, const char* fileData1, const char* fileName2, const char* fileData2)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(flags); UNREFERENCED_PARAMETER(fileName1); UNREFERENCED_PARAMETER(fileData1); UNREFERENCED_PARAMETER(fileName2); UNREFERENCED_PARAMETER(fileData2);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::DialogQuestion(HWND parent, DWORD flags, const char* fileName, const char* question, const char* title)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(flags); UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(question); UNREFERENCED_PARAMETER(title);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::CheckAndCreateDirectory(const char* dir, HWND parent, BOOL quiet, char* errBuf, int errBufSize , char* firstCreatedDir, BOOL manualCrDir)
{
    UNREFERENCED_PARAMETER(dir); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(quiet); UNREFERENCED_PARAMETER(errBuf); UNREFERENCED_PARAMETER(errBufSize); UNREFERENCED_PARAMETER(firstCreatedDir); UNREFERENCED_PARAMETER(manualCrDir);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::TestFreeSpace(HWND parent, const char* path, const CQuadWord& totalSize, const char* messageTitle)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(totalSize); UNREFERENCED_PARAMETER(messageTitle);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::GetDiskFreeSpace(CQuadWord* retValue, const char* path, CQuadWord* total)
{
    UNREFERENCED_PARAMETER(retValue); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(total);
}

BOOL WINAPI CSalamatrixCompatGeneral::SalGetDiskFreeSpace(const char* path, LPDWORD lpSectorsPerCluster, LPDWORD lpBytesPerSector, LPDWORD lpNumberOfFreeClusters, LPDWORD lpTotalNumberOfClusters)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(lpSectorsPerCluster); UNREFERENCED_PARAMETER(lpBytesPerSector); UNREFERENCED_PARAMETER(lpNumberOfFreeClusters); UNREFERENCED_PARAMETER(lpTotalNumberOfClusters);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalGetVolumeInformation(const char* path, char* rootOrCurReparsePoint, LPTSTR lpVolumeNameBuffer, DWORD nVolumeNameSize, LPDWORD lpVolumeSerialNumber, LPDWORD lpMaximumComponentLength, LPDWORD lpFileSystemFlags, LPTSTR lpFileSystemNameBuffer, DWORD nFileSystemNameSize)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(rootOrCurReparsePoint); UNREFERENCED_PARAMETER(lpVolumeNameBuffer); UNREFERENCED_PARAMETER(nVolumeNameSize); UNREFERENCED_PARAMETER(lpVolumeSerialNumber); UNREFERENCED_PARAMETER(lpMaximumComponentLength); UNREFERENCED_PARAMETER(lpFileSystemFlags); UNREFERENCED_PARAMETER(lpFileSystemNameBuffer); UNREFERENCED_PARAMETER(nFileSystemNameSize);
    return FALSE;
}

UINT WINAPI CSalamatrixCompatGeneral::SalGetDriveType(const char* path)
{
    UNREFERENCED_PARAMETER(path);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalGetTempFileName(const char* path, const char* prefix, char* tmpName, BOOL file, DWORD* err)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(prefix); UNREFERENCED_PARAMETER(tmpName); UNREFERENCED_PARAMETER(file); UNREFERENCED_PARAMETER(err);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::RemoveTemporaryDir(const char* dir)
{
    UNREFERENCED_PARAMETER(dir);
}

BOOL WINAPI CSalamatrixCompatGeneral::SalMoveFile(const char* srcName, const char* destName, DWORD* err)
{
    UNREFERENCED_PARAMETER(srcName); UNREFERENCED_PARAMETER(destName); UNREFERENCED_PARAMETER(err);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalGetFileSize(HANDLE file, CQuadWord& size, DWORD& err)
{
    UNREFERENCED_PARAMETER(file); UNREFERENCED_PARAMETER(size); UNREFERENCED_PARAMETER(err);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::ExecuteAssociation(HWND parent, const char* path, const char* name)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(name);
}

BOOL WINAPI CSalamatrixCompatGeneral::GetTargetDirectory(HWND parent, HWND hCenterWindow, const char* title, const char* comment, char* path, BOOL onlyNet, const char* initDir)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(hCenterWindow); UNREFERENCED_PARAMETER(title); UNREFERENCED_PARAMETER(comment); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(onlyNet); UNREFERENCED_PARAMETER(initDir);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::PrepareMask(char* mask, const char* src)
{
    UNREFERENCED_PARAMETER(mask); UNREFERENCED_PARAMETER(src);
}

char* WINAPI CSalamatrixCompatGeneral::MaskName(char* buffer, int bufSize, const char* name, const char* mask)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufSize); UNREFERENCED_PARAMETER(name); UNREFERENCED_PARAMETER(mask);
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::PrepareExtMask(char* mask, const char* src)
{
    UNREFERENCED_PARAMETER(mask); UNREFERENCED_PARAMETER(src);
}

BOOL WINAPI CSalamatrixCompatGeneral::AgreeExtMask(const char* filename, const char* mask, BOOL hasExtension)
{
    UNREFERENCED_PARAMETER(filename); UNREFERENCED_PARAMETER(mask); UNREFERENCED_PARAMETER(hasExtension);
    return FALSE;
}

CSalamanderMaskGroup* WINAPI CSalamatrixCompatGeneral::AllocSalamanderMaskGroup()
{
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::FreeSalamanderMaskGroup(CSalamanderMaskGroup* maskGroup)
{
    UNREFERENCED_PARAMETER(maskGroup);
}

void WINAPI CSalamatrixCompatGeneral::GetLowerAndUpperCase(unsigned char** lowerCase, unsigned char** upperCase)
{
    UNREFERENCED_PARAMETER(lowerCase); UNREFERENCED_PARAMETER(upperCase);
}

void WINAPI CSalamatrixCompatGeneral::ToLowerCase(char* str)
{
    UNREFERENCED_PARAMETER(str);
}

void WINAPI CSalamatrixCompatGeneral::ToUpperCase(char* str)
{
    UNREFERENCED_PARAMETER(str);
}

int WINAPI CSalamatrixCompatGeneral::StrCmpEx(const char* s1, int l1, const char* s2, int l2)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(l1); UNREFERENCED_PARAMETER(s2); UNREFERENCED_PARAMETER(l2);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::StrICpy(char* dest, const char* src)
{
    UNREFERENCED_PARAMETER(dest); UNREFERENCED_PARAMETER(src);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::StrICmp(const char* s1, const char* s2)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(s2);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::StrICmpEx(const char* s1, int l1, const char* s2, int l2)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(l1); UNREFERENCED_PARAMETER(s2); UNREFERENCED_PARAMETER(l2);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::StrNICmp(const char* s1, const char* s2, int n)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(s2); UNREFERENCED_PARAMETER(n);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::MemICmp(const void* buf1, const void* buf2, int n)
{
    UNREFERENCED_PARAMETER(buf1); UNREFERENCED_PARAMETER(buf2); UNREFERENCED_PARAMETER(n);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::RegSetStrICmp(const char* s1, const char* s2)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(s2);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::RegSetStrICmpEx(const char* s1, int l1, const char* s2, int l2, BOOL* numericalyEqual)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(l1); UNREFERENCED_PARAMETER(s2); UNREFERENCED_PARAMETER(l2); UNREFERENCED_PARAMETER(numericalyEqual);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::RegSetStrCmp(const char* s1, const char* s2)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(s2);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::RegSetStrCmpEx(const char* s1, int l1, const char* s2, int l2, BOOL* numericalyEqual)
{
    UNREFERENCED_PARAMETER(s1); UNREFERENCED_PARAMETER(l1); UNREFERENCED_PARAMETER(s2); UNREFERENCED_PARAMETER(l2); UNREFERENCED_PARAMETER(numericalyEqual);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetLastWindowsPanelPath(int panel, char* buffer, int bufferSize)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferSize);
    return FALSE;
}

CPluginFSInterfaceAbstract* WINAPI CSalamatrixCompatGeneral::GetPanelPluginFS(int panel)
{
    UNREFERENCED_PARAMETER(panel);
    return NULL;
}

CPluginDataInterfaceAbstract* WINAPI CSalamatrixCompatGeneral::GetPanelPluginData(int panel)
{
    UNREFERENCED_PARAMETER(panel);
    return NULL;
}

int WINAPI CSalamatrixCompatGeneral::GetPanelTopIndex(int panel)
{
    UNREFERENCED_PARAMETER(panel);
    return 0;
}

void WINAPI CSalamatrixCompatGeneral::SkipOneActivateRefresh()
{
}

BOOL WINAPI CSalamatrixCompatGeneral::GetFilterFromPanel(int panel, char* masks, int masksBufSize)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(masks); UNREFERENCED_PARAMETER(masksBufSize);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetPanelWithPluginFS(CPluginFSInterfaceAbstract* pluginFS, int& panel)
{
    return SalamatrixSallyGetPanelWithPluginFS(SalamatrixSallyLookupFS(pluginFS), &panel);
}

void WINAPI CSalamatrixCompatGeneral::ChangePanel()
{
}

char* WINAPI CSalamatrixCompatGeneral::NumberToStr(char* buffer, const CQuadWord& number)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(number);
    return NULL;
}

char* WINAPI CSalamatrixCompatGeneral::PrintTimeLeft(char* buf, const CQuadWord& secs)
{
    UNREFERENCED_PARAMETER(buf); UNREFERENCED_PARAMETER(secs);
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGeneral::HasTheSameRootPath(const char* path1, const char* path2)
{
    UNREFERENCED_PARAMETER(path1); UNREFERENCED_PARAMETER(path2);
    return FALSE;
}

int WINAPI CSalamatrixCompatGeneral::CommonPrefixLength(const char* path1, const char* path2)
{
    UNREFERENCED_PARAMETER(path1); UNREFERENCED_PARAMETER(path2);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::PathIsPrefix(const char* prefix, const char* path)
{
    UNREFERENCED_PARAMETER(prefix); UNREFERENCED_PARAMETER(path);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsTheSamePath(const char* path1, const char* path2)
{
    UNREFERENCED_PARAMETER(path1); UNREFERENCED_PARAMETER(path2);
    return FALSE;
}

int WINAPI CSalamatrixCompatGeneral::GetRootPath(char* root, const char* path)
{
    UNREFERENCED_PARAMETER(root); UNREFERENCED_PARAMETER(path);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::CutDirectory(char* path, char** cutDir)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(cutDir);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalPathAddBackslash(char* path, int pathSize)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(pathSize);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SalPathRemoveBackslash(char* path)
{
    UNREFERENCED_PARAMETER(path);
}

void WINAPI CSalamatrixCompatGeneral::SalPathStripPath(char* path)
{
    UNREFERENCED_PARAMETER(path);
}

void WINAPI CSalamatrixCompatGeneral::SalPathRemoveExtension(char* path)
{
    UNREFERENCED_PARAMETER(path);
}

BOOL WINAPI CSalamatrixCompatGeneral::SalPathAddExtension(char* path, const char* extension, int pathSize)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(extension); UNREFERENCED_PARAMETER(pathSize);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalPathRenameExtension(char* path, const char* extension, int pathSize)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(extension); UNREFERENCED_PARAMETER(pathSize);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalGetFullName(char* name, int* errTextID, const char* curDir, char* nextFocus, int nameBufSize)
{
    UNREFERENCED_PARAMETER(name); UNREFERENCED_PARAMETER(errTextID); UNREFERENCED_PARAMETER(curDir); UNREFERENCED_PARAMETER(nextFocus); UNREFERENCED_PARAMETER(nameBufSize);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SalUpdateDefaultDir(BOOL activePrefered)
{
    UNREFERENCED_PARAMETER(activePrefered);
}

char* WINAPI CSalamatrixCompatGeneral::GetGFNErrorText(int GFN, char* buf, int bufSize)
{
    UNREFERENCED_PARAMETER(GFN); UNREFERENCED_PARAMETER(buf); UNREFERENCED_PARAMETER(bufSize);
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::FocusNameInPanel(int panel, const char* path, const char* name)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(name);
}

BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPathToArchive(int panel, const char* archive, const char* archivePath, int* failReason, int suggestedTopIndex, const char* suggestedFocusName, BOOL forceUpdate)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(archive); UNREFERENCED_PARAMETER(archivePath); UNREFERENCED_PARAMETER(failReason); UNREFERENCED_PARAMETER(suggestedTopIndex); UNREFERENCED_PARAMETER(suggestedFocusName); UNREFERENCED_PARAMETER(forceUpdate);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPathToDetachedFS(int panel, CPluginFSInterfaceAbstract* detachedFS, int* failReason, int suggestedTopIndex, const char* suggestedFocusName)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(detachedFS); UNREFERENCED_PARAMETER(failReason); UNREFERENCED_PARAMETER(suggestedTopIndex); UNREFERENCED_PARAMETER(suggestedFocusName);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPathToFixedDrive(int panel, int* failReason)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(failReason);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::PostRefreshPanelPath(int panel, BOOL focusFirstNewItem)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(focusFirstNewItem);
}

void WINAPI CSalamatrixCompatGeneral::RemoveAmpersands(char* text)
{
    UNREFERENCED_PARAMETER(text);
}

BOOL WINAPI CSalamatrixCompatGeneral::ValidateVarString(HWND msgParent, const char* varText, int& errorPos1, int& errorPos2, const CSalamanderVarStrEntry* variables)
{
    UNREFERENCED_PARAMETER(msgParent); UNREFERENCED_PARAMETER(varText); UNREFERENCED_PARAMETER(errorPos1); UNREFERENCED_PARAMETER(errorPos2); UNREFERENCED_PARAMETER(variables);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ExpandVarString(HWND msgParent, const char* varText, char* buffer, int bufferLen, const CSalamanderVarStrEntry* variables, void* param, BOOL ignoreEnvVarNotFoundOrTooLong, DWORD* varPlacements, int* varPlacementsCount, BOOL detectMaxVarWidths, int* maxVarWidths, int maxVarWidthsCount)
{
    UNREFERENCED_PARAMETER(msgParent); UNREFERENCED_PARAMETER(varText); UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferLen); UNREFERENCED_PARAMETER(variables); UNREFERENCED_PARAMETER(param); UNREFERENCED_PARAMETER(ignoreEnvVarNotFoundOrTooLong); UNREFERENCED_PARAMETER(varPlacements); UNREFERENCED_PARAMETER(varPlacementsCount); UNREFERENCED_PARAMETER(detectMaxVarWidths); UNREFERENCED_PARAMETER(maxVarWidths); UNREFERENCED_PARAMETER(maxVarWidthsCount);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::PostUnloadThisPlugin()
{
}

BOOL WINAPI CSalamatrixCompatGeneral::EnumInstalledModules(int* index, char* module, char* version)
{
    UNREFERENCED_PARAMETER(index); UNREFERENCED_PARAMETER(module); UNREFERENCED_PARAMETER(version);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::CallLoadOrSaveConfiguration(BOOL load, FSalLoadOrSaveConfiguration loadOrSaveFunc, void* param)
{
    UNREFERENCED_PARAMETER(load); UNREFERENCED_PARAMETER(loadOrSaveFunc); UNREFERENCED_PARAMETER(param);
}

void WINAPI CSalamatrixCompatGeneral::PostMenuExtCommand(int id, BOOL waitForSalIdle)
{
    UNREFERENCED_PARAMETER(id); UNREFERENCED_PARAMETER(waitForSalIdle);
}

BOOL WINAPI CSalamatrixCompatGeneral::SalamanderIsNotBusy(DWORD* lastIdleTime)
{
    UNREFERENCED_PARAMETER(lastIdleTime);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SetPluginBugReportInfo(const char* message, const char* email)
{
    UNREFERENCED_PARAMETER(message); UNREFERENCED_PARAMETER(email);
}

BOOL WINAPI CSalamatrixCompatGeneral::IsPluginInstalled(const char* pluginSPL)
{
    UNREFERENCED_PARAMETER(pluginSPL);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ViewFileInPluginViewer(const char* pluginSPL, CSalamanderPluginViewerData* pluginData, BOOL useCache, const char* rootTmpPath, const char* fileNameInCache, int& error)
{
    UNREFERENCED_PARAMETER(pluginSPL); UNREFERENCED_PARAMETER(pluginData); UNREFERENCED_PARAMETER(useCache); UNREFERENCED_PARAMETER(rootTmpPath); UNREFERENCED_PARAMETER(fileNameInCache); UNREFERENCED_PARAMETER(error);
    return FALSE;
}

DWORD WINAPI CSalamatrixCompatGeneral::SalCheckPath(BOOL echo, const char* path, DWORD err, HWND parent)
{
    UNREFERENCED_PARAMETER(echo); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(err); UNREFERENCED_PARAMETER(parent);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalCheckAndRestorePath(HWND parent, const char* path, BOOL tryNet)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(tryNet);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalCheckAndRestorePathWithCut(HWND parent, char* path, BOOL& tryNet, DWORD& err, DWORD& lastErr, BOOL& pathInvalid, BOOL& cut, BOOL donotReconnect)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(tryNet); UNREFERENCED_PARAMETER(err); UNREFERENCED_PARAMETER(lastErr); UNREFERENCED_PARAMETER(pathInvalid); UNREFERENCED_PARAMETER(cut); UNREFERENCED_PARAMETER(donotReconnect);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalParsePath(HWND parent, char* path, int& type, BOOL& isDir, char*& secondPart, const char* errorTitle, char* nextFocus, BOOL curPathIsDiskOrArchive, const char* curPath, const char* curArchivePath, int* error, int pathBufSize)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(type); UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(secondPart); UNREFERENCED_PARAMETER(errorTitle); UNREFERENCED_PARAMETER(nextFocus); UNREFERENCED_PARAMETER(curPathIsDiskOrArchive); UNREFERENCED_PARAMETER(curPath); UNREFERENCED_PARAMETER(curArchivePath); UNREFERENCED_PARAMETER(error); UNREFERENCED_PARAMETER(pathBufSize);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalSplitWindowsPath(HWND parent, const char* title, const char* errorTitle, int selCount, char* path, char* secondPart, BOOL pathIsDir, BOOL backslashAtEnd, const char* dirName, const char* curDiskPath, char*& mask)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(title); UNREFERENCED_PARAMETER(errorTitle); UNREFERENCED_PARAMETER(selCount); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(secondPart); UNREFERENCED_PARAMETER(pathIsDir); UNREFERENCED_PARAMETER(backslashAtEnd); UNREFERENCED_PARAMETER(dirName); UNREFERENCED_PARAMETER(curDiskPath); UNREFERENCED_PARAMETER(mask);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalSplitGeneralPath(HWND parent, const char* title, const char* errorTitle, int selCount, char* path, char* afterRoot, char* secondPart, BOOL pathIsDir, BOOL backslashAtEnd, const char* dirName, const char* curPath, char*& mask, char* newDirs, SGP_IsTheSamePathF isTheSamePathF)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(title); UNREFERENCED_PARAMETER(errorTitle); UNREFERENCED_PARAMETER(selCount); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(afterRoot); UNREFERENCED_PARAMETER(secondPart); UNREFERENCED_PARAMETER(pathIsDir); UNREFERENCED_PARAMETER(backslashAtEnd); UNREFERENCED_PARAMETER(dirName); UNREFERENCED_PARAMETER(curPath); UNREFERENCED_PARAMETER(mask); UNREFERENCED_PARAMETER(newDirs); UNREFERENCED_PARAMETER(isTheSamePathF);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalRemovePointsFromPath(char* afterRoot)
{
    UNREFERENCED_PARAMETER(afterRoot);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::AlterFileName(char* tgtName, char* srcName, int format, int changedParts, BOOL isDir)
{
    UNREFERENCED_PARAMETER(tgtName); UNREFERENCED_PARAMETER(srcName); UNREFERENCED_PARAMETER(format); UNREFERENCED_PARAMETER(changedParts); UNREFERENCED_PARAMETER(isDir);
}

void WINAPI CSalamatrixCompatGeneral::CreateSafeWaitWindow(const char* message, const char* caption, int delay, BOOL showCloseButton, HWND hForegroundWnd)
{
    UNREFERENCED_PARAMETER(message); UNREFERENCED_PARAMETER(caption); UNREFERENCED_PARAMETER(delay); UNREFERENCED_PARAMETER(showCloseButton); UNREFERENCED_PARAMETER(hForegroundWnd);
}

void WINAPI CSalamatrixCompatGeneral::DestroySafeWaitWindow()
{
}

void WINAPI CSalamatrixCompatGeneral::ShowSafeWaitWindow(BOOL show)
{
    UNREFERENCED_PARAMETER(show);
}

BOOL WINAPI CSalamatrixCompatGeneral::GetSafeWaitWindowClosePressed()
{
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SetSafeWaitWindowText(const char* message)
{
    UNREFERENCED_PARAMETER(message);
}

BOOL WINAPI CSalamatrixCompatGeneral::GetFileFromCache(const char* uniqueFileName, const char*& tmpName, HANDLE fileLock)
{
    UNREFERENCED_PARAMETER(uniqueFileName); UNREFERENCED_PARAMETER(tmpName); UNREFERENCED_PARAMETER(fileLock);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::UnlockFileInCache(HANDLE fileLock)
{
    UNREFERENCED_PARAMETER(fileLock);
}

BOOL WINAPI CSalamatrixCompatGeneral::MoveFileToCache(const char* uniqueFileName, const char* nameInCache, const char* rootTmpPath, const char* newFileName, const CQuadWord& newFileSize, BOOL* alreadyExists)
{
    UNREFERENCED_PARAMETER(uniqueFileName); UNREFERENCED_PARAMETER(nameInCache); UNREFERENCED_PARAMETER(rootTmpPath); UNREFERENCED_PARAMETER(newFileName); UNREFERENCED_PARAMETER(newFileSize); UNREFERENCED_PARAMETER(alreadyExists);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::RemoveOneFileFromCache(const char* uniqueFileName)
{
    UNREFERENCED_PARAMETER(uniqueFileName);
}

void WINAPI CSalamatrixCompatGeneral::RemoveFilesFromCache(const char* fileNamesRoot)
{
    UNREFERENCED_PARAMETER(fileNamesRoot);
}

BOOL WINAPI CSalamatrixCompatGeneral::EnumConversionTables(HWND parent, int* index, const char** name, const char** table)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(index); UNREFERENCED_PARAMETER(name); UNREFERENCED_PARAMETER(table);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetConversionTable(HWND parent, char* table, const char* conversion)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(table); UNREFERENCED_PARAMETER(conversion);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::GetWindowsCodePage(HWND parent, char* codePage)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(codePage);
}

void WINAPI CSalamatrixCompatGeneral::RecognizeFileType(HWND parent, const char* pattern, int patternLen, BOOL forceText, BOOL* isText, char* codePage)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(pattern); UNREFERENCED_PARAMETER(patternLen); UNREFERENCED_PARAMETER(forceText); UNREFERENCED_PARAMETER(isText); UNREFERENCED_PARAMETER(codePage);
}

BOOL WINAPI CSalamatrixCompatGeneral::IsANSIText(const char* text, int textLen)
{
    UNREFERENCED_PARAMETER(text); UNREFERENCED_PARAMETER(textLen);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::CallPluginOperationFromDisk(int panel, SalPluginOperationFromDisk callback, void* param)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(callback); UNREFERENCED_PARAMETER(param);
}

BYTE WINAPI CSalamatrixCompatGeneral::GetUserDefaultCharset()
{
    return 0;
}

CSalamanderBMSearchData* WINAPI CSalamatrixCompatGeneral::AllocSalamanderBMSearchData()
{
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::FreeSalamanderBMSearchData(CSalamanderBMSearchData* data)
{
    UNREFERENCED_PARAMETER(data);
}

CSalamanderREGEXPSearchData* WINAPI CSalamatrixCompatGeneral::AllocSalamanderREGEXPSearchData()
{
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::FreeSalamanderREGEXPSearchData(CSalamanderREGEXPSearchData* data)
{
    UNREFERENCED_PARAMETER(data);
}

BOOL WINAPI CSalamatrixCompatGeneral::EnumSalamanderCommands(int* index, int* salCmd, char* nameBuf, int nameBufSize, BOOL* enabled, int* type)
{
    UNREFERENCED_PARAMETER(index); UNREFERENCED_PARAMETER(salCmd); UNREFERENCED_PARAMETER(nameBuf); UNREFERENCED_PARAMETER(nameBufSize); UNREFERENCED_PARAMETER(enabled); UNREFERENCED_PARAMETER(type);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SetUserWorkedOnPanelPath(int panel)
{
    UNREFERENCED_PARAMETER(panel);
}

void WINAPI CSalamatrixCompatGeneral::StoreSelectionOnPanelPath(int panel)
{
    UNREFERENCED_PARAMETER(panel);
}

DWORD WINAPI CSalamatrixCompatGeneral::UpdateCrc32(const void* buffer, DWORD count, DWORD crcVal)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(count); UNREFERENCED_PARAMETER(crcVal);
    return 0;
}

CSalamanderMD5* WINAPI CSalamatrixCompatGeneral::AllocSalamanderMD5()
{
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::FreeSalamanderMD5(CSalamanderMD5* md5)
{
    UNREFERENCED_PARAMETER(md5);
}

BOOL WINAPI CSalamatrixCompatGeneral::LookForSubTexts(char* text, DWORD* varPlacements, int* varPlacementsCount)
{
    UNREFERENCED_PARAMETER(text); UNREFERENCED_PARAMETER(varPlacements); UNREFERENCED_PARAMETER(varPlacementsCount);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::WaitForESCRelease()
{
}

DWORD WINAPI CSalamatrixCompatGeneral::GetMouseWheelScrollLines()
{
    return 0;
}

HWND WINAPI CSalamatrixCompatGeneral::GetTopVisibleParent(HWND hParent)
{
    UNREFERENCED_PARAMETER(hParent);
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGeneral::MultiMonGetDefaultWindowPos(HWND hByWnd, POINT* p)
{
    UNREFERENCED_PARAMETER(hByWnd); UNREFERENCED_PARAMETER(p);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::MultiMonGetClipRectByRect(const RECT* rect, RECT* workClipRect, RECT* monitorClipRect)
{
    UNREFERENCED_PARAMETER(rect); UNREFERENCED_PARAMETER(workClipRect); UNREFERENCED_PARAMETER(monitorClipRect);
}

void WINAPI CSalamatrixCompatGeneral::MultiMonGetClipRectByWindow(HWND hByWnd, RECT* workClipRect, RECT* monitorClipRect)
{
    UNREFERENCED_PARAMETER(hByWnd); UNREFERENCED_PARAMETER(workClipRect); UNREFERENCED_PARAMETER(monitorClipRect);
}

BOOL WINAPI CSalamatrixCompatGeneral::MultiMonEnsureRectVisible(RECT* rect, BOOL partialOK)
{
    UNREFERENCED_PARAMETER(rect); UNREFERENCED_PARAMETER(partialOK);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::InstallWordBreakProc(HWND hWindow)
{
    UNREFERENCED_PARAMETER(hWindow);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsFirstInstance3OrLater()
{
    return FALSE;
}

int WINAPI CSalamatrixCompatGeneral::ExpandPluralString(char* buffer, int bufferSize, const char* format, int parametersCount, const CQuadWord* parametersArray)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferSize); UNREFERENCED_PARAMETER(format); UNREFERENCED_PARAMETER(parametersCount); UNREFERENCED_PARAMETER(parametersArray);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::ExpandPluralFilesDirs(char* buffer, int bufferSize, int files, int dirs, int mode, BOOL forDlgCaption)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferSize); UNREFERENCED_PARAMETER(files); UNREFERENCED_PARAMETER(dirs); UNREFERENCED_PARAMETER(mode); UNREFERENCED_PARAMETER(forDlgCaption);
    return 0;
}

int WINAPI CSalamatrixCompatGeneral::ExpandPluralBytesFilesDirs(char* buffer, int bufferSize, const CQuadWord& selectedBytes, int files, int dirs, BOOL useSubTexts)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferSize); UNREFERENCED_PARAMETER(selectedBytes); UNREFERENCED_PARAMETER(files); UNREFERENCED_PARAMETER(dirs); UNREFERENCED_PARAMETER(useSubTexts);
    return 0;
}

void WINAPI CSalamatrixCompatGeneral::GetCommonFSOperSourceDescr(char* sourceDescr, int sourceDescrSize, int panel, int selectedFiles, int selectedDirs, const char* fileOrDirName, BOOL isDir, BOOL forDlgCaption)
{
    UNREFERENCED_PARAMETER(sourceDescr); UNREFERENCED_PARAMETER(sourceDescrSize); UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(selectedFiles); UNREFERENCED_PARAMETER(selectedDirs); UNREFERENCED_PARAMETER(fileOrDirName); UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(forDlgCaption);
}

void WINAPI CSalamatrixCompatGeneral::AddStrToStr(char* dstStr, int dstBufSize, const char* srcStr)
{
    UNREFERENCED_PARAMETER(dstStr); UNREFERENCED_PARAMETER(dstBufSize); UNREFERENCED_PARAMETER(srcStr);
}

BOOL WINAPI CSalamatrixCompatGeneral::SalIsValidFileNameComponent(const char* fileNameComponent)
{
    UNREFERENCED_PARAMETER(fileNameComponent);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SalMakeValidFileNameComponent(char* fileNameComponent)
{
    UNREFERENCED_PARAMETER(fileNameComponent);
}

BOOL WINAPI CSalamatrixCompatGeneral::IsFileEnumSourcePanel(int srcUID, int* panel)
{
    UNREFERENCED_PARAMETER(srcUID); UNREFERENCED_PARAMETER(panel);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetNextFileNameForViewer(int srcUID, int* lastFileIndex, const char* lastFileName, BOOL preferSelected, BOOL onlyAssociatedExtensions, char* fileName, BOOL* noMoreFiles, BOOL* srcBusy)
{
    UNREFERENCED_PARAMETER(srcUID); UNREFERENCED_PARAMETER(lastFileIndex); UNREFERENCED_PARAMETER(lastFileName); UNREFERENCED_PARAMETER(preferSelected); UNREFERENCED_PARAMETER(onlyAssociatedExtensions); UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(noMoreFiles); UNREFERENCED_PARAMETER(srcBusy);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetPreviousFileNameForViewer(int srcUID, int* lastFileIndex, const char* lastFileName, BOOL preferSelected, BOOL onlyAssociatedExtensions, char* fileName, BOOL* noMoreFiles, BOOL* srcBusy)
{
    UNREFERENCED_PARAMETER(srcUID); UNREFERENCED_PARAMETER(lastFileIndex); UNREFERENCED_PARAMETER(lastFileName); UNREFERENCED_PARAMETER(preferSelected); UNREFERENCED_PARAMETER(onlyAssociatedExtensions); UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(noMoreFiles); UNREFERENCED_PARAMETER(srcBusy);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsFileNameForViewerSelected(int srcUID, int lastFileIndex, const char* lastFileName, BOOL* isFileSelected, BOOL* srcBusy)
{
    UNREFERENCED_PARAMETER(srcUID); UNREFERENCED_PARAMETER(lastFileIndex); UNREFERENCED_PARAMETER(lastFileName); UNREFERENCED_PARAMETER(isFileSelected); UNREFERENCED_PARAMETER(srcBusy);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::SetSelectionOnFileNameForViewer(int srcUID, int lastFileIndex, const char* lastFileName, BOOL select, BOOL* srcBusy)
{
    UNREFERENCED_PARAMETER(srcUID); UNREFERENCED_PARAMETER(lastFileIndex); UNREFERENCED_PARAMETER(lastFileName); UNREFERENCED_PARAMETER(select); UNREFERENCED_PARAMETER(srcBusy);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetStdHistoryValues(int historyID, char*** historyArr, int* historyItemsCount)
{
    UNREFERENCED_PARAMETER(historyID); UNREFERENCED_PARAMETER(historyArr); UNREFERENCED_PARAMETER(historyItemsCount);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::AddValueToStdHistoryValues(char** historyArr, int historyItemsCount, const char* value, BOOL caseSensitiveValue)
{
    UNREFERENCED_PARAMETER(historyArr); UNREFERENCED_PARAMETER(historyItemsCount); UNREFERENCED_PARAMETER(value); UNREFERENCED_PARAMETER(caseSensitiveValue);
}

void WINAPI CSalamatrixCompatGeneral::LoadComboFromStdHistoryValues(HWND combo, char** historyArr, int historyItemsCount)
{
    UNREFERENCED_PARAMETER(combo); UNREFERENCED_PARAMETER(historyArr); UNREFERENCED_PARAMETER(historyItemsCount);
}

BOOL WINAPI CSalamatrixCompatGeneral::CanUse256ColorsBitmap()
{
    return FALSE;
}

HWND WINAPI CSalamatrixCompatGeneral::GetWndToFlash(HWND parent)
{
    UNREFERENCED_PARAMETER(parent);
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::ActivateDropTarget(HWND dropTarget, HWND progressWnd)
{
    UNREFERENCED_PARAMETER(dropTarget); UNREFERENCED_PARAMETER(progressWnd);
}

void WINAPI CSalamatrixCompatGeneral::PostOpenPackDlgForThisPlugin(int delFilesAfterPacking)
{
    UNREFERENCED_PARAMETER(delFilesAfterPacking);
}

void WINAPI CSalamatrixCompatGeneral::PostOpenUnpackDlgForThisPlugin(const char* unpackMask)
{
    UNREFERENCED_PARAMETER(unpackMask);
}

HANDLE WINAPI CSalamatrixCompatGeneral::SalCreateFileEx(const char* fileName, DWORD desiredAccess, DWORD shareMode, DWORD flagsAndAttributes, DWORD* err)
{
    UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(desiredAccess); UNREFERENCED_PARAMETER(shareMode); UNREFERENCED_PARAMETER(flagsAndAttributes); UNREFERENCED_PARAMETER(err);
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGeneral::SalCreateDirectoryEx(const char* name, DWORD* err)
{
    UNREFERENCED_PARAMETER(name); UNREFERENCED_PARAMETER(err);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::PanelStopMonitoring(int panel, BOOL stopMonitoring)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(stopMonitoring);
}

CSalamanderDirectoryAbstract* WINAPI CSalamatrixCompatGeneral::AllocSalamanderDirectory(BOOL isForFS)
{
    UNREFERENCED_PARAMETER(isForFS);
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::FreeSalamanderDirectory(CSalamanderDirectoryAbstract* salDir)
{
    UNREFERENCED_PARAMETER(salDir);
}

int WINAPI CSalamatrixCompatGeneral::KillPluginFSTimer(CPluginFSInterfaceAbstract* timerOwner, BOOL allTimers, DWORD timerParam)
{
    UNREFERENCED_PARAMETER(timerOwner); UNREFERENCED_PARAMETER(allTimers); UNREFERENCED_PARAMETER(timerParam);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetChangeDriveMenuItemVisibility()
{
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SetChangeDriveMenuItemVisibility(BOOL visible)
{
    UNREFERENCED_PARAMETER(visible);
}

void WINAPI CSalamatrixCompatGeneral::OleSpySetBreak(int alloc)
{
    UNREFERENCED_PARAMETER(alloc);
}

HICON WINAPI CSalamatrixCompatGeneral::GetSalamanderIcon(int icon, int iconSize)
{
    UNREFERENCED_PARAMETER(icon); UNREFERENCED_PARAMETER(iconSize);
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetFileIcon(const char* path, BOOL pathIsPIDL, HICON* hIcon, int iconSize, BOOL fallbackToDefIcon, BOOL defIconIsDir)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(pathIsPIDL); UNREFERENCED_PARAMETER(hIcon); UNREFERENCED_PARAMETER(iconSize); UNREFERENCED_PARAMETER(fallbackToDefIcon); UNREFERENCED_PARAMETER(defIconIsDir);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::DisconnectFSFromPanel(HWND parent, int panel)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(panel);
}

BOOL WINAPI CSalamatrixCompatGeneral::IsArchiveHandledByThisPlugin(const char* name)
{
    UNREFERENCED_PARAMETER(name);
    return FALSE;
}

int WINAPI CSalamatrixCompatGeneral::IsFileLink(const char* fileExtension)
{
    UNREFERENCED_PARAMETER(fileExtension);
    return 0;
}

DWORD WINAPI CSalamatrixCompatGeneral::GetImageListColorFlags()
{
    return 0;
}

void WINAPI CSalamatrixCompatGeneral::SetHelpFileName(const char* chmName)
{
    UNREFERENCED_PARAMETER(chmName);
}

BOOL WINAPI CSalamatrixCompatGeneral::OpenHtmlHelp(HWND parent, CHtmlHelpCommand command, DWORD_PTR dwData, BOOL quiet)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(command); UNREFERENCED_PARAMETER(dwData); UNREFERENCED_PARAMETER(quiet);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::PathsAreOnTheSameVolume(const char* path1, const char* path2, BOOL* resIsOnlyEstimation)
{
    UNREFERENCED_PARAMETER(path1); UNREFERENCED_PARAMETER(path2); UNREFERENCED_PARAMETER(resIsOnlyEstimation);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::GetPanelEnumFilesParams(int panel, int* enumFilesSourceUID, int* enumFilesCurrentIndex)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(enumFilesSourceUID); UNREFERENCED_PARAMETER(enumFilesCurrentIndex);
}

BOOL WINAPI CSalamatrixCompatGeneral::PostRefreshPanelFS2(CPluginFSInterfaceAbstract* modifiedFS, BOOL focusFirstNewItem)
{
    UNREFERENCED_PARAMETER(modifiedFS); UNREFERENCED_PARAMETER(focusFirstNewItem);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPathToRescuePathOrFixedDrive(int panel, int* failReason)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(failReason);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SetPluginIsNethood()
{
}

void WINAPI CSalamatrixCompatGeneral::OpenNetworkContextMenu(HWND parent, int panel, BOOL forItems, int menuX, int menuY, const char* netPath, char* newlyMappedDrive)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(forItems); UNREFERENCED_PARAMETER(menuX); UNREFERENCED_PARAMETER(menuY); UNREFERENCED_PARAMETER(netPath); UNREFERENCED_PARAMETER(newlyMappedDrive);
}

BOOL WINAPI CSalamatrixCompatGeneral::DuplicateBackslashes(char* buffer, int bufferSize)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferSize);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::ShowSecurityIcon(int panel, BOOL showIcon, BOOL isLocked, const char* tooltip)
{
    UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(showIcon); UNREFERENCED_PARAMETER(isLocked); UNREFERENCED_PARAMETER(tooltip);
}

void WINAPI CSalamatrixCompatGeneral::RemoveCurrentPathFromHistory(int panel)
{
    UNREFERENCED_PARAMETER(panel);
}

BOOL WINAPI CSalamatrixCompatGeneral::IsUserAdmin()
{
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsRemoteSession()
{
    return FALSE;
}

DWORD WINAPI CSalamatrixCompatGeneral::SalWNetAddConnection2Interactive(LPNETRESOURCE lpNetResource)
{
    UNREFERENCED_PARAMETER(lpNetResource);
    return 0;
}

DWORD WINAPI CSalamatrixCompatGeneral::GetMouseWheelScrollChars()
{
    return 0;
}

CSalamanderZLIBAbstract* WINAPI CSalamatrixCompatGeneral::GetSalamanderZLIB()
{
    return NULL;
}

CSalamanderPNGAbstract* WINAPI CSalamatrixCompatGeneral::GetSalamanderPNG()
{
    return NULL;
}

CSalamanderCryptAbstract* WINAPI CSalamatrixCompatGeneral::GetSalamanderCrypt()
{
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::SetPluginUsesPasswordManager()
{
}

CSalamanderPasswordManagerAbstract* WINAPI CSalamatrixCompatGeneral::GetSalamanderPasswordManager()
{
    return NULL;
}

BOOL WINAPI CSalamatrixCompatGeneral::OpenHtmlHelpForSalamander(HWND parent, CHtmlHelpCommand command, DWORD_PTR dwData, BOOL quiet)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(command); UNREFERENCED_PARAMETER(dwData); UNREFERENCED_PARAMETER(quiet);
    return FALSE;
}

CSalamanderBZIP2Abstract* WINAPI CSalamatrixCompatGeneral::GetSalamanderBZIP2()
{
    return NULL;
}

void WINAPI CSalamatrixCompatGeneral::GetFocusedItemMenuPos(POINT* pos)
{
    UNREFERENCED_PARAMETER(pos);
}

void WINAPI CSalamatrixCompatGeneral::LockMainWindow(BOOL lock, HWND hToolWnd, const char* lockReason)
{
    UNREFERENCED_PARAMETER(lock); UNREFERENCED_PARAMETER(hToolWnd); UNREFERENCED_PARAMETER(lockReason);
}

BOOL WINAPI CSalamatrixCompatGeneral::GetMenuItemHotKey(int id, WORD* hotKey, char* hotKeyText, int hotKeyTextSize)
{
    UNREFERENCED_PARAMETER(id); UNREFERENCED_PARAMETER(hotKey); UNREFERENCED_PARAMETER(hotKeyText); UNREFERENCED_PARAMETER(hotKeyTextSize);
    return FALSE;
}

LONG WINAPI CSalamatrixCompatGeneral::SalRegQueryValue(HKEY hKey, LPCSTR lpSubKey, LPSTR lpData, PLONG lpcbData)
{
    UNREFERENCED_PARAMETER(hKey); UNREFERENCED_PARAMETER(lpSubKey); UNREFERENCED_PARAMETER(lpData); UNREFERENCED_PARAMETER(lpcbData);
    return 0;
}

LONG WINAPI CSalamatrixCompatGeneral::SalRegQueryValueEx(HKEY hKey, LPCSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData)
{
    UNREFERENCED_PARAMETER(hKey); UNREFERENCED_PARAMETER(lpValueName); UNREFERENCED_PARAMETER(lpReserved); UNREFERENCED_PARAMETER(lpType); UNREFERENCED_PARAMETER(lpData); UNREFERENCED_PARAMETER(lpcbData);
    return 0;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsPathOnSSD(const char* path)
{
    UNREFERENCED_PARAMETER(path);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsUNCPath(const char* path)
{
    UNREFERENCED_PARAMETER(path);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ResolveSubsts(char* resPath)
{
    UNREFERENCED_PARAMETER(resPath);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::ResolveLocalPathWithReparsePoints(char* resPath, const char* path, BOOL* cutResPathIsPossible, BOOL* rootOrCurReparsePointSet, char* rootOrCurReparsePoint, char* junctionOrSymlinkTgt, int* linkType, char* netPath)
{
    UNREFERENCED_PARAMETER(resPath); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(cutResPathIsPossible); UNREFERENCED_PARAMETER(rootOrCurReparsePointSet); UNREFERENCED_PARAMETER(rootOrCurReparsePoint); UNREFERENCED_PARAMETER(junctionOrSymlinkTgt); UNREFERENCED_PARAMETER(linkType); UNREFERENCED_PARAMETER(netPath);
}

BOOL WINAPI CSalamatrixCompatGeneral::GetResolvedPathMountPointAndGUID(const char* path, char* mountPoint, char* guidPath)
{
    UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(mountPoint); UNREFERENCED_PARAMETER(guidPath);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::PointToLocalDecimalSeparator(char* buffer, int bufferSize)
{
    UNREFERENCED_PARAMETER(buffer); UNREFERENCED_PARAMETER(bufferSize);
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::SetPluginIconOverlays(int iconOverlaysCount, HICON* iconOverlays)
{
    UNREFERENCED_PARAMETER(iconOverlaysCount); UNREFERENCED_PARAMETER(iconOverlays);
}

BOOL WINAPI CSalamatrixCompatGeneral::SalGetFileSize2(const char* fileName, CQuadWord& size, DWORD* err)
{
    UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(size); UNREFERENCED_PARAMETER(err);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::GetLinkTgtFileSize(HWND parent, const char* fileName, CQuadWord* size, BOOL* cancel, BOOL* ignoreAll)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(fileName); UNREFERENCED_PARAMETER(size); UNREFERENCED_PARAMETER(cancel); UNREFERENCED_PARAMETER(ignoreAll);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::DeleteDirLink(const char* name, DWORD* err)
{
    UNREFERENCED_PARAMETER(name); UNREFERENCED_PARAMETER(err);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::ClearReadOnlyAttr(const char* name, DWORD attr)
{
    UNREFERENCED_PARAMETER(name); UNREFERENCED_PARAMETER(attr);
    return FALSE;
}

BOOL WINAPI CSalamatrixCompatGeneral::IsCriticalShutdown()
{
    return FALSE;
}

void WINAPI CSalamatrixCompatGeneral::CloseAllOwnedEnabledDialogs(HWND parent, DWORD tid)
{
    UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(tid);
}

