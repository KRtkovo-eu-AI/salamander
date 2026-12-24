#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Generate Sally plugin wrappers for the Salamatrix overlay. | Sally SDK 109 uses a wide ABI while Salamatrix plugin sources keep the Samandarin char* interfaces. | | Grok 4.7 |

"""Generate Sally-facing wrappers that call the Samandarin-shaped plugin objects."""

from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "src" / "plugins" / "salamatrix-host" / "salamatrix_sally_wrappers.cpp"

HEADER = r'''// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Wrap Samandarin plugin interfaces for the Sally host. | Sally calls SDK 109 wide methods while Salamatrix keeps SDK 107 char* implementations. | | Grok 4.7 |

#include "salamatrix_sally_precomp.h"

#include <map>
#include <string>
#include <vector>

namespace
{
const int kPathChars = 32768;

std::wstring Utf8ToWide(const char* text)
{
    std::wstring out;
    if (text == NULL)
        return out;
    int chars = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
    if (chars <= 0)
        chars = MultiByteToWideChar(CP_ACP, 0, text, -1, NULL, 0);
    if (chars <= 0)
        return out;
    out.resize(static_cast<size_t>(chars));
    if (MultiByteToWideChar(CP_UTF8, 0, text, -1, &out[0], chars) <= 0)
        MultiByteToWideChar(CP_ACP, 0, text, -1, &out[0], chars);
    if (!out.empty() && out.back() == 0)
        out.pop_back();
    return out;
}

std::string WideToUtf8(const wchar_t* text)
{
    std::string out;
    if (text == NULL)
        return out;
    int bytes = WideCharToMultiByte(CP_UTF8, 0, text, -1, NULL, 0, NULL, NULL);
    if (bytes <= 0)
        return out;
    out.resize(static_cast<size_t>(bytes));
    WideCharToMultiByte(CP_UTF8, 0, text, -1, &out[0], bytes, NULL, NULL);
    if (!out.empty() && out.back() == 0)
        out.pop_back();
    return out;
}

BOOL AssignBuffer(CSalamanderStringBuffer* buffer, const wchar_t* text)
{
    if (buffer == NULL)
        return FALSE;
    const wchar_t* value = text != NULL ? text : L"";
    DWORD length = static_cast<DWORD>(wcslen(value));
    if (buffer->Reserve != NULL && !buffer->Reserve(buffer, length + 1))
        return FALSE;
    if (buffer->Data == NULL || buffer->Capacity <= length)
        return FALSE;
    memcpy(buffer->Data, value, (length + 1) * sizeof(wchar_t));
    buffer->Length = length;
    return TRUE;
}

BOOL AssignBufferUtf8(CSalamanderStringBuffer* buffer, const char* text)
{
    std::wstring wide = Utf8ToWide(text);
    return AssignBuffer(buffer, wide.c_str());
}

wchar_t* SallyDup(const wchar_t* text)
{
    if (text == NULL)
        return NULL;
    CSalamanderPluginEntryAbstract* entry =
        static_cast<CSalamanderPluginEntryAbstract*>(SalamatrixHostGetSallyEntry());
    if (entry == NULL)
        return NULL;
    CSalamanderGeneralAbstract* general = entry->GetSalamanderGeneral();
    if (general == NULL)
        return NULL;
    return general->DupStr(text);
}

void FillBridgeFromSally(const CFileData* file, SalamatrixBridgeFile* bridge)
{
    memset(bridge, 0, sizeof(*bridge));
    if (file == NULL)
        return;
    bridge->NameW = file->Name;
    bridge->NameUtf8 = NULL;
    bridge->DosNameUtf8 = NULL;
    bridge->NameLen = file->NameLen;
    bridge->Hidden = file->Hidden;
    bridge->IsLink = file->IsLink;
    bridge->IsOffline = file->IsOffline;
    bridge->IconOverlayIndex = file->IconOverlayIndex;
    bridge->Attr = file->Attr;
    bridge->LastWrite = file->LastWrite;
    bridge->Size = file->Size.Value;
    bridge->PluginData = file->PluginData;
}

void FillSallyFromBridge(CFileData& file, const SalamatrixBridgeFile& bridge)
{
    memset(&file, 0, sizeof(file));
    const wchar_t* name = bridge.NameW;
    std::wstring converted;
    if (name == NULL && bridge.NameUtf8 != NULL)
    {
        converted = Utf8ToWide(bridge.NameUtf8);
        name = converted.c_str();
    }
    file.Name = SallyDup(name != NULL ? name : L"");
    file.NameLen = file.Name != NULL ? static_cast<DWORD>(wcslen(file.Name)) : 0;
    file.Ext = file.Name;
    if (file.Name != NULL)
    {
        wchar_t* dot = wcsrchr(file.Name, L'.');
        file.Ext = dot != NULL ? dot : file.Name + file.NameLen;
    }
    if (bridge.DosNameUtf8 != NULL)
        file.DosName = SallyDup(Utf8ToWide(bridge.DosNameUtf8).c_str());
    file.Attr = bridge.Attr;
    file.LastWrite = bridge.LastWrite;
    file.Size.Value = bridge.Size;
    file.PluginData = bridge.PluginData;
    file.Hidden = bridge.Hidden;
    file.IsLink = bridge.IsLink;
    file.IsOffline = bridge.IsOffline;
    file.IconOverlayIndex = bridge.IconOverlayIndex;
}

class CSalamatrixSallyPluginData;
class CSalamatrixSallyFS;
class CSalamatrixSallyView;

std::map<void*, CSalamatrixSallyPluginData*> g_pluginData;
std::map<void*, CSalamatrixSallyFS*> g_fileSystems;
std::map<void*, void*> g_compatToSallyFS;

CSalamatrixSallyPluginData* WrapPluginData(void* compat);
CSalamatrixSallyFS* WrapFS(void* compat);
void* UnwrapFS(CPluginFSInterfaceAbstract* sallyFS);

} // namespace
'''

# The rest of the wrapper file is written as a static template because the
# method lists are ABI-sensitive and easier to keep explicit.

