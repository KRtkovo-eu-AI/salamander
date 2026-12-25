// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Update only existing Sally FS rows through public panel APIs. | Heap walking and guessed host layouts froze the main window and left the listing incomplete. | | Grok 4.7 |
// | 2026-12-24 | Apply Salamatrix FS listing changes in place on Sally. | Sally 1.0.54 rebuilds the whole plugin-FS panel on every refresh, so a live extension listing kept clearing while the user tried to scroll. | | Grok 4.7 |

#include "salamatrix_sally_precomp.h"

#include <map>
#include <string>
#include <vector>

namespace
{
struct ListedState
{
    void* Directory;
    CPluginDataInterfaceAbstract* PluginData;
};

std::map<void*, ListedState> g_listed;

CSalamanderGeneralAbstract* General()
{
    return static_cast<CSalamanderGeneralAbstract*>(SalamatrixSallyGetGeneral());
}

BOOL IsUpDir(const CFileData* file)
{
    return file != NULL && file->Name != NULL && wcscmp(file->Name, L"..") == 0;
}

void SetName(CFileData* file, wchar_t* name)
{
    if (file == NULL)
        return;
    file->Name = name;
    file->NameLen = name != NULL ? static_cast<DWORD>(wcslen(name)) : 0;
    file->Ext = name;
    if (name != NULL)
    {
        wchar_t* dot = wcsrchr(name, L'.');
        file->Ext = dot != NULL ? dot : name + file->NameLen;
    }
}

CFileData* FindDirectoryItem(CSalamanderDirectoryAbstract* directory, DWORD_PTR pluginData, BOOL isDir)
{
    if (directory == NULL || pluginData == 0)
        return NULL;
    const int count = isDir ? directory->GetDirsCount() : directory->GetFilesCount();
    for (int index = 0; index < count; ++index)
    {
        const CFileData* item = isDir ? directory->GetDir(index) : directory->GetFile(index);
        if (item != NULL && item->PluginData == pluginData)
            return const_cast<CFileData*>(item);
    }
    return NULL;
}

BOOL ReplaceSharedName(CFileData* directoryItem, CFileData* panelItem, const char* utf8)
{
    CSalamanderGeneralAbstract* general = General();
    if (directoryItem == NULL || general == NULL)
        return FALSE;
    wchar_t wide[SALAMATRIX_HOST_PATH_CHARS];
    if (SalamatrixUtf8ToWide(utf8 != NULL ? utf8 : "", wide, SALAMATRIX_HOST_PATH_CHARS) < 0)
        return FALSE;
    if (directoryItem->Name != NULL && wcscmp(directoryItem->Name, wide) == 0)
        return TRUE;
    wchar_t* name = general->DupStr(wide);
    if (name == NULL)
        return FALSE;
    wchar_t* old = directoryItem->Name;
    SetName(directoryItem, name);
    if (panelItem != NULL)
        SetName(panelItem, name);
    if (old != NULL)
        general->Free(old);
    directoryItem->Dirty = 1;
    if (panelItem != NULL)
        panelItem->Dirty = 1;
    return TRUE;
}
}

extern "C" void SalamatrixSallyRememberListedDirectory(
    void* compatFS, void* sallyDirectory, void* sallyPluginData)
{
    if (compatFS == NULL)
        return;
    ListedState state;
    state.Directory = sallyDirectory;
    state.PluginData = static_cast<CPluginDataInterfaceAbstract*>(sallyPluginData);
    g_listed[compatFS] = state;
}

extern "C" void SalamatrixSallyForgetListedDirectory(void* compatFS)
{
    if (compatFS != NULL)
        g_listed.erase(compatFS);
}

extern "C" BOOL SalamatrixSallyGetPanelWithPluginFS(void* sallyFS, int* panel)
{
    CSalamanderGeneralAbstract* general = General();
    if (general == NULL || sallyFS == NULL || panel == NULL)
        return FALSE;
    return general->GetPanelWithPluginFS(
        static_cast<CPluginFSInterfaceAbstract*>(sallyFS), *panel);
}

extern "C" BOOL SalamatrixSallyApplyIncrementalListing(
    void* compatFS,
    const SalamatrixSallyIncrementalItem* items,
    int count,
    BOOL listingComplete)
{
    CSalamanderGeneralAbstract* general = General();
    void* sallyFS = SalamatrixSallyLookupFS(compatFS);
    if (general == NULL || compatFS == NULL || sallyFS == NULL || count < 0)
        return FALSE;
    std::map<void*, ListedState>::iterator listed = g_listed.find(compatFS);
    if (listed == g_listed.end() || listed->second.Directory == NULL)
        return FALSE;
    int panel = 0;
    if (!general->GetPanelWithPluginFS(static_cast<CPluginFSInterfaceAbstract*>(sallyFS), panel))
        return FALSE;

    CSalamanderDirectoryAbstract* directory =
        static_cast<CSalamanderDirectoryAbstract*>(listed->second.Directory);
    std::map<DWORD_PTR, CFileData*> panelByData;
    std::map<DWORD_PTR, BOOL> panelIsDir;
    int index = 0;
    for (;;)
    {
        BOOL isDir = FALSE;
        const CFileData* item = general->GetPanelItem(panel, &index, &isDir);
        if (item == NULL)
            break;
        if (IsUpDir(item) || item->PluginData == 0)
            continue;
        panelByData[item->PluginData] = const_cast<CFileData*>(item);
        panelIsDir[item->PluginData] = isDir;
    }

    std::map<DWORD_PTR, char> desiredData;
    for (int itemIndex = 0; itemIndex < count; ++itemIndex)
    {
        if (items == NULL || items[itemIndex].PluginData == 0)
            return FALSE;
        desiredData[items[itemIndex].PluginData] = 1;
        if (panelByData.find(items[itemIndex].PluginData) == panelByData.end())
            return FALSE;
    }
    if (listingComplete)
    {
        for (std::map<DWORD_PTR, CFileData*>::iterator it = panelByData.begin();
             it != panelByData.end(); ++it)
            if (desiredData.find(it->first) == desiredData.end())
                return FALSE;
    }
    else if (panelByData.size() != desiredData.size())
        return FALSE;

    for (int itemIndex = 0; itemIndex < count; ++itemIndex)
    {
        CFileData* panelItem = panelByData[items[itemIndex].PluginData];
        const BOOL isDir = panelIsDir[items[itemIndex].PluginData];
        CFileData* directoryItem =
            FindDirectoryItem(directory, items[itemIndex].PluginData, isDir);
        if (panelItem == NULL || directoryItem == NULL)
            return FALSE;
        if (!ReplaceSharedName(directoryItem, panelItem, items[itemIndex].Name))
            return FALSE;
        directoryItem->Attr = items[itemIndex].Attr;
        panelItem->Attr = items[itemIndex].Attr;
        panelItem->Dirty = 1;
    }

    general->RepaintChangedItems(panel);
    UNREFERENCED_PARAMETER(listingComplete);
    return TRUE;
}
