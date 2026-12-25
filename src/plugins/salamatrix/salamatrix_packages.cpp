// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Keep Sally FS refreshes on the public panel APIs and fall back when rows are added or removed. | Heap walking froze the main window and left the listing incomplete. | | Grok 4.7 |
// | 2026-12-24 | Update a live Sally FS listing in place instead of reloading the whole panel. | Sally rebuilds every plugin-FS refresh, and a self-posted listing then restarted itself in a loop. | | Grok 4.7 |
// | 2026-12-24 | Keep a live Salamatrix FS panel intact across runtime unload and refresh it when a runtime becomes usable. | Sally has no shutdown-progress service, so unloading a runtime rebuilt the catalog under an open panel and a late registration left the root listing empty. | | Grok 4.7 |
// | 2026-12-09 | Sort managed extensions by display name. | Alphabetical order in Plugin Manager has to include extensions and survive discovery. | https://github.com/KRtkovo-eu-AI/salamander/issues/979 | Grok 4.7 |
// | 2026-12-08 | Read script storage with the expanded service limits. | Key lists and string values must round-trip up to the limits the service stores. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-08 | Pass Shift+Delete into the panel file operation. | Same Files delete uses the file progress dialog and the recycle setting. | | Grok 4.7 |
// | 2026-12-07 | Preserve algorithms for reusable checksum sessions. | Session results must serialize every hash that was requested when the session was created. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-07 | Pass file paths to reusable checksum sessions. | Session hash calls must open the requested file instead of returning fast errors for an empty path. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-07 | Enforce checkbox selection limits in native modal dialogs. | Worker callbacks cannot safely issue nested UI RPCs while ShowModal is pending. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-07 | Queue manifest configuration handlers outside the UI thread. | Modal Salamatrix dialogs need the host thread to remain available for dispatch. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-05 | Refresh queued file-system actions after completion. | Final scan storage writes must finish before the panel's list handler runs. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-05 | Show file-system cancellation only while queued work is active. | Keep Stop search out of the panel menu when its scan is not running. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Reuse one checksum hasher across Same Files candidates. | Repeated provider setup, buffer allocation, and PowerShell dispatch dominated scans with many same-size files. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Remove duplicate checksum dispatch and validate fallback file paths. | Keep the hash API single-entry and make its native provider handle relative and changing files consistently. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Render PNG row icons and configure progress status per session. | SMX icons display on file-system rows and scans can hide transfer-only text. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Dispatch the file-operation progress dialog. | An extension scan can use the copy dialog without the unpack progress window. | | Grok 4.7 |
// | 2026-12-03 | Keep the file progress dialog alive during an extension action. | A search can report progress on the UI thread and read protected files through the host. | | Grok 4.7 |
// | 2026-12-03 | Offer file-system actions on empty panel space. | A right-click past the rows had no menu, so Open KillerScan was unreachable. | | Grok 4.7 |
// | 2026-12-03 | Accept delete and disk import when a manifest asks for them. | Windows Fonts can install a dropped font and uninstall with its own Yes/No dialog. | | Grok 4.7 |
// | 2026-12-03 | Update listed file-system rows in place. | A refresh replaces changed rows and adds or removes only the difference. | | Grok 4.7 |
// | 2026-12-03 | Publish file-system rows while the listing handler is still running. | A large folder stayed blank until the worker returned every item at once. | | Grok 4.7 |
// | 2026-12-02 | Convert path lists inside the package manager. | The wide conversion helper is private, so the host dispatch calls it directly. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-12-02 | Dispatch explicit path operations and native icon lookup. | Extensions can copy, move, delete, rename, create directories, and request PNG icons by path. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-11-27 | Preserve extension dropdowns in Change Drive. | Keep package commands grouped like Extension Bar while retaining every unique action. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-27 | Add a real icon-bearing Change Drive submenu. | The existing context menu is separate; the cascade must union plugin-menu and Extension Bar actions. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-27 | Use supported flags when tracking extension menus. | Salamander's popup defaults are already left/top aligned; the old no-op constants are not defined by the GUI API. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-26 | Salamatrix Change Drive item offers all extension commands. | Right-clicking the Salamatrix Framework drive shows a submenu with the union of its pluginbar button items and the extension bar items, deduplicated by command id. |  | nvidia/nemotron-3.5-super-vl:free |
// | 2026-11-07 | Forward Find phrase and flags through Salamatrix viewer invocations. | Webview viewers must prefill Find when opened from the Find window. | https://github.com/KRtkovo-eu-AI/salamander/issues/758 | openai/gpt-5.6-luna-pro |
// | 2026-11-07 | Use the active Salamatrix window as the owner for host UI. | Extension confirmation dialogs must stay in front of the extension window instead of activating the main window. | https://github.com/KRtkovo-eu-AI/salamander/issues/757 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-05 | Rasterize Salamatrix FS SVG icons at 16/32/48. | Thumbnail/Tiles views requested SALICONSIZE_48 but icons were forced to 16px. | | Composer |
// | 2026-11-06 | Apply ViewFile placement and default JSON Viewer title on the host. | Title/size must work even when the worker drops ui.viewer options. |  | Composer |
// | 2026-11-06 | Pass viewer title, placement, package icon, and GUI bridge. | JSON Viewer (nodeJS) needs correct chrome, size, and Find menus. |  | Composer |
// | 2026-11-04 | Pick up extension installs that finish after startup. | The install helper copies files only after Samandarin exits, so a restart that overlaps that copy never saw the new package. | | Grok 4.7 |
// | 2026-11-04 | Register updater installs and report a missing runtime. | New extension packages were not added on the next start, and activation failed without telling the user which runtime was missing. | | Grok 4.7 |

#include "precomp.h"
#include "salamatrix_packages.h"
#include "salamatrix_api_docs.h"
#include "salamatrix_settings.h"
#include "../shared/salamatrix_thread_join.h"
#include "../shared/webviewviewer/native_viewer.h"
#include "../checksum/checksum_service.h"
#include "../../darkmode.h"
#ifdef SALAMATRIX_HOST_SALLY
#include "../salamatrix-host/salamatrix_host_bridge.h"
#endif

#include <algorithm>
#include <bcrypt.h>
#include <map>
#include <memory>
#include <sstream>

#pragma comment(lib, "bcrypt.lib")

#ifndef DROPEFFECT_COPY
#define DROPEFFECT_COPY 1
#define DROPEFFECT_MOVE 2
#endif

namespace Salamatrix
{
namespace Packages
{

namespace
{
const int CommandOpenAutomationApiReference = 0x61ffffff;

HWND InteractiveParentWindow(CSalamanderGeneralAbstract* general)
{
    const HWND fallback = general != NULL ? general->GetMsgBoxParent() : NULL;
    const HWND foreground = GetForegroundWindow();
    if (foreground == NULL || !IsWindow(foreground))
        return fallback;
    DWORD processId = 0;
    GetWindowThreadProcessId(foreground, &processId);
    return processId == GetCurrentProcessId() ? foreground : fallback;
}

struct MainThreadDispatch
{
    void* Context;
    Runtime::Protocol::MessageType Type;
    ULONGLONG RequestId;
    const char* PayloadJson;
    char* ResultJson;
    DWORD ResultCapacity;
    DWORD* ResultLength;
};

static __declspec(thread) MainThreadDispatch* CurrentMainThreadDispatch = NULL;
static __declspec(thread) int PanelFileOperationWaitDepth = 0;

struct PanelFileOperationWaitScope
{
    PanelFileOperationWaitScope() { ++PanelFileOperationWaitDepth; }
    ~PanelFileOperationWaitScope() { --PanelFileOperationWaitDepth; }
};

static std::string JsonEscape(const char* value)
{
    std::string result;
    const unsigned char* current =
        reinterpret_cast<const unsigned char*>(value != NULL ? value : "");
    while (*current != 0)
    {
        switch (*current)
        {
        case '"':
            result += "\\\"";
            break;
        case '\\':
            result += "\\\\";
            break;
        case '\b':
            result += "\\b";
            break;
        case '\f':
            result += "\\f";
            break;
        case '\n':
            result += "\\n";
            break;
        case '\r':
            result += "\\r";
            break;
        case '\t':
            result += "\\t";
            break;
        default:
            if (*current < 0x20)
            {
                char escaped[7];
                _snprintf_s(
                    escaped, _countof(escaped), _TRUNCATE,
                    "\\u%04x", static_cast<unsigned int>(*current));
                result += escaped;
            }
            else
            {
                result.push_back(static_cast<char>(*current));
            }
            break;
        }
        ++current;
    }
    return result;
}

static std::string SideItemJson(const Sides::ItemInfo& item)
{
    ULARGE_INTEGER lastWrite;
    lastWrite.LowPart = item.LastWriteUtc.dwLowDateTime;
    lastWrite.HighPart = item.LastWriteUtc.dwHighDateTime;
    return std::string("{\"name\":\"") + JsonEscape(item.Name) +
           "\",\"path\":\"" + JsonEscape(item.Path) +
           "\",\"extension\":\"" + JsonEscape(item.Extension) +
           "\",\"size\":\"" +
           std::to_string(static_cast<unsigned long long>(item.Size.Value)) +
           "\",\"sizeValid\":" + (item.SizeValid ? "true" : "false") +
           ",\"attributes\":" + std::to_string(item.Attributes) +
           ",\"lastWriteUtc\":\"" +
           std::to_string(
               static_cast<unsigned long long>(lastWrite.QuadPart)) +
           "\",\"isDirectory\":" +
           (item.IsDirectory ? "true" : "false") +
           ",\"hidden\":" + (item.Hidden ? "true" : "false") +
           ",\"link\":" + (item.IsLink ? "true" : "false") +
           ",\"offline\":" + (item.IsOffline ? "true" : "false") + "}";
}

// JSON is not constrained by the fixed native ItemInfo ABI. Convert directly
// from the owned wide snapshot so valid 255-character Unicode names and long
// paths are never squeezed through the legacy byte capacities.
static std::string SideItemJson(const CSalamanderDiskSelectionItem& item)
{
    const std::string name = SalamanderDiskSelection::Utf8FromWide(item.NameW);
    const std::string path = SalamanderDiskSelection::Utf8FromWide(item.FullPathW);
    const std::string extension = SalamanderDiskSelection::Utf8FromWide(item.ExtensionW);
    ULARGE_INTEGER lastWrite;
    lastWrite.LowPart = item.LastWrite.dwLowDateTime;
    lastWrite.HighPart = item.LastWrite.dwHighDateTime;
    return std::string("{\"name\":\"") + JsonEscape(name.c_str()) +
           "\",\"path\":\"" + JsonEscape(path.c_str()) +
           "\",\"extension\":\"" + JsonEscape(extension.c_str()) +
           "\",\"size\":\"" + std::to_string(static_cast<unsigned long long>(item.Size.Value)) +
           "\",\"sizeValid\":" + (item.SizeValid ? "true" : "false") +
           ",\"attributes\":" + std::to_string(item.Attr) +
           ",\"lastWriteUtc\":\"" + std::to_string(static_cast<unsigned long long>(lastWrite.QuadPart)) +
           "\",\"isDirectory\":" + (item.IsDir ? "true" : "false") +
           ",\"hidden\":" + (item.Hidden ? "true" : "false") +
           ",\"link\":" + (item.IsLink ? "true" : "false") +
           ",\"offline\":" + (item.IsOffline ? "true" : "false") + "}";
}

static BOOL DiskSideContextJson(CSalamanderGeneralAbstract* general, int panel, std::string* result)
{
    if (general == NULL || result == NULL)
        return FALSE;
    CSalamanderDiskSelection selected, focused;
    if (!selected.Capture(general, panel, SALDISKSELECTION_SELECTED_ONLY) ||
        !focused.Capture(general, panel, SALDISKSELECTION_FOCUSED_ONLY))
        return FALSE;
    const std::string root = SalamanderDiskSelection::Utf8FromWide(selected.GetRootPathW());
    const int count = selected.GetCount();
    const int returned = count > 64 ? 64 : count;
    std::string items("[");
    for (int index = 0; index < returned; ++index)
    {
        if (index != 0) items += ",";
        items += SideItemJson(*selected.GetItem(index));
    }
    items += "]";
    std::string focus("null");
    const CSalamanderDiskSelectionItem* item = focused.GetItem(0);
    if (item != NULL)
        focus = SideItemJson(*item);
    else
    {
        // '..' is a virtual UI entry, intentionally excluded from disk snapshots.
        // Keep the previous context behavior without the native ABI byte limit.
        BOOL isDirectory = FALSE;
        const CFileData* up = general->GetPanelFocusedItem(panel, &isDirectory);
        if (up != NULL && isDirectory && up->Name != NULL && strcmp(up->Name, "..") == 0)
        {
            std::wstring full = selected.GetRootPathW();
            if (!full.empty() && full.back() != L'\\') full += L'\\';
            full += L"..";
            CSalamanderDiskSelectionItem parent = {};
            parent.NameW = L".."; parent.FullPathW = full.c_str(); parent.ExtensionW = L"";
            parent.IsDir = TRUE; parent.Size = up->Size; parent.Attr = up->Attr;
            parent.LastWrite = up->LastWrite; parent.SizeValid = up->SizeValid;
            parent.Hidden = up->Hidden; parent.IsLink = up->IsLink; parent.IsOffline = up->IsOffline;
            focus = SideItemJson(parent);
        }
    }
    *result = std::string("{\"ok\":true,\"path\":\"") + JsonEscape(root.c_str()) +
              "\",\"pathType\":" + std::to_string(PATH_TYPE_WINDOWS) +
              ",\"selectedCount\":" + std::to_string(count) +
              ",\"selectedItemsTruncated\":" + (count > returned ? "true" : "false") +
              ",\"selectedItems\":" + items + ",\"focusedItem\":" + focus + "}";
    return TRUE;
}

static bool StartsWith(const std::string& value, const char* prefix)
{
    const size_t length = strlen(prefix);
    return value.size() >= length && value.compare(0, length, prefix) == 0;
}

static const char* RuntimeCapabilityForMethod(const std::string& method)
{
    if (method == "salamander.sides.changePath" ||
        method == "salamander.sides.refresh" ||
        method == "salamander.sides.selectItem" ||
        method == "salamander.sides.selectAll" ||
        method == "salamander.sides.focusItem" ||
        method == "salamander.sides.createTab" ||
        method == "salamander.sides.closeTab" ||
        method == "salamander.sides.reorderTab" ||
        method == "salamander.sides.moveTab" ||
        method == "salamander.sides.setDetached")
        return "panels.write";
    if (StartsWith(method, "salamander.sides."))
        return "panels.read";
    if (StartsWith(method, "salamander.ui."))
        return "ui.dialogs";
    if (method == "salamander.clipboard.copyText")
        return "clipboard";
    if (StartsWith(method, "salamander.runtimes."))
        return "runtimes";
    if (StartsWith(method, "salamander.ai."))
        return "ai";
    if (StartsWith(method, "salamander.commands."))
        return "commands";
    if (StartsWith(method, "salamander.icons."))
        return "icons";
    if (StartsWith(method, "salamander.checksum."))
        return "files.read";
    if (StartsWith(method, "salamander.fileOperations."))
        return "file-operations";
    if (StartsWith(method, "salamander.files."))
        return "files.read";
    if (StartsWith(method, "salamander.storage."))
        return "storage";
    if (StartsWith(method, "salamander.events."))
        return "events";
    if (StartsWith(method, "salamander.fileSystem."))
        return "file-system";
    return NULL;
}

static bool ManifestAllowsCapability(
    const CExtensionManifest& manifest, const char* capability)
{
    if (capability == NULL || !manifest.CapabilitiesDeclared)
        return true;
    for (size_t index = 0; index < manifest.Capabilities.size(); ++index)
    {
        if (_stricmp(manifest.Capabilities[index].c_str(), "*") == 0 ||
            _stricmp(manifest.Capabilities[index].c_str(), capability) == 0)
            return true;
    }
    return false;
}

static const char* RuntimeEventName(Events::EventKind kind)
{
    switch (kind)
    {
    case Events::EventKindHostStartup: return "hostStartup";
    case Events::EventKindHostShutdown: return "hostShutdown";
    case Events::EventKindSettingsChanged: return "settingsChanged";
    case Events::EventKindConfigurationChanged: return "configurationChanged";
    case Events::EventKindColorsChanged: return "colorsChanged";
    case Events::EventKindPanelsSwapped: return "panelsSwapped";
    case Events::EventKindActivePanelChanged: return "activePanelChanged";
    case Events::EventKindSidePathChanged: return "sidePathChanged";
    case Events::EventKindSideSelectionChanged: return "sideSelectionChanged";
    case Events::EventKindSideTabChanged: return "sideTabChanged";
    case Events::EventKindSideRefreshed: return "sideRefreshed";
    case Events::EventKindPathChanged: return "pathChanged";
    case Events::EventKindSelectionChanged: return "selectionChanged";
    case Events::EventKindTabChanged: return "tabChanged";
    case Events::EventKindFileChanged: return "fileChanged";
    case Events::EventKindTabCreated: return "tabCreated";
    case Events::EventKindTabClosed: return "tabClosed";
    case Events::EventKindTabReordered: return "tabReordered";
    case Events::EventKindWindowDetached: return "windowDetached";
    case Events::EventKindWindowAttached: return "windowAttached";
    default: return NULL;
    }
}

static BOOL RuntimeEventKindFromName(
    const std::string& name, Events::EventKind* kind)
{
    if (kind == NULL)
        return FALSE;
    for (int value = Events::EventKindHostStartup;
         value <= Events::EventKindWindowAttached; ++value)
    {
        const Events::EventKind candidate =
            static_cast<Events::EventKind>(value);
        const char* candidateName = RuntimeEventName(candidate);
        if (candidateName != NULL &&
            _stricmp(name.c_str(), candidateName) == 0)
        {
            *kind = candidate;
            return TRUE;
        }
    }
    return FALSE;
}

static bool ManifestAllowsEvent(
    const CExtensionManifest& manifest, const std::string& eventName)
{
    if (!manifest.EventsDeclared)
        return true;
    for (size_t index = 0; index < manifest.Events.size(); ++index)
        if (_stricmp(manifest.Events[index].c_str(), eventName.c_str()) == 0)
            return true;
    return false;
}

static Sides::SideReference RuntimeSideFromName(const std::string& name)
{
    if (_stricmp(name.c_str(), "left") == 0)
        return Sides::SideReferenceLeft;
    if (_stricmp(name.c_str(), "right") == 0)
        return Sides::SideReferenceRight;
    if (_stricmp(name.c_str(), "target") == 0)
        return Sides::SideReferenceTarget;
    return Sides::SideReferenceSource;
}

static BOOL RuntimeTrySideFromName(
    const std::string& name, Sides::SideReference* side)
{
    if (side == NULL)
        return FALSE;
    if (_stricmp(name.c_str(), "source") == 0)
        *side = Sides::SideReferenceSource;
    else if (_stricmp(name.c_str(), "target") == 0)
        *side = Sides::SideReferenceTarget;
    else if (_stricmp(name.c_str(), "left") == 0)
        *side = Sides::SideReferenceLeft;
    else if (_stricmp(name.c_str(), "right") == 0)
        *side = Sides::SideReferenceRight;
    else
        return FALSE;
    return TRUE;
}

static BOOL FindRuntimeQuadWord(
    const char* json, const char* member, CQuadWord* value)
{
    if (value == NULL)
        return FALSE;
    std::string raw;
    if (!Runtime::Protocol::Json::FindRawMember(json, member, &raw) ||
        raw.empty())
        return FALSE;
    const char* begin = raw.c_str();
    while (*begin == ' ' || *begin == '\t' ||
           *begin == '\r' || *begin == '\n')
        ++begin;
    if (*begin == '"')
        ++begin;
    if (*begin == '-' || *begin == '\0')
        return FALSE;
    char* end = NULL;
    const ULONGLONG parsed = _strtoui64(begin, &end, 10);
    if (end == begin)
        return FALSE;
    if (*end == '"')
        ++end;
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
        ++end;
    if (*end != '\0')
        return FALSE;
    value->SetUI64(parsed);
    return TRUE;
}

static void CommandEventMasks(
    const CExtensionManifestCommand& command,
    DWORD* orMask,
    DWORD* andMask)
{
    *orMask = MENU_EVENT_TRUE;
    *andMask = MENU_EVENT_TRUE;
    if (_stricmp(command.Requires.c_str(), "disk") == 0)
        *andMask = MENU_EVENT_DISK;
    else if (_stricmp(command.Requires.c_str(), "focused") == 0)
    {
        *orMask = MENU_EVENT_FILE_FOCUSED | MENU_EVENT_DIR_FOCUSED;
        *andMask = MENU_EVENT_DISK;
    }
    else if (_stricmp(command.Requires.c_str(), "file") == 0)
    {
        *orMask = MENU_EVENT_FILE_FOCUSED | MENU_EVENT_FILES_SELECTED;
        *andMask = MENU_EVENT_DISK;
    }
    else if (_stricmp(command.Requires.c_str(), "selection") == 0)
    {
        *orMask = MENU_EVENT_FILES_SELECTED | MENU_EVENT_DIRS_SELECTED;
        *andMask = MENU_EVENT_DISK;
    }
}

static std::string CurrentSalamanderLocale(
    CSalamanderGeneralAbstract* general, WORD* languageId = NULL)
{
    UNREFERENCED_PARAMETER(general);
    WORD id = SalamanderLanguageID;
    if (id == 0)
        id = MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
    if (languageId != NULL)
        *languageId = id;

    WCHAR localeName[LOCALE_NAME_MAX_LENGTH];
    if (LCIDToLocaleName(
            MAKELCID(id, SORT_DEFAULT), localeName,
            _countof(localeName), 0) == 0)
    {
        return "en-US";
    }
    int length = WideCharToMultiByte(
        CP_UTF8, 0, localeName, -1, NULL, 0, NULL, NULL);
    if (length <= 1)
        return "en-US";
    std::vector<char> utf8(static_cast<size_t>(length));
    if (WideCharToMultiByte(
            CP_UTF8, 0, localeName, -1, &utf8[0], length,
            NULL, NULL) == 0)
    {
        return "en-US";
    }
    return std::string(&utf8[0]);
}

static int LocaleMatchScore(
    const std::string& available, const std::string& preferred)
{
    const size_t availableSeparator = available.find('-');
    const std::string availablePrimary =
        available.substr(0, availableSeparator);
    if (_stricmp(available.c_str(), preferred.c_str()) == 0)
        return 4;
    const size_t preferredSeparator = preferred.find('-');
    const std::string preferredPrimary =
        preferred.substr(0, preferredSeparator);
    if (_stricmp(availablePrimary.c_str(), preferredPrimary.c_str()) == 0)
        return availableSeparator == std::string::npos ? 3 : 2;
    return _stricmp(availablePrimary.c_str(), "en") == 0 ? 1 : 0;
}

static const char* FindLocalizedCommandTitle(
    const CExtensionManifestLocaleText& localized,
    const std::string& commandId)
{
    for (size_t index = 0; index < localized.Commands.size(); ++index)
    {
        if (_stricmp(
                localized.Commands[index].Id.c_str(),
                commandId.c_str()) == 0)
        {
            return localized.Commands[index].Title.c_str();
        }
    }
    return NULL;
}

static const CExtensionManifestLocalizedSetting* FindLocalizedSetting(
    const CExtensionManifestLocaleText& localized,
    const std::string& key)
{
    for (size_t index = 0; index < localized.Settings.size(); ++index)
    {
        if (_stricmp(
                localized.Settings[index].Key.c_str(),
                key.c_str()) == 0)
        {
            return &localized.Settings[index];
        }
    }
    return NULL;
}

static const CExtensionManifestLocalizedFileSystem* FindLocalizedFileSystem(
    const CExtensionManifestLocaleText& localized, const std::string& id)
{
    for (size_t index = 0; index < localized.FileSystems.size(); ++index)
        if (_stricmp(localized.FileSystems[index].Id.c_str(), id.c_str()) == 0)
            return &localized.FileSystems[index];
    return NULL;
}

static const CExtensionManifestLocalizedFileSystemColumn* FindLocalizedFileSystemColumn(
    const CExtensionManifestLocalizedFileSystem& localized, const std::string& id)
{
    for (size_t index = 0; index < localized.Columns.size(); ++index)
        if (_stricmp(localized.Columns[index].Id.c_str(), id.c_str()) == 0)
            return &localized.Columns[index];
    return NULL;
}

static const CExtensionManifestLocalizedFileSystemRootItem* FindLocalizedFileSystemRootItem(
    const CExtensionManifestLocalizedFileSystem& localized, const std::string& id)
{
    for (size_t index = 0; index < localized.RootItems.size(); ++index)
        if (_stricmp(localized.RootItems[index].Id.c_str(), id.c_str()) == 0)
            return &localized.RootItems[index];
    return NULL;
}

static const CExtensionManifestLocalizedFileSystemAction* FindLocalizedFileSystemAction(
    const CExtensionManifestLocalizedFileSystem& localized, const std::string& id)
{
    for (size_t index = 0; index < localized.Actions.size(); ++index)
        if (_stricmp(localized.Actions[index].Id.c_str(), id.c_str()) == 0)
            return &localized.Actions[index];
    return NULL;
}

static void AppendIconWord(std::vector<unsigned char>& output, WORD value)
{
    output.push_back(static_cast<unsigned char>(value & 0xff));
    output.push_back(static_cast<unsigned char>((value >> 8) & 0xff));
}

static void AppendIconDword(std::vector<unsigned char>& output, DWORD value)
{
    output.push_back(static_cast<unsigned char>(value & 0xff));
    output.push_back(static_cast<unsigned char>((value >> 8) & 0xff));
    output.push_back(static_cast<unsigned char>((value >> 16) & 0xff));
    output.push_back(static_cast<unsigned char>((value >> 24) & 0xff));
}

static std::string Base64Encode(const std::vector<unsigned char>& input)
{
    static const char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string output;
    output.reserve(((input.size() + 2) / 3) * 4);
    for (size_t index = 0; index < input.size(); index += 3)
    {
        const unsigned int first = input[index];
        const unsigned int second =
            index + 1 < input.size() ? input[index + 1] : 0;
        const unsigned int third =
            index + 2 < input.size() ? input[index + 2] : 0;
        const unsigned int value = (first << 16) | (second << 8) | third;
        output.push_back(alphabet[(value >> 18) & 0x3f]);
        output.push_back(alphabet[(value >> 12) & 0x3f]);
        output.push_back(
            index + 1 < input.size() ? alphabet[(value >> 6) & 0x3f] : '=');
        output.push_back(
            index + 2 < input.size() ? alphabet[value & 0x3f] : '=');
    }
    return output;
}

static int SalamatrixBase64Value(unsigned char value)
{
    if (value >= 'A' && value <= 'Z')
        return value - 'A';
    if (value >= 'a' && value <= 'z')
        return value - 'a' + 26;
    if (value >= '0' && value <= '9')
        return value - '0' + 52;
    if (value == '+')
        return 62;
    if (value == '/')
        return 63;
    return -1;
}

static BOOL SalamatrixBase64Decode(
    const std::string& input, std::vector<unsigned char>* output)
{
    if (output == NULL || input.empty() || input.size() > 131068 ||
        (input.size() % 4) != 0)
        return FALSE;
    output->clear();
    output->reserve((input.size() / 4) * 3);
    for (size_t index = 0; index < input.size(); index += 4)
    {
        const bool lastBlock = index + 4 == input.size();
        const bool padThird = input[index + 2] == '=';
        const bool padFourth = input[index + 3] == '=';
        const int first = SalamatrixBase64Value(
            static_cast<unsigned char>(input[index]));
        const int second = SalamatrixBase64Value(
            static_cast<unsigned char>(input[index + 1]));
        const int third = padThird ? 0 : SalamatrixBase64Value(
            static_cast<unsigned char>(input[index + 2]));
        const int fourth = padFourth ? 0 : SalamatrixBase64Value(
            static_cast<unsigned char>(input[index + 3]));
        if (first < 0 || second < 0 || third < 0 || fourth < 0 ||
            (padThird && (!padFourth || !lastBlock || (second & 0x0f) != 0)) ||
            (padFourth && (!lastBlock || (!padThird && (third & 0x03) != 0)))
            )
            return FALSE;
        const unsigned int value =
            (static_cast<unsigned int>(first) << 18) |
            (static_cast<unsigned int>(second) << 12) |
            (static_cast<unsigned int>(third) << 6) |
            static_cast<unsigned int>(fourth);
        output->push_back(static_cast<unsigned char>((value >> 16) & 0xff));
        if (!padThird)
            output->push_back(static_cast<unsigned char>((value >> 8) & 0xff));
        if (!padFourth)
            output->push_back(static_cast<unsigned char>(value & 0xff));
    }
    return !output->empty();
}

static std::string SerializeWindowIcon(HICON icon)
{
    if (icon == NULL)
        return std::string();

    ICONINFO iconInfo;
    memset(&iconInfo, 0, sizeof(iconInfo));
    if (!GetIconInfo(icon, &iconInfo))
        return std::string();

    BITMAP colorBitmap;
    memset(&colorBitmap, 0, sizeof(colorBitmap));
    const bool hasColorBitmap =
        iconInfo.hbmColor != NULL &&
        GetObject(iconInfo.hbmColor, sizeof(colorBitmap), &colorBitmap) != 0;
    const int width = hasColorBitmap ? colorBitmap.bmWidth : 0;
    const int height = hasColorBitmap ? abs(colorBitmap.bmHeight) : 0;
    const DWORD colorBytes =
        width > 0 && height > 0
            ? static_cast<DWORD>(width * height * 4)
            : 0;
    const DWORD maskStride =
        width > 0 ? static_cast<DWORD>(((width + 31) / 32) * 4) : 0;
    const DWORD maskBytes = maskStride * static_cast<DWORD>(height);
    std::vector<unsigned char> colorBits(colorBytes);
    std::vector<unsigned char> maskBits(maskBytes, 0);

    bool copied = false;
    HDC screen = GetDC(NULL);
    if (screen != NULL && colorBytes > 0)
    {
        BITMAPINFO colorInfo;
        memset(&colorInfo, 0, sizeof(colorInfo));
        colorInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        colorInfo.bmiHeader.biWidth = width;
        colorInfo.bmiHeader.biHeight = height;
        colorInfo.bmiHeader.biPlanes = 1;
        colorInfo.bmiHeader.biBitCount = 32;
        colorInfo.bmiHeader.biCompression = BI_RGB;
        copied = GetDIBits(
                     screen, iconInfo.hbmColor, 0, height,
                     &colorBits[0], &colorInfo, DIB_RGB_COLORS) == height;

        if (copied && iconInfo.hbmMask != NULL && maskBytes > 0)
        {
            struct MonoBitmapInfo
            {
                BITMAPINFOHEADER Header;
                RGBQUAD Colors[2];
            } maskInfo;
            memset(&maskInfo, 0, sizeof(maskInfo));
            maskInfo.Header.biSize = sizeof(BITMAPINFOHEADER);
            maskInfo.Header.biWidth = width;
            maskInfo.Header.biHeight = height;
            maskInfo.Header.biPlanes = 1;
            maskInfo.Header.biBitCount = 1;
            maskInfo.Header.biCompression = BI_RGB;
            maskInfo.Colors[1].rgbBlue = 255;
            maskInfo.Colors[1].rgbGreen = 255;
            maskInfo.Colors[1].rgbRed = 255;
            GetDIBits(
                screen, iconInfo.hbmMask, 0, height,
                &maskBits[0], reinterpret_cast<BITMAPINFO*>(&maskInfo),
                DIB_RGB_COLORS);
        }
        ReleaseDC(NULL, screen);
    }

    // GetIconInfo creates independent bitmap handles even for shared icons.
    if (iconInfo.hbmColor != NULL)
        ::DeleteObject(iconInfo.hbmColor);
    if (iconInfo.hbmMask != NULL)
        ::DeleteObject(iconInfo.hbmMask);
    if (!copied || width > 255 || height > 255)
        return std::string();

    const DWORD imageBytes =
        sizeof(BITMAPINFOHEADER) + colorBytes + maskBytes;
    std::vector<unsigned char> ico;
    ico.reserve(6 + 16 + imageBytes);
    AppendIconWord(ico, 0);
    AppendIconWord(ico, 1);
    AppendIconWord(ico, 1);
    ico.push_back(static_cast<unsigned char>(width));
    ico.push_back(static_cast<unsigned char>(height));
    ico.push_back(0);
    ico.push_back(0);
    AppendIconWord(ico, 1);
    AppendIconWord(ico, 32);
    AppendIconDword(ico, imageBytes);
    AppendIconDword(ico, 22);
    AppendIconDword(ico, sizeof(BITMAPINFOHEADER));
    AppendIconDword(ico, static_cast<DWORD>(width));
    AppendIconDword(ico, static_cast<DWORD>(height * 2));
    AppendIconWord(ico, 1);
    AppendIconWord(ico, 32);
    AppendIconDword(ico, BI_RGB);
    AppendIconDword(ico, colorBytes);
    AppendIconDword(ico, 0);
    AppendIconDword(ico, 0);
    AppendIconDword(ico, 0);
    AppendIconDword(ico, 0);
    ico.insert(ico.end(), colorBits.begin(), colorBits.end());
    ico.insert(ico.end(), maskBits.begin(), maskBits.end());
    return Base64Encode(ico);
}

static Automation::IScriptRunner* QueryScriptRunner(
    CSalamanderGeneralAbstract* general)
{
    if (general == NULL)
        return NULL;
    CSalamanderServiceQuery query;
    CSalamanderServiceResult result;
    memset(&query, 0, sizeof(query));
    memset(&result, 0, sizeof(result));
    query.ServiceId = SALAMATRIX_SERVICE_SCRIPT_RUNNER;
    query.MinimumVersion = SALAMATRIX_SCRIPT_RUNNER_VERSION_1_0;
    if (!general->QueryService(&query, &result) || result.Interface == NULL)
        return NULL;
    return static_cast<Automation::IScriptRunner*>(result.Interface);
}

static bool IsExecutableAvailable(const std::string& executable)
{
    if (executable.empty())
        return true;
    std::wstring name(executable.begin(), executable.end());
    wchar_t path[32768];
    const DWORD length = SearchPathW(
        NULL, name.c_str(), NULL, _countof(path), path, NULL);
    return length > 0 && length < _countof(path);
}
}

class ScopedExclusiveSRWLock
{
private:
    SRWLOCK* Lock;

public:
    explicit ScopedExclusiveSRWLock(SRWLOCK* lock, BOOL tryOnly = FALSE) : Lock(NULL)
    {
        if (tryOnly)
        {
            if (TryAcquireSRWLockExclusive(lock))
                Lock = lock;
        }
        else
        {
            AcquireSRWLockExclusive(lock);
            Lock = lock;
        }
    }
    ScopedExclusiveSRWLock(SRWLOCK* lock, HWND mainWindow) : Lock(NULL)
    {
        const DWORD mainThreadId = mainWindow != NULL
            ? GetWindowThreadProcessId(mainWindow, NULL) : 0;
        if (mainThreadId == 0 || mainThreadId != GetCurrentThreadId())
        {
            AcquireSRWLockExclusive(lock);
            Lock = lock;
            return;
        }
        while (!TryAcquireSRWLockExclusive(lock))
        {
            const DWORD wait = MsgWaitForMultipleObjects(
                0, NULL, FALSE, 50, QS_SENDMESSAGE);
            if (wait == WAIT_OBJECT_0)
            {
                // Dispatch cross-thread SendMessage calls needed by the
                // listing worker, but do not consume posted UI input here.
                MSG message;
                PeekMessage(&message, NULL, WM_NULL, WM_NULL, PM_NOREMOVE);
            }
        }
        Lock = lock;
    }
    ~ScopedExclusiveSRWLock()
    {
        if (Lock != NULL)
            ReleaseSRWLockExclusive(Lock);
    }
    BOOL IsLocked() const { return Lock != NULL; }
};

struct PackageManager::Package
{
    PackageManager* Owner;
    CExtensionManifest Manifest;
    std::vector<CExtensionManifestCommand> InitialCommands;
    Extensions::ExtensionDescriptor Descriptor;
    std::wstring Directory;
    std::wstring EntryPoint;
    std::string Id;
    std::string EntryPointUtf8;
    std::string IconPath;
    std::string IconDarkPath;
    BOOL RuntimeUsable;
    BOOL SettingsReady;
    volatile LONG Stopping;
    CSalamanderForOperationsAbstract* Operations;
    UI::IProgressDialog* Progress;
    ULONGLONG ProgressId;
    void* OperationProgress;
    ULONGLONG OperationProgressId;
    HMODULE ChecksumHasherModule;
    void* ChecksumHasher;
    ULONGLONG ChecksumHasherId;
    std::vector<int> ChecksumHasherAlgorithms;
    struct RuntimeDialog
    {
        struct CheckboxSelectionGroup
        {
            std::vector<UI::IControl*> Controls;
            UI::IControl* OkControl;
            int Minimum;
            int Maximum;

            CheckboxSelectionGroup()
                : OkControl(NULL), Minimum(1), Maximum(1) {}
        };

        Package* Owner;
        ULONGLONG Id;
        UI::IDialog* Dialog;
        BOOL EventsEnabled;
        char EventName[128];
        std::vector<CheckboxSelectionGroup> CheckboxSelectionGroups;
    };
    std::vector<RuntimeDialog*> Dialogs;
    ULONGLONG NextDialogId;
    std::vector<int> CommandIds;
    std::vector<DWORD> CommandHotKeys;
    std::vector<std::string> CommandIconPaths;
    std::vector<std::string> CommandIconDarkPaths;
    std::vector<int> InitialCommandIds;
    std::vector<DWORD> InitialCommandHotKeys;
    std::vector<std::string> InitialCommandIconPaths;
    std::vector<std::string> InitialCommandIconDarkPaths;
    BOOL CommandsChanged;
    std::vector<int> MenuIconIndices;
    std::vector<ULONGLONG> EventSubscriptions;
    Runtime::IRuntimeSession* Session;
    HANDLE PumpThread;
    SRWLOCK FileSystemExecutionLock;
    SRWLOCK FileSystemActionExecutionLock;
    volatile LONG FileSystemActionGeneration;
    volatile LONG FileSystemActionPending;
    BOOL FileSystemListing;
    const CExtensionManifestFileSystem* ListingFileSystem;
    std::vector<PackageManager::FileSystemItem> PendingFileSystemItems;
    void (*PublishPartialFileSystemItems)(void*);
    void* PartialListingView;

    Package(PackageManager* owner)
        : Owner(owner),
          RuntimeUsable(FALSE),
          SettingsReady(TRUE),
          Stopping(FALSE),
          Operations(NULL),
          Progress(NULL),
          ProgressId(0),
          OperationProgress(NULL),
          OperationProgressId(0),
          ChecksumHasherModule(NULL),
          ChecksumHasher(NULL),
          ChecksumHasherId(0),
          ChecksumHasherAlgorithms(),
          NextDialogId(1),
          CommandsChanged(FALSE),
          Session(NULL),
          PumpThread(NULL),
          FileSystemActionGeneration(0),
          FileSystemActionPending(FALSE),
          FileSystemListing(FALSE),
          ListingFileSystem(NULL),
          PublishPartialFileSystemItems(NULL),
          PartialListingView(NULL)
    {
        InitializeSRWLock(&FileSystemExecutionLock);
        InitializeSRWLock(&FileSystemActionExecutionLock);
    }
};

class PackageManager::ExecutionGuard
{
private:
    PackageManager* Owner;

    ExecutionGuard(const ExecutionGuard&);
    ExecutionGuard& operator=(const ExecutionGuard&);

public:
    explicit ExecutionGuard(PackageManager* owner)
        : Owner(owner)
    {
        if (Owner != NULL)
            Owner->BeginExecution();
    }

    ~ExecutionGuard()
    {
        if (Owner != NULL)
            Owner->FinishExecution();
    }
};

struct PackageManager::FileSystemActionTask
{
    PackageManager* Owner;
    Package* PackageContext;
    LONG Generation;
    BOOL RefreshAfterAction;
    BOOL IsConfiguration;
    std::string PackageId;
    std::string FileSystemId;
    std::string ActionId;
    std::string ConfigurationHandler;
    std::string InvocationJson;
};

struct PackageManager::FileSystemActionRefreshRequest
{
    PackageManager* Owner;
    Sides::SideReference Side;
    std::string ExpectedPath;
    BOOL Refreshed;
};

class PackageManager::MenuExtension : public CPluginInterfaceForMenuExtAbstract
{
private:
    PackageManager* Owner;

public:
    explicit MenuExtension(PackageManager* owner) : Owner(owner) {}

    virtual DWORD WINAPI GetMenuItemState(int id, DWORD eventMask)
    {
        if (Owner == NULL)
            return 0;
        if (id == CommandOpenAutomationApiReference)
        {
            char path[SAL_MAX_PATH];
            return Documentation::GetAutomationApiReferencePath(
                       Owner->General, path, _countof(path))
                       ? MENU_ITEM_STATE_ENABLED
                       : 0;
        }
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            Package* package = Owner->Packages[p];
            if (!package->RuntimeUsable)
                continue;
            for (size_t c = 0; c < package->CommandIds.size(); ++c)
            {
                if (package->CommandIds[c] == id &&
                    c < package->Manifest.Commands.size())
                {
                    DWORD orMask = MENU_EVENT_TRUE;
                    DWORD andMask = MENU_EVENT_TRUE;
                    CommandEventMasks(
                        package->Manifest.Commands[c],
                        &orMask, &andMask);
                    const BOOL contextMatches =
                        (eventMask & orMask) != 0 &&
                        (eventMask & andMask) == andMask;
                    return package->Manifest.Commands[c].Enabled &&
                                   contextMatches
                               ? MENU_ITEM_STATE_ENABLED
                               : 0;
                }
            }
        }
        return 0;
    }

    virtual BOOL WINAPI ExecuteMenuItem(
        CSalamanderForOperationsAbstract* salamander,
        HWND parent,
        int id,
        DWORD eventMask)
    {
        UNREFERENCED_PARAMETER(salamander);
        UNREFERENCED_PARAMETER(eventMask);
        if (Owner == NULL)
            return FALSE;
        ExecutionGuard execution(Owner);
        if (id == CommandOpenAutomationApiReference)
            return Documentation::OpenAutomationApiReference(
                Owner->General, parent);
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            Package* package = Owner->Packages[p];
            if (!package->RuntimeUsable)
                continue;
            for (size_t c = 0; c < package->CommandIds.size(); ++c)
            {
                if (package->CommandIds[c] == id &&
                    c < package->Manifest.Commands.size())
                {
                    const CExtensionManifestCommand& command =
                        package->Manifest.Commands[c];
                    if (!command.Enabled)
                        return FALSE;
                    if (!command.Path.empty())
                    {
                        if (!ManifestAllowsCapability(
                                package->Manifest, "panels.write"))
                            return FALSE;
                        int failReason = 0;
                        return Owner->General != NULL
                                   ? Owner->General->ChangePanelPath(
                                         PANEL_SOURCE, command.Path.c_str(),
                                         &failReason)
                                   : FALSE;
                    }
                    return Owner->ExecuteCommand(
                        package, salamander,
                        command.Id.c_str(), command.Handler.c_str());
                }
            }
        }
        return FALSE;
    }

    virtual BOOL WINAPI HelpForMenuItem(HWND parent, int id)
    {
        UNREFERENCED_PARAMETER(parent);
        UNREFERENCED_PARAMETER(id);
        return FALSE;
    }

    virtual void WINAPI BuildMenu(HWND parent, CSalamanderBuildMenuAbstract* builder)
    {
        UNREFERENCED_PARAMETER(parent);
        if (Owner == NULL || builder == NULL)
            return;
        int iconCount = 0;
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            if (!Owner->Packages[p]->RuntimeUsable)
                continue;
            for (size_t c = 0; c < Owner->Packages[p]->Manifest.Commands.size(); ++c)
                if (Owner->Packages[p]->Manifest.Commands[c].Visible &&
                    Owner->Packages[p]->Manifest.Commands[c].Menu != "none")
                    ++iconCount;
            int packageMenuCommandCount = 0;
            for (size_t c = 0;
                 c < Owner->Packages[p]->Manifest.Commands.size(); ++c)
            {
                const CExtensionManifestCommand& command =
                    Owner->Packages[p]->Manifest.Commands[c];
                if (command.Visible &&
                    command.Menu != "none")
                    ++packageMenuCommandCount;
            }
            if (packageMenuCommandCount > 1 &&
                !Owner->Packages[p]->IconPath.empty())
                ++iconCount;
        }

        CGUIIconListAbstract* icons = NULL;
        if (SalamanderGUI != NULL && iconCount > 0)
        {
            icons = SalamanderGUI->CreateIconList();
            if (icons == NULL || !icons->Create(16, 16, iconCount))
            {
                if (icons != NULL)
                    SalamanderGUI->DestroyIconList(icons);
                icons = NULL;
            }
        }
        if (icons != NULL)
            builder->SetIconListForMenu(icons);

        int imageIndex = 0;
        bool packageMenuItemAdded = false;
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            Package* package = Owner->Packages[p];
            if (!package->RuntimeUsable)
                continue;
            package->MenuIconIndices.clear();
            int packageMenuCommandCount = 0;
            for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
            {
                const std::string& menu = package->Manifest.Commands[c].Menu;
                if (package->Manifest.Commands[c].Visible &&
                    menu != "none")
                    ++packageMenuCommandCount;
            }
            if (packageMenuCommandCount > 1)
            {
                char packageTitle[256];
                StringCchCopyA(
                    packageTitle, _countof(packageTitle),
                    package->Manifest.Name.c_str());
                if (Owner->General != NULL)
                    Owner->General->DuplicateAmpersands(
                        packageTitle, _countof(packageTitle));
                int packageIconIndex = -1;
                if (icons != NULL && !package->IconPath.empty())
                {
                    packageIconIndex = imageIndex++;
                    const char* preferredPath =
                        DarkModeIsWindowsDarkSchemeSelected() &&
                                !package->IconDarkPath.empty()
                            ? package->IconDarkPath.c_str()
                            : package->IconPath.c_str();
                    HICON icon =
                        SalamanderGUI->CreateSVGIcon(preferredPath, 16);
                    if (icon == NULL &&
                        preferredPath != package->IconPath.c_str())
                    {
                        icon = SalamanderGUI->CreateSVGIcon(
                            package->IconPath.c_str(), 16);
                    }
                    if (icon != NULL)
                    {
                        icons->ReplaceIcon(packageIconIndex, icon);
                        DestroyIcon(icon);
                    }
                    else
                        packageIconIndex = -1;
                }
                builder->AddSubmenuStart(
                    packageIconIndex, packageTitle, 0, FALSE,
                    MENU_EVENT_TRUE, MENU_EVENT_TRUE, MENU_SKILLLEVEL_ALL);
            }
            for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
            {
                const CExtensionManifestCommand& command =
                    package->Manifest.Commands[c];
                if (!command.Visible ||
                    command.Menu == "none")
                    continue;
                char title[256];
                StringCchCopyA(title, _countof(title), command.Title.c_str());
                int iconIndex = -1;
                if (icons != NULL)
                {
                    iconIndex = imageIndex++;
                    const std::string& iconPath = package->CommandIconPaths[c];
                    const std::string& iconDarkPath =
                        package->CommandIconDarkPaths[c];
                    const bool useDarkIcon =
                        DarkModeIsWindowsDarkSchemeSelected() &&
                        !iconDarkPath.empty();
                    const char* preferredPath =
                        useDarkIcon ? iconDarkPath.c_str() : iconPath.c_str();
                    HICON icon = iconPath.empty()
                                     ? NULL
                                     : SalamanderGUI->CreateSVGIcon(
                                           preferredPath, 16);
                    if (icon == NULL && useDarkIcon)
                        icon = SalamanderGUI->CreateSVGIcon(iconPath.c_str(), 16);
                    if (icon != NULL)
                    {
                        icons->ReplaceIcon(iconIndex, icon);
                        DestroyIcon(icon);
                    }
                    else
                        iconIndex = -1;
                }
                package->MenuIconIndices.push_back(iconIndex);
                DWORD orMask = MENU_EVENT_TRUE;
                DWORD andMask = MENU_EVENT_TRUE;
                CommandEventMasks(command, &orMask, &andMask);
                builder->AddMenuItem(
                    iconIndex, title,
                    c < package->CommandHotKeys.size()
                        ? package->CommandHotKeys[c]
                        : 0,
                    package->CommandIds[c], TRUE,
                    orMask, andMask, MENU_SKILLLEVEL_ALL);
                packageMenuItemAdded = true;
            }
            if (packageMenuCommandCount > 1)
                builder->AddSubmenuEnd();
        }
        if (packageMenuItemAdded)
            builder->AddMenuItem(-1, NULL, 0, 0, FALSE, 0, 0,
                                 MENU_SKILLLEVEL_ALL);
        builder->AddMenuItem(
            -1, "Automation API &Reference...", 0,
            CommandOpenAutomationApiReference, TRUE,
            MENU_EVENT_TRUE, MENU_EVENT_TRUE, MENU_SKILLLEVEL_ALL);
    }
};

class PackageManager::ViewerExtension : public CPluginInterfaceForViewerAbstract
{
private:
    PackageManager* Owner;

public:
    explicit ViewerExtension(PackageManager* owner) : Owner(owner) {}

    virtual BOOL WINAPI ViewFile(
        const char* name, int left, int top, int width, int height,
        UINT showCmd, BOOL alwaysOnTop, BOOL returnLock, HANDLE* lock,
        BOOL* lockOwner, CSalamanderPluginViewerData* viewerData,
        int enumFilesSourceUID, int enumFilesCurrentIndex)
    {
        UNREFERENCED_PARAMETER(returnLock);
        if (lock != NULL)
            *lock = NULL;
        if (lockOwner != NULL)
            *lockOwner = FALSE;
        if (Owner == NULL || name == NULL)
            return FALSE;
        // Remember Salamander's viewer rectangle on the host. ui.viewer.open
        // reuses it when the script (or an older worker) does not echo geometry.
        Owner->HasPendingViewerPlacement = width > 0 && height > 0;
        Owner->PendingViewerLeft = left;
        Owner->PendingViewerTop = top;
        Owner->PendingViewerWidth = width;
        Owner->PendingViewerHeight = height;
        Owner->PendingViewerShowCmd = showCmd;
        Owner->PendingViewerAlwaysOnTop = alwaysOnTop;
        Owner->PendingViewerDocumentName.clear();
        {
            const char* slash = strrchr(name, '\\');
            const char* slashFwd = strrchr(name, '/');
            if (slashFwd != NULL && (slash == NULL || slashFwd > slash))
                slash = slashFwd;
            Owner->PendingViewerDocumentName = slash != NULL ? slash + 1 : name;
        }
        const char* viewerLabel = NULL;
        const char* searchPhrase = NULL;
        DWORD searchFlags = 0;
        if (viewerData != NULL &&
            viewerData->Size >= sizeof(CSalamanderPluginViewerSelectionData))
        {
            const CSalamanderPluginViewerSelectionData* selection =
                static_cast<const CSalamanderPluginViewerSelectionData*>(viewerData);
            if (selection->SelectionMagic ==
                SALAMANDER_PLUGIN_VIEWER_SELECTION_MAGIC)
            {
                viewerLabel = selection->ViewerLabel;
                searchPhrase = selection->SearchPhrase;
                searchFlags = selection->SearchFlags;
            }
        }
        std::string invocation =
            std::string("{\"role\":\"viewer\",\"path\":\"") +
            JsonEscape(name) + "\",\"window\":{" +
            "\"left\":" + std::to_string(left) +
            ",\"top\":" + std::to_string(top) +
            ",\"width\":" + std::to_string(width) +
            ",\"height\":" + std::to_string(height) +
            ",\"showCmd\":" + std::to_string(showCmd) +
            ",\"alwaysOnTop\":" + (alwaysOnTop ? "true" : "false") +
            "},\"enumFilesSourceUID\":" +
            std::to_string(enumFilesSourceUID) +
            ",\"enumFilesCurrentIndex\":" +
            std::to_string(enumFilesCurrentIndex);
        if (searchPhrase != NULL && searchPhrase[0] != '\0')
        {
            invocation += ",\"searchPhrase\":\"" + JsonEscape(searchPhrase) +
                          "\",\"searchFlags\":" + std::to_string(searchFlags);
        }
        invocation += "}";
        return Owner->RunViewer(name, invocation.c_str(), viewerLabel);
    }

    virtual BOOL WINAPI CanViewFile(const char* name)
    {
        UNREFERENCED_PARAMETER(name);
        // Salamander calls this interface only after matching a mask
        // registered by RegisterViewerMasks. Content sniffing stays optional
        // in v1 and can be done by the selected handler before opening UI.
        return TRUE;
    }
};

struct SalamatrixFileSystemItemData
{
    PackageManager::FileSystemItem Item;
    std::string PackageId;
    std::string FileSystemId;
};

BOOL IsValidSalamatrixFileSystemItemData(const void* pointer)
{
    return pointer != NULL &&
           pointer != reinterpret_cast<const void*>(static_cast<DWORD_PTR>(-1));
}

static int WINAPI SalamatrixFileSystemSimpleIconIndex()
{
    return 0;
}

static BOOL SalamatrixFileIconPathToWide(
    const std::string& value, std::wstring* result)
{
    if (result == NULL)
        return FALSE;
    const int length = MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1, NULL, 0);
    if (length <= 0)
        return FALSE;
    std::vector<wchar_t> buffer(static_cast<size_t>(length));
    if (MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1,
            &buffer[0], length) <= 0)
        return FALSE;
    result->assign(&buffer[0]);
    return TRUE;
}

// Map SALICONSIZE_xxx to the matching pixel bucket. Thumbnail/Tiles views
// request SALICONSIZE_48; treating anything other than 32 as 16 left those
// views with upscaled muddy SVG icons.
static int SalamatrixIconSizeToPixels(int iconSize)
{
    switch (iconSize)
    {
    case SALICONSIZE_48:
        return 48;
    case SALICONSIZE_32:
        return 32;
    default:
        return 16;
    }
}

static DWORD SalamatrixPngDimension(const unsigned char* value)
{
    return (static_cast<DWORD>(value[0]) << 24) |
           (static_cast<DWORD>(value[1]) << 16) |
           (static_cast<DWORD>(value[2]) << 8) |
           static_cast<DWORD>(value[3]);
}

static HICON SalamatrixCreatePngIcon(
    const std::string& encodedPng, int iconSize)
{
    std::vector<unsigned char> png;
    static const unsigned char signature[] =
        {137, 80, 78, 71, 13, 10, 26, 10};
    if (!SalamatrixBase64Decode(encodedPng, &png) || png.size() < 24 ||
        memcmp(&png[0], signature, sizeof(signature)) != 0 ||
        memcmp(&png[12], "IHDR", 4) != 0)
        return NULL;
    const DWORD width = SalamatrixPngDimension(&png[16]);
    const DWORD height = SalamatrixPngDimension(&png[20]);
    if (width == 0 || width > 256 || height == 0 || height > 256)
        return NULL;
    const int pixels = SalamatrixIconSizeToPixels(iconSize);
    return CreateIconFromResourceEx(
        &png[0], static_cast<DWORD>(png.size()), TRUE, 0x00030000,
        pixels, pixels, LR_DEFAULTCOLOR);
}

static HICON SalamatrixExtractFileIcon(
    const std::string& fileIcon, int iconSize)
{
    if (fileIcon.empty())
        return NULL;
    std::wstring path;
    if (!SalamatrixFileIconPathToWide(fileIcon, &path))
        return NULL;
    std::wstring extractionPath = path;
    if (extractionPath.size() >= MAX_PATH &&
        extractionPath.compare(0, 4, L"\\\\?\\") != 0)
    {
        extractionPath = extractionPath.compare(0, 2, L"\\\\") == 0
                             ? L"\\\\?\\UNC\\" + extractionPath.substr(2)
                             : L"\\\\?\\" + extractionPath;
    }
    const int size = SalamatrixIconSizeToPixels(iconSize);
    HICON icon = NULL;
    UINT iconId = 0;
    UINT extracted = PrivateExtractIconsW(
        extractionPath.c_str(), 0, size, size, &icon, &iconId, 1,
        LR_DEFAULTCOLOR);
    if (extracted != 0 && extracted != static_cast<UINT>(-1) && icon != NULL)
        return icon;
    if (icon != NULL)
    {
        DestroyIcon(icon);
        icon = NULL;
    }
    if (extractionPath != path)
    {
        extracted = PrivateExtractIconsW(
            path.c_str(), 0, size, size, &icon, &iconId, 1,
            LR_DEFAULTCOLOR);
        if (extracted != 0 && extracted != static_cast<UINT>(-1) && icon != NULL)
            return icon;
        if (icon != NULL)
            DestroyIcon(icon);
    }
    return NULL;
}

static const CFileData** SalamatrixFsTransferFileData = NULL;
static int* SalamatrixFsTransferIsDir = NULL;
static char* SalamatrixFsTransferBuffer = NULL;
static int* SalamatrixFsTransferLen = NULL;
static DWORD* SalamatrixFsTransferActCustomData = NULL;
static volatile LONG SalamatrixFsNameColumnWidth[2] = {180, 180};
static volatile LONG SalamatrixFsNameColumnFixed[2] = {1, 1};
static const DWORD SALAMATRIX_FS_SIZE_COLUMN = 0x40000000;
static const DWORD SALAMATRIX_FS_DATETIME_COLUMN = 0x20000000;
static const DWORD SALAMATRIX_FS_SORT_KEY = 0x80000000;
static const DWORD SALAMATRIX_FS_COLUMN_FLAGS =
    SALAMATRIX_FS_SIZE_COLUMN | SALAMATRIX_FS_DATETIME_COLUMN |
    SALAMATRIX_FS_SORT_KEY | COLUMN_CONFIG_INDEX_FLAG |
    COLUMN_CONFIG_INDEX_MASK;

static std::string SalamatrixFormatFileSystemDateTime(const std::string& value)
{
    char* end = NULL;
    const __int64 milliseconds = _strtoi64(value.c_str(), &end, 10);
    if (end == value.c_str() || end == NULL || *end != '\0')
        return value;
    const __int64 windowsEpochMilliseconds = 11644473600000LL;
    const unsigned __int64 ticks =
        static_cast<unsigned __int64>(milliseconds + windowsEpochMilliseconds) *
        10000ULL;
    FILETIME utc = {
        static_cast<DWORD>(ticks), static_cast<DWORD>(ticks >> 32)};
    SYSTEMTIME utcSystemTime;
    SYSTEMTIME systemTime;
    if (!FileTimeToSystemTime(&utc, &utcSystemTime) ||
        !SystemTimeToTzSpecificLocalTime(
            NULL, &utcSystemTime, &systemTime))
        return value;
    wchar_t date[80];
    wchar_t time[80];
    if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &systemTime,
                       NULL, date, _countof(date)) == 0 ||
        GetTimeFormatW(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &systemTime,
                       NULL, time, _countof(time)) == 0)
        return value;
    std::wstring formatted(date);
    formatted += L" ";
    formatted += time;
    const int length = WideCharToMultiByte(
        CP_UTF8, WC_ERR_INVALID_CHARS, formatted.c_str(), -1,
        NULL, 0, NULL, NULL);
    if (length <= 1)
        return value;
    std::string result(static_cast<size_t>(length), '\0');
    if (WideCharToMultiByte(
            CP_UTF8, WC_ERR_INVALID_CHARS, formatted.c_str(), -1,
            &result[0], length, NULL, NULL) == 0)
        return value;
    result.resize(static_cast<size_t>(length - 1));
    return result;
}

static std::string SalamatrixFormatFileSystemColumnValue(
    const std::string& value, bool sizeColumn)
{
    if (!sizeColumn || value.empty())
        return value;
    char* end = NULL;
    const unsigned __int64 bytes = _strtoui64(value.c_str(), &end, 10);
    if (end == value.c_str() || end == NULL || *end != '\0')
        return value;
    if (SalamanderGeneral == NULL)
        return value;
    int sizeFormat = 2;
    int configType = 0;
    SalamanderGeneral->GetConfigParameter(
        SALCFG_SIZEFORMAT, &sizeFormat, sizeof(sizeFormat), &configType);
    int printMode = 0;
    if (sizeFormat == 0)
        printMode = 2;
    else if (sizeFormat == 1)
        printMode = 3;
    char formatted[200];
    const CQuadWord size(
        static_cast<DWORD>(bytes), static_cast<DWORD>(bytes >> 32));
    SalamanderGeneral->PrintDiskSize(formatted, size, printMode);
    return formatted;
}

static void WINAPI SalamatrixFileSystemColumnText()
{
    *SalamatrixFsTransferLen = 0;
    if (SalamatrixFsTransferFileData == NULL || *SalamatrixFsTransferFileData == NULL ||
        SalamatrixFsTransferIsDir == NULL || *SalamatrixFsTransferIsDir == 2 ||
        SalamatrixFsTransferActCustomData == NULL || *SalamatrixFsTransferActCustomData == 0)
        return;
    const SalamatrixFileSystemItemData* data =
        reinterpret_cast<const SalamatrixFileSystemItemData*>((*SalamatrixFsTransferFileData)->PluginData);
    const DWORD customData = *SalamatrixFsTransferActCustomData;
    const bool sizeColumn = (customData & SALAMATRIX_FS_SIZE_COLUMN) != 0;
    const bool dateTimeColumn =
        (customData & SALAMATRIX_FS_DATETIME_COLUMN) != 0;
    const bool sortKey = (customData & SALAMATRIX_FS_SORT_KEY) != 0;
    const size_t index = static_cast<size_t>(
        (customData & ~SALAMATRIX_FS_COLUMN_FLAGS) - 1);
    if (!IsValidSalamatrixFileSystemItemData(data) ||
        index >= data->Item.ColumnValues.size())
        return;
    const std::string value = dateTimeColumn && !sortKey
        ? SalamatrixFormatFileSystemDateTime(data->Item.ColumnValues[index])
        : SalamatrixFormatFileSystemColumnValue(
              data->Item.ColumnValues[index], sizeColumn);
    const size_t length = min(value.size(), static_cast<size_t>(TRANSFER_BUFFER_MAX));
    memcpy(SalamatrixFsTransferBuffer, value.data(), length);
    *SalamatrixFsTransferLen = static_cast<int>(length);
}

static const DWORD SALAMATRIX_FS_NAME_COLUMN_DETAILED = 0xFFFFFFFE;
static const DWORD SALAMATRIX_FS_NAME_COLUMN_COMPACT = 0xFFFFFFFF;

static void WINAPI SalamatrixFileSystemNameText()
{
    *SalamatrixFsTransferLen = 0;
    if (SalamatrixFsTransferFileData == NULL ||
        *SalamatrixFsTransferFileData == NULL ||
        SalamatrixFsTransferIsDir == NULL || *SalamatrixFsTransferIsDir == 2)
        return;
    const SalamatrixFileSystemItemData* data =
        reinterpret_cast<const SalamatrixFileSystemItemData*>(
            (*SalamatrixFsTransferFileData)->PluginData);
    if (!IsValidSalamatrixFileSystemItemData(data))
        return;
    const std::string& value =
        SalamatrixFsTransferActCustomData != NULL &&
                *SalamatrixFsTransferActCustomData == SALAMATRIX_FS_NAME_COLUMN_COMPACT &&
                !data->Item.CompactName.empty()
            ? data->Item.CompactName
            : data->Item.Name;
    const size_t length = min(
        value.size(), static_cast<size_t>(TRANSFER_BUFFER_MAX));
    memcpy(SalamatrixFsTransferBuffer, value.data(), length);
    *SalamatrixFsTransferLen = static_cast<int>(length);
}

class SalamatrixFileSystemPluginData : public CPluginDataInterfaceAbstract
{
private:
    HIMAGELIST Images;
    std::vector<CExtensionManifestFileSystem::Column> Columns;
    std::string DefaultFileIcon;
    std::string PackageId;
    std::string PackageName;
    std::string FileSystemId;

public:
    SalamatrixFileSystemPluginData(
        const std::vector<CExtensionManifestFileSystem::Column>& columns,
        const std::string& defaultFileIcon,
        const std::string& packageId,
        const std::string& packageName,
        const std::string& fileSystemId)
        : Images(NULL), Columns(columns), DefaultFileIcon(defaultFileIcon),
          PackageId(packageId), PackageName(packageName), FileSystemId(fileSystemId) {}
    virtual ~SalamatrixFileSystemPluginData()
    {
        if (Images != NULL)
            ImageList_Destroy(Images);
    }

    virtual BOOL WINAPI CallReleaseForFiles() { return TRUE; }
    virtual BOOL WINAPI CallReleaseForDirs() { return TRUE; }
    virtual void WINAPI ReleasePluginData(CFileData& file, BOOL isDir)
    {
        UNREFERENCED_PARAMETER(isDir);
        if (!IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(file.PluginData)))
        {
            file.PluginData = 0;
            return;
        }
        delete reinterpret_cast<SalamatrixFileSystemItemData*>(file.PluginData);
        file.PluginData = 0;
    }
    virtual void WINAPI GetFileDataForUpDir(const char* archivePath, CFileData& upDir)
    { UNREFERENCED_PARAMETER(archivePath); UNREFERENCED_PARAMETER(upDir); }
    virtual BOOL WINAPI GetFileDataForNewDir(const char* dirName, CFileData& dir)
    { UNREFERENCED_PARAMETER(dirName); UNREFERENCED_PARAMETER(dir); return TRUE; }
    virtual HIMAGELIST WINAPI GetSimplePluginIcons(int iconSize)
    {
        if (Images != NULL)
        {
            ImageList_Destroy(Images);
            Images = NULL;
        }
        const int size = SalamatrixIconSizeToPixels(iconSize);
        Images = ImageList_Create(size, size, ILC_COLOR32 | ILC_MASK, 1, 1);
        if (Images == NULL)
            return NULL;
        HICON icon = reinterpret_cast<HICON>(LoadImage(
            DLLInstance, MAKEINTRESOURCE(IDI_PLUGINICON), IMAGE_ICON,
            size, size, SalamanderGeneral->GetIconLRFlags()));
        if (icon != NULL)
        {
            ImageList_ReplaceIcon(Images, -1, icon);
            DestroyIcon(icon);
        }
        return Images;
    }
    virtual BOOL WINAPI HasSimplePluginIcon(CFileData& file, BOOL isDir)
    {
        UNREFERENCED_PARAMETER(isDir);
        const SalamatrixFileSystemItemData* data =
            reinterpret_cast<const SalamatrixFileSystemItemData*>(file.PluginData);
        return !IsValidSalamatrixFileSystemItemData(data) ||
               (data->Item.Icon.empty() && data->Item.IconDark.empty() &&
                data->Item.IconPng.empty() && data->Item.FileIcon.empty() &&
                DefaultFileIcon.empty());
    }
    virtual HICON WINAPI GetPluginIcon(
        const CFileData* file, int iconSize, BOOL& destroyIcon)
    {
        destroyIcon = TRUE;
        const int pixels = SalamatrixIconSizeToPixels(iconSize);
        const SalamatrixFileSystemItemData* data = file != NULL &&
            IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(file->PluginData))
            ? reinterpret_cast<const SalamatrixFileSystemItemData*>(file->PluginData)
            : NULL;
        if (data != NULL && SalamanderGUI != NULL)
        {
            const bool dark = DarkModeIsWindowsDarkSchemeSelected() &&
                              !data->Item.IconDark.empty();
            const std::string& preferred = dark
                ? data->Item.IconDark : data->Item.Icon;
            HICON icon = preferred.empty() ? NULL
                : SalamanderGUI->CreateSVGIcon(preferred.c_str(), pixels);
            if (icon == NULL && dark && !data->Item.Icon.empty())
                icon = SalamanderGUI->CreateSVGIcon(
                    data->Item.Icon.c_str(), pixels);
            if (icon != NULL)
                return icon;
        }
        HICON icon = data != NULL
            ? SalamatrixCreatePngIcon(data->Item.IconPng, iconSize) : NULL;
        if (icon != NULL)
            return icon;
        icon = data != NULL
            ? SalamatrixExtractFileIcon(data->Item.FileIcon, iconSize) : NULL;
        if (icon != NULL)
            return icon;
        icon = SalamatrixExtractFileIcon(DefaultFileIcon, iconSize);
        if (icon != NULL)
            return icon;
        return reinterpret_cast<HICON>(LoadImage(
            DLLInstance, MAKEINTRESOURCE(IDI_PLUGINICON), IMAGE_ICON,
            pixels, pixels, SalamanderGeneral->GetIconLRFlags()));
    }
    virtual int WINAPI CompareFilesFromFS(
        const CFileData* file1, const CFileData* file2)
    {
        const SalamatrixFileSystemItemData* data1 =
            reinterpret_cast<const SalamatrixFileSystemItemData*>(
                file1->PluginData);
        const SalamatrixFileSystemItemData* data2 =
            reinterpret_cast<const SalamatrixFileSystemItemData*>(
                file2->PluginData);
        if (IsValidSalamatrixFileSystemItemData(data1) &&
            IsValidSalamatrixFileSystemItemData(data2))
        {
            int result = lstrcmpiA(data1->Item.Id.c_str(), data2->Item.Id.c_str());
            return result != 0 ? result : strcmp(data1->Item.Id.c_str(), data2->Item.Id.c_str());
        }
        int result = lstrcmpiA(file1->Name, file2->Name);
        return result != 0 ? result : strcmp(file1->Name, file2->Name);
    }
    virtual void WINAPI SetupView(
        BOOL leftPanel, CSalamanderViewAbstract* view,
        const char* archivePath, const CFileData* upperDir)
    {
        UNREFERENCED_PARAMETER(archivePath);
        UNREFERENCED_PARAMETER(upperDir);
        const CFileData** fileData = NULL;
        int* isDir = NULL;
        char* buffer = NULL;
        int* length = NULL;
        DWORD* rowData = NULL;
        CPluginDataInterfaceAbstract** pluginData = NULL;
        DWORD* customData = NULL;
        view->GetTransferVariables(fileData, isDir, buffer, length, rowData, pluginData, customData);
        SalamatrixFsTransferFileData = fileData;
        SalamatrixFsTransferIsDir = isDir;
        SalamatrixFsTransferBuffer = buffer;
        SalamatrixFsTransferLen = length;
        SalamatrixFsTransferActCustomData = customData;
        view->SetPluginSimpleIconCallback(SalamatrixFileSystemSimpleIconIndex);
        CColumn* nameColumn = const_cast<CColumn*>(view->GetColumn(0));
        if (nameColumn != NULL)
        {
            nameColumn->GetText = SalamatrixFileSystemNameText;
            nameColumn->CustomData = view->GetViewMode() == VIEW_MODE_DETAILED
                                         ? SALAMATRIX_FS_NAME_COLUMN_DETAILED
                                         : SALAMATRIX_FS_NAME_COLUMN_COMPACT;
            nameColumn->ID = COLUMN_ID_CUSTOM;
            const int panelIndex = leftPanel ? 0 : 1;
            nameColumn->Width = static_cast<int>(InterlockedCompareExchange(
                &SalamatrixFsNameColumnWidth[panelIndex], 0, 0));
            nameColumn->FixedWidth = static_cast<unsigned>(InterlockedCompareExchange(
                &SalamatrixFsNameColumnFixed[panelIndex], 0, 0) != 0);
        }
        if (view->GetViewMode() == VIEW_MODE_DETAILED)
        {
            int insertAt = view->GetColumnsCount();
            for (size_t index = 0; index < Columns.size(); ++index)
            {
                CColumn column = {};
                StringCchCopyA(column.Name, _countof(column.Name), Columns[index].Name.c_str());
                StringCchCopyA(column.Description, _countof(column.Description), Columns[index].Description.c_str());
                column.GetText = SalamatrixFileSystemColumnText;
                std::string ownerKey = "extension:" + PackageId;
                std::string stableId = FileSystemId + "/" + Columns[index].Id;
                int catalogIndex = SalamanderGeneral->RegisterPanelColumnDefinition(
                    ownerKey.c_str(), PackageName.c_str(), stableId.c_str(),
                    Columns[index].Name.c_str(), Columns[index].Description.c_str());
                column.CustomData = static_cast<DWORD>(index + 1) |
                    (Columns[index].Size ? SALAMATRIX_FS_SIZE_COLUMN : 0) |
                    (Columns[index].DateTime ? SALAMATRIX_FS_DATETIME_COLUMN : 0) |
                    (catalogIndex >= 0
                         ? COLUMN_CONFIG_INDEX_FLAG |
                               (static_cast<DWORD>(catalogIndex + 1) << COLUMN_CONFIG_INDEX_SHIFT)
                         : 0);
                column.SupportSorting = 1;
                column.LeftAlignment = Columns[index].Numeric ? 0 : 1;
                column.ID = COLUMN_ID_CUSTOM;
                column.Width = Columns[index].Width;
                column.FixedWidth = 1;
                view->InsertColumn(insertAt++, &column);
            }
        }
    }
    virtual void WINAPI ColumnFixedWidthShouldChange(
        BOOL leftPanel, const CColumn* column, int newFixedWidth)
    {
        if (column != NULL &&
            column->CustomData == SALAMATRIX_FS_NAME_COLUMN_DETAILED)
            InterlockedExchange(&SalamatrixFsNameColumnFixed[leftPanel ? 0 : 1],
                                newFixedWidth != 0 ? 1 : 0);
    }
    virtual void WINAPI ColumnWidthWasChanged(
        BOOL leftPanel, const CColumn* column, int newWidth)
    {
        if (column != NULL &&
            column->CustomData == SALAMATRIX_FS_NAME_COLUMN_DETAILED &&
            newWidth >= 24)
            InterlockedExchange(&SalamatrixFsNameColumnWidth[leftPanel ? 0 : 1],
                                newWidth);
    }
    virtual BOOL WINAPI GetInfoLineContent(
        int panel, const CFileData* file, BOOL isDir, int selectedFiles,
        int selectedDirs, BOOL displaySize, const CQuadWord& selectedSize,
        char* buffer, DWORD* hotTexts, int& hotTextsCount)
    {
        UNREFERENCED_PARAMETER(panel);
        UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(selectedFiles);
        UNREFERENCED_PARAMETER(selectedDirs); UNREFERENCED_PARAMETER(displaySize);
        UNREFERENCED_PARAMETER(selectedSize); UNREFERENCED_PARAMETER(hotTexts);
        hotTextsCount = 0;
        if (buffer == NULL)
            return FALSE;
        buffer[0] = '\0';
        if (file == NULL || !IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(file->PluginData)))
            return FALSE;
        const SalamatrixFileSystemItemData* data =
            reinterpret_cast<const SalamatrixFileSystemItemData*>(file->PluginData);
        size_t used = 0;
        for (size_t index = 0;
             index < Columns.size() && index < data->Item.ColumnValues.size();
             ++index)
        {
            const std::string value = Columns[index].DateTime
                ? SalamatrixFormatFileSystemDateTime(
                      data->Item.ColumnValues[index])
                : SalamatrixFormatFileSystemColumnValue(
                      data->Item.ColumnValues[index], Columns[index].Size);
            if (value.empty())
                continue;
            const char* separator = used == 0 ? "" : "\n";
            const int written = _snprintf_s(
                buffer + used, 1000 - used, _TRUNCATE, "%s%s: %s",
                separator, Columns[index].Name.c_str(), value.c_str());
            if (written < 0)
            {
                buffer[999] = '\0';
                break;
            }
            used += static_cast<size_t>(written);
            if (used >= 999)
                break;
        }
        return buffer[0] != '\0';
    }
    virtual BOOL WINAPI CanBeCopiedToClipboard() { return FALSE; }
    virtual BOOL WINAPI GetByteSize(const CFileData* file, BOOL isDir, CQuadWord* size)
    { UNREFERENCED_PARAMETER(file); UNREFERENCED_PARAMETER(isDir); if (size) size->SetUI64(0); return FALSE; }
    virtual BOOL WINAPI GetLastWriteDate(const CFileData* file, BOOL isDir, SYSTEMTIME* date)
    { UNREFERENCED_PARAMETER(file); UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(date); return FALSE; }
    virtual BOOL WINAPI GetLastWriteTime(const CFileData* file, BOOL isDir, SYSTEMTIME* time)
    { UNREFERENCED_PARAMETER(file); UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(time); return FALSE; }
};

void ReleaseSalamatrixFileSystemPluginData(
    CPluginDataInterfaceAbstract* pluginData)
{
    delete static_cast<SalamatrixFileSystemPluginData*>(pluginData);
}

class PackageManager::OpenFileSystem : public CPluginFSInterfaceAbstract
{
private:
    enum RefreshThreadState
    {
        RefreshThreadIdle = 0,
        RefreshThreadRunningState = 1
    };

    PackageManager* Owner;
    std::string Path;
    volatile LONG RefreshPosted;
    volatile LONG RefreshRequested;
    volatile LONG RefreshThreadRunning;
    volatile LONG ShuttingDown;
    volatile LONG CloseState;
    HANDLE CloseCompleteEvent;
    volatile LONG PathGeneration;
    volatile LONG RefreshIntervalMs;
    volatile LONG RefreshDepth;
    std::vector<std::string> PeriodicRefreshPaths;
    HANDLE RefreshThread;
    CRITICAL_SECTION RefreshThreadLock;
    CRITICAL_SECTION CacheLock;
    std::vector<FileSystemItem> CachedItems;
    BOOL CacheReady;
    std::string RefreshPackageId;
    std::string RefreshFileSystemId;
    std::string RefreshPath;
    LONG RefreshGeneration;
    DWORD LastPartialPublishTick;
    size_t LastPartialPublishCount;
    BOOL ListingSnapshotComplete;
    BOOL LastListedSnapshotComplete;

    BOOL ShouldRefreshPeriodically()
    {
        if (InterlockedCompareExchange(&RefreshIntervalMs, 0, 0) <= 0)
            return FALSE;
        const size_t separator = Path.find('!');
        if (separator == std::string::npos)
            return FALSE;
        unsigned int depth = 0;
        for (size_t i = separator + 1; i < Path.size(); ++i)
            if (Path[i] == '\\' && i + 1 < Path.size())
                ++depth;
        if (depth < static_cast<unsigned int>(
                InterlockedCompareExchange(&RefreshDepth, 0, 0)))
            return FALSE;
        if (PeriodicRefreshPaths.empty())
            return TRUE;
        const size_t relativeSeparator = Path.find('\\', separator + 1);
        if (relativeSeparator == std::string::npos ||
            relativeSeparator + 1 >= Path.size())
            return FALSE;
        const char* relativePath = Path.c_str() + relativeSeparator + 1;
        for (size_t index = 0; index < PeriodicRefreshPaths.size(); ++index)
            if (_stricmp(relativePath, PeriodicRefreshPaths[index].c_str()) == 0)
                return TRUE;
        return FALSE;
    }

    static BOOL SameListing(
        const std::vector<FileSystemItem>& left,
        const std::vector<FileSystemItem>& right)
    {
        if (left.size() != right.size())
            return FALSE;
        for (size_t index = 0; index < left.size(); ++index)
        {
            if (left[index].Id != right[index].Id ||
                left[index].Name != right[index].Name ||
                left[index].Directory != right[index].Directory ||
                left[index].Enabled != right[index].Enabled ||
                left[index].Icon != right[index].Icon ||
                left[index].IconDark != right[index].IconDark ||
                left[index].IconPng != right[index].IconPng ||
                left[index].FileIcon != right[index].FileIcon ||
                left[index].CompactName != right[index].CompactName ||
                left[index].ColumnValues != right[index].ColumnValues)
                return FALSE;
        }
        return TRUE;
    }

#ifdef SALAMATRIX_HOST_SALLY
    static BOOL CALLBACK ApplySallyIncrementalThunk(void* context)
    {
        OpenFileSystem* fileSystem = static_cast<OpenFileSystem*>(context);
        return fileSystem != NULL ? fileSystem->ApplySallyIncrementalRefresh() : FALSE;
    }

    BOOL ApplySallyIncrementalRefresh()
    {
        if (IsShuttingDown() || SalamanderGeneral == NULL)
            return FALSE;
        int panel = 0;
        if (!SalamanderGeneral->GetPanelWithPluginFS(this, panel))
            return FALSE;

        std::vector<FileSystemItem> desired;
        std::string packageId;
        std::string fileSystemId;
        BOOL listingComplete = TRUE;
        if (Path.empty())
        {
            if (Owner != NULL)
                Owner->ReevaluateRuntimeUsability();
            for (size_t p = 0; Owner != NULL && p < Owner->Packages.size(); ++p)
            {
                Package* package = Owner->Packages[p];
                if (package == NULL || !package->RuntimeUsable)
                    continue;
                for (size_t f = 0; f < package->Manifest.FileSystems.size(); ++f)
                {
                    const CExtensionManifestFileSystem& fs = package->Manifest.FileSystems[f];
                    FileSystemItem item;
                    item.Id = package->Id + "!" + fs.Id;
                    item.Name = fs.Name;
                    item.Directory = true;
                    desired.push_back(item);
                    if (packageId.empty())
                    {
                        packageId = package->Id;
                        fileSystemId = fs.Id;
                    }
                }
            }
        }
        else if (!SplitProvider(&packageId, &fileSystemId))
            return FALSE;
        else
        {
            EnterCriticalSection(&CacheLock);
            const BOOL cacheReady = CacheReady;
            listingComplete = cacheReady && ListingSnapshotComplete;
            if (cacheReady)
                desired = CachedItems;
            LeaveCriticalSection(&CacheLock);
            if (!cacheReady)
                return FALSE;
        }

        std::map<std::string, DWORD_PTR> liveById;
        int index = 0;
        for (;;)
        {
            BOOL isDir = FALSE;
            const CFileData* file = SalamanderGeneral->GetPanelItem(panel, &index, &isDir);
            if (file == NULL)
                break;
            SalamatrixFileSystemItemData* data =
                reinterpret_cast<SalamatrixFileSystemItemData*>(file->PluginData);
            if (!IsValidSalamatrixFileSystemItemData(data) || data->Item.Id.empty())
                continue;
            liveById[data->Item.Id] = file->PluginData;
            UNREFERENCED_PARAMETER(isDir);
        }
        if (liveById.size() != desired.size())
            return FALSE;
        for (size_t itemIndex = 0; itemIndex < desired.size(); ++itemIndex)
            if (liveById.find(desired[itemIndex].Id) == liveById.end())
                return FALSE;

        std::vector<SalamatrixSallyIncrementalItem> items(desired.size());
        std::vector<SalamatrixFileSystemItemData*> created;
        for (size_t itemIndex = 0; itemIndex < desired.size(); ++itemIndex)
        {
            FileSystemItem item = desired[itemIndex];
            DWORD_PTR pluginData = 0;
            std::map<std::string, DWORD_PTR>::iterator found = liveById.find(item.Id);
            if (found != liveById.end())
            {
                pluginData = found->second;
                SalamatrixFileSystemItemData* data =
                    reinterpret_cast<SalamatrixFileSystemItemData*>(pluginData);
                if (IsValidSalamatrixFileSystemItemData(data))
                    data->Item = item;
            }
            else
            {
                std::string itemPackageId = packageId;
                std::string itemFileSystemId = fileSystemId;
                const size_t bang = item.Id.find('!');
                if (Path.empty() && bang != std::string::npos)
                {
                    itemPackageId = item.Id.substr(0, bang);
                    itemFileSystemId = item.Id.substr(bang + 1);
                }
#ifdef new
#undef new
#define RESTORE_SALAMATRIX_INCREMENTAL_ITEM_DEBUG_NEW_MACRO
#endif
                SalamatrixFileSystemItemData* data =
                    new (std::nothrow) SalamatrixFileSystemItemData();
#ifdef RESTORE_SALAMATRIX_INCREMENTAL_ITEM_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_SALAMATRIX_INCREMENTAL_ITEM_DEBUG_NEW_MACRO
#endif
                if (data == NULL)
                {
                    for (size_t createdIndex = 0; createdIndex < created.size(); ++createdIndex)
                        delete created[createdIndex];
                    return FALSE;
                }
                data->Item = item;
                data->PackageId = itemPackageId;
                data->FileSystemId = itemFileSystemId;
                pluginData = reinterpret_cast<DWORD_PTR>(data);
                created.push_back(data);
            }
            items[itemIndex].Id = desired[itemIndex].Id.c_str();
            items[itemIndex].Name = desired[itemIndex].Name.c_str();
            items[itemIndex].Directory = item.Directory ? TRUE : FALSE;
            items[itemIndex].Attr = item.Directory ? FILE_ATTRIBUTE_DIRECTORY : 0;
            items[itemIndex].PluginData = pluginData;
        }

        LastListedSnapshotComplete = listingComplete;
        const BOOL applied = SalamatrixSallyApplyIncrementalListing(
            this,
            items.empty() ? NULL : &items[0],
            static_cast<int>(items.size()),
            listingComplete);
        if (!applied)
        {
            for (size_t createdIndex = 0; createdIndex < created.size(); ++createdIndex)
            {
                BOOL attached = FALSE;
                int liveIndex = 0;
                for (;;)
                {
                    BOOL isDir = FALSE;
                    const CFileData* file =
                        SalamanderGeneral->GetPanelItem(panel, &liveIndex, &isDir);
                    if (file == NULL)
                        break;
                    if (file->PluginData == reinterpret_cast<DWORD_PTR>(created[createdIndex]))
                    {
                        attached = TRUE;
                        break;
                    }
                }
                if (!attached)
                    delete created[createdIndex];
            }
        }
        return applied;
    }

    BOOL TrySallyIncrementalRefresh()
    {
        if (SalamanderGeneral == NULL)
            return FALSE;
        return SalamanderGeneral->InvokeOnMainThread(
            ApplySallyIncrementalThunk, this, 30000);
    }
#endif

    void PostPanelRefresh(BOOL force = FALSE)
    {
        if (force)
            InterlockedExchange(&RefreshPosted, 0);
        if (InterlockedCompareExchange(&RefreshPosted, 1, 0) == 0)
        {
#ifdef SALAMATRIX_HOST_SALLY
            if (TrySallyIncrementalRefresh())
            {
                InterlockedExchange(&RefreshPosted, 0);
                return;
            }
#endif
            SalamanderGeneral->PostRefreshPanelFS(this);
        }
    }

    static void PublishPartialThunk(void* packagePointer)
    {
        Package* package = static_cast<Package*>(packagePointer);
        if (package == NULL || package->PartialListingView == NULL)
            return;
        static_cast<OpenFileSystem*>(package->PartialListingView)->
            PublishPartialListing(package);
    }

    void PublishPartialListing(Package* package)
    {
        if (package == NULL ||
            RefreshGeneration != InterlockedCompareExchange(&PathGeneration, 0, 0) ||
            InterlockedCompareExchange(&ShuttingDown, 0, 0) != 0)
            return;
        const size_t count = package->PendingFileSystemItems.size();
        if (count == 0 || count < LastPartialPublishCount)
            return;
        std::vector<FileSystemItem> published;
        published.reserve(count);
        for (size_t index = 0; index < count; ++index)
        {
            FileSystemItem item = package->PendingFileSystemItems[index];
            std::wstring relative;
            if (!item.Icon.empty() && PackageManager::ToWide(item.Icon, &relative))
                PackageManager::ToUtf8(package->Directory + L"\\" + relative, &item.Icon);
            if (!item.IconDark.empty() && PackageManager::ToWide(item.IconDark, &relative))
                PackageManager::ToUtf8(package->Directory + L"\\" + relative, &item.IconDark);
            published.push_back(item);
        }
        const DWORD now = GetTickCount();
        const DWORD elapsed = now - LastPartialPublishTick;
        const BOOL refreshWaiting =
            InterlockedCompareExchange(&RefreshPosted, 0, 0) != 0;
        const BOOL forceFollowUp = refreshWaiting &&
            LastPartialPublishCount != 0 &&
            (elapsed >= 400 || count >= LastPartialPublishCount + 128);
        const BOOL due = LastPartialPublishCount == 0 ||
            forceFollowUp || !refreshWaiting;
        BOOL shouldPost = FALSE;
        EnterCriticalSection(&CacheLock);
        if (RefreshGeneration == InterlockedCompareExchange(&PathGeneration, 0, 0) &&
            InterlockedCompareExchange(&ShuttingDown, 0, 0) == 0)
        {
            CachedItems.swap(published);
            ListingSnapshotComplete = FALSE;
            // publishes each accepted batch
            CacheReady = TRUE;
            if (due)
            {
                LastPartialPublishTick = now;
                LastPartialPublishCount = count;
                shouldPost = TRUE;
            }
        }
        LeaveCriticalSection(&CacheLock);
        if (shouldPost)
            PostPanelRefresh(forceFollowUp);
    }

    void ClearCacheForPathChange()
    {
        EnterCriticalSection(&CacheLock);
        CachedItems.clear();
        CacheReady = FALSE;
        ListingSnapshotComplete = FALSE;
        LeaveCriticalSection(&CacheLock);
        InterlockedIncrement(&PathGeneration);
        InterlockedExchange(&RefreshRequested, 1);
    }

    static DWORD WINAPI RefreshThreadProc(void* context)
    {
        OpenFileSystem* fileSystem = static_cast<OpenFileSystem*>(context);
        if (fileSystem != NULL)
            fileSystem->RefreshInBackground();
        return 0;
    }

    void RefreshInBackground()
    {
        BOOL previousComplete = TRUE;
        EnterCriticalSection(&CacheLock);
        previousComplete = ListingSnapshotComplete;
        ListingSnapshotComplete = FALSE;
        LeaveCriticalSection(&CacheLock);
        std::vector<FileSystemItem> items;
        std::vector<FileSystemItem> previousItems;
        unsigned int interval = static_cast<unsigned int>(
            InterlockedCompareExchange(&RefreshIntervalMs, 0, 0));
        EnterCriticalSection(&CacheLock);
        previousItems = CachedItems;
        LeaveCriticalSection(&CacheLock);
        const BOOL succeeded = Owner->ListFileSystem(
            RefreshPackageId, RefreshFileSystemId,
            Invocation("list", RefreshPackageId, RefreshFileSystemId, NULL,
                       NULL, RefreshPath.c_str()).c_str(),
            &items, &interval, &OpenFileSystem::PublishPartialThunk, this);
        const BOOL currentPath =
            RefreshGeneration == InterlockedCompareExchange(&PathGeneration, 0, 0);
        BOOL listingChanged = TRUE;
        EnterCriticalSection(&CacheLock);
        if (currentPath &&
            InterlockedCompareExchange(&ShuttingDown, 0, 0) == 0)
        {
            // A failed handler must still mark the cache ready, or the panel
            // asks for the same listing again. Rows already published stay.
            if (succeeded || !CacheReady)
                CachedItems.clear();
            if (succeeded)
                CachedItems.swap(items);
            if (succeeded || !CacheReady)
                CacheReady = TRUE;
            if (succeeded)
                ListingSnapshotComplete = TRUE;
            else if (LastPartialPublishCount == 0)
                ListingSnapshotComplete = previousComplete;
            if (succeeded)
                InterlockedExchange(&RefreshIntervalMs, static_cast<LONG>(interval));
            listingChanged = !succeeded || !previousComplete ||
                !SameListing(previousItems, CachedItems);
        }
        LeaveCriticalSection(&CacheLock);
        // Keep the activity state running through the final object access.
        // RefreshThread itself remains the authoritative lifetime handle.
        if (InterlockedCompareExchange(&ShuttingDown, 0, 0) == 0 && listingChanged)
            PostPanelRefresh(TRUE);
        InterlockedCompareExchange(
            &RefreshThreadRunning,
            RefreshThreadIdle, RefreshThreadRunningState);
    }

    BOOL StartBackgroundRefresh(
        const std::string& packageId, const std::string& fileSystemId)
    {
        if (InterlockedCompareExchange(&ShuttingDown, 0, 0) != 0)
            return FALSE;

        EnterCriticalSection(&RefreshThreadLock);
        if (InterlockedCompareExchange(&ShuttingDown, 0, 0) != 0)
        {
            LeaveCriticalSection(&RefreshThreadLock);
            return FALSE;
        }

        if (RefreshThread != NULL)
        {
            if (WaitForSingleObject(RefreshThread, 0) != WAIT_OBJECT_0)
            {
                LeaveCriticalSection(&RefreshThreadLock);
                return FALSE;
            }
            CloseHandle(RefreshThread);
            RefreshThread = NULL;
        }

        RefreshPackageId = packageId;
        RefreshFileSystemId = fileSystemId;
        RefreshPath = Path;
        RefreshGeneration = InterlockedCompareExchange(&PathGeneration, 0, 0);
        LastPartialPublishTick = 0;
        LastPartialPublishCount = 0;
        RefreshThread = CreateThread(
            NULL, 0, RefreshThreadProc, this, CREATE_SUSPENDED, NULL);
        if (RefreshThread == NULL)
        {
            LeaveCriticalSection(&RefreshThreadLock);
            return FALSE;
        }
        InterlockedExchange(&RefreshThreadRunning, RefreshThreadRunningState);
        if (ResumeThread(RefreshThread) == static_cast<DWORD>(-1))
        {
            CloseHandle(RefreshThread);
            RefreshThread = NULL;
            InterlockedExchange(&RefreshThreadRunning, RefreshThreadIdle);
            LeaveCriticalSection(&RefreshThreadLock);
            return FALSE;
        }
        LeaveCriticalSection(&RefreshThreadLock);
        return TRUE;
    }

    BOOL SplitProvider(std::string* packageId, std::string* fileSystemId) const
    {
        const size_t separator = Path.find('!');
        if (separator == std::string::npos || separator == 0 ||
            separator + 1 >= Path.size())
            return FALSE;
        *packageId = Path.substr(0, separator);
        const size_t pathSeparator = Path.find_first_of("\\/", separator + 1);
        *fileSystemId = Path.substr(
            separator + 1,
            pathSeparator == std::string::npos
                ? std::string::npos : pathSeparator - separator - 1);
        return TRUE;
    }

    static BOOL NormalizeUserPart(const char* userPart, std::string* normalized)
    {
        normalized->clear();
        const std::string input = userPart != NULL ? userPart : "";
        std::vector<std::string> components;
        size_t start = 0;
        while (start <= input.size())
        {
            const size_t end = input.find_first_of("\\/", start);
            const std::string component = input.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            if (!component.empty() && component != ".")
            {
                if (component == "..")
                {
                    if (!components.empty())
                        components.pop_back();
                }
                else
                    components.push_back(component);
            }
            if (end == std::string::npos)
                break;
            start = end + 1;
        }
        for (size_t index = 0; index < components.size(); ++index)
        {
            if (index != 0)
                *normalized += "\\";
            *normalized += components[index];
        }
        return TRUE;
    }

    static std::string Invocation(
        const char* operation, const std::string& packageId,
        const std::string& fileSystemId,
        const SalamatrixFileSystemItemData* data,
        const char* actionId = NULL,
        const char* path = NULL,
        HWND parentWindow = NULL,
        int panel = -1)
    {
        std::string result = std::string("{\"role\":\"fileSystem\",\"operation\":\"") +
            JsonEscape(operation) + "\",\"packageId\":\"" + JsonEscape(packageId.c_str()) +
            "\",\"fileSystemId\":\"" + JsonEscape(fileSystemId.c_str()) + "\"";
        if (actionId != NULL)
            result += std::string(",\"actionId\":\"") + JsonEscape(actionId) + "\"";
        if (path != NULL)
            result += std::string(",\"path\":\"") + JsonEscape(path) + "\"";
        if (parentWindow != NULL)
            result += std::string(",\"parentWindow\":\"") +
                std::to_string(static_cast<unsigned long long>(
                    reinterpret_cast<ULONG_PTR>(parentWindow))) + "\"";
        if (panel == PANEL_LEFT || panel == PANEL_RIGHT)
            result += std::string(",\"panelSide\":\"") +
                (panel == PANEL_RIGHT ? "right" : "left") + "\"";
        if (data != NULL)
            result += std::string(",\"item\":{\"id\":\"") + JsonEscape(data->Item.Id.c_str()) +
                "\",\"name\":\"" + JsonEscape(data->Item.Name.c_str()) +
                "\",\"directory\":" + (data->Item.Directory ? "true" : "false") + "}";
        result += "}";
        return result;
    }

    static void AppendPanelNavigation(
        std::string* invocation, int panel,
        const SalamatrixFileSystemItemData* selectedData)
    {
        if (invocation == NULL || selectedData == NULL ||
            SalamanderGeneral == NULL || invocation->empty() ||
            invocation->back() != '}')
            return;
        std::vector<std::string> itemIds;
        int selectedIndex = -1;
        int enumeration = 0;
        BOOL isDir = FALSE;
        const CFileData* item = NULL;
        while ((item = SalamanderGeneral->GetPanelItem(
                    panel, &enumeration, &isDir)) != NULL)
        {
            if (isDir || !IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(item->PluginData)))
                continue;
            SalamatrixFileSystemItemData* data =
                reinterpret_cast<SalamatrixFileSystemItemData*>(item->PluginData);
            if (data->PackageId != selectedData->PackageId ||
                data->FileSystemId != selectedData->FileSystemId)
                continue;
            if (data->Item.Id == selectedData->Item.Id)
                selectedIndex = static_cast<int>(itemIds.size());
            itemIds.push_back(data->Item.Id);
        }
        if (selectedIndex < 0 || itemIds.empty())
            return;
        // Invocation JSON is passed to one-shot workers on their command line.
        // A complete Event Viewer panel can contain hundreds of long base64
        // identities and exceed CreateProcessW's command-line limit. Keep a
        // useful ordered window around the selected item instead.
        const size_t maxNavigationItems = 64;
        size_t firstItem = 0;
        if (itemIds.size() > maxNavigationItems)
        {
            const size_t halfWindow = maxNavigationItems / 2;
            firstItem = static_cast<size_t>(selectedIndex) > halfWindow
                ? static_cast<size_t>(selectedIndex) - halfWindow : 0;
            if (firstItem + maxNavigationItems > itemIds.size())
                firstItem = itemIds.size() - maxNavigationItems;
        }
        const size_t lastItem = (std::min)(
            itemIds.size(), firstItem + maxNavigationItems);
        selectedIndex -= static_cast<int>(firstItem);
        invocation->pop_back();
        *invocation += ",\"panelItemIndex\":" +
            std::to_string(selectedIndex) + ",\"panelItemIds\":[";
        for (size_t index = firstItem; index < lastItem; ++index)
        {
            if (index != firstItem)
                *invocation += ",";
            *invocation += "\"" + JsonEscape(itemIds[index].c_str()) + "\"";
        }
        *invocation += "]}";
    }

    BOOL AddItem(
        CSalamanderDirectoryAbstract* dir,
        CPluginDataInterfaceAbstract* pluginData,
        const FileSystemItem& item,
        const std::string& packageId,
        const std::string& fileSystemId)
    {
        CFileData file;
        memset(&file, 0, sizeof(file));
        file.Name = SalamanderGeneral->DupStr(item.Name.c_str());
        if (file.Name == NULL)
            return FALSE;
        file.NameLen = static_cast<int>(strlen(file.Name));
        char* extension = strrchr(file.Name, '.');
        file.Ext = extension != NULL ? extension + 1 : file.Name + file.NameLen;
        file.Attr = item.Directory ? FILE_ATTRIBUTE_DIRECTORY : 0;
#ifdef new
#undef new
#define RESTORE_SALAMATRIX_FS_ITEM_DEBUG_NEW_MACRO
#endif
        SalamatrixFileSystemItemData* data =
            new (std::nothrow) SalamatrixFileSystemItemData();
#ifdef RESTORE_SALAMATRIX_FS_ITEM_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_SALAMATRIX_FS_ITEM_DEBUG_NEW_MACRO
#endif
        if (data == NULL)
        {
            SalamanderGeneral->Free(file.Name);
            return FALSE;
        }
        data->Item = item;
        data->PackageId = packageId;
        data->FileSystemId = fileSystemId;
        file.PluginData = reinterpret_cast<DWORD_PTR>(data);
        const BOOL added = item.Directory
            ? dir->AddDir(NULL, file, pluginData)
            : dir->AddFile(NULL, file, pluginData);
        if (!added)
        {
            delete data;
            SalamanderGeneral->Free(file.Name);
        }
        return added;
    }

public:
    explicit OpenFileSystem(PackageManager* owner)
        : Owner(owner), RefreshPosted(0), RefreshRequested(1),
          RefreshThreadRunning(0), ShuttingDown(0), CloseState(0),
          CloseCompleteEvent(CreateEvent(NULL, TRUE, FALSE, NULL)),
          PathGeneration(0), RefreshIntervalMs(3000), RefreshDepth(0),
          RefreshThread(NULL), CacheReady(FALSE), RefreshGeneration(0),
          LastPartialPublishTick(0), LastPartialPublishCount(0),
          ListingSnapshotComplete(TRUE), LastListedSnapshotComplete(TRUE)
    {
        InitializeCriticalSection(&RefreshThreadLock);
        InitializeCriticalSection(&CacheLock);
    }

    virtual ~OpenFileSystem()
    {
        Close();
        if (CloseCompleteEvent != NULL)
            CloseHandle(CloseCompleteEvent);
        DeleteCriticalSection(&CacheLock);
        DeleteCriticalSection(&RefreshThreadLock);
    }

    void RequestHostPanelRefresh()
    {
        PostPanelRefresh(TRUE);
    }

    void Close()
    {
        InterlockedExchange(&ShuttingDown, 1);
        if (InterlockedCompareExchange(&CloseState, 1, 0) != 0)
        {
            if (CloseCompleteEvent != NULL)
                Runtime::WaitForThreadWithSentMessageDispatch(
                    CloseCompleteEvent,
                    SalamanderGeneral != NULL
                        ? SalamanderGeneral->GetMainWindowHWND() : NULL);
            return;
        }
        // Serialize with worker creation/publication. Once this lock is held,
        // RefreshThread is either NULL or an authoritative join handle for the
        // only worker that can still access this object.
        EnterCriticalSection(&RefreshThreadLock);
        HANDLE refreshThread = RefreshThread;
        RefreshThread = NULL;
        LeaveCriticalSection(&RefreshThreadLock);
        if (refreshThread != NULL)
        {
            Runtime::WaitForThreadWithSentMessageDispatch(
                refreshThread,
                SalamanderGeneral != NULL
                    ? SalamanderGeneral->GetMainWindowHWND() : NULL);
            CloseHandle(refreshThread);
        }
        InterlockedExchange(&CloseState, 2);
        if (CloseCompleteEvent != NULL)
            SetEvent(CloseCompleteEvent);
    }

    BOOL IsInitialized() const { return CloseCompleteEvent != NULL; }

    BOOL IsShuttingDown() const
    {
        return InterlockedCompareExchange(
            const_cast<volatile LONG*>(&ShuttingDown), 0, 0) != 0;
    }
    void RequestDataRefresh()
    {
        InterlockedExchange(&RefreshRequested, 1);
        PostPanelRefresh();
    }

    BOOL IsRoot() const { return !IsShuttingDown() && Path.empty() ? TRUE : FALSE; }
    const std::string& GetPath() const { return Path; }
    std::string GetParentPath() const
    {
        const size_t separator = Path.find_last_of("\\/");
        return separator == std::string::npos
            ? std::string() : Path.substr(0, separator);
    }

    BOOL ExecuteDefault(const CFileData& file, int panel)
    {
        SalamatrixFileSystemItemData* data =
            reinterpret_cast<SalamatrixFileSystemItemData*>(file.PluginData);
        if (!IsValidSalamatrixFileSystemItemData(data) || !data->Item.Enabled)
            return FALSE;
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            Package* package = Owner->Packages[p];
            if (_stricmp(package->Id.c_str(), data->PackageId.c_str()) != 0)
                continue;
            for (size_t f = 0; f < package->Manifest.FileSystems.size(); ++f)
            {
                const CExtensionManifestFileSystem& fs = package->Manifest.FileSystems[f];
                if (_stricmp(fs.Id.c_str(), data->FileSystemId.c_str()) != 0)
                    continue;
                const CExtensionManifestFileSystem::Action* selected = NULL;
                for (size_t a = 0; a < fs.Actions.size(); ++a)
                    if (!fs.Actions[a].Separator && fs.Actions[a].Default &&
                        (fs.Actions[a].ItemIdPrefix.empty() ||
                         data->Item.Id.compare(0, fs.Actions[a].ItemIdPrefix.size(),
                                               fs.Actions[a].ItemIdPrefix) == 0))
                    { selected = &fs.Actions[a]; break; }
                const std::string actionId = selected != NULL ? selected->Id : "open";
                std::string invocation = Invocation(
                    "action", data->PackageId, data->FileSystemId,
                    data, actionId.c_str(), NULL,
                    SalamanderGeneral != NULL
                        ? SalamanderGeneral->GetMainWindowHWND() : NULL,
                    panel);
                AppendPanelNavigation(&invocation, panel, data);
                const BOOL executed = Owner->ExecuteFileSystemAction(
                    data->PackageId, data->FileSystemId,
                    actionId, invocation.c_str());
                if (executed && selected != NULL && selected->Refresh)
                    RequestDataRefresh();
                return executed;
            }
        }
        return FALSE;
    }

    virtual BOOL WINAPI GetCurrentPath(char* userPart)
    {
        if (IsShuttingDown()) return FALSE; StringCchCopyA(userPart, MAX_PATH, Path.c_str()); return TRUE; }
    virtual BOOL WINAPI GetFullName(CFileData& file, int isDir, char* buf, int bufSize)
    {
        if (IsShuttingDown()) return FALSE;
        UNREFERENCED_PARAMETER(isDir);
        const std::string full = Path.empty() ? file.Name : Path + "\\" + file.Name;
        return SUCCEEDED(StringCchCopyA(buf, bufSize, full.c_str()));
    }
    virtual BOOL WINAPI GetFullFSPath(HWND parent, const char* fsName, char* path, int pathSize, BOOL& success)
    {
        if (IsShuttingDown()) { success = FALSE; return FALSE; }
        UNREFERENCED_PARAMETER(parent);
        const std::string full = std::string(fsName) + ":" + Path;
        success = SUCCEEDED(StringCchCopyA(path, pathSize, full.c_str()));
        return TRUE;
    }
    virtual BOOL WINAPI GetRootPath(char* userPart) { userPart[0] = '\0'; return TRUE; }
    virtual BOOL WINAPI IsCurrentPath(int currentFSNameIndex, int fsNameIndex, const char* userPart)
    { if (IsShuttingDown()) return FALSE; UNREFERENCED_PARAMETER(currentFSNameIndex); UNREFERENCED_PARAMETER(fsNameIndex); return _stricmp(Path.c_str(), userPart ? userPart : "") == 0; }
    virtual BOOL WINAPI IsOurPath(int currentFSNameIndex, int fsNameIndex, const char* userPart)
    { UNREFERENCED_PARAMETER(currentFSNameIndex); UNREFERENCED_PARAMETER(fsNameIndex); UNREFERENCED_PARAMETER(userPart); return TRUE; }
    virtual BOOL WINAPI ChangePath(int currentFSNameIndex, char* fsName, int fsNameIndex, const char* userPart, char* cutFileName, BOOL* pathWasCut, BOOL forceRefresh, int mode)
    {
        if (IsShuttingDown()) return FALSE;
        UNREFERENCED_PARAMETER(currentFSNameIndex); UNREFERENCED_PARAMETER(fsName);
        UNREFERENCED_PARAMETER(fsNameIndex); UNREFERENCED_PARAMETER(forceRefresh);
        UNREFERENCED_PARAMETER(mode);
        if (cutFileName != NULL) cutFileName[0] = '\0';
        if (pathWasCut != NULL) *pathWasCut = FALSE;
        std::string requested;
        NormalizeUserPart(userPart, &requested);
        if (requested.empty())
        {
            if (!Path.empty())
                ClearCacheForPathChange();
            Path.clear();
            return TRUE;
        }
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
            for (size_t f = 0; f < Owner->Packages[p]->Manifest.FileSystems.size(); ++f)
            {
                const std::string provider = Owner->Packages[p]->Id + "!" +
                    Owner->Packages[p]->Manifest.FileSystems[f].Id;
                if (_stricmp(requested.c_str(), provider.c_str()) == 0 ||
                    (requested.size() > provider.size() &&
                     requested[provider.size()] == '\\' &&
                     _strnicmp(requested.c_str(), provider.c_str(), provider.size()) == 0))
                {
                    if (_stricmp(Path.c_str(), requested.c_str()) != 0)
                        ClearCacheForPathChange();
                    Path = requested;
                    return TRUE;
                }
            }
        return FALSE;
    }
    virtual BOOL WINAPI ListCurrentPath(CSalamanderDirectoryAbstract* dir, CPluginDataInterfaceAbstract*& pluginData, int& iconsType, BOOL forceRefresh)
    {
        if (IsShuttingDown()) return FALSE;
        const BOOL selfPostedRefresh =
            InterlockedCompareExchange(&RefreshPosted, 0, 0) != 0;
        if (forceRefresh && !selfPostedRefresh)
            InterlockedExchange(&RefreshRequested, 1);
        InterlockedExchange(&RefreshPosted, 0);
        std::string packageId, fileSystemId;
        std::vector<CExtensionManifestFileSystem::Column> columns;
        std::vector<CExtensionManifestFileSystem::RootItem> rootItems;
        std::string defaultFileIcon;
        std::string packageName;
        std::wstring packageDirectory;
        if (!Path.empty())
        {
            if (!SplitProvider(&packageId, &fileSystemId))
                return FALSE;
            for (size_t p = 0; p < Owner->Packages.size(); ++p)
                if (_stricmp(Owner->Packages[p]->Id.c_str(), packageId.c_str()) == 0)
                    for (size_t f = 0; f < Owner->Packages[p]->Manifest.FileSystems.size(); ++f)
                        if (_stricmp(Owner->Packages[p]->Manifest.FileSystems[f].Id.c_str(), fileSystemId.c_str()) == 0)
                        {
                            const CExtensionManifestFileSystem& fileSystem =
                                Owner->Packages[p]->Manifest.FileSystems[f];
                            columns = fileSystem.Columns;
                            packageName = Owner->Packages[p]->Manifest.Name;
                            rootItems = fileSystem.RootItems;
                            packageDirectory = Owner->Packages[p]->Directory;
                            InterlockedExchange(&RefreshDepth,
                                static_cast<LONG>(fileSystem.RefreshDepth));
                            PeriodicRefreshPaths = fileSystem.RefreshPaths;
                            std::wstring relative;
                            if (!fileSystem.DefaultFileIcon.empty() &&
                                PackageManager::ToWide(fileSystem.DefaultFileIcon, &relative))
                            {
                                PackageManager::ToUtf8(
                                    Owner->Packages[p]->Directory + L"\\" + relative,
                                    &defaultFileIcon);
                            }
                        }
        }
#ifdef new
#undef new
#define RESTORE_SALAMATRIX_FS_PLUGIN_DATA_DEBUG_NEW_MACRO
#endif
        pluginData = new (std::nothrow) SalamatrixFileSystemPluginData(
            columns, defaultFileIcon, packageId, packageName, fileSystemId);
#ifdef RESTORE_SALAMATRIX_FS_PLUGIN_DATA_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_SALAMATRIX_FS_PLUGIN_DATA_DEBUG_NEW_MACRO
#endif
        if (pluginData == NULL) return FALSE;
        iconsType = pitFromPlugin;
        dir->SetValidData(VALID_DATA_NONE);
        if (!Path.empty())
        {
            CFileData up;
            memset(&up, 0, sizeof(up));
            up.Name = SalamanderGeneral->DupStr("..");
            if (up.Name == NULL)
                return FALSE;
            up.NameLen = 2;
            up.Ext = up.Name + up.NameLen;
            up.Attr = FILE_ATTRIBUTE_DIRECTORY;
            if (!dir->AddDir(NULL, up, NULL))
            {
                SalamanderGeneral->Free(up.Name);
                return FALSE;
            }
        }
        if (Path.empty())
        {
            if (Owner != NULL)
                Owner->ReevaluateRuntimeUsability();
            for (size_t p = 0; p < Owner->Packages.size(); ++p)
            {
                Package* package = Owner->Packages[p];
                if (package == NULL || !package->RuntimeUsable) continue;
                for (size_t f = 0; f < package->Manifest.FileSystems.size(); ++f)
                {
                    const CExtensionManifestFileSystem& fs = package->Manifest.FileSystems[f];
                    FileSystemItem item;
                    item.Id = package->Id + "!" + fs.Id;
                    item.Name = fs.Name;
                    item.Directory = true;
                    std::wstring relative;
                    if (!fs.Icon.empty() && PackageManager::ToWide(fs.Icon, &relative))
                        PackageManager::ToUtf8(package->Directory + L"\\" + relative, &item.Icon);
                    if (!fs.IconDark.empty() && PackageManager::ToWide(fs.IconDark, &relative))
                        PackageManager::ToUtf8(package->Directory + L"\\" + relative, &item.IconDark);
                    if (!AddItem(dir, pluginData, item, package->Id, fs.Id)) return FALSE;
                }
            }
            LastListedSnapshotComplete = TRUE;
            return TRUE;
        }
        const std::string provider = packageId + "!" + fileSystemId;
        if (_stricmp(Path.c_str(), provider.c_str()) == 0 && !rootItems.empty())
        {
            for (size_t index = 0; index < rootItems.size(); ++index)
            {
                FileSystemItem item;
                item.Id = rootItems[index].Id;
                item.Name = rootItems[index].Name;
                item.Directory = true;
                std::wstring relative;
                if (!rootItems[index].Icon.empty() &&
                    PackageManager::ToWide(rootItems[index].Icon, &relative))
                    PackageManager::ToUtf8(packageDirectory + L"\\" + relative, &item.Icon);
                if (!rootItems[index].IconDark.empty() &&
                    PackageManager::ToWide(rootItems[index].IconDark, &relative))
                    PackageManager::ToUtf8(packageDirectory + L"\\" + relative, &item.IconDark);
                if (!AddItem(dir, pluginData, item, packageId, fileSystemId))
                    return FALSE;
            }
            LastListedSnapshotComplete = TRUE;
            return TRUE;
        }
        std::vector<FileSystemItem> items;
        BOOL cacheReady = FALSE;
        EnterCriticalSection(&CacheLock);
        cacheReady = CacheReady;
        LastListedSnapshotComplete = cacheReady && ListingSnapshotComplete;
        if (cacheReady)
            items = CachedItems;
        LeaveCriticalSection(&CacheLock);
        const BOOL requested = InterlockedCompareExchange(&RefreshRequested, 0, 0) != 0;
        if ((!cacheReady || requested) &&
            StartBackgroundRefresh(packageId, fileSystemId))
            InterlockedExchange(&RefreshRequested, 0);
        for (size_t index = 0; index < items.size(); ++index)
            if (!AddItem(dir, pluginData, items[index], packageId, fileSystemId)) return FALSE;
        return TRUE;
    }
    virtual BOOL WINAPI TryCloseOrDetach(BOOL forceClose, BOOL canDetach, BOOL& detach, int reason)
    { UNREFERENCED_PARAMETER(forceClose); UNREFERENCED_PARAMETER(canDetach); UNREFERENCED_PARAMETER(reason); detach = FALSE; return TRUE; }
    virtual void WINAPI Event(int event, DWORD param)
    {
        if (IsShuttingDown()) return;
        if (event == FSE_PATHCHANGED && !Path.empty())
        {
            EnterCriticalSection(&CacheLock);
            const BOOL cacheReady = CacheReady;
            LeaveCriticalSection(&CacheLock);
            if (!cacheReady &&
                InterlockedCompareExchange(&RefreshThreadRunning, 0, 0) != 0)
                SalamanderGeneral->StartThrobber(static_cast<int>(param), NULL, 0);
        }
        if ((event == FSE_ACTIVATEREFRESH || event == FSE_TIMER) &&
            ShouldRefreshPeriodically())
            RequestDataRefresh();
        const LONG refreshInterval =
            InterlockedCompareExchange(&RefreshIntervalMs, 0, 0);
        if ((event == FSE_OPENED || event == FSE_ATTACHED || event == FSE_TIMER) &&
            refreshInterval > 0)
            SalamanderGeneral->AddPluginFSTimer(
                static_cast<DWORD>(refreshInterval), this, 1);
    }
    virtual void WINAPI ReleaseObject(HWND parent) { UNREFERENCED_PARAMETER(parent); }
    const CExtensionManifestFileSystem* FindFileSystem(
        const std::string& userPath, std::string* packageId,
        std::string* fileSystemId) const
    {
        if (packageId != NULL)
            packageId->clear();
        if (fileSystemId != NULL)
            fileSystemId->clear();
        std::string text = userPath;
        const size_t colon = text.find(':');
        if (colon != std::string::npos)
            text.erase(0, colon + 1);
        while (!text.empty() && (text[0] == '\\' || text[0] == '/'))
            text.erase(text.begin());
        if (Owner == NULL)
            return NULL;
        for (size_t packageIndex = 0; packageIndex < Owner->Packages.size(); ++packageIndex)
        {
            Package* package = Owner->Packages[packageIndex];
            if (package == NULL)
                continue;
            for (size_t fileSystemIndex = 0;
                 fileSystemIndex < package->Manifest.FileSystems.size(); ++fileSystemIndex)
            {
                const CExtensionManifestFileSystem& fileSystem =
                    package->Manifest.FileSystems[fileSystemIndex];
                const std::string provider = package->Id + "!" + fileSystem.Id;
                const BOOL matches = _stricmp(text.c_str(), provider.c_str()) == 0 ||
                    (text.size() > provider.size() &&
                     (text[provider.size()] == '\\' || text[provider.size()] == '/') &&
                     _strnicmp(text.c_str(), provider.c_str(), provider.size()) == 0);
                if (!matches)
                    continue;
                if (packageId != NULL)
                    *packageId = package->Id;
                if (fileSystemId != NULL)
                    *fileSystemId = fileSystem.Id;
                return &package->Manifest.FileSystems[fileSystemIndex];
            }
        }
        return NULL;
    }

    const CExtensionManifestFileSystem::Action* FindHandlerAction(
        const CExtensionManifestFileSystem* fileSystem, const std::string& handler) const
    {
        if (fileSystem == NULL || handler.empty())
            return NULL;
        for (size_t index = 0; index < fileSystem->Actions.size(); ++index)
        {
            const CExtensionManifestFileSystem::Action& action = fileSystem->Actions[index];
            if (!action.Separator &&
                _stricmp(action.Handler.c_str(), handler.c_str()) == 0)
                return &fileSystem->Actions[index];
        }
        return NULL;
    }

    void AppendJsonBool(std::string* invocation, const char* name, bool value) const
    {
        if (invocation == NULL || invocation->empty() || invocation->back() != '}' || name == NULL)
            return;
        invocation->pop_back();
        *invocation += ",\"";
        *invocation += name;
        *invocation += "\":";
        *invocation += value ? "true}" : "false}";
    }

    void AppendJsonStringList(
        std::string* invocation, const char* name,
        const std::vector<std::string>& values, std::wstring* listFile) const
    {
        if (invocation == NULL || invocation->empty() || invocation->back() != '}' || name == NULL)
            return;
        invocation->pop_back();
        std::string encoded;
        for (size_t index = 0; index < values.size(); ++index)
        {
            if (index != 0)
                encoded += ",";
            encoded += "\"";
            encoded += JsonEscape(values[index].c_str());
            encoded += "\"";
        }
        if (encoded.size() <= 12000)
        {
            *invocation += ",\"";
            *invocation += name;
            *invocation += "\":[";
            *invocation += encoded;
            *invocation += "]}";
            return;
        }
        wchar_t directory[MAX_PATH];
        wchar_t fileName[MAX_PATH];
        std::string utf8Path;
        if (GetTempPathW(MAX_PATH, directory) == 0 ||
            GetTempFileNameW(directory, L"smf", 0, fileName) == 0 ||
            !PackageManager::ToUtf8(fileName, &utf8Path))
        {
            *invocation += "}";
            return;
        }
        std::string body;
        for (size_t index = 0; index < values.size(); ++index)
        {
            body += values[index];
            body += "\n";
        }
        HANDLE file = CreateFileW(
            fileName, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, NULL);
        if (file == INVALID_HANDLE_VALUE)
        {
            *invocation += "}";
            return;
        }
        DWORD written = 0;
        const BOOL stored = body.empty() || WriteFile(
            file, body.data(), static_cast<DWORD>(body.size()), &written, NULL);
        CloseHandle(file);
        if (!stored)
        {
            DeleteFileW(fileName);
            *invocation += "}";
            return;
        }
        if (listFile != NULL)
            *listFile = fileName;
        *invocation += ",\"";
        *invocation += name;
        *invocation += "List\":\"";
        *invocation += JsonEscape(utf8Path.c_str());
        *invocation += "\"}";
    }

    void CollectSelectedItemIds(int panel, std::vector<std::string>* ids) const
    {
        if (ids == NULL)
            return;
        ids->clear();
        if (SalamanderGeneral == NULL)
            return;
        int isDir = 0;
        int index = 0;
        const CFileData* file = NULL;
        while ((file = SalamanderGeneral->GetPanelSelectedItem(panel, &index, &isDir)) != NULL)
        {
            if (!IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(file->PluginData)))
                continue;
            const SalamatrixFileSystemItemData* data =
                reinterpret_cast<const SalamatrixFileSystemItemData*>(file->PluginData);
            if (data != NULL && !data->Item.Id.empty())
                ids->push_back(data->Item.Id);
            if (ids->size() >= 256)
                break;
        }
        if (!ids->empty())
            return;
        file = SalamanderGeneral->GetPanelFocusedItem(panel, &isDir);
        if (file == NULL || !IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(file->PluginData)))
            return;
        const SalamatrixFileSystemItemData* data =
            reinterpret_cast<const SalamatrixFileSystemItemData*>(file->PluginData);
        if (data != NULL && !data->Item.Id.empty())
            ids->push_back(data->Item.Id);
    }

    void CollectDiskSources(
        HWND parent, const char* sourcePath, SalEnumSelection2 next, void* nextParam,
        std::vector<std::string>* sources) const
    {
        if (sources == NULL || next == NULL)
            return;
        sources->clear();
        next(parent, -1, NULL, NULL, NULL, NULL, NULL, nextParam, NULL);
        int error = SALENUM_SUCCESS;
        for (;;)
        {
            BOOL isDir = FALSE;
            const char* name = next(
                parent, 1, NULL, &isDir, NULL, NULL, NULL, nextParam, &error);
            if (name == NULL || error == SALENUM_CANCEL)
                break;
            if (isDir || name[0] == '\0')
                continue;
            const BOOL absolute =
                name[0] == '\\' || name[0] == '/' ||
                (((name[0] >= 'A' && name[0] <= 'Z') || (name[0] >= 'a' && name[0] <= 'z')) &&
                 name[1] == ':');
            std::string full;
            if (!absolute && sourcePath != NULL)
            {
                full = sourcePath;
                if (!full.empty() && full.back() != '\\' && full.back() != '/')
                    full += "\\";
            }
            full += name;
            sources->push_back(full);
            if (sources->size() >= 256)
                break;
        }
    }

    virtual DWORD WINAPI GetSupportedServices()
    {
        DWORD services = FS_SERVICE_CONTEXTMENU | FS_SERVICE_GETFSICON |
                         FS_SERVICE_VIEWFILE |
                         FS_SERVICE_GETNEXTDIRLINEHOTPATH |
                         FS_SERVICE_GETPATHFORMAINWNDTITLE |
                         FS_SERVICE_NO_REFRESH_WAIT_CURSOR |
                         FS_SERVICE_INCREMENTAL_REFRESH;
        std::string packageId;
        std::string fileSystemId;
        const CExtensionManifestFileSystem* fileSystem =
            FindFileSystem(Path, &packageId, &fileSystemId);
        if (fileSystem != NULL && !fileSystem->DeleteHandler.empty())
            services |= FS_SERVICE_DELETE;
        if (fileSystem != NULL && !fileSystem->ImportHandler.empty())
            services |= FS_SERVICE_COPYFROMDISKTOFS | FS_SERVICE_MOVEFROMDISKTOFS;
        return services;
    }
    virtual BOOL WINAPI UpdateFileSystemItem(CFileData* target, const CFileData* source,
                                             BOOL isDir, BOOL* reloadIcon)
    {
        UNREFERENCED_PARAMETER(isDir);
        if (reloadIcon != NULL)
            *reloadIcon = FALSE;
        SalamatrixFileSystemItemData* destination =
            target != NULL && IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(target->PluginData))
            ? reinterpret_cast<SalamatrixFileSystemItemData*>(target->PluginData) : NULL;
        const SalamatrixFileSystemItemData* incoming =
            source != NULL && IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(source->PluginData))
            ? reinterpret_cast<const SalamatrixFileSystemItemData*>(source->PluginData) : NULL;
        if (destination == NULL || incoming == NULL)
            return FALSE;
        const BOOL iconChanged =
            destination->Item.Icon != incoming->Item.Icon ||
            destination->Item.IconDark != incoming->Item.IconDark ||
            destination->Item.IconPng != incoming->Item.IconPng ||
            destination->Item.FileIcon != incoming->Item.FileIcon;
        const BOOL changed = iconChanged ||
                             destination->Item.Id != incoming->Item.Id ||
                             destination->Item.Name != incoming->Item.Name ||
                             destination->Item.CompactName != incoming->Item.CompactName ||
                             destination->Item.ColumnValues != incoming->Item.ColumnValues ||
                             destination->Item.Directory != incoming->Item.Directory ||
                             destination->Item.Enabled != incoming->Item.Enabled ||
                             destination->PackageId != incoming->PackageId ||
                             destination->FileSystemId != incoming->FileSystemId;
        destination->Item = incoming->Item;
        destination->PackageId = incoming->PackageId;
        destination->FileSystemId = incoming->FileSystemId;
        if (source != NULL)
            target->Attr = source->Attr;
        if (reloadIcon != NULL)
            *reloadIcon = iconChanged;
        return changed;
    }
    virtual BOOL WINAPI CopyFileSystemItemKey(const CFileData* file, char* key, int keySize)
    {
        if (file == NULL || key == NULL || keySize <= 1)
            return FALSE;
        const SalamatrixFileSystemItemData* data =
            reinterpret_cast<const SalamatrixFileSystemItemData*>(file->PluginData);
        if (!IsValidSalamatrixFileSystemItemData(data) || data->Item.Id.empty() ||
            static_cast<int>(data->Item.Id.size()) >= keySize)
            return FALSE;
        memcpy(key, data->Item.Id.c_str(), data->Item.Id.size() + 1);
        return TRUE;
    }
    virtual BOOL WINAPI IsIncrementalListingComplete()
    {
        return LastListedSnapshotComplete;
    }
    virtual void WINAPI ReleaseUninstalledFileSystemPluginData(CPluginDataInterfaceAbstract* pluginData)
    {
        ReleaseSalamatrixFileSystemPluginData(pluginData);
    }
    virtual BOOL WINAPI GetChangeDriveOrDisconnectItem(const char* fsName, char*& title, HICON& icon, BOOL& destroyIcon)
    {
        if (IsShuttingDown()) return FALSE;
        std::string text = std::string("\t") + fsName + ":" + Path;
        title = SalamanderGeneral->DupStr(text.c_str());
        icon = GetFSIcon(destroyIcon); return title != NULL;
    }
    virtual HICON WINAPI GetFSIcon(BOOL& destroyIcon)
    { destroyIcon = TRUE; return reinterpret_cast<HICON>(LoadImage(DLLInstance, MAKEINTRESOURCE(IDI_PLUGINICON), IMAGE_ICON, 16, 16, SalamanderGeneral->GetIconLRFlags())); }
    virtual void WINAPI GetDropEffect(const char* srcFSPath, const char* tgtFSPath, DWORD allowedEffects, DWORD keyState, DWORD* dropEffect)
    { UNREFERENCED_PARAMETER(srcFSPath); UNREFERENCED_PARAMETER(tgtFSPath); UNREFERENCED_PARAMETER(allowedEffects); UNREFERENCED_PARAMETER(keyState); *dropEffect = DROPEFFECT_NONE; }
    virtual void WINAPI GetFSFreeSpace(CQuadWord* retValue) { retValue->SetUI64(0); }
    virtual BOOL WINAPI GetNextDirectoryLineHotPath(const char* text, int pathLen, int& offset)
    {
        if (text == NULL || offset < 0 || pathLen <= 0)
            return FALSE;
        const char* end = text + pathLen;
        const char* root = text;
        while (root < end && *root != ':')
            ++root;
        if (root < end && *root == ':')
            ++root;

        const char* current = text + offset;
        if (current >= end)
            return FALSE;
        if (current < root)
            current = root;
        else
        {
            while (current < end && (*current == '\\' || *current == '/'))
                ++current;
            while (current < end && *current != '\\' && *current != '/')
                ++current;
        }
        offset = static_cast<int>(current - text);
        return current < end;
    }
    virtual void WINAPI CompleteDirectoryLineHotPath(char* path, int pathBufSize)
    { UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(pathBufSize); }
    virtual BOOL WINAPI GetPathForMainWindowTitle(const char* fsName, int mode, char* buf, int bufSize)
    {
        if (IsShuttingDown()) return FALSE;
        std::string title;
        if (mode == 1)
        {
            if (Path.empty())
                title = fsName;
            else
            {
                const size_t separator = Path.find_last_of("\\/");
                title = separator == std::string::npos
                    ? Path : Path.substr(separator + 1);
            }
        }
        else if (mode == 2)
        {
            const size_t first = Path.find_first_of("\\/");
            const size_t last = Path.find_last_of("\\/");
            if (first != std::string::npos && last != std::string::npos && first < last)
                title = std::string(fsName) + ":" + Path.substr(0, first + 1) +
                        "...\\" + Path.substr(last + 1);
            else
                title = std::string(fsName) + ":" + Path;
        }
        else
            title = std::string(fsName) + ":" + Path;
        return SUCCEEDED(StringCchCopyA(buf, bufSize, title.c_str()));
    }
    virtual void WINAPI ShowInfoDialog(const char* fsName, HWND parent) { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(parent); }
    virtual BOOL WINAPI ExecuteCommandLine(HWND parent, char* command, int& selFrom, int& selTo)
    { UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(command); UNREFERENCED_PARAMETER(selFrom); UNREFERENCED_PARAMETER(selTo); return FALSE; }
    virtual BOOL WINAPI QuickRename(const char* fsName, int mode, HWND parent, CFileData& file, BOOL isDir, char* newName, BOOL& cancel)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(mode); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(file); UNREFERENCED_PARAMETER(isDir); UNREFERENCED_PARAMETER(newName); cancel = FALSE; return FALSE; }
    virtual void WINAPI AcceptChangeOnPathNotification(const char* fsName, const char* path, BOOL includingSubdirs)
    { if (IsShuttingDown()) return; UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(path); UNREFERENCED_PARAMETER(includingSubdirs); RequestDataRefresh(); }
    virtual BOOL WINAPI CreateDir(const char* fsName, int mode, HWND parent, char* newName, BOOL& cancel)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(mode); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(newName); cancel = FALSE; return FALSE; }
    virtual void WINAPI ViewFile(const char* fsName, HWND parent, CSalamanderForViewFileOnFSAbstract* salamander, CFileData& file)
    { if (IsShuttingDown()) return; UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(salamander); ExecuteDefault(file, SalamanderGeneral->GetSourcePanel()); }
    virtual BOOL WINAPI Delete(const char* fsName, int mode, HWND parent, int panel, int selectedFiles, int selectedDirs, BOOL& cancelOrError)
    {
        UNREFERENCED_PARAMETER(fsName);
        UNREFERENCED_PARAMETER(selectedFiles);
        UNREFERENCED_PARAMETER(selectedDirs);
        // The extension shows the Salamatrix Yes/No dialog itself. Returning
        // here without asking Salamander for its standard confirm avoids a
        // second prompt. Mode 2 is that standard follow-up and is not used.
        cancelOrError = TRUE;
        if (IsShuttingDown() || mode != 1 || Owner == NULL || PanelFileOperationWaitDepth != 0)
            return TRUE;
        // Capture Shift before the script's confirmation. The key may be up
        // by the time the file operation starts.
        const BOOL shiftDelete = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        std::string packageId;
        std::string fileSystemId;
        const CExtensionManifestFileSystem* fileSystem =
            FindFileSystem(Path, &packageId, &fileSystemId);
        const CExtensionManifestFileSystem::Action* action = fileSystem == NULL
            ? NULL : FindHandlerAction(fileSystem, fileSystem->DeleteHandler);
        if (action == NULL)
            return TRUE;
        std::vector<std::string> itemIds;
        CollectSelectedItemIds(panel, &itemIds);
        if (itemIds.empty())
            return TRUE;
        std::string invocation = Invocation(
            "action", packageId, fileSystemId, NULL, action->Id.c_str(), NULL, parent);
        std::wstring listFile;
        AppendJsonStringList(&invocation, "itemIds", itemIds, &listFile);
        AppendJsonBool(&invocation, "shiftDelete", shiftDelete != FALSE);
        const BOOL deleted = Owner->ExecuteFileSystemActionNow(
            packageId, fileSystemId, action->Id, invocation.c_str());
        if (!listFile.empty())
            DeleteFileW(listFile.c_str());
        if (!deleted)
            return TRUE;
        cancelOrError = FALSE;
        RequestDataRefresh();
        return TRUE;
    }
    virtual BOOL WINAPI CopyOrMoveFromFS(BOOL copy, int mode, const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs, char* targetPath, BOOL& operationMask, BOOL& cancelOrHandlePath, HWND dropTarget)
    { UNREFERENCED_PARAMETER(copy); UNREFERENCED_PARAMETER(mode); UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(selectedFiles); UNREFERENCED_PARAMETER(selectedDirs); UNREFERENCED_PARAMETER(targetPath); UNREFERENCED_PARAMETER(operationMask); UNREFERENCED_PARAMETER(dropTarget); cancelOrHandlePath = FALSE; return FALSE; }
    virtual BOOL WINAPI CopyOrMoveFromDiskToFS(BOOL copy, int mode, const char* fsName, HWND parent, const char* sourcePath, SalEnumSelection2 next, void* nextParam, int sourceFiles, int sourceDirs, char* targetPath, BOOL* invalidPathOrCancel)
    {
        UNREFERENCED_PARAMETER(fsName);
        UNREFERENCED_PARAMETER(sourceFiles);
        UNREFERENCED_PARAMETER(sourceDirs);
        if (invalidPathOrCancel != NULL)
            *invalidPathOrCancel = FALSE;
        const char* lookup = targetPath != NULL && targetPath[0] != '\0'
            ? targetPath : Path.c_str();
        std::string packageId;
        std::string fileSystemId;
        const CExtensionManifestFileSystem* fileSystem =
            FindFileSystem(lookup != NULL ? lookup : "", &packageId, &fileSystemId);
        const CExtensionManifestFileSystem::Action* action = fileSystem == NULL
            ? NULL : FindHandlerAction(fileSystem, fileSystem->ImportHandler);
        if (IsShuttingDown() || Owner == NULL || action == NULL)
        {
            if (invalidPathOrCancel != NULL)
                *invalidPathOrCancel = TRUE;
            return FALSE;
        }
        // Mode 1 only prepares the target shown by the standard copy dialog.
        if (mode == 1)
            return TRUE;
        if (mode != 2 && mode != 3)
        {
            if (invalidPathOrCancel != NULL)
                *invalidPathOrCancel = TRUE;
            return FALSE;
        }
        std::vector<std::string> sources;
        CollectDiskSources(parent, sourcePath, next, nextParam, &sources);
        std::string invocation = Invocation(
            "action", packageId, fileSystemId, NULL, action->Id.c_str(), NULL, parent);
        std::wstring listFile;
        AppendJsonStringList(&invocation, "sourcePaths", sources, &listFile);
        AppendJsonBool(&invocation, "move", !copy);
        const BOOL imported = Owner->ExecuteFileSystemActionNow(
            packageId, fileSystemId, action->Id, invocation.c_str());
        if (!listFile.empty())
            DeleteFileW(listFile.c_str());
        if (!imported)
        {
            if (invalidPathOrCancel != NULL)
                *invalidPathOrCancel = TRUE;
            return TRUE;
        }
        RequestDataRefresh();
        return TRUE;
    }
    virtual BOOL WINAPI ChangeAttributes(const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(selectedFiles); UNREFERENCED_PARAMETER(selectedDirs); return FALSE; }
    virtual void WINAPI ShowProperties(const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(parent); UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(selectedFiles); UNREFERENCED_PARAMETER(selectedDirs); }
    virtual void WINAPI ContextMenu(const char* fsName, HWND parent, int menuX, int menuY, int type, int panel, int selectedFiles, int selectedDirs)
    {
        if (IsShuttingDown()) return;
        UNREFERENCED_PARAMETER(fsName);
        // fscmPanel is the click past the rows. fscmPathInPanel is the current path.
        // Both offer the actions marked panelMenu, which do not need a selected row.
        const BOOL panelSurface = type == fscmPanel || type == fscmPathInPanel;
        if (type != fscmItemsInPanel && !panelSurface) return;
        if (Path.empty()) return;
        SalamatrixFileSystemItemData* data = NULL;
        if (type == fscmItemsInPanel)
        {
            int isDir = 0; const CFileData* file = NULL;
            if (selectedFiles == 0 && selectedDirs == 0)
                file = SalamanderGeneral->GetPanelFocusedItem(panel, &isDir);
            else { int index = 0; file = SalamanderGeneral->GetPanelSelectedItem(panel, &index, &isDir); }
            if (file == NULL || !IsValidSalamatrixFileSystemItemData(reinterpret_cast<const void*>(file->PluginData)))
                return;
            data = reinterpret_cast<SalamatrixFileSystemItemData*>(file->PluginData);
            if (!data->Item.Enabled) return;
        }
        std::string packageId;
        std::string fileSystemId;
        const CExtensionManifestFileSystem* manifestFs = NULL;
        if (data != NULL)
        {
            packageId = data->PackageId;
            fileSystemId = data->FileSystemId;
            for (size_t p = 0; p < Owner->Packages.size() && manifestFs == NULL; ++p)
                if (_stricmp(Owner->Packages[p]->Id.c_str(), data->PackageId.c_str()) == 0)
                    for (size_t f = 0; f < Owner->Packages[p]->Manifest.FileSystems.size(); ++f)
                        if (_stricmp(Owner->Packages[p]->Manifest.FileSystems[f].Id.c_str(), data->FileSystemId.c_str()) == 0)
                        { manifestFs = &Owner->Packages[p]->Manifest.FileSystems[f]; break; }
        }
        else
            manifestFs = FindFileSystem(Path, &packageId, &fileSystemId);
        if (manifestFs == NULL || manifestFs->Actions.empty() || packageId.empty()) return;
        Package* actionPackage = NULL;
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            if (Owner->Packages[p] != NULL &&
                _stricmp(Owner->Packages[p]->Id.c_str(), packageId.c_str()) == 0)
            {
                actionPackage = Owner->Packages[p];
                break;
            }
        }
        const BOOL fileSystemActionPending = actionPackage != NULL &&
            InterlockedCompareExchange(
                &actionPackage->FileSystemActionPending, FALSE, FALSE) != 0;
        // A placeholder row is not a network or a device. Offer the same limited menu.
        BOOL limited = panelSurface || data == NULL;
        if (!limited && data->Item.Id.size() >= 5 &&
            data->Item.Id.compare(0, 5, "note~") == 0)
            limited = TRUE;
        HMENU menu = CreatePopupMenu(); if (menu == NULL) return;
        BOOL pendingSeparator = FALSE;
        BOOL anyItem = FALSE;
        for (size_t a = 0; a < manifestFs->Actions.size(); ++a)
        {
            const CExtensionManifestFileSystem::Action& action = manifestFs->Actions[a];
            if (fileSystemActionPending)
            {
                // While a queued action owns the package lock, expose only
                // cancellation actions whose active storage flag exists.
                if (action.Separator || action.CancelStorageKey.empty() ||
                    Owner->Storage == NULL ||
                    Owner->Storage->GetValueType(
                        packageId.c_str(), action.CancelStorageKey.c_str()) !=
                        Storage::StorageValueBoolean)
                    continue;
            }
            else if (!action.Separator && !action.CancelStorageKey.empty())
                continue;
            if (action.Separator)
            {
                if (limited)
                {
                    if (anyItem)
                        pendingSeparator = TRUE;
                }
                else
                    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
                continue;
            }
            if (limited)
            {
                if (!action.PanelMenu)
                    continue;
                if (pendingSeparator)
                {
                    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
                    pendingSeparator = FALSE;
                }
            }
            else if (data != NULL && !action.ItemIdPrefix.empty() &&
                     data->Item.Id.compare(0, action.ItemIdPrefix.size(),
                                           action.ItemIdPrefix) != 0)
                continue;
            std::wstring title;
            if (!PackageManager::ToWide(action.Title, &title))
                continue;
            AppendMenuW(menu, MF_STRING, 4000 + static_cast<UINT>(a), title.c_str());
            if (action.Default) SetMenuDefaultItem(menu, 4000 + static_cast<UINT>(a), FALSE);
            anyItem = TRUE;
        }
        if (!anyItem) { DestroyMenu(menu); return; }
        const UINT selected = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, menuX, menuY, 0, parent, NULL);
        DestroyMenu(menu);
        if (selected >= 4000 && selected < 4000 + manifestFs->Actions.size())
        {
            const CExtensionManifestFileSystem::Action& action = manifestFs->Actions[selected - 4000];
            if (action.Separator)
                return;
            std::string invocation = Invocation(
                "action", packageId, fileSystemId,
                data, action.Id.c_str(), data == NULL ? Path.c_str() : NULL,
                SalamanderGeneral != NULL
                    ? SalamanderGeneral->GetMainWindowHWND() : NULL,
                panel);
            if (data != NULL)
                AppendPanelNavigation(&invocation, panel, data);
            std::wstring listFile;
            if (!manifestFs->DeleteHandler.empty() &&
                _stricmp(action.Handler.c_str(), manifestFs->DeleteHandler.c_str()) == 0)
            {
                std::vector<std::string> itemIds;
                CollectSelectedItemIds(panel, &itemIds);
                AppendJsonStringList(&invocation, "itemIds", itemIds, &listFile);
            }
            Owner->ExecuteFileSystemAction(packageId, fileSystemId, action.Id, invocation.c_str());
            if (!listFile.empty())
                DeleteFileW(listFile.c_str());
            if (action.Refresh)
                RequestDataRefresh();
        }
    }
    virtual BOOL WINAPI HandleMenuMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult)
    { UNREFERENCED_PARAMETER(uMsg); UNREFERENCED_PARAMETER(wParam); UNREFERENCED_PARAMETER(lParam); UNREFERENCED_PARAMETER(plResult); return FALSE; }
    virtual BOOL WINAPI OpenFindDialog(const char* fsName, int panel)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(panel); return FALSE; }
    virtual void WINAPI OpenActiveFolder(const char* fsName, HWND parent)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(parent); }
    virtual void WINAPI GetAllowedDropEffects(int mode, const char* tgtFSPath, DWORD* allowedEffects)
    {
        UNREFERENCED_PARAMETER(mode);
        if (allowedEffects == NULL)
            return;
        *allowedEffects = 0;
        const char* lookup = tgtFSPath != NULL && tgtFSPath[0] != '\0'
            ? tgtFSPath : Path.c_str();
        std::string packageId;
        std::string fileSystemId;
        const CExtensionManifestFileSystem* fileSystem =
            FindFileSystem(lookup != NULL ? lookup : "", &packageId, &fileSystemId);
        if (fileSystem != NULL && !fileSystem->ImportHandler.empty())
            *allowedEffects = DROPEFFECT_COPY | DROPEFFECT_MOVE;
    }
    virtual BOOL WINAPI GetNoItemsInPanelText(char* textBuf, int textBufSize)
    { return SUCCEEDED(StringCchCopyA(textBuf, textBufSize, SalamanderGeneral->LoadStr(DLLInstance, IDS_FS_EMPTY))); }
    virtual void WINAPI ShowSecurityInfo(HWND parent) { UNREFERENCED_PARAMETER(parent); }
    virtual void WINAPI EnsureShareExistsOnServer(int panel, const char* server, const char* share)
    { UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(server); UNREFERENCED_PARAMETER(share); }
};

class PackageManager::FileSystemExtension : public CPluginInterfaceForFSAbstract
{
private:
    PackageManager* Owner;
    CRITICAL_SECTION FileSystemsLock;
    std::vector<OpenFileSystem*> LiveFileSystems;
    std::vector<OpenFileSystem*> RetiredFileSystems;
public:
    explicit FileSystemExtension(PackageManager* owner) : Owner(owner)
    {
        InitializeCriticalSection(&FileSystemsLock);
    }
    virtual ~FileSystemExtension()
    {
        std::vector<OpenFileSystem*> fileSystems;
        EnterCriticalSection(&FileSystemsLock);
        fileSystems.swap(LiveFileSystems);
        fileSystems.insert(fileSystems.end(),
                           RetiredFileSystems.begin(), RetiredFileSystems.end());
        RetiredFileSystems.clear();
        LeaveCriticalSection(&FileSystemsLock);
        for (size_t index = 0; index < fileSystems.size(); ++index)
        {
            fileSystems[index]->Close();
            delete fileSystems[index];
        }
        DeleteCriticalSection(&FileSystemsLock);
    }
    virtual CPluginFSInterfaceAbstract* WINAPI OpenFS(const char* fsName, int fsNameIndex)
    {
        UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(fsNameIndex);
        OpenFileSystem* opened = new OpenFileSystem(Owner);
        if (opened != NULL && !opened->IsInitialized())
        {
            delete opened;
            opened = NULL;
        }
        if (opened != NULL)
        {
            EnterCriticalSection(&FileSystemsLock);
            LiveFileSystems.push_back(opened);
            LeaveCriticalSection(&FileSystemsLock);
        }
        return opened;
    }
    virtual void WINAPI CloseFS(CPluginFSInterfaceAbstract* fs)
    {
        OpenFileSystem* opened = static_cast<OpenFileSystem*>(fs);
        if (opened == NULL)
            return;

        BOOL retire = FALSE;
        EnterCriticalSection(&FileSystemsLock);
        for (std::vector<OpenFileSystem*>::iterator current =
                 LiveFileSystems.begin(); current != LiveFileSystems.end(); ++current)
        {
            if (*current != opened)
                continue;
            LiveFileSystems.erase(current);
            retire = TRUE;
            break;
        }
        LeaveCriticalSection(&FileSystemsLock);

        if (!retire)
            return;
        // Close synchronously before publishing retirement. After Close
        // returns, no refresh worker can access the object. The allocation,
        // vtable, and embedded locks stay alive until extension teardown, so a
        // host callback dispatched before CloseFS remains safe to enter/return.
        opened->Close();
        EnterCriticalSection(&FileSystemsLock);
        RetiredFileSystems.push_back(opened);
        LeaveCriticalSection(&FileSystemsLock);
    }
    BOOL HasLiveFileSystems()
    {
        EnterCriticalSection(&FileSystemsLock);
        const BOOL live = !LiveFileSystems.empty();
        LeaveCriticalSection(&FileSystemsLock);
        return live;
    }
    void RefreshLiveFileSystems()
    {
        std::vector<OpenFileSystem*> live;
        EnterCriticalSection(&FileSystemsLock);
        live = LiveFileSystems;
        LeaveCriticalSection(&FileSystemsLock);
        for (size_t index = 0; index < live.size(); ++index)
        {
            if (live[index] != NULL)
                live[index]->RequestHostPanelRefresh();
        }
    }
    virtual void WINAPI ExecuteChangeDriveMenuItem(int panel)
    { int failReason = 0; SalamanderGeneral->ChangePanelPathToPluginFS(panel, SalamatrixFSName, "", &failReason); }
    virtual BOOL WINAPI BuildChangeDriveMenu(
        CGUIMenuPopupAbstract* menu, DWORD eventMask, int iconSize,
        HIMAGELIST* imageList, HIMAGELIST* hotImageList)
    {
        return Owner != NULL && Owner->BuildChangeDriveMenu(
                                    menu, eventMask, iconSize,
                                    imageList, hotImageList);
    }
    virtual BOOL WINAPI ChangeDriveMenuItemContextMenu(HWND parent, int panel, int x, int y, CPluginFSInterfaceAbstract* pluginFS, const char* pluginFSName, int pluginFSNameIndex, BOOL isDetachedFS, BOOL& refreshMenu, BOOL& closeMenu, int& postCmd, void*& postCmdParam)
    {
        UNREFERENCED_PARAMETER(panel);
        UNREFERENCED_PARAMETER(pluginFS);
        UNREFERENCED_PARAMETER(pluginFSName);
        UNREFERENCED_PARAMETER(pluginFSNameIndex);
        UNREFERENCED_PARAMETER(isDetachedFS);
        refreshMenu = FALSE;
        closeMenu = FALSE;
        postCmd = 0;
        postCmdParam = NULL;
        if (Owner == NULL || SalamanderGUI == NULL || parent == NULL)
            return FALSE;
        // Offer the union of the Salamatrix pluginbar (toolbar) button items and
        // the extension-bar/menu items, deduplicated by command id so an
        // extension exposed in both places appears only once.
        struct Entry
        {
            int Id;
            const char* Title;
            const char* Handler;
            BOOL Enabled;
        };
        std::vector<Entry> entries;
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            Package* package = Owner->Packages[p];
            if (package == NULL || !package->RuntimeUsable)
                continue;
            for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
            {
                const CExtensionManifestCommand& command = package->Manifest.Commands[c];
                if (!command.Visible ||
                    (!command.Toolbar && command.Menu == "none"))
                    continue;
                int id = static_cast<int>(package->CommandIds[c]);
                bool duplicate = false;
                for (size_t k = 0; k < entries.size(); ++k)
                {
                    if (entries[k].Id == id)
                    {
                        duplicate = true;
                        break;
                    }
                }
                if (duplicate || command.Title.empty())
                    continue;
                entries.push_back(Entry{id, command.Title.c_str(), command.Handler.c_str(), command.Enabled});
            }
        }
        if (entries.empty())
            return FALSE;
        CGUIMenuPopupAbstract* popup = SalamanderGUI->CreateMenuPopup();
        if (popup == NULL)
            return FALSE;
        for (size_t i = 0; i < entries.size(); ++i)
        {
            MENU_ITEM_INFO mii = {};
            mii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID;
            mii.Type = MENU_TYPE_STRING;
            mii.ID = entries[i].Id;
            mii.String = const_cast<char*>(entries[i].Title);
            mii.State = entries[i].Enabled ? 0 : MENU_STATE_GRAYED;
            mii.SkillLevel = MENU_LEVEL_BEGINNER;
            popup->InsertItem(static_cast<DWORD>(i), TRUE, &mii);
        }
        DWORD selected = popup->Track(MENU_TRACK_RETURNCMD, x, y, parent, NULL);
        SalamanderGUI->DestroyMenuPopup(popup);
        if (selected != 0)
        {
            closeMenu = TRUE;
            postCmd = static_cast<int>(selected);
            return TRUE;
        }
        return FALSE;
    }
    virtual void WINAPI ExecuteChangeDrivePostCommand(int panel, int postCmd, void* postCmdParam)
    {
        UNREFERENCED_PARAMETER(panel);
        UNREFERENCED_PARAMETER(postCmdParam);
        if (Owner == NULL)
            return;
        for (size_t p = 0; p < Owner->Packages.size(); ++p)
        {
            Package* package = Owner->Packages[p];
            if (package == NULL || !package->RuntimeUsable)
                continue;
            for (size_t c = 0; c < package->CommandIds.size(); ++c)
            {
                if (package->CommandIds[c] == postCmd && c < package->Manifest.Commands.size())
                {
                    const CExtensionManifestCommand& command = package->Manifest.Commands[c];
                    if (!command.Enabled)
                        return;
                    Owner->ExecuteCommand(package, NULL, command.Id.c_str(), command.Handler.c_str(), NULL);
                    return;
                }
            }
        }
    }
    virtual void WINAPI ExecuteOnFS(int panel, CPluginFSInterfaceAbstract* pluginFS, const char* pluginFSName, int pluginFSNameIndex, CFileData& file, int isDir)
    {
        UNREFERENCED_PARAMETER(pluginFSNameIndex);
        OpenFileSystem* opened = static_cast<OpenFileSystem*>(pluginFS);
        if (opened == NULL || opened->IsShuttingDown()) return;
        if (isDir == 2)
        {
            const std::string parentPath = opened->GetParentPath();
            int failReason = 0;
            SalamanderGeneral->ChangePanelPathToPluginFS(
                panel, pluginFSName, parentPath.c_str(), &failReason);
            return;
        }
        SalamatrixFileSystemItemData* data = reinterpret_cast<SalamatrixFileSystemItemData*>(file.PluginData);
        if (!IsValidSalamatrixFileSystemItemData(data)) return;
        if (opened->IsRoot() && isDir != 0)
        { int failReason = 0; SalamanderGeneral->ChangePanelPathToPluginFS(panel, pluginFSName, data->Item.Id.c_str(), &failReason); return; }
        if (isDir != 0)
        {
            const std::string path = opened->GetPath() + "\\" + data->Item.Id;
            int failReason = 0;
            SalamanderGeneral->ChangePanelPathToPluginFS(
                panel, pluginFSName, path.c_str(), &failReason);
            return;
        }
        opened->ExecuteDefault(file, panel);
    }
    virtual BOOL WINAPI DisconnectFS(HWND parent, BOOL isInPanel, int panel, CPluginFSInterfaceAbstract* pluginFS, const char* pluginFSName, int pluginFSNameIndex)
    { UNREFERENCED_PARAMETER(isInPanel); UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(pluginFSName); UNREFERENCED_PARAMETER(pluginFSNameIndex); SalamanderGeneral->CloseDetachedFS(parent, pluginFS); return TRUE; }
    virtual void WINAPI ConvertPathToInternal(const char* fsName, int fsNameIndex, char* fsUserPart)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(fsNameIndex); UNREFERENCED_PARAMETER(fsUserPart); }
    virtual void WINAPI ConvertPathToExternal(const char* fsName, int fsNameIndex, char* fsUserPart)
    { UNREFERENCED_PARAMETER(fsName); UNREFERENCED_PARAMETER(fsNameIndex); UNREFERENCED_PARAMETER(fsUserPart); }
    virtual void WINAPI EnsureShareExistsOnServer(int panel, const char* server, const char* share)
    { UNREFERENCED_PARAMETER(panel); UNREFERENCED_PARAMETER(server); UNREFERENCED_PARAMETER(share); }
};

PackageManager::PackageManager()
    : General(NULL),
      Runtimes(NULL),
      Extensions(NULL),
      Commands(NULL),
      FileOperations(NULL),
      Events(NULL),
      Sides(NULL),
      Storage(NULL),
      UI(NULL),
      LastExtensionVer(0),
      Menu(NULL),
      Viewer(NULL),
      FileSystem(NULL),
      RefreshDeferred(FALSE),
      RefreshInProgress(FALSE),
      RefreshPending(FALSE),
      ActiveHostDispatches(0),
      ActiveExecutions(0),
      ShuttingDown(FALSE),
      ExecutionsIdleEvent(CreateEvent(NULL, TRUE, TRUE, NULL)),
      ExtensionInstallTimer(0),
      ExtensionInstallTicks(0),
      IntegratingExtensions(FALSE),
      HasPendingViewerPlacement(false),
      PendingViewerLeft(0),
      PendingViewerTop(0),
      PendingViewerWidth(0),
      PendingViewerHeight(0),
      PendingViewerShowCmd(SW_SHOWNORMAL),
      PendingViewerAlwaysOnTop(FALSE),
      PendingViewerDocumentName()
{
    InitializeCriticalSection(&FileSystemActionThreadsLock);
}

PackageManager::~PackageManager()
{
    Shutdown();
    if (ExecutionsIdleEvent != NULL)
    {
        CloseHandle(ExecutionsIdleEvent);
        ExecutionsIdleEvent = NULL;
    }
    DeleteCriticalSection(&FileSystemActionThreadsLock);
}

BOOL PackageManager::Initialize(
    CSalamanderGeneralAbstract* general,
    Runtime::IRuntimeService* runtimes,
    Extensions::IExtensionsService* extensions,
    Commands::ICommandService* commands,
    FileOperations::IFileOperationsService* fileOperations,
    Events::IEventsService* events,
    Sides::ISidesService* sides,
    Storage::IStorageService* storage,
    UI::IUIService* ui)
{
    InterlockedExchange(&ShuttingDown, FALSE);
    General = general;
    Runtimes = runtimes;
    Extensions = extensions;
    Commands = commands;
    FileOperations = fileOperations;
    Events = events;
    Sides = sides;
    Storage = storage;
    UI = ui;
    if (Menu == NULL)
        Menu = new MenuExtension(this);
    if (Viewer == NULL)
        Viewer = new ViewerExtension(this);
    if (FileSystem == NULL)
        FileSystem = new FileSystemExtension(this);
    if (Extensions != NULL)
    {
        Extensions->SetRefreshCallback(RefreshCallback, this);
        Extensions->SetManagementCallback(ManagementCallback, this);
    }
    return General != NULL && Runtimes != NULL && Extensions != NULL &&
           Commands != NULL && FileOperations != NULL && Events != NULL &&
           Sides != NULL && Storage != NULL && UI != NULL;
}

void PackageManager::Shutdown()
{
    InterlockedExchange(&ShuttingDown, TRUE);
    StopExtensionInstallWatch();
    for (size_t index = 0; index < Packages.size(); ++index)
        InterlockedExchange(&Packages[index]->Stopping, TRUE);
    // Stop persistent runtimes before waiting for active executions. An
    // extension-FS listing may currently be blocked in that runtime, and the
    // execution cannot become idle until the runtime call has been cancelled.
    for (size_t index = 0; index < Packages.size(); ++index)
        if (Packages[index] != NULL)
            CancelFileSystemListingForShutdown(Packages[index]->Id);
    if (ExecutionsIdleEvent != NULL)
    {
        Runtime::WaitForThreadWithSentMessageDispatch(
            ExecutionsIdleEvent,
            General != NULL ? General->GetMainWindowHWND() : NULL);
    }
    std::vector<HANDLE> actionThreads;
    EnterCriticalSection(&FileSystemActionThreadsLock);
    actionThreads.swap(FileSystemActionThreads);
    LeaveCriticalSection(&FileSystemActionThreadsLock);
    for (size_t index = 0; index < actionThreads.size(); ++index)
    {
        Runtime::WaitForThreadWithSentMessageDispatch(
            actionThreads[index],
            General != NULL ? General->GetMainWindowHWND() : NULL);
        CloseHandle(actionThreads[index]);
    }
    if (Extensions != NULL)
    {
        Extensions->SetRefreshCallback(NULL, NULL);
        Extensions->SetManagementCallback(NULL, NULL);
    }
    UnregisterToolbarButtons();
    RemovePackages();
    delete Menu;
    Menu = NULL;
    delete Viewer;
    Viewer = NULL;
    delete FileSystem;
    FileSystem = NULL;
    Roots.clear();
    CustomPackages.clear();
    ExtensionOrder.clear();
    RemovedExtensions.clear();
    RegisteredViewerKeys.clear();
    General = NULL;
    Runtimes = NULL;
    Extensions = NULL;
    Commands = NULL;
    FileOperations = NULL;
    Events = NULL;
    Sides = NULL;
    Storage = NULL;
    UI = NULL;
}

void PackageManager::LoadConfiguration(HKEY key, CSalamanderRegistryAbstract* registry)
{
    Roots.clear();
    CustomPackages.clear();
    ExtensionOrder.clear();
    RemovedExtensions.clear();
    RegisteredViewerKeys.clear();
    LastExtensionVer = 0;
    Roots.push_back(ExpandRoot(L"$(SalDir)\\extensions"));
    Roots.push_back(ExpandRoot(L"$(SalDir)\\plugins\\automation\\scripts"));
    if (key == NULL || registry == NULL)
        return;
    DWORD storedVersion = 0;
    if (registry->GetValue(
            key, "LastExtensionVer", REG_DWORD, &storedVersion, sizeof(storedVersion)) &&
        storedVersion <= 0x7FFFFFFF)
        LastExtensionVer = static_cast<int>(storedVersion);
    HKEY rootsKey = NULL;
    if (registry->OpenKey(key, "ExtensionRoots", rootsKey))
    {
        char name[16];
        char path[SAL_MAX_PATH];
        for (int index = 1;; ++index)
        {
            _snprintf_s(name, _countof(name), _TRUNCATE, "%d", index);
            if (!registry->GetValue(
                    rootsKey, name, REG_SZ, path, _countof(path)))
                break;
            std::wstring root;
            if (!ToWide(path, &root))
                continue;
            if (root != ExpandRoot(L"$(SalDir)\\extensions") &&
                root != ExpandRoot(
                            L"$(SalDir)\\plugins\\automation\\scripts"))
                Roots.push_back(ExpandRoot(root));
        }
        registry->CloseKey(rootsKey);
    }

    struct StringListLoader
    {
        static void Load(
            HKEY parent, const char* subKey,
            CSalamanderRegistryAbstract* registry,
            std::vector<std::string>* values)
        {
            HKEY listKey = NULL;
            if (!registry->OpenKey(parent, subKey, listKey))
                return;
            char name[16];
            char value[512];
            for (int index = 1;; ++index)
            {
                _snprintf_s(name, _countof(name), _TRUNCATE, "%d", index);
                if (!registry->GetValue(
                        listKey, name, REG_SZ, value, _countof(value)))
                    break;
                if (value[0] != 0)
                    values->push_back(value);
            }
            registry->CloseKey(listKey);
        }
    };
    StringListLoader::Load(
        key, "ExtensionOrder", registry, &ExtensionOrder);
    StringListLoader::Load(
        key, "RemovedExtensions", registry, &RemovedExtensions);
    StringListLoader::Load(
        key, "RegisteredViewers", registry, &RegisteredViewerKeys);
    std::vector<std::string> customPackages;
    StringListLoader::Load(
        key, "ExtensionManifests", registry, &customPackages);
    for (size_t index = 0; index < customPackages.size(); ++index)
    {
        std::wstring packageDirectory;
        if (ToWide(customPackages[index], &packageDirectory))
            CustomPackages.push_back(packageDirectory);
    }
}

void PackageManager::SaveConfiguration(HKEY key, CSalamanderRegistryAbstract* registry)
{
    if (key == NULL || registry == NULL)
        return;
    DWORD storedVersion = LastExtensionVer > 0 ? static_cast<DWORD>(LastExtensionVer) : 0;
    registry->SetValue(
        key, "LastExtensionVer", REG_DWORD, &storedVersion, sizeof(storedVersion));
    HKEY rootsKey = NULL;
    if (!registry->CreateKey(key, "ExtensionRoots", rootsKey))
        return;
    registry->ClearKey(rootsKey);
    char name[16];
    for (size_t index = 0; index < Roots.size(); ++index)
    {
        _snprintf_s(name, _countof(name), _TRUNCATE, "%d", static_cast<int>(index + 1));
        std::string root;
        if (ToUtf8(Roots[index], &root))
            registry->SetValue(rootsKey, name, REG_SZ, root.c_str(), -1);
    }
    registry->CloseKey(rootsKey);

    struct StringListSaver
    {
        static void Save(
            HKEY parent, const char* subKey,
            CSalamanderRegistryAbstract* registry,
            const std::vector<std::string>& values)
        {
            HKEY listKey = NULL;
            if (!registry->CreateKey(parent, subKey, listKey))
                return;
            registry->ClearKey(listKey);
            char name[16];
            for (size_t index = 0; index < values.size(); ++index)
            {
                _snprintf_s(
                    name, _countof(name), _TRUNCATE, "%d",
                    static_cast<int>(index + 1));
                registry->SetValue(
                    listKey, name, REG_SZ, values[index].c_str(), -1);
            }
            registry->CloseKey(listKey);
        }
    };
    StringListSaver::Save(
        key, "ExtensionOrder", registry, ExtensionOrder);
    StringListSaver::Save(
        key, "RemovedExtensions", registry, RemovedExtensions);
    StringListSaver::Save(
        key, "RegisteredViewers", registry, RegisteredViewerKeys);
    std::vector<std::string> customPackages;
    for (size_t index = 0; index < CustomPackages.size(); ++index)
    {
        std::string packageDirectory;
        if (ToUtf8(CustomPackages[index], &packageDirectory))
            customPackages.push_back(packageDirectory);
    }
    StringListSaver::Save(
        key, "ExtensionManifests", registry, customPackages);
}

void PackageManager::Refresh()
{
    if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
        return;
    // Runtime providers register and unregister through the same callback that
    // is used for user-requested catalog refreshes. During load-on-start those
    // callbacks arrive once per runtime provider; coalesce them into the one
    // final refresh requested by PLUGINEVENT_STARTUPCOMPLETE.
    if (RefreshDeferred)
    {
        RefreshPending = TRUE;
        return;
    }

    // The host registers this temporary service before unloading any plug-in.
    // Rebuilding and reactivating the complete extension catalog while runtime
    // providers are being removed is both wasted work and can repeat once per
    // provider, substantially extending shutdown.
    if (General != NULL)
    {
        CSalamanderServiceQuery query;
        CSalamanderServiceResult result;
        memset(&query, 0, sizeof(query));
        memset(&result, 0, sizeof(result));
        query.ServiceId = SALAMANDER_SERVICE_SHUTDOWN_PROGRESS;
        query.MinimumVersion = SALAMANDER_SHUTDOWN_PROGRESS_VERSION_1_0;
        if (General->QueryService(&query, &result))
        {
            RefreshPending = FALSE;
            return;
        }
    }

    // Sally has no shutdown-progress service. A runtime plugin can therefore
    // unregister while the Salamatrix FS panel is still open. Rebuilding the
    // catalog would delete package objects under that live listing.
    if (FileSystem != NULL && FileSystem->HasLiveFileSystems())
    {
        if (RefreshInProgress || ActiveHostDispatches != 0 ||
            ActiveExecutions != 0)
        {
            RefreshPending = TRUE;
            return;
        }
        RefreshInProgress = TRUE;
        RefreshPending = FALSE;
        const BOOL becameUsable = ReevaluateRuntimeUsability();
        ResolveDependenciesAndActivate();
        UnregisterToolbarButtons();
        RegisterToolbarButtons();
        if (General != NULL)
            General->PostPluginMenuChanged();
        if (becameUsable)
            FileSystem->RefreshLiveFileSystems();
        RefreshInProgress = FALSE;
        if (RefreshPending && ActiveHostDispatches == 0 &&
            ActiveExecutions == 0)
            Refresh();
        return;
    }

    // A package execution or modal host call keeps its Package context alive
    // while Windows pumps messages. Runtime/provider notifications can request
    // another catalog refresh from that nested loop. Defer it until the whole
    // package operation unwinds; deleting the package here would invalidate
    // the execution/dispatch context and its UI resources.
    if (RefreshInProgress || ActiveHostDispatches != 0 ||
        ActiveExecutions != 0)
    {
        RefreshPending = TRUE;
        return;
    }
    RefreshInProgress = TRUE;
    RefreshPending = FALSE;
    ApplyPendingExtensionInstalls();
    ReportStartupProgress(
        ssppDiscoveringExtensions, NULL, 0,
        static_cast<int>(Roots.size() + CustomPackages.size()));
    // Toolbar registrations outlive the package objects that contributed
    // them.  Drop them before rebuilding the package list so a runtime
    // availability refresh cannot leave stale or missing Extension Bar
    // entries behind.
    UnregisterToolbarButtons();
    RemovePackages();
    for (size_t index = 0; index < Roots.size(); ++index)
        DiscoverRoot(Roots[index]);
    for (size_t index = 0; index < CustomPackages.size(); ++index)
    {
        std::wstring parent = CustomPackages[index];
        size_t slash = parent.find_last_of(L"\\/");
        if (slash != std::wstring::npos)
        {
            parent.erase(slash);
            DiscoverDirectory(parent, &CustomPackages[index]);
        }
    }
    ResolveDependenciesAndActivate();
    ApplyUserOrder();
    RegisterToolbarButtons();
    if (General != NULL)
        General->PostPluginMenuChanged();
    RefreshInProgress = FALSE;
    StartExtensionInstallWatch();
    if (RefreshPending && ActiveHostDispatches == 0 &&
        ActiveExecutions == 0)
        Refresh();
}

void PackageManager::DiscoverRoot(const std::wstring& root)
{
    if (!root.empty())
        DiscoverDirectory(root);
}

void PackageManager::DiscoverDirectory(
    const std::wstring& directory,
    const std::wstring* onlyPackage)
{
    std::wstring pattern = directory + L"\\*";
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW(pattern.c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do
    {
        if (wcscmp(data.cFileName, L".") == 0 || wcscmp(data.cFileName, L"..") == 0)
            continue;
        std::wstring path = directory + L"\\" + data.cFileName;
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        {
            if (onlyPackage != NULL &&
                _wcsicmp(path.c_str(), onlyPackage->c_str()) != 0)
                continue;
            std::wstring manifestPath = path + L"\\extension.json";
            std::string json;
            if (ReadUtf8File(manifestPath, &json))
            {
                CExtensionManifest manifest;
                CExtensionManifestError error;
                if (manifest.Parse(json.data(), json.size(), error) &&
                    !IsRemoved(manifest.Id) &&
                    CExtensionManifest::IsSafeRelativeEntryPoint(manifest.EntryPoint))
                {
                    const std::string baseName = manifest.Name;
                    const std::string preferred =
                        CurrentSalamanderLocale(General);
                    int selectedLocale = -1;
                    int bestLocaleScore = 0;
                    for (size_t localeIndex = 0;
                         localeIndex < manifest.Locales.size();
                         ++localeIndex)
                    {
                        const int score = LocaleMatchScore(
                            manifest.Locales[localeIndex].Language,
                            preferred);
                        if (score > bestLocaleScore)
                        {
                            selectedLocale =
                                static_cast<int>(localeIndex);
                            bestLocaleScore = score;
                        }
                    }
                    if (selectedLocale >= 0)
                    {
                        std::wstring localeRelative;
                        std::string localeJson;
                        CExtensionManifestLocaleText localized;
                        CExtensionManifestError localeError;
                        if (ToWide(
                                manifest.Locales[selectedLocale].File,
                                &localeRelative) &&
                            ReadUtf8File(
                                path + L"\\" + localeRelative,
                                &localeJson) &&
                            CExtensionManifest::ParseLocaleText(
                                localeJson.data(), localeJson.size(),
                                localized, localeError))
                        {
                            if (!localized.Name.empty())
                                manifest.Name = localized.Name;
                            if (!localized.Description.empty())
                                manifest.Description = localized.Description;
                            for (size_t commandIndex = 0;
                                 commandIndex < manifest.Commands.size();
                                 ++commandIndex)
                            {
                                const char* title =
                                    FindLocalizedCommandTitle(
                                        localized,
                                        manifest.Commands[commandIndex].Id);
                                if (title != NULL)
                                    manifest.Commands[commandIndex].Title = title;
                                else if (
                                    manifest.Commands[commandIndex].Title ==
                                    baseName)
                                    manifest.Commands[commandIndex].Title =
                                        manifest.Name;
                            }
                            for (size_t settingIndex = 0;
                                 settingIndex < manifest.Settings.size();
                                 ++settingIndex)
                            {
                                CExtensionManifestSetting& setting =
                                    manifest.Settings[settingIndex];
                                const CExtensionManifestLocalizedSetting*
                                    translated = FindLocalizedSetting(
                                        localized, setting.Key);
                                if (translated == NULL)
                                    continue;
                                if (!translated->Label.empty())
                                    setting.Label = translated->Label;
                                if (!translated->Description.empty())
                                    setting.Description =
                                        translated->Description;
                                if (!translated->Group.empty())
                                    setting.Group = translated->Group;
                            }
                            for (size_t fsIndex = 0; fsIndex < manifest.FileSystems.size(); ++fsIndex)
                            {
                                CExtensionManifestFileSystem& fileSystem = manifest.FileSystems[fsIndex];
                                const CExtensionManifestLocalizedFileSystem* translatedFs =
                                    FindLocalizedFileSystem(localized, fileSystem.Id);
                                if (translatedFs == NULL)
                                    continue;
                                if (!translatedFs->Name.empty())
                                    fileSystem.Name = translatedFs->Name;
                                for (size_t itemIndex = 0; itemIndex < fileSystem.RootItems.size(); ++itemIndex)
                                {
                                    CExtensionManifestFileSystem::RootItem& item = fileSystem.RootItems[itemIndex];
                                    const CExtensionManifestLocalizedFileSystemRootItem* translatedItem =
                                        FindLocalizedFileSystemRootItem(*translatedFs, item.Id);
                                    if (translatedItem != NULL)
                                        item.Name = translatedItem->Name;
                                }
                                for (size_t columnIndex = 0; columnIndex < fileSystem.Columns.size(); ++columnIndex)
                                {
                                    CExtensionManifestFileSystem::Column& column = fileSystem.Columns[columnIndex];
                                    const CExtensionManifestLocalizedFileSystemColumn* translatedColumn =
                                        FindLocalizedFileSystemColumn(*translatedFs, column.Id);
                                    if (translatedColumn == NULL)
                                        continue;
                                    if (!translatedColumn->Name.empty())
                                        column.Name = translatedColumn->Name;
                                    if (!translatedColumn->Description.empty())
                                        column.Description = translatedColumn->Description;
                                }
                                for (size_t actionIndex = 0; actionIndex < fileSystem.Actions.size(); ++actionIndex)
                                {
                                    CExtensionManifestFileSystem::Action& action = fileSystem.Actions[actionIndex];
                                    if (action.Separator)
                                        continue;
                                    const CExtensionManifestLocalizedFileSystemAction* translatedAction =
                                        FindLocalizedFileSystemAction(*translatedFs, action.Id);
                                    if (translatedAction != NULL)
                                        action.Title = translatedAction->Title;
                                }
                            }
                        }
                    }
                    for (size_t commandIndex = 0;
                         commandIndex < manifest.Commands.size();
                         ++commandIndex)
                    {
                        CExtensionManifestCommand& command =
                            manifest.Commands[commandIndex];
                        if (command.Enabled &&
                            !command.RequiresExecutable.empty() &&
                            !IsExecutableAvailable(
                                command.RequiresExecutable))
                        {
                            command.Enabled = false;
                        }
                    }
                    if (General != NULL)
                    {
                        const std::string ownerKey = "extension:" + manifest.Id;
                        for (size_t fsIndex = 0; fsIndex < manifest.FileSystems.size(); ++fsIndex)
                        {
                            const CExtensionManifestFileSystem& fileSystem = manifest.FileSystems[fsIndex];
                            for (size_t columnIndex = 0; columnIndex < fileSystem.Columns.size(); ++columnIndex)
                            {
                                const CExtensionManifestFileSystem::Column& column = fileSystem.Columns[columnIndex];
                                const std::string stableId = fileSystem.Id + "/" + column.Id;
                                General->RegisterPanelColumnDefinition(
                                    ownerKey.c_str(), manifest.Name.c_str(), stableId.c_str(),
                                    column.Name.c_str(), column.Description.c_str());
                            }
                        }
                    }
                    Package* package = new Package(this);
                    package->Manifest = manifest;
                    package->InitialCommands = manifest.Commands;
                    package->Directory = path;
                    package->EntryPoint = path + L"\\";
                    std::wstring relative;
                    ToWide(manifest.EntryPoint, &relative);
                    package->EntryPoint += relative;
                    package->Id = manifest.Id;
                    package->SettingsReady =
                        Settings::ApplyMigrations(
                            Storage, package->Id.c_str(),
                            manifest.SettingsVersion,
                            manifest.SettingsMigrations) &&
                        Settings::MaterializeDefaults(
                            Storage, package->Id.c_str(),
                            manifest.Settings);
                    ToUtf8(package->EntryPoint, &package->EntryPointUtf8);
                    std::wstring icon = path + L"\\";
                    std::wstring iconRelative;
                    if (!manifest.Icon.empty() && ToWide(manifest.Icon, &iconRelative))
                    {
                        std::string iconUtf8;
                        ToUtf8(icon + iconRelative, &iconUtf8);
                        package->IconPath = iconUtf8;
                    }
                    if (!manifest.IconDark.empty() && ToWide(manifest.IconDark, &iconRelative))
                    {
                        std::string iconUtf8;
                        ToUtf8(icon + iconRelative, &iconUtf8);
                        package->IconDarkPath = iconUtf8;
                    }
                    Extensions::ExtensionDescriptor descriptor;
                    StringCchCopyA(descriptor.Id, _countof(descriptor.Id), manifest.Id.c_str());
                    StringCchCopyA(descriptor.Name, _countof(descriptor.Name), manifest.Name.c_str());
                    StringCchCopyA(descriptor.Version, _countof(descriptor.Version), manifest.Version.c_str());
                    StringCchCopyA(descriptor.RuntimeId, _countof(descriptor.RuntimeId), manifest.RuntimeId.c_str());
                    std::string displayEntryPoint = package->EntryPointUtf8;
                    MakeDisplayEntryPoint(package->EntryPoint, &displayEntryPoint);
                    StringCchCopyA(descriptor.EntryPoint, _countof(descriptor.EntryPoint), displayEntryPoint.c_str());
                    StringCchCopyA(descriptor.IconPath, _countof(descriptor.IconPath), package->IconPath.c_str());
                    StringCchCopyA(descriptor.IconDarkPath, _countof(descriptor.IconDarkPath), package->IconDarkPath.c_str());
                    StringCchCopyA(descriptor.HomePageUrl, _countof(descriptor.HomePageUrl), manifest.HomePageUrl.c_str());
                    if (manifest.SecurityDeclared)
                    {
                        StringCchCopyA(descriptor.NetworkAccess, _countof(descriptor.NetworkAccess), manifest.NetworkAccess.c_str());
                        StringCchCopyA(descriptor.ExternalProcesses, _countof(descriptor.ExternalProcesses), manifest.ExternalProcesses.c_str());
                        StringCchCopyA(descriptor.ScriptExecution, _countof(descriptor.ScriptExecution), manifest.ScriptExecution.c_str());
                        StringCchCopyA(descriptor.ActiveWebContent, _countof(descriptor.ActiveWebContent), manifest.ActiveWebContent.c_str());
                        StringCchCopyA(descriptor.Elevation, _countof(descriptor.Elevation), manifest.Elevation.c_str());
                    }
                    descriptor.Flags = Extensions::ExtensionFlagManifest |
                                       Extensions::ExtensionFlagPackage |
                                       Extensions::ExtensionFlagPersistent;
                    if (!manifest.Commands.empty())
                        descriptor.Flags |= Extensions::ExtensionFlagMenuExtension;
                    if (!manifest.Viewers.empty())
                        descriptor.Flags |= Extensions::ExtensionFlagViewer;
                    if (!manifest.FileSystems.empty())
                        descriptor.Flags |= Extensions::ExtensionFlagFileSystem;
                    if (!manifest.ConfigurationHandler.empty())
                        descriptor.Flags |= Extensions::ExtensionFlagConfiguration;
                    BOOL enabled = TRUE;
                    if (Storage != NULL &&
                        Storage->GetValueType(
                            package->Id.c_str(), "salamatrix.enabled") ==
                            Storage::StorageValueBoolean)
                    {
                        Storage->GetBoolean(
                            package->Id.c_str(), "salamatrix.enabled",
                            &enabled);
                    }
                    if (!enabled)
                        descriptor.Flags |= Extensions::ExtensionFlagDisabled;
                    bool registeredRuntime = false;
                    bool availableRuntime = false;
                    for (int adapterIndex = 0;
                         adapterIndex < Runtimes->GetAdapterCount();
                         ++adapterIndex)
                    {
                        Runtime::IRuntimeAdapter* adapter =
                            Runtimes->GetAdapter(adapterIndex);
                        const Runtime::RuntimeAdapterDescriptor* runtimeDescriptor =
                            adapter != NULL ? adapter->GetDescriptor() : NULL;
                        if (runtimeDescriptor != NULL &&
                            runtimeDescriptor->RuntimeId != NULL &&
                            _stricmp(runtimeDescriptor->RuntimeId,
                                     manifest.RuntimeId.c_str()) == 0 &&
                            runtimeDescriptor->RuntimeVersion >=
                                manifest.MinimumRuntimeVersion)
                        {
                            registeredRuntime = true;
                            availableRuntime = adapter->IsAvailable() != FALSE;
                            break;
                        }
                    }
                    if (!registeredRuntime)
                        descriptor.Flags |= Extensions::ExtensionFlagRuntimeUnavailable;
                    else if (!availableRuntime)
                        descriptor.Flags |= Extensions::ExtensionFlagRuntimeExecutableUnavailable;

                    if ((!registeredRuntime || !availableRuntime) &&
                        _stricmp(manifest.RuntimeId.c_str(), "Automation.JScript") == 0 &&
                        QueryScriptRunner(General) != NULL)
                    {
                        // The legacy JScript provider is owned by Automation.
                        // Its public ScriptRunner service is sufficient for
                        // one-shot extension commands even if compatibility
                        // adapter discovery or availability raced startup.
                        descriptor.Flags &=
                            ~(Extensions::ExtensionFlagRuntimeUnavailable |
                              Extensions::ExtensionFlagRuntimeExecutableUnavailable);
                        registeredRuntime = true;
                        availableRuntime = true;
                    }
                    package->RuntimeUsable = registeredRuntime && availableRuntime;
                    package->Descriptor = descriptor;
                    if (Extensions->RegisterExtension(&descriptor, LifecycleCallback, package))
                    {
                        std::vector<Extensions::ExtensionSettingInfo> settings;
                        for (size_t setting = 0; setting < manifest.Settings.size(); ++setting)
                        {
                            const CExtensionManifestSetting& source = manifest.Settings[setting];
                            Extensions::ExtensionSettingInfo target;
                            StringCchCopyA(target.Key, _countof(target.Key), source.Key.c_str());
                            StringCchCopyA(target.Label, _countof(target.Label), source.Label.c_str());
                            StringCchCopyA(target.Description, _countof(target.Description), source.Description.c_str());
                            StringCchCopyA(target.Group, _countof(target.Group), source.Group.c_str());
                            target.Order = source.Order;
                            target.Width = source.Width;
                            target.Multiline = source.Multiline ? TRUE : FALSE;
                            target.Type = source.Type == ExtensionManifestSettingInteger
                                              ? Extensions::ExtensionSettingInteger
                                              : source.Type == ExtensionManifestSettingBoolean
                                                    ? Extensions::ExtensionSettingBoolean
                                                    : Extensions::ExtensionSettingString;
                            settings.push_back(target);
                        }
                        Extensions->SetExtensionSettingsSchema(
                            package->Id.c_str(),
                            settings.empty() ? NULL : &settings[0],
                            static_cast<int>(settings.size()));
                        for (size_t command = 0; command < manifest.Commands.size(); ++command)
                        {
                            int id = 0x62000000 + static_cast<int>(Packages.size() * 64 + command + 1);
                            package->CommandIds.push_back(id);
                            package->CommandHotKeys.push_back(0);
                            std::wstring commandIcon;
                            const std::string& declaredIcon =
                                !manifest.Commands[command].Icon.empty()
                                    ? manifest.Commands[command].Icon
                                    : manifest.Icon;
                            std::string commandIconUtf8 = package->IconPath;
                            if (!declaredIcon.empty() && ToWide(declaredIcon, &commandIcon))
                                ToUtf8(path + L"\\" + commandIcon, &commandIconUtf8);
                            package->CommandIconPaths.push_back(commandIconUtf8);
                            std::wstring commandIconDark;
                            const std::string declaredIconDark =
                                !manifest.Commands[command].IconDark.empty()
                                    ? manifest.Commands[command].IconDark
                                    : manifest.Commands[command].Icon.empty()
                                          ? manifest.IconDark
                                          : std::string();
                            std::string commandIconDarkUtf8;
                            if (!declaredIconDark.empty() &&
                                ToWide(declaredIconDark, &commandIconDark))
                            {
                                ToUtf8(path + L"\\" + commandIconDark,
                                       &commandIconDarkUtf8);
                            }
                            package->CommandIconDarkPaths.push_back(
                                commandIconDarkUtf8);
                        }
                        package->InitialCommandIds = package->CommandIds;
                        package->InitialCommandHotKeys = package->CommandHotKeys;
                        package->InitialCommandIconPaths = package->CommandIconPaths;
                        package->InitialCommandIconDarkPaths =
                            package->CommandIconDarkPaths;
                        Packages.push_back(package);
                    }
                    else
                    {
                        delete package;
                    }
                }
            }
            if (onlyPackage == NULL)
                DiscoverDirectory(path);
        }
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

void PackageManager::ResolveDependenciesAndActivate()
{
    if (Extensions == NULL)
        return;

    for (size_t index = 0; index < Packages.size(); ++index)
    {
        Package* package = Packages[index];
        const char* progressDetail = package->Manifest.Name.empty()
                                         ? package->Id.c_str()
                                         : package->Manifest.Name.c_str();
        ReportStartupProgress(
            ssppRegisteringExtensions, progressDetail,
            static_cast<int>(index + 1), static_cast<int>(Packages.size()));
        bool dependencyUnavailable = false;
        for (size_t dependencyIndex = 0;
             dependencyIndex < package->Manifest.Dependencies.size();
             ++dependencyIndex)
        {
            const std::string& dependencyId =
                package->Manifest.Dependencies[dependencyIndex];
            Package* dependency = NULL;
            for (size_t candidate = 0; candidate < Packages.size(); ++candidate)
            {
                if (_stricmp(
                        Packages[candidate]->Id.c_str(),
                        dependencyId.c_str()) == 0)
                {
                    dependency = Packages[candidate];
                    break;
                }
            }
            if (dependency == NULL || !dependency->RuntimeUsable ||
                !dependency->SettingsReady ||
                (dependency->Descriptor.Flags &
                 Extensions::ExtensionFlagDisabled) != 0)
            {
                dependencyUnavailable = true;
                break;
            }
        }
        if (dependencyUnavailable)
            package->Descriptor.Flags |=
                Extensions::ExtensionFlagDependencyUnavailable;
        else
            package->Descriptor.Flags &=
                ~Extensions::ExtensionFlagDependencyUnavailable;
        Extensions->RegisterExtension(
            &package->Descriptor, LifecycleCallback, package);

        if (!package->Manifest.FileSystems.empty())
        {
            ReportStartupProgress(
                ssppRegisteringFileSystems, progressDetail,
                static_cast<int>(index + 1), static_cast<int>(Packages.size()));
        }
        bool hasMenuCommand = false;
        for (size_t commandIndex = 0;
             commandIndex < package->Manifest.Commands.size(); ++commandIndex)
        {
            const std::string& placement =
                package->Manifest.Commands[commandIndex].Menu;
            if (placement == "plugin" || placement == "both")
            {
                hasMenuCommand = true;
                break;
            }
        }
        if (hasMenuCommand)
        {
            ReportStartupProgress(
                ssppRegisteringMenuCommands, progressDetail,
                static_cast<int>(index + 1), static_cast<int>(Packages.size()));
        }
    }

    for (size_t index = 0; index < Packages.size(); ++index)
    {
        Package* package = Packages[index];
        const char* progressDetail = package->Manifest.Name.empty()
                                         ? package->Id.c_str()
                                         : package->Manifest.Name.c_str();
        const DWORD blocked =
            Extensions::ExtensionFlagDisabled |
            Extensions::ExtensionFlagRuntimeUnavailable |
            Extensions::ExtensionFlagRuntimeExecutableUnavailable |
            Extensions::ExtensionFlagDependencyUnavailable;
        const bool needsPersistentWorker =
            !package->Manifest.EventsDeclared ||
            !package->Manifest.Events.empty();
        if (needsPersistentWorker && package->SettingsReady &&
            (package->Descriptor.Flags & blocked) == 0)
        {
            ReportStartupProgress(
                ssppActivatingExtensions, progressDetail,
                static_cast<int>(index + 1), static_cast<int>(Packages.size()));
            Extensions->ActivateExtension(package->Id.c_str());
        }
    }
}

void PackageManager::RemovePackages()
{
    // UnregisterExtension runs the extension lifecycle callback, and Deactivate
    // rebuilds toolbar buttons by walking Packages. Detach the vector first so
    // that callback cannot load a package this loop has already deleted.
    std::vector<Package*> removing;
    removing.swap(Packages);
    for (size_t index = 0; index < removing.size(); ++index)
    {
        Package* package = removing[index];
        if (package == NULL)
            continue;
        const char* progressDetail = package->Manifest.Name.empty()
                                         ? package->Id.c_str()
                                         : package->Manifest.Name.c_str();
        InterlockedExchange(&package->Stopping, TRUE);
        if (Extensions != NULL)
        {
            ReportShutdownProgress(
                ssdpUnregisteringExtensions, progressDetail,
                static_cast<int>(index + 1),
                static_cast<int>(removing.size()));
            Extensions->UnregisterExtension(package->Id.c_str(), package);
        }
        ReleaseEventSubscriptions(package);
        ReportShutdownProgress(
            ssdpStoppingExtensionRuntimes, progressDetail,
            static_cast<int>(index + 1),
            static_cast<int>(removing.size()));
        StopSession(package);
        ReportShutdownProgress(
            ssdpClosingExtensionWindows, progressDetail,
            static_cast<int>(index + 1),
            static_cast<int>(removing.size()));
        ReleaseProgress(package);
        ReleaseDialogs(package);
        delete package;
        removing[index] = NULL;
    }
}

CPluginInterfaceForMenuExtAbstract* PackageManager::GetMenuExtension()
{
    return Menu;
}

CPluginInterfaceForViewerAbstract* PackageManager::GetViewerExtension()
{
    return Viewer;
}

CPluginInterfaceForFSAbstract* PackageManager::GetFileSystemExtension()
{
    return FileSystem;
}

void PackageManager::RegisterViewerMasks(CSalamanderConnectAbstract* salamander)
{
    if (salamander == NULL)
        return;
    for (size_t packageIndex = 0; packageIndex < Packages.size(); ++packageIndex)
    {
        Package* package = Packages[packageIndex];
        // Viewer masks and identities are declarative manifest metadata and
        // must be published during Connect even when the independent runtime
        // provider connects later in startup. RunViewer still requires a
        // usable runtime before dispatching the handler.
        if (package == NULL ||
            (package->Descriptor.Flags &
             Extensions::ExtensionFlagDisabled) != 0)
            continue;
        if (!package->Manifest.Viewers.empty())
        {
            const char* progressDetail = package->Manifest.Name.empty()
                                             ? package->Id.c_str()
                                             : package->Manifest.Name.c_str();
            ReportStartupProgress(
                ssppRegisteringViewers, progressDetail,
                static_cast<int>(packageIndex + 1),
                static_cast<int>(Packages.size()));
        }
        for (size_t viewerIndex = 0;
             viewerIndex < package->Manifest.Viewers.size(); ++viewerIndex)
        {
            const CExtensionManifestViewer& viewer =
                package->Manifest.Viewers[viewerIndex];
            std::string label = package->Manifest.Name;
            if (!viewer.Name.empty())
            {
                label += " - ";
                label += viewer.Name;
            }
            std::string group;
            const auto registerGroup = [&]()
            {
                if (group.empty())
                    return;
                const std::string key = package->Id + "|" + viewer.Handler + "|" + group;
                const bool firstRegistration =
                    std::find(RegisteredViewerKeys.begin(), RegisteredViewerKeys.end(), key) ==
                    RegisteredViewerKeys.end();

                // The non-forced call handles a fresh Salamatrix plug-in
                // installation and refreshes the label of an exact existing
                // association. The forced call is made only once for a newly
                // discovered extension viewer, so a later user removal stays
                // respected.
                salamander->AddViewerWithLabel(group.c_str(), FALSE, label.c_str());
                if (firstRegistration)
                {
                    salamander->AddViewerWithLabel(group.c_str(), TRUE, label.c_str());
                    RegisteredViewerKeys.push_back(key);
                }
                group.clear();
            };
            for (size_t patternIndex = 0;
                 patternIndex < viewer.Patterns.size(); ++patternIndex)
            {
                const std::string& pattern = viewer.Patterns[patternIndex];
                if (!group.empty() && group.size() + pattern.size() + 1 > 190)
                    registerGroup();
                if (!group.empty())
                    group += ";";
                group += pattern;
            }
            registerGroup();
        }
    }
}

void PackageManager::SetRefreshDeferred(BOOL deferred)
{
    if (RefreshDeferred == deferred)
        return;
    RefreshDeferred = deferred;
    if (!RefreshDeferred && RefreshPending)
        Refresh();
}

void PackageManager::CompleteStartupRefreshBatch()
{
    RefreshDeferred = FALSE;
    StartExtensionInstallWatch();
    if (!RefreshPending)
        return;

    // The requests coalesced by PLUGINEVENT_STARTUPBATCHBEGIN come from
    // runtime providers registering during the load-on-start pass. The
    // manifests and package objects have already been loaded while restoring
    // configuration, so do not run Refresh(): it would tear down live file
    // systems and briefly blank every extension panel. Re-evaluate only the
    // runtime-dependent flags and activate packages that just became usable.
    RefreshPending = FALSE;
    const BOOL becameUsable = ReevaluateRuntimeUsability();
    ResolveDependenciesAndActivate();
    UnregisterToolbarButtons();
    RegisterToolbarButtons();
    if (General != NULL)
        General->PostPluginMenuChanged();
    if (becameUsable && FileSystem != NULL)
        FileSystem->RefreshLiveFileSystems();
}

BOOL PackageManager::ReevaluateRuntimeUsability()
{
    BOOL becameUsable = FALSE;
    if (Runtimes == NULL)
        return FALSE;
    for (size_t packageIndex = 0; packageIndex < Packages.size(); ++packageIndex)
    {
        Package* package = Packages[packageIndex];
        if (package == NULL)
            continue;

        const BOOL wasUsable = package->RuntimeUsable;
        bool registeredRuntime = false;
        bool availableRuntime = false;
        for (int adapterIndex = 0; adapterIndex < Runtimes->GetAdapterCount(); ++adapterIndex)
        {
            Runtime::IRuntimeAdapter* adapter = Runtimes->GetAdapter(adapterIndex);
            const Runtime::RuntimeAdapterDescriptor* descriptor =
                adapter != NULL ? adapter->GetDescriptor() : NULL;
            if (descriptor != NULL && descriptor->RuntimeId != NULL &&
                _stricmp(descriptor->RuntimeId, package->Manifest.RuntimeId.c_str()) == 0 &&
                descriptor->RuntimeVersion >= package->Manifest.MinimumRuntimeVersion)
            {
                registeredRuntime = true;
                availableRuntime = adapter->IsAvailable() != FALSE;
                break;
            }
        }
        if ((!registeredRuntime || !availableRuntime) &&
            _stricmp(package->Manifest.RuntimeId.c_str(), "Automation.JScript") == 0 &&
            QueryScriptRunner(General) != NULL)
        {
            registeredRuntime = true;
            availableRuntime = true;
        }

        package->Descriptor.Flags &=
            ~(Extensions::ExtensionFlagRuntimeUnavailable |
              Extensions::ExtensionFlagRuntimeExecutableUnavailable);
        if (!registeredRuntime)
            package->Descriptor.Flags |= Extensions::ExtensionFlagRuntimeUnavailable;
        else if (!availableRuntime)
            package->Descriptor.Flags |= Extensions::ExtensionFlagRuntimeExecutableUnavailable;
        package->RuntimeUsable = registeredRuntime && availableRuntime;
        if (!wasUsable && package->RuntimeUsable)
            becameUsable = TRUE;
    }
    return becameUsable;
}

BOOL WINAPI PackageManager::LifecycleCallback(
    void* context, Extensions::ExtensionAction action, const Extensions::ExtensionInfo* info)
{
    Package* package = static_cast<Package*>(context);
    if (package == NULL || package->Owner == NULL || info == NULL)
        return FALSE;
    return action == Extensions::ExtensionActionActivate
               ? package->Owner->Activate(package)
               : package->Owner->Deactivate(package);
}

BOOL WINAPI PackageManager::RefreshCallback(void* context)
{
    PackageManager* manager = static_cast<PackageManager*>(context);
    if (manager == NULL)
        return FALSE;
    manager->Refresh();
    return TRUE;
}

DWORD WINAPI PackageManager::PumpThreadProc(void* context)
{
    Package* package = static_cast<Package*>(context);
    while (package != NULL && package->Session != NULL && package->Session->IsAlive())
        package->Session->Pump(250);
    return 0;
}

BOOL PackageManager::Activate(Package* package)
{
    if (package == NULL || package->Session != NULL)
        return package != NULL;
    InterlockedExchange(&package->Stopping, FALSE);
    Runtime::IRuntimeAdapter* adapter = Runtimes->FindAdapter(
        package->Manifest.RuntimeId.c_str(), package->Manifest.MinimumRuntimeVersion);
    if (adapter == NULL || !adapter->IsAvailable())
        return FALSE;
    Runtime::RuntimeExecutionRequest request;
    request.ExtensionId = package->Id.c_str();
    request.EntryPoint = package->EntryPoint.c_str();
    request.ParentWindow = InteractiveParentWindow(General);
    request.Flags = Runtime::RuntimeExecutionFlagPersistentWorker |
                    Runtime::RuntimeExecutionFlagUseWorkerBootstrap;
    request.HostDispatch = HostDispatch;
    request.HostDispatchContext = package;
    if (!adapter->StartPersistent(&request, &package->Session) || package->Session == NULL)
        return FALSE;
    if (!package->Session->IsAlive())
    {
        package->Session->Release();
        package->Session = NULL;
        return FALSE;
    }
    package->PumpThread = CreateThread(NULL, 0, PumpThreadProc, package, 0, NULL);
    if (package->PumpThread == NULL)
    {
        package->Session->Stop();
        package->Session->Release();
        package->Session = NULL;
        return FALSE;
    }
    return TRUE;
}

BOOL PackageManager::Deactivate(Package* package)
{
    if (package == NULL)
        return TRUE;
    InterlockedExchange(&package->Stopping, TRUE);
    ReleaseEventSubscriptions(package);
    StopSession(package);
    ReleaseDialogs(package);
    if (package->CommandsChanged &&
        InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) == FALSE)
    {
        bool listed = false;
        for (size_t index = 0; index < Packages.size(); ++index)
        {
            if (Packages[index] == package)
            {
                listed = true;
                break;
            }
        }
        // RemovePackages has already taken this package out of Packages.
        // Rebuilding toolbars here would either see an empty list or, if the
        // package were still present, walk siblings that have been deleted.
        if (!listed)
            return TRUE;
        UnregisterToolbarButtons();
        package->Manifest.Commands = package->InitialCommands;
        package->CommandIds = package->InitialCommandIds;
        package->CommandHotKeys = package->InitialCommandHotKeys;
        package->CommandIconPaths = package->InitialCommandIconPaths;
        package->CommandIconDarkPaths = package->InitialCommandIconDarkPaths;
        package->CommandsChanged = FALSE;
        RefreshContributionFlags(package);
        RegisterToolbarButtons();
        if (General != NULL)
            General->PostPluginMenuChanged();
    }
    return TRUE;
}

void PackageManager::RefreshContributionFlags(Package* package)
{
    if (package == NULL)
        return;
    const DWORD contributionMask =
        Extensions::ExtensionFlagMenuExtension |
        Extensions::ExtensionFlagViewer |
        Extensions::ExtensionFlagFileSystem |
        Extensions::ExtensionFlagConfiguration;
    DWORD flags = package->Descriptor.Flags & ~contributionMask;
    if (!package->Manifest.Commands.empty())
        flags |= Extensions::ExtensionFlagMenuExtension;
    if (!package->Manifest.Viewers.empty())
        flags |= Extensions::ExtensionFlagViewer;
    if (!package->Manifest.FileSystems.empty())
        flags |= Extensions::ExtensionFlagFileSystem;
    if (!package->Manifest.ConfigurationHandler.empty())
        flags |= Extensions::ExtensionFlagConfiguration;
    if (flags == package->Descriptor.Flags)
        return;
    package->Descriptor.Flags = flags;
    if (Extensions != NULL)
        Extensions->RegisterExtension(
            &package->Descriptor, LifecycleCallback, package);
}

void PackageManager::StopSession(Package* package)
{
    if (package == NULL)
        return;
    InterlockedExchange(&package->Stopping, TRUE);
    if (package->Session != NULL)
        package->Session->Stop();
    if (package->PumpThread != NULL)
    {
        // Do not release the session or package after a timed wait. Its pump
        // may be synchronously waiting for HostDispatchOnMainThread; dispatch
        // that sent message while joining so no thread and no callback can
        // outlive the package or the Salamatrix module.
        Runtime::WaitForThreadWithSentMessageDispatch(
            package->PumpThread,
            General != NULL ? General->GetMainWindowHWND() : NULL);
        CloseHandle(package->PumpThread);
        package->PumpThread = NULL;
    }
    if (package->Session != NULL)
    {
        package->Session->Release();
        package->Session = NULL;
    }
}

void PackageManager::CancelFileSystemListingForShutdown(
    const std::string& packageId)
{
    if (General == NULL || packageId.empty())
        return;

    CSalamanderServiceQuery query;
    CSalamanderServiceResult result;
    memset(&query, 0, sizeof(query));
    memset(&result, 0, sizeof(result));
    query.ServiceId = SALAMANDER_SERVICE_SHUTDOWN_PROGRESS;
    query.MinimumVersion = SALAMANDER_SHUTDOWN_PROGRESS_VERSION_1_0;
    if (!General->QueryService(&query, &result))
        return;

    for (size_t index = 0; index < Packages.size(); ++index)
    {
        Package* package = Packages[index];
        if (package != NULL &&
            _stricmp(package->Id.c_str(), packageId.c_str()) == 0)
        {
            InterlockedExchange(&package->Stopping, TRUE);
            // Do not release the session here: the listing worker still owns
            // its current call.  RemovePackages()/StopSession() joins and
            // releases it after the worker has unwound.
            if (package->Session != NULL)
                package->Session->Stop();
            return;
        }
    }
}

void PackageManager::ReleaseEventSubscriptions(Package* package)
{
    if (package == NULL)
        return;
    if (Events != NULL)
    {
        for (size_t index = 0;
             index < package->EventSubscriptions.size(); ++index)
            Events->Unsubscribe(package->EventSubscriptions[index]);
    }
    package->EventSubscriptions.clear();
}

void PackageManager::ReleaseDialogs(Package* package)
{
    if (package == NULL)
        return;
    for (size_t index = 0; index < package->Dialogs.size(); ++index)
    {
        Package::RuntimeDialog* binding = package->Dialogs[index];
        UI::IDialog* dialog = binding != NULL ? binding->Dialog : NULL;
        if (dialog != NULL && UI != NULL)
        {
            dialog->SetEventCallback(NULL, NULL);
            UI->DestroyDialog(dialog);
        }
        delete binding;
    }
    package->Dialogs.clear();
}

namespace
{
struct CngChecksumHasherSession;
void HashFileWithCngSessionDestroy(CngChecksumHasherSession* session);
}

void PackageManager::ReleaseChecksumHasher(Package* package)
{
    if (package == NULL)
        return;
    if (package->ChecksumHasherModule != NULL)
    {
        if (package->ChecksumHasher != NULL)
        {
            SalamanderChecksumDestroyHasherV1Function destroy =
                reinterpret_cast<SalamanderChecksumDestroyHasherV1Function>(
                    GetProcAddress(package->ChecksumHasherModule,
                                   SALAMANDER_CHECKSUM_DESTROY_HASHER_V1));
            if (destroy != NULL)
                destroy(package->ChecksumHasher);
        }
        FreeLibrary(package->ChecksumHasherModule);
    }
    else if (package->ChecksumHasher != NULL)
        HashFileWithCngSessionDestroy(
            static_cast<CngChecksumHasherSession*>(package->ChecksumHasher));
    package->ChecksumHasherModule = NULL;
    package->ChecksumHasher = NULL;
    package->ChecksumHasherId = 0;
    package->ChecksumHasherAlgorithms.clear();
}

void PackageManager::ReleaseProgress(Package* package)
{
    if (package == NULL)
        return;
    ReleaseChecksumHasher(package);
    if (package->OperationProgress != NULL && General != NULL)
    {
        void* session = package->OperationProgress;
        package->OperationProgress = NULL;
        package->OperationProgressId = 0;
        General->CloseOperationProgress(session);
    }
    if (package->Progress == NULL)
        return;
    package->Progress->Close();
    if (UI != NULL)
        UI->DestroyProgressDialog(package->Progress);
    package->Progress = NULL;
    package->ProgressId = 0;
}

BOOL PackageManager::ExecuteCommand(
    Package* package,
    CSalamanderForOperationsAbstract* operations,
    const char* commandId,
    const char* handler,
    const char* invocationJson)
{
    if (package == NULL || commandId == NULL || Runtimes == NULL)
        return FALSE;
    if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE ||
        InterlockedCompareExchange(&package->Stopping, FALSE, FALSE) != FALSE)
        return FALSE;
    // File-system listings run on a separate refresh thread while actions can
    // be showing a native progress dialog. They do not own package-level
    // operation state, so starting or finishing a listing must not release or
    // overwrite the active action's progress, checksum, or operation context.
    const BOOL backgroundFileSystemListing =
        _stricmp(commandId, "salamatrix.fileSystem.list") == 0;
    Runtime::IRuntimeAdapter* adapter = Runtimes->FindAdapter(
        package->Manifest.RuntimeId.c_str(), package->Manifest.MinimumRuntimeVersion);
    if (adapter == NULL || !adapter->IsAvailable())
    {
        if (_stricmp(package->Manifest.RuntimeId.c_str(), "Automation.JScript") == 0)
        {
            Automation::IScriptRunner* scriptRunner = QueryScriptRunner(General);
            if (scriptRunner != NULL)
            {
                Automation::GeneratedScriptRequest compatibilityRequest;
                compatibilityRequest.EntryPoint = package->EntryPoint.c_str();
                compatibilityRequest.RuntimeId = package->Manifest.RuntimeId.c_str();
                compatibilityRequest.ExtensionId = package->Id.c_str();
                compatibilityRequest.ParentWindow = InteractiveParentWindow(General);
                compatibilityRequest.TimeoutMs = 120000;
                compatibilityRequest.Operation = operations;
                Automation::GeneratedScriptResult compatibilityResult;
                BOOL executed = scriptRunner->ExecuteGenerated(
                    &compatibilityRequest, &compatibilityResult);
                if (!backgroundFileSystemListing)
                    package->Operations = NULL;
                if (executed)
                    return TRUE;
            }
        }
        NotifyRuntimeUnavailable(package);
        return FALSE;
    }
    Runtime::RuntimeExecutionRequest request;
    request.ExtensionId = package->Id.c_str();
    request.CommandId = commandId;
    request.CommandHandler = handler;
    request.InvocationJson = invocationJson;
    request.EntryPoint = package->EntryPoint.c_str();
    request.ParentWindow = InteractiveParentWindow(General);
    request.Flags = Runtime::RuntimeExecutionFlagUseWorkerBootstrap |
                    Runtime::RuntimeExecutionFlagOneShotWorker;
    request.HostDispatch = HostDispatch;
    request.HostDispatchContext = package;
    if (!backgroundFileSystemListing)
    {
        package->Operations = operations;
        ReleaseProgress(package);
    }
    Runtime::IRuntimeSession* session = NULL;
    if (!adapter->StartPersistent(&request, &session) || session == NULL)
    {
        const Runtime::RuntimeAdapterDescriptor* adapterDescriptor =
            adapter->GetDescriptor();
        if (adapterDescriptor == NULL ||
            (adapterDescriptor->Flags & Runtime::RuntimeAdapterFlagCompatibility) == 0)
        {
            if (!backgroundFileSystemListing)
                package->Operations = NULL;
            return FALSE;
        }
        Automation::IScriptRunner* scriptRunner = QueryScriptRunner(General);
        if (scriptRunner != NULL)
        {
            Automation::GeneratedScriptRequest compatibilityRequest;
            compatibilityRequest.EntryPoint = request.EntryPoint;
            compatibilityRequest.RuntimeId = package->Manifest.RuntimeId.c_str();
            compatibilityRequest.ExtensionId = package->Id.c_str();
            compatibilityRequest.ParentWindow = request.ParentWindow;
            compatibilityRequest.TimeoutMs = request.TimeoutMs;
            compatibilityRequest.Operation = operations;
            Automation::GeneratedScriptResult compatibilityResult;
            BOOL executed = scriptRunner->ExecuteGenerated(
                &compatibilityRequest, &compatibilityResult);
            if (!backgroundFileSystemListing)
                package->Operations = NULL;
            return executed;
        }
        if (!backgroundFileSystemListing)
            package->Operations = NULL;
        return FALSE;
    }

    const ULONGLONG startedAt = GetTickCount64();
    HWND mainWindow = General != NULL ? General->GetMainWindowHWND() : NULL;
    const DWORD uiThread = mainWindow != NULL ? GetWindowThreadProcessId(mainWindow, NULL) : 0;
    const bool onUiThread = uiThread != 0 && uiThread == GetCurrentThreadId();
    while (session->IsAlive())
    {
        if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE ||
            InterlockedCompareExchange(&package->Stopping, FALSE, FALSE) != FALSE)
        {
            session->Stop();
            break;
        }
        const bool zipProgressOpen = !backgroundFileSystemListing &&
                                     package->Progress != NULL && package->Progress->IsOpen();
        const bool operationOpen = !backgroundFileSystemListing &&
                                   package->OperationProgress != NULL;
        const ULONGLONG limit = zipProgressOpen ? 60ULL * 60ULL * 1000ULL
                                                : static_cast<ULONGLONG>(request.TimeoutMs);
        if (!operationOpen && GetTickCount64() - startedAt >= limit)
            break;
        if (onUiThread && zipProgressOpen)
        {
            HWND progress = package->Progress->GetHWND();
            MSG message;
            for (int guard = 0; progress != NULL && IsWindow(progress) && guard < 32; ++guard)
            {
                if (!PeekMessage(&message, progress, 0, 0, PM_REMOVE))
                    break;
                if (!IsDialogMessage(progress, &message))
                {
                    TranslateMessage(&message);
                    DispatchMessage(&message);
                }
            }
        }
        session->Pump((zipProgressOpen || operationOpen) && onUiThread ? 50 : 250);
    }

    if (session->IsAlive())
        session->Stop();
    DWORD exitCode = 1;
    BOOL succeeded = session->GetExitCode(&exitCode) && exitCode == 0;
    session->Release();
    if (!backgroundFileSystemListing)
    {
        ReleaseProgress(package);
        package->Operations = NULL;
    }
    return succeeded;
}

BOOL PackageManager::RunViewer(const char* fileName, const char* invocationJson,
                               const char* viewerLabel)
{
    if (fileName == NULL || General == NULL)
        return FALSE;
    ExecutionGuard execution(this);
    const char* extension = strrchr(fileName, '.');
    const BOOL hasExtension = extension != NULL && extension[1] != '\0';
    for (size_t packageIndex = 0; packageIndex < Packages.size(); ++packageIndex)
    {
        Package* package = Packages[packageIndex];
        if (package == NULL || !package->RuntimeUsable)
            continue;
        for (size_t viewerIndex = 0;
             viewerIndex < package->Manifest.Viewers.size(); ++viewerIndex)
        {
            const CExtensionManifestViewer& viewer =
                package->Manifest.Viewers[viewerIndex];
            if (viewerLabel != NULL && viewerLabel[0] != 0)
            {
                std::string label = package->Manifest.Name;
                if (!viewer.Name.empty())
                {
                    label += " - ";
                    label += viewer.Name;
                }
                if (_stricmp(label.c_str(), viewerLabel) == 0)
                {
                    return ExecuteCommand(
                        package, NULL, "salamatrix.viewer",
                        viewer.Handler.c_str(), invocationJson);
                }
                continue;
            }
            for (size_t patternIndex = 0;
                 patternIndex < viewer.Patterns.size(); ++patternIndex)
            {
                std::string masks = viewer.Patterns[patternIndex];
                size_t start = 0;
                while (start <= masks.size())
                {
                    size_t end = masks.find(';', start);
                    if (end == std::string::npos)
                        end = masks.size();
                    const std::string mask = masks.substr(start, end - start);
                    if (!mask.empty() &&
                        General->AgreeMask(fileName, mask.c_str(), hasExtension))
                    {
                        return ExecuteCommand(
                            package, NULL, "salamatrix.viewer",
                            viewer.Handler.c_str(), invocationJson);
                    }
                    if (end == masks.size())
                        break;
                    start = end + 1;
                }
            }
        }
    }
    return FALSE;
}

BOOL PackageManager::ListFileSystem(
    const std::string& packageId,
    const std::string& fileSystemId,
    const char* invocationJson,
    std::vector<FileSystemItem>* items,
    unsigned int* refreshIntervalMs,
    void (*publishPartial)(void*),
    void* publishContext)
{
    if (items == NULL)
        return FALSE;
    ExecutionGuard execution(this);
    items->clear();
    for (size_t packageIndex = 0; packageIndex < Packages.size(); ++packageIndex)
    {
        Package* package = Packages[packageIndex];
        if (package == NULL || !package->RuntimeUsable ||
            _stricmp(package->Id.c_str(), packageId.c_str()) != 0)
            continue;
        ScopedExclusiveSRWLock fileSystemExecution(
            &package->FileSystemExecutionLock);
        for (size_t fileSystemIndex = 0;
             fileSystemIndex < package->Manifest.FileSystems.size(); ++fileSystemIndex)
        {
            const CExtensionManifestFileSystem& fileSystem =
                package->Manifest.FileSystems[fileSystemIndex];
            if (_stricmp(fileSystem.Id.c_str(), fileSystemId.c_str()) != 0)
                continue;
            package->PendingFileSystemItems.clear();
            package->PublishPartialFileSystemItems = publishPartial;
            package->PartialListingView = publishContext;
            package->FileSystemListing = TRUE;
            package->ListingFileSystem = &fileSystem;
            const BOOL executed = ExecuteCommand(
                package, NULL, "salamatrix.fileSystem.list",
                fileSystem.ListHandler.c_str(), invocationJson);
            package->FileSystemListing = FALSE;
            package->ListingFileSystem = NULL;
            package->PublishPartialFileSystemItems = NULL;
            package->PartialListingView = NULL;
            if (!executed)
            {
                package->PendingFileSystemItems.clear();
                return FALSE;
            }
            for (size_t itemIndex = 0;
                 itemIndex < package->PendingFileSystemItems.size(); ++itemIndex)
            {
                FileSystemItem item = package->PendingFileSystemItems[itemIndex];
                std::wstring relative;
                if (!item.Icon.empty() && ToWide(item.Icon, &relative))
                    ToUtf8(package->Directory + L"\\" + relative, &item.Icon);
                if (!item.IconDark.empty() && ToWide(item.IconDark, &relative))
                    ToUtf8(package->Directory + L"\\" + relative, &item.IconDark);
                items->push_back(item);
            }
            package->PendingFileSystemItems.clear();
            if (refreshIntervalMs != NULL)
                *refreshIntervalMs = fileSystem.RefreshIntervalMs;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL PackageManager::ExecuteFileSystemAction(
    const std::string& packageId,
    const std::string& fileSystemId,
    const std::string& actionId,
    const char* invocationJson)
{
    if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
        return FALSE;
    // A non-refreshing action is normally a Properties-style modal command.
    // Starting and pumping its one-shot runtime inside the panel callback
    // prevents the main thread from dispatching ordinary window messages.
    // Queue it and let HostDispatch marshal native UI calls back to the main
    // thread only when the worker is ready to display the dialog.
    for (size_t packageIndex = 0; packageIndex < Packages.size(); ++packageIndex)
    {
        Package* package = Packages[packageIndex];
        if (package == NULL || !package->RuntimeUsable ||
            _stricmp(package->Id.c_str(), packageId.c_str()) != 0)
            continue;
        for (size_t fileSystemIndex = 0;
             fileSystemIndex < package->Manifest.FileSystems.size(); ++fileSystemIndex)
        {
            const CExtensionManifestFileSystem& fileSystem =
                package->Manifest.FileSystems[fileSystemIndex];
            if (_stricmp(fileSystem.Id.c_str(), fileSystemId.c_str()) != 0)
                continue;
            for (size_t actionIndex = 0;
                 actionIndex < fileSystem.Actions.size(); ++actionIndex)
            {
                const CExtensionManifestFileSystem::Action& action =
                    fileSystem.Actions[actionIndex];
                if (_stricmp(action.Id.c_str(), actionId.c_str()) == 0)
                {
                    if (!action.CancelStorageKey.empty())
                    {
                        ExecutionGuard execution(this);
                        if (InterlockedCompareExchange(
                                &ShuttingDown, FALSE, FALSE) != FALSE ||
                            InterlockedCompareExchange(
                                &package->Stopping, FALSE, FALSE) != FALSE ||
                            Storage == NULL ||
                            !ManifestAllowsCapability(
                                package->Manifest, "storage"))
                            return FALSE;
                        return Storage->SetBoolean(
                            package->Id.c_str(), action.CancelStorageKey.c_str(), TRUE);
                    }
                    if (!action.Refresh)
                    {
                        return QueueFileSystemAction(
                            packageId, fileSystemId, actionId,
                            action.RefreshAfterAction, invocationJson);
                    }
                }
            }
        }
    }
    ExecutionGuard execution(this);
    return ExecuteFileSystemActionNow(
        packageId, fileSystemId, actionId, invocationJson);
}

struct ActionOperationsRequest
{
    CSalamanderGeneralAbstract* General;
    CSalamanderForOperationsAbstract* Operations;
};

static BOOL WINAPI ResolveActionOperations(void* context)
{
    ActionOperationsRequest* request = static_cast<ActionOperationsRequest*>(context);
    if (request == NULL || request->General == NULL)
        return FALSE;
    request->Operations = request->General->GetSalamanderForOperations(NULL);
    return TRUE;
}

BOOL PackageManager::ExecuteFileSystemActionNow(
    const std::string& packageId,
    const std::string& fileSystemId,
    const std::string& actionId,
    const char* invocationJson)
{
    // A panel delete pumps the main thread while this lock is held. Another
    // action on the same thread would deadlock trying to take it again.
    if (PanelFileOperationWaitDepth != 0)
        return FALSE;
    CSalamanderForOperationsAbstract* operations = NULL;
    if (General != NULL)
    {
        HWND mainWindow = General->GetMainWindowHWND();
        const DWORD uiThread = mainWindow != NULL
                                   ? GetWindowThreadProcessId(mainWindow, NULL)
                                   : 0;
        ActionOperationsRequest request = {General, NULL};
        if (uiThread != 0 && uiThread != GetCurrentThreadId())
            General->InvokeOnMainThread(ResolveActionOperations, &request, 30000);
        else
            ResolveActionOperations(&request);
        operations = request.Operations;
    }
    // Actions must not hold the listing lock while they synchronously marshal
    // a modal dialog to the UI thread. A panel reload can otherwise block the
    // UI on FileSystemExecutionLock while this worker is blocked waiting for
    // that same UI thread: a classic lock inversion. Actions are serialized
    // independently; listings retain their original lock and stay responsive.
    for (size_t packageIndex = 0; packageIndex < Packages.size(); ++packageIndex)
    {
        Package* package = Packages[packageIndex];
        if (package == NULL || !package->RuntimeUsable ||
            _stricmp(package->Id.c_str(), packageId.c_str()) != 0)
            continue;
        ScopedExclusiveSRWLock actionExecution(
            &package->FileSystemActionExecutionLock);
        for (size_t fileSystemIndex = 0;
             fileSystemIndex < package->Manifest.FileSystems.size(); ++fileSystemIndex)
        {
            const CExtensionManifestFileSystem& fileSystem =
                package->Manifest.FileSystems[fileSystemIndex];
            if (_stricmp(fileSystem.Id.c_str(), fileSystemId.c_str()) != 0)
                continue;
            for (size_t actionIndex = 0;
                 actionIndex < fileSystem.Actions.size(); ++actionIndex)
            {
                const CExtensionManifestFileSystem::Action& action =
                    fileSystem.Actions[actionIndex];
                if (_stricmp(action.Id.c_str(), actionId.c_str()) == 0)
                    return ExecuteCommand(
                        package, operations, action.Id.c_str(),
                        action.Handler.c_str(), invocationJson);
            }
            if (!fileSystem.OpenHandler.empty() &&
                (_stricmp(actionId.c_str(), "open") == 0 || actionId.empty()))
                return ExecuteCommand(
                    package, operations, "salamatrix.fileSystem.open",
                    fileSystem.OpenHandler.c_str(), invocationJson);
        }
    }
    return FALSE;
}

BOOL PackageManager::QueueFileSystemAction(
    const std::string& packageId,
    const std::string& fileSystemId,
    const std::string& actionId,
    BOOL refreshAfterAction,
    const char* invocationJson)
{
    Package* package = NULL;
    for (size_t index = 0; index < Packages.size(); ++index)
    {
        if (Packages[index] != NULL &&
            _stricmp(Packages[index]->Id.c_str(), packageId.c_str()) == 0)
        {
            package = Packages[index];
            break;
        }
    }
    if (package == NULL)
        return FALSE;
    // Ignore repeated double-click/context invocations while the same package
    // is already starting or showing a non-refreshing modal action. This keeps
    // impatient retries from building a queue of dialogs behind the package
    // execution lock.
    LONG generation = InterlockedIncrement(&package->FileSystemActionGeneration);
    if (generation == 0)
        generation = InterlockedIncrement(&package->FileSystemActionGeneration);
    if (InterlockedCompareExchange(
            &package->FileSystemActionPending, generation, 0) != 0)
        return TRUE;
#ifdef new
#undef new
#define RESTORE_SALAMATRIX_FS_ACTION_DEBUG_NEW_MACRO
#endif
    FileSystemActionTask* task = new (std::nothrow) FileSystemActionTask;
#ifdef RESTORE_SALAMATRIX_FS_ACTION_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_SALAMATRIX_FS_ACTION_DEBUG_NEW_MACRO
#endif
    if (task == NULL)
    {
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, generation);
        return FALSE;
    }
    task->Owner = this;
    task->PackageContext = package;
    task->Generation = generation;
    task->RefreshAfterAction = refreshAfterAction;
    task->IsConfiguration = FALSE;
    task->PackageId = packageId;
    task->FileSystemId = fileSystemId;
    task->ActionId = actionId;
    task->InvocationJson = invocationJson != NULL ? invocationJson : "{}";
    BeginExecution();
    if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
    {
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, generation);
        FinishExecution();
        delete task;
        return FALSE;
    }
    HANDLE thread = CreateThread(
        NULL, 0, FileSystemActionThreadProc, task, 0, NULL);
    if (thread == NULL)
    {
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, generation);
        FinishExecution();
        delete task;
        return FALSE;
    }
    EnterCriticalSection(&FileSystemActionThreadsLock);
    for (size_t index = FileSystemActionThreads.size(); index > 0; --index)
    {
        if (WaitForSingleObject(FileSystemActionThreads[index - 1], 0) ==
            WAIT_OBJECT_0)
        {
            CloseHandle(FileSystemActionThreads[index - 1]);
            FileSystemActionThreads.erase(
                FileSystemActionThreads.begin() + index - 1);
        }
    }
    FileSystemActionThreads.push_back(thread);
    LeaveCriticalSection(&FileSystemActionThreadsLock);
    return TRUE;
}

BOOL PackageManager::QueueExtensionConfiguration(const char* extensionId)
{
    if (extensionId == NULL || extensionId[0] == '\0' ||
        InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
        return FALSE;

    Package* package = NULL;
    for (size_t index = 0; index < Packages.size(); ++index)
    {
        if (Packages[index] != NULL &&
            _stricmp(Packages[index]->Id.c_str(), extensionId) == 0)
        {
            package = Packages[index];
            break;
        }
    }
    if (package == NULL || !package->RuntimeUsable ||
        package->Manifest.ConfigurationHandler.empty() ||
        InterlockedCompareExchange(&package->Stopping, FALSE, FALSE) != FALSE)
        return FALSE;

    LONG generation = InterlockedIncrement(&package->FileSystemActionGeneration);
    if (generation == 0)
        generation = InterlockedIncrement(&package->FileSystemActionGeneration);
    if (InterlockedCompareExchange(
            &package->FileSystemActionPending, generation, 0) != 0)
        return TRUE;

#ifdef new
#undef new
#define RESTORE_SALAMATRIX_CONFIG_DEBUG_NEW_MACRO
#endif
    FileSystemActionTask* task = new (std::nothrow) FileSystemActionTask;
#ifdef RESTORE_SALAMATRIX_CONFIG_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_SALAMATRIX_CONFIG_DEBUG_NEW_MACRO
#endif
    if (task == NULL)
    {
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, generation);
        return FALSE;
    }
    task->Owner = this;
    task->PackageContext = package;
    task->Generation = generation;
    task->RefreshAfterAction = FALSE;
    task->IsConfiguration = TRUE;
    task->PackageId = package->Id;
    task->FileSystemId.clear();
    task->ActionId = "salamatrix.configuration";
    task->ConfigurationHandler = package->Manifest.ConfigurationHandler;
    task->InvocationJson = "{}";
    BeginExecution();
    if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
    {
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, generation);
        FinishExecution();
        delete task;
        return FALSE;
    }
    HANDLE thread = CreateThread(
        NULL, 0, FileSystemActionThreadProc, task, 0, NULL);
    if (thread == NULL)
    {
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, generation);
        FinishExecution();
        delete task;
        return FALSE;
    }
    EnterCriticalSection(&FileSystemActionThreadsLock);
    for (size_t index = FileSystemActionThreads.size(); index > 0; --index)
    {
        if (WaitForSingleObject(FileSystemActionThreads[index - 1], 0) ==
            WAIT_OBJECT_0)
        {
            CloseHandle(FileSystemActionThreads[index - 1]);
            FileSystemActionThreads.erase(
                FileSystemActionThreads.begin() + index - 1);
        }
    }
    FileSystemActionThreads.push_back(thread);
    LeaveCriticalSection(&FileSystemActionThreadsLock);
    return TRUE;
}

DWORD WINAPI PackageManager::FileSystemActionThreadProc(void* context)
{
    FileSystemActionTask* task = static_cast<FileSystemActionTask*>(context);
    if (task == NULL || task->Owner == NULL)
    {
        delete task;
        return 0;
    }
    PackageManager* owner = task->Owner;
    Package* package = task->PackageContext;
    if (InterlockedCompareExchange(&owner->ShuttingDown, FALSE, FALSE) == FALSE)
    {
        if (task->IsConfiguration && package != NULL)
        {
            ScopedExclusiveSRWLock actionExecution(
                &package->FileSystemActionExecutionLock);
            if (InterlockedCompareExchange(&owner->ShuttingDown, FALSE, FALSE) == FALSE &&
                InterlockedCompareExchange(&package->Stopping, FALSE, FALSE) == FALSE)
            {
                owner->ExecuteCommand(
                    package, NULL, task->ActionId.c_str(),
                    task->ConfigurationHandler.c_str(),
                    task->InvocationJson.c_str());
            }
        }
        else
        {
            owner->ExecuteFileSystemActionNow(
                task->PackageId, task->FileSystemId,
                task->ActionId, task->InvocationJson.c_str());
        }
    }
    if (task->RefreshAfterAction &&
        InterlockedCompareExchange(&owner->ShuttingDown, FALSE, FALSE) == FALSE)
        owner->RefreshFileSystemActionPanel(task);
    if (package != NULL)
        InterlockedCompareExchange(
            &package->FileSystemActionPending, 0, task->Generation);
    delete task;
    owner->FinishExecution();
    return 0;
}

void PackageManager::RefreshFileSystemActionPanel(
    const FileSystemActionTask* task)
{
    if (task == NULL || General == NULL || Sides == NULL)
        return;
    std::string sideName;
    Sides::SideReference side;
    if (!Runtime::Protocol::Json::FindStringMember(
            task->InvocationJson.c_str(), "panelSide", &sideName) ||
        !RuntimeTrySideFromName(sideName, &side) ||
        (side != Sides::SideReferenceLeft &&
         side != Sides::SideReferenceRight))
        return;

    FileSystemActionRefreshRequest request;
    request.Owner = this;
    request.Side = side;
    request.ExpectedPath = std::string("salamatrix:") + task->PackageId + "!" +
                           task->FileSystemId;
    request.Refreshed = FALSE;
    General->InvokeOnMainThread(
        FileSystemActionRefreshOnMainThread, &request, INFINITE);
}

BOOL WINAPI PackageManager::FileSystemActionRefreshOnMainThread(void* context)
{
    FileSystemActionRefreshRequest* request =
        static_cast<FileSystemActionRefreshRequest*>(context);
    if (request == NULL || request->Owner == NULL ||
        request->Owner->General == NULL || request->Owner->Sides == NULL ||
        InterlockedCompareExchange(
            &request->Owner->ShuttingDown, FALSE, FALSE) != FALSE)
        return FALSE;

    Sides::TabInfo activeTab;
    if (!request->Owner->Sides->GetActiveTabInfo(request->Side, &activeTab))
        return TRUE;
    char activePath[SALAMATRIX_SIDE_ITEM_PATH_CAPACITY];
    activePath[0] = '\0';
    int pathType = activeTab.PathType;
    if (!request->Owner->Sides->GetTabPath(
            activeTab.TabId, activePath, _countof(activePath), &pathType))
        return TRUE;

    const size_t expectedLength = request->ExpectedPath.size();
    if (expectedLength >= _countof(activePath) ||
        _strnicmp(activePath, request->ExpectedPath.c_str(), expectedLength) != 0)
        return TRUE;
    const char boundary = activePath[expectedLength];
    if (boundary != '\0' && boundary != '\\' && boundary != '/')
        return TRUE;

    request->Refreshed = request->Owner->Sides->Refresh(
        request->Side, TRUE, FALSE);
    if (request->Refreshed && request->Owner->Events != NULL)
        Events::PublishSideOperation(
            request->Owner->Events, request->Owner->Sides,
            Events::EventKindSideRefreshed, request->Side, 0);
    return TRUE;
}

BOOL WINAPI PackageManager::ManagementCallback(
    void* context,
    Extensions::ExtensionManagementAction action,
    const char* extensionId,
    const wchar_t* manifestPath,
    int moveDelta)
{
    PackageManager* manager = static_cast<PackageManager*>(context);
    if (manager == NULL)
        return FALSE;
    switch (action)
    {
    case Extensions::ExtensionManagementInstallManifest:
        return manager->InstallManifest(manifestPath);
    case Extensions::ExtensionManagementRemove:
        return manager->RemoveExtension(extensionId);
    case Extensions::ExtensionManagementMove:
        return manager->MoveExtension(extensionId, moveDelta);
    case Extensions::ExtensionManagementConfigure:
        return manager->QueueExtensionConfiguration(extensionId);
    case Extensions::ExtensionManagementSortByName:
        return manager->SortExtensionsByName();
    }
    return FALSE;
}

bool PackageManager::IsRemoved(const std::string& extensionId) const
{
    for (size_t index = 0; index < RemovedExtensions.size(); ++index)
        if (_stricmp(
                RemovedExtensions[index].c_str(), extensionId.c_str()) == 0)
            return true;
    return false;
}

BOOL PackageManager::SortExtensionsByName()
{
    if (Extensions == NULL)
        return FALSE;
    const int count = Extensions->GetExtensionCount();
    if (count <= 0)
        return TRUE;

    struct SortKey
    {
        std::string Id;
        std::string Name;
    };
    std::vector<SortKey> keys;
    keys.reserve(static_cast<size_t>(count));
    for (int index = 0; index < count; ++index)
    {
        Extensions::ExtensionInfo info;
        if (!Extensions->GetExtensionInfo(index, &info))
            return FALSE;
        SortKey key;
        key.Id = info.Descriptor.Id;
        key.Name = info.Descriptor.Name;
        keys.push_back(key);
    }
    std::stable_sort(
        keys.begin(), keys.end(),
        [](const SortKey& left, const SortKey& right) {
            return Extensions::CompareExtensionDisplayOrder(
                       left.Name.c_str(), left.Id.c_str(),
                       right.Name.c_str(), right.Id.c_str()) < 0;
        });

    ExtensionOrder.clear();
    ExtensionOrder.reserve(keys.size());
    for (size_t index = 0; index < keys.size(); ++index)
        ExtensionOrder.push_back(keys[index].Id);

    UnregisterToolbarButtons();
    ApplyUserOrder();
    RegisterToolbarButtons();
    if (General != NULL)
        General->PostPluginMenuChanged();
    return TRUE;
}

void PackageManager::ApplyUserOrder()
{
    for (size_t packageIndex = 0;
         packageIndex < Packages.size(); ++packageIndex)
    {
        const std::string& id = Packages[packageIndex]->Id;
        bool found = false;
        for (size_t orderIndex = 0;
             orderIndex < ExtensionOrder.size(); ++orderIndex)
        {
            if (_stricmp(ExtensionOrder[orderIndex].c_str(), id.c_str()) == 0)
            {
                found = true;
                break;
            }
        }
        if (!found)
            ExtensionOrder.push_back(id);
    }

    std::stable_sort(
        Packages.begin(), Packages.end(),
        [this](const Package* left, const Package* right) {
            size_t leftOrder = ExtensionOrder.size();
            size_t rightOrder = ExtensionOrder.size();
            for (size_t index = 0; index < ExtensionOrder.size(); ++index)
            {
                if (_stricmp(
                        ExtensionOrder[index].c_str(), left->Id.c_str()) == 0)
                    leftOrder = index;
                if (_stricmp(
                        ExtensionOrder[index].c_str(), right->Id.c_str()) == 0)
                    rightOrder = index;
            }
            return leftOrder < rightOrder;
        });

    // Keep every saved id, including extensions that are not packages.
    // Passing only package ids would move those packages ahead of the other
    // rows and undo an alphabetical mix.
    if (Extensions != NULL && !ExtensionOrder.empty())
    {
        std::vector<const char*> ids;
        ids.reserve(ExtensionOrder.size());
        for (size_t index = 0; index < ExtensionOrder.size(); ++index)
            ids.push_back(ExtensionOrder[index].c_str());
        Extensions->ApplyExtensionOrder(
            &ids[0], static_cast<int>(ids.size()));
    }
}

namespace
{
bool IsSafeExtensionRelative(const std::string& relative)
{
    if (relative.empty() || relative.size() > 16000 ||
        relative.find(':') != std::string::npos ||
        relative[0] == '\\' || relative[0] == '/')
        return false;
    size_t start = 0;
    while (start <= relative.size())
    {
        size_t slash = relative.find_first_of("\\/", start);
        std::string part = relative.substr(
            start, slash == std::string::npos ? std::string::npos : slash - start);
        if (part.empty() || part == "." || part == "..")
            return false;
        if (slash == std::string::npos)
            break;
        start = slash + 1;
    }
    return true;
}

BOOL GetNormalizedFullPath(const std::wstring& path, std::wstring* full)
{
    if (full == NULL || path.empty())
        return FALSE;
    std::vector<wchar_t> buffer(SAL_MAX_PATH);
    DWORD length = GetFullPathNameW(
        path.c_str(), static_cast<DWORD>(buffer.size()), &buffer[0], NULL);
    if (length == 0 || length >= buffer.size())
        return FALSE;
    full->assign(&buffer[0], length);
    while (full->size() > 3 &&
           (full->back() == L'\\' || full->back() == L'/'))
        full->pop_back();
    return !full->empty();
}

bool IsPathInsideDirectory(const std::wstring& path, const std::wstring& directory)
{
    if (directory.empty())
        return false;
    if (_wcsicmp(path.c_str(), directory.c_str()) == 0)
        return true;
    std::wstring prefix = directory;
    if (prefix.back() != L'\\' && prefix.back() != L'/')
        prefix.push_back(L'\\');
    return prefix.size() < path.size() &&
           _wcsnicmp(path.c_str(), prefix.c_str(), prefix.size()) == 0;
}

std::wstring PathForCreateFile(const std::wstring& full)
{
    if (full.size() < MAX_PATH || full.compare(0, 4, L"\\\\?\\") == 0)
        return full;
    if (full.size() >= 2 && full[0] == L'\\' && full[1] == L'\\')
        return L"\\\\?\\UNC\\" + full.substr(2);
    return L"\\\\?\\" + full;
}
}

namespace
{
PackageManager* ExtensionInstallWatchManager = NULL;
}

VOID CALLBACK PackageManager::ExtensionInstallTimerProc(
    HWND, UINT, UINT_PTR, DWORD)
{
    PackageManager* manager = ExtensionInstallWatchManager;
    if (manager == NULL ||
        InterlockedCompareExchange(&manager->ShuttingDown, FALSE, FALSE) != FALSE)
        return;
    // Startup batching still owns the catalog. Keep the watch, but do not
    // spend its time limit before the real scan has finished.
    if (manager->RefreshDeferred || manager->RefreshInProgress)
        return;
    // The helper waits until this process exits, then copies the package.
    // A restart started during that copy misses the startup scan. Keep
    // looking for a few minutes so the package appears without another restart.
    if (++manager->ExtensionInstallTicks >= 300)
        manager->StopExtensionInstallWatch();
    manager->IntegrateNewlyInstalledExtensions();
}

void PackageManager::StartExtensionInstallWatch()
{
    if (ExtensionInstallTimer != 0 ||
        InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
        return;
    ExtensionInstallTicks = 0;
    ExtensionInstallWatchManager = this;
    ExtensionInstallTimer = SetTimer(NULL, 0, 1000, ExtensionInstallTimerProc);
}

void PackageManager::StopExtensionInstallWatch()
{
    if (ExtensionInstallWatchManager == this)
        ExtensionInstallWatchManager = NULL;
    if (ExtensionInstallTimer != 0)
    {
        KillTimer(NULL, ExtensionInstallTimer);
        ExtensionInstallTimer = 0;
    }
}

bool PackageManager::HasPackageDirectory(const std::wstring& directory) const
{
    for (size_t index = 0; index < Packages.size(); ++index)
    {
        const Package* package = Packages[index];
        if (package != NULL &&
            _wcsicmp(package->Directory.c_str(), directory.c_str()) == 0)
            return true;
    }
    return false;
}

bool PackageManager::IsInstallCommitted(const std::wstring& directory) const
{
    std::wstring rootFull;
    std::wstring directoryFull;
    if (!GetNormalizedFullPath(ExpandRoot(L"$(SalDir)\\extensions"), &rootFull) ||
        !GetNormalizedFullPath(directory, &directoryFull))
        return false;
    // Packages outside the extensions root are not copied by the install
    // helper, so the startup scan's directory rules still apply.
    if (!IsPathInsideDirectory(directoryFull, rootFull) ||
        _wcsicmp(directoryFull.c_str(), rootFull.c_str()) == 0)
        return true;

    std::wstring relative = directoryFull.substr(rootFull.size());
    while (!relative.empty() &&
           (relative.front() == L'\\' || relative.front() == L'/'))
        relative.erase(relative.begin());
    relative += L"\\extension.json";
    for (size_t index = 0; index < relative.size(); ++index)
        if (relative[index] == L'/')
            relative[index] = L'\\';

    std::string text;
    if (!ReadUtf8File(
            PathForCreateFile(ExpandRoot(L"$(SalDir)\\extensions\\extensions.ver")),
            &text) ||
        text.empty())
        return false;
    if (text.size() >= 3 &&
        static_cast<unsigned char>(text[0]) == 0xEF &&
        static_cast<unsigned char>(text[1]) == 0xBB &&
        static_cast<unsigned char>(text[2]) == 0xBF)
        text.erase(0, 3);

    bool first = true;
    size_t offset = 0;
    while (offset < text.size())
    {
        size_t end = text.find_first_of("\r\n", offset);
        if (end == std::string::npos)
            end = text.size();
        std::string line = text.substr(offset, end - offset);
        offset = end;
        while (offset < text.size() && (text[offset] == '\r' || text[offset] == '\n'))
            ++offset;
        if (line.empty())
            continue;
        if (first)
        {
            first = false;
            continue;
        }
        size_t colon = line.find(':');
        if (colon == std::string::npos || colon + 1 >= line.size())
            continue;
        std::wstring recorded;
        if (!ToWide(line.substr(colon + 1), &recorded))
            continue;
        while (!recorded.empty() &&
               (recorded.back() == L' ' || recorded.back() == L'\t'))
            recorded.pop_back();
        for (size_t index = 0; index < recorded.size(); ++index)
            if (recorded[index] == L'/')
                recorded[index] = L'\\';
        if (_wcsicmp(recorded.c_str(), relative.c_str()) == 0)
            return true;
    }
    return false;
}

void PackageManager::DiscoverMissingPackages(const std::wstring& directory)
{
    if (directory.empty() || HasPackageDirectory(directory))
        return;

    std::wstring manifestPath = directory + L"\\extension.json";
    DWORD attributes = GetFileAttributesW(PathForCreateFile(manifestPath).c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES &&
        (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
    {
        // extension.json is copied before the rest of the tree. Wait until
        // extensions.ver names this package, which the helper writes last.
        if (!IsInstallCommitted(directory))
            return;
        size_t slash = directory.find_last_of(L"\\/");
        if (slash == std::wstring::npos)
            return;
        std::wstring parent = directory.substr(0, slash);
        DiscoverDirectory(parent, &directory);
        return;
    }

    std::wstring pattern = PathForCreateFile(directory + L"\\*");
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW(pattern.c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do
    {
        if (wcscmp(data.cFileName, L".") == 0 || wcscmp(data.cFileName, L"..") == 0)
            continue;
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 ||
            (data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
            continue;
        DiscoverMissingPackages(directory + L"\\" + data.cFileName);
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

void PackageManager::IntegrateNewlyInstalledExtensions()
{
    if (IntegratingExtensions ||
        RefreshDeferred || RefreshInProgress ||
        ActiveHostDispatches != 0 || ActiveExecutions != 0 ||
        InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) != FALSE)
        return;
    if (General != NULL)
    {
        CSalamanderServiceQuery query;
        CSalamanderServiceResult result;
        memset(&query, 0, sizeof(query));
        memset(&result, 0, sizeof(result));
        query.ServiceId = SALAMANDER_SERVICE_SHUTDOWN_PROGRESS;
        query.MinimumVersion = SALAMANDER_SHUTDOWN_PROGRESS_VERSION_1_0;
        if (General->QueryService(&query, &result))
            return;
    }

    IntegratingExtensions = TRUE;
    size_t before = Packages.size();
    ApplyPendingExtensionInstalls();
    if (InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) == FALSE)
    {
        for (size_t index = 0; index < Roots.size(); ++index)
            DiscoverMissingPackages(Roots[index]);
        for (size_t index = 0; index < CustomPackages.size(); ++index)
            DiscoverMissingPackages(CustomPackages[index]);
    }
    if (Packages.size() != before &&
        InterlockedCompareExchange(&ShuttingDown, FALSE, FALSE) == FALSE)
    {
        ResolveDependenciesAndActivate();
        ApplyUserOrder();
        UnregisterToolbarButtons();
        RegisterToolbarButtons();
        if (General != NULL)
            General->PostPluginMenuChanged();
    }
    IntegratingExtensions = FALSE;
}

void PackageManager::ApplyPendingExtensionInstalls()
{
    std::wstring versionFile = ExpandRoot(L"$(SalDir)\\extensions\\extensions.ver");
    std::string text;
    if (!ReadUtf8File(PathForCreateFile(versionFile), &text) || text.empty())
        return;
    if (text.size() >= 3 &&
        static_cast<unsigned char>(text[0]) == 0xEF &&
        static_cast<unsigned char>(text[1]) == 0xBB &&
        static_cast<unsigned char>(text[2]) == 0xBF)
        text.erase(0, 3);

    int headerVersion = 0;
    int reachedVersion = LastExtensionVer;
    bool waitingForManifest = false;
    bool first = true;
    size_t offset = 0;
    while (offset < text.size())
    {
        size_t end = text.find_first_of("\r\n", offset);
        if (end == std::string::npos)
            end = text.size();
        std::string line = text.substr(offset, end - offset);
        offset = end;
        while (offset < text.size() && (text[offset] == '\r' || text[offset] == '\n'))
            ++offset;
        if (line.empty())
            continue;
        if (first)
        {
            first = false;
            headerVersion = atoi(line.c_str());
            // Replaying the same file must not undo a removal the user makes
            // afterwards. A record whose manifest cannot be read yet does not
            // move the counter, so the install helper can finish the copy.
            if (headerVersion <= LastExtensionVer)
                return;
            continue;
        }
        size_t colon = line.find(':');
        if (colon == std::string::npos || colon == 0)
            continue;
        int version = atoi(line.c_str());
        if (version <= LastExtensionVer)
            continue;
        bool notReady = false;
        if (!AcceptInstalledExtensionManifest(line.substr(colon + 1), &notReady) &&
            notReady)
        {
            waitingForManifest = true;
            break;
        }
        if (version > reachedVersion)
            reachedVersion = version;
    }
    if (!waitingForManifest && headerVersion > reachedVersion)
        reachedVersion = headerVersion;
    if (reachedVersion > LastExtensionVer)
        LastExtensionVer = reachedVersion;
}

BOOL PackageManager::AcceptInstalledExtensionManifest(
    const std::string& relativePath, bool* notReady)
{
    if (notReady != NULL)
        *notReady = false;
    std::string relative = relativePath;
    while (!relative.empty() &&
           (relative.back() == ' ' || relative.back() == '\t' ||
            relative.back() == '\r' || relative.back() == '\n'))
        relative.pop_back();
    while (!relative.empty() && (relative.front() == ' ' || relative.front() == '\t'))
        relative.erase(relative.begin());
    if (!IsSafeExtensionRelative(relative))
        return TRUE;

    std::wstring relativeWide;
    if (!ToWide(relative, &relativeWide))
        return FALSE;
    std::wstring extensionsRoot = ExpandRoot(L"$(SalDir)\\extensions");
    std::wstring extensionsFull;
    if (!GetNormalizedFullPath(extensionsRoot, &extensionsFull))
        return FALSE;
    std::wstring combined = extensionsFull;
    if (!combined.empty() && combined.back() != L'\\')
        combined.push_back(L'\\');
    combined += relativeWide;
    std::wstring manifestFull;
    if (!GetNormalizedFullPath(combined, &manifestFull) ||
        !IsPathInsideDirectory(manifestFull, extensionsFull) ||
        _wcsicmp(manifestFull.c_str(), extensionsFull.c_str()) == 0)
        return TRUE;
    size_t leafSlash = manifestFull.find_last_of(L"\\/");
    std::wstring leaf = leafSlash == std::wstring::npos
                            ? manifestFull
                            : manifestFull.substr(leafSlash + 1);
    if (_wcsicmp(leaf.c_str(), L"extension.json") != 0)
        return TRUE;

    std::string json;
    if (!ReadUtf8File(PathForCreateFile(manifestFull), &json))
    {
        if (notReady != NULL)
            *notReady = true;
        return FALSE;
    }
    if (json.size() >= 3 &&
        static_cast<unsigned char>(json[0]) == 0xEF &&
        static_cast<unsigned char>(json[1]) == 0xBB &&
        static_cast<unsigned char>(json[2]) == 0xBF)
        json.erase(0, 3);
    CExtensionManifest manifest;
    CExtensionManifestError error;
    if (!manifest.Parse(json.data(), json.size(), error) ||
        !CExtensionManifest::IsSafeRelativeEntryPoint(manifest.EntryPoint) ||
        manifest.Id.empty())
        return FALSE;

    for (std::vector<std::string>::iterator item = RemovedExtensions.begin();
         item != RemovedExtensions.end();)
    {
        if (_stricmp(item->c_str(), manifest.Id.c_str()) == 0)
            item = RemovedExtensions.erase(item);
        else
            ++item;
    }

    std::wstring packageDirectory = manifestFull;
    size_t slash = packageDirectory.find_last_of(L"\\/");
    if (slash == std::wstring::npos)
        return TRUE;
    packageDirectory.erase(slash);
    bool covered = false;
    for (size_t index = 0; index < Roots.size(); ++index)
    {
        std::wstring rootFull;
        if (GetNormalizedFullPath(Roots[index], &rootFull) &&
            IsPathInsideDirectory(packageDirectory, rootFull))
        {
            covered = true;
            break;
        }
    }
    if (!covered)
    {
        bool listed = false;
        for (size_t index = 0; index < CustomPackages.size(); ++index)
        {
            if (_wcsicmp(CustomPackages[index].c_str(), packageDirectory.c_str()) == 0)
            {
                listed = true;
                break;
            }
        }
        if (!listed)
            CustomPackages.push_back(packageDirectory);
    }
    return TRUE;
}

void PackageManager::NotifyRuntimeUnavailable(const Package* package)
{
    if (package == NULL)
        return;
    HWND parent = InteractiveParentWindow(General);
    HMODULE host = GetModuleHandle(NULL);
    typedef void(WINAPI* ShowUnavailableRuntimesProc)(HWND, const char*);
    ShowUnavailableRuntimesProc show = host == NULL
                                           ? NULL
                                           : reinterpret_cast<ShowUnavailableRuntimesProc>(
                                                 GetProcAddress(
                                                     host, "SalamanderShowUnavailableExtensionRuntimes"));
    if (show != NULL)
    {
        show(parent, package->Id.c_str());
        return;
    }
    if (General == NULL)
        return;
    const std::string& name = package->Manifest.Name.empty() ? package->Id : package->Manifest.Name;
    std::string message = "The extension \"" + name +
                          "\" could not be activated because its runtime (" +
                          package->Manifest.RuntimeId + ") is not available.";
    General->SalMessageBox(parent, message.c_str(), "Error", MB_OK | MB_ICONEXCLAMATION);
}

BOOL PackageManager::InstallManifest(const wchar_t* manifestPath)
{
    if (manifestPath == NULL || manifestPath[0] == 0)
        return FALSE;
    wchar_t absolute[SAL_MAX_PATH];
    wchar_t* filePart = NULL;
    DWORD length = GetFullPathNameW(
        manifestPath, _countof(absolute), absolute, &filePart);
    if (length == 0 || length >= _countof(absolute) || filePart == NULL ||
        _wcsicmp(filePart, L"extension.json") != 0)
        return FALSE;

    std::string json;
    if (!ReadUtf8File(absolute, &json))
        return FALSE;
    CExtensionManifest manifest;
    CExtensionManifestError error;
    if (!manifest.Parse(json.data(), json.size(), error) ||
        !CExtensionManifest::IsSafeRelativeEntryPoint(manifest.EntryPoint))
        return FALSE;

    std::wstring packageDirectory(absolute);
    size_t slash = packageDirectory.find_last_of(L"\\/");
    if (slash == std::wstring::npos)
        return FALSE;
    packageDirectory.erase(slash);
    bool packageFound = false;
    for (size_t index = 0; index < CustomPackages.size(); ++index)
        if (_wcsicmp(
                CustomPackages[index].c_str(), packageDirectory.c_str()) == 0)
            packageFound = true;
    if (!packageFound)
        CustomPackages.push_back(packageDirectory);

    for (std::vector<std::string>::iterator item =
             RemovedExtensions.begin();
         item != RemovedExtensions.end();)
    {
        if (_stricmp(item->c_str(), manifest.Id.c_str()) == 0)
            item = RemovedExtensions.erase(item);
        else
            ++item;
    }
    Refresh();
    Extensions::ExtensionInfo installed;
    return Extensions != NULL &&
           Extensions->FindExtension(manifest.Id.c_str(), &installed) != FALSE;
}

BOOL PackageManager::RemoveExtension(const char* extensionId)
{
    if (extensionId == NULL || extensionId[0] == 0)
        return FALSE;
    bool managed = false;
    for (size_t index = 0; index < Packages.size(); ++index)
        if (_stricmp(Packages[index]->Id.c_str(), extensionId) == 0)
            managed = true;
    if (!managed)
        return FALSE;
    if (!IsRemoved(extensionId))
        RemovedExtensions.push_back(extensionId);
    Refresh();
    return TRUE;
}

BOOL PackageManager::MoveExtension(const char* extensionId, int delta)
{
    if (extensionId == NULL || (delta != -1 && delta != 1))
        return FALSE;
    size_t packageIndex = Packages.size();
    for (size_t index = 0; index < Packages.size(); ++index)
        if (_stricmp(Packages[index]->Id.c_str(), extensionId) == 0)
            packageIndex = index;
    if (packageIndex == Packages.size())
        return FALSE;
    const int target = static_cast<int>(packageIndex) + delta;
    if (target < 0 || target >= static_cast<int>(Packages.size()))
        return FALSE;

    UnregisterToolbarButtons();
    std::swap(Packages[packageIndex], Packages[target]);
    size_t firstOrder = ExtensionOrder.size();
    size_t secondOrder = ExtensionOrder.size();
    for (size_t index = 0; index < ExtensionOrder.size(); ++index)
    {
        if (_stricmp(
                ExtensionOrder[index].c_str(),
                Packages[packageIndex]->Id.c_str()) == 0)
            firstOrder = index;
        if (_stricmp(
                ExtensionOrder[index].c_str(),
                Packages[target]->Id.c_str()) == 0)
            secondOrder = index;
    }
    if (firstOrder < ExtensionOrder.size() &&
        secondOrder < ExtensionOrder.size())
        std::swap(ExtensionOrder[firstOrder], ExtensionOrder[secondOrder]);
    ApplyUserOrder();
    RegisterToolbarButtons();
    if (General != NULL)
        General->PostPluginMenuChanged();
    return TRUE;
}

BOOL WINAPI PackageManager::RuntimeDialogEventCallback(
    void* context, const UI::DialogEvent* event)
{
    Package::RuntimeDialog* binding =
        static_cast<Package::RuntimeDialog*>(context);
    if (binding == NULL || binding->Owner == NULL || event == NULL)
        return FALSE;
    if (event->Kind == UI::DialogEventControlChanged &&
        event->Control == UI::ControlKindCheckBox &&
        !RuntimeDialogApplyCheckboxSelections(binding))
        return FALSE;
    if (!binding->EventsEnabled || binding->EventName[0] == '\0' ||
        binding->Owner->Session == NULL)
        return TRUE;
    char dialogId[32];
    _ui64toa_s(binding->Id, dialogId, _countof(dialogId), 10);
    std::string eventJson =
        std::string("{\"event\":\"") + JsonEscape(binding->EventName) +
        "\",\"dialogId\":\"" + dialogId +
        "\",\"controlId\":\"" + JsonEscape(event->ControlId) +
        "\",\"kind\":" + std::to_string(static_cast<int>(event->Control)) +
        ",\"text\":\"" + JsonEscape(event->Text) +
        "\",\"checked\":" + (event->Checked ? "true" : "false") +
        ",\"selectedIndex\":" + std::to_string(event->SelectedIndex) + "}";
    std::string frame;
    if (!Runtime::Protocol::LineCodec::Encode(
            Runtime::Protocol::MessageEvent, 0, eventJson, &frame))
        return FALSE;
    return binding->Owner->Session->QueueFrame(
        frame.c_str(), static_cast<DWORD>(frame.size()));
}

BOOL PackageManager::RuntimeDialogApplyCheckboxSelections(void* context)
{
    Package::RuntimeDialog* binding =
        static_cast<Package::RuntimeDialog*>(context);
    if (binding == NULL || binding->Dialog == NULL)
        return FALSE;
    for (size_t groupIndex = 0;
         groupIndex < binding->CheckboxSelectionGroups.size(); ++groupIndex)
    {
        Package::RuntimeDialog::CheckboxSelectionGroup& group =
            binding->CheckboxSelectionGroups[groupIndex];
        int selected = 0;
        for (size_t controlIndex = 0;
             controlIndex < group.Controls.size(); ++controlIndex)
        {
            UI::IControl* control = group.Controls[controlIndex];
            if (control == NULL ||
                control->GetKind() != UI::ControlKindCheckBox)
                return FALSE;
            if (control->GetChecked())
                ++selected;
        }
        if (group.OkControl == NULL ||
            group.OkControl->GetKind() != UI::ControlKindButton ||
            !group.OkControl->SetEnabled(
                selected >= group.Minimum && selected <= group.Maximum))
            return FALSE;
        const BOOL anotherSelectionAllowed = selected < group.Maximum;
        for (size_t controlIndex = 0;
             controlIndex < group.Controls.size(); ++controlIndex)
        {
            UI::IControl* control = group.Controls[controlIndex];
            const BOOL enabled = control->GetChecked() ||
                                 anotherSelectionAllowed;
            if (!control->SetEnabled(enabled))
                return FALSE;
        }
    }
    return TRUE;
}

BOOL PackageManager::RuntimeDialogUpdateEventCallback(void* context)
{
    Package::RuntimeDialog* binding =
        static_cast<Package::RuntimeDialog*>(context);
    if (binding == NULL || binding->Dialog == NULL)
        return FALSE;
    const BOOL needed = binding->EventsEnabled ||
                        !binding->CheckboxSelectionGroups.empty();
    return binding->Dialog->SetEventCallback(
        needed ? RuntimeDialogEventCallback : NULL,
        needed ? binding : NULL);
}

BOOL WINAPI PackageManager::RuntimeEventCallback(
    void* context, const Events::EventPayload* event)
{
    Package* package = static_cast<Package*>(context);
    if (package == NULL || event == NULL || package->Session == NULL)
        return FALSE;
    const char* eventName = RuntimeEventName(event->Kind);
    if (eventName == NULL)
        return FALSE;
    const bool hasLifecycleFields =
        event->StructSize >= sizeof(Events::EventPayload);
    char tabId[32];
    char changedTabId[32];
    _ui64toa_s(event->ActiveTabId, tabId, _countof(tabId), 10);
    _ui64toa_s(
        hasLifecycleFields ? event->ChangedTabId : 0,
        changedTabId, _countof(changedTabId), 10);
    const std::string eventJson =
        std::string("{\"event\":\"") + eventName +
        "\",\"parameter\":" + std::to_string(event->Parameter) +
        ",\"activePanel\":" + std::to_string(event->ActivePanel) +
        ",\"tabId\":\"" + tabId +
        "\",\"changedTabId\":\"" + changedTabId +
        "\",\"tabIndex\":" +
        std::to_string(
            hasLifecycleFields ? event->ChangedTabIndex : -1) +
        ",\"previousTabIndex\":" +
        std::to_string(
            hasLifecycleFields ? event->PreviousTabIndex : -1) +
        ",\"pathType\":" + std::to_string(event->PathType) +
        ",\"path\":\"" + JsonEscape(event->Path) + "\"}";
    std::string frame;
    if (!Runtime::Protocol::LineCodec::Encode(
            Runtime::Protocol::MessageEvent, 0, eventJson, &frame))
        return FALSE;
    return package->Session->QueueFrame(
        frame.c_str(), static_cast<DWORD>(frame.size()));
}

static void SkipJsonSpace(const std::string& text, size_t* position)
{
    while (*position < text.size() &&
           (text[*position] == ' ' || text[*position] == '\t' ||
            text[*position] == '\r' || text[*position] == '\n'))
        ++(*position);
}

static BOOL CollectUtf8Values(const char* payload, const char* arrayName,
                              const char* singleName, int limit,
                              std::vector<std::string>* values, BOOL* tooMany)
{
    if (values == NULL || tooMany == NULL)
        return FALSE;
    values->clear();
    *tooMany = FALSE;
    std::string raw;
    if (!Runtime::Protocol::Json::FindRawMember(payload, arrayName, &raw) &&
        (singleName == NULL ||
         !Runtime::Protocol::Json::FindRawMember(payload, singleName, &raw)))
        return FALSE;
    size_t position = 0;
    SkipJsonSpace(raw, &position);
    if (position < raw.size() && raw[position] == '"')
    {
        std::string value;
        if (!Runtime::Protocol::Json::ReadString(raw, &position, &value) || value.empty())
            return FALSE;
        values->push_back(value);
        return TRUE;
    }
    if (position >= raw.size() || raw[position] != '[')
        return FALSE;
    ++position;
    SkipJsonSpace(raw, &position);
    if (position < raw.size() && raw[position] == ']')
        return FALSE;
    while (position < raw.size())
    {
        SkipJsonSpace(raw, &position);
        std::string value;
        if (position >= raw.size() || raw[position] != '"' ||
            !Runtime::Protocol::Json::ReadString(raw, &position, &value) ||
            value.empty())
            return FALSE;
        values->push_back(value);
        if (static_cast<int>(values->size()) > limit)
        {
            *tooMany = TRUE;
            return FALSE;
        }
        SkipJsonSpace(raw, &position);
        if (position < raw.size() && raw[position] == ',')
        {
            ++position;
            continue;
        }
        return position < raw.size() && raw[position] == ']';
    }
    return FALSE;
}

static const char* PathOperationName(int code)
{
    if (code == SAL_PATHOP_OK)
        return "ok";
    if (code == SAL_PATHOP_CANCEL)
        return "cancel";
    if (code == SAL_PATHOP_NOT_AVAILABLE)
        return "not_available";
    return "error";
}

static std::string PathOperationJson(const CSalamanderPathOperationResult& operation)
{
    return std::string("{\"ok\":") +
           (operation.Code == SAL_PATHOP_OK ? "true" : "false") +
           ",\"result\":\"" + PathOperationName(operation.Code) +
           "\",\"started\":" + (operation.Started ? "true" : "false") +
           ",\"accepted\":" + std::to_string(operation.Accepted) +
           ",\"rejected\":" + std::to_string(operation.Rejected) + "}";
}

namespace
{
enum ChecksumHashIndex
{
    ChecksumHashCrc32,
    ChecksumHashMd5,
    ChecksumHashSha1,
    ChecksumHashSha256,
    ChecksumHashSha512,
    ChecksumHashCount
};

const DWORD ChecksumHashMasks[ChecksumHashCount] = {
    SalamanderChecksumCrc32,
    SalamanderChecksumMd5,
    SalamanderChecksumSha1,
    SalamanderChecksumSha256,
    SalamanderChecksumSha512};

const char* ChecksumHashNames[ChecksumHashCount] = {
    "CRC32", "MD5", "SHA1", "SHA256", "SHA512"};

const DWORD ChecksumHashSizes[ChecksumHashCount] = {4, 16, 20, 32, 64};

BYTE* ChecksumHashDigest(SalamanderChecksumHashResultV1* result, int index)
{
    switch (index)
    {
    case ChecksumHashCrc32: return result->Crc32;
    case ChecksumHashMd5: return result->Md5;
    case ChecksumHashSha1: return result->Sha1;
    case ChecksumHashSha256: return result->Sha256;
    case ChecksumHashSha512: return result->Sha512;
    default: return NULL;
    }
}

const BYTE* ChecksumHashDigest(const SalamanderChecksumHashResultV1& result,
                               int index)
{
    return ChecksumHashDigest(
        const_cast<SalamanderChecksumHashResultV1*>(&result), index);
}

std::string ChecksumHashHex(const BYTE* bytes, DWORD length)
{
    static const char digits[] = "0123456789ABCDEF";
    std::string text;
    text.reserve(static_cast<size_t>(length) * 2);
    for (DWORD index = 0; index < length; ++index)
    {
        text.push_back(digits[(bytes[index] >> 4) & 15]);
        text.push_back(digits[bytes[index] & 15]);
    }
    return text;
}

bool ParseChecksumHashName(const std::string& input, int* index)
{
    std::string normalized;
    normalized.reserve(input.size());
    for (size_t position = 0; position < input.size(); ++position)
    {
        const unsigned char value = static_cast<unsigned char>(input[position]);
        if (value >= 'a' && value <= 'z')
            normalized.push_back(static_cast<char>(value - 'a' + 'A'));
        else if ((value >= 'A' && value <= 'Z') ||
                 (value >= '0' && value <= '9'))
            normalized.push_back(static_cast<char>(value));
    }
    for (int candidate = 0; candidate < ChecksumHashCount; ++candidate)
    {
        if (normalized == ChecksumHashNames[candidate])
        {
            if (index != NULL)
                *index = candidate;
            return true;
        }
    }
    return false;
}

struct ChecksumPluginService
{
    HMODULE Module;
    SalamanderChecksumHashFileV1Function HashFile;
    SalamanderChecksumCreateHasherV1Function CreateHasher;
    SalamanderChecksumHashFileV2Function HashFileWithSession;
    SalamanderChecksumDestroyHasherV1Function DestroyHasher;

    ChecksumPluginService()
        : Module(NULL), HashFile(NULL), CreateHasher(NULL),
          HashFileWithSession(NULL), DestroyHasher(NULL) {}
    ~ChecksumPluginService()
    {
        if (Module != NULL)
            FreeLibrary(Module);
    }

    bool IsAvailable() const { return HashFile != NULL; }

    bool Open()
    {
        if (!GetModuleHandleExA(0, "checksum.spl", &Module))
            return false;
        HashFile = reinterpret_cast<SalamanderChecksumHashFileV1Function>(
            GetProcAddress(Module, SALAMANDER_CHECKSUM_HASH_FILE_V1));
        CreateHasher = reinterpret_cast<SalamanderChecksumCreateHasherV1Function>(
            GetProcAddress(Module, SALAMANDER_CHECKSUM_CREATE_HASHER_V1));
        HashFileWithSession = reinterpret_cast<SalamanderChecksumHashFileV2Function>(
            GetProcAddress(Module, SALAMANDER_CHECKSUM_HASH_FILE_V2));
        DestroyHasher = reinterpret_cast<SalamanderChecksumDestroyHasherV1Function>(
            GetProcAddress(Module, SALAMANDER_CHECKSUM_DESTROY_HASHER_V1));
        if (HashFile == NULL ||
            (CreateHasher == NULL || HashFileWithSession == NULL ||
             DestroyHasher == NULL))
        {
            HashFile = NULL;
            CreateHasher = NULL;
            HashFileWithSession = NULL;
            DestroyHasher = NULL;
            FreeLibrary(Module);
            Module = NULL;
        }
        return HashFile != NULL;
    }

    ChecksumPluginService(const ChecksumPluginService&) = delete;
    ChecksumPluginService& operator=(const ChecksumPluginService&) = delete;
};

std::wstring ExtendedChecksumPath(const std::wstring& path)
{
    std::wstring value(path);
    for (size_t index = 0; index < value.size(); ++index)
    {
        if (value[index] == L'/')
            value[index] = L'\\';
    }
    if (value.compare(0, 4, L"\\\\?\\") == 0)
        return value;

    const BOOL uncPath = value.compare(0, 2, L"\\\\") == 0;
    const BOOL absoluteDrivePath = value.size() >= 3 && value[1] == L':' &&
                                   value[2] == L'\\';
    if (!uncPath && !absoluteDrivePath)
    {
        std::vector<wchar_t> fullPath(32768, L'\0');
        const DWORD count = GetFullPathNameW(
            value.c_str(), static_cast<DWORD>(fullPath.size()), &fullPath[0], NULL);
        if (count == 0 || count >= fullPath.size())
            return std::wstring();
        value.assign(&fullPath[0], count);
    }

    if (value.compare(0, 2, L"\\\\") == 0)
        return L"\\\\?\\UNC\\" + value.substr(2);
    return L"\\\\?\\" + value;
}

struct ChecksumProgressContext
{
    CSalamanderGeneralAbstract* General;
    Storage::IStorageService* Storage;
    volatile LONG* PackageStopping;
    void* Progress;
    std::string ExtensionId;
    std::string Operation;
    std::string Source;
    std::string Target;
    std::string Status;
    std::string CancelStorageKey;
    std::wstring CancelPath;
    ULONGLONG TotalDone;
    ULONGLONG TotalSize;
    ULONGLONG LastReportedBytes;
    DWORD LastProgressTick;
    DWORD LastCancelTick;
    BOOL HasReported;

    ChecksumProgressContext()
        : General(NULL), Storage(NULL), PackageStopping(NULL), Progress(NULL),
          TotalDone(0), TotalSize(0),
          LastReportedBytes(0), LastProgressTick(0), LastCancelTick(0),
          HasReported(FALSE)
    {
    }
};

void ConfigureChecksumProgress(
    ChecksumProgressContext& progress,
    CSalamanderGeneralAbstract* general,
    Storage::IStorageService* storage,
    const std::string& extensionId,
    volatile LONG* packageStopping,
    void* operationProgress,
    const std::string& pathUtf8,
    const std::string& operation,
    const std::string& status,
    const std::string& target,
    const std::string& cancelStorageKey,
    ULONGLONG totalDone,
    ULONGLONG totalSize,
    const std::wstring& cancelPath)
{
    progress.General = general;
    progress.Storage = storage;
    progress.ExtensionId = extensionId;
    progress.PackageStopping = packageStopping;
    progress.Progress = operationProgress;
    progress.Operation = operation;
    progress.Source = pathUtf8;
    progress.Target = target;
    progress.Status = status;
    progress.CancelStorageKey = cancelStorageKey;
    progress.CancelPath = cancelPath;
    progress.TotalDone = totalDone;
    progress.TotalSize = totalSize;
    progress.LastReportedBytes = 0;
    progress.LastProgressTick = 0;
    progress.LastCancelTick = 0;
    progress.HasReported = FALSE;
}

BOOL ChecksumProgressStorageFlag(
    ChecksumProgressContext* context, const std::string& key)
{
    if (context == NULL || context->Storage == NULL || key.empty() ||
        context->ExtensionId.empty())
        return FALSE;
    BOOL value = FALSE;
    return context->Storage->GetBoolean(
               context->ExtensionId.c_str(), key.c_str(), &value) && value;
}

BOOL ChecksumProgressCancelled(ChecksumProgressContext* context)
{
    if (context == NULL)
        return TRUE;
    if (context->PackageStopping != NULL &&
        InterlockedCompareExchange(context->PackageStopping, FALSE, FALSE) != FALSE)
        return TRUE;
    if (context->Progress != NULL && context->General != NULL &&
        context->General->OperationProgressCancelled(context->Progress))
        return TRUE;
    const DWORD now = GetTickCount();
    if (!context->CancelPath.empty() &&
        (context->LastCancelTick == 0 || now - context->LastCancelTick >= 100))
    {
        context->LastCancelTick = now;
        if (ChecksumProgressStorageFlag(context, context->CancelStorageKey) ||
            GetFileAttributesW(context->CancelPath.c_str()) != INVALID_FILE_ATTRIBUTES)
            return TRUE;
    }
    else if (!context->CancelStorageKey.empty() &&
             (context->LastCancelTick == 0 || now - context->LastCancelTick >= 100))
    {
        context->LastCancelTick = now;
        if (ChecksumProgressStorageFlag(context, context->CancelStorageKey))
            return TRUE;
    }
    return FALSE;
}

BOOL ChecksumProgressPaused(ChecksumProgressContext* context)
{
    return context != NULL && context->Progress != NULL &&
           context->General != NULL &&
           context->General->OperationProgressPaused(context->Progress);
}

BOOL WINAPI ReportChecksumProgress(void* rawContext, ULONGLONG fileDone,
                                   ULONGLONG fileTotal)
{
    ChecksumProgressContext* context =
        static_cast<ChecksumProgressContext*>(rawContext);
    if (context == NULL)
        return FALSE;
    if (ChecksumProgressCancelled(context))
        return FALSE;
    while (ChecksumProgressPaused(context))
    {
        Sleep(50);
        if (ChecksumProgressCancelled(context))
            return FALSE;
    }
    if (context->Progress == NULL || context->General == NULL)
        return TRUE;

    const DWORD now = GetTickCount();
    const BOOL first = fileDone == 0;
    const BOOL final = fileDone >= fileTotal;
    const BOOL timeDue = !context->HasReported || now - context->LastProgressTick >= 100;
    const BOOL bytesDue = !context->HasReported ||
                          fileDone - context->LastReportedBytes >= 16 * 1024 * 1024;
    if (!first && !final && !timeDue && !bytesDue)
        return TRUE;

    const ULONGLONG totalDone =
        context->TotalDone > static_cast<ULONGLONG>(-1) - fileDone
            ? static_cast<ULONGLONG>(-1)
            : context->TotalDone + fileDone;
    const BOOL continued = context->General->UpdateOperationProgress(
        context->Progress, context->Operation.c_str(), context->Source.c_str(), "",
        context->Target.c_str(), fileDone, fileTotal, totalDone, context->TotalSize);
    const BOOL statusUpdated = context->General->UpdateOperationProgressStatus(
        context->Progress, context->Status.c_str());
    context->LastReportedBytes = fileDone;
    context->LastProgressTick = now;
    context->HasReported = TRUE;
    return continued && statusUpdated;
}

struct CngChecksumHasherSession
{
    BCRYPT_ALG_HANDLE Providers[ChecksumHashCount];
    BCRYPT_HASH_HANDLE Hashes[ChecksumHashCount];
    std::vector<BYTE> Buffer;

    CngChecksumHasherSession() : Buffer(1024 * 1024)
    {
        for (int index = 0; index < ChecksumHashCount; ++index)
        {
            Providers[index] = NULL;
            Hashes[index] = NULL;
        }
    }

    ~CngChecksumHasherSession()
    {
        for (int index = 0; index < ChecksumHashCount; ++index)
        {
            if (Hashes[index] != NULL)
                BCryptDestroyHash(Hashes[index]);
            if (Providers[index] != NULL)
                BCryptCloseAlgorithmProvider(Providers[index], 0);
        }
    }
};

void HashFileWithCngSessionDestroy(CngChecksumHasherSession* session);

CngChecksumHasherSession* HashFileWithCngSessionCreate(DWORD algorithms)
{
    if (algorithms == 0 ||
        (algorithms & ~(SalamanderChecksumSha256 | SalamanderChecksumSha512)) != 0)
        return NULL;
#ifdef new
#undef new
#define RESTORE_CNG_CHECKSUM_SESSION_DEBUG_NEW_MACRO
#endif
    CngChecksumHasherSession* session =
        new (std::nothrow) CngChecksumHasherSession();
#ifdef RESTORE_CNG_CHECKSUM_SESSION_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_CNG_CHECKSUM_SESSION_DEBUG_NEW_MACRO
#endif
    if (session == NULL)
        return NULL;
    for (int index = ChecksumHashSha256;
         index <= ChecksumHashSha512; ++index)
    {
        if ((algorithms & ChecksumHashMasks[index]) == 0)
            continue;
        const wchar_t* name = index == ChecksumHashSha256
                                  ? BCRYPT_SHA256_ALGORITHM
                                  : BCRYPT_SHA512_ALGORITHM;
        NTSTATUS status = BCryptOpenAlgorithmProvider(
            &session->Providers[index], name, NULL, 0);
        if (status >= 0)
            status = BCryptCreateHash(
                session->Providers[index], &session->Hashes[index], NULL, 0,
                NULL, 0, 0);
        if (status < 0)
        {
            delete session;
            return NULL;
        }
    }
    return session;
}

void HashFileWithCngSessionDestroy(CngChecksumHasherSession* session)
{
    delete session;
}

DWORD HashFileWithCngSession(
    CngChecksumHasherSession* session,
    const std::wstring& path,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext)
{
    if (session == NULL || result == NULL || result->StructSize < sizeof(*result))
        return ERROR_INVALID_PARAMETER;
    const std::wstring ioPath = ExtendedChecksumPath(path);
    if (ioPath.empty())
        return ERROR_INVALID_NAME;
    HANDLE file = CreateFileW(ioPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();

    DWORD error = ERROR_SUCCESS;
    LARGE_INTEGER fileSize = {};
    if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart < 0)
    {
        error = GetLastError();
        if (error == ERROR_SUCCESS)
            error = ERROR_READ_FAULT;
    }
    else
        result->FileSize = static_cast<ULONGLONG>(fileSize.QuadPart);

    for (int index = ChecksumHashSha256;
         index <= ChecksumHashSha512 && error == ERROR_SUCCESS; ++index)
    {
        if (session->Hashes[index] == NULL)
            continue;
        BCryptDestroyHash(session->Hashes[index]);
        session->Hashes[index] = NULL;
        const wchar_t* name = index == ChecksumHashSha256
                                  ? BCRYPT_SHA256_ALGORITHM
                                  : BCRYPT_SHA512_ALGORITHM;
        NTSTATUS status = BCryptOpenAlgorithmProvider(
            &session->Providers[index], name, NULL, 0);
        if (status >= 0)
            status = BCryptCreateHash(
                session->Providers[index], &session->Hashes[index], NULL, 0,
                NULL, 0, 0);
        if (status < 0)
            error = ERROR_GEN_FAILURE;
    }

    try
    {
        ULONGLONG done = 0;
        if (error == ERROR_SUCCESS && progress != NULL &&
            !progress(progressContext, 0, result->FileSize))
            error = ERROR_CANCELLED;
        while (error == ERROR_SUCCESS && done < result->FileSize)
        {
            const DWORD ask = static_cast<DWORD>(std::min<ULONGLONG>(
                session->Buffer.size(), result->FileSize - done));
            DWORD read = 0;
            if (!ReadFile(file, &session->Buffer[0], ask, &read, NULL))
            {
                error = GetLastError();
                if (error == ERROR_SUCCESS)
                    error = ERROR_READ_FAULT;
                break;
            }
            if (read == 0)
            {
                error = ERROR_READ_FAULT;
                break;
            }
            for (int index = ChecksumHashSha256;
                 index <= ChecksumHashSha512; ++index)
            {
                if (session->Hashes[index] != NULL &&
                    BCryptHashData(session->Hashes[index], &session->Buffer[0],
                                   read, 0) < 0)
                {
                    error = ERROR_GEN_FAILURE;
                    break;
                }
            }
            done += read;
            if (error == ERROR_SUCCESS && progress != NULL &&
                !progress(progressContext, done, result->FileSize))
                error = ERROR_CANCELLED;
        }

        if (error == ERROR_SUCCESS)
        {
            LARGE_INTEGER finalSize = {};
            if (!GetFileSizeEx(file, &finalSize))
            {
                error = GetLastError();
                if (error == ERROR_SUCCESS)
                    error = ERROR_READ_FAULT;
            }
            else if (finalSize.QuadPart != fileSize.QuadPart)
                error = ERROR_FILE_INVALID;
        }
    }
    catch (const std::bad_alloc&)
    {
        error = ERROR_NOT_ENOUGH_MEMORY;
    }
    catch (...)
    {
        error = ERROR_GEN_FAILURE;
    }

    if (error == ERROR_SUCCESS)
    {
        for (int index = ChecksumHashSha256;
             index <= ChecksumHashSha512 && error == ERROR_SUCCESS; ++index)
        {
            if (session->Hashes[index] == NULL)
                continue;
            BYTE* digest = ChecksumHashDigest(result, index);
            if (BCryptFinishHash(session->Hashes[index], digest,
                                 ChecksumHashSizes[index], 0) < 0)
                error = ERROR_GEN_FAILURE;
        }
    }
    if (error == ERROR_SUCCESS && progress != NULL &&
        !progress(progressContext, result->FileSize, result->FileSize))
        error = ERROR_CANCELLED;

    CloseHandle(file);
    if (error != ERROR_SUCCESS)
        result->FileSize = 0;
    return error;
}

DWORD HashFileWithCng(const std::wstring& path, DWORD algorithms,
                      SalamanderChecksumHashResultV1* result,
                      SalamanderChecksumProgressCallbackV1 progress,
                      void* progressContext)
{
    if ((algorithms & ~(SalamanderChecksumSha256 | SalamanderChecksumSha512)) != 0)
        return ERROR_NOT_SUPPORTED;
    const std::wstring ioPath = ExtendedChecksumPath(path);
    HANDLE file = CreateFileW(ioPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();

    BCRYPT_ALG_HANDLE providers[ChecksumHashCount] = {};
    BCRYPT_HASH_HANDLE hashes[ChecksumHashCount] = {};
    DWORD error = ERROR_SUCCESS;
    LARGE_INTEGER fileSize = {};
    if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart < 0)
    {
        error = GetLastError();
        if (error == ERROR_SUCCESS)
            error = ERROR_READ_FAULT;
    }
    else
        result->FileSize = static_cast<ULONGLONG>(fileSize.QuadPart);

    for (int index = ChecksumHashSha256;
         index <= ChecksumHashSha512 && error == ERROR_SUCCESS; ++index)
    {
        if ((algorithms & ChecksumHashMasks[index]) == 0)
            continue;
        const wchar_t* name = index == ChecksumHashSha256
                                  ? BCRYPT_SHA256_ALGORITHM
                                  : BCRYPT_SHA512_ALGORITHM;
        NTSTATUS status = BCryptOpenAlgorithmProvider(&providers[index], name, NULL, 0);
        if (status >= 0)
            status = BCryptCreateHash(providers[index], &hashes[index], NULL, 0,
                                     NULL, 0, 0);
        if (status < 0)
            error = ERROR_GEN_FAILURE;
    }

    try
    {
        std::vector<BYTE> buffer(1024 * 1024);
        ULONGLONG done = 0;
        if (error == ERROR_SUCCESS && progress != NULL &&
            !progress(progressContext, 0, result->FileSize))
            error = ERROR_CANCELLED;
        while (error == ERROR_SUCCESS && done < result->FileSize)
        {
            const DWORD ask = static_cast<DWORD>(std::min<ULONGLONG>(
                buffer.size(), result->FileSize - done));
            DWORD read = 0;
            if (!ReadFile(file, &buffer[0], ask, &read, NULL))
            {
                error = GetLastError();
                if (error == ERROR_SUCCESS)
                    error = ERROR_READ_FAULT;
                break;
            }
            if (read == 0)
            {
                error = ERROR_READ_FAULT;
                break;
            }
            for (int index = ChecksumHashSha256;
                 index <= ChecksumHashSha512; ++index)
            {
                if (hashes[index] != NULL &&
                    BCryptHashData(hashes[index], &buffer[0], read, 0) < 0)
                {
                    error = ERROR_GEN_FAILURE;
                    break;
                }
            }
            done += read;
            if (error == ERROR_SUCCESS && progress != NULL &&
                !progress(progressContext, done, result->FileSize))
                error = ERROR_CANCELLED;
        }

        if (error == ERROR_SUCCESS)
        {
            LARGE_INTEGER finalSize = {};
            if (!GetFileSizeEx(file, &finalSize))
            {
                error = GetLastError();
                if (error == ERROR_SUCCESS)
                    error = ERROR_READ_FAULT;
            }
            else if (finalSize.QuadPart != fileSize.QuadPart)
                error = ERROR_FILE_INVALID;
        }
    }
    catch (const std::bad_alloc&)
    {
        error = ERROR_NOT_ENOUGH_MEMORY;
    }
    catch (...)
    {
        error = ERROR_GEN_FAILURE;
    }

    if (error == ERROR_SUCCESS)
    {
        for (int index = ChecksumHashSha256;
             index <= ChecksumHashSha512 && error == ERROR_SUCCESS; ++index)
        {
            if (hashes[index] == NULL)
                continue;
            BYTE* digest = ChecksumHashDigest(result, index);
            if (BCryptFinishHash(hashes[index], digest, ChecksumHashSizes[index], 0) < 0)
                error = ERROR_GEN_FAILURE;
        }
    }
    if (error == ERROR_SUCCESS && progress != NULL &&
        !progress(progressContext, result->FileSize, result->FileSize))
        error = ERROR_CANCELLED;

    for (int index = 0; index < ChecksumHashCount; ++index)
    {
        if (hashes[index] != NULL)
            BCryptDestroyHash(hashes[index]);
        if (providers[index] != NULL)
            BCryptCloseAlgorithmProvider(providers[index], 0);
    }
    CloseHandle(file);
    if (error != ERROR_SUCCESS)
        result->FileSize = 0;
    return error;
}

std::string ChecksumAlgorithmsJson()
{
    ChecksumPluginService service;
    const BOOL useChecksum = service.Open();
    std::string response = std::string("{\"ok\":true,\"provider\":\"") +
                           (useChecksum ? "checksum" : "native") +
                           "\",\"algorithms\":[";
    if (useChecksum)
    {
        response += "\"CRC32\",\"MD5\",\"SHA1\",\"SHA256\",\"SHA512\"]}";
    }
    else
        response += "\"SHA256\",\"SHA512\"]}";
    return response;
}

std::string ChecksumHashResultJson(
    DWORD error, const char* provider, const std::vector<int>& algorithms,
    const SalamanderChecksumHashResultV1& result)
{
    std::string response = std::string("{\"ok\":true,\"error\":") +
                           std::to_string(error) + ",\"provider\":\"" + provider +
                           "\",\"size\":\"" + std::to_string(result.FileSize) +
                           "\",\"hashes\":{";
    bool first = true;
    if (error == ERROR_SUCCESS)
    {
        for (size_t position = 0; position < algorithms.size(); ++position)
        {
            const int index = algorithms[position];
            if (!first)
                response += ",";
            first = false;
            response += std::string("\"") + ChecksumHashNames[index] + "\":\"" +
                        ChecksumHashHex(ChecksumHashDigest(result, index),
                                        ChecksumHashSizes[index]) + "\"";
        }
    }
    response += "}";
    if (error == ERROR_SUCCESS)
    {
        for (size_t position = 0; position < algorithms.size(); ++position)
        {
            const int index = algorithms[position];
            if (index == ChecksumHashSha256 || index == ChecksumHashSha512)
            {
                response += std::string(",\"") +
                            (index == ChecksumHashSha256 ? "sha256" : "sha512") +
                            "\":\"" + ChecksumHashHex(
                                ChecksumHashDigest(result, index),
                                ChecksumHashSizes[index]) + "\"";
            }
        }
    }
    response += "}";
    return response;
}

} // namespace

BOOL WINAPI PackageManager::HostDispatch(
    void* context, Runtime::Protocol::MessageType type, ULONGLONG requestId,
    const char* payloadJson, char* resultJson, DWORD resultCapacity, DWORD* resultLength)
{
    UNREFERENCED_PARAMETER(requestId);
    if (context == NULL || payloadJson == NULL)
        return FALSE;
    Package* package = static_cast<Package*>(context);
    if (InterlockedCompareExchange(&package->Stopping, FALSE, FALSE) != FALSE)
        return CopyResult(
            "{\"ok\":false,\"error\":\"extension package is stopping\"}",
            resultJson, resultCapacity, resultLength);
    PackageManager* owner = package->Owner;
    if (type == Runtime::Protocol::MessageHello)
        return CopyResult(
            "{\"ok\":true,\"protocol\":1,\"services\":[\"commands\",\"fileOperations\",\"icons\",\"checksum\",\"fileSystem\",\"sides\",\"storage\",\"ui\",\"events\",\"runtimes\"]}",
            resultJson, resultCapacity, resultLength);
    if (type != Runtime::Protocol::MessageCall)
        return FALSE;
    std::string method;
    if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "method", &method))
        return FALSE;
    // fileSystem item changes only mutate the listing owned by the current
    // ListFileSystem call. Keep them on that worker thread: routing every
    // item through the UI thread both stalls the panel and can prevent an
    // asynchronous listing from completing while Salamander is inside a
    // plug-in callback. FileSystemExecutionLock serializes listings, so the
    // pending vector has a single writer for the whole operation.
    const BOOL backgroundFileSystemItem =
        (method == "salamander.fileSystem.addItem" ||
         method == "salamander.fileSystem.addItems" ||
         method == "salamander.fileSystem.updateItem" ||
         method == "salamander.fileSystem.updateItems" ||
         method == "salamander.fileSystem.removeItem" ||
         method == "salamander.fileSystem.removeItems") &&
        package->FileSystemListing;
    const BOOL backgroundChecksumHash =
        method == "salamander.checksum.hashFile" ||
        method == "salamander.checksum.hashFileWithSession";
    // StorageService protects its own state with a critical section. Keep
    // scan-control and result-storage RPCs on the runtime worker instead of
    // synchronously bouncing each poll through Salamander's UI message loop.
    const BOOL backgroundStorageAccess =
        StartsWith(method, "salamander.storage.");
    if (CurrentMainThreadDispatch == NULL && owner->General != NULL &&
        !backgroundFileSystemItem && !backgroundChecksumHash &&
        !backgroundStorageAccess)
    {
        MainThreadDispatch call = {
            context, type, requestId, payloadJson,
            resultJson, resultCapacity, resultLength};
        // Modal host UI calls are allowed to wait for the user indefinitely.
        // A finite InvokeOnMainThread timeout would let this stack-backed call
        // return while the UI thread is still inside ShowModal/a picker, and
        // the eventual dialog close would resume through a dangling context.
        const BOOL interactiveModalCall =
            method == "salamander.ui.dialog.show" ||
            method == "salamander.ui.controls" ||
            method == "salamander.ui.fileProperties" ||
            method == "salamander.ui.messageBox" ||
            method == "salamander.ui.pickFile" ||
            method == "salamander.ui.pickFolder" ||
            method == "salamander.fileOperations.copyPaths" ||
            method == "salamander.fileOperations.movePaths" ||
            method == "salamander.fileOperations.deletePaths" ||
            method == "salamander.fileOperations.renamePath" ||
            method == "salamander.fileOperations.createDirectoryPath" ||
            method == "salamander.files.beginElevatedRead" ||
            method == "salamander.files.hash" ||
            method == "salamander.files.list" ||
            method == "salamander.ui.operationProgress.create" ||
            method == "salamander.ui.operationProgress.close";
        return owner->General->InvokeOnMainThread(
            HostDispatchOnMainThread, &call,
            interactiveModalCall ? INFINITE : 120000);
    }
    const char* requiredCapability = RuntimeCapabilityForMethod(method);
    if (!ManifestAllowsCapability(package->Manifest, requiredCapability))
    {
        return CopyResult(
            std::string("{\"ok\":false,\"error\":\"capability denied\",\"code\":\"permission_denied\",\"capability\":\"") +
                JsonEscape(requiredCapability) + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.host.language")
    {
        WORD languageId = 0;
        const std::string locale =
            CurrentSalamanderLocale(owner->General, &languageId);
        return CopyResult(
            std::string("{\"ok\":true,\"locale\":\"") +
                JsonEscape(locale.c_str()) +
                "\",\"languageId\":" +
                std::to_string(static_cast<unsigned int>(languageId)) + "}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.host.uptime")
        return CopyResult(std::string("{\"ok\":true,\"milliseconds\":\"") +
                              std::to_string(static_cast<unsigned long long>(GetTickCount64())) + "\"}",
                          resultJson, resultCapacity, resultLength);
    if (method == "salamander.host.windowIcon")
    {
        HICON icon = NULL;
        bool destroyIcon = false;
        const bool useDarkIcon =
            DarkModeIsWindowsDarkSchemeSelected() &&
            !package->IconDarkPath.empty();
        const char* preferredPath =
            useDarkIcon ? package->IconDarkPath.c_str()
                        : package->IconPath.c_str();
        if (SalamanderGUI != NULL && preferredPath[0] != '\0')
        {
            icon = SalamanderGUI->CreateSVGIcon(preferredPath, 32);
            if (icon == NULL && useDarkIcon && !package->IconPath.empty())
                icon = SalamanderGUI->CreateSVGIcon(
                    package->IconPath.c_str(), 32);
            destroyIcon = icon != NULL;
        }

        if (icon == NULL && owner->General != NULL)
        {
            HWND mainWindow = owner->General->GetMainWindowHWND();
            HICON mainIcon = mainWindow != NULL
                                 ? reinterpret_cast<HICON>(SendMessage(
                                       mainWindow, WM_GETICON, ICON_BIG, 0))
                                 : NULL;
            if (mainIcon == NULL && mainWindow != NULL)
                mainIcon = reinterpret_cast<HICON>(SendMessage(
                    mainWindow, WM_GETICON, ICON_SMALL2, 0));
            if (mainIcon == NULL && mainWindow != NULL)
                mainIcon = reinterpret_cast<HICON>(GetClassLongPtr(
                    mainWindow, GCLP_HICON));
            if (mainIcon == NULL && mainWindow != NULL)
                mainIcon = reinterpret_cast<HICON>(GetClassLongPtr(
                    mainWindow, GCLP_HICONSM));
            if (mainIcon != NULL)
            {
                icon = CopyIcon(mainIcon);
                destroyIcon = icon != NULL;
                if (icon == NULL)
                    icon = mainIcon;
            }
        }

        const std::string encodedIcon = SerializeWindowIcon(icon);
        if (destroyIcon)
            DestroyIcon(icon);
        return CopyResult(
            std::string("{\"ok\":true,\"icon\":\"") +
                encodedIcon + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.host.appearance")
    {
        return CopyResult(
            DarkModeIsWindowsDarkSchemeSelected()
                ? "{\"ok\":true,\"windowsDarkMode\":true}"
                : "{\"ok\":true,\"windowsDarkMode\":false}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.runtimes.list")
    {
        if (owner->Runtimes == NULL)
            return FALSE;
        std::string response = "{\"ok\":true,\"runtimes\":[";
        for (int index = 0; index < owner->Runtimes->GetAdapterCount(); ++index)
        {
            Runtime::IRuntimeAdapter* adapter =
                owner->Runtimes->GetAdapter(index);
            const Runtime::RuntimeAdapterDescriptor* descriptor =
                adapter != NULL ? adapter->GetDescriptor() : NULL;
            if (descriptor == NULL || descriptor->RuntimeId == NULL)
                continue;
            if (response[response.size() - 1] != '[')
                response += ",";
            response += std::string("{\"id\":\"") +
                        JsonEscape(descriptor->RuntimeId) +
                        "\",\"name\":\"" +
                        JsonEscape(descriptor->DisplayName) +
                        "\",\"language\":\"" +
                        JsonEscape(descriptor->LanguageId) +
                        "\",\"extensions\":\"" +
                        JsonEscape(descriptor->FileExtensions) +
                        "\",\"version\":" +
                        std::to_string(descriptor->RuntimeVersion) +
                        ",\"available\":" +
                        (adapter->IsAvailable() ? "true}" : "false}");
        }
        response += "]}";
        return CopyResult(
            response, resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.events.subscribe")
    {
        std::string eventName;
        Events::EventKind kind;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "event", &eventName) ||
            !RuntimeEventKindFromName(eventName, &kind) ||
            !ManifestAllowsEvent(package->Manifest, eventName) ||
            package->EventSubscriptions.size() >= 32 ||
            owner->Events == NULL)
            return FALSE;
        ULONGLONG subscriptionId = 0;
        if (!owner->Events->Subscribe(
                kind, RuntimeEventCallback, package, &subscriptionId))
            return FALSE;
        package->EventSubscriptions.push_back(subscriptionId);
        char id[32];
        _ui64toa_s(subscriptionId, id, _countof(id), 10);
        return CopyResult(
            std::string("{\"ok\":true,\"subscriptionId\":\"") +
                id + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.fileSystem.addItem" ||
        method == "salamander.fileSystem.addItems" ||
        method == "salamander.fileSystem.updateItem" ||
        method == "salamander.fileSystem.updateItems")
    {
        if (!package->FileSystemListing)
            return CopyResult(
                "{\"ok\":false,\"error\":\"No file-system listing is active\",\"code\":\"invalid_state\"}",
                resultJson, resultCapacity, resultLength);
        std::vector<std::string> itemPayloads;
        if (method == "salamander.fileSystem.addItems" ||
            method == "salamander.fileSystem.updateItems")
        {
            std::string itemsJson;
            if (!Runtime::Protocol::Json::FindRawMember(
                    payloadJson, "items", &itemsJson))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system item batch requires an items array\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            size_t position = 0;
            Runtime::Protocol::Json::SkipWhitespace(itemsJson, &position);
            if (position >= itemsJson.size() ||
                (itemsJson[position] != '[' && itemsJson[position] != '{'))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system item batch requires an items array\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            // PowerShell ConvertTo-Json unwraps a one-element array into an object.
            if (itemsJson[position] == '{')
                itemPayloads.push_back(itemsJson);
            else
            {
            ++position;
            Runtime::Protocol::Json::SkipWhitespace(itemsJson, &position);
            while (position < itemsJson.size() && itemsJson[position] != ']')
            {
                if (itemsJson[position] != '{')
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"File-system item batch entries must be objects\",\"code\":\"invalid_argument\"}",
                        resultJson, resultCapacity, resultLength);
                const size_t itemStart = position;
                if (!Runtime::Protocol::Json::SkipValue(itemsJson, &position))
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"File-system item batch contains invalid JSON\",\"code\":\"invalid_argument\"}",
                        resultJson, resultCapacity, resultLength);
                itemPayloads.push_back(itemsJson.substr(itemStart, position - itemStart));
                Runtime::Protocol::Json::SkipWhitespace(itemsJson, &position);
                if (position >= itemsJson.size() ||
                    (itemsJson[position] != ',' && itemsJson[position] != ']'))
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"File-system item batch contains invalid JSON\",\"code\":\"invalid_argument\"}",
                        resultJson, resultCapacity, resultLength);
                if (itemsJson[position] == ',')
                {
                    ++position;
                    Runtime::Protocol::Json::SkipWhitespace(itemsJson, &position);
                }
            }
            if (position >= itemsJson.size() || itemsJson[position] != ']')
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system item batch contains invalid JSON\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            ++position;
            Runtime::Protocol::Json::SkipWhitespace(itemsJson, &position);
            if (position != itemsJson.size())
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system item batch contains invalid JSON\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            }
        }
        else
            itemPayloads.push_back(payloadJson);
        const size_t originalCount = package->PendingFileSystemItems.size();
        std::vector<FileSystemItem> parsedItems;
        parsedItems.reserve(itemPayloads.size());
        for (size_t itemIndex = 0; itemIndex < itemPayloads.size(); ++itemIndex)
        {
            const char* itemJson = itemPayloads[itemIndex].c_str();
            FileSystemItem item;
            const char* error = NULL;
            if (!Runtime::Protocol::Json::FindStringMember(itemJson, "id", &item.Id) ||
                !Runtime::Protocol::Json::FindStringMember(itemJson, "name", &item.Name))
                error = "{\"ok\":false,\"error\":\"File-system item requires id and name\",\"code\":\"invalid_argument\"}";
            Runtime::Protocol::Json::FindStringMember(itemJson, "icon", &item.Icon);
            Runtime::Protocol::Json::FindStringMember(itemJson, "iconDark", &item.IconDark);
            Runtime::Protocol::Json::FindStringMember(itemJson, "iconPng", &item.IconPng);
            Runtime::Protocol::Json::FindStringMember(itemJson, "fileIcon", &item.FileIcon);
            Runtime::Protocol::Json::FindStringMember(itemJson, "compactName", &item.CompactName);
            BOOL boolValue = FALSE;
            if (Runtime::Protocol::Json::FindBoolMember(itemJson, "directory", &boolValue))
                item.Directory = boolValue != FALSE;
            boolValue = TRUE;
            if (Runtime::Protocol::Json::FindBoolMember(itemJson, "enabled", &boolValue))
                item.Enabled = boolValue != FALSE;
            if (error == NULL &&
                (item.Id.empty() || item.Id.size() > 255 || item.Name.empty() ||
                 item.Name.size() > 1023 || item.Name == "." || item.Name == ".." ||
                 item.Name.find('\\') != std::string::npos ||
                 item.Name.find('/') != std::string::npos))
                error = "{\"ok\":false,\"error\":\"File-system item id or name is invalid\",\"code\":\"invalid_argument\"}";
            if (error == NULL &&
                (item.CompactName.size() > 1023 ||
                 item.CompactName.find('\\') != std::string::npos ||
                 item.CompactName.find('/') != std::string::npos))
                error = "{\"ok\":false,\"error\":\"File-system item compact name is invalid\",\"code\":\"invalid_argument\"}";
            const std::string svgExtension = ".svg";
            const bool iconIsSvg = item.Icon.size() >= svgExtension.size() &&
                _stricmp(item.Icon.c_str() + item.Icon.size() - svgExtension.size(), svgExtension.c_str()) == 0;
            const bool darkIconIsSvg = item.IconDark.size() >= svgExtension.size() &&
                _stricmp(item.IconDark.c_str() + item.IconDark.size() - svgExtension.size(), svgExtension.c_str()) == 0;
            if (error == NULL &&
                ((!item.Icon.empty() &&
                  (!CExtensionManifest::IsSafeRelativeEntryPoint(item.Icon) || !iconIsSvg)) ||
                 (!item.IconDark.empty() &&
                  (!CExtensionManifest::IsSafeRelativeEntryPoint(item.IconDark) || !darkIconIsSvg))))
                error = "{\"ok\":false,\"error\":\"File-system item icons must be safe relative SVG paths\",\"code\":\"invalid_argument\"}";
            if (error == NULL && item.FileIcon.size() > 131068)
                error = "{\"ok\":false,\"error\":\"File-system item icon file path is too long\",\"code\":\"invalid_argument\"}";
            if (error == NULL && item.IconPng.size() > 131068)
                error = "{\"ok\":false,\"error\":\"File-system item PNG icon is too large\",\"code\":\"invalid_argument\"}";
            std::string columnValues;
            if (Runtime::Protocol::Json::FindRawMember(itemJson, "columns", &columnValues) &&
                (package->ListingFileSystem == NULL || columnValues.empty() || columnValues[0] != '{'))
                error = "{\"ok\":false,\"error\":\"File-system item columns require declared provider columns\",\"code\":\"invalid_argument\"}";
            if (error == NULL && package->ListingFileSystem != NULL)
            {
                for (size_t columnIndex = 0;
                     columnIndex < package->ListingFileSystem->Columns.size(); ++columnIndex)
                {
                    std::string value;
                    if (!columnValues.empty())
                        Runtime::Protocol::Json::FindStringMember(
                            columnValues.c_str(),
                            package->ListingFileSystem->Columns[columnIndex].Id.c_str(),
                            &value);
                    if (value.size() > 1023)
                    {
                        error = "{\"ok\":false,\"error\":\"File-system column value is longer than 1023 bytes\",\"code\":\"invalid_argument\"}";
                        break;
                    }
                    item.ColumnValues.push_back(value);
                }
            }
            if (error != NULL)
            {
                package->PendingFileSystemItems.resize(originalCount);
                return CopyResult(error, resultJson, resultCapacity, resultLength);
            }
            parsedItems.push_back(item);
        }
        size_t projectedCount = package->PendingFileSystemItems.size();
        for (size_t parsedIndex = 0; parsedIndex < parsedItems.size(); ++parsedIndex)
        {
            BOOL known = FALSE;
            for (size_t pendingIndex = 0;
                 pendingIndex < package->PendingFileSystemItems.size(); ++pendingIndex)
            {
                if (package->PendingFileSystemItems[pendingIndex].Id ==
                    parsedItems[parsedIndex].Id)
                {
                    known = TRUE;
                    break;
                }
            }
            if (!known)
            {
                for (size_t earlier = 0; earlier < parsedIndex; ++earlier)
                {
                    if (parsedItems[earlier].Id == parsedItems[parsedIndex].Id)
                    {
                        known = TRUE;
                        break;
                    }
                }
            }
            if (!known)
                ++projectedCount;
        }
        if (projectedCount > 4096)
        {
            package->PendingFileSystemItems.resize(originalCount);
            return CopyResult(
                "{\"ok\":false,\"error\":\"File-system listing contains more than 4096 items\",\"code\":\"limit_exceeded\"}",
                resultJson, resultCapacity, resultLength);
        }
        size_t updatedCount = 0;
        size_t insertedCount = 0;
        for (size_t parsedIndex = 0; parsedIndex < parsedItems.size(); ++parsedIndex)
        {
            BOOL replaced = FALSE;
            for (size_t pendingIndex = 0;
                 pendingIndex < package->PendingFileSystemItems.size(); ++pendingIndex)
            {
                if (package->PendingFileSystemItems[pendingIndex].Id !=
                    parsedItems[parsedIndex].Id)
                    continue;
                package->PendingFileSystemItems[pendingIndex] = parsedItems[parsedIndex];
                replaced = TRUE;
                break;
            }
            if (replaced)
                ++updatedCount;
            else
            {
                package->PendingFileSystemItems.push_back(parsedItems[parsedIndex]);
                ++insertedCount;
            }
        }
        if (package->PublishPartialFileSystemItems != NULL)
            package->PublishPartialFileSystemItems(package);
        const BOOL updating =
            method == "salamander.fileSystem.updateItem" ||
            method == "salamander.fileSystem.updateItems";
        if (updating)
        {
            return CopyResult(
                std::string("{\"ok\":true,\"updated\":true,\"updatedCount\":") +
                    std::to_string(updatedCount) + ",\"addedCount\":" +
                    std::to_string(insertedCount) + "}",
                resultJson, resultCapacity, resultLength);
        }
        char addedCount[32];
        _ui64toa_s(itemPayloads.size(), addedCount, _countof(addedCount), 10);
        return CopyResult(
            std::string("{\"ok\":true,\"added\":true,\"addedCount\":") +
                addedCount + "}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.fileSystem.removeItem" ||
        method == "salamander.fileSystem.removeItems")
    {
        if (!package->FileSystemListing)
            return CopyResult(
                "{\"ok\":false,\"error\":\"No file-system listing is active\",\"code\":\"invalid_state\"}",
                resultJson, resultCapacity, resultLength);
        std::vector<std::string> ids;
        if (method == "salamander.fileSystem.removeItems")
        {
            std::string idsJson;
            if (!Runtime::Protocol::Json::FindRawMember(payloadJson, "ids", &idsJson))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system removal requires an ids array\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            size_t position = 0;
            Runtime::Protocol::Json::SkipWhitespace(idsJson, &position);
            if (position >= idsJson.size() || idsJson[position] != '[')
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system removal requires an ids array\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            ++position;
            Runtime::Protocol::Json::SkipWhitespace(idsJson, &position);
            while (position < idsJson.size() && idsJson[position] != ']')
            {
                std::string id;
                if (!Runtime::Protocol::Json::ReadString(idsJson, &position, &id))
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"File-system removal ids must be strings\",\"code\":\"invalid_argument\"}",
                        resultJson, resultCapacity, resultLength);
                ids.push_back(id);
                Runtime::Protocol::Json::SkipWhitespace(idsJson, &position);
                if (position >= idsJson.size() ||
                    (idsJson[position] != ',' && idsJson[position] != ']'))
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"File-system removal contains invalid JSON\",\"code\":\"invalid_argument\"}",
                        resultJson, resultCapacity, resultLength);
                if (idsJson[position] == ',')
                {
                    ++position;
                    Runtime::Protocol::Json::SkipWhitespace(idsJson, &position);
                }
            }
        }
        else
        {
            std::string id;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "id", &id))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"File-system removal requires an id\",\"code\":\"invalid_argument\"}",
                    resultJson, resultCapacity, resultLength);
            ids.push_back(id);
        }
        size_t removedCount = 0;
        for (size_t idIndex = 0; idIndex < ids.size(); ++idIndex)
        {
            for (size_t pendingIndex = package->PendingFileSystemItems.size();
                 pendingIndex > 0; --pendingIndex)
            {
                if (package->PendingFileSystemItems[pendingIndex - 1].Id != ids[idIndex])
                    continue;
                package->PendingFileSystemItems.erase(
                    package->PendingFileSystemItems.begin() +
                    static_cast<std::vector<FileSystemItem>::difference_type>(pendingIndex - 1));
                ++removedCount;
                break;
            }
        }
        if (package->PublishPartialFileSystemItems != NULL)
            package->PublishPartialFileSystemItems(package);
        return CopyResult(
            std::string("{\"ok\":true,\"removed\":true,\"removedCount\":") +
                std::to_string(removedCount) + "}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.events.unsubscribe")
    {
        std::string idText;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "subscriptionId", &idText) ||
            owner->Events == NULL)
            return FALSE;
        char* end = NULL;
        const ULONGLONG subscriptionId =
            _strtoui64(idText.c_str(), &end, 10);
        if (end == idText.c_str() || *end != '\0')
            return FALSE;
        size_t found = package->EventSubscriptions.size();
        for (size_t index = 0;
             index < package->EventSubscriptions.size(); ++index)
            if (package->EventSubscriptions[index] == subscriptionId)
                found = index;
        if (found == package->EventSubscriptions.size() ||
            !owner->Events->Unsubscribe(subscriptionId))
            return FALSE;
        package->EventSubscriptions.erase(
            package->EventSubscriptions.begin() + found);
        return CopyResult(
            "{\"ok\":true}", resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.commands.execute")
    {
        std::string commandId;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "commandId", &commandId) ||
            owner->Commands == NULL)
            return FALSE;
        Commands::ExecuteOptions options;
        options.Parent = InteractiveParentWindow(owner->General);
        const Runtime::OperationResult operation =
            owner->Commands->Execute(commandId.c_str(), options);
        const char* resultName =
            operation == Runtime::OperationResultOk
                ? "ok"
                : operation == Runtime::OperationResultCancel
                      ? "cancel"
                      : operation == Runtime::OperationResultNotAvailable
                            ? "not_available"
                            : "error";
        return CopyResult(
            std::string("{\"ok\":") +
                (operation == Runtime::OperationResultOk ? "true" : "false") +
                ",\"result\":\"" + resultName + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.commands.register")
    {
        std::string commandId;
        std::string title;
        std::string handler;
        BOOL pluginMenu = TRUE;
        BOOL contextMenu = FALSE;
        BOOL toolbar = FALSE;
        BOOL enabled = TRUE;
        BOOL visible = TRUE;
        int hotKey = 0;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "commandId", &commandId) ||
            commandId.empty() || commandId.size() > 127)
            return FALSE;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "handler", &handler);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "pluginMenu", &pluginMenu);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "contextMenu", &contextMenu);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "toolbar", &toolbar);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "enabled", &enabled);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "visible", &visible);
        Runtime::Protocol::Json::FindIntegerMember(
            payloadJson, "hotKey", &hotKey);
        if (title.empty())
            title = commandId;

        size_t commandIndex = package->Manifest.Commands.size();
        for (size_t index = 0;
             index < package->Manifest.Commands.size(); ++index)
        {
            if (_stricmp(
                    package->Manifest.Commands[index].Id.c_str(),
                    commandId.c_str()) == 0)
            {
                commandIndex = index;
                break;
            }
        }
        const bool adding = commandIndex == package->Manifest.Commands.size();
        if (adding && package->Manifest.Commands.size() >= 64)
            return FALSE;

        CExtensionManifestCommand command;
        command.Id = commandId;
        command.Title = title;
        command.Handler = handler;
        command.Menu = pluginMenu
                           ? (contextMenu ? "both" : "plugin")
                           : (contextMenu ? "context" : "none");
        command.ContextMenu = contextMenu != FALSE;
        command.Toolbar = toolbar != FALSE;
        command.Enabled = enabled != FALSE;
        command.Visible = visible != FALSE;

        owner->UnregisterToolbarButtons();
        if (adding)
        {
            size_t packageIndex = 0;
            while (packageIndex < owner->Packages.size() &&
                   owner->Packages[packageIndex] != package)
                ++packageIndex;
            if (packageIndex == owner->Packages.size())
                return FALSE;
            package->Manifest.Commands.push_back(command);
            package->CommandIds.push_back(
                0x62000000 +
                static_cast<int>(packageIndex * 64 + commandIndex + 1));
            package->CommandHotKeys.push_back(static_cast<DWORD>(hotKey));
            package->CommandIconPaths.push_back(package->IconPath);
            package->CommandIconDarkPaths.push_back(package->IconDarkPath);
        }
        else
        {
            package->Manifest.Commands[commandIndex] = command;
            if (commandIndex < package->CommandHotKeys.size())
                package->CommandHotKeys[commandIndex] =
                    static_cast<DWORD>(hotKey);
        }
        package->CommandsChanged = TRUE;
        owner->RefreshContributionFlags(package);
        owner->RegisterToolbarButtons();
        owner->General->PostPluginMenuChanged();
        return CopyResult(
            "{\"ok\":true,\"registered\":true}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.commands.unregister")
    {
        std::string commandId;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "commandId", &commandId))
            return FALSE;
        size_t commandIndex = package->Manifest.Commands.size();
        for (size_t index = package->InitialCommands.size();
             index < package->Manifest.Commands.size(); ++index)
        {
            if (_stricmp(
                    package->Manifest.Commands[index].Id.c_str(),
                    commandId.c_str()) == 0)
            {
                commandIndex = index;
                break;
            }
        }
        if (commandIndex == package->Manifest.Commands.size())
            return CopyResult(
                "{\"ok\":true,\"unregistered\":false}",
                resultJson, resultCapacity, resultLength);
        owner->UnregisterToolbarButtons();
        package->Manifest.Commands.erase(
            package->Manifest.Commands.begin() + commandIndex);
        package->CommandIds.erase(
            package->CommandIds.begin() + commandIndex);
        package->CommandHotKeys.erase(
            package->CommandHotKeys.begin() + commandIndex);
        package->CommandIconPaths.erase(
            package->CommandIconPaths.begin() + commandIndex);
        package->CommandIconDarkPaths.erase(
            package->CommandIconDarkPaths.begin() + commandIndex);
        package->CommandsChanged = TRUE;
        owner->RefreshContributionFlags(package);
        owner->RegisterToolbarButtons();
        owner->General->PostPluginMenuChanged();
        return CopyResult(
            "{\"ok\":true,\"unregistered\":true}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.commands.setState")
    {
        std::string commandId;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "commandId", &commandId))
            return FALSE;
        size_t commandIndex = package->Manifest.Commands.size();
        for (size_t index = 0;
             index < package->Manifest.Commands.size(); ++index)
        {
            if (_stricmp(
                    package->Manifest.Commands[index].Id.c_str(),
                    commandId.c_str()) == 0)
            {
                commandIndex = index;
                break;
            }
        }
        if (commandIndex == package->Manifest.Commands.size())
            return CopyResult(
                "{\"ok\":true,\"updated\":false}",
                resultJson, resultCapacity, resultLength);
        BOOL enabled = package->Manifest.Commands[commandIndex].Enabled;
        BOOL visible = package->Manifest.Commands[commandIndex].Visible;
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "enabled", &enabled);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "visible", &visible);
        const bool visibilityChanged =
            package->Manifest.Commands[commandIndex].Visible !=
            (visible != FALSE);
        package->Manifest.Commands[commandIndex].Enabled = enabled != FALSE;
        package->Manifest.Commands[commandIndex].Visible = visible != FALSE;
        package->CommandsChanged = TRUE;
        if (visibilityChanged)
        {
            owner->UnregisterToolbarButtons();
            owner->RegisterToolbarButtons();
        }
        owner->General->PostPluginMenuChanged();
        return CopyResult(
            "{\"ok\":true,\"updated\":true}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.icons.lookup")
    {
        if (owner->General == NULL)
            return CopyResult(
                "{\"ok\":false,\"error\":\"not_available\",\"result\":\"not_available\"}",
                resultJson, resultCapacity, resultLength);
        std::vector<std::string> paths;
        BOOL tooMany = FALSE;
        if (!CollectUtf8Values(payloadJson, "paths", "path", 16, &paths, &tooMany))
        {
            return CopyResult(
                tooMany
                    ? "{\"ok\":false,\"error\":\"icon batch is limited to 16 paths\",\"result\":\"error\"}"
                    : "{\"ok\":false,\"error\":\"paths are required\",\"result\":\"error\"}",
                resultJson, resultCapacity, resultLength);
        }
        int size = 16;
        Runtime::Protocol::Json::FindIntegerMember(payloadJson, "size", &size);
        if (size != 16 && size != 32 && size != 48)
            size = 16;
        BOOL fallback = TRUE;
        BOOL directory = FALSE;
        Runtime::Protocol::Json::FindBoolMember(payloadJson, "fallback", &fallback);
        Runtime::Protocol::Json::FindBoolMember(payloadJson, "directory", &directory);
        std::string response = "{\"ok\":true,\"icons\":[";
        for (size_t index = 0; index < paths.size(); ++index)
        {
            BYTE* png = NULL;
            DWORD pngSize = 0;
            int width = 0;
            int height = 0;
            BOOL usedFallback = FALSE;
            const BOOL found = owner->General->LookupFileIconPng(
                paths[index].c_str(), size, fallback, directory,
                &png, &pngSize, &width, &height, &usedFallback);
            if (index != 0)
                response += ",";
            response += std::string("{\"path\":\"") + JsonEscape(paths[index].c_str()) +
                        "\",\"ok\":" + (found && png != NULL ? "true" : "false");
            if (found && png != NULL && pngSize > 0)
            {
                std::vector<unsigned char> bytes(png, png + pngSize);
                response += std::string(",\"png\":\"") + Base64Encode(bytes) +
                            "\",\"width\":" + std::to_string(width) +
                            ",\"height\":" + std::to_string(height) +
                            ",\"fallback\":" + (usedFallback ? "true" : "false");
            }
            response += "}";
            if (png != NULL)
                free(png);
        }
        response += "]}";
        return CopyResult(response, resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.files.locks" ||
        method == "salamander.files.beginElevatedRead" ||
        method == "salamander.files.endElevatedRead" ||
        method == "salamander.files.list" ||
        method == "salamander.files.hash")
    {
        if (owner->General == NULL)
            return CopyResult(
                "{\"ok\":false,\"error\":\"files service unavailable\"}",
                resultJson, resultCapacity, resultLength);
        if (method == "salamander.files.endElevatedRead")
        {
            owner->General->EndElevatedRead();
            return CopyResult(
                "{\"ok\":true,\"error\":0}",
                resultJson, resultCapacity, resultLength);
        }
        std::vector<std::string> utf8Paths;
        BOOL tooMany = FALSE;
        if (method == "salamander.files.beginElevatedRead")
        {
            if (!CollectUtf8Values(payloadJson, "roots", "root", 8, &utf8Paths, &tooMany) ||
                tooMany || utf8Paths.empty())
            {
                return CopyResult(
                    "{\"ok\":true,\"error\":87}",
                    resultJson, resultCapacity, resultLength);
            }
            std::vector<std::wstring> wideRoots;
            wideRoots.reserve(utf8Paths.size());
            for (size_t index = 0; index < utf8Paths.size(); ++index)
            {
                std::wstring wide;
                if (!PackageManager::ToWide(utf8Paths[index], &wide) || wide.empty())
                    return CopyResult(
                        "{\"ok\":true,\"error\":87}",
                        resultJson, resultCapacity, resultLength);
                wideRoots.push_back(wide);
            }
            std::vector<const wchar_t*> pointers(wideRoots.size());
            for (size_t index = 0; index < wideRoots.size(); ++index)
                pointers[index] = wideRoots[index].c_str();
            const DWORD error = owner->General->BeginElevatedRead(
                &pointers[0], static_cast<int>(pointers.size()), NULL);
            return CopyResult(
                std::string("{\"ok\":true,\"error\":") + std::to_string(error) + "}",
                resultJson, resultCapacity, resultLength);
        }

        std::string pathUtf8;
        std::wstring path;
        if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "path", &pathUtf8) ||
            pathUtf8.empty() || !PackageManager::ToWide(pathUtf8, &path))
        {
            return CopyResult(
                "{\"ok\":true,\"error\":87}",
                resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.files.locks")
        {
            const int count = owner->General->QueryFileLockingProcesses(path.c_str(), NULL, 0);
            std::string response = std::string("{\"ok\":true,\"error\":") +
                                   (count < 0 ? "-1" : "0") + ",\"count\":" +
                                   std::to_string(count < 0 ? 0 : count) + ",\"processes\":[";
            if (count > 0)
            {
                const int copy = std::min<int>(count, 16);
                std::vector<CSalamanderGeneralAbstract::CSalamanderLockingProcess> processes(
                    static_cast<size_t>(copy));
                const int stored = owner->General->QueryFileLockingProcesses(
                    path.c_str(), &processes[0], copy);
                const int reported = stored < 0 ? 0 : std::min<int>(stored, copy);
                for (int index = 0; index < reported; ++index)
                {
                    if (index > 0)
                        response += ",";
                    std::string name;
                    PackageManager::ToUtf8(
                        std::wstring(processes[static_cast<size_t>(index)].Name), &name);
                    response += std::string("{\"pid\":") +
                                std::to_string(processes[static_cast<size_t>(index)].ProcessId) +
                                ",\"name\":\"" + JsonEscape(name.c_str()) +
                                "\",\"service\":" +
                                (processes[static_cast<size_t>(index)].Service ? "true" : "false") +
                                "}";
                }
            }
            response += "]}";
            return CopyResult(response, resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.files.hash")
        {
            BYTE digest[32];
            memset(digest, 0, sizeof(digest));
            ULONGLONG size = 0;
            BOOL elevated = FALSE;
            const DWORD error = owner->General->HashFileSha256(
                path.c_str(), digest, &size, &elevated);
            std::string hex;
            if (error == ERROR_SUCCESS)
            {
                hex.reserve(64);
                static const char digits[] = "0123456789ABCDEF";
                for (int index = 0; index < 32; ++index)
                {
                    hex.push_back(digits[(digest[index] >> 4) & 15]);
                    hex.push_back(digits[digest[index] & 15]);
                }
            }
            return CopyResult(
                std::string("{\"ok\":true,\"error\":") + std::to_string(error) +
                    ",\"hash\":\"" + hex + "\",\"size\":\"" + std::to_string(size) +
                    "\",\"elevated\":" + (elevated ? "true}" : "false}"),
                resultJson, resultCapacity, resultLength);
        }

        int offset = 0;
        int limit = 100;
        Runtime::Protocol::Json::FindIntegerMember(payloadJson, "offset", &offset);
        Runtime::Protocol::Json::FindIntegerMember(payloadJson, "limit", &limit);
        if (offset < 0)
            offset = 0;
        if (limit < 1)
            limit = 1;
        if (limit > 128)
            limit = 128;
        std::vector<WIN32_FIND_DATAW> entries(static_cast<size_t>(limit));
        int returned = 0;
        int total = 0;
        const DWORD error = owner->General->ListDirectoryPage(
            path.c_str(), offset, limit, &entries[0], &returned, &total);
        std::string response = std::string("{\"ok\":true,\"error\":") + std::to_string(error) +
                               ",\"total\":" + std::to_string(total) + ",\"entries\":[";
        if (error == ERROR_SUCCESS)
        {
            bool first = true;
            for (int index = 0; index < returned; ++index)
            {
                const WIN32_FIND_DATAW& entry = entries[static_cast<size_t>(index)];
                if (wcscmp(entry.cFileName, L".") == 0 || wcscmp(entry.cFileName, L"..") == 0)
                    continue;
                std::string name;
                if (!PackageManager::ToUtf8(std::wstring(entry.cFileName), &name) || name.empty())
                    continue;
                if (!first)
                    response += ",";
                first = false;
                const ULONGLONG bytes =
                    (static_cast<ULONGLONG>(entry.nFileSizeHigh) << 32) |
                    entry.nFileSizeLow;
                const bool directory = (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                const bool reparse = (entry.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
                response += std::string("{\"name\":\"") + JsonEscape(name.c_str()) +
                            "\",\"directory\":" + (directory ? "true" : "false") +
                            ",\"reparse\":" + (reparse ? "true" : "false") +
                            ",\"size\":\"" + std::to_string(bytes) + "\"}";
            }
        }
        const int nextOffset = offset + returned;
        response += std::string("],\"nextOffset\":") + std::to_string(nextOffset) +
                    ",\"more\":" + (error == ERROR_SUCCESS && nextOffset < total ? "true}" : "false}");
        return CopyResult(response, resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.checksum.algorithms")
        return CopyResult(ChecksumAlgorithmsJson(), resultJson, resultCapacity, resultLength);
    if (method == "salamander.checksum.createHasher" ||
        method == "salamander.checksum.hashFile" ||
        method == "salamander.checksum.hashFileWithSession" ||
        method == "salamander.checksum.destroyHasher")
    {
        std::string pathUtf8;
        std::wstring path;
        std::string rawAlgorithms;
        const BOOL hasAlgorithms =
            Runtime::Protocol::Json::FindRawMember(payloadJson, "algorithms", &rawAlgorithms) ||
            Runtime::Protocol::Json::FindRawMember(payloadJson, "algorithm", &rawAlgorithms);
        std::vector<std::string> requestedNames;
        BOOL tooMany = FALSE;
        DWORD error = ERROR_SUCCESS;
        if (!hasAlgorithms)
            requestedNames.push_back("SHA256");
        else if (!CollectUtf8Values(payloadJson, "algorithms", "algorithm",
                                    ChecksumHashCount, &requestedNames, &tooMany) ||
                 tooMany)
            error = ERROR_INVALID_PARAMETER;

        std::vector<int> algorithms;
        DWORD algorithmMask = 0;
        for (size_t position = 0; position < requestedNames.size() && error == ERROR_SUCCESS;
             ++position)
        {
            int index = -1;
            if (!ParseChecksumHashName(requestedNames[position], &index))
            {
                error = ERROR_INVALID_PARAMETER;
                break;
            }
            if ((algorithmMask & ChecksumHashMasks[index]) != 0)
                continue;
            algorithmMask |= ChecksumHashMasks[index];
            algorithms.push_back(index);
        }
        if (error == ERROR_SUCCESS && algorithms.empty())
            error = ERROR_INVALID_PARAMETER;

        if (method == "salamander.checksum.destroyHasher")
        {
            std::string sessionText;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "hasherId", &sessionText) ||
                sessionText.empty())
                return CopyResult(
                    "{\"ok\":false,\"error\":\"hasher is not open\"}",
                    resultJson, resultCapacity, resultLength);
            char* end = NULL;
            const ULONGLONG hasherId = _strtoui64(sessionText.c_str(), &end, 10);
            if (end == sessionText.c_str() || *end != '\0' ||
                package->ChecksumHasher == NULL ||
                package->ChecksumHasherId != hasherId)
                return CopyResult(
                    "{\"ok\":false,\"error\":\"hasher is not open\"}",
                    resultJson, resultCapacity, resultLength);
            owner->ReleaseChecksumHasher(package);
            return CopyResult(
                "{\"ok\":true,\"destroyed\":true}",
                resultJson, resultCapacity, resultLength);
        }

        if (method == "salamander.checksum.createHasher")
        {
            owner->ReleaseChecksumHasher(package);
            ChecksumPluginService checksumService;
            const BOOL useChecksum = checksumService.Open();
            if (useChecksum)
            {
                package->ChecksumHasher = checksumService.CreateHasher(algorithmMask);
                package->ChecksumHasherModule = checksumService.Module;
                checksumService.Module = NULL;
            }
            else
                package->ChecksumHasher = HashFileWithCngSessionCreate(algorithmMask);
            if (package->ChecksumHasher == NULL)
                return CopyResult(
                    "{\"ok\":false,\"error\":" +
                        std::to_string(ERROR_NOT_ENOUGH_MEMORY) + "}",
                    resultJson, resultCapacity, resultLength);
            package->ChecksumHasherId =
                package->ChecksumHasherId == static_cast<ULONGLONG>(-1)
                    ? 1
                    : package->ChecksumHasherId + 1;
            if (package->ChecksumHasherId == 0)
                package->ChecksumHasherId = 1;
            package->ChecksumHasherAlgorithms = algorithms;
            return CopyResult(
                "{\"ok\":true,\"hasherId\":\"" +
                    std::to_string(package->ChecksumHasherId) + "\"}",
                resultJson, resultCapacity, resultLength);
        }

        if (method == "salamander.checksum.hashFileWithSession")
        {
            std::string sessionText;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "hasherId", &sessionText) ||
                sessionText.empty())
                return CopyResult(
                    "{\"ok\":false,\"error\":\"hasher is not open\"}",
                    resultJson, resultCapacity, resultLength);
            char* end = NULL;
            const ULONGLONG hasherId = _strtoui64(sessionText.c_str(), &end, 10);
            if (end == sessionText.c_str() || *end != '\0' ||
                package->ChecksumHasher == NULL ||
                package->ChecksumHasherId != hasherId)
                return CopyResult(
                    "{\"ok\":false,\"error\":\"hasher is not open\"}",
                    resultJson, resultCapacity, resultLength);
            if (package->ChecksumHasherAlgorithms.empty())
                error = ERROR_INVALID_PARAMETER;
            else
            {
                algorithms = package->ChecksumHasherAlgorithms;
                algorithmMask = 0;
                for (size_t position = 0; position < algorithms.size(); ++position)
                    algorithmMask |= ChecksumHashMasks[algorithms[position]];
            }
        }
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "path", &pathUtf8) ||
            pathUtf8.empty() || !PackageManager::ToWide(pathUtf8, &path) ||
            path.empty())
            error = ERROR_INVALID_PARAMETER;

        const BOOL useChecksum = package->ChecksumHasherModule != NULL;
        const char* provider = useChecksum ? "checksum" : "native";
        SalamanderChecksumHashResultV1 hashResult = {};
        hashResult.StructSize = sizeof(hashResult);
        ChecksumPluginService checksumService;
        if (useChecksum && !checksumService.Open())
            return CopyResult(
                "{\"ok\":false,\"error\":\"checksum provider is unavailable\"}",
                resultJson, resultCapacity, resultLength);

        if (error == ERROR_SUCCESS)
        {
            ChecksumProgressContext progress;
            progress.General = owner->General;
            progress.Progress = package->OperationProgress;
            progress.Source = pathUtf8;
            Runtime::Protocol::Json::FindStringMember(
                payloadJson, "operation", &progress.Operation);
            Runtime::Protocol::Json::FindStringMember(
                payloadJson, "status", &progress.Status);
            Runtime::Protocol::Json::FindStringMember(
                payloadJson, "target", &progress.Target);
            std::string cancelPathUtf8;
            std::wstring cancelPath;
            if (Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "cancelPath", &cancelPathUtf8) &&
                !cancelPathUtf8.empty())
                PackageManager::ToWide(cancelPathUtf8, &cancelPath);
            std::string cancelStorageKey;
            const BOOL hasStorageCapability = ManifestAllowsCapability(
                package->Manifest, "storage");
            if (hasStorageCapability)
            {
                Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "cancelStorageKey", &cancelStorageKey);
            }
            if (progress.Operation.empty())
                progress.Operation = "Hashing";
            if (progress.Status.empty())
            {
                progress.Status = "Hashing ";
                for (size_t position = 0; position < algorithms.size(); ++position)
                {
                    if (position != 0)
                        progress.Status += " + ";
                    progress.Status += ChecksumHashNames[algorithms[position]];
                }
            }
            auto quantity = [&](const char* name) -> unsigned __int64 {
                LONGLONG value = 0;
                if (!Runtime::Protocol::Json::FindInteger64Member(
                        payloadJson, name, &value) || value < 0)
                    return 0;
                return static_cast<unsigned __int64>(value);
            };
            ConfigureChecksumProgress(
                progress, owner->General,
                hasStorageCapability ? owner->Storage : NULL,
                hasStorageCapability ? package->Id : std::string(),
                &package->Stopping, package->OperationProgress, pathUtf8,
                progress.Operation, progress.Status, progress.Target,
                cancelStorageKey,
                quantity("totalDone"), quantity("totalSize"), cancelPath);

            if (package->ChecksumHasher != NULL)
            {
                if (useChecksum)
                {
                    error = checksumService.HashFileWithSession(
                        package->ChecksumHasher, path.c_str(), &hashResult,
                        ReportChecksumProgress, &progress);
                }
                else
                {
                    error = HashFileWithCngSession(
                        static_cast<CngChecksumHasherSession*>(package->ChecksumHasher),
                        path, &hashResult, ReportChecksumProgress, &progress);
                }
            }
            else
            {
                if (useChecksum)
                {
                    error = checksumService.HashFile(
                        path.c_str(), algorithmMask, &hashResult,
                        ReportChecksumProgress, &progress);
                }
                else
                {
                    error = HashFileWithCng(
                        path, algorithmMask, &hashResult,
                        ReportChecksumProgress, &progress);
                }
            }
        }

        return CopyResult(
            ChecksumHashResultJson(error, provider, algorithms, hashResult),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.fileOperations.copyPaths" ||
        method == "salamander.fileOperations.movePaths" ||
        method == "salamander.fileOperations.deletePaths" ||
        method == "salamander.fileOperations.renamePath" ||
        method == "salamander.fileOperations.createDirectoryPath")
    {
        if (owner->General == NULL)
            return CopyResult(
                "{\"ok\":false,\"result\":\"not_available\",\"started\":false,\"accepted\":0,\"rejected\":0}",
                resultJson, resultCapacity, resultLength);
        std::vector<std::string> utf8Paths;
        BOOL tooMany = FALSE;
        if (!CollectUtf8Values(payloadJson, "paths", "path", 1024, &utf8Paths, &tooMany))
        {
            return CopyResult(
                tooMany
                    ? "{\"ok\":false,\"result\":\"error\",\"error\":\"path list is limited to 1024 paths\",\"started\":false,\"accepted\":0,\"rejected\":0}"
                    : "{\"ok\":false,\"result\":\"error\",\"error\":\"paths are required\",\"started\":false,\"accepted\":0,\"rejected\":0}",
                resultJson, resultCapacity, resultLength);
        }
        std::vector<std::wstring> widePaths;
        widePaths.reserve(utf8Paths.size());
        BOOL pathsAreWide = TRUE;
        for (size_t index = 0; index < utf8Paths.size(); ++index)
        {
            std::wstring item;
            if (!ToWide(utf8Paths[index], &item) || item.empty())
            {
                pathsAreWide = FALSE;
                break;
            }
            widePaths.push_back(item);
        }
        if (!pathsAreWide)
            return CopyResult(
                "{\"ok\":false,\"result\":\"error\",\"error\":\"path is not valid UTF-8\",\"started\":false,\"accepted\":0,\"rejected\":0}",
                resultJson, resultCapacity, resultLength);
        if ((method == "salamander.fileOperations.renamePath" ||
             method == "salamander.fileOperations.createDirectoryPath") &&
            widePaths.size() != 1)
        {
            return CopyResult(
                "{\"ok\":false,\"result\":\"error\",\"error\":\"one path is required\",\"started\":false,\"accepted\":0,\"rejected\":0}",
                resultJson, resultCapacity, resultLength);
        }
        std::vector<const wchar_t*> pathPointers(widePaths.size());
        for (size_t index = 0; index < widePaths.size(); ++index)
            pathPointers[index] = widePaths[index].c_str();
        CSalamanderPathOperationResult operation;
        memset(&operation, 0, sizeof(operation));
        operation.Code = SAL_PATHOP_ERROR;
        if (method == "salamander.fileOperations.copyPaths" ||
            method == "salamander.fileOperations.movePaths")
        {
            std::string destinationUtf8;
            std::wstring destination;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "destination", &destinationUtf8) ||
                destinationUtf8.empty() ||
                !PackageManager::ToWide(destinationUtf8, &destination))
            {
                return CopyResult(
                    "{\"ok\":false,\"result\":\"error\",\"error\":\"destination is required\",\"started\":false,\"accepted\":0,\"rejected\":0}",
                    resultJson, resultCapacity, resultLength);
            }
            owner->General->CopyMovePaths(
                method == "salamander.fileOperations.copyPaths",
                &pathPointers[0], static_cast<int>(pathPointers.size()),
                destination.c_str(), &operation);
        }
        else if (method == "salamander.fileOperations.deletePaths")
        {
            BOOL permanent = FALSE;
            BOOL panelDelete = FALSE;
            BOOL invertRecycleBin = FALSE;
            Runtime::Protocol::Json::FindBoolMember(payloadJson, "permanent", &permanent);
            Runtime::Protocol::Json::FindBoolMember(payloadJson, "panelDelete", &panelDelete);
            Runtime::Protocol::Json::FindBoolMember(payloadJson, "invertRecycleBin", &invertRecycleBin);
            if (panelDelete)
            {
                PanelFileOperationWaitScope waitScope;
                owner->General->DeletePathsWithPanelProgress(
                    &pathPointers[0], static_cast<int>(pathPointers.size()),
                    invertRecycleBin, &operation);
            }
            else
            {
                owner->General->DeletePaths(
                    &pathPointers[0], static_cast<int>(pathPointers.size()),
                    permanent, &operation);
            }
        }
        else if (method == "salamander.fileOperations.renamePath")
        {
            std::string newNameUtf8;
            std::wstring newName;
            const wchar_t* newNamePointer = NULL;
            if (Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "newName", &newNameUtf8) &&
                !newNameUtf8.empty())
            {
                if (!PackageManager::ToWide(newNameUtf8, &newName))
                    return CopyResult(
                        "{\"ok\":false,\"result\":\"error\",\"error\":\"new name is not valid UTF-8\",\"started\":false,\"accepted\":0,\"rejected\":0}",
                        resultJson, resultCapacity, resultLength);
                newNamePointer = newName.c_str();
            }
            owner->General->RenamePath(widePaths[0].c_str(), newNamePointer, &operation);
        }
        else
            owner->General->CreateDirectoryPath(widePaths[0].c_str(), &operation);
        return CopyResult(
            PathOperationJson(operation), resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.fileOperations.rename" ||
        method == "salamander.fileOperations.copy" ||
        method == "salamander.fileOperations.move" ||
        method == "salamander.fileOperations.delete" ||
        method == "salamander.fileOperations.createDirectory" ||
        method == "salamander.fileOperations.refresh" ||
        method == "salamander.fileOperations.properties")
    {
        if (owner->FileOperations == NULL)
            return FALSE;
        FileOperations::InteractiveOptions options;
        options.Parent = InteractiveParentWindow(owner->General);
        std::string targetHint;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "target", &targetHint);
        options.TargetHint = targetHint.empty() ? NULL : targetHint.c_str();
        Runtime::OperationResult operation = Runtime::OperationResultError;
        if (method == "salamander.fileOperations.rename")
            operation = owner->FileOperations->RenameInteractive(options);
        else if (method == "salamander.fileOperations.copy")
            operation = owner->FileOperations->CopyInteractive(options);
        else if (method == "salamander.fileOperations.move")
            operation = owner->FileOperations->MoveInteractive(options);
        else if (method == "salamander.fileOperations.delete")
            operation = owner->FileOperations->DeleteInteractive(options);
        else if (method == "salamander.fileOperations.createDirectory")
            operation = owner->FileOperations->CreateDirectoryInteractive(options);
        else if (method == "salamander.fileOperations.refresh")
            operation = owner->FileOperations->Refresh(options);
        else
            operation = owner->FileOperations->ShowProperties(options);
        const char* resultName =
            operation == Runtime::OperationResultOk
                ? "ok"
                : operation == Runtime::OperationResultCancel
                      ? "cancel"
                      : operation == Runtime::OperationResultNotAvailable
                            ? "not_available"
                            : "error";
        return CopyResult(
            std::string("{\"ok\":") +
                (operation == Runtime::OperationResultOk ? "true" : "false") +
                ",\"result\":\"" + resultName + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.activeTab" ||
        method == "salamander.sides.tabs")
    {
        if (owner->Sides == NULL)
            return FALSE;
        std::string sideName;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "side", &sideName);
        const Sides::SideReference side = RuntimeSideFromName(sideName);
        if (method == "salamander.sides.activeTab")
        {
            Sides::TabInfo info;
            if (!owner->Sides->GetActiveTabInfo(side, &info))
                return CopyResult(
                    "{\"ok\":true,\"tab\":null}",
                    resultJson, resultCapacity, resultLength);
            char id[32];
            _ui64toa_s(info.TabId, id, _countof(id), 10);
            char path[SALAMATRIX_SIDE_ITEM_PATH_CAPACITY];
            path[0] = '\0';
            int pathType = info.PathType;
            owner->Sides->GetTabPath(
                info.TabId, path, _countof(path), &pathType);
            return CopyResult(
                std::string("{\"ok\":true,\"tab\":{\"id\":\"") + id +
                    "\",\"index\":" + std::to_string(info.Index) +
                    ",\"side\":" +
                    std::to_string(static_cast<int>(info.PhysicalSide)) +
                    ",\"pathType\":" + std::to_string(pathType) +
                    ",\"flags\":" + std::to_string(info.Flags) +
                    ",\"path\":\"" + JsonEscape(path) + "\"}}",
                resultJson, resultCapacity, resultLength);
        }

        int count = owner->Sides->GetTabCount(side);
        if (count < 0)
            count = 0;
        const int returnedCount = count > 128 ? 128 : count;
        std::string response = "{\"ok\":true,\"tabs\":[";
        for (int index = 0; index < returnedCount; ++index)
        {
            Sides::TabInfo info;
            if (!owner->Sides->GetTabInfo(side, index, &info))
                continue;
            char id[32];
            _ui64toa_s(info.TabId, id, _countof(id), 10);
            char path[SALAMATRIX_SIDE_ITEM_PATH_CAPACITY];
            path[0] = '\0';
            int pathType = info.PathType;
            owner->Sides->GetTabPath(
                info.TabId, path, _countof(path), &pathType);
            if (response[response.size() - 1] != '[')
                response += ",";
            response += std::string("{\"id\":\"") + id +
                        "\",\"index\":" + std::to_string(info.Index) +
                        ",\"side\":" +
                        std::to_string(static_cast<int>(info.PhysicalSide)) +
                        ",\"pathType\":" + std::to_string(pathType) +
                        ",\"flags\":" + std::to_string(info.Flags) +
                        ",\"path\":\"" + JsonEscape(path) + "\"}";
        }
        response += "]}";
        return CopyResult(
            response, resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.activateTab")
    {
        CQuadWord tabId;
        BOOL focus = TRUE;
        if (!FindRuntimeQuadWord(payloadJson, "tabId", &tabId) ||
            tabId.Value == 0 || owner->Sides == NULL)
            return FALSE;
        Runtime::Protocol::Json::FindBoolMember(payloadJson, "focus", &focus);
        const BOOL activated = owner->Sides->ActivateTab(tabId.Value, focus);
        if (activated)
        {
            Sides::TabInfo tab;
            Sides::SideReference side = Sides::SideReferenceSource;
            if (owner->Sides->GetTabInfoById(tabId.Value, &tab))
                side = tab.PhysicalSide;
            Events::PublishSideOperation(
                owner->Events, owner->Sides,
                Events::EventKindSideTabChanged, side, 0);
        }
        return CopyResult(
            std::string("{\"ok\":") +
                (activated ? "true,\"activated\":true}" :
                             "false,\"activated\":false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.changePath" ||
        method == "salamander.sides.refresh")
    {
        if (owner->Sides == NULL)
            return FALSE;
        std::string sideName;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "side", &sideName);
        const Sides::SideReference side = RuntimeSideFromName(sideName);
        if (method == "salamander.sides.changePath")
        {
            std::string path;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "path", &path) || path.empty())
                return FALSE;
            int failReason = 0;
            const BOOL changed = owner->Sides->ChangeActiveTabPath(
                side, path.c_str(), &failReason);
            if (changed)
                Events::PublishSideOperation(
                    owner->Events, owner->Sides,
                    Events::EventKindSidePathChanged, side, 0);
            return CopyResult(
                std::string("{\"ok\":") +
                    (changed ? "true" : "false") +
                    ",\"changed\":" + (changed ? "true" : "false") +
                    ",\"failReason\":" + std::to_string(failReason) + "}",
                resultJson, resultCapacity, resultLength);
        }
        BOOL force = FALSE;
        BOOL focusFirst = FALSE;
        Runtime::Protocol::Json::FindBoolMember(payloadJson, "force", &force);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "focusFirstNewItem", &focusFirst);
        const BOOL refreshed = owner->Sides->Refresh(side, force, focusFirst);
        if (refreshed)
            Events::PublishSideOperation(
                owner->Events, owner->Sides,
                Events::EventKindSideRefreshed, side, 0);
        return CopyResult(
            std::string("{\"ok\":") +
                (refreshed ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.focusItem")
    {
        if (owner->Sides == NULL)
            return FALSE;
        std::string sideName;
        int index = -1;
        BOOL partVisible = TRUE;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "side", &sideName);
        if (!Runtime::Protocol::Json::FindIntegerMember(
                payloadJson, "index", &index) || index < 0)
            return FALSE;
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "partVisible", &partVisible);
        const Sides::SideReference side = RuntimeSideFromName(sideName);
        const BOOL changed = owner->Sides->FocusItem(
            side, index, partVisible);
        if (changed)
            Events::PublishSideOperation(
                owner->Events, owner->Sides,
                Events::EventKindSideSelectionChanged, side,
                static_cast<DWORD>(index));
        return CopyResult(
            std::string("{\"ok\":") +
                (changed ? "true,\"changed\":true}" :
                           "false,\"changed\":false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.closeTab" ||
        method == "salamander.sides.reorderTab" ||
        method == "salamander.sides.moveTab" ||
        method == "salamander.sides.setDetached")
    {
        if (owner->Sides == NULL)
            return FALSE;
        BOOL ok = FALSE;
        if (method == "salamander.sides.setDetached")
        {
            BOOL detached = FALSE;
            if (!Runtime::Protocol::Json::FindBoolMember(
                    payloadJson, "detached", &detached))
                return FALSE;
            ok = owner->Sides->SetPanelsDetached(detached);
            return CopyResult(
                std::string("{\"ok\":") + (ok ? "true" : "false") +
                    ",\"detached\":" +
                    (detached ? "true}" : "false}"),
                resultJson, resultCapacity, resultLength);
        }
        CQuadWord tabId;
        if (!FindRuntimeQuadWord(payloadJson, "tabId", &tabId) ||
            tabId.Value == 0)
            return FALSE;
        if (method == "salamander.sides.closeTab")
            ok = owner->Sides->CloseTab(tabId.Value);
        else if (method == "salamander.sides.reorderTab")
        {
            int index = -1;
            if (!Runtime::Protocol::Json::FindIntegerMember(
                    payloadJson, "index", &index) || index < 0)
                return FALSE;
            ok = owner->Sides->ReorderTab(tabId.Value, index);
        }
        else
        {
            std::string sideName;
            Sides::SideReference side;
            int index = -1;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "side", &sideName) ||
                !RuntimeTrySideFromName(sideName, &side))
                return FALSE;
            Runtime::Protocol::Json::FindIntegerMember(
                payloadJson, "index", &index);
            ok = owner->Sides->MoveTab(tabId.Value, side, index);
        }
        return CopyResult(
            std::string("{\"ok\":") + (ok ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.context")
    {
        std::string sideName;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "side", &sideName);
        Sides::SideReference side = Sides::SideReferenceSource;
        if (_stricmp(sideName.c_str(), "left") == 0)
            side = Sides::SideReferenceLeft;
        else if (_stricmp(sideName.c_str(), "right") == 0)
            side = Sides::SideReferenceRight;
        else if (_stricmp(sideName.c_str(), "target") == 0)
            side = Sides::SideReferenceTarget;
        if (owner->Sides == NULL)
            return FALSE;
        Sides::SidesService hostSides(SalamanderGeneral);
        const int panel = hostSides.ResolveSide(side) == Sides::SideReferenceRight ? PANEL_RIGHT : PANEL_LEFT;
        int pathType = 0;
        if (SalamanderGeneral == NULL || !SalamanderGeneral->GetPanelPath(panel, NULL, 0, &pathType, NULL))
            return FALSE;
        if (pathType == PATH_TYPE_WINDOWS)
        {
            std::string context;
            if (!DiskSideContextJson(SalamanderGeneral, panel, &context))
                return FALSE;
            return CopyResult(context, resultJson, resultCapacity, resultLength);
        }
        char path[SALAMATRIX_SIDE_ITEM_PATH_CAPACITY];
        path[0] = '\0';
        if (!owner->Sides->GetPath(
                side, path, _countof(path), &pathType))
            return FALSE;

        const int selectedCount = owner->Sides->GetSelectedItemCount(side);
        const int returnedSelectedCount =
            selectedCount > 64 ? 64 : selectedCount;
        std::string selectedItems("[");
        for (int index = 0; index < returnedSelectedCount; ++index)
        {
            Sides::ItemInfo item;
            if (!owner->Sides->GetSelectedItem(side, index, &item))
                continue;
            if (selectedItems.size() > 1)
                selectedItems += ",";
            selectedItems += SideItemJson(item);
        }
        selectedItems += "]";

        Sides::ItemInfo focused;
        const BOOL hasFocused =
            owner->Sides->GetFocusedItem(side, &focused);
        return CopyResult(
            std::string("{\"ok\":true,\"path\":\"") +
                JsonEscape(path) +
                "\",\"pathType\":" + std::to_string(pathType) +
                ",\"selectedCount\":" +
                std::to_string(selectedCount) +
                ",\"selectedItemsTruncated\":" +
                (selectedCount > returnedSelectedCount ? "true" : "false") +
                ",\"selectedItems\":" + selectedItems +
                ",\"focusedItem\":" +
            (hasFocused ? SideItemJson(focused) : "null") + "}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.selectAll" ||
        method == "salamander.sides.selectItem")
    {
        if (owner->Sides == NULL)
            return FALSE;

        std::string sideName;
        Runtime::Protocol::Json::FindStringMember(
            payloadJson, "side", &sideName);
        Sides::SideReference side = Sides::SideReferenceSource;
        if (_stricmp(sideName.c_str(), "left") == 0)
            side = Sides::SideReferenceLeft;
        else if (_stricmp(sideName.c_str(), "right") == 0)
            side = Sides::SideReferenceRight;
        else if (_stricmp(sideName.c_str(), "target") == 0)
            side = Sides::SideReferenceTarget;

        BOOL select = TRUE;
        BOOL repaint = TRUE;
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "select", &select);
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "repaint", &repaint);

        BOOL changed = FALSE;
        DWORD eventParameter = 0;
        if (method == "salamander.sides.selectAll")
        {
            changed = owner->Sides->SelectAll(side, select, repaint);
            eventParameter = select ? 1 : 0;
        }
        else
        {
            int index = -1;
            if (!Runtime::Protocol::Json::FindIntegerMember(
                    payloadJson, "index", &index) || index < 0)
                return FALSE;
            changed = owner->Sides->SetItemSelected(
                side, index, select, repaint);
            eventParameter = static_cast<DWORD>(index);
        }

        if (changed)
            Events::PublishSideOperation(
                owner->Events, owner->Sides,
                Events::EventKindSideSelectionChanged,
                side, eventParameter);

        return CopyResult(
            std::string("{\"ok\":true,\"changed\":") +
                (changed ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.sides.createTab")
    {
        if (owner->Sides == NULL)
            return FALSE;
        std::string sideName;
        std::string path;
        int index = -1;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "side", &sideName))
        {
            return FALSE;
        }
        std::string rawPath;
        const bool hasPath = Runtime::Protocol::Json::FindRawMember(
            payloadJson, "path", &rawPath);
        const bool pathIsNull = !hasPath || rawPath == "null";
        if (hasPath && !pathIsNull &&
            !Runtime::Protocol::Json::FindStringMember(
                payloadJson, "path", &path))
            return FALSE;
        Runtime::Protocol::Json::FindIntegerMember(
            payloadJson, "index", &index);
        Sides::SideReference side;
        if (!RuntimeTrySideFromName(sideName, &side))
            return FALSE;
        ULONGLONG tabId = 0;
        const BOOL created = owner->Sides->CreateTab(
            side, pathIsNull ? NULL : path.c_str(), index, &tabId);
        char id[32];
        _ui64toa_s(tabId, id, _countof(id), 10);
        return CopyResult(
            std::string("{\"created\":") +
                (created ? "true" : "false") +
                ",\"tabId\":\"" + id + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.clipboard.copyText")
    {
        std::string text;
        BOOL showEcho = FALSE;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "text", &text) ||
            owner->UI == NULL)
        {
            return FALSE;
        }
        Runtime::Protocol::Json::FindBoolMember(
            payloadJson, "showEcho", &showEcho);
        const BOOL copied = owner->UI->CopyTextToClipboard(
            text.c_str(), showEcho, InteractiveParentWindow(owner->General));
        return CopyResult(
            std::string("{\"ok\":true,\"copied\":") +
                (copied ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.notify")
    {
        std::string title, message;
        int timeout = 2500;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "message", &message);
        Runtime::Protocol::Json::FindIntegerMember(payloadJson, "timeoutMs", &timeout);
        BOOL shown = owner->UI != NULL && owner->UI->ShowNotification(
            InteractiveParentWindow(owner->General), title.c_str(), message.c_str(),
            static_cast<DWORD>(timeout > 0 ? timeout : 2500));
        return CopyResult(std::string("{\"ok\":true,\"shown\":") +
                              (shown ? "true}" : "false}"),
                          resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.inputBox")
    {
        if (owner->UI == NULL ||
            owner->UI->GetVersion() < SALAMATRIX_UI_VERSION_1_4)
            return CopyResult(
                "{\"ok\":false,\"error\":\"input-box service unavailable\"}",
                resultJson, resultCapacity, resultLength);
        std::string prompt, title, initial;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "prompt", &prompt);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "initial", &initial);
        UI::DialogOptions dialogOptions;
        dialogOptions.Title = title.empty() ? "Salamatrix" : title.c_str();
        dialogOptions.Parent = InteractiveParentWindow(owner->General);
        dialogOptions.Width = 360;
        dialogOptions.Height = 118;
        UI::IDialog* dialog = owner->UI->CreateSalamatrixDialog(dialogOptions);
        if (dialog == NULL)
            return FALSE;
        UI::ControlOptions control;
        UI::ControlLayout layout;
        layout.HasBounds = TRUE;
        layout.X = 10; layout.Y = 10; layout.Width = 340; layout.Height = 18;
        control.Id = "prompt"; control.Text = prompt.c_str();
        if (dialog->AddControlEx(UI::ControlKindLabel, control, layout) == NULL)
        { owner->UI->DestroyDialog(dialog); return FALSE; }
        layout.Y = 34; layout.Height = 22;
        control = UI::ControlOptions(); control.Id = "value"; control.Text = initial.c_str();
        UI::IControl* valueControl =
            dialog->AddControlEx(UI::ControlKindTextBox, control, layout);
        if (valueControl == NULL)
        { owner->UI->DestroyDialog(dialog); return FALSE; }
        layout.X = 238; layout.Y = 72; layout.Width = 52; layout.Height = 24;
        control = UI::ControlOptions(); control.Id = "ok";
        control.Text = owner->General->LoadStr(DLLInstance, IDS_INPUT_OK);
        control.DialogResult = IDOK;
        if (dialog->AddControlEx(UI::ControlKindButton, control, layout) == NULL)
        { owner->UI->DestroyDialog(dialog); return FALSE; }
        layout.X = 298;
        control = UI::ControlOptions(); control.Id = "cancel";
        control.Text = owner->General->LoadStr(DLLInstance, IDS_INPUT_CANCEL);
        control.DialogResult = IDCANCEL;
        if (dialog->AddControlEx(UI::ControlKindButton, control, layout) == NULL)
        { owner->UI->DestroyDialog(dialog); return FALSE; }
        const BOOL accepted = dialog->ShowModal() == IDOK;
        char value[4096]; value[0] = '\0';
        valueControl->GetText(value, _countof(value));
        owner->UI->DestroyDialog(dialog);
        return CopyResult(
            std::string("{\"ok\":true,\"accepted\":") +
                (accepted ? "true" : "false") +
                ",\"value\":\"" + JsonEscape(value) + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method.compare(0, 21, "salamander.ui.dialog.") == 0)
    {
        if (owner->UI == NULL || owner->UI->GetVersion() < SALAMATRIX_UI_VERSION_1_4)
            return CopyResult("{\"ok\":false,\"error\":\"dialog service unavailable\"}",
                              resultJson, resultCapacity, resultLength);

        if (method == "salamander.ui.dialog.create")
        {
            std::string title;
            int width = 320;
            int height = 180;
            Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
            Runtime::Protocol::Json::FindIntegerMember(payloadJson, "width", &width);
            Runtime::Protocol::Json::FindIntegerMember(payloadJson, "height", &height);
            UI::DialogOptions options;
            options.Title = title.empty() ? "Salamatrix" : title.c_str();
            options.Parent = InteractiveParentWindow(owner->General);
            options.Width = static_cast<short>(width < 160 ? 160 : (width > 1200 ? 1200 : width));
            options.Height = static_cast<short>(height < 100 ? 100 : (height > 900 ? 900 : height));
            Runtime::Protocol::Json::FindBoolMember(
                payloadJson, "resizable", &options.Resizable);
            UI::IDialog* dialog = owner->UI->CreateSalamatrixDialog(options);
            if (dialog == NULL)
                return FALSE;
#ifdef new
#undef new
#define RESTORE_SALAMATRIX_PACKAGE_DIALOG_DEBUG_NEW_MACRO
#endif
            Package::RuntimeDialog* binding =
                new (std::nothrow) Package::RuntimeDialog;
#ifdef RESTORE_SALAMATRIX_PACKAGE_DIALOG_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_SALAMATRIX_PACKAGE_DIALOG_DEBUG_NEW_MACRO
#endif
            if (binding == NULL)
            {
                owner->UI->DestroyDialog(dialog);
                return CopyResult("{\"ok\":false,\"error\":\"out of memory\"}",
                                  resultJson, resultCapacity, resultLength);
            }
            binding->Owner = package;
            binding->Id = package->NextDialogId++;
            if (binding->Id == 0)
                binding->Id = package->NextDialogId++;
            binding->Dialog = dialog;
            binding->EventsEnabled = FALSE;
            binding->EventName[0] = '\0';
            package->Dialogs.push_back(binding);
            char idText[32];
            _ui64toa_s(binding->Id, idText, _countof(idText), 10);
            return CopyResult(std::string("{\"ok\":true,\"dialogId\":\"") + idText + "\"}",
                              resultJson, resultCapacity, resultLength);
        }

        std::string idText;
        if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "dialogId", &idText))
            return CopyResult("{\"ok\":false,\"error\":\"dialogId is missing\"}",
                              resultJson, resultCapacity, resultLength);
        char* idEnd = NULL;
        const ULONGLONG dialogId = _strtoui64(idText.c_str(), &idEnd, 10);
        if (idEnd == idText.c_str() || *idEnd != '\0')
            return CopyResult("{\"ok\":false,\"error\":\"dialogId is invalid\"}",
                              resultJson, resultCapacity, resultLength);
        size_t dialogIndex = package->Dialogs.size();
        for (size_t index = 0; index < package->Dialogs.size(); ++index)
            if (package->Dialogs[index] != NULL && package->Dialogs[index]->Id == dialogId)
            {
                dialogIndex = index;
                break;
            }
        if (dialogIndex == package->Dialogs.size() || package->Dialogs[dialogIndex] == NULL ||
            package->Dialogs[dialogIndex]->Dialog == NULL)
            return CopyResult(
                std::string("{\"ok\":false,\"error\":\"dialog not found: ") +
                    JsonEscape(idText.c_str()) + "\"}",
                resultJson, resultCapacity, resultLength);
        Package::RuntimeDialog* binding = package->Dialogs[dialogIndex];
        UI::IDialog* dialog = binding->Dialog;

        if (method == "salamander.ui.dialog.add")
        {
            std::string kindName, controlId, controlText;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "kind", &kindName) ||
                !Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"dialog control kind or id is missing\"}",
                    resultJson, resultCapacity, resultLength);
            Runtime::Protocol::Json::FindStringMember(payloadJson, "text", &controlText);
            struct KindName { const char* Name; UI::ControlKind Kind; };
            static const KindName kinds[] = {
                {"label", UI::ControlKindLabel}, {"textbox", UI::ControlKindTextBox},
                {"checkbox", UI::ControlKindCheckBox}, {"radio", UI::ControlKindRadioButton},
                {"combobox", UI::ControlKindComboBox}, {"button", UI::ControlKindButton},
                {"listview", UI::ControlKindListView}, {"treeview", UI::ControlKindTreeView},
                {"tabcontrol", UI::ControlKindTabControl}, {"folderpicker", UI::ControlKindFolderPicker},
                {"filepicker", UI::ControlKindFilePicker}, {"groupbox", UI::ControlKindGroupBox},
                {"statictext", UI::ControlKindStaticText}, {"hyperlink", UI::ControlKindHyperLink},
                {"progressbar", UI::ControlKindProgressBar}, {"arrowbutton", UI::ControlKindArrowButton},
                {"textarrowbutton", UI::ControlKindTextArrowButton},
                {"colorarrowbutton", UI::ControlKindColorArrowButton},
                {"toolbarheader", UI::ControlKindToolbarHeader}};
                UI::ControlKind kind = UI::ControlKindLabel;
                bool kindFound = false;
                for (size_t index = 0; index < _countof(kinds); ++index)
                    if (_stricmp(kindName.c_str(), kinds[index].Name) == 0)
                    {
                        kind = kinds[index].Kind;
                        kindFound = true;
                        break;
                    }
                if (!kindFound)
                    return CopyResult(
                        std::string("{\"ok\":false,\"error\":\"unknown dialog control kind: ") +
                            JsonEscape(kindName.c_str()) + "\"}",
                        resultJson, resultCapacity, resultLength);

                UI::ControlOptions options;
                options.Id = controlId.c_str();
                options.Text = controlText.c_str();
                Runtime::Protocol::Json::FindBoolMember(payloadJson, "readOnly", &options.ReadOnly);
                Runtime::Protocol::Json::FindBoolMember(payloadJson, "checked", &options.Checked);
                Runtime::Protocol::Json::FindBoolMember(payloadJson, "keepOpen", &options.KeepOpen);
                Runtime::Protocol::Json::FindBoolMember(payloadJson, "multiline", &options.Multiline);
                Runtime::Protocol::Json::FindIntegerMember(payloadJson, "dialogResult", &options.DialogResult);
                std::string fileFilter;
                Runtime::Protocol::Json::FindStringMember(payloadJson, "filter", &fileFilter);
                options.FileFilter = fileFilter.empty() ? NULL : fileFilter.c_str();
                Runtime::Protocol::Json::FindBoolMember(payloadJson, "save", &options.FileSave);
                UI::ControlLayout layout;
                std::string raw;
                layout.HasBounds = Runtime::Protocol::Json::FindRawMember(payloadJson, "x", &raw);
                if (layout.HasBounds)
                {
                    if (!Runtime::Protocol::Json::FindIntegerMember(payloadJson, "x", &layout.X) ||
                        !Runtime::Protocol::Json::FindIntegerMember(payloadJson, "y", &layout.Y) ||
                        !Runtime::Protocol::Json::FindIntegerMember(payloadJson, "width", &layout.Width) ||
                        !Runtime::Protocol::Json::FindIntegerMember(payloadJson, "height", &layout.Height))
                        return CopyResult(
                            std::string("{\"ok\":false,\"error\":\"invalid layout for dialog control: ") +
                                JsonEscape(controlId.c_str()) + "\"}",
                            resultJson, resultCapacity, resultLength);
                }
                if (!controlId.empty() && dialog->FindControl(controlId.c_str()) != NULL)
                    return CopyResult(
                        std::string("{\"ok\":false,\"error\":\"duplicate dialog control: ") +
                            JsonEscape(controlId.c_str()) + " in dialog " +
                            JsonEscape(idText.c_str()) + "\"}",
                        resultJson, resultCapacity, resultLength);
                UI::IControl* control = dialog->AddControlEx(kind, options, layout);
                if (control == NULL)
                    return CopyResult(
                        std::string("{\"ok\":false,\"error\":\"native dialog rejected control: ") +
                            JsonEscape(controlId.c_str()) + " in dialog " +
                            JsonEscape(idText.c_str()) + "\"}",
                        resultJson, resultCapacity, resultLength);
                int integerValue = 0;
                std::string stringValue;
                if (Runtime::Protocol::Json::FindIntegerMember(payloadJson, "styleFlags", &integerValue) &&
                    !control->SetStyleFlags(static_cast<DWORD>(integerValue))) return FALSE;
                if (Runtime::Protocol::Json::FindStringMember(payloadJson, "pathSeparator", &stringValue) &&
                    (stringValue.size() != 1 || !control->SetPathSeparator(stringValue[0]))) return FALSE;
                if (Runtime::Protocol::Json::FindStringMember(payloadJson, "toolTip", &stringValue) &&
                    !control->SetToolTipText(stringValue.c_str())) return FALSE;
                if (Runtime::Protocol::Json::FindStringMember(payloadJson, "actionOpen", &stringValue) &&
                    !control->SetActionOpen(stringValue.c_str())) return FALSE;
                if (Runtime::Protocol::Json::FindIntegerMember(payloadJson, "actionCommand", &integerValue) &&
                    !control->SetActionPostCommand(static_cast<WORD>(integerValue))) return FALSE;
                if (Runtime::Protocol::Json::FindStringMember(payloadJson, "actionHint", &stringValue) &&
                    !control->SetActionShowHint(stringValue.c_str())) return FALSE;
                std::string progressText;
                Runtime::Protocol::Json::FindStringMember(payloadJson, "progressText", &progressText);
                if (Runtime::Protocol::Json::FindIntegerMember(payloadJson, "progress", &integerValue) &&
                    !control->SetProgress(integerValue, progressText.empty() ? NULL : progressText.c_str())) return FALSE;
                LONGLONG current = 0, total = 0;
                if (Runtime::Protocol::Json::FindInteger64Member(payloadJson, "progressCurrent", &current) &&
                    (!Runtime::Protocol::Json::FindInteger64Member(payloadJson, "progressTotal", &total) ||
                     current < 0 || total < 0 || !control->SetProgressValues(current, total,
                        progressText.empty() ? NULL : progressText.c_str()))) return FALSE;
                int duration = 0, interval = 0;
                if (Runtime::Protocol::Json::FindIntegerMember(payloadJson, "indeterminateDuration", &duration) &&
                    (!Runtime::Protocol::Json::FindIntegerMember(payloadJson, "indeterminateInterval", &interval) ||
                     !control->SetIndeterminateTiming(static_cast<DWORD>(duration), static_cast<DWORD>(interval)))) return FALSE;
                int textColor = 0, backgroundColor = 0;
                if (Runtime::Protocol::Json::FindIntegerMember(payloadJson, "textColor", &textColor) &&
                    (!Runtime::Protocol::Json::FindIntegerMember(payloadJson, "backgroundColor", &backgroundColor) ||
                     !control->SetColor(static_cast<COLORREF>(textColor), static_cast<COLORREF>(backgroundColor)))) return FALSE;
                std::string alignId;
                int buttonMask = 0;
                if (Runtime::Protocol::Json::FindStringMember(payloadJson, "alignControlId", &alignId) &&
                    (!Runtime::Protocol::Json::FindIntegerMember(payloadJson, "buttonMask", &buttonMask) ||
                     !control->SetToolbarHeader(alignId.c_str(), static_cast<DWORD>(buttonMask)))) return FALSE;
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.item")
        {
            std::string controlId, itemText;
            int parentIndex = -1;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId) ||
                !Runtime::Protocol::Json::FindStringMember(payloadJson, "text", &itemText)) return FALSE;
            Runtime::Protocol::Json::FindIntegerMember(payloadJson, "parentIndex", &parentIndex);
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL || !control->AddItem(itemText.c_str(), parentIndex)) return FALSE;
            return CopyResult(std::string("{\"ok\":true,\"itemCount\":") +
                                  std::to_string(control->GetItemCount()) + "}",
                              resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.column")
        {
            std::string controlId, title;
            int width = 180;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId) ||
                !Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title)) return FALSE;
            Runtime::Protocol::Json::FindIntegerMember(payloadJson, "width", &width);
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL || !control->AddColumn(title.c_str(), width)) return FALSE;
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.selection")
        {
            std::string controlId; int selected = -1;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId) ||
                !Runtime::Protocol::Json::FindIntegerMember(payloadJson, "index", &selected)) return FALSE;
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL || !control->SetSelectedIndex(selected)) return FALSE;
            return CopyResult(std::string("{\"ok\":true,\"selectedIndex\":") +
                                  std::to_string(control->GetSelectedIndex()) + "}",
                              resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.clearItems")
        {
            std::string controlId;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId)) return FALSE;
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL || !control->ClearItems()) return FALSE;
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.validation")
        {
            std::string controlId, message; BOOL required = FALSE;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId)) return FALSE;
            Runtime::Protocol::Json::FindStringMember(payloadJson, "message", &message);
            Runtime::Protocol::Json::FindBoolMember(payloadJson, "required", &required);
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL || !control->SetRequired(required) ||
                !control->SetValidationMessage(message.c_str())) return FALSE;
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.checkboxSelection")
        {
            std::vector<std::string> controlIds;
            BOOL tooMany = FALSE;
            int minimum = 0;
            int maximum = 0;
            std::string okControlId;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "okControlId", &okControlId) ||
                !Runtime::Protocol::Json::FindIntegerMember(
                    payloadJson, "minimum", &minimum) ||
                !Runtime::Protocol::Json::FindIntegerMember(
                    payloadJson, "maximum", &maximum) ||
                !CollectUtf8Values(
                    payloadJson, "controlIds", NULL, 64,
                    &controlIds, &tooMany))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"invalid checkbox selection group\"}",
                    resultJson, resultCapacity, resultLength);
            if (tooMany || controlIds.empty() || okControlId.empty() ||
                minimum < 0 || maximum < 1 || minimum > maximum ||
                maximum > static_cast<int>(controlIds.size()))
                return CopyResult(
                    "{\"ok\":false,\"error\":\"invalid checkbox selection bounds\"}",
                    resultJson, resultCapacity, resultLength);

            UI::IControl* okControl = dialog->FindControl(okControlId.c_str());
            if (okControl == NULL ||
                okControl->GetKind() != UI::ControlKindButton)
                return CopyResult(
                    "{\"ok\":false,\"error\":\"checkbox selection OK control must be a button\"}",
                    resultJson, resultCapacity, resultLength);

            Package::RuntimeDialog::CheckboxSelectionGroup group;
            group.OkControl = okControl;
            group.Minimum = minimum;
            group.Maximum = maximum;
            for (size_t index = 0; index < controlIds.size(); ++index)
            {
                const std::string& controlId = controlIds[index];
                for (size_t earlier = 0; earlier < index; ++earlier)
                    if (_stricmp(controlIds[earlier].c_str(), controlId.c_str()) == 0)
                        return CopyResult(
                            "{\"ok\":false,\"error\":\"duplicate checkbox selection control\"}",
                            resultJson, resultCapacity, resultLength);
                UI::IControl* control = dialog->FindControl(controlId.c_str());
                if (control == NULL ||
                    control->GetKind() != UI::ControlKindCheckBox ||
                    control == okControl)
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"checkbox selection controls must be checkboxes\"}",
                        resultJson, resultCapacity, resultLength);
                for (size_t groupIndex = 0;
                     groupIndex < binding->CheckboxSelectionGroups.size();
                     ++groupIndex)
                {
                    const Package::RuntimeDialog::CheckboxSelectionGroup& existing =
                        binding->CheckboxSelectionGroups[groupIndex];
                    if (existing.OkControl == control)
                        return CopyResult(
                            "{\"ok\":false,\"error\":\"overlapping checkbox selection groups\"}",
                            resultJson, resultCapacity, resultLength);
                    for (size_t existingIndex = 0;
                         existingIndex < existing.Controls.size(); ++existingIndex)
                        if (existing.Controls[existingIndex] == control)
                            return CopyResult(
                                "{\"ok\":false,\"error\":\"overlapping checkbox selection groups\"}",
                                resultJson, resultCapacity, resultLength);
                }
                group.Controls.push_back(control);
            }
            for (size_t groupIndex = 0;
                 groupIndex < binding->CheckboxSelectionGroups.size();
                 ++groupIndex)
            {
                const Package::RuntimeDialog::CheckboxSelectionGroup& existing =
                    binding->CheckboxSelectionGroups[groupIndex];
                if (existing.OkControl == okControl)
                    return CopyResult(
                        "{\"ok\":false,\"error\":\"overlapping checkbox selection groups\"}",
                        resultJson, resultCapacity, resultLength);
                for (size_t controlIndex = 0;
                     controlIndex < existing.Controls.size(); ++controlIndex)
                    if (existing.Controls[controlIndex] == okControl)
                        return CopyResult(
                            "{\"ok\":false,\"error\":\"overlapping checkbox selection groups\"}",
                            resultJson, resultCapacity, resultLength);
            }

            binding->CheckboxSelectionGroups.push_back(group);
            if (!RuntimeDialogUpdateEventCallback(binding) ||
                !RuntimeDialogApplyCheckboxSelections(binding))
            {
                binding->CheckboxSelectionGroups.pop_back();
                RuntimeDialogUpdateEventCallback(binding);
                return CopyResult(
                    "{\"ok\":false,\"error\":\"could not apply checkbox selection group\"}",
                    resultJson, resultCapacity, resultLength);
            }
            return CopyResult(
                "{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.events")
        {
            BOOL enabled = FALSE;
            std::string eventName;
            Runtime::Protocol::Json::FindBoolMember(payloadJson, "enabled", &enabled);
            Runtime::Protocol::Json::FindStringMember(payloadJson, "event", &eventName);
            if (enabled)
            {
                if (eventName.empty() || eventName.size() >= _countof(binding->EventName) ||
                    StringCchCopyA(binding->EventName, _countof(binding->EventName), eventName.c_str()) != S_OK)
                    return FALSE;
                binding->EventsEnabled = TRUE;
                if (!RuntimeDialogUpdateEventCallback(binding))
                {
                    binding->EventsEnabled = FALSE;
                    binding->EventName[0] = '\0';
                    RuntimeDialogUpdateEventCallback(binding);
                    return FALSE;
                }
            }
            else
            {
                const BOOL previousEventsEnabled = binding->EventsEnabled;
                const std::string previousEventName = binding->EventName;
                binding->EventsEnabled = FALSE;
                if (!RuntimeDialogUpdateEventCallback(binding))
                {
                    binding->EventsEnabled = previousEventsEnabled;
                    StringCchCopyA(
                        binding->EventName, _countof(binding->EventName),
                        previousEventName.c_str());
                    return FALSE;
                }
                binding->EventName[0] = '\0';
            }
            return CopyResult(std::string("{\"ok\":true,\"enabled\":") +
                                  (enabled ? "true}" : "false}"),
                              resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.show")
            return CopyResult(std::string("{\"ok\":true,\"result\":") +
                                  std::to_string(dialog->ShowModal()) + "}",
                              resultJson, resultCapacity, resultLength);
        if (method == "salamander.ui.dialog.get")
        {
            std::string controlId;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId)) return FALSE;
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL) return FALSE;
            char value[4096]; value[0] = '\0'; control->GetText(value, _countof(value));
            return CopyResult(std::string("{\"ok\":true,\"text\":\"") + JsonEscape(value) +
                                  "\",\"checked\":" + (control->GetChecked() ? "true" : "false") +
                                  ",\"itemCount\":" + std::to_string(control->GetItemCount()) +
                                  ",\"selectedIndex\":" + std::to_string(control->GetSelectedIndex()) + "}",
                              resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.set")
        {
            std::string controlId, value;
            if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "controlId", &controlId) ||
                !Runtime::Protocol::Json::FindStringMember(payloadJson, "value", &value)) return FALSE;
            UI::IControl* control = dialog->FindControl(controlId.c_str());
            if (control == NULL || !control->SetText(value.c_str())) return FALSE;
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.dialog.destroy" || method == "salamander.ui.dialog.close")
        {
            dialog->SetEventCallback(NULL, NULL);
            owner->UI->DestroyDialog(dialog);
            package->Dialogs.erase(package->Dialogs.begin() + dialogIndex);
            delete binding;
            // A properties-style action is usable again as soon as its modal
            // UI has closed. Do not keep swallowing a new double-click while
            // the one-shot process performs its final transport teardown.
            InterlockedExchange(&package->FileSystemActionPending, FALSE);
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        return FALSE;
    }
    if (method == "salamander.ui.controls")
    {
        BOOL shown = owner->UI != NULL &&
                     owner->UI->GetVersion() >= SALAMATRIX_UI_VERSION_1_4 &&
                     owner->UI->ShowControlsShowcase(
                         InteractiveParentWindow(owner->General));
        return CopyResult(std::string("{\"ok\":true,\"shown\":") +
                              (shown ? "true}" : "false}"),
                          resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.viewer.open")
    {
        std::string path;
        std::string renderer = "auto";
        std::string title;
        std::string documentName;
        std::string searchPhrase;
        int searchFlags = 0;
        if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "path", &path) || path.empty())
            return CopyResult("{\"ok\":false,\"error\":\"viewer path is required\"}", resultJson, resultCapacity, resultLength);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "renderer", &renderer);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "documentName", &documentName);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "searchPhrase", &searchPhrase);
        Runtime::Protocol::Json::FindIntegerMember(payloadJson, "searchFlags", &searchFlags);
        // Keep a stable window title even when an older worker drops `title`.
        if (title.empty())
        {
            if (_stricmp(package->Id.c_str(), "JsonViewerNodeJS") == 0 ||
                _stricmp(package->Id.c_str(), "OpenSalamander.JsonWebViewer") == 0)
                title = "JSON Viewer";
            else if (!package->Manifest.Name.empty())
                title = package->Manifest.Name;
        }
        if (documentName.empty() && !owner->PendingViewerDocumentName.empty())
            documentName = owner->PendingViewerDocumentName;
        std::wstring widePath;
        if (!ToWide(path, &widePath))
            return CopyResult("{\"ok\":false,\"error\":\"viewer path is not valid UTF-8\"}", resultJson, resultCapacity, resultLength);

        NativeViewerKind kind = NativeViewerKind::PrismText;
        if (_stricmp(renderer.c_str(), "document") == 0)
            kind = NativeViewerKind::RenderDocument;
        else if (_stricmp(renderer.c_str(), "prism") != 0 && _stricmp(renderer.c_str(), "auto") != 0)
            return CopyResult("{\"ok\":false,\"error\":\"renderer must be auto, prism, or document\"}", resultJson, resultCapacity, resultLength);
        else if (_stricmp(renderer.c_str(), "auto") == 0)
        {
            const char* extension = strrchr(path.c_str(), '.');
            if (extension != NULL)
            {
                static const char* const documentExtensions[] = {
                    ".html", ".htm", ".xhtml", ".mhtml", ".mht", ".md", ".markdown", ".mdown", ".mkd", ".mdx",
                    ".svg", ".svgz", ".webp", ".avif", ".apng", ".png", ".jpg", ".jpeg", ".jfif", ".gif",
                    ".bmp", ".ico", ".tif", ".tiff", ".pdf"};
                for (const char* candidate : documentExtensions)
                    if (_stricmp(extension, candidate) == 0) { kind = NativeViewerKind::RenderDocument; break; }
            }
        }

        RECT placement = {};
        HWND parent = owner->General->GetMainWindowHWND();
        GetWindowRect(parent, &placement);
        int left = 0;
        int top = 0;
        int width = 0;
        int height = 0;
        const bool hasLeft = Runtime::Protocol::Json::FindIntegerMember(payloadJson, "left", &left) != FALSE;
        const bool hasTop = Runtime::Protocol::Json::FindIntegerMember(payloadJson, "top", &top) != FALSE;
        const bool hasWidth = Runtime::Protocol::Json::FindIntegerMember(payloadJson, "width", &width) != FALSE;
        const bool hasHeight = Runtime::Protocol::Json::FindIntegerMember(payloadJson, "height", &height) != FALSE;
        if (hasLeft && hasTop && hasWidth && hasHeight && width > 0 && height > 0)
        {
            placement.left = left;
            placement.top = top;
            placement.right = left + width;
            placement.bottom = top + height;
        }
        else if (owner->HasPendingViewerPlacement &&
                 owner->PendingViewerWidth > 0 && owner->PendingViewerHeight > 0)
        {
            placement.left = owner->PendingViewerLeft;
            placement.top = owner->PendingViewerTop;
            placement.right = owner->PendingViewerLeft + owner->PendingViewerWidth;
            placement.bottom = owner->PendingViewerTop + owner->PendingViewerHeight;
        }
        // Consume the ViewFile rectangle/name after the first open attempt so a
        // later unrelated viewer.open does not reuse a stale size or caption.
        owner->HasPendingViewerPlacement = false;
        owner->PendingViewerDocumentName.clear();
        int showCmd = SW_SHOWNORMAL;
        if (!Runtime::Protocol::Json::FindIntegerMember(payloadJson, "showCmd", &showCmd) ||
            showCmd <= 0)
        {
            showCmd = owner->PendingViewerShowCmd > 0
                          ? static_cast<int>(owner->PendingViewerShowCmd)
                          : SW_SHOWNORMAL;
        }
        BOOL alwaysOnTop = FALSE;
        if (!Runtime::Protocol::Json::FindBoolMember(payloadJson, "alwaysOnTop", &alwaysOnTop))
            alwaysOnTop = owner->PendingViewerAlwaysOnTop;
        BOOL dark = FALSE;
        int configType = 0;
        owner->General->GetConfigParameter(SALCFG_USEWINDOWSDARKMODE, &dark, sizeof(dark), &configType);
        NativeViewerTheme theme = {dark != FALSE,
            owner->General->GetCurrentColor(SALCOL_VIEWER_FG_NORMAL), owner->General->GetCurrentColor(SALCOL_VIEWER_BK_NORMAL),
            owner->General->GetCurrentColor(SALCOL_HOT_PANEL),
            owner->General->GetCurrentColor(SALCOL_VIEWER_FG_SELECTED),
            owner->General->GetCurrentColor(SALCOL_VIEWER_BK_SELECTED)};
        std::wstring customTitle;
        std::wstring customDocumentName;
        if (!title.empty() && !ToWide(title, &customTitle))
            return CopyResult("{\"ok\":false,\"error\":\"viewer title is not valid UTF-8\"}", resultJson, resultCapacity, resultLength);
        if (!documentName.empty() && !ToWide(documentName, &customDocumentName))
            return CopyResult("{\"ok\":false,\"error\":\"viewer documentName is not valid UTF-8\"}", resultJson, resultCapacity, resultLength);
        const wchar_t* pluginName = customTitle.empty()
            ? owner->General->LoadStrW(DLLInstance, IDS_VIEWER_NAME)
            : customTitle.c_str();
        NativeViewerStrings strings = {
            pluginName, owner->General->LoadStrW(DLLInstance, IDS_VIEWER_FILE),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_VIEW), owner->General->LoadStrW(DLLInstance, IDS_VIEWER_CLOSE),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_REFRESH), owner->General->LoadStrW(DLLInstance, IDS_VIEWER_ZOOM_IN),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_ZOOM_OUT), owner->General->LoadStrW(DLLInstance, IDS_VIEWER_ZOOM_RESET),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_LINE_NUMBERS), owner->General->LoadStrW(DLLInstance, IDS_VIEWER_WRAP_LINES),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_SHOW_WHITESPACE),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_LOADING), owner->General->LoadStrW(DLLInstance, IDS_VIEWER_READY),
            owner->General->LoadStrW(DLLInstance, IDS_VIEWER_WEBVIEW_FAILED), owner->General->LoadStrW(DLLInstance, IDS_VIEWER_OPEN_FAILED)};
        strings.editMenu = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_EDIT);
        strings.copy = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_COPY);
        strings.selectAll = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_SELECT_ALL);
        strings.print = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_PRINT);
        strings.find = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_FIND);
        strings.findNext = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_FIND_NEXT);
        strings.findPrevious = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_FIND_PREVIOUS);
        strings.goToLine = owner->General->LoadStrW(DLLInstance, IDS_VIEWER_GOTO_LINE);

        LOGFONT menuFont = {};
        if (!owner->General->GetConfigParameter(SALCFG_MENUFONT, &menuFont, sizeof(menuFont), nullptr))
            GetObjectW(GetStockObject(DEFAULT_GUI_FONT), sizeof(menuFont), &menuFont);
        LOGFONT viewerFont = {};
        if (!owner->General->GetConfigParameter(SALCFG_VIEWERFONT, &viewerFont, sizeof(viewerFont), nullptr))
        {
            viewerFont.lfHeight = -13;
            viewerFont.lfWeight = FW_NORMAL;
            strcpy_s(viewerFont.lfFaceName, "Consolas");
        }

        HICON icon = NULL;
        HICON iconSmall = NULL;
        bool destroyIcons = false;
        if (SalamanderGUI != NULL)
        {
            const bool useDarkIcon =
                DarkModeIsWindowsDarkSchemeSelected() &&
                !package->IconDarkPath.empty();
            const char* preferredPath =
                useDarkIcon ? package->IconDarkPath.c_str()
                            : package->IconPath.c_str();
            if (preferredPath != NULL && preferredPath[0] != '\0')
            {
                icon = SalamanderGUI->CreateSVGIcon(preferredPath, 32);
                iconSmall = SalamanderGUI->CreateSVGIcon(preferredPath, 16);
                if ((icon == NULL || iconSmall == NULL) && useDarkIcon &&
                    !package->IconPath.empty())
                {
                    if (icon == NULL)
                        icon = SalamanderGUI->CreateSVGIcon(package->IconPath.c_str(), 32);
                    if (iconSmall == NULL)
                        iconSmall = SalamanderGUI->CreateSVGIcon(package->IconPath.c_str(), 16);
                }
                destroyIcons = icon != NULL || iconSmall != NULL;
            }
        }

        NativeViewerRequest request = {};
        request.module = DLLInstance;
        request.owner = parent;
        request.filePath = widePath.c_str();
        request.placement = placement;
        request.showCommand = static_cast<UINT>(showCmd);
        request.alwaysOnTop = alwaysOnTop != FALSE;
        request.closeEvent = NULL;
        request.kind = kind;
        request.theme = theme;
        request.strings = strings;
        request.menuFont = menuFont;
        request.gui = SalamanderGUI;
        request.viewerFont = viewerFont;
        request.general = owner->General;
        request.icon = icon;
        request.iconSmall = iconSmall;
        request.destroyIcons = destroyIcons;
        request.documentName = customDocumentName.empty() ? NULL : customDocumentName.c_str();
        std::wstring customSearchPhrase;
        if (!searchPhrase.empty() && !ToWide(searchPhrase, &customSearchPhrase))
            return CopyResult("{\"ok\":false,\"error\":\"viewer search phrase is not valid UTF-8\"}", resultJson, resultCapacity, resultLength);
        request.searchPhrase = customSearchPhrase.empty() ? NULL : customSearchPhrase.c_str();
        request.searchFlags = searchFlags >= 0 ? static_cast<DWORD>(searchFlags) : 0;
        // NativeViewer_Show takes ownership of destroyIcons handles, including on failure.
        const bool opened = NativeViewer_Show(request);
        return CopyResult(std::string("{\"ok\":true,\"opened\":") + (opened ? "true}" : "false}"),
                          resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.fileProperties")
    {
        std::string path;
        std::wstring widePath;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "path", &path) || path.empty() ||
            !ToWide(path, &widePath))
            return FALSE;
        SetLastError(ERROR_SUCCESS);
        const BOOL shown = SHObjectProperties(
            InteractiveParentWindow(owner->General), SHOP_FILEPATH,
            widePath.c_str(), NULL);
        DWORD error = shown ? ERROR_SUCCESS : GetLastError();
        if (!shown && error == ERROR_SUCCESS)
            error = ERROR_GEN_FAILURE;
        return CopyResult(
            std::string("{\"ok\":") + (shown ? "true" : "false") +
                ",\"shown\":" + (shown ? "true" : "false") +
                ",\"error\":" + std::to_string(error) + "}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.messageBox")
    {
        std::string title, message, buttons, icon;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "message", &message);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "buttons", &buttons);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "icon", &icon);
        UINT flags = _stricmp(buttons.c_str(), "yesNo") == 0
                         ? MB_YESNO
                         : MB_OK;
        if (_stricmp(icon.c_str(), "error") == 0)
            flags |= MB_ICONERROR;
        else if (_stricmp(icon.c_str(), "warning") == 0)
            flags |= MB_ICONWARNING;
        else if (_stricmp(icon.c_str(), "question") == 0)
            flags |= MB_ICONQUESTION;
        else if (_stricmp(icon.c_str(), "none") != 0)
            flags |= MB_ICONINFORMATION;
        int result = owner->UI != NULL
                         ? owner->UI->ShowMessageBox(
                               InteractiveParentWindow(owner->General),
                               message.c_str(), title.c_str(),
                               flags)
                         : 0;
        return CopyResult(
            std::string("{\"ok\":true,\"result\":") +
                std::to_string(result) + "}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.pickFile")
    {
        if (owner->UI == NULL)
            return FALSE;

        BOOL save = FALSE;
        std::string title, filter, initialPath;
        Runtime::Protocol::Json::FindBoolMember(payloadJson, "save", &save);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "filter", &filter);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "initial", &initialPath);
        if (title.empty())
            title = save ? "Save file" : "Open file";

        std::vector<char> selectedPath(SAL_MAX_PATH * 3);
        BOOL selected = owner->UI->PickFile(
            InteractiveParentWindow(owner->General), save, title.c_str(),
            filter.c_str(), initialPath.c_str(), &selectedPath[0],
            static_cast<DWORD>(selectedPath.size()));
        return CopyResult(
            std::string("{\"ok\":true,\"selected\":") +
                (selected ? "true" : "false") +
                ",\"path\":\"" +
                JsonEscape(selected ? &selectedPath[0] : "") + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.pickFolder")
    {
        if (owner->UI == NULL)
            return FALSE;

        std::string title, initialPath;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "initial", &initialPath);
        if (title.empty())
            title = "Select folder";

        std::vector<char> selectedPath(SAL_MAX_PATH * 3);
        BOOL selected = owner->UI->PickFolder(
            InteractiveParentWindow(owner->General), title.c_str(),
            initialPath.c_str(), &selectedPath[0],
            static_cast<DWORD>(selectedPath.size()));
        return CopyResult(
            std::string("{\"ok\":true,\"selected\":") +
                (selected ? "true" : "false") +
                ",\"path\":\"" +
                JsonEscape(selected ? &selectedPath[0] : "") + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.renderIcon")
    {
        std::string path;
        int size = 16;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "path", &path);
        Runtime::Protocol::Json::FindIntegerMember(payloadJson, "size", &size);
        if (path.empty() || size < 1 || size > 256 || SalamanderGUI == NULL)
            return CopyResult(
                "{\"ok\":true,\"icon\":\"\"}",
                resultJson, resultCapacity, resultLength);

        HICON icon = SalamanderGUI->CreateSVGIcon(path.c_str(), size);
        const std::string encodedIcon = SerializeWindowIcon(icon);
        if (icon != NULL)
            DestroyIcon(icon);
        return CopyResult(
            std::string("{\"ok\":true,\"icon\":\"") +
                encodedIcon + "\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.operationProgress.create" ||
        method == "salamander.ui.operationProgress.update" ||
        method == "salamander.ui.operationProgress.paused" ||
        method == "salamander.ui.operationProgress.cancelled" ||
        method == "salamander.ui.operationProgress.close")
    {
        if (owner->General == NULL)
            return CopyResult(
                "{\"ok\":false,\"error\":\"operation progress unavailable\"}",
                resultJson, resultCapacity, resultLength);
        if (method == "salamander.ui.operationProgress.create")
        {
            owner->ReleaseProgress(package);
            std::string title;
            BOOL showStatus = TRUE;
            Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
            Runtime::Protocol::Json::FindBoolMember(
                payloadJson, "showStatus", &showStatus);
            void* session = owner->General->OpenOperationProgressEx(
                title.empty() ? "Salamatrix" : title.c_str(), showStatus);
            if (session == NULL)
                return CopyResult(
                    "{\"ok\":false,\"error\":\"operation progress unavailable\"}",
                    resultJson, resultCapacity, resultLength);
            package->OperationProgress = session;
            package->OperationProgressId = package->OperationProgressId == static_cast<ULONGLONG>(-1)
                                               ? 1
                                               : package->OperationProgressId + 1;
            if (package->OperationProgressId == 0)
                package->OperationProgressId = 1;
            char idText[32];
            _ui64toa_s(package->OperationProgressId, idText, _countof(idText), 10);
            return CopyResult(
                std::string("{\"ok\":true,\"progressId\":\"") + idText + "\"}",
                resultJson, resultCapacity, resultLength);
        }
        std::string idText;
        if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "progressId", &idText))
            return CopyResult(
                "{\"ok\":false,\"error\":\"operation progress is not open\"}",
                resultJson, resultCapacity, resultLength);
        char* idEnd = NULL;
        const ULONGLONG progressId = _strtoui64(idText.c_str(), &idEnd, 10);
        if (idEnd == idText.c_str() || *idEnd != '\0' ||
            package->OperationProgress == NULL || package->OperationProgressId != progressId)
            return CopyResult(
                "{\"ok\":false,\"error\":\"operation progress is not open\"}",
                resultJson, resultCapacity, resultLength);
        if (method == "salamander.ui.operationProgress.close")
        {
            void* session = package->OperationProgress;
            package->OperationProgress = NULL;
            package->OperationProgressId = 0;
            owner->General->CloseOperationProgress(session);
            return CopyResult(
                "{\"ok\":true,\"closed\":true}",
                resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.operationProgress.paused")
            return CopyResult(
                std::string("{\"ok\":true,\"paused\":") +
                    (owner->General->OperationProgressPaused(package->OperationProgress) ? "true}" : "false}"),
                resultJson, resultCapacity, resultLength);
        if (method == "salamander.ui.operationProgress.cancelled")
            return CopyResult(
                std::string("{\"ok\":true,\"cancelled\":") +
                    (owner->General->OperationProgressCancelled(package->OperationProgress) ? "true}" : "false}"),
                resultJson, resultCapacity, resultLength);
        std::string operation;
        std::string source;
        std::string preposition;
        std::string target;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "operation", &operation);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "source", &source);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "preposition", &preposition);
        Runtime::Protocol::Json::FindStringMember(payloadJson, "target", &target);
        auto quantity = [&](const char* name) -> unsigned __int64 {
            LONGLONG value = 0;
            if (!Runtime::Protocol::Json::FindInteger64Member(payloadJson, name, &value) || value < 0)
                return 0;
            return static_cast<unsigned __int64>(value);
        };
        const BOOL continued = owner->General->UpdateOperationProgress(
            package->OperationProgress, operation.c_str(), source.c_str(), preposition.c_str(),
            target.c_str(), quantity("fileDone"), quantity("fileTotal"),
            quantity("totalDone"), quantity("totalSize"));
        std::string status;
        Runtime::Protocol::Json::FindStringMember(payloadJson, "status", &status);
        const BOOL statusUpdated = owner->General->UpdateOperationProgressStatus(
            package->OperationProgress, status.c_str());
        return CopyResult(
            std::string("{\"ok\":true,\"continued\":") +
                (continued && statusUpdated ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.ui.progress.create" ||
        method == "salamander.ui.progress.update" ||
        method == "salamander.ui.progress.step" ||
        method == "salamander.ui.progress.setTotals" ||
        method == "salamander.ui.progress.setPositions" ||
        method == "salamander.ui.progress.setTitle" ||
        method == "salamander.ui.progress.setCancelEnabled" ||
        method == "salamander.ui.progress.cancelled" ||
        method == "salamander.ui.progress.close")
    {
        if (owner->UI == NULL)
            return CopyResult(
                "{\"ok\":false,\"error\":\"progress service unavailable\"}",
                resultJson, resultCapacity, resultLength);

        if (method == "salamander.ui.progress.create")
        {
            if (package->Operations == NULL)
                return CopyResult(
                    "{\"ok\":false,\"error\":\"progress requires an operation context\"}",
                    resultJson, resultCapacity, resultLength);
            owner->ReleaseProgress(package);
            std::string title;
            Runtime::Protocol::Json::FindStringMember(payloadJson, "title", &title);
            BOOL twoProgressBars = FALSE;
            BOOL fileProgress = FALSE;
            BOOL cancelEnabled = TRUE;
            Runtime::Protocol::Json::FindBoolMember(
                payloadJson, "twoProgressBars", &twoProgressBars);
            Runtime::Protocol::Json::FindBoolMember(
                payloadJson, "fileProgress", &fileProgress);
            Runtime::Protocol::Json::FindBoolMember(
                payloadJson, "cancelEnabled", &cancelEnabled);
            UI::ProgressDialogOptions options;
            options.Title = title.empty() ? "Salamatrix" : title.c_str();
            options.Parent = InteractiveParentWindow(owner->General);
            options.TwoProgressBars = twoProgressBars;
            options.FileProgress = fileProgress;
            options.CancelEnabled = cancelEnabled;
            package->Progress = owner->UI->CreateProgressDialog(package->Operations);
            if (package->Progress == NULL)
                return CopyResult(
                    "{\"ok\":false,\"error\":\"progress dialog unavailable\"}",
                    resultJson, resultCapacity, resultLength);
            package->Progress->Open(options);
            LONGLONG total = 0;
            if (Runtime::Protocol::Json::FindInteger64Member(
                    payloadJson, "total", &total) && total >= 0)
            {
                LONGLONG total2 = 0;
                if (Runtime::Protocol::Json::FindInteger64Member(
                        payloadJson, "total2", &total2) && total2 >= 0)
                {
                    CQuadWord first;
                    CQuadWord second;
                    first.SetUI64(static_cast<unsigned __int64>(total));
                    second.SetUI64(static_cast<unsigned __int64>(total2));
                    package->Progress->SetTotals(first, second);
                }
                else
                {
                    CQuadWord first;
                    first.SetUI64(static_cast<unsigned __int64>(total));
                    package->Progress->SetTotal(first);
                }
            }
            package->ProgressId = package->ProgressId == static_cast<ULONGLONG>(-1)
                                      ? 1
                                      : package->ProgressId + 1;
            if (package->ProgressId == 0)
                package->ProgressId = 1;
            char idText[32];
            _ui64toa_s(package->ProgressId, idText, _countof(idText), 10);
            return CopyResult(
                std::string("{\"ok\":true,\"progressId\":\"") +
                    idText + "\"}",
                resultJson, resultCapacity, resultLength);
        }

        std::string idText;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "progressId", &idText))
            return FALSE;
        char* idEnd = NULL;
        ULONGLONG progressId = _strtoui64(idText.c_str(), &idEnd, 10);
        if (idEnd == idText.c_str() || *idEnd != '\0' ||
            package->Progress == NULL || package->ProgressId != progressId)
            return FALSE;
        UI::IProgressDialog* progress = package->Progress;
        if (method == "salamander.ui.progress.close")
        {
            owner->ReleaseProgress(package);
            return CopyResult(
                "{\"ok\":true,\"closed\":true}",
                resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.progress.cancelled")
            return CopyResult(
                std::string("{\"ok\":true,\"cancelled\":") +
                    (progress->IsCancelled() ? "true}" : "false}"),
                resultJson, resultCapacity, resultLength);
        if (method == "salamander.ui.progress.setTitle")
        {
            std::string title;
            if (!Runtime::Protocol::Json::FindStringMember(
                    payloadJson, "title", &title))
                return FALSE;
            progress->SetTitle(title.c_str());
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.progress.setCancelEnabled")
        {
            BOOL enabled = TRUE;
            Runtime::Protocol::Json::FindBoolMember(payloadJson, "enabled", &enabled);
            progress->SetCancelEnabled(enabled);
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }
        if (method == "salamander.ui.progress.setTotals")
        {
            LONGLONG total = 0;
            LONGLONG total2 = 0;
            if (!Runtime::Protocol::Json::FindInteger64Member(payloadJson, "total", &total) ||
                !Runtime::Protocol::Json::FindInteger64Member(payloadJson, "total2", &total2) ||
                total < 0 || total2 < 0)
                return FALSE;
            CQuadWord first;
            CQuadWord second;
            first.SetUI64(static_cast<unsigned __int64>(total));
            second.SetUI64(static_cast<unsigned __int64>(total2));
            progress->SetTotals(first, second);
            return CopyResult("{\"ok\":true}", resultJson, resultCapacity, resultLength);
        }

        BOOL delayedPaint = TRUE;
        Runtime::Protocol::Json::FindBoolMember(payloadJson, "delayedPaint", &delayedPaint);
        BOOL continued = TRUE;
        if (method == "salamander.ui.progress.step")
        {
            int amount = 1;
            Runtime::Protocol::Json::FindIntegerMember(payloadJson, "amount", &amount);
            continued = progress->Step(amount, delayedPaint);
        }
        else
        {
            LONGLONG position = 0;
            if (!Runtime::Protocol::Json::FindInteger64Member(payloadJson, "position", &position) ||
                position < 0)
                return FALSE;
            CQuadWord first;
            first.SetUI64(static_cast<unsigned __int64>(position));
            LONGLONG total = 0;
            if (Runtime::Protocol::Json::FindInteger64Member(payloadJson, "total", &total) && total >= 0)
            {
                CQuadWord value;
                value.SetUI64(static_cast<unsigned __int64>(total));
                progress->SetTotal(value);
            }
            std::string text;
            Runtime::Protocol::Json::FindStringMember(payloadJson, "text", &text);
            if (!text.empty())
                progress->AddText(text.c_str(), delayedPaint);
            LONGLONG position2 = 0;
            if (Runtime::Protocol::Json::FindInteger64Member(payloadJson, "position2", &position2) && position2 >= 0)
            {
                CQuadWord second;
                second.SetUI64(static_cast<unsigned __int64>(position2));
                continued = progress->SetPositions(first, second, delayedPaint);
            }
            else
                continued = progress->SetPosition(first, delayedPaint);
        }
        return CopyResult(
            std::string("{\"ok\":true,\"continued\":") +
                (continued && !progress->IsCancelled() ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.storage.keys")
    {
        if (owner->Storage == NULL)
            return FALSE;
        const int count = owner->Storage->GetKeyCount(package->Id.c_str());
        if (count < 0 || count > Storage::SALAMATRIX_STORAGE_MAX_ENTRIES)
            return CopyResult(
                "{\"ok\":false,\"error\":\"storage enumeration failed\"}",
                resultJson, resultCapacity, resultLength);
        struct KeyRecord
        {
            std::string Key;
            Storage::StorageValueType Type;
        };
        std::vector<KeyRecord> records;
        records.reserve(static_cast<size_t>(count));
        for (int index = 0; index < count; ++index)
        {
            char key[Storage::SALAMATRIX_STORAGE_MAX_KEY + 1];
            int required = 0;
            Storage::StorageValueType type = Storage::StorageValueMissing;
            if (!owner->Storage->GetKeyAt(
                    package->Id.c_str(), index, key, _countof(key),
                    &required, &type) ||
                required <= 0 || required > static_cast<int>(_countof(key)) ||
                type < Storage::StorageValueString ||
                type > Storage::StorageValueBoolean ||
                key[required - 1] != '\0')
                return CopyResult(
                    "{\"ok\":false,\"error\":\"storage enumeration changed\"}",
                    resultJson, resultCapacity, resultLength);
            KeyRecord record;
            record.Key = key;
            record.Type = type;
            records.push_back(record);
        }
        std::sort(
            records.begin(), records.end(),
            [](const KeyRecord& left, const KeyRecord& right) {
                const int comparison =
                    _stricmp(left.Key.c_str(), right.Key.c_str());
                return comparison != 0 ? comparison < 0 : left.Key < right.Key;
            });
        std::string response = "{\"ok\":true,\"keys\":[";
        for (size_t index = 0; index < records.size(); ++index)
        {
            if (index != 0)
                response += ",";
            response += "{\"key\":\"" + JsonEscape(records[index].Key.c_str()) +
                        "\",\"type\":\"";
            response += records[index].Type == Storage::StorageValueInteger
                            ? "integer"
                            : records[index].Type == Storage::StorageValueBoolean
                                  ? "boolean"
                                  : "string";
            response += "\"}";
        }
        response += "]}";
        return CopyResult(
            response, resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.storage.schema")
    {
        std::string response = "{\"ok\":true,\"settings\":[";
        for (size_t index = 0; index < package->Manifest.Settings.size(); ++index)
        {
            const CExtensionManifestSetting& setting =
                package->Manifest.Settings[index];
            if (index != 0)
                response += ",";
            response += "{\"key\":\"" + JsonEscape(setting.Key.c_str()) +
                        "\",\"type\":\"";
            if (setting.Type == ExtensionManifestSettingInteger)
                response += "integer";
            else if (setting.Type == ExtensionManifestSettingBoolean)
                response += "boolean";
            else
                response += "string";
            response += "\"";
            if (setting.HasDefault)
            {
                response += ",\"hasDefault\":true,\"default\":";
                if (setting.Type == ExtensionManifestSettingString)
                    response += "\"" +
                                JsonEscape(setting.StringDefault.c_str()) +
                                "\"";
                else if (setting.Type == ExtensionManifestSettingInteger)
                    response += std::to_string(setting.IntegerDefault);
                else
                    response += setting.BooleanDefault ? "true" : "false";
            }
            else
                response += ",\"hasDefault\":false";
            response += ",\"label\":\"" + JsonEscape(setting.Label.c_str()) +
                        "\",\"description\":\"" +
                        JsonEscape(setting.Description.c_str()) +
                        "\",\"group\":\"" + JsonEscape(setting.Group.c_str()) +
                        "\",\"order\":" + std::to_string(setting.Order) +
                        ",\"width\":" + std::to_string(setting.Width) +
                        ",\"multiline\":" +
                        (setting.Multiline ? "true" : "false") + "}";
        }
        response += "]}";
        return CopyResult(
            response, resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.storage.clear")
    {
        if (owner->Storage == NULL)
            return FALSE;
        const BOOL cleared = owner->Storage->ClearExtension(package->Id.c_str());
        return CopyResult(
            std::string("{\"ok\":") + (cleared ? "true}" : "false}"),
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.storage.get")
    {
        std::string key;
        if (!Runtime::Protocol::Json::FindStringMember(
                payloadJson, "key", &key) || owner->Storage == NULL)
            return FALSE;
        const Storage::StorageValueType type = owner->Storage->GetValueType(
            package->Id.c_str(), key.c_str());
        if (type == Storage::StorageValueString)
        {
            int required = 0;
            owner->Storage->GetString(
                package->Id.c_str(), key.c_str(), NULL, 0, &required);
            if (required < 1 ||
                required > Storage::SALAMATRIX_STORAGE_MAX_STRING + 1)
                return FALSE;
            std::vector<char> value(static_cast<size_t>(required), '\0');
            if (!owner->Storage->GetString(
                    package->Id.c_str(), key.c_str(), &value[0],
                    required, NULL))
                return FALSE;
            return CopyResult(
                std::string("{\"ok\":true,\"type\":\"string\",\"value\":\"") +
                    JsonEscape(&value[0]) + "\"}",
                resultJson, resultCapacity, resultLength);
        }
        if (type == Storage::StorageValueInteger)
        {
            LONGLONG value = 0;
            if (!owner->Storage->GetInteger(
                    package->Id.c_str(), key.c_str(), &value))
                return FALSE;
            return CopyResult(
                std::string("{\"ok\":true,\"type\":\"integer\",\"value\":") +
                    std::to_string(static_cast<long long>(value)) + "}",
                resultJson, resultCapacity, resultLength);
        }
        if (type == Storage::StorageValueBoolean)
        {
            BOOL value = FALSE;
            if (!owner->Storage->GetBoolean(
                    package->Id.c_str(), key.c_str(), &value))
                return FALSE;
            return CopyResult(
                std::string("{\"ok\":true,\"type\":\"boolean\",\"value\":") +
                    (value ? "true}" : "false}"),
                resultJson, resultCapacity, resultLength);
        }
        return CopyResult(
            "{\"ok\":true,\"type\":\"missing\"}",
            resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.storage.set")
    {
        std::string key, raw;
        if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "key", &key) ||
            !Runtime::Protocol::Json::FindRawMember(payloadJson, "value", &raw) ||
            owner->Storage == NULL)
            return FALSE;
        BOOL stored = FALSE;
        if (raw == "true" || raw == "false")
        {
            BOOL value = raw == "true" ? TRUE : FALSE;
            stored = owner->Storage->SetBoolean(package->Id.c_str(), key.c_str(), value);
        }
        else if (!raw.empty() && raw[0] == '"')
        {
            std::string value;
            stored = Runtime::Protocol::Json::FindStringMember(payloadJson, "value", &value) &&
                     owner->Storage->SetString(package->Id.c_str(), key.c_str(), value.c_str());
        }
        else
        {
            LONGLONG value = 0;
            stored = Runtime::Protocol::Json::FindInteger64Member(payloadJson, "value", &value) &&
                     owner->Storage->SetInteger(package->Id.c_str(), key.c_str(), value);
        }
        return CopyResult(stored ? "{\"ok\":true}" : "{\"ok\":false}",
                          resultJson, resultCapacity, resultLength);
    }
    if (method == "salamander.storage.remove")
    {
        std::string key;
        if (!Runtime::Protocol::Json::FindStringMember(payloadJson, "key", &key) ||
            owner->Storage == NULL)
            return FALSE;
        BOOL removed = owner->Storage->DeleteValue(package->Id.c_str(), key.c_str());
        return CopyResult(std::string("{\"ok\":true,\"removed\":") +
                              (removed ? "true}" : "false}"),
                          resultJson, resultCapacity, resultLength);
    }
    return CopyResult("{\"ok\":false,\"error\":\"unsupported host method\"}",
                      resultJson, resultCapacity, resultLength);
}

BOOL WINAPI PackageManager::HostDispatchOnMainThread(void* context)
{
    MainThreadDispatch* call = static_cast<MainThreadDispatch*>(context);
    if (call == NULL)
        return FALSE;
    MainThreadDispatch* previous = CurrentMainThreadDispatch;
    CurrentMainThreadDispatch = call;
    Package* package = static_cast<Package*>(call->Context);
    if (package == NULL ||
        InterlockedCompareExchange(&package->Stopping, FALSE, FALSE) != FALSE)
    {
        CurrentMainThreadDispatch = previous;
        return FALSE;
    }
    PackageManager* owner = package != NULL ? package->Owner : NULL;
    if (owner != NULL)
        ++owner->ActiveHostDispatches;
    BOOL result = HostDispatch(
        call->Context, call->Type, call->RequestId, call->PayloadJson,
        call->ResultJson, call->ResultCapacity, call->ResultLength);
    CurrentMainThreadDispatch = previous;
    if (owner != NULL)
        owner->FinishHostDispatch();
    return result;
}

void PackageManager::FinishHostDispatch()
{
    if (ActiveHostDispatches > 0)
        --ActiveHostDispatches;
    if (ActiveHostDispatches == 0 && ActiveExecutions == 0 &&
        RefreshPending && !RefreshInProgress)
        Refresh();
}

void PackageManager::BeginExecution()
{
    if (ExecutionsIdleEvent != NULL)
        ResetEvent(ExecutionsIdleEvent);
    InterlockedIncrement(&ActiveExecutions);
}

void PackageManager::FinishExecution()
{
    const LONG active = InterlockedDecrement(&ActiveExecutions);
    if (active < 0)
    {
        InterlockedExchange(&ActiveExecutions, 0);
        if (ExecutionsIdleEvent != NULL)
            SetEvent(ExecutionsIdleEvent);
        return;
    }
    if (active == 0 && ExecutionsIdleEvent != NULL)
        SetEvent(ExecutionsIdleEvent);
    if (active == 0 && ActiveHostDispatches == 0 &&
        RefreshPending && !RefreshInProgress)
    {
        Refresh();
    }
}

void PackageManager::ReportStartupProgress(
    CSalamanderStartupProgressPhase phase, const char* detail,
    int current, int total) const
{
    if (General == NULL)
        return;
    CSalamanderServiceQuery query;
    CSalamanderServiceResult result;
    memset(&query, 0, sizeof(query));
    memset(&result, 0, sizeof(result));
    query.ServiceId = SALAMANDER_SERVICE_STARTUP_PROGRESS;
    query.MinimumVersion = SALAMANDER_STARTUP_PROGRESS_VERSION_1_0;
    if (General->QueryService(&query, &result) && result.Interface != NULL)
    {
        static_cast<CSalamanderStartupProgressAbstract*>(result.Interface)
            ->ReportStartupProgress(phase, detail, current, total);
    }
}

void PackageManager::ReportShutdownProgress(
    CSalamanderShutdownProgressPhase phase, const char* detail,
    int current, int total) const
{
    if (General == NULL)
        return;
    CSalamanderServiceQuery query;
    CSalamanderServiceResult result;
    memset(&query, 0, sizeof(query));
    memset(&result, 0, sizeof(result));
    query.ServiceId = SALAMANDER_SERVICE_SHUTDOWN_PROGRESS;
    query.MinimumVersion = SALAMANDER_SHUTDOWN_PROGRESS_VERSION_1_0;
    if (General->QueryService(&query, &result) && result.Interface != NULL)
    {
        static_cast<CSalamanderShutdownProgressAbstract*>(result.Interface)
            ->ReportShutdownProgress(phase, detail, current, total);
    }
}

void PackageManager::RegisterToolbarButtons()
{
    if (General == NULL)
        return;
    for (size_t p = 0; p < Packages.size(); ++p)
    {
        Package* package = Packages[p];
        if (package == NULL)
            continue;
        if (!package->RuntimeUsable)
            continue;
        bool hasToolbarCommand = false;
        for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
        {
            const CExtensionManifestCommand& command =
                package->Manifest.Commands[c];
            if (command.Toolbar && command.Visible)
            {
                hasToolbarCommand = true;
                break;
            }
        }
        if (hasToolbarCommand)
        {
            const char* progressDetail = package->Manifest.Name.empty()
                                             ? package->Id.c_str()
                                             : package->Manifest.Name.c_str();
            ReportStartupProgress(
                ssppRegisteringToolbarButtons, progressDetail,
                static_cast<int>(p + 1), static_cast<int>(Packages.size()));
        }
        for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
        {
            const CExtensionManifestCommand& command = package->Manifest.Commands[c];
            if (!command.Toolbar || !command.Visible)
                continue;
            CSalamanderToolbarButton button;
            button.CommandId = package->CommandIds[c];
            button.Title = command.Title.c_str();
            button.IconPath = package->IconPath.c_str();
            button.IconDarkPath = package->IconDarkPath.empty() ? NULL : package->IconDarkPath.c_str();
            button.StableId = package->Id.c_str();
            std::vector<CSalamanderToolbarMenuItem> menuItems;
            if (command.ToolbarMenu)
            {
                button.Enabled = FALSE;
                for (size_t item = 0;
                     item < package->Manifest.Commands.size(); ++item)
                {
                    const CExtensionManifestCommand& menuCommand =
                        package->Manifest.Commands[item];
                    if (menuCommand.Visible && menuCommand.Enabled &&
                        (menuCommand.Menu == "plugin" ||
                         menuCommand.Menu == "both"))
                    {
                        button.Enabled = TRUE;
                    }
                    if (!menuCommand.Visible ||
                        (menuCommand.Menu != "plugin" &&
                         menuCommand.Menu != "both"))
                        continue;
                    CSalamanderToolbarMenuItem menuItem;
                    menuItem.CommandId = package->CommandIds[item];
                    menuItem.Title = menuCommand.Title.c_str();
                    menuItem.Enabled =
                        menuCommand.Enabled ? TRUE : FALSE;
                    menuItem.IconPath =
                        package->CommandIconPaths[item].empty()
                            ? NULL
                            : package->CommandIconPaths[item].c_str();
                    menuItem.IconDarkPath =
                        package->CommandIconDarkPaths[item].empty()
                            ? NULL
                            : package->CommandIconDarkPaths[item].c_str();
                    menuItems.push_back(menuItem);
                }
                button.MenuItems =
                    menuItems.empty() ? NULL : &menuItems[0];
                button.MenuItemCount =
                    static_cast<int>(menuItems.size());
            }
            else
                button.Enabled = command.Enabled ? TRUE : FALSE;
            General->RegisterToolbarButton(&button);
        }
    }
}

BOOL PackageManager::BuildChangeDriveMenu(
    CGUIMenuPopupAbstract* menu, DWORD eventMask, int iconSize,
    HIMAGELIST* imageList, HIMAGELIST* hotImageList)
{
    if (imageList != NULL)
        *imageList = NULL;
    if (hotImageList != NULL)
        *hotImageList = NULL;
    if (menu == NULL || imageList == NULL || hotImageList == NULL ||
        iconSize <= 0)
        return FALSE;

    struct Entry
    {
        DWORD Id;
        std::string Title;
        std::string IconPath;
        std::string IconDarkPath;
        BOOL Enabled;
        int ImageIndex;
    };
    struct Block
    {
        bool IsSubmenu;
        std::string Title;
        std::string IconPath;
        std::string IconDarkPath;
        BOOL Enabled;
        int ImageIndex;
        std::vector<Entry> Entries;

        Block() : IsSubmenu(false), Enabled(TRUE), ImageIndex(-1) {}
    };
    std::vector<Block> blocks;
    std::vector<int> seenCommandIds;

    for (size_t p = 0; p < Packages.size(); ++p)
    {
        Package* package = Packages[p];
        if (package == NULL || !package->RuntimeUsable)
            continue;

        int packageMenuCommandCount = 0;
        bool hasToolbarMenu = false;
        bool toolbarMenuEnabled = false;
        std::string toolbarMenuTitle;
        for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
        {
            const CExtensionManifestCommand& command =
                package->Manifest.Commands[c];
            if (command.Visible && command.Menu != "none")
                ++packageMenuCommandCount;
            if (!command.Visible || !command.Toolbar || !command.ToolbarMenu)
                continue;
            if (!hasToolbarMenu)
                toolbarMenuTitle = command.Title;
            hasToolbarMenu = true;
            for (size_t child = 0;
                 child < package->Manifest.Commands.size(); ++child)
            {
                const CExtensionManifestCommand& menuCommand =
                    package->Manifest.Commands[child];
                if (menuCommand.Visible && menuCommand.Enabled &&
                    (menuCommand.Menu == "plugin" ||
                     menuCommand.Menu == "both"))
                    toolbarMenuEnabled = true;
            }
        }

        std::vector<Entry> packageEntries;
        for (size_t c = 0; c < package->Manifest.Commands.size(); ++c)
        {
            const CExtensionManifestCommand& command =
                package->Manifest.Commands[c];
            // MenuExtension::BuildMenu includes every visible command whose
            // menu is not "none", including context-scoped menu commands.
            const bool inPluginMenu = command.Menu != "none";
            const bool inExtensionBarButton =
                command.Toolbar && !command.ToolbarMenu;
            const bool inExtensionBarMenu = hasToolbarMenu &&
                (command.Menu == "plugin" || command.Menu == "both");
            if (!command.Visible ||
                (!inPluginMenu && !inExtensionBarButton) ||
                command.Title.empty() || c >= package->CommandIds.size())
                continue;

            const int commandId = package->CommandIds[c];
            if (std::find(seenCommandIds.begin(), seenCommandIds.end(), commandId) !=
                seenCommandIds.end())
                continue;
            seenCommandIds.push_back(commandId);

            Entry entry;
            entry.Id = static_cast<DWORD>(commandId);
            entry.Title = command.Title;
            entry.Enabled = command.Enabled ? TRUE : FALSE;
            entry.ImageIndex = -1;
            if (inPluginMenu)
            {
                if (Menu != NULL)
                {
                    const DWORD state = Menu->GetMenuItemState(commandId, eventMask);
                    const bool pluginMenuEnabled =
                        (state & MENU_ITEM_STATE_ENABLED) != 0;
                    const bool extensionBarEnabled =
                        (inExtensionBarButton || inExtensionBarMenu) &&
                        command.Enabled;
                    entry.Enabled =
                        (pluginMenuEnabled || extensionBarEnabled) ? TRUE : FALSE;
                }
                if (c < package->CommandIconPaths.size())
                    entry.IconPath = package->CommandIconPaths[c];
                if (c < package->CommandIconDarkPaths.size())
                    entry.IconDarkPath = package->CommandIconDarkPaths[c];
                if (entry.IconPath.empty() &&
                    (inExtensionBarButton || inExtensionBarMenu))
                {
                    entry.IconPath = package->IconPath;
                    entry.IconDarkPath = package->IconDarkPath;
                }
            }
            else
            {
                // Direct Extension Bar buttons use the package icon.
                entry.IconPath = package->IconPath;
                entry.IconDarkPath = package->IconDarkPath;
            }
            packageEntries.push_back(entry);
        }

        if (packageEntries.empty())
            continue;

        Block block;
        block.IsSubmenu = hasToolbarMenu || packageMenuCommandCount > 1;
        block.Entries.swap(packageEntries);
        if (block.IsSubmenu)
        {
            if (hasToolbarMenu && !toolbarMenuTitle.empty())
                block.Title = toolbarMenuTitle;
            else
            {
                char packageTitle[256];
                StringCchCopyA(
                    packageTitle, _countof(packageTitle),
                    package->Manifest.Name.empty()
                        ? package->Id.c_str()
                        : package->Manifest.Name.c_str());
                if (General != NULL)
                    General->DuplicateAmpersands(
                        packageTitle, _countof(packageTitle));
                block.Title = packageTitle;
            }
            block.IconPath = package->IconPath;
            block.IconDarkPath = package->IconDarkPath;
            // MenuExtension groups are always openable. Extension Bar dropdowns
            // are enabled if any visible plugin/both child is enabled.
            bool packageHasEnabledEntry = false;
            for (size_t e = 0; e < block.Entries.size(); ++e)
                if (block.Entries[e].Enabled)
                    packageHasEnabledEntry = true;
            block.Enabled = packageMenuCommandCount > 1 ||
                                    toolbarMenuEnabled || packageHasEnabledEntry
                                ? TRUE
                                : FALSE;
        }
        blocks.push_back(block);
    }

    Entry reference;
    reference.Id = static_cast<DWORD>(CommandOpenAutomationApiReference);
    reference.Title = "Automation API &Reference...";
    reference.Enabled = Menu != NULL &&
                        (Menu->GetMenuItemState(
                             CommandOpenAutomationApiReference, eventMask) &
                         MENU_ITEM_STATE_ENABLED) != 0;
    reference.ImageIndex = -1;

    int iconCount = 0;
    for (size_t b = 0; b < blocks.size(); ++b)
    {
        Block& block = blocks[b];
        if (block.IsSubmenu && !block.IconPath.empty())
            block.ImageIndex = iconCount++;
        for (size_t e = 0; e < block.Entries.size(); ++e)
        {
            if (!block.Entries[e].IconPath.empty())
                block.Entries[e].ImageIndex = iconCount++;
        }
    }

    // These manifest icons are chosen at runtime from installed extensions,
    // so fixed IDX_TB_* image-list entries cannot represent them. Use the
    // dynamic-menu image-list path and let the host retain the lists through
    // the root Change Drive menu's tracking lifetime.
    CGUIIconListAbstract* colorIcons = NULL;
    CGUIIconListAbstract* grayIcons = NULL;
    if (iconCount > 0 && SalamanderGUI != NULL)
    {
        colorIcons = SalamanderGUI->CreateIconList();
        if (colorIcons == NULL ||
            !colorIcons->Create(iconSize, iconSize, iconCount))
        {
            if (colorIcons != NULL)
                SalamanderGUI->DestroyIconList(colorIcons);
            colorIcons = NULL;
        }
    }
    if (colorIcons != NULL)
    {
        int imageIndex = 0;
        const auto replaceIcon = [&](const std::string& iconPath,
                                     const std::string& iconDarkPath,
                                     int index) -> BOOL
        {
            const bool useDarkIcon =
                DarkModeIsWindowsDarkSchemeSelected() &&
                !iconDarkPath.empty();
            const char* preferredPath =
                useDarkIcon ? iconDarkPath.c_str() : iconPath.c_str();
            HICON icon = SalamanderGUI->CreateSVGIcon(preferredPath, iconSize);
            if (icon == NULL && useDarkIcon)
                icon = SalamanderGUI->CreateSVGIcon(
                    iconPath.c_str(), iconSize);
            if (icon != NULL)
            {
                const BOOL replaced = colorIcons->ReplaceIcon(index, icon);
                DestroyIcon(icon);
                return replaced;
            }
            return FALSE;
        };
        for (size_t b = 0; b < blocks.size(); ++b)
        {
            Block& block = blocks[b];
            if (block.IsSubmenu && !block.IconPath.empty())
            {
                if (!replaceIcon(block.IconPath, block.IconDarkPath, imageIndex))
                    block.ImageIndex = -1;
                ++imageIndex;
            }
            for (size_t e = 0; e < block.Entries.size(); ++e)
            {
                Entry& entry = block.Entries[e];
                if (entry.IconPath.empty())
                    continue;
                if (!replaceIcon(entry.IconPath, entry.IconDarkPath, imageIndex))
                    entry.ImageIndex = -1;
                ++imageIndex;
            }
        }

        grayIcons = SalamanderGUI->CreateIconList();
        if (grayIcons == NULL || !grayIcons->CreateAsCopy(colorIcons, TRUE))
        {
            if (grayIcons != NULL)
                SalamanderGUI->DestroyIconList(grayIcons);
            grayIcons = NULL;
        }
        if (grayIcons != NULL)
        {
            *imageList = grayIcons->GetImageList();
            *hotImageList = colorIcons->GetImageList();
            if (*imageList == NULL || *hotImageList == NULL)
            {
                if (*imageList != NULL)
                    ImageList_Destroy(*imageList);
                if (*hotImageList != NULL)
                    ImageList_Destroy(*hotImageList);
                *imageList = NULL;
                *hotImageList = NULL;
            }
            SalamanderGUI->DestroyIconList(grayIcons);
            grayIcons = NULL;
        }
        SalamanderGUI->DestroyIconList(colorIcons);
        colorIcons = NULL;
    }
    if (*imageList == NULL || *hotImageList == NULL)
    {
        for (size_t b = 0; b < blocks.size(); ++b)
        {
            blocks[b].ImageIndex = -1;
            for (size_t e = 0; e < blocks[b].Entries.size(); ++e)
                blocks[b].Entries[e].ImageIndex = -1;
        }
    }

    const auto destroyImageLists = [&]()
    {
        if (*imageList != NULL)
            ImageList_Destroy(*imageList);
        if (*hotImageList != NULL && *hotImageList != *imageList)
            ImageList_Destroy(*hotImageList);
        *imageList = NULL;
        *hotImageList = NULL;
    };
    const auto insertEntry = [](CGUIMenuPopupAbstract* target,
                                const Entry& entry) -> BOOL
    {
        MENU_ITEM_INFO info = {};
        info.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID |
                    MENU_MASK_STATE | MENU_MASK_IMAGEINDEX;
        info.Type = MENU_TYPE_STRING;
        info.State = entry.Enabled ? 0 : MENU_STATE_GRAYED;
        info.ID = entry.Id;
        info.String = const_cast<char*>(entry.Title.c_str());
        info.ImageIndex = entry.ImageIndex;
        return target->InsertItem(static_cast<DWORD>(-1), TRUE, &info);
    };

    for (size_t b = 0; b < blocks.size(); ++b)
    {
        const Block& block = blocks[b];
        if (!block.IsSubmenu)
        {
            for (size_t e = 0; e < block.Entries.size(); ++e)
            {
                if (!insertEntry(menu, block.Entries[e]))
                {
                    destroyImageLists();
                    return FALSE;
                }
            }
            continue;
        }

        CGUIMenuPopupAbstract* extensionMenu = SalamanderGUI != NULL
                                                  ? SalamanderGUI->CreateMenuPopup()
                                                  : NULL;
        if (extensionMenu == NULL)
        {
            // Preserve the complete command union if a package submenu cannot
            // be allocated; only the grouping degrades to a flat list.
            for (size_t e = 0; e < block.Entries.size(); ++e)
            {
                if (!insertEntry(menu, block.Entries[e]))
                {
                    destroyImageLists();
                    return FALSE;
                }
            }
            continue;
        }

        BOOL childItemsInserted = TRUE;
        for (size_t e = 0; e < block.Entries.size(); ++e)
        {
            if (!insertEntry(extensionMenu, block.Entries[e]))
            {
                childItemsInserted = FALSE;
                break;
            }
        }
        if (!childItemsInserted)
        {
            SalamanderGUI->DestroyMenuPopup(extensionMenu);
            destroyImageLists();
            return FALSE;
        }
        extensionMenu->SetPopupID(0);

        MENU_ITEM_INFO groupInfo = {};
        groupInfo.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID |
                         MENU_MASK_SUBMENU | MENU_MASK_STATE |
                         MENU_MASK_IMAGEINDEX;
        groupInfo.Type = MENU_TYPE_STRING;
        groupInfo.State = block.Enabled ? 0 : MENU_STATE_GRAYED;
        groupInfo.ID = 0;
        groupInfo.SubMenu = extensionMenu;
        groupInfo.String = const_cast<char*>(block.Title.c_str());
        groupInfo.ImageIndex = block.ImageIndex;
        if (!menu->InsertItem(static_cast<DWORD>(-1), TRUE, &groupInfo))
        {
            SalamanderGUI->DestroyMenuPopup(extensionMenu);
            destroyImageLists();
            return FALSE;
        }
    }

    if (!blocks.empty())
    {
        MENU_ITEM_INFO separator = {};
        separator.Mask = MENU_MASK_TYPE;
        separator.Type = MENU_TYPE_SEPARATOR;
        if (!menu->InsertItem(static_cast<DWORD>(-1), TRUE, &separator))
        {
            destroyImageLists();
            return FALSE;
        }
    }

    MENU_ITEM_INFO referenceInfo = {};
    referenceInfo.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_ID |
                         MENU_MASK_STATE | MENU_MASK_IMAGEINDEX;
    referenceInfo.Type = MENU_TYPE_STRING;
    referenceInfo.State = reference.Enabled ? 0 : MENU_STATE_GRAYED;
    referenceInfo.ID = reference.Id;
    referenceInfo.String = const_cast<char*>(reference.Title.c_str());
    referenceInfo.ImageIndex = -1;
    if (!menu->InsertItem(static_cast<DWORD>(-1), TRUE, &referenceInfo))
    {
        destroyImageLists();
        return FALSE;
    }
    return TRUE;
}

void PackageManager::UnregisterToolbarButtons()
{
    if (General == NULL)
        return;
    for (size_t p = 0; p < Packages.size(); ++p)
    {
        Package* package = Packages[p];
        if (package == NULL)
            continue;
        if (!package->CommandIds.empty())
        {
            const char* progressDetail = package->Manifest.Name.empty()
                                             ? package->Id.c_str()
                                             : package->Manifest.Name.c_str();
            ReportShutdownProgress(
                ssdpUnregisteringToolbarButtons, progressDetail,
                static_cast<int>(p + 1),
                static_cast<int>(Packages.size()));
        }
        for (size_t c = 0; c < package->CommandIds.size(); ++c)
            General->UnregisterToolbarButton(package->CommandIds[c]);
    }
}

std::wstring PackageManager::ExpandRoot(const std::wstring& root)
{
    if (root != L"$(SalDir)\\extensions" && root.find(L"$(SalDir)") != 0)
        return root;
    std::vector<wchar_t> module(SAL_MAX_PATH);
    DWORD length = GetModuleFileNameW(NULL, &module[0], static_cast<DWORD>(module.size()));
    if (length == 0 || length >= module.size())
        return root;
    std::wstring salDir(&module[0], length);
    size_t slash = salDir.find_last_of(L"\\/");
    if (slash != std::wstring::npos)
        salDir.erase(slash);
    return salDir + root.substr(9);
}

BOOL PackageManager::MakeDisplayEntryPoint(
    const std::wstring& entryPoint,
    std::string* display)
{
    if (display == NULL)
        return FALSE;
    std::wstring salDir = ExpandRoot(L"$(SalDir)");
    std::wstring value = entryPoint;
    if (entryPoint.size() > salDir.size() &&
        _wcsnicmp(entryPoint.c_str(), salDir.c_str(), salDir.size()) == 0 &&
        (entryPoint[salDir.size()] == L'\\' || entryPoint[salDir.size()] == L'/'))
    {
        value = entryPoint.substr(salDir.size() + 1);
    }
    return ToUtf8(value, display);
}

BOOL PackageManager::ReadUtf8File(const std::wstring& path, std::string* text)
{
    if (text == NULL)
        return FALSE;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    LARGE_INTEGER size;
    BOOL ok = GetFileSizeEx(file, &size) && size.QuadPart >= 0 && size.QuadPart <= 4 * 1024 * 1024;
    if (ok)
    {
        text->assign(static_cast<size_t>(size.QuadPart), '\0');
        DWORD read = 0;
        ok = size.QuadPart == 0 || ReadFile(file, &(*text)[0], static_cast<DWORD>(size.QuadPart), &read, NULL);
        ok = ok && (size.QuadPart == 0 || read == static_cast<DWORD>(size.QuadPart));
    }
    CloseHandle(file);
    return ok;
}

BOOL PackageManager::ToUtf8(const std::wstring& value, std::string* result)
{
    if (result == NULL)
        return FALSE;
    int length = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.c_str(), -1, NULL, 0, NULL, NULL);
    if (length <= 0)
        return FALSE;
    std::vector<char> buffer(static_cast<size_t>(length));
    if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.c_str(), -1,
                            &buffer[0], length, NULL, NULL) <= 0)
        return FALSE;
    result->assign(&buffer[0]);
    return TRUE;
}

BOOL PackageManager::ToWide(const std::string& value, std::wstring* result)
{
    if (result == NULL)
        return FALSE;
    int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1, NULL, 0);
    if (length <= 0)
        return FALSE;
    std::vector<wchar_t> buffer(static_cast<size_t>(length));
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(), -1,
                            &buffer[0], length) <= 0)
        return FALSE;
    result->assign(&buffer[0]);
    return TRUE;
}

BOOL PackageManager::CopyResult(const std::string& value, char* result, DWORD capacity, DWORD* length)
{
    if (result == NULL || length == NULL || capacity == 0 || value.size() + 1 > capacity)
        return FALSE;
    memcpy(result, value.c_str(), value.size() + 1);
    *length = static_cast<DWORD>(value.size());
    return TRUE;
}

} // namespace Packages
} // namespace Salamatrix