BODY = r'''
class CSalamatrixSallyDirectory : public CSalamanderDirectoryAbstract
{
public:
    explicit CSalamatrixSallyDirectory(CSalamanderDirectoryAbstract* host) : Host(host) {}

    virtual void WINAPI Clear(CPluginDataInterfaceAbstract* pluginData)
    {
        Host->Clear(pluginData);
    }
    virtual void WINAPI SetValidData(DWORD validData) { Host->SetValidData(validData); }
    virtual void WINAPI SetFlags(DWORD flags) { Host->SetFlags(flags); }
    virtual BOOL WINAPI AddFile(const wchar_t* path, CFileData& file, CPluginDataInterfaceAbstract* pluginData)
    {
        SalamatrixBridgeFile bridge;
        FillBridgeFromSally(&file, &bridge);
        std::string pathUtf8 = WideToUtf8(path);
        return SalamatrixCompatDirectoryAddFile(this, path != NULL ? pathUtf8.c_str() : NULL, &bridge, pluginData);
    }
    virtual BOOL WINAPI AddDir(const wchar_t* path, CFileData& dir, CPluginDataInterfaceAbstract* pluginData)
    {
        SalamatrixBridgeFile bridge;
        FillBridgeFromSally(&dir, &bridge);
        std::string pathUtf8 = WideToUtf8(path);
        return SalamatrixCompatDirectoryAddDir(this, path != NULL ? pathUtf8.c_str() : NULL, &bridge, pluginData);
    }
    virtual int WINAPI GetFilesCount() const { return Host->GetFilesCount(); }
    virtual int WINAPI GetDirsCount() const { return Host->GetDirsCount(); }
    virtual CFileData const* WINAPI GetFile(int index) const { return Host->GetFile(index); }
    virtual CFileData const* WINAPI GetDir(int index) const { return Host->GetDir(index); }
    virtual CSalamanderDirectoryAbstract const* WINAPI GetSalDir(int index) const { return Host->GetSalDir(index); }
    virtual void WINAPI SetApproximateCount(int files, int dirs) { Host->SetApproximateCount(files, dirs); }

    CSalamanderDirectoryAbstract* Host;
};

// Compat directory calls these after converting Samandarin CFileData.
extern "C" BOOL SalamatrixSallyDirectoryAddFileFromCompat(void* sallyDirectory, const char* path,
                                                          const SalamatrixBridgeFile* file, void* pluginData)
{
    CSalamatrixSallyDirectory* dir = static_cast<CSalamatrixSallyDirectory*>(sallyDirectory);
    if (dir == NULL || dir->Host == NULL || file == NULL)
        return FALSE;
    CFileData sallyFile;
    FillSallyFromBridge(sallyFile, *file);
    std::wstring pathWide = Utf8ToWide(path);
    CSalamatrixSallyPluginData* wrapped = WrapPluginData(pluginData);
    BOOL ok = dir->Host->AddFile(path != NULL ? pathWide.c_str() : NULL, sallyFile,
                                 wrapped);
    if (!ok)
    {
        CSalamanderPluginEntryAbstract* entry =
            static_cast<CSalamanderPluginEntryAbstract*>(SalamatrixHostGetSallyEntry());
        if (entry != NULL)
        {
            CSalamanderGeneralAbstract* general = entry->GetSalamanderGeneral();
            if (general != NULL)
            {
                if (sallyFile.Name != NULL)
                    general->Free(sallyFile.Name);
                if (sallyFile.DosName != NULL)
                    general->Free(sallyFile.DosName);
            }
        }
    }
    return ok;
}

extern "C" BOOL SalamatrixSallyDirectoryAddDirFromCompat(void* sallyDirectory, const char* path,
                                                         const SalamatrixBridgeFile* file, void* pluginData)
{
    CSalamatrixSallyDirectory* dir = static_cast<CSalamatrixSallyDirectory*>(sallyDirectory);
    if (dir == NULL || dir->Host == NULL || file == NULL)
        return FALSE;
    CFileData sallyFile;
    FillSallyFromBridge(sallyFile, *file);
    std::wstring pathWide = Utf8ToWide(path);
    CSalamatrixSallyPluginData* wrapped = WrapPluginData(pluginData);
    BOOL ok = dir->Host->AddDir(path != NULL ? pathWide.c_str() : NULL, sallyFile, wrapped);
    if (!ok)
    {
        CSalamanderPluginEntryAbstract* entry =
            static_cast<CSalamanderPluginEntryAbstract*>(SalamatrixHostGetSallyEntry());
        if (entry != NULL)
        {
            CSalamanderGeneralAbstract* general = entry->GetSalamanderGeneral();
            if (general != NULL)
            {
                if (sallyFile.Name != NULL)
                    general->Free(sallyFile.Name);
                if (sallyFile.DosName != NULL)
                    general->Free(sallyFile.DosName);
            }
        }
    }
    return ok;
}

class CSalamatrixSallyView : public CSalamanderViewAbstract
{
public:
    explicit CSalamatrixSallyView(CSalamanderViewAbstract* host) : Host(host) {}
    virtual DWORD WINAPI GetViewMode() { return Host->GetViewMode(); }
    virtual void WINAPI SetViewMode(DWORD viewMode, DWORD validData) { Host->SetViewMode(viewMode, validData); }
    virtual void WINAPI GetTransferVariables(const CFileData**& transferFileData, int*& transferIsDir,
                                             char*& transferBuffer, int*& transferLen, DWORD*& transferRowData,
                                             void**& transferPluginDataIface, DWORD*& transferActCustomData)
    {
        Host->GetTransferVariables(SallyFileData, SallyIsDir, SallyBuffer, SallyLen, SallyRowData,
                                   SallyPluginData, SallyCustomData);
        transferFileData = CompatFileData;
        transferIsDir = SallyIsDir;
        transferBuffer = CompatBuffer;
        transferLen = &CompatLen;
        transferRowData = SallyRowData;
        transferPluginDataIface = CompatPluginData;
        transferActCustomData = SallyCustomData;
        if (SallyFileData != NULL && *SallyFileData != NULL)
        {
            FillCompatFile(*SallyFileData);
            CompatFile = &CompatFileStorage;
            CompatFileData = &CompatFile;
        }
        CompatLen = 0;
        CompatBuffer[0] = 0;
    }
    virtual void WINAPI SetPluginSimpleIconCallback(void* callback)
    {
        IconCallback = callback;
        Host->SetPluginSimpleIconCallback(TrampolineIconIndex);
    }
    virtual int WINAPI GetColumnsCount() { return Host->GetColumnsCount(); }
    virtual const void* WINAPI GetColumn(int index)
    {
        const CColumn* sally = Host->GetColumn(index);
        if (sally == NULL)
            return NULL;
        ConvertColumnToCompat(*sally, CompatColumn);
        return &CompatColumn;
    }
    virtual BOOL WINAPI InsertColumn(int index, const void* column)
    {
        CColumn sally = {};
        ConvertColumnToSally(*static_cast<const CompatColumnData*>(column), sally);
        return Host->InsertColumn(index, &sally);
    }
    virtual BOOL WINAPI InsertStandardColumn(int index, DWORD id) { return Host->InsertStandardColumn(index, id); }
    virtual BOOL WINAPI SetColumnName(int index, const char* name, const char* description)
    {
        return Host->SetColumnName(index, Utf8ToWide(name).c_str(), Utf8ToWide(description).c_str());
    }
    virtual BOOL WINAPI DeleteColumn(int index) { return Host->DeleteColumn(index); }

    void SyncNameColumnFromCompat()
    {
        CColumn* sally = const_cast<CColumn*>(Host->GetColumn(0));
        if (sally == NULL)
            return;
        ConvertColumnToSally(CompatColumn, *sally);
        if (CompatColumn.GetText != NULL)
        {
            ColumnCallback = CompatColumn.GetText;
            sally->GetText = TrampolineColumnText;
        }
    }

    CSalamanderViewAbstract* Host;
    const CFileData** SallyFileData;
    int* SallyIsDir;
    wchar_t* SallyBuffer;
    int* SallyLen;
    DWORD* SallyRowData;
    CPluginDataInterfaceAbstract** SallyPluginData;
    DWORD* SallyCustomData;
    CFileData CompatFileStorage;
    const CFileData* CompatFile;
    const CFileData** CompatFileData;
    char CompatBuffer[1024];
    int CompatLen;
    void** CompatPluginData;
    CompatColumnData CompatColumn;
    void* ColumnCallback;
    void* IconCallback;

    void FillCompatFile(const CFileData* sally)
    {
        memset(&CompatFileStorage, 0, sizeof(CompatFileStorage));
        if (sally == NULL)
            return;
        static thread_local std::string nameUtf8;
        nameUtf8 = WideToUtf8(sally->Name);
        CompatFileStorage.Name = const_cast<char*>(nameUtf8.c_str());
        CompatFileStorage.NameLen = static_cast<unsigned>(nameUtf8.size() > 511 ? 511 : nameUtf8.size());
        CompatFileStorage.Ext = CompatFileStorage.Name;
        if (CompatFileStorage.Name != NULL)
        {
            char* dot = strrchr(CompatFileStorage.Name, '.');
            CompatFileStorage.Ext = dot != NULL ? dot : CompatFileStorage.Name + CompatFileStorage.NameLen;
        }
        CompatFileStorage.NameW = sally->Name;
        CompatFileStorage.Attr = sally->Attr;
        CompatFileStorage.LastWrite = sally->LastWrite;
        CompatFileStorage.Size.Value = sally->Size.Value;
        CompatFileStorage.PluginData = sally->PluginData;
        CompatFileStorage.Hidden = sally->Hidden;
        CompatFileStorage.IsLink = sally->IsLink;
        CompatFileStorage.IsOffline = sally->IsOffline;
        CompatFileStorage.IconOverlayIndex = sally->IconOverlayIndex;
    }

    static void WINAPI TrampolineColumnText()
    {
        CSalamatrixSallyView* self = ActiveView;
        if (self == NULL || self->ColumnCallback == NULL)
            return;
        typedef void(WINAPI * FCompatGetText)();
        reinterpret_cast<FCompatGetText>(self->ColumnCallback)();
        if (self->SallyBuffer != NULL)
        {
            std::wstring wide = Utf8ToWide(self->CompatBuffer);
            int count = static_cast<int>(wide.size());
            if (count > 1023)
                count = 1023;
            memcpy(self->SallyBuffer, wide.c_str(), count * sizeof(wchar_t));
            if (self->SallyLen != NULL)
                *self->SallyLen = count;
        }
    }

    static int WINAPI TrampolineIconIndex()
    {
        CSalamatrixSallyView* self = ActiveView;
        if (self == NULL || self->IconCallback == NULL)
            return 0;
        typedef int(WINAPI * FCompatIcon)();
        return reinterpret_cast<FCompatIcon>(self->IconCallback)();
    }

    static CSalamatrixSallyView* ActiveView;
};

CSalamatrixSallyView* CSalamatrixSallyView::ActiveView = NULL;

class CSalamatrixSallyPluginData : public CPluginDataInterfaceAbstract
{
public:
    explicit CSalamatrixSallyPluginData(void* compat) : Compat(compat) {}

    virtual BOOL WINAPI CallReleaseForFiles() { return SalamatrixCompatPluginDataCallReleaseForFiles(Compat); }
    virtual BOOL WINAPI CallReleaseForDirs() { return SalamatrixCompatPluginDataCallReleaseForDirs(Compat); }
    virtual void WINAPI ReleasePluginData(CFileData& file, BOOL isDir)
    {
        CFileData compat;
        FillCompatFromSally(file, compat);
        SalamatrixCompatPluginDataRelease(Compat, &compat, isDir);
        file.PluginData = compat.PluginData;
    }
    virtual void WINAPI GetFileDataForUpDir(const wchar_t* archivePath, CFileData& upDir)
    {
        CFileData compat;
        FillCompatFromSally(upDir, compat);
        std::string path = WideToUtf8(archivePath);
        SalamatrixCompatPluginDataGetFileDataForUpDir(Compat, archivePath != NULL ? path.c_str() : NULL, &compat);
        upDir.PluginData = compat.PluginData;
    }
    virtual BOOL WINAPI GetFileDataForNewDir(const wchar_t* dirName, CFileData& dir)
    {
        CFileData compat;
        FillCompatFromSally(dir, compat);
        std::string path = WideToUtf8(dirName);
        BOOL ok = SalamatrixCompatPluginDataGetFileDataForNewDir(Compat, dirName != NULL ? path.c_str() : NULL, &compat);
        dir.PluginData = compat.PluginData;
        return ok;
    }
    virtual HIMAGELIST WINAPI GetSimplePluginIcons(int iconSize)
    {
        return SalamatrixCompatPluginDataGetSimplePluginIcons(Compat, iconSize);
    }
    virtual BOOL WINAPI HasSimplePluginIcon(CFileData& file, BOOL isDir)
    {
        CFileData compat;
        FillCompatFromSally(file, compat);
        BOOL result = SalamatrixCompatPluginDataHasSimplePluginIcon(Compat, &compat, isDir);
        file.PluginData = compat.PluginData;
        return result;
    }
    virtual HICON WINAPI GetPluginIcon(const CFileData* file, int iconSize, BOOL& destroyIcon)
    {
        CFileData compat;
        if (file != NULL)
            FillCompatFromSally(*file, compat);
        return SalamatrixCompatPluginDataGetPluginIcon(Compat, file != NULL ? &compat : NULL, iconSize, &destroyIcon);
    }
    virtual int WINAPI CompareFilesFromFS(const CFileData* file1, const CFileData* file2)
    {
        CFileData a, b;
        if (file1) FillCompatFromSally(*file1, a);
        if (file2) FillCompatFromSally(*file2, b);
        return SalamatrixCompatPluginDataCompareFilesFromFS(Compat, file1 ? &a : NULL, file2 ? &b : NULL);
    }
    virtual void WINAPI SetupView(BOOL leftPanel, CSalamanderViewAbstract* view, const wchar_t* archivePath,
                                  const CFileData* upperDir)
    {
        CSalamatrixSallyView wrapped(view);
        CSalamatrixSallyView::ActiveView = &wrapped;
        CFileData compatUpper;
        if (upperDir != NULL)
            FillCompatFromSally(*upperDir, compatUpper);
        std::string path = WideToUtf8(archivePath);
        SalamatrixCompatPluginDataSetupView(Compat, leftPanel, &wrapped, archivePath != NULL ? path.c_str() : NULL,
                                            upperDir != NULL ? &compatUpper : NULL);
        wrapped.SyncNameColumnFromCompat();
        CSalamatrixSallyView::ActiveView = NULL;
    }
    virtual void WINAPI ColumnFixedWidthShouldChange(BOOL leftPanel, const CColumn* column, int newFixedWidth)
    {
        CompatColumnData compat;
        if (column != NULL)
            ConvertColumnToCompat(*column, compat);
        SalamatrixCompatPluginDataColumnFixedWidthShouldChange(Compat, leftPanel, column != NULL ? &compat : NULL, newFixedWidth);
    }
    virtual void WINAPI ColumnWidthWasChanged(BOOL leftPanel, const CColumn* column, int newWidth)
    {
        CompatColumnData compat;
        if (column != NULL)
            ConvertColumnToCompat(*column, compat);
        SalamatrixCompatPluginDataColumnWidthWasChanged(Compat, leftPanel, column != NULL ? &compat : NULL, newWidth);
    }
    virtual BOOL WINAPI GetInfoLineContent(int panel, const CFileData* file, BOOL isDir, int selectedFiles,
                                           int selectedDirs, BOOL displaySize, const CQuadWord& selectedSize,
                                           CSalamanderStringBuffer* buffer, CSalamanderTextRangeBuffer* hotTexts)
    {
        CFileData compat;
        if (file != NULL)
            FillCompatFromSally(*file, compat);
        char text[1000];
        DWORD hot[100];
        int hotCount = 100;
        text[0] = 0;
        unsigned __int64 size = selectedSize.Value;
        if (!SalamatrixCompatPluginDataGetInfoLineContent(Compat, panel, file != NULL ? &compat : NULL, isDir,
                                                          selectedFiles, selectedDirs, displaySize, size, text, hot, &hotCount))
            return FALSE;
        if (!AssignBufferUtf8(buffer, text))
            return FALSE;
        if (hotTexts != NULL && hotTexts->Reserve != NULL)
        {
            if (!hotTexts->Reserve(hotTexts, static_cast<DWORD>(hotCount)))
                return FALSE;
            for (int i = 0; i < hotCount; ++i)
            {
                hotTexts->Data[i].Offset = LOWORD(hot[i]);
                hotTexts->Data[i].Length = HIWORD(hot[i]);
            }
            hotTexts->Count = static_cast<DWORD>(hotCount);
        }
        return TRUE;
    }
    virtual BOOL WINAPI CanBeCopiedToClipboard() { return SalamatrixCompatPluginDataCanBeCopiedToClipboard(Compat); }
    virtual BOOL WINAPI GetByteSize(const CFileData* file, BOOL isDir, CQuadWord* size)
    {
        CFileData compat;
        if (file) FillCompatFromSally(*file, compat);
        unsigned __int64 value = 0;
        BOOL ok = SalamatrixCompatPluginDataGetByteSize(Compat, file ? &compat : NULL, isDir, &value);
        if (size) size->Value = value;
        return ok;
    }
    virtual BOOL WINAPI GetLastWriteDate(const CFileData* file, BOOL isDir, SYSTEMTIME* date)
    {
        CFileData compat;
        if (file) FillCompatFromSally(*file, compat);
        return SalamatrixCompatPluginDataGetLastWriteDate(Compat, file ? &compat : NULL, isDir, date);
    }
    virtual BOOL WINAPI GetLastWriteTime(const CFileData* file, BOOL isDir, SYSTEMTIME* time)
    {
        CFileData compat;
        if (file) FillCompatFromSally(*file, compat);
        return SalamatrixCompatPluginDataGetLastWriteTime(Compat, file ? &compat : NULL, isDir, time);
    }

    void* Compat;
};

namespace
{
CSalamatrixSallyPluginData* WrapPluginData(void* compat)
{
    if (compat == NULL)
        return NULL;
    std::map<void*, CSalamatrixSallyPluginData*>::iterator it = g_pluginData.find(compat);
    if (it != g_pluginData.end())
        return it->second;
    CSalamatrixSallyPluginData* wrapped = new CSalamatrixSallyPluginData(compat);
    g_pluginData[compat] = wrapped;
    return wrapped;
}
}

class CSalamatrixSallyFS : public CPluginFSInterfaceAbstract
{
public:
    explicit CSalamatrixSallyFS(void* compat) : Compat(compat) {}

    virtual BOOL WINAPI GetCurrentPath(CSalamanderStringBuffer* userPart)
    {
        char path[kPathChars];
        path[0] = 0;
        if (!SalamatrixCompatFSGetCurrentPath(Compat, path, kPathChars))
            return FALSE;
        return AssignBufferUtf8(userPart, path);
    }
    virtual BOOL WINAPI GetFullName(CFileData& file, int isDir, CSalamanderStringBuffer* fullName)
    {
        CFileData compat;
        FillCompatFromSally(file, compat);
        char buf[kPathChars];
        buf[0] = 0;
        if (!SalamatrixCompatFSGetFullName(Compat, &compat, isDir, buf, kPathChars))
            return FALSE;
        return AssignBufferUtf8(fullName, buf);
    }
    virtual BOOL WINAPI GetFullFSPath(HWND parent, const wchar_t* fsName, CSalamanderStringBuffer* path, BOOL& success)
    {
        std::string name = WideToUtf8(fsName);
        std::string current = path != NULL && path->Data != NULL ? WideToUtf8(path->Data) : std::string();
        std::vector<char> buf(kPathChars, 0);
        if (!current.empty())
            strncpy_s(&buf[0], buf.size(), current.c_str(), _TRUNCATE);
        BOOL ok = SalamatrixCompatFSGetFullFSPath(Compat, parent, name.c_str(), &buf[0], kPathChars, &success);
        if (ok)
            AssignBufferUtf8(path, &buf[0]);
        return ok;
    }
    virtual BOOL WINAPI GetRootPath(CSalamanderStringBuffer* userPart)
    {
        char path[kPathChars];
        path[0] = 0;
        if (!SalamatrixCompatFSGetRootPath(Compat, path, kPathChars))
            return FALSE;
        return AssignBufferUtf8(userPart, path);
    }
    virtual BOOL WINAPI IsCurrentPath(int currentFSNameIndex, int fsNameIndex, const wchar_t* userPart)
    {
        std::string path = WideToUtf8(userPart);
        return SalamatrixCompatFSIsCurrentPath(Compat, currentFSNameIndex, fsNameIndex, path.c_str());
    }
    virtual BOOL WINAPI IsOurPath(int currentFSNameIndex, int fsNameIndex, const wchar_t* userPart)
    {
        std::string path = WideToUtf8(userPart);
        return SalamatrixCompatFSIsOurPath(Compat, currentFSNameIndex, fsNameIndex, path.c_str());
    }
    virtual BOOL WINAPI ChangePath(int currentFSNameIndex, CSalamanderStringBuffer* fsName, int fsNameIndex,
                                   const wchar_t* userPart, CSalamanderStringBuffer* cutFileName, BOOL* pathWasCut,
                                   BOOL forceRefresh, int mode)
    {
        std::string name = fsName != NULL && fsName->Data != NULL ? WideToUtf8(fsName->Data) : std::string();
        std::vector<char> nameBuf(MAX_PATH, 0);
        if (!name.empty())
            strncpy_s(&nameBuf[0], nameBuf.size(), name.c_str(), _TRUNCATE);
        std::string user = WideToUtf8(userPart);
        char cut[MAX_PATH];
        cut[0] = 0;
        BOOL ok = SalamatrixCompatFSChangePath(Compat, currentFSNameIndex, &nameBuf[0], fsNameIndex, user.c_str(),
                                               cutFileName != NULL ? cut : NULL, pathWasCut, forceRefresh, mode);
        AssignBufferUtf8(fsName, &nameBuf[0]);
        if (cutFileName != NULL)
            AssignBufferUtf8(cutFileName, cut);
        return ok;
    }
    virtual BOOL WINAPI ListCurrentPath(CSalamanderDirectoryAbstract* dir, CPluginDataInterfaceAbstract*& pluginData,
                                        int& iconsType, BOOL forceRefresh)
    {
        CSalamatrixSallyDirectory wrapped(dir);
        void* compatData = NULL;
        BOOL ok = SalamatrixCompatFSListCurrentPath(Compat, &wrapped, &compatData, &iconsType, forceRefresh);
        pluginData = WrapPluginData(compatData);
        return ok;
    }
    virtual BOOL WINAPI TryCloseOrDetach(BOOL forceClose, BOOL canDetach, BOOL& detach, int reason)
    {
        return SalamatrixCompatFSTryCloseOrDetach(Compat, forceClose, canDetach, &detach, reason);
    }
    virtual void WINAPI Event(int event, DWORD param) { SalamatrixCompatFSEvent(Compat, event, param); }
    virtual void WINAPI ReleaseObject(HWND parent) { SalamatrixCompatFSReleaseObject(Compat, parent); }
    virtual DWORD WINAPI GetSupportedServices() { return SalamatrixCompatFSGetSupportedServices(Compat); }
    virtual BOOL WINAPI GetChangeDriveOrDisconnectItem(const wchar_t* fsName, wchar_t*& title, HICON& icon, BOOL& destroyIcon)
    {
        std::string name = WideToUtf8(fsName);
        char* compatTitle = NULL;
        if (!SalamatrixCompatFSGetChangeDriveOrDisconnectItem(Compat, name.c_str(), &compatTitle, &icon, &destroyIcon))
            return FALSE;
        title = SallyDup(Utf8ToWide(compatTitle).c_str());
        return title != NULL;
    }
    virtual HICON WINAPI GetFSIcon(BOOL& destroyIcon) { return SalamatrixCompatFSGetFSIcon(Compat, &destroyIcon); }
    virtual void WINAPI GetDropEffect(const wchar_t* srcFSPath, const wchar_t* tgtFSPath, DWORD allowedEffects,
                                      DWORD keyState, DWORD* dropEffect)
    {
        SalamatrixCompatFSGetDropEffect(Compat, WideToUtf8(srcFSPath).c_str(), WideToUtf8(tgtFSPath).c_str(),
                                        allowedEffects, keyState, dropEffect);
    }
    virtual void WINAPI GetFSFreeSpace(CQuadWord* retValue)
    {
        unsigned __int64 value = 0;
        SalamatrixCompatFSGetFSFreeSpace(Compat, &value);
        if (retValue) retValue->Value = value;
    }
    virtual BOOL WINAPI GetNextDirectoryLineHotPath(const wchar_t* text, int pathLen, int& offset)
    {
        std::string utf8 = WideToUtf8(text);
        return SalamatrixCompatFSGetNextDirectoryLineHotPath(Compat, utf8.c_str(), static_cast<int>(utf8.size()), &offset);
    }
    virtual BOOL WINAPI CompleteDirectoryLineHotPath(CSalamanderStringBuffer* path)
    {
        std::string utf8 = path != NULL && path->Data != NULL ? WideToUtf8(path->Data) : std::string();
        std::vector<char> buf(kPathChars, 0);
        if (!utf8.empty())
            strncpy_s(&buf[0], buf.size(), utf8.c_str(), _TRUNCATE);
        SalamatrixCompatFSCompleteDirectoryLineHotPath(Compat, &buf[0], kPathChars);
        return AssignBufferUtf8(path, &buf[0]);
    }
    virtual BOOL WINAPI GetPathForMainWindowTitle(const wchar_t* fsName, int mode, CSalamanderStringBuffer* buf)
    {
        char text[kPathChars];
        text[0] = 0;
        if (!SalamatrixCompatFSGetPathForMainWindowTitle(Compat, WideToUtf8(fsName).c_str(), mode, text, kPathChars))
            return FALSE;
        return AssignBufferUtf8(buf, text);
    }
    virtual void WINAPI ShowInfoDialog(const wchar_t* fsName, HWND parent)
    {
        SalamatrixCompatFSShowInfoDialog(Compat, WideToUtf8(fsName).c_str(), parent);
    }
    virtual BOOL WINAPI ExecuteCommandLine(HWND parent, CSalamanderStringBuffer* command, int& selFrom, int& selTo)
    {
        std::string utf8 = command != NULL && command->Data != NULL ? WideToUtf8(command->Data) : std::string();
        std::vector<char> buf(SALCMDLINE_MAXLEN + 1, 0);
        if (!utf8.empty())
            strncpy_s(&buf[0], buf.size(), utf8.c_str(), _TRUNCATE);
        BOOL ok = SalamatrixCompatFSExecuteCommandLine(Compat, parent, &buf[0], &selFrom, &selTo);
        AssignBufferUtf8(command, &buf[0]);
        return ok;
    }
    virtual BOOL WINAPI QuickRename(const wchar_t* fsName, int mode, HWND parent, CFileData& file, BOOL isDir,
                                    CSalamanderStringBuffer* newName, BOOL& cancel)
    {
        CFileData compat;
        FillCompatFromSally(file, compat);
        char name[MAX_PATH * 2];
        name[0] = 0;
        if (newName != NULL && newName->Data != NULL)
            strncpy_s(name, WideToUtf8(newName->Data).c_str(), _TRUNCATE);
        BOOL ok = SalamatrixCompatFSQuickRename(Compat, WideToUtf8(fsName).c_str(), mode, parent, &compat, isDir, name, &cancel);
        AssignBufferUtf8(newName, name);
        return ok;
    }
    virtual void WINAPI AcceptChangeOnPathNotification(const wchar_t* fsName, const wchar_t* path, BOOL includingSubdirs)
    {
        SalamatrixCompatFSAcceptChangeOnPathNotification(Compat, WideToUtf8(fsName).c_str(), WideToUtf8(path).c_str(), includingSubdirs);
    }
    virtual BOOL WINAPI CreateDir(const wchar_t* fsName, int mode, HWND parent, CSalamanderStringBuffer* newName, BOOL& cancel)
    {
        char name[MAX_PATH * 2];
        name[0] = 0;
        if (newName != NULL && newName->Data != NULL)
            strncpy_s(name, WideToUtf8(newName->Data).c_str(), _TRUNCATE);
        BOOL ok = SalamatrixCompatFSCreateDir(Compat, WideToUtf8(fsName).c_str(), mode, parent, name, &cancel);
        AssignBufferUtf8(newName, name);
        return ok;
    }
    virtual void WINAPI ViewFile(const wchar_t* fsName, HWND parent, CSalamanderForViewFileOnFSAbstract* salamander, CFileData& file)
    {
        CFileData compat;
        FillCompatFromSally(file, compat);
        SalamatrixCompatFSViewFile(Compat, WideToUtf8(fsName).c_str(), parent, salamander, &compat);
    }
    virtual BOOL WINAPI Delete(const wchar_t* fsName, int mode, HWND parent, int panel, int selectedFiles, int selectedDirs, BOOL& cancelOrError)
    {
        return SalamatrixCompatFSDelete(Compat, WideToUtf8(fsName).c_str(), mode, parent, panel, selectedFiles, selectedDirs, &cancelOrError);
    }
    virtual BOOL WINAPI CopyOrMoveFromFS(BOOL copy, int mode, const wchar_t* fsName, HWND parent, int panel,
                                         int selectedFiles, int selectedDirs, CSalamanderStringBuffer* targetPath,
                                         BOOL& operationMask, BOOL& cancelOrHandlePath, HWND dropTarget)
    {
        char path[kPathChars];
        path[0] = 0;
        if (targetPath != NULL && targetPath->Data != NULL)
            strncpy_s(path, WideToUtf8(targetPath->Data).c_str(), _TRUNCATE);
        BOOL ok = SalamatrixCompatFSCopyOrMoveFromFS(Compat, copy, mode, WideToUtf8(fsName).c_str(), parent, panel,
                                                     selectedFiles, selectedDirs, path, &operationMask, &cancelOrHandlePath, dropTarget);
        AssignBufferUtf8(targetPath, path);
        return ok;
    }
    virtual BOOL WINAPI CopyOrMoveFromDiskToFS(BOOL copy, int mode, const wchar_t* fsName, HWND parent,
                                               const wchar_t* sourcePath, SalEnumSelection2 next, void* nextParam,
                                               int sourceFiles, int sourceDirs, CSalamanderStringBuffer* targetPath,
                                               BOOL* invalidPathOrCancel)
    {
        char path[kPathChars];
        path[0] = 0;
        if (targetPath != NULL && targetPath->Data != NULL)
            strncpy_s(path, WideToUtf8(targetPath->Data).c_str(), _TRUNCATE);
        BOOL ok = SalamatrixCompatFSCopyOrMoveFromDiskToFS(Compat, copy, mode, WideToUtf8(fsName).c_str(), parent,
                                                           WideToUtf8(sourcePath).c_str(), next, nextParam, sourceFiles,
                                                           sourceDirs, path, invalidPathOrCancel);
        AssignBufferUtf8(targetPath, path);
        return ok;
    }
    virtual BOOL WINAPI ChangeAttributes(const wchar_t* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
    {
        return SalamatrixCompatFSChangeAttributes(Compat, WideToUtf8(fsName).c_str(), parent, panel, selectedFiles, selectedDirs);
    }
    virtual void WINAPI ShowProperties(const wchar_t* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
    {
        SalamatrixCompatFSShowProperties(Compat, WideToUtf8(fsName).c_str(), parent, panel, selectedFiles, selectedDirs);
    }
    virtual void WINAPI ContextMenu(const wchar_t* fsName, HWND parent, int menuX, int menuY, int type, int panel,
                                    int selectedFiles, int selectedDirs)
    {
        SalamatrixCompatFSContextMenu(Compat, WideToUtf8(fsName).c_str(), parent, menuX, menuY, type, panel, selectedFiles, selectedDirs);
    }
    virtual BOOL WINAPI HandleMenuMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult)
    {
        return SalamatrixCompatFSHandleMenuMsg(Compat, uMsg, wParam, lParam, plResult);
    }
    virtual BOOL WINAPI OpenFindDialog(const wchar_t* fsName, int panel)
    {
        return SalamatrixCompatFSOpenFindDialog(Compat, WideToUtf8(fsName).c_str(), panel);
    }
    virtual void WINAPI OpenActiveFolder(const wchar_t* fsName, HWND parent)
    {
        SalamatrixCompatFSOpenActiveFolder(Compat, WideToUtf8(fsName).c_str(), parent);
    }
    virtual void WINAPI GetAllowedDropEffects(int mode, const wchar_t* tgtFSPath, DWORD* allowedEffects)
    {
        SalamatrixCompatFSGetAllowedDropEffects(Compat, mode, WideToUtf8(tgtFSPath).c_str(), allowedEffects);
    }
    virtual BOOL WINAPI GetNoItemsInPanelText(CSalamanderStringBuffer* textBuf)
    {
        char text[1024];
        text[0] = 0;
        if (!SalamatrixCompatFSGetNoItemsInPanelText(Compat, text, 1024))
            return FALSE;
        return AssignBufferUtf8(textBuf, text);
    }
    virtual void WINAPI ShowSecurityInfo(HWND parent) { SalamatrixCompatFSShowSecurityInfo(Compat, parent); }

    void* Compat;
};

namespace
{
CSalamatrixSallyFS* WrapFS(void* compat)
{
    if (compat == NULL)
        return NULL;
    std::map<void*, CSalamatrixSallyFS*>::iterator it = g_fileSystems.find(compat);
    if (it != g_fileSystems.end())
        return it->second;
    CSalamatrixSallyFS* wrapped = new CSalamatrixSallyFS(compat);
    g_fileSystems[compat] = wrapped;
    g_compatToSallyFS[compat] = wrapped;
    return wrapped;
}

void* UnwrapFS(CPluginFSInterfaceAbstract* sallyFS)
{
    CSalamatrixSallyFS* wrapped = static_cast<CSalamatrixSallyFS*>(sallyFS);
    return wrapped != NULL ? wrapped->Compat : NULL;
}
}

class CSalamatrixSallyFSInterface : public CPluginInterfaceForFSAbstract
{
public:
    explicit CSalamatrixSallyFSInterface(void* compat) : Compat(compat) {}
    virtual CPluginFSInterfaceAbstract* WINAPI OpenFS(const wchar_t* fsName, int fsNameIndex)
    {
        return WrapFS(SalamatrixCompatFSInterfaceOpenFS(Compat, WideToUtf8(fsName).c_str(), fsNameIndex));
    }
    virtual void WINAPI CloseFS(CPluginFSInterfaceAbstract* fs)
    {
        SalamatrixCompatFSInterfaceCloseFS(Compat, UnwrapFS(fs));
        CSalamatrixSallyFS* wrapped = static_cast<CSalamatrixSallyFS*>(fs);
        if (wrapped != NULL)
        {
            g_fileSystems.erase(wrapped->Compat);
            g_compatToSallyFS.erase(wrapped->Compat);
            delete wrapped;
        }
    }
    virtual void WINAPI ExecuteChangeDriveMenuItem(int panel)
    {
        SalamatrixCompatFSInterfaceExecuteChangeDriveMenuItem(Compat, panel);
    }
    virtual BOOL WINAPI ChangeDriveMenuItemContextMenu(HWND parent, int panel, int x, int y,
                                                       CPluginFSInterfaceAbstract* pluginFS, const wchar_t* pluginFSName,
                                                       int pluginFSNameIndex, BOOL isDetachedFS, BOOL& refreshMenu,
                                                       BOOL& closeMenu, int& postCmd, void*& postCmdParam)
    {
        return SalamatrixCompatFSInterfaceChangeDriveMenuItemContextMenu(
            Compat, parent, panel, x, y, UnwrapFS(pluginFS), WideToUtf8(pluginFSName).c_str(), pluginFSNameIndex,
            isDetachedFS, &refreshMenu, &closeMenu, &postCmd, &postCmdParam);
    }
    virtual void WINAPI ExecuteChangeDrivePostCommand(int panel, int postCmd, void* postCmdParam)
    {
        SalamatrixCompatFSInterfaceExecuteChangeDrivePostCommand(Compat, panel, postCmd, postCmdParam);
    }
    virtual void WINAPI ExecuteOnFS(int panel, CPluginFSInterfaceAbstract* pluginFS, const wchar_t* pluginFSName,
                                    int pluginFSNameIndex, CFileData& file, int isDir)
    {
        CFileData compat;
        FillCompatFromSally(file, compat);
        SalamatrixCompatFSInterfaceExecuteOnFS(Compat, panel, UnwrapFS(pluginFS), WideToUtf8(pluginFSName).c_str(),
                                              pluginFSNameIndex, &compat, isDir);
    }
    virtual BOOL WINAPI DisconnectFS(HWND parent, BOOL isInPanel, int panel, CPluginFSInterfaceAbstract* pluginFS,
                                     const wchar_t* pluginFSName, int pluginFSNameIndex)
    {
        return SalamatrixCompatFSInterfaceDisconnectFS(Compat, parent, isInPanel, panel, UnwrapFS(pluginFS),
                                                       WideToUtf8(pluginFSName).c_str(), pluginFSNameIndex);
    }
    virtual BOOL WINAPI ConvertPathToInternal(const wchar_t* fsName, int fsNameIndex, CSalamanderStringBuffer* fsUserPart)
    {
        char path[kPathChars];
        path[0] = 0;
        if (fsUserPart != NULL && fsUserPart->Data != NULL)
            strncpy_s(path, WideToUtf8(fsUserPart->Data).c_str(), _TRUNCATE);
        SalamatrixCompatFSInterfaceConvertPathToInternal(Compat, WideToUtf8(fsName).c_str(), fsNameIndex, path, kPathChars);
        return AssignBufferUtf8(fsUserPart, path);
    }
    virtual BOOL WINAPI ConvertPathToExternal(const wchar_t* fsName, int fsNameIndex, CSalamanderStringBuffer* fsUserPart)
    {
        char path[kPathChars];
        path[0] = 0;
        if (fsUserPart != NULL && fsUserPart->Data != NULL)
            strncpy_s(path, WideToUtf8(fsUserPart->Data).c_str(), _TRUNCATE);
        SalamatrixCompatFSInterfaceConvertPathToExternal(Compat, WideToUtf8(fsName).c_str(), fsNameIndex, path, kPathChars);
        return AssignBufferUtf8(fsUserPart, path);
    }
    virtual void WINAPI EnsureShareExistsOnServer(int panel, const wchar_t* server, const wchar_t* share)
    {
        SalamatrixCompatFSInterfaceEnsureShareExistsOnServer(Compat, panel, WideToUtf8(server).c_str(), WideToUtf8(share).c_str());
    }
    void* Compat;
};

class CSalamatrixSallyViewer : public CPluginInterfaceForViewerAbstract
{
public:
    explicit CSalamatrixSallyViewer(void* compat) : Compat(compat) {}
    virtual BOOL WINAPI ViewFile(const wchar_t* name, int left, int top, int width, int height, UINT showCmd,
                                 BOOL alwaysOnTop, BOOL returnLock, HANDLE* lock, BOOL* lockOwner,
                                 CSalamanderPluginViewerData* viewerData, int enumFilesSourceUID, int enumFilesCurrentIndex)
    {
        return SalamatrixCompatViewerViewFile(Compat, WideToUtf8(name).c_str(), left, top, width, height, showCmd,
                                              alwaysOnTop, returnLock, lock, lockOwner, viewerData,
                                              enumFilesSourceUID, enumFilesCurrentIndex);
    }
    virtual BOOL WINAPI CanViewFile(const wchar_t* name)
    {
        return SalamatrixCompatViewerCanViewFile(Compat, WideToUtf8(name).c_str());
    }
    void* Compat;
};

class CSalamatrixSallyMenu : public CPluginInterfaceForMenuExtAbstract
{
public:
    explicit CSalamatrixSallyMenu(void* compat) : Compat(compat) {}
    virtual DWORD WINAPI GetMenuItemState(int id, DWORD eventMask)
    {
        return SalamatrixCompatMenuGetMenuItemState(Compat, id, eventMask);
    }
    virtual BOOL WINAPI ExecuteMenuItem(CSalamanderForOperationsAbstract* salamander, HWND parent, int id, DWORD eventMask)
    {
        return SalamatrixCompatMenuExecuteMenuItem(Compat, salamander, parent, id, eventMask);
    }
    virtual BOOL WINAPI HelpForMenuItem(HWND parent, int id)
    {
        return SalamatrixCompatMenuHelpForMenuItem(Compat, parent, id);
    }
    virtual void WINAPI BuildMenu(HWND parent, CSalamanderBuildMenuAbstract* salamander)
    {
        SalamatrixSallySetCurrentBuildMenu(salamander);
        SalamatrixCompatMenuBuildMenu(Compat, parent);
        SalamatrixSallySetCurrentBuildMenu(NULL);
    }
    void* Compat;
};

class CSalamatrixSallyPlugin : public CPluginInterfaceAbstract
{
public:
    explicit CSalamatrixSallyPlugin(void* compat) : Compat(compat), FS(NULL), Viewer(NULL), Menu(NULL) {}
    ~CSalamatrixSallyPlugin()
    {
        delete FS;
        delete Viewer;
        delete Menu;
    }
    virtual void WINAPI About(HWND parent) { SalamatrixCompatPluginAbout(Compat, parent); }
    virtual BOOL WINAPI Release(HWND parent, BOOL force) { return SalamatrixCompatPluginRelease(Compat, parent, force); }
    virtual void WINAPI LoadConfiguration(HWND parent, HKEY regKey, CSalamanderRegistryAbstract* registry)
    {
        SalamatrixSallySetCurrentRegistry(registry);
        SalamatrixCompatPluginLoadConfiguration(Compat, parent, regKey);
        SalamatrixSallySetCurrentRegistry(NULL);
    }
    virtual void WINAPI SaveConfiguration(HWND parent, HKEY regKey, CSalamanderRegistryAbstract* registry)
    {
        SalamatrixSallySetCurrentRegistry(registry);
        SalamatrixCompatPluginSaveConfiguration(Compat, parent, regKey);
        SalamatrixSallySetCurrentRegistry(NULL);
    }
    virtual void WINAPI Configuration(HWND parent) { SalamatrixCompatPluginConfiguration(Compat, parent); }
    virtual void WINAPI Connect(HWND parent, CSalamanderConnectAbstract* salamander)
    {
        SalamatrixSallySetCurrentConnect(salamander);
        SalamatrixCompatPluginConnect(Compat, parent);
        SalamatrixSallySetCurrentConnect(NULL);
    }
    virtual void WINAPI ReleasePluginDataInterface(CPluginDataInterfaceAbstract* pluginData)
    {
        CSalamatrixSallyPluginData* wrapped = static_cast<CSalamatrixSallyPluginData*>(pluginData);
        void* compat = wrapped != NULL ? wrapped->Compat : NULL;
        SalamatrixCompatPluginReleasePluginDataInterface(Compat, compat);
        if (wrapped != NULL)
        {
            g_pluginData.erase(compat);
            delete wrapped;
        }
    }
    virtual CPluginInterfaceForArchiverAbstract* WINAPI GetInterfaceForArchiver() { return NULL; }
    virtual CPluginInterfaceForViewerAbstract* WINAPI GetInterfaceForViewer()
    {
        void* compat = SalamatrixCompatPluginGetInterfaceForViewer(Compat);
        if (compat == NULL)
            return NULL;
        if (Viewer == NULL)
            Viewer = new CSalamatrixSallyViewer(compat);
        return Viewer;
    }
    virtual CPluginInterfaceForMenuExtAbstract* WINAPI GetInterfaceForMenuExt()
    {
        void* compat = SalamatrixCompatPluginGetInterfaceForMenuExt(Compat);
        if (compat == NULL)
            return NULL;
        if (Menu == NULL)
            Menu = new CSalamatrixSallyMenu(compat);
        return Menu;
    }
    virtual CPluginInterfaceForFSAbstract* WINAPI GetInterfaceForFS()
    {
        void* compat = SalamatrixCompatPluginGetInterfaceForFS(Compat);
        if (compat == NULL)
            return NULL;
        if (FS == NULL)
            FS = new CSalamatrixSallyFSInterface(compat);
        return FS;
    }
    virtual CPluginInterfaceForThumbLoaderAbstract* WINAPI GetInterfaceForThumbLoader() { return NULL; }
    virtual void WINAPI Event(int event, DWORD param) { SalamatrixCompatPluginEvent(Compat, event, param); }
    virtual void WINAPI ClearHistory(HWND parent) { SalamatrixCompatPluginClearHistory(Compat, parent); }
    virtual void WINAPI AcceptChangeOnPathNotification(const wchar_t* path, BOOL includingSubdirs)
    {
        SalamatrixCompatPluginAcceptChangeOnPathNotification(Compat, WideToUtf8(path).c_str(), includingSubdirs);
    }
    virtual void WINAPI PasswordManagerEvent(HWND parent, int event)
    {
        SalamatrixCompatPluginPasswordManagerEvent(Compat, parent, event);
    }

    void* Compat;
    CSalamatrixSallyFSInterface* FS;
    CSalamatrixSallyViewer* Viewer;
    CSalamatrixSallyMenu* Menu;
};

extern "C" void* SalamatrixSallyWrapPlugin(void* compatPlugin)
{
    if (compatPlugin == NULL)
        return NULL;
    return new CSalamatrixSallyPlugin(compatPlugin);
}

extern "C" void* SalamatrixSallyLookupFS(void* compatFS)
{
    std::map<void*, void*>::iterator it = g_compatToSallyFS.find(compatFS);
    return it != g_compatToSallyFS.end() ? it->second : NULL;
}
'''

def main() -> None:
    OUT.write_text(HEADER + BODY, encoding="utf-8", newline="\n")
    print(f"wrote {OUT}")


if __name__ == "__main__":
    main()
