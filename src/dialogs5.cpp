// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-14 | Apply unsaved custom handler field edits on Configuration OK and keep the handler identity on rename. | F4 must launch the edited command even when the page Save button was not pressed, and associations must follow a renamed editor. | https://github.com/KRtkovo-eu-AI/salamander/issues/989 | meta/muse-ember-1.1:free |
// | 2026-12-12 | Reproject runtime handlers when Configuration accepts custom handler edits. | Make F4 use the updated command, arguments, and initial directory from a named editor. | https://github.com/KRtkovo-eu-AI/salamander/issues/989 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-10 | Share the DPI-aware icon conversion for native menus. | Reuse transparent menu bitmaps for the drop shield and release failed conversions. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | gpt-6.2-sol |
// | 2026-12-09 | Alphabetize extensions from the manager sort button. | The button ordered plug-ins only, so extension rows stayed in install order. | https://github.com/KRtkovo-eu-AI/salamander/issues/979 | Grok 4.7 |
// | 2026-12-08 | Keep extension settings that do not fit the edit field. | A longer stored string must survive OK instead of being replaced by an empty field. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-07 | Route extension Configuration buttons to package handlers. | Extensions can render dynamic settings with the Salamatrix UI framework. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-05 | Transfer the custom tab-button height setting. | Apply the configured bar height immediately and keep empty values at the native default. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-04 | Enable tooltip thumbnails only with panel tooltips. | Keep the child preference unavailable while its parent feature is off. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Transfer the panel tooltip thumbnail preference. | Keep the Appearance checkbox connected to configuration state. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Allocate the Change Drive order header without throwing. | A failed header allocation stays on the existing low-memory path. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Show WSL in the order list only while its checkbox is on. | The row is not offered when Windows Subsystem for Linux is turned off. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Replace the Change Drive order combo with a movable list. | Plugin items, Hot Paths, and WSL can be arranged, and the WSL checkbox follows availability. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Save the WSL Drive Bar checkbox and refresh the bars. | Turning the option on or off updates the buttons immediately. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-11-27 | Delete selected file-association patterns as complete rows. | Confirm and remove every action for selected patterns while preserving Set Unassigned for individual targets. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-27 | Make Add reliably start a blank custom-handler draft. | Clear the list selection before committing draft state and clearing its fields. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-27 | Add creation and safe confirmed deletion for custom handlers. | Manage viewer/editor handlers directly from their detail pages without orphaning File Associations. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-13 | Mark edited association controls as user overrides during validation. | Keep Configuration OK and page navigation from saving visible targets without projecting them into file actions. |  | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-10 | Unify association status, badge color, and conflict filtering. | Apply the same User-first status calculation to the badge, counts, and Conflicts checkbox. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Prioritize effective user provenance in matrix badges. | Show User after an override replaces a default/plugin association while retaining Conflict for any unresolved action on the same pattern. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Keep selected pattern keys independent from Apply editor values. | Do not let the Pattern edit field overwrite the matrix selection while reading Action, Target, and Target ID. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Seed Apply from the selected association before reading editor fields. | Preserve the established Configuration save path's pattern fallback while letting the detail controls override the action. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Keep canonical rows intact during association Apply. | Do not discard stored rows as a workaround for the pattern source bug. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Flush successful Apply edits to the active configuration store. | Persist association changes immediately when the selected backend is the portable config file. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Build Apply records from detail controls and refresh from canonical state. | Treat matrix selection only as pattern keys, save the current editor fields, then repopulate the table from the saved model. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Restore the direct user-override Apply path. | Undo the later SetUserTarget refactor that made the Apply transaction fail against the page's conflict rows. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-10 | Fall back from blank pattern text in every control-read path. | Treat whitespace-only edit text as empty so Apply does not fail during pattern normalization. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Resolve Apply patterns from the selected matrix row before validation. | Prevent stale or cleared pattern edit text from aborting a valid association update. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Preserve the focused pattern during multi-select Apply. | Avoid rejecting every Apply with an empty pattern when the pattern field displays only a multi-select summary. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Route Apply through the model's user-target operation. | Remove the UI's competing row-upsert path that diverged from canonical override semantics and caused edits to revert. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Restore Target ID selection by stable identity. | Keep saved handlers selected when their display label changes or combo indexes differ from catalog indexes. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Reject failed association commits using the current result. | Do not mistake a stale runtime-projection flag for a successful user override, and keep commit errors visible after refresh. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Remove an extra closing brace in conflict status update. | Fix C2059/C2143/C2447 syntax errors caused by a stray brace that closed the selectedCount block too early. | | nvidia/nemotron-3.5-super-vl:free |
// | 2026-11-09 | Match the selected Target ID by its visible catalog entry. | Prevent Apply from restoring a different plugin when the combo's item mapping and displayed selection diverge. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Read association targets from the selected catalog item. | Keep Target ID identity and target kind coupled through Apply instead of relying on combo row positions. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Apply association overrides to the selected pattern set. | Avoid focusing an unrelated association after bulk Apply and retain the intended user target over every default candidate. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Give user overrides precedence over retained association conflicts. | Show the selected target after Apply and clear conflict state when a user choice overrides its exact pattern and action. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Commit association detail Apply changes immediately. | Preserve the selected row as the edit base and persist resolved plugin conflicts through the active configuration storage. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Qualify the Win32 GetParent call in conflict status painting. | Avoid resolving GetParent to the CDialog member overload during compilation. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Transfer the Change Drive block order setting. | Load and apply the localized Plugin/Hot Paths first choice. | https://github.com/KRtkovo-eu-AI/salamander/issues/772 | GPT-6 (Codex) |
// | 2026-11-09 | Render Unassigned matrix targets as a dash. | Match empty default cells while keeping the Target selectors explicitly labeled Unassigned. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Keep the Custom Handler Save button inside its group box. | Leave clearance from the Handler details border after right-aligning the button. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Highlight conflict explanations based on the displayed status. | Keep conflict text visibly distinct even when the selected association is a non-conflicting member of a conflicting matrix row. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Paint conflict status text directly in its static control. | Bypass common-control theme repainting that can replace the requested foreground color. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Initialize the association matrix at its sorted first row. | Avoid scrolling to the first stored model entry when it sorts somewhere below the top of the table. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Allow Configuration OK to close when association projection is blocked. | A valid canonical model is already retained; a temporarily unavailable runtime adapter must not veto closing the dialog. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Add association patterns through Salamander's existing rename input dialog. | Prompt for a pattern, add an unassigned row, and select it for immediate configuration. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Count Pack and Unpack archive filters independently and stabilize matrix painting. | Keep the archive tab count matched to its selected submenu and prevent native hover repaints from flashing over the custom matrix. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Highlight selected association conflict details. | Make the conflict explanation easy to identify in both color schemes. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Let Configuration OK accept valid associations while runtime projection is blocked. | Keep the canonical choices and allow the lifecycle to retry projection when plug-in handlers are ready. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Right-align the Custom Handler Save button on resize. | Keep Save aligned with the right edge of Handler details at every dialog width. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Show the configured legacy editor for the universal pattern and add detail Apply. | Expose the actual editor command in the matrix and commit edits to the page model on demand. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Fix opaque backgrounds while painting association text and badges. | Save and restore the offscreen GDI context and explicitly use transparent text backgrounds. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Fit the association details caption to its text. | Keep the group-box title from covering the full top border. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Balance spacing around the compact association filter row. | Give the second filter row equal clearance from the first row and the matrix. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Buffer association matrix painting and preserve header and grid lines. | Prevent flicker and keep the native column header visible while repainting colored cells. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Improve Custom Viewers and Editors page layout and columns. | Group editor fields, explain each page, and show saved arguments and initial directories. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Paint the association matrix after native list-view painting. | Ensure dark cell fills and status badges survive themed control rendering. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Paint the association matrix in the final list-view pass. | Prevent common-control theming from covering dark cell backgrounds and provenance badges. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Balance vertical spacing around the association conflict message. | Give the conflict label equal clearance from Target ID and the detail panel bottom. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Align the Action label beside its action buttons. | Keep the form label from overlapping the five action selectors. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Render association action pages with owner-drawn buttons. | Keep tabs and dark-mode matrix colors visible when native tab painting is unavailable. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Fix dark-mode tab border drawing arguments. | Use the Win32 FrameRect signature and system color identifier accepted by the compiler. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Paint association matrix cells and status badges per subitem. | Apply the dark palette and provenance badges after native list-view painting. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Replace association detail selectors with five action tabs. | Keep the chosen matrix action stable and bind Pack/Unpack to dedicated pages. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Correct wildcard editor targets and paint the matrix after native theming. | Resolve the legacy editor ID to its configured executable and keep cell backgrounds and state badges visible in dark mode. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Show the configured default editor for `*.*` in the matrix. | Reflect the Category Edit fallback even when it has no separate universal-pattern association row. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Apply matrix colors after shared dark theming and paint every cell. | Keep the requested dark background and ensure all columns, selection, and status badges are rendered by the association page. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Split archive operations into independent matrix columns and filters. | Make Pack and Unpack associations separately visible and filterable from the Panel Archive tab. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Correct association matrix theme and selection rendering. | Use the requested dark background and keep row selection consistent while making status badges readable. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Replace Preset with category-aware Built-in target IDs. | Show the actual legacy editor application for Edit and keep viewer built-ins labeled Internal Viewer. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Add saved custom handlers to association target selectors. | Let viewer/edit categories select matching custom definitions by ID. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Show and resolve exact-target conflicts only. | Report competing owners of one pattern without treating fallback masks or different extensions as collisions. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Apply association layout after property-page anchors. | Prevent generic resize handling from moving detail controls, Help, and the final category tab back to template coordinates; place Extensions after Plugin. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Stabilize association resizing, color badges, extension targets, and conflict details. | Keep the entire editor inside its panel, display colored target icons and expose exact conflict partners. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Fix dialogs5.cpp build errors. | Add missing <algorithm> for std::stable_sort and move WM_DESTROY case inside the enclosing switch. | | opencode |
// | 2026-11-09 | Add the all-associations view and category-aware target details. | Keep matrix values in their own columns and expose accurate source and state filters with target icons. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Repair association detail layout, selection, drawing and sorting. | Keep the responsive editor readable while exposing colored states and multiselect actions. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Reshape the association matrix and category navigation. | Match the approved mockup with per-category filtering, explicit source/status columns, and theme-aware provenance colors. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Display extension owners distinctly from the framework plugin. | Keep Salamatrix extension associations identifiable in the canonical matrix without changing actual framework ownership. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Refresh migrated associations without a restart. | Ensure clean/default and legacy rows are materialized before the page reads lifecycle state. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-09 | Pack association actions into every available button row. | Keep localized action captions inside the page during narrow Configuration window resizes. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Use a responsive report matrix for file associations. | Keep headers, scrolling, colored provenance cells, detail controls and action buttons usable at every page size. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Display provenance and allow multiple association rows. | Make the canonical editor usable for defaults, conflicts, overrides, and newly added entries. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Publish canonical association edits only when configuration is accepted. | Keep validation and Cancel side-effect free while retaining transactional runtime projection. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Implement the canonical file-association editor page. | Provide one editable, validated UI for viewers, editors, and panel archive associations. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-04 | Ask Salamatrix to integrate extension installs before listing them. | A package copied after startup stayed invisible in Plugin Manager until another restart. | | Grok 4.7 |
// | 2026-11-04 | Explain when an extension runtime is missing. | Installing a Salamatrix extension whose interpreter is absent failed activation with no dialog. | | Grok 4.7 |
// | 2026-11-04 | Match the missing-runtime dialog linkage to its declaration. | The dllexport definition did not match the earlier declaration. | | Grok 4.7 |

#include "precomp.h"

#include <algorithm>
#include <new>
#include <string>
#include <vector>

#include <uxtheme.h>
#include <vsstyle.h>

#include "tasklist.h"
#include "mainwnd.h"
#include "edtlbwnd.h"
#include "cfgdlg.h"
#include "wslnav.h"
#include "drivefreespace.h"
#include "dialogs.h"
#include "pluginsecurity.h"
#include "usermenu.h"
#include "execute.h"
#include "plugins.h"
#include "fileswnd.h"
#include "gui.h"
#include "menu.h"
#include "shellib.h"
#include "consts.h"
#include "darkmode.h"
#include "svg.h"
#include "common/winlibdpi.h"
#include "configstorage.h"
#include "plugins/salamatrix/salamatrix_storage.h"
#include "plugins/salamatrix/salamatrix_ui.h"
#include "plugins/salamatrix/salamatrix_extensions.h"
#include "fileassoclifecycle.h"
#include "third_party/darkmodelib/include/Darkmodelib.h"

static char LastSelectedPluginDLLName[MAX_PATH] = {0}; // after reopening Plugins Manager, select the last chosen plugin

namespace
{
enum { FileAssociationTargetExtensionsChoice = 100 };
static const UINT WM_APP_FILEASSOCIATION_SELECTMATRIXCELL = WM_APP + 0x3AB;

BOOL HasStablePluginKey(const char* value, const char* stableKey)
{
    if (value == NULL || stableKey == NULL)
        return FALSE;

    int stableKeyLength = (int)strlen(stableKey);
    if ((int)strlen(value) < stableKeyLength)
        return FALSE;
    return StrNICmp(value, stableKey, stableKeyLength) == 0 &&
           (value[stableKeyLength] == 0 || value[stableKeyLength] == '-' || value[stableKeyLength] == '_');
}

BOOL IsPluginName(const char* value, const char* name)
{
    return value != NULL && name != NULL && StrICmp(value, name) == 0;
}

bool ShouldUsePluginsDarkPalette()
{
    return DarkModeShouldUseDarkColors();
}

BOOL GetLoadedSamandarinUpdateNotifier(CPluginData** plugin)
{
    int samandarinIndex;
    if (Plugins.FindDLL("samandarin\\samandarin.spl", samandarinIndex))
    {
        CPluginData* samandarin = Plugins.Get(samandarinIndex);
        if (samandarin != NULL && samandarin->GetLoaded())
        {
            if (plugin != NULL)
                *plugin = samandarin;
            return TRUE;
        }
    }

    if (plugin != NULL)
        *plugin = NULL;
    return FALSE;
}

void SetPluginManagerText(HWND ctrl, const char* text)
{
    if (text == NULL)
        text = "";

    int required = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (required == 0)
    {
        codePage = CP_ACP;
        flags = 0;
        required = MultiByteToWideChar(codePage, flags, text, -1, NULL, 0);
    }

    if (required > 0)
    {
        std::vector<WCHAR> wide(required);
        if (MultiByteToWideChar(codePage, flags, text, -1, wide.data(), required) != 0)
        {
            // Some plugin metadata may already contain U+FFFD from an earlier
            // lossy conversion.  Repair the known copyright pattern before
            // showing it, otherwise SetWindowTextW would faithfully display
            // the replacement character.
            const WCHAR copyrightPrefix[] = L"Copyright ";
            size_t copyrightPrefixLen = ARRAYSIZE(copyrightPrefix) - 1;
            if (wcsncmp(wide.data(), copyrightPrefix, copyrightPrefixLen) == 0 &&
                wide[copyrightPrefixLen] == 0xFFFD)
            {
                wide[copyrightPrefixLen] = 0x00A9;
            }

            SetWindowTextW(ctrl, wide.data());
            return;
        }
    }

    SetWindowText(ctrl, text);
}

} // anonymous namespace

Salamatrix::Extensions::IExtensionsService* QueryExtensionService()
{
    CSalamanderServiceQuery query;
    memset(&query, 0, sizeof(query));
    query.ServiceId = SALAMATRIX_SERVICE_EXTENSIONS;
    query.MinimumVersion = SALAMATRIX_EXTENSIONS_VERSION_1_3;
    CSalamanderServiceResult result;
    memset(&result, 0, sizeof(result));
    if (!Plugins.QueryService(&query, &result) || result.Interface == NULL)
        return NULL;
    return static_cast<Salamatrix::Extensions::IExtensionsService*>(result.Interface);
}

Salamatrix::Storage::IStorageService* QueryExtensionStorageService()
{
    CSalamanderServiceQuery query;
    memset(&query, 0, sizeof(query));
    query.ServiceId = SALAMATRIX_SERVICE_STORAGE;
    query.MinimumVersion = SALAMATRIX_STORAGE_VERSION_1_0;
    CSalamanderServiceResult result;
    memset(&result, 0, sizeof(result));
    if (!Plugins.QueryService(&query, &result) || result.Interface == NULL)
        return NULL;
    return static_cast<Salamatrix::Storage::IStorageService*>(result.Interface);
}

Salamatrix::UI::IUIService* QueryExtensionUIService()
{
    CSalamanderServiceQuery query;
    memset(&query, 0, sizeof(query));
    query.ServiceId = SALAMATRIX_SERVICE_UI;
    query.MinimumVersion = SALAMATRIX_UI_VERSION_1_0;
    CSalamanderServiceResult result;
    memset(&result, 0, sizeof(result));
    if (!Plugins.QueryService(&query, &result) || result.Interface == NULL)
        return NULL;
    return static_cast<Salamatrix::UI::IUIService*>(result.Interface);
}

static const char* DescribeMissingExtensionRuntime(const char* runtimeId)
{
    if (runtimeId == NULL || runtimeId[0] == 0)
        return "";
    if (_stricmp(runtimeId, "JavaScript.Node") == 0)
        return "Node.js";
    if (_stricmp(runtimeId, "Python.CPython") == 0)
        return "Python";
    if (_stricmp(runtimeId, "PowerShell") == 0)
        return "PowerShell";
    if (_stricmp(runtimeId, "PHP.CLI") == 0)
        return "PHP";
    if (_stricmp(runtimeId, "Lua") == 0)
        return "Lua";
    return runtimeId;
}

static std::string FormatExtensionRuntimeMessage(
    const char* format, const char* extensionName, const char* runtimeName)
{
    std::string result;
    if (format == NULL)
        return result;
    const char* first = strstr(format, "%s");
    if (first == NULL)
        return format;
    result.append(format, static_cast<size_t>(first - format));
    if (extensionName != NULL)
        result += extensionName;
    const char* rest = first + 2;
    const char* second = strstr(rest, "%s");
    if (second == NULL)
    {
        result += rest;
        return result;
    }
    result.append(rest, static_cast<size_t>(second - rest));
    if (runtimeName != NULL)
        result += runtimeName;
    result += second + 2;
    return result;
}

static volatile LONG UnavailableRuntimeDialogShowing = 0;

struct UnavailableRuntimeDialogGuard
{
    ~UnavailableRuntimeDialogGuard()
    {
        InterlockedExchange(&UnavailableRuntimeDialogShowing, 0);
    }
};

extern "C" __declspec(dllexport) void WINAPI SalamanderShowUnavailableExtensionRuntimes(
    HWND parent, const char* extensionId)
{
    if (InterlockedCompareExchange(&UnavailableRuntimeDialogShowing, 1, 0) != 0)
    {
        return;
    }
    UnavailableRuntimeDialogGuard showingGuard;
    (void)showingGuard;

    Salamatrix::Extensions::IExtensionsService* service = QueryExtensionService();
    std::string body;
    if (service != NULL)
    {
        const int count = service->GetExtensionCount();
        for (int index = 0; index < count; ++index)
        {
            Salamatrix::Extensions::ExtensionInfo info;
            if (!service->GetExtensionInfo(index, &info))
                continue;
            if (extensionId != NULL && extensionId[0] != 0 &&
                _stricmp(info.Descriptor.Id, extensionId) != 0)
                continue;
            const DWORD flags = info.Descriptor.Flags;
            if ((flags & Salamatrix::Extensions::ExtensionFlagDisabled) != 0)
                continue;
            const bool executableMissing =
                (flags & Salamatrix::Extensions::ExtensionFlagRuntimeExecutableUnavailable) != 0;
            const bool providerMissing =
                (flags & Salamatrix::Extensions::ExtensionFlagRuntimeUnavailable) != 0;
            if (!executableMissing && !providerMissing)
                continue;
            const char* format = LoadStr(
                executableMissing ? IDS_EXTENSIONRUNTIMEEXECUTABLE
                                  : IDS_EXTENSIONRUNTIMEPROVIDER);
            std::string formatCopy = format != NULL ? format : "";
            const char* name = info.Descriptor.Name[0] != 0
                                   ? info.Descriptor.Name
                                   : info.Descriptor.Id;
            std::string paragraph = FormatExtensionRuntimeMessage(
                formatCopy.c_str(), name,
                DescribeMissingExtensionRuntime(info.Descriptor.RuntimeId));
            if (paragraph.empty())
                continue;
            if (!body.empty())
                body += "\n\n";
            body += paragraph;
        }
    }

    if (!body.empty())
    {
        std::string title = LoadStr(IDS_ERRORTITLE);
        SalMessageBox(
            parent, body.c_str(), title.c_str(), MB_OK | MB_ICONEXCLAMATION);
    }
}

//
// ****************************************************************************
// CPluginsDlg
//

namespace
{
enum
{
    MaxPluginManagerExtensionSettings = 24
};

struct CExtensionSettingsControl
{
    Salamatrix::Extensions::ExtensionSettingInfo Setting;
    Salamatrix::UI::IControl* Control;
    BOOL KeepStoredValue;
};

BOOL ConfigureManifestExtensionSettings(
    HWND parent,
    const Salamatrix::Extensions::ExtensionInfo& extension,
    Salamatrix::Extensions::IExtensionsService* extensions,
    Salamatrix::Storage::IStorageService* storage,
    Salamatrix::UI::IUIService* ui)
{
    if (extensions == NULL || storage == NULL || ui == NULL)
        return FALSE;
    const int settingCount = extensions->GetExtensionSettingCount(
        extension.Descriptor.Id);
    if (settingCount <= 0)
        return FALSE;
    if (settingCount > MaxPluginManagerExtensionSettings)
    {
        SalMessageBox(
            parent, LoadStr(IDS_PLUGINEXTCONFIGTOOMANY),
            LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }

    std::vector<Salamatrix::Extensions::ExtensionSettingInfo> settings(settingCount);
    int contentHeight = 12;
    for (int index = 0; index < settingCount; ++index)
    {
        if (!extensions->GetExtensionSettingInfo(
                extension.Descriptor.Id, index, &settings[index]))
            return FALSE;
        contentHeight += settings[index].Multiline ? 64 : 28;
    }

    Salamatrix::UI::DialogOptions options;
    options.Title = extension.Descriptor.Name;
    options.Parent = parent;
    options.Width = 440;
    options.Height = static_cast<short>(72 + contentHeight);
    Salamatrix::UI::IDialog* dialog = ui->CreateSalamatrixDialog(options);
    if (dialog == NULL)
        return FALSE;

    std::vector<CExtensionSettingsControl> controls;
    BOOL valid = TRUE;
    for (int index = 0; index < settingCount && valid; ++index)
    {
        CExtensionSettingsControl entry;
        entry.Control = NULL;
        entry.KeepStoredValue = FALSE;
        entry.Setting = settings[index];

        const char* label = entry.Setting.Label[0] != 0
                                ? entry.Setting.Label
                                : entry.Setting.Key;
        std::string displayLabel;
        if (entry.Setting.Group[0] != 0)
        {
            displayLabel = entry.Setting.Group;
            displayLabel += ": ";
        }
        displayLabel += label;

        Salamatrix::UI::ControlOptions controlOptions;
        Salamatrix::UI::ControlLayout layout;
        layout.HasBounds = TRUE;
        layout.X = 12;
        layout.Y = 12;
        for (int previous = 0; previous < index; ++previous)
            layout.Y += settings[previous].Multiline ? 64 : 28;
        layout.Width = 408;
        layout.Height = entry.Setting.Multiline ? 54 : 18;
        if (entry.Setting.Type == Salamatrix::Extensions::ExtensionSettingBoolean)
        {
            controlOptions.Id = entry.Setting.Key;
            controlOptions.Text = displayLabel.c_str();
            BOOL checked = FALSE;
            if (storage->GetValueType(
                    extension.Descriptor.Id, entry.Setting.Key) ==
                Salamatrix::Storage::StorageValueBoolean)
            {
                storage->GetBoolean(
                    extension.Descriptor.Id, entry.Setting.Key, &checked);
            }
            controlOptions.Checked = checked;
            entry.Control = dialog->AddControlEx(
                Salamatrix::UI::ControlKindCheckBox, controlOptions, layout);
        }
        else
        {
            Salamatrix::UI::ControlOptions labelOptions;
            char labelId[140];
            _snprintf_s(
                labelId, _countof(labelId), _TRUNCATE,
                "label.%s", entry.Setting.Key);
            labelOptions.Id = labelId;
            labelOptions.Text = displayLabel.c_str();
            Salamatrix::UI::ControlLayout labelLayout = layout;
            labelLayout.Width = 150;
            if (dialog->AddControlEx(
                    Salamatrix::UI::ControlKindLabel,
                    labelOptions, labelLayout) == NULL)
            {
                valid = FALSE;
                break;
            }
            controlOptions.Id = entry.Setting.Key;
            std::vector<char> value(16385, 0);
            if (entry.Setting.Type == Salamatrix::Extensions::ExtensionSettingInteger)
            {
                LONGLONG integerValue = 0;
                if (storage->GetValueType(
                        extension.Descriptor.Id, entry.Setting.Key) ==
                    Salamatrix::Storage::StorageValueInteger)
                {
                    storage->GetInteger(
                        extension.Descriptor.Id, entry.Setting.Key, &integerValue);
                }
                _snprintf_s(
                    &value[0], value.size(), _TRUNCATE, "%lld", integerValue);
            }
            else if (storage->GetValueType(
                         extension.Descriptor.Id, entry.Setting.Key) ==
                     Salamatrix::Storage::StorageValueString)
            {
                int required = 0;
                storage->GetString(
                    extension.Descriptor.Id, entry.Setting.Key,
                    NULL, 0, &required);
                if (required > static_cast<int>(value.size()))
                    entry.KeepStoredValue = TRUE;
                else if (required > 1)
                {
                    storage->GetString(
                        extension.Descriptor.Id, entry.Setting.Key,
                        &value[0], static_cast<int>(value.size()), NULL);
                }
            }
            controlOptions.Text = &value[0];
            controlOptions.Multiline = entry.Setting.Multiline;
            layout.X = 170;
            layout.Width = entry.Setting.Width;
            if (layout.Width < 120)
                layout.Width = 120;
            if (layout.Width > options.Width - layout.X - 12)
                layout.Width = options.Width - layout.X - 12;
            entry.Control = dialog->AddControlEx(
                Salamatrix::UI::ControlKindTextBox, controlOptions, layout);
        }
        if (entry.Control == NULL)
            valid = FALSE;
        else
            controls.push_back(entry);
    }

    Salamatrix::UI::ControlOptions okOptions;
    okOptions.Id = "ok";
    okOptions.Text = LoadStr(IDS_BUTTON_OK);
    okOptions.DialogResult = IDOK;
    Salamatrix::UI::ControlLayout okLayout;
    okLayout.HasBounds = TRUE;
    okLayout.X = 280;
    okLayout.Y = options.Height - 30;
    okLayout.Width = 65;
    okLayout.Height = 18;
    Salamatrix::UI::ControlOptions cancelOptions;
    cancelOptions.Id = "cancel";
    cancelOptions.Text = LoadStr(IDS_BUTTON_CANCEL);
    cancelOptions.DialogResult = IDCANCEL;
    Salamatrix::UI::ControlLayout cancelLayout = okLayout;
    cancelLayout.X = 355;
    if (dialog->AddControlEx(
            Salamatrix::UI::ControlKindButton, okOptions, okLayout) == NULL ||
        dialog->AddControlEx(
            Salamatrix::UI::ControlKindButton, cancelOptions, cancelLayout) == NULL)
    {
        valid = FALSE;
    }

    const int result = valid ? dialog->ShowModal() : IDCANCEL;
    if (result != IDOK)
    {
        ui->DestroyDialog(dialog);
        return FALSE;
    }

    for (size_t index = 0; index < controls.size(); ++index)
    {
        CExtensionSettingsControl& entry = controls[index];
        BOOL saved = FALSE;
        if (entry.Setting.Type == Salamatrix::Extensions::ExtensionSettingBoolean)
        {
            saved = storage->SetBoolean(
                extension.Descriptor.Id, entry.Setting.Key,
                entry.Control->GetChecked());
        }
        else
        {
            std::vector<char> value(16385, 0);
            if (!entry.Control->GetText(&value[0], static_cast<DWORD>(value.size())))
            {
                ui->DestroyDialog(dialog);
                return FALSE;
            }
            if (entry.Setting.Type == Salamatrix::Extensions::ExtensionSettingInteger)
            {
                char* end = NULL;
                errno = 0;
                const LONGLONG integerValue = _strtoi64(&value[0], &end, 10);
                while (end != NULL && (*end == ' ' || *end == '\t'))
                    ++end;
                if (errno != 0 || end == &value[0] || (end != NULL && *end != 0))
                {
                    char message[512];
                    _snprintf_s(
                        message, _countof(message), _TRUNCATE,
                        LoadStr(IDS_PLUGINEXTCONFIGINTEGER), entry.Setting.Key);
                    SalMessageBox(
                        parent, message, LoadStr(IDS_ERRORTITLE),
                        MB_OK | MB_ICONEXCLAMATION);
                    ui->DestroyDialog(dialog);
                    return FALSE;
                }
                saved = storage->SetInteger(
                    extension.Descriptor.Id, entry.Setting.Key, integerValue);
            }
            else if (entry.KeepStoredValue && value[0] == 0)
                saved = TRUE;
            else
            {
                saved = storage->SetString(
                    extension.Descriptor.Id, entry.Setting.Key, &value[0]);
            }
        }
        if (!saved)
        {
            SalMessageBox(
                parent, LoadStr(IDS_PLUGINEXTCONFIGSAVEFAILED),
                LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
            ui->DestroyDialog(dialog);
            return FALSE;
        }
    }
    ui->DestroyDialog(dialog);
    return TRUE;
}
} // namespace

CPluginsDlg::CPluginsDlg(HWND hParent) : CCommonDialog(HLanguage, IDD_PLUGINS, IDD_PLUGINS, hParent)
{
    HListView = NULL;
    Header = NULL;
    HImageList = NULL;
    GripWindow = NULL;
    RefreshPanels = FALSE;
    DrivesBarChange = FALSE;
    FocusPlugin[0] = 0;
    Url = NULL;
    ShowInBarText[0] = 0;
    ShowInChDrvText[0] = 0;
    InstalledPluginsText[0] = 0;
    PluginTestText[0] = 0;
    MinDlgW = 0;
    MinDlgH = 0;
    LastClientW = 0;
    LastClientH = 0;
    ExtensionDetailRowsCompacted = FALSE;
    ExtensionDetailCompactDelta = 0;
}

void CPluginsDlg::RefreshExtensionRows()
{
    ExtensionRows.clear();

    Salamatrix::Extensions::IExtensionsService* service = QueryExtensionService();
    if (service == NULL)
        return;
    int count = service->GetExtensionCount();
    for (int index = 0; index < count; ++index)
    {
        Salamatrix::Extensions::ExtensionInfo info;
        if (service->GetExtensionInfo(index, &info))
            ExtensionRows.push_back(info);
    }
}

void CPluginsDlg::LoadExtensionImages(HIMAGELIST imageList)
{
    ExtensionImageIndices.assign(ExtensionRows.size(), -1);
    if (imageList == NULL)
        return;

    int iconWidth = 0;
    int iconHeight = 0;
    if (!ImageList_GetIconSize(imageList, &iconWidth, &iconHeight) ||
        iconWidth <= 0 || iconWidth != iconHeight)
        return;

    const BOOL darkScheme = DarkModeIsWindowsDarkSchemeSelected();
    for (size_t index = 0; index < ExtensionRows.size(); ++index)
    {
        const Salamatrix::Extensions::ExtensionDescriptor& descriptor =
            ExtensionRows[index].Descriptor;
        const char* iconPath = descriptor.IconPath;
        const char* preferredPath = darkScheme && descriptor.IconDarkPath[0] != 0
                                        ? descriptor.IconDarkPath
                                        : descriptor.IconPath;
        if (iconPath == NULL || iconPath[0] == 0)
            continue;

        HBITMAP bitmap = NULL;
        BOOL rendered = RenderSVGIconBitmapFromFile(
            preferredPath, iconWidth, TRUE, &bitmap);
        if (!rendered && preferredPath != iconPath)
        {
            if (bitmap != NULL)
                HANDLES(DeleteObject(bitmap));
            bitmap = NULL;
            rendered = RenderSVGIconBitmapFromFile(
                iconPath, iconWidth, TRUE, &bitmap);
        }
        if (!rendered || bitmap == NULL)
            continue;
        int imageIndex = ImageList_Add(imageList, bitmap, NULL);
        HANDLES(DeleteObject(bitmap));
        if (imageIndex >= 0)
            ExtensionImageIndices[index] = imageIndex;
    }
}

void CPluginsDlg::AppendExtensionRows(BOOL setOnly)
{
    const int pluginCount = Plugins.GetCount();
    for (int index = 0; index < static_cast<int>(ExtensionRows.size()); ++index)
    {
        const int listIndex = pluginCount + index;
        const Salamatrix::Extensions::ExtensionInfo& extension = ExtensionRows[index];
        if (!setOnly)
        {
            LVITEM item;
            memset(&item, 0, sizeof(item));
            item.mask = LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE;
            item.iItem = listIndex;
            item.iImage = index < static_cast<int>(ExtensionImageIndices.size())
                              ? ExtensionImageIndices[index]
                              : -1;
            char emptyText[] = "";
            item.pszText = emptyText;
            // Negative values identify rows that are not CPluginData records.
            item.lParam = -static_cast<LPARAM>(index + 1);
            ListView_InsertItem(HListView, &item);
        }

        if (index < static_cast<int>(ExtensionImageIndices.size()))
        {
            LVITEM imageItem;
            memset(&imageItem, 0, sizeof(imageItem));
            imageItem.mask = LVIF_IMAGE;
            imageItem.iItem = listIndex;
            imageItem.iImage = ExtensionImageIndices[index];
            ListView_SetItem(HListView, &imageItem);
        }

        ListView_SetItemText(
            HListView, listIndex, 0,
            const_cast<char*>(extension.Descriptor.Name));
        ListView_SetItemText(
            HListView, listIndex, 1,
            LoadStr(extension.State == Salamatrix::Extensions::ExtensionStateActive
                         ? IDS_PLUGINS_LOADED_YES
                         : IDS_PLUGINS_LOADED_NO));
        ListView_SetItemText(
            HListView, listIndex, 2,
            const_cast<char*>(extension.Descriptor.Version));
        ListView_SetItemText(
            HListView, listIndex, 3,
            const_cast<char*>(extension.Descriptor.EntryPoint));
    }
}

void CPluginsDlg::ApplyTheme()
{
    if (HListView == NULL)
        return;

    if (WinLib_DarkMode_ShouldApplyDialogTree(HWindow))
    {
        DarkModeApplyTree(HWindow);
        DarkModeRefreshTitleBar(HWindow);
        DarkModeApplyStaticTextColors(HWindow, NULL);
        WinLib_DarkMode_PostDeferredRedraw(HWindow);
    }

    const bool useDark = ShouldUsePluginsDarkPalette();
    const COLORREF text = useDark ? DarkModeGetColors().readableText : GetSysColor(COLOR_WINDOWTEXT);
    const COLORREF background = useDark ? DarkModeGetColors().background : GetSysColor(COLOR_WINDOW);

    DarkModeUpdateListViewColors(HListView, text, background, useDark);

    if (Header != NULL && Header->HWindow != NULL)
    {
        DarkModeApplyWindow(Header->HWindow);
        InvalidateRect(Header->HWindow, NULL, TRUE);
    }
}

void CPluginsDlg::LayoutControls()
{
    if (HListView == NULL || LastClientW <= 0 || LastClientH <= 0)
        return;
    RECT client;
    GetClientRect(HWindow, &client);
    const int dx = client.right - LastClientW;
    const int dy = client.bottom - LastClientH;
    const int rightTop[] = {
        IDB_PLUGINADD, IDB_PLUGINREMOVE, IDB_PLUGINCONFIG,
        IDB_PLUGINKEYS, IDB_PLUGINTEST, IDB_PLUGINTESTALL,
        IDB_PLUGINUNLOAD, IDB_PLUGINABOUT, IDB_PLUGINFOCUS};
    const int rightBottom[] = {IDB_PLUGINUPDATES, IDHELP, IDOK};
    const int detailLabels[] = {
        IDC_STATIC_5, IDC_STATIC_6, IDC_STATIC_10, IDC_STATIC_7,
        IDC_STATIC_8, IDC_STATIC_11, IDC_STATIC_9, IDC_STATIC_PLUGINSECURITY};
    const int detailValues[] = {
        IDC_PLUGINDESCRIPTION, IDC_PLUGINCOPYRIGHT, IDC_PLUGINWWW,
        IDC_PLUGINEXTENSIONS, IDC_PLUGINFSNAME, IDC_PLUGINTHUMBNAILS,
        IDC_PLUGINFUNCTIONS, IDC_PLUGINSECURITY};

    auto adjust = [this](HWND control, int moveX, int moveY,
                         int growX, int growY) {
        if (control == NULL)
            return;
        RECT rect;
        GetWindowRect(control, &rect);
        MapWindowPoints(
            HWND_DESKTOP, HWindow, reinterpret_cast<POINT*>(&rect), 2);
        SetWindowPos(
            control, NULL, rect.left + moveX, rect.top + moveY,
            rect.right - rect.left + growX,
            rect.bottom - rect.top + growY,
            SWP_NOZORDER | SWP_NOACTIVATE);
    };

    if (dx != 0 || dy != 0)
    {
        adjust(HListView, 0, 0, dx, dy);
        if (Header != NULL)
            adjust(Header->HWindow, 0, 0, dx, 0);
        for (int index = 0; index < ARRAYSIZE(rightTop); ++index)
            adjust(GetDlgItem(HWindow, rightTop[index]), dx, 0, 0, 0);
        for (int index = 0; index < ARRAYSIZE(rightBottom); ++index)
            adjust(GetDlgItem(HWindow, rightBottom[index]), dx, dy, 0, 0);
        for (int index = 0; index < ARRAYSIZE(detailLabels); ++index)
            adjust(GetDlgItem(HWindow, detailLabels[index]), 0, dy, 0, 0);
        for (int index = 0; index < ARRAYSIZE(detailValues); ++index)
            adjust(GetDlgItem(HWindow, detailValues[index]), 0, dy, dx, 0);
        adjust(GetDlgItem(HWindow, IDC_PLUGINSHOWINBAR), 0, dy, dx, 0);
        adjust(GetDlgItem(HWindow, IDC_PLUGINSHOWINCHDRV), 0, dy, dx, 0);
    }

    HWND grip = GetDlgItem(HWindow, IDC_PLUGINS_GRIP);
    if (grip != NULL)
    {
        const int gripWidth =
            WinLibDPIGetSystemMetric(HWindow, SM_CXVSCROLL);
        const int gripHeight =
            WinLibDPIGetSystemMetric(HWindow, SM_CYHSCROLL);
        SetWindowPos(
            grip, NULL, client.right - gripWidth,
            client.bottom - gripHeight, gripWidth, gripHeight,
            SWP_NOZORDER | SWP_NOACTIVATE);
    }

    LastClientW = client.right;
    LastClientH = client.bottom;
    if (dx != 0 || dy != 0)
    {
        RedrawWindow(
            HWindow, NULL, NULL,
            RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
}

void CPluginsDlg::ShowPluginOnlyDetailRows(BOOL show)
{
    const int pluginOnly[] = {
        IDC_STATIC_8, IDC_PLUGINFSNAME, IDC_STATIC_11, IDC_PLUGINTHUMBNAILS};
    for (int i = 0; i < ARRAYSIZE(pluginOnly); i++)
    {
        HWND control = GetDlgItem(HWindow, pluginOnly[i]);
        if (control != NULL)
            ShowWindow(control, show ? SW_SHOW : SW_HIDE);
    }

    const BOOL compact = !show;
    if (compact == ExtensionDetailRowsCompacted)
        return;

    if (ExtensionDetailCompactDelta <= 0)
    {
        HWND fsLabel = GetDlgItem(HWindow, IDC_STATIC_8);
        HWND functionsLabel = GetDlgItem(HWindow, IDC_STATIC_9);
        RECT fs = {0};
        RECT functions = {0};
        if (fsLabel != NULL && functionsLabel != NULL)
        {
            GetWindowRect(fsLabel, &fs);
            GetWindowRect(functionsLabel, &functions);
            ExtensionDetailCompactDelta = functions.top - fs.top;
        }
    }
    if (ExtensionDetailCompactDelta <= 0)
    {
        ExtensionDetailRowsCompacted = compact;
        return;
    }

    const int delta = compact ? -ExtensionDetailCompactDelta : ExtensionDetailCompactDelta;
    const int moved[] = {
        IDC_STATIC_9, IDC_PLUGINFUNCTIONS,
        IDC_STATIC_PLUGINSECURITY, IDC_PLUGINSECURITY};
    for (int i = 0; i < ARRAYSIZE(moved); i++)
    {
        HWND control = GetDlgItem(HWindow, moved[i]);
        if (control == NULL)
            continue;
        RECT rect;
        GetWindowRect(control, &rect);
        MapWindowPoints(HWND_DESKTOP, HWindow, reinterpret_cast<POINT*>(&rect), 2);
        SetWindowPos(
            control, NULL, rect.left, rect.top + delta, 0, 0,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSIZE);
    }
    ExtensionDetailRowsCompacted = compact;
}

void CPluginsDlg::InitColumns()
{
    CALL_STACK_MESSAGE1("CPluginsDlg::InitColumns()");
    LV_COLUMN lvc;
    int header[4] = {IDS_PLUGINS_NAME, IDS_PLUGINS_LOADED, IDS_PLUGINS_VERSION, IDS_PLUGINS_LOCATION};

    lvc.mask = LVCF_FMT | LVCF_TEXT | LVCF_SUBITEM;
    lvc.fmt = LVCFMT_LEFT;
    int i;
    for (i = 0; i < 4; i++) // create columns
    {
        lvc.pszText = LoadStr(header[i]);
        lvc.iSubItem = i;
        ListView_InsertColumn(HListView, i, &lvc);
        //    ListView_SetColumnWidth(HListView, i, LVSCW_AUTOSIZE_USEHEADER);   // widths will be set later in SetColumnWidths()
    }
}

void CPluginsDlg::SetColumnWidths()
{
    // set optimal widths for all columns
    int i;
    for (i = 0; i <= 3; i++)
        ListView_SetColumnWidth(HListView, i, i < 3 ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE); // the last column shouldn’t stretch to fill the view; its content is wider than the header.

    // sum the widths of columns we want to show completely (everything after name, which we may shorten)
    int nameWidth = ListView_GetColumnWidth(HListView, 0);
    int otherWidths = 0 + GetSystemMetrics(SM_CXHSCROLL);
    for (i = 1; i < 4; i++)
        otherWidths += ListView_GetColumnWidth(HListView, i);

    //  SCROLLBARINFO si; // would need to be loaded dynamically, we won't bother
    //  si.cbSize = sizeof(si);
    //  GetScrollBarInfo(HListView, OBJID_VSCROLL, &si);

    RECT r;
    GetClientRect(HListView, &r);
    int lvWidth = r.right - r.left;
    if (nameWidth + otherWidths < lvWidth + 10 + 10)
    {
        // if space allows, enlarge the Loaded and Version columns by 10px (looks better)
        for (i = 1; i <= 2; i++)
            ListView_SetColumnWidth(HListView, i, ListView_GetColumnWidth(HListView, i) + 10);
        otherWidths += 10 + 10;
    }

    // the supplementary column will be the first one -- Name but only if the total width is not too large
    if (nameWidth + otherWidths < lvWidth)
        ListView_SetColumnWidth(HListView, 0, lvWidth - otherWidths);
}

void CPluginsDlg::RefreshListView(BOOL setOnly, int selIndex, const CPluginData* selectPlugin, BOOL setColumnWidths)
{
    HMODULE salamatrix = GetModuleHandleA("salamatrix.spl");
    typedef void(WINAPI* IntegrateInstalledExtensionsProc)();
    IntegrateInstalledExtensionsProc integrate = salamatrix == NULL
                                                     ? NULL
                                                     : reinterpret_cast<IntegrateInstalledExtensionsProc>(
                                                           GetProcAddress(salamatrix, "SalamatrixIntegrateInstalledExtensions"));
    if (integrate != NULL)
        integrate();

    SendMessage(HListView, WM_SETREDRAW, FALSE, 0);

    const int previousExtensionCount = static_cast<int>(ExtensionRows.size());
    RefreshExtensionRows();
    // A changed extension count changes the list-view row layout, so rebuild
    // the rows instead of attempting an in-place update with stale indexes.
    if (setOnly && previousExtensionCount != static_cast<int>(ExtensionRows.size()))
        setOnly = FALSE;

    HIMAGELIST hIcons = Plugins.CreateIconsList(FALSE); // destruction is handled by the listview
    HIMAGELIST hOldIcons = ListView_SetImageList(HListView, hIcons, LVSIL_SMALL);
    if (hOldIcons != NULL)
        ImageList_Destroy(hOldIcons);
    LoadExtensionImages(hIcons);

    int numOfLoaded = 0;
    Plugins.AddNamesToListView(HListView, setOnly, &numOfLoaded);
    AppendExtensionRows(setOnly);

    for (size_t index = 0; index < ExtensionRows.size(); ++index)
        if (ExtensionRows[index].State == Salamatrix::Extensions::ExtensionStateActive)
            ++numOfLoaded;

    if (Header != NULL)
    {
        char buf[300];
        sprintf(buf, InstalledPluginsText,
                Plugins.GetCount() + static_cast<int>(ExtensionRows.size()),
                numOfLoaded);
        SendMessage(Header->HWindow, WM_SETREDRAW, FALSE, 0);
        SetWindowText(Header->HWindow, buf);
        SendMessage(Header->HWindow, WM_SETREDRAW, TRUE, 0);
        InvalidateRect(Header->HWindow, NULL, TRUE);
    }

    if (setColumnWidths)
        SetColumnWidths(); // set column widths

    // Petr: when this line was at the end of the function (which would be more logical)
    // the focused item remained hidden under the bottom scrollbar and was not fully visible,
    // apparently Windows needs a redraw first so the scrollbar is displayed and accounted for
    SendMessage(HListView, WM_SETREDRAW, TRUE, 0);

    if (!setOnly)
    {
        int count = ListView_GetItemCount(HListView);
        if (count > 0)
        {
            if (selectPlugin != NULL)
                selIndex = Plugins.GetPluginOrderIndex(selectPlugin);
            if (selIndex >= count)
                selIndex = count - 1;
            if (selIndex < 0)
                selIndex = 0;
            DWORD state = LVIS_SELECTED | LVIS_FOCUSED;
            ListView_SetItemState(HListView, selIndex, state, state);
            ListView_EnsureVisible(HListView, selIndex, FALSE);
        }
        else
            OnSelChanged(); // force empty items
    }
    else
    {
        int count = ListView_GetItemCount(HListView);
        if (count > 0 && selIndex != -1)
        {
            DWORD state = LVIS_SELECTED | LVIS_FOCUSED;
            ListView_SetItemState(HListView, selIndex, state, state);
            ListView_EnsureVisible(HListView, selIndex, FALSE);
        }
        OnSelChanged(); // force enable state update
    }

    ApplyTheme();
}

void CPluginsDlg::EnableButtons(CPluginData* plugin)
{
    Salamatrix::Extensions::ExtensionInfo* extension =
        plugin == NULL ? GetSelectedExtension() : NULL;
    const BOOL extensionActionable =
        extension != NULL &&
        extension->State != Salamatrix::Extensions::ExtensionStateActivating &&
        extension->State != Salamatrix::Extensions::ExtensionStateDeactivating;
    Salamatrix::Extensions::IExtensionsService* extensionService =
        extension != NULL ? QueryExtensionService() : NULL;
    const BOOL extensionConfigurable =
        extension != NULL && extensionService != NULL &&
        (extensionService->GetExtensionSettingCount(
             extension->Descriptor.Id) > 0 ||
         (extensionService->GetVersion() >=
              SALAMATRIX_EXTENSIONS_VERSION_1_5 &&
          (extension->Descriptor.Flags &
           Salamatrix::Extensions::ExtensionFlagConfiguration) != 0));

    if (extension != NULL)
    {
        SetWindowText(
            GetDlgItem(HWindow, IDB_PLUGINTEST),
            LoadStr(extension->State == Salamatrix::Extensions::ExtensionStateActive
                        ? IDS_PLUGINEXTDEACTIVATE
                        : IDS_PLUGINEXTACTIVATE));
    }
    else if (PluginTestText[0] != 0)
        SetWindowText(GetDlgItem(HWindow, IDB_PLUGINTEST), PluginTestText);

    HWND focus = GetFocus();
    BOOL changeFocus = FALSE;
    if (GetDlgItem(HWindow, IDB_PLUGINREMOVE) == focus &&
        plugin == NULL && extension == NULL)
        changeFocus = TRUE;
    EnableWindow(
        GetDlgItem(HWindow, IDB_PLUGINREMOVE),
        plugin != NULL || extension != NULL);
    if (GetDlgItem(HWindow, IDB_PLUGINTEST) == focus &&
        plugin == NULL && !extensionActionable)
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_PLUGINTEST), plugin != NULL || extensionActionable);
    if (GetDlgItem(HWindow, IDB_PLUGINTESTALL) == focus && plugin == NULL)
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_PLUGINTESTALL), plugin != NULL);
    if (GetDlgItem(HWindow, IDB_PLUGINABOUT) == focus && plugin == NULL)
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_PLUGINFOCUS), plugin != NULL);
    if (GetDlgItem(HWindow, IDB_PLUGINFOCUS) == focus && plugin == NULL)
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_PLUGINABOUT), plugin != NULL);
    if (GetDlgItem(HWindow, IDB_PLUGINUNLOAD) == focus &&
        (plugin == NULL || !plugin->GetLoaded()))
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_PLUGINUNLOAD), plugin != NULL && plugin->GetLoaded());
    if (GetDlgItem(HWindow, IDB_PLUGINCONFIG) == focus &&
        ((plugin != NULL && !plugin->SupportConfiguration) ||
         (plugin == NULL && !extensionConfigurable)))
        changeFocus = TRUE;
    EnableWindow(
        GetDlgItem(HWindow, IDB_PLUGINCONFIG),
        (plugin != NULL && plugin->SupportConfiguration) ||
            extensionConfigurable);
    if (GetDlgItem(HWindow, IDB_PLUGINKEYS) == focus &&
        (plugin == NULL || plugin->MenuItems.Count == 0 && !plugin->SupportDynMenuExt))
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_PLUGINKEYS), plugin != NULL && (plugin->MenuItems.Count > 0 || plugin->SupportDynMenuExt));

    HWND updates = GetDlgItem(HWindow, IDB_PLUGINUPDATES);
    BOOL updatesVisible = GetLoadedSamandarinUpdateNotifier(NULL);
    if (updates == focus && !updatesVisible)
        changeFocus = TRUE;
    ShowWindow(updates, updatesVisible ? SW_SHOW : SW_HIDE);
    EnableWindow(updates, updatesVisible);

    if (changeFocus)
    {
        PostMessage(focus, BM_SETSTYLE, BS_PUSHBUTTON, TRUE);
        focus = GetDlgItem(HWindow, IDOK);
        PostMessage(focus, BM_SETSTYLE, BS_DEFPUSHBUTTON, TRUE);
        SetFocus(focus);
    }
}

void CPluginsDlg::EnableHeader()
{
    DWORD mask = TLBHDRMASK_SORT;
    int index = ListView_GetNextItem(HListView, -1, LVNI_FOCUSED);
    if (index >= Plugins.GetCount())
    {
        const int extensionIndex = index - Plugins.GetCount();
        if (extensionIndex > 0)
            mask |= TLBHDRMASK_TOP | TLBHDRMASK_UP;
        if (extensionIndex >= 0 &&
            extensionIndex + 1 < static_cast<int>(ExtensionRows.size()))
            mask |= TLBHDRMASK_DOWN | TLBHDRMASK_BOTTOM;
    }
    else
    {
        if (index > 0)
            mask |= TLBHDRMASK_TOP | TLBHDRMASK_UP;
        if (index >= 0 && index + 1 < Plugins.GetCount())
            mask |= TLBHDRMASK_DOWN | TLBHDRMASK_BOTTOM;
    }
    Header->EnableToolbar(mask);
}

void CPluginsDlg::OnSelChanged()
{
    CPluginData* p = GetSelectedPlugin();
    Salamatrix::Extensions::ExtensionInfo* extension =
        p == NULL ? GetSelectedExtension() : NULL;
    HWND showInBar = GetDlgItem(HWindow, IDC_PLUGINSHOWINBAR);
    HWND showInChDrv = GetDlgItem(HWindow, IDC_PLUGINSHOWINCHDRV);
    if (p != NULL)
    {
        SetWindowText(GetDlgItem(HWindow, IDC_STATIC_7),
                      LoadStr(IDS_PLUGIN_ARCHIVES_LABEL));
        SetWindowText(GetDlgItem(HWindow, IDC_STATIC_6),
                      LoadStr(IDS_PLUGIN_COPYRIGHT_LABEL));
        ShowPluginOnlyDetailRows(TRUE);
        if (p->DLLName != NULL)
            lstrcpyn(LastSelectedPluginDLLName, p->DLLName, MAX_PATH);
        else
            LastSelectedPluginDLLName[0] = 0;

        if (!IsWindowVisible(showInBar))
            ShowWindow(showInBar, SW_SHOW);
        if (!IsWindowVisible(showInChDrv))
            ShowWindow(showInChDrv, SW_SHOW);

        // description
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINDESCRIPTION), p->Description);
        // copyright
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINCOPYRIGHT), p->Copyright);
        // www
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINWWW),
                             p->PluginHomePageURL != NULL ? p->PluginHomePageURL : LoadStr(IDS_PLUGINURLNONE));
        Url->SetActionOpen(p->PluginHomePageURL != NULL ? p->PluginHomePageURL : "");
        // extension
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINEXTENSIONS),
                             p->Extensions[0] == 0 ? LoadStr(IDS_PLUGINEXTNONE) : p->Extensions);
        // FS Name
        char buf[500];
        buf[0] = 0;
        int remainingSize = sizeof(buf); // store the list of FS names in 'buf', names will be separated by ';'
        int i;
        for (i = 0; remainingSize > 1 && i < p->FSNames.Count; i++)
        {
            _snprintf_s(buf + (sizeof(buf) - remainingSize), remainingSize, _TRUNCATE,
                        (i + 1 != p->FSNames.Count) ? "%s;" : "%s", p->FSNames[i]);
            remainingSize = (int)sizeof(buf) - (int)strlen(buf);
        }
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINFSNAME),
                             buf[0] == 0 ? LoadStr(IDS_PLUGINFSNONE) : buf);
        // Functions
        // Salamatrix may already be installed in user configurations saved before
        // Preserve older configurations; identify Salamatrix by its stable registry key too.
        BOOL isSalamatrixProvider =
            HasStablePluginKey(p->RegKeyName, "SALAMATRIX") ||
            IsPluginName(p->Name, "Salamatrix Framework");
        BOOL isExtensionRuntime =
            HasStablePluginKey(p->RegKeyName, "JAVASCRIPT.RUNTIME") ||
            HasStablePluginKey(p->RegKeyName, "PHP.RUNTIME") ||
            HasStablePluginKey(p->RegKeyName, "LUA.RUNTIME") ||
            HasStablePluginKey(p->RegKeyName, "POWERSHELL.RUNTIME") ||
            HasStablePluginKey(p->RegKeyName, "PYTHON.RUNTIME") ||
            IsPluginName(p->Name, "JavaScript Runtime") ||
            IsPluginName(p->Name, "PHP Runtime") ||
            IsPluginName(p->Name, "Lua Runtime") ||
            IsPluginName(p->Name, "PowerShell Runtime") ||
            IsPluginName(p->Name, "Python Runtime");
        BOOL isExtensionHelper =
            HasStablePluginKey(p->RegKeyName, "SALAMATRIX.AI") ||
            IsPluginName(p->Name, "Salamatrix AI");
        BOOL isLocalAIModel =
            IsPluginName(p->Name, "Salamatrix AI Local LLaMA");
        BOOL supportAutomationFramework = p->SupportAutomationFramework || isSalamatrixProvider ||
                                          isExtensionRuntime || isExtensionHelper;
        buf[0] = 0;
        if (p->SupportPanelView)
            strcat(buf, LoadStr(IDS_PLUGINFUNCVIEW));
        if (p->SupportPanelEdit)
        {
            if (buf[0] != 0)
                strcat(buf, ",\n");
            strcat(buf, LoadStr(IDS_PLUGINFUNCEDIT));
        }
        if (p->SupportCustomPack)
        {
            if (buf[0] != 0)
                strcat(buf, ",\n");
            strcat(buf, LoadStr(IDS_PLUGINFUNCCUSTPACK));
        }
        if (p->SupportCustomUnpack)
        {
            if (p->SupportCustomPack)
                strcat(buf, ", "); // text of custom packer is shorter - same line
            else
            {
                if (buf[0] != 0)
                    strcat(buf, ",\n");
            }
            strcat(buf, LoadStr(IDS_PLUGINFUNCCUSTUNPACK));
        }
        if (p->SupportViewer)
        {
            if (buf[0] != 0)
                strcat(buf, ",\n");
            strcat(buf, LoadStr(IDS_PLUGINFUNCFILEVIEWER));
        }
        if (p->MenuItems.Count > 0 || p->SupportDynMenuExt)
        {
            if (p->SupportViewer)
                strcat(buf, ", "); // viewer text is shorter - same line
            else
            {
                if (buf[0] != 0)
                    strcat(buf, ",\n");
            }
            strcat(buf, LoadStr(IDS_PLUGINFUNCMENUEXTENSION));
        }

        if (p->SupportFS)
        {
            // viewer+menu text is shorter - same line
            if (p->SupportViewer || p->MenuItems.Count > 0 || p->SupportDynMenuExt)
                strcat(buf, ", ");
            else
            {
                if (buf[0] != 0)
                    strcat(buf, ",\n");
            }
            strcat(buf, LoadStr(IDS_PLUGINFUNCFILESYSTEM));
        }

        if (supportAutomationFramework)
        {
            if (p->SupportViewer || p->MenuItems.Count > 0 || p->SupportDynMenuExt || p->SupportFS)
                strcat(buf, ", ");
            else
            {
                if (buf[0] != 0)
                    strcat(buf, ",\n");
            }
            strcat(buf, LoadStr(
                isSalamatrixProvider
                    ? IDS_PLUGINFUNCEXTENSIONFRAMEWORK
                    : isLocalAIModel
                          ? IDS_PLUGINFUNCLOCALAIMODEL
                    : isExtensionRuntime
                          ? IDS_PLUGINFUNCEXTENSIONRUNTIME
                          : isExtensionHelper
                                ? IDS_PLUGINFUNCEXTENSIONHELPER
                          : IDS_PLUGINFUNCAUTORUNTIME));
        }

        // Thumbnails
        if (p->ThumbnailMasks.GetMasksString()[0] != 0)
        {
            if (p->SupportViewer || p->MenuItems.Count > 0 || p->SupportDynMenuExt || p->SupportFS || supportAutomationFramework)
                strcat(buf, ", ");
            else
            {
                if (buf[0] != 0)
                    strcat(buf, ",\n");
            }
            strcat(buf, LoadStr(IDS_PLUGINFUNCTHUMBLOADER));
            SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINTHUMBNAILS), p->ThumbnailMasks.GetMasksString());
        }
        else
            SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINTHUMBNAILS), LoadStr(IDS_PLUGINTHUMBNONE));

        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINFUNCTIONS), buf);
        char securityText[2048];
        PluginSecurityFormatForPlugin(NULL, p->DLLName, securityText, _countof(securityText));
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINSECURITY), securityText);

        char buff[MAX_PATH + 200];
        char pluginName[300];
        lstrcpyn(pluginName, p->Name, 299);
        DuplicateAmpersands(pluginName, 299); // plugin name may contain the '&' character
        sprintf(buff, ShowInBarText, pluginName);
        SetWindowText(showInBar, buff);

        char fsItemText[200];
        const char* itemText;
        if (p->ChDrvMenuFSItemName != NULL)
        {
            char* s = p->ChDrvMenuFSItemName;
            while (*s != 0 && *s != '\t')
                s++;
            if (*s == 0)
                itemText = p->ChDrvMenuFSItemName;
            else // there is at least one tab character
            {
                lstrcpyn(fsItemText, s + 1, 200);
                itemText = fsItemText;
                s = fsItemText;
                while (*s != 0 && *s != '\t')
                    s++;
                if (*s == '\t')
                    *s = 0;
            }
        }
        else
            itemText = "FS";

        sprintf(buff, ShowInChDrvText, itemText);
        SetWindowText(showInChDrv, buff);

        int orderIndex = ListView_GetNextItem(HListView, -1, LVIS_FOCUSED);
        if (orderIndex != -1)
        {
            BOOL hasMenu = p->MenuItems.Count > 0 || p->SupportDynMenuExt;
            BOOL showInBar2 = Plugins.GetShowInBar(Plugins.GetIndexByOrder(orderIndex));
            if (!hasMenu)
                showInBar2 = FALSE;
            CheckDlgButton(HWindow, IDC_PLUGINSHOWINBAR, showInBar2 ? BST_CHECKED : BST_UNCHECKED);
            EnableWindow(GetDlgItem(HWindow, IDC_PLUGINSHOWINBAR), hasMenu);

            BOOL hasItem = p->ChDrvMenuFSItemName != NULL;
            BOOL showInChDrv2 = Plugins.GetShowInChDrv(Plugins.GetIndexByOrder(orderIndex));
            if (!hasItem)
                showInChDrv2 = FALSE;
            CheckDlgButton(HWindow, IDC_PLUGINSHOWINCHDRV, showInChDrv2 ? BST_CHECKED : BST_UNCHECKED);
            EnableWindow(GetDlgItem(HWindow, IDC_PLUGINSHOWINCHDRV), hasItem);
        }

        EnableButtons(p);
    }
    else if (extension != NULL)
    {
        SetWindowText(GetDlgItem(HWindow, IDC_STATIC_7),
                      LoadStr(IDS_PLUGIN_RUNTIME_LABEL));
        SetWindowText(GetDlgItem(HWindow, IDC_STATIC_6),
                      LoadStr(IDS_PLUGIN_PACKAGE_ID_LABEL));
        ShowPluginOnlyDetailRows(FALSE);
        // Manifest extensions are service-backed rows rather than fake .SPL
        // records. Their package manager owns activation, configuration,
        // ordering and removal.
        SetPluginManagerText(
            GetDlgItem(HWindow, IDC_PLUGINDESCRIPTION),
            (extension->Descriptor.Flags &
             Salamatrix::Extensions::ExtensionFlagPackage) != 0
                ? "Salamatrix extension package"
                : "Manifest extension");
        SetPluginManagerText(
            GetDlgItem(HWindow, IDC_PLUGINCOPYRIGHT),
            extension->Descriptor.Id);
        const char* homePage = extension->Descriptor.HomePageUrl;
        if (homePage != NULL && homePage[0] != 0)
        {
            SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINWWW), homePage);
            Url->SetActionOpen(homePage);
        }
        else
        {
            SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINWWW),
                                 LoadStr(IDS_PLUGINURLNONE));
            Url->SetActionOpen("");
        }
        const BOOL dependencyUnavailable =
            (extension->Descriptor.Flags &
             Salamatrix::Extensions::ExtensionFlagDependencyUnavailable) != 0;
        const BOOL disabled =
            (extension->Descriptor.Flags &
             Salamatrix::Extensions::ExtensionFlagDisabled) != 0;
        const BOOL runtimeUnavailable =
            (extension->Descriptor.Flags &
             Salamatrix::Extensions::ExtensionFlagRuntimeUnavailable) != 0;
        const BOOL runtimeExecutableUnavailable =
            (extension->Descriptor.Flags &
             Salamatrix::Extensions::ExtensionFlagRuntimeExecutableUnavailable) != 0;
        char runtimeText[256];
        _snprintf_s(
            runtimeText,
            _countof(runtimeText),
            _TRUNCATE,
            "%s%s",
            extension->Descriptor.RuntimeId,
            disabled
                ? " (disabled)"
                : runtimeUnavailable
                ? " (runtime unavailable)"
                : runtimeExecutableUnavailable
                ? " (runtime executable unavailable)"
                : dependencyUnavailable
                      ? " (dependency unavailable)"
                : "");
        SetPluginManagerText(
            GetDlgItem(HWindow, IDC_PLUGINEXTENSIONS), runtimeText);
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINFSNAME), "");
        SetPluginManagerText(
            GetDlgItem(HWindow, IDC_PLUGINTHUMBNAILS),
            LoadStr(IDS_PLUGINTHUMBNONE));
        char extensionFunctions[500];
        extensionFunctions[0] = 0;
        const DWORD contributionFlags =
            extension->Descriptor.Flags &
            (Salamatrix::Extensions::ExtensionFlagMenuExtension |
             Salamatrix::Extensions::ExtensionFlagViewer |
             Salamatrix::Extensions::ExtensionFlagFileSystem);
        const auto appendFunction = [&extensionFunctions](const char* text)
        {
            if (extensionFunctions[0] != 0)
                strcat_s(extensionFunctions, ", ");
            strcat_s(extensionFunctions, text);
        };
        if ((contributionFlags &
             Salamatrix::Extensions::ExtensionFlagViewer) != 0)
            appendFunction(LoadStr(IDS_PLUGINFUNCFILEVIEWER));
        if ((contributionFlags &
             Salamatrix::Extensions::ExtensionFlagMenuExtension) != 0)
            appendFunction(LoadStr(IDS_PLUGINFUNCMENUEXTENSION));
        if ((contributionFlags &
             Salamatrix::Extensions::ExtensionFlagFileSystem) != 0)
            appendFunction(LoadStr(IDS_PLUGINFUNCFILESYSTEM));
        if (extensionFunctions[0] == 0)
            appendFunction(LoadStr(IDS_PLUGINFUNCEXTENSION));
        SetPluginManagerText(
            GetDlgItem(HWindow, IDC_PLUGINFUNCTIONS),
            extensionFunctions);
        char extensionSecurity[2048];
        PluginSecurityFormatForExtension(
            extension->Descriptor.Id,
            extension->Descriptor.NetworkAccess,
            extension->Descriptor.ExternalProcesses,
            extension->Descriptor.ScriptExecution,
            extension->Descriptor.ActiveWebContent,
            extension->Descriptor.Elevation,
            extensionSecurity, _countof(extensionSecurity));
        SetPluginManagerText(GetDlgItem(HWindow, IDC_PLUGINSECURITY), extensionSecurity);

        char extensionName[300];
        char extensionBarText[500];
        lstrcpyn(extensionName, extension->Descriptor.Name,
                 _countof(extensionName));
        DuplicateAmpersands(extensionName, _countof(extensionName));
        const char* extensionBarFormat =
            LoadStr(IDS_PLUGIN_SHOWINEXTENSIONBAR);
        const char* extensionNamePlaceholder =
            strstr(extensionBarFormat, "%s");
        if (extensionNamePlaceholder != NULL)
        {
            _snprintf_s(
                extensionBarText, _countof(extensionBarText), _TRUNCATE,
                "%.*s%s%s",
                static_cast<int>(extensionNamePlaceholder -
                                 extensionBarFormat),
                extensionBarFormat, extensionName,
                extensionNamePlaceholder + 2);
        }
        else
            lstrcpyn(extensionBarText, extensionBarFormat,
                     _countof(extensionBarText));
        SetWindowText(showInBar, extensionBarText);
        ShowWindow(showInBar, SW_SHOW);
        ShowWindow(showInChDrv, SW_HIDE);
        const BOOL hasExtensionBarButton =
            Plugins.HasExtensionBarButton(extension->Descriptor.Id);
        CheckDlgButton(
            HWindow, IDC_PLUGINSHOWINBAR,
            hasExtensionBarButton &&
                    Plugins.GetExtensionBarVisible(extension->Descriptor.Id)
                ? BST_CHECKED
                : BST_UNCHECKED);
        EnableWindow(showInBar, hasExtensionBarButton);
        EnableWindow(showInChDrv, FALSE);
        EnableButtons(NULL);
    }
    else
    {
        SetWindowText(GetDlgItem(HWindow, IDC_STATIC_7),
                      LoadStr(IDS_PLUGIN_ARCHIVES_LABEL));
        SetWindowText(GetDlgItem(HWindow, IDC_STATIC_6),
                      LoadStr(IDS_PLUGIN_COPYRIGHT_LABEL));
        ShowPluginOnlyDetailRows(TRUE);
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINDESCRIPTION), "");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINCOPYRIGHT), "");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINWWW), "");
        Url->SetActionOpen("");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINEXTENSIONS), "");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINFSNAME), "");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINTHUMBNAILS), "");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINFUNCTIONS), "");
        SetWindowText(GetDlgItem(HWindow, IDC_PLUGINSECURITY), "");
        /*if (IsWindowVisible(showInBar))*/ ShowWindow(showInBar, SW_HIDE);     // condition commented out because it misbehaves during WM_INITDIALOG (the dialog is not visible as a whole -> the check fails)
        /*if (IsWindowVisible(showInChDrv))*/ ShowWindow(showInChDrv, SW_HIDE); // condition commented out because it misbehaves during WM_INITDIALOG (the dialog is not visible as a whole -> the check fails)
        EnableButtons(NULL);
    }
    EnableHeader();
}

CPluginData*
CPluginsDlg::GetSelectedPlugin(int* index, int* lvIndex)
{
    int i = ListView_GetNextItem(HListView, -1, LVIS_FOCUSED);
    if (i == -1)
        return NULL;

    if (i >= Plugins.GetCount())
        return NULL;

    int orderIndex = Plugins.GetIndexByOrder(i);
    CPluginData* plugin = Plugins.Get(orderIndex);
    if (plugin != NULL && index != NULL)
    {
        *index = orderIndex;
        if (lvIndex != NULL)
            *lvIndex = i;
    }
    return plugin;
}

Salamatrix::Extensions::ExtensionInfo*
CPluginsDlg::GetSelectedExtension()
{
    int listIndex = ListView_GetNextItem(HListView, -1, LVIS_FOCUSED);
    int extensionIndex = listIndex - Plugins.GetCount();
    if (listIndex < 0 || extensionIndex < 0 ||
        extensionIndex >= static_cast<int>(ExtensionRows.size()))
        return NULL;
    return &ExtensionRows[extensionIndex];
}

void CPluginsDlg::OnContextMenu(int x, int y)
{
    HWND hListView = HListView;
    DWORD selCount = ListView_GetSelectedCount(hListView);
    if (selCount < 1)
        return;

    // fetch button texts and fill the context menu
    int ids[] = {-2, IDB_PLUGINCONFIG, // -2 -> next item will be default
                 IDB_PLUGINKEYS,
                 IDB_PLUGINABOUT,
                 IDB_PLUGINTEST,
                 IDB_PLUGINUNLOAD,
                 IDB_PLUGINFOCUS,
                 IDB_PLUGINREMOVE,
                 //               -1,                      // -1 -> separator
                 0}; // 0 -> terminator
    CMenuPopup popup;
    FillContextMenuFromButtons(&popup, HWindow, ids);

    DWORD cmd = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON,
                            x, y, HWindow, NULL);
    if (cmd != 0)
        PostMessage(HWindow, WM_COMMAND, cmd, 0);
}

void CPluginsDlg::OnMove(BOOL up, BOOL toEnd)
{
    int index = ListView_GetNextItem(HListView, -1, LVIS_FOCUSED);
    if (index < 0)
        return;
    if (index < Plugins.GetCount())
    {
        int newIndex = toEnd ? (up ? 0 : Plugins.GetCount() - 1)
                             : (up ? index - 1 : index + 1);
        if (Plugins.ChangePluginsOrder(index, newIndex))
        {
            if (Configuration.KeepPluginsSorted)
                OnSort();
            Plugins.UpdatePluginsOrder(FALSE);
            RefreshListView(TRUE, newIndex);
        }
        return;
    }

    Salamatrix::Extensions::ExtensionInfo* extension = GetSelectedExtension();
    Salamatrix::Extensions::IExtensionsService* service =
        QueryExtensionService();
    if (extension == NULL || service == NULL)
        return;
    const int extensionIndex = index - Plugins.GetCount();
    const int direction = up ? -1 : 1;
    const int newExtensionIndex =
        toEnd ? (up ? 0 : static_cast<int>(ExtensionRows.size()) - 1)
              : extensionIndex + direction;
    if (newExtensionIndex < 0 ||
        newExtensionIndex >= static_cast<int>(ExtensionRows.size()))
        return;
    char extensionId[128];
    lstrcpynA(
        extensionId, extension->Descriptor.Id, _countof(extensionId));
    int movedExtensionIndex = extensionIndex;
    while (movedExtensionIndex != newExtensionIndex &&
           service->MoveManagedExtension(extensionId, direction))
        movedExtensionIndex += direction;
    if (movedExtensionIndex != extensionIndex)
        RefreshListView(FALSE, Plugins.GetCount() + movedExtensionIndex);
}

void CPluginsDlg::ApplyAlphabeticalOrder()
{
    CPluginData* selectedPlugin = GetSelectedPlugin();
    char extensionId[128];
    extensionId[0] = 0;
    if (selectedPlugin == NULL)
    {
        Salamatrix::Extensions::ExtensionInfo* extension = GetSelectedExtension();
        if (extension != NULL)
            lstrcpynA(extensionId, extension->Descriptor.Id, _countof(extensionId));
    }

    Plugins.UpdatePluginsOrder(TRUE);
    Salamatrix::Extensions::IExtensionsService* service = QueryExtensionService();
    if (service != NULL &&
        service->GetVersion() >= SALAMATRIX_EXTENSIONS_VERSION_1_6)
        service->SortManagedExtensions();

    int extensionIndex = -1;
    if (extensionId[0] != 0 && service != NULL)
    {
        const int count = service->GetExtensionCount();
        for (int index = 0; index < count; ++index)
        {
            Salamatrix::Extensions::ExtensionInfo info;
            if (service->GetExtensionInfo(index, &info) &&
                _stricmp(info.Descriptor.Id, extensionId) == 0)
            {
                extensionIndex = Plugins.GetCount() + index;
                break;
            }
        }
    }
    RefreshListView(
        FALSE, selectedPlugin != NULL ? -1 : extensionIndex, selectedPlugin);
}

void CPluginsDlg::OnSort()
{
    Configuration.KeepPluginsSorted = !Configuration.KeepPluginsSorted;
    Header->CheckToolbar(Configuration.KeepPluginsSorted ? TLBHDRMASK_SORT : 0);
    if (Configuration.KeepPluginsSorted)
        ApplyAlphabeticalOrder();
}

/*
void
CPluginsDlg::OnDrag()
{
  LVHITTESTINFO ht;
  DWORD pos = GetMessagePos();
  ht.pt.x = GET_X_LPARAM(pos);
  ht.pt.y = GET_Y_LPARAM(pos);
  ScreenToClient(HListView, &ht.pt);
  ListView_HitTest(HListView, &ht);
  int index = ListView_GetNextItem(HListView, -1, LVNI_SELECTED);
  if (ht.iItem != -1 && ht.iItem != index)
  {

  }
}
*/

INT_PTR
CPluginsDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    SLOW_CALL_STACK_MESSAGE4("CPluginsDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // copy the Show In Bar checkbox text into our buffer
        GetDlgItemText(HWindow, IDC_PLUGINSHOWINBAR, ShowInBarText, 200);

        // The same button is reused as Activate/Deactivate for manifest
        // extensions; keep the localized native-plugin label for restoration.
        GetDlgItemText(HWindow, IDB_PLUGINTEST, PluginTestText, sizeof(PluginTestText));

        // copy the Show In Change Drive Menu checkbox text into our buffer
        GetDlgItemText(HWindow, IDC_PLUGINSHOWINCHDRV, ShowInChDrvText, 200);

        // copy the "Installed Plugins and Extensions:" text into our buffer
        GetDlgItemText(HWindow, IDC_PLUGINHEADER, InstalledPluginsText, 200);

        SetWindowText(GetDlgItem(HWindow, IDB_PLUGINUPDATES), LoadStr(IDS_PLUGINUPDATES));

        // Add will have a drop-down
        // new CButton(HWindow, IDB_PLUGINADD, BTF_DROPDOWN);

        // www will be a hyperlink
        Url = new CHyperLink(HWindow, IDC_PLUGINWWW);
        if (Url == NULL)
            TRACE_E(LOW_MEMORY);

        // listview setup
        HListView = GetDlgItem(HWindow, IDL_PLUGINS);
        ListView_SetExtendedListViewStyleEx(HListView, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT);

        // header line
        Header = new CToolbarHeader(HWindow, IDC_PLUGINHEADER, HListView,
                                    TLBHDRMASK_SORT | TLBHDRMASK_TOP |
                                        TLBHDRMASK_UP | TLBHDRMASK_DOWN |
                                        TLBHDRMASK_BOTTOM);
        if (Header == NULL)
            TRACE_E(LOW_MEMORY);

        Header->CheckToolbar(Configuration.KeepPluginsSorted ? TLBHDRMASK_SORT : 0);

#ifdef new
#undef new
#define RESTORE_PLUGIN_MANAGER_GRIP_DEBUG_NEW_MACRO
#endif
        GripWindow = new (std::nothrow) CTPHGripWindow(
            HWindow, IDC_PLUGINS_GRIP);
#ifdef RESTORE_PLUGIN_MANAGER_GRIP_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_PLUGIN_MANAGER_GRIP_DEBUG_NEW_MACRO
#endif
        if (GripWindow == NULL)
            TRACE_E(LOW_MEMORY);
        else
            DarkModeApplyWindow(GripWindow->HWindow);

        // insert columns
        InitColumns();

        // for convenience select the last chosen item (if it exists)
        CPluginData* lastSelectPluginData = NULL;
        int lastSelectedPluginIndex = 0;
        if (Plugins.FindDLL(LastSelectedPluginDLLName, lastSelectedPluginIndex))
            lastSelectPluginData = Plugins.Get(lastSelectedPluginIndex);

        // insert items
        RefreshListView(FALSE, 0, lastSelectPluginData, TRUE);

        RECT windowRect;
        RECT clientRect;
        GetWindowRect(HWindow, &windowRect);
        GetClientRect(HWindow, &clientRect);
        MinDlgW = windowRect.right - windowRect.left;
        MinDlgH = windowRect.bottom - windowRect.top;
        LastClientW = clientRect.right;
        LastClientH = clientRect.bottom;

        int restoredWidth = max(
            MinDlgW, static_cast<int>(Configuration.PluginsManagerWidth));
        int restoredHeight = max(
            MinDlgH, static_cast<int>(Configuration.PluginsManagerHeight));
        RECT clipRect;
        MultiMonGetClipRectByWindow(HWindow, &clipRect, NULL);
        restoredWidth = max(
            MinDlgW,
            min(restoredWidth, clipRect.right - clipRect.left));
        restoredHeight = max(
            MinDlgH,
            min(restoredHeight, clipRect.bottom - clipRect.top));
        if (restoredWidth != MinDlgW || restoredHeight != MinDlgH)
        {
            SetWindowPos(
                HWindow, NULL, 0, 0, restoredWidth, restoredHeight,
                SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        LayoutControls();

        ApplyTheme();

        break;
    }

    case WM_DESTROY:
    {
        WINDOWPLACEMENT placement;
        ZeroMemory(&placement, sizeof(placement));
        placement.length = sizeof(placement);
        if (GetWindowPlacement(HWindow, &placement))
        {
            const int width =
                placement.rcNormalPosition.right -
                placement.rcNormalPosition.left;
            const int height =
                placement.rcNormalPosition.bottom -
                placement.rcNormalPosition.top;
            if (width >= MinDlgW && height >= MinDlgH)
            {
                Configuration.PluginsManagerWidth = width;
                Configuration.PluginsManagerHeight = height;
            }
        }
        MainWindow->OnPluginsStateChanged(); // maybe this should have a Dirty flag
        break;
    }

    case WM_SIZE:
        LayoutControls();
        return 0;

    case WM_GETMINMAXINFO:
        if (MinDlgW > 0 && MinDlgH > 0)
        {
            LPMINMAXINFO minMax = reinterpret_cast<LPMINMAXINFO>(lParam);
            minMax->ptMinTrackSize.x = MinDlgW;
            minMax->ptMinTrackSize.y = MinDlgH;
        }
        return 0;

    case WM_NOTIFY:
    {
        if (wParam == IDL_PLUGINS)
        {
            LPNMHDR nmh = (LPNMHDR)lParam;
            switch (nmh->code)
            {
            case NM_DBLCLK:
            {
                PostMessage(HWindow, WM_COMMAND, IDB_PLUGINCONFIG, 0);
                break;
            }

            case NM_RCLICK:
            {
                DWORD pos = GetMessagePos();
                OnContextMenu(GET_X_LPARAM(pos), GET_Y_LPARAM(pos));
                return 0;
            }

            case LVN_KEYDOWN:
            {
                LPNMLVKEYDOWN nmhk = (LPNMLVKEYDOWN)nmh;
                BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                if (shiftPressed && nmhk->wVKey == VK_F10 || nmhk->wVKey == VK_APPS)
                {
                    POINT p;
                    GetListViewContextMenuPos(HListView, &p);
                    OnContextMenu(p.x, p.y);
                }
                if (nmhk->wVKey == VK_INSERT)
                    PostMessage(HWindow, WM_COMMAND, IDB_PLUGINADD, 0);
                if (nmhk->wVKey == VK_DELETE)
                    PostMessage(HWindow, WM_COMMAND, IDB_PLUGINREMOVE, 0);
                if ((GetKeyState(VK_MENU) & 0x8000) &&
                    (nmhk->wVKey == VK_UP || nmhk->wVKey == VK_DOWN))
                {
                    OnMove(nmhk->wVKey == VK_UP);
                }
                return 0;
            }

            case LVN_ITEMCHANGED:
            {
                LPNMLISTVIEW nmhi = (LPNMLISTVIEW)nmh;
                if (!(nmhi->uOldState & LVIS_SELECTED) && nmhi->uNewState & LVIS_SELECTED)
                {
                    OnSelChanged();
                }
                return 0;
            }

                //case LVN_BEGINDRAG:
                //{
                //  OnDrag();
                //  return 0;
                //}
            }
        }
        break;
    }

    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case IDC_PLUGINHEADER:
        {
            if (GetFocus() != HListView)
                SetFocus(HListView);
            switch (HIWORD(wParam))
            {
            case TLBHDR_TOP:
                OnMove(TRUE, TRUE);
                break;
            case TLBHDR_UP:
                OnMove(TRUE);
                break;
            case TLBHDR_DOWN:
                OnMove(FALSE);
                break;
            case TLBHDR_BOTTOM:
                OnMove(FALSE, TRUE);
                break;
            case TLBHDR_SORT:
                if (!Configuration.KeepPluginsSorted)
                    OnSort();
                else
                    ApplyAlphabeticalOrder();
                break;
            }
            break;
        }

        case IDC_PLUGINSHOWINBAR:
        {
            CPluginData* selectedPlugin = GetSelectedPlugin();
            if (selectedPlugin != NULL)
            {
                int index = Plugins.GetIndexByOrder(
                    ListView_GetNextItem(HListView, -1, LVIS_FOCUSED));
                if (index != -1)
                {
                    BOOL showInBar =
                        IsDlgButtonChecked(HWindow, IDC_PLUGINSHOWINBAR) ==
                        BST_CHECKED;
                    Plugins.SetShowInBar(index, showInBar);
                }
            }
            else
            {
                Salamatrix::Extensions::ExtensionInfo* extension =
                    GetSelectedExtension();
                if (extension != NULL)
                {
                    Plugins.SetExtensionBarVisible(
                        extension->Descriptor.Id,
                        IsDlgButtonChecked(HWindow, IDC_PLUGINSHOWINBAR) ==
                            BST_CHECKED);
                }
            }
            break;
        }

        case IDC_PLUGINSHOWINCHDRV:
        {
            if (GetSelectedPlugin() == NULL)
                break;
            int index = Plugins.GetIndexByOrder(ListView_GetNextItem(HListView, -1, LVIS_FOCUSED));
            if (index != -1)
            {
                DrivesBarChange = TRUE;
                BOOL showInChDrv = IsDlgButtonChecked(HWindow, IDC_PLUGINSHOWINCHDRV) == BST_CHECKED;
                Plugins.SetShowInChDrv(index, showInChDrv);
            }
            break;
        }

        case IDB_PLUGINABOUT:
        {
            RefreshPanels = TRUE;
            CPluginData* p = GetSelectedPlugin();
            if (p != NULL)
            {
                p->About(HWindow);
                RefreshListView(); // a DLL was loaded, we have fresher data ...
            }
            return 0;
        }

        case IDB_PLUGINCONFIG:
        {
            RefreshPanels = TRUE;
            CPluginData* p = GetSelectedPlugin();
            if (p != NULL && p->SupportConfiguration)
            {
                p->Configuration(HWindow);
                RefreshListView(); // a DLL was loaded, we have fresher data ...
            }
            else
            {
                Salamatrix::Extensions::ExtensionInfo* extension =
                    GetSelectedExtension();
                Salamatrix::Extensions::IExtensionsService* extensions =
                    QueryExtensionService();
                Salamatrix::Storage::IStorageService* storage =
                    QueryExtensionStorageService();
                Salamatrix::UI::IUIService* ui = QueryExtensionUIService();
                const BOOL customConfiguration =
                    extension != NULL && extensions != NULL &&
                    extensions->GetVersion() >=
                        SALAMATRIX_EXTENSIONS_VERSION_1_5 &&
                    (extension->Descriptor.Flags &
                     Salamatrix::Extensions::ExtensionFlagConfiguration) != 0;
                if (customConfiguration)
                {
                    extensions->ConfigureExtension(extension->Descriptor.Id);
                }
                else if (extension != NULL && extensions != NULL &&
                         extensions->GetExtensionSettingCount(
                             extension->Descriptor.Id) > 0)
                {
                    ConfigureManifestExtensionSettings(
                        HWindow, *extension, extensions, storage, ui);
                }
            }
            return 0;
        }

        case IDB_PLUGINKEYS:
        {
        AGAIN:
            CPluginData* p = GetSelectedPlugin();
            if (p != NULL && (p->MenuItems.Count > 0 || p->SupportDynMenuExt))
            {
                // if the plugin is already loaded, rebuild its menu - if not,
                // the menu will be rebuilt when the plugin loads
                if (p->GetLoaded() && p->SupportDynMenuExt)
                {
                    p->BuildMenu(HWindow, TRUE);
                    p->ReleasePluginDynMenuIcons(); // nobody needs this object (the menu is reloaded when displayed again)
                }
                // load the plugin if needed to get the latest version of the menu
                if (p->InitDLL(HWindow) &&
                    (p->MenuItems.Count > 0 ||
                     p->SupportDynMenuExt && p->GetPluginInterfaceForMenuExt()->NotEmpty()))
                {
                    if (p->MenuItems.Count > 0) // do not open the dialog for an empty dynamic menu (an empty static one fails earlier without a message)
                    {
                        CPluginKeys keys(HWindow, p);
                        if (keys.IsGood())
                        {
                            keys.Execute();
                            if (keys.Reset)
                            {
                                UpdateWindow(HWindow); // let Plugins Manager update so the Shortcut Keys window doesn't remain visible
                                p->Unload(HWindow, FALSE);
                                goto AGAIN;
                            }
                        }
                    }
                    else
                        TRACE_I("Plugin has dynamic menu which is empty (unexpected situation). We will not open Keyboard Shortcuts dialog.");
                }
                RefreshListView(); // a DLL was loaded, we have fresher data ...
            }
            return 0;
        }

        case IDB_PLUGINADD:
        {
            RefreshPanels = TRUE;
            char fileName[2000];
            fileName[0] = 0;
            OPENFILENAME ofn;
            memset(&ofn, 0, sizeof(OPENFILENAME));
            ofn.lStructSize = sizeof(OPENFILENAME);
            ofn.hwndOwner = HWindow;
            char* s = LoadStr(IDS_PLUGINFILTER);
            ofn.lpstrFilter = s;
            while (*s != 0) // creating a double-null terminated list
            {
                if (*s == '|')
                    *s = 0;
                s++;
            }
            ofn.lpstrFile = fileName;
            ofn.nMaxFile = 2000;
            ofn.lpstrDefExt = "SPL";

            char buf[MAX_PATH];
            GetModuleFileName(HInstance, buf, MAX_PATH);
            s = strrchr(buf, '\\');
            if (s != NULL)
            {
                strcpy(s + 1, "plugins");
                ofn.lpstrInitialDir = buf;
            }

            ofn.nFilterIndex = 1;
            ofn.lpstrTitle = LoadStr(IDS_PLUGINADDTITLE);
            ofn.Flags = OFN_ALLOWMULTISELECT | OFN_EXPLORER | OFN_FILEMUSTEXIST |
                        OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_NOCHANGEDIR;

            if (SafeGetOpenFileName(&ofn))
            {
                // loop over all selected names
                char oneName[2000];
                char* fName = NULL;
                int off = 0;
                strcpy(oneName, fileName);
                off = (int)strlen(oneName);
                if (off + 1 < 2000 && *(fileName + off + 1) != 0) // not a single name
                {
                    fName = oneName + off;
                    if (off > 0 && *(fileName + off - 1) != '\\') // missing backslash
                    {
                        *fName++ = '\\';
                        *fName = 0;
                    }
                }

                BOOL pluginAdded = FALSE;
                BOOL extensionAdded = FALSE;
                CPluginData* addedPlugin = NULL;
                while (1)
                {
                    if (fName != NULL && off + 1 < 2000)
                    {
                        strcpy(fName, fileName + off + 1);
                        off += (int)(strlen(fileName + off + 1) + 1);
                    }

                    // oneName contains the selected plug-in or extension
                    // manifest.
                    const char* leaf = strrchr(oneName, '\\');
                    leaf = leaf != NULL ? leaf + 1 : oneName;
                    if (StrICmp(leaf, "extension.json") == 0)
                    {
                        WCHAR manifestPath[SAL_MAX_PATH];
                        Salamatrix::Extensions::IExtensionsService* service =
                            QueryExtensionService();
                        const BOOL converted = MultiByteToWideChar(
                            CP_ACP, 0, oneName, -1, manifestPath,
                            _countof(manifestPath)) != 0;
                        if (converted && service != NULL &&
                            service->InstallExtensionManifest(manifestPath))
                        {
                            extensionAdded = TRUE;
                        }
                        else
                        {
                            SalMessageBox(
                                HWindow, LoadStr(IDS_EXTENSIONADDFAILED),
                                LoadStr(IDS_ERRORTITLE),
                                MB_OK | MB_ICONEXCLAMATION);
                        }
                        if (off + 1 >= 2000 ||
                            *(fileName + off + 1) == 0)
                            break;
                        continue;
                    }

                    char pluginName[MAX_PATH];
                    if (StrNICmp(oneName, buf, (int)strlen(buf)) == 0 && oneName[(int)strlen(buf)] == '\\')
                    {
                        memmove(pluginName, oneName + strlen(buf) + 1, strlen(oneName) - strlen(buf) + 1 - 1);
                    }
                    else
                        strcpy(pluginName, oneName);
                    BOOL add = TRUE;
                    int index;
                    if (Plugins.FindDLL(pluginName, index))
                    {
                        char buf2[MAX_PATH + 300];
                        sprintf(buf2, LoadStr(IDS_PLUGINEXISTS), Plugins.Get(index)->Name,
                                Plugins.Get(index)->DLLName);
                        //                add = SalMessageBox(HWindow, buf2, LoadStr(IDS_QUESTION),
                        //                                    MB_YESNOCANCEL | MB_ICONQUESTION | MB_DEFBUTTON2) == IDYES;
                        SalMessageBox(HWindow, buf2, LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                        add = FALSE;
                    }
                    if (add && Plugins.AddPlugin(HWindow, pluginName))
                    {
                        pluginAdded = TRUE;
                        int pluginIndex;
                        if (Plugins.FindDLL(pluginName, pluginIndex))
                            addedPlugin = Plugins.Get(pluginIndex);
                    }

                    // finish when two zero characters are found
                    if (off + 1 >= 2000 || *(fileName + off + 1) == 0)
                        break;
                }

                if (pluginAdded || extensionAdded)
                {
                    if (pluginAdded && Configuration.KeepPluginsSorted)
                        Plugins.UpdatePluginsOrder(TRUE);
                    // insert items and select the one that was added
                    RefreshListView(
                        FALSE,
                        extensionAdded ? ListView_GetItemCount(HListView) : -1,
                        addedPlugin);
                }
            }
            return 0;
        }

        case IDB_PLUGINREMOVE:
        {
            RefreshPanels = TRUE;
            char name[MAX_PATH];
            int index, lvIndex;
            CPluginData* p = GetSelectedPlugin(&index, &lvIndex);
            if (p != NULL)
            {
                strcpy(name, p->Name);
                char buf[MAX_PATH + 100];
                sprintf(buf, LoadStr(IDS_PLUGINREMOVEOK), name);
                if (SalMessageBox(HWindow, buf, LoadStr(IDS_QUESTION),
                                  MB_YESNO | MB_ICONQUESTION) == IDYES)
                {
                    BOOL oldUnloadingPluginsForMainWindowClose = UnloadingPluginsForMainWindowClose;
                    UnloadingPluginsForMainWindowClose = TRUE;
                    Plugins.Remove(HWindow, index, TRUE);
                    UnloadingPluginsForMainWindowClose = oldUnloadingPluginsForMainWindowClose;
                    RefreshListView(FALSE, lvIndex); // a DLL was removed, we have fresher data ...
                }
            }
            else
            {
                lvIndex = ListView_GetNextItem(
                    HListView, -1, LVIS_FOCUSED);
                Salamatrix::Extensions::ExtensionInfo* extension =
                    GetSelectedExtension();
                Salamatrix::Extensions::IExtensionsService* service =
                    QueryExtensionService();
                if (extension != NULL && service != NULL)
                {
                    char extensionId[128];
                    lstrcpynA(
                        extensionId, extension->Descriptor.Id,
                        _countof(extensionId));
                    char message[900];
                    const char* format = LoadStr(IDS_EXTENSIONREMOVEOK);
                    const char* placeholder = strstr(format, "%s");
                    if (placeholder != NULL)
                    {
                        _snprintf_s(
                            message, _countof(message), _TRUNCATE,
                            "%.*s%s%s",
                            static_cast<int>(placeholder - format), format,
                            extension->Descriptor.Name, placeholder + 2);
                    }
                    else
                        lstrcpynA(message, format, _countof(message));
                    if (SalMessageBox(
                            HWindow, message, LoadStr(IDS_QUESTION),
                            MB_YESNO | MB_ICONQUESTION) == IDYES &&
                        service->RemoveManagedExtension(extensionId))
                    {
                        RefreshListView(FALSE, lvIndex);
                    }
                }
            }
            return 0;
        }

        case IDB_PLUGINTEST:
        {
            RefreshPanels = TRUE;
            CPluginData* p = GetSelectedPlugin();
            if (p != NULL)
            {
                if (p->InitDLL(HWindow))
                {
                    char buf[MAX_PATH + 100];
                    sprintf(buf, LoadStr(IDS_PLUGINTESTOK), p->Name);
                    SalMessageBox(HWindow, buf, LoadStr(IDS_INFOTITLE), MB_OK | MB_ICONINFORMATION);
                }
                RefreshListView(); // a DLL was loaded, we have fresher data ...
            }
            else
            {
                int listIndex = ListView_GetNextItem(HListView, -1, LVIS_FOCUSED);
                Salamatrix::Extensions::ExtensionInfo* extension = GetSelectedExtension();
                Salamatrix::Extensions::IExtensionsService* service = QueryExtensionService();
                if (extension != NULL && service != NULL)
                {
                    char extensionId[128];
                    lstrcpynA(
                        extensionId, extension->Descriptor.Id, _countof(extensionId));
                    const BOOL active =
                        extension->State == Salamatrix::Extensions::ExtensionStateActive;
                    const BOOL disabled =
                        (extension->Descriptor.Flags &
                         Salamatrix::Extensions::ExtensionFlagDisabled) != 0;
                    Salamatrix::Storage::IStorageService* storage =
                        QueryExtensionStorageService();
                    if (active)
                    {
                        // The existing Deactivate action is also the user
                        // facing persistent disable control for manifest
                        // packages. Do not mark it disabled until its worker
                        // has stopped successfully.
                        if (service->DeactivateExtension(extensionId) &&
                            (storage == NULL || storage->SetBoolean(
                                extensionId, "salamatrix.enabled", FALSE)))
                        {
                            service->SetExtensionDisabled(extensionId, TRUE);
                        }
                    }
                    else if (disabled)
                    {
                        if (storage == NULL || storage->SetBoolean(
                                extensionId, "salamatrix.enabled", TRUE))
                        {
                            if (service->SetExtensionDisabled(extensionId, FALSE))
                                service->ActivateExtension(extensionId);
                        }
                    }
                    else
                        service->ActivateExtension(extensionId);
                    if (!active)
                        SalamanderShowUnavailableExtensionRuntimes(HWindow, extensionId);
                    RefreshListView(TRUE, listIndex);
                }
            }
            return 0;
        }

        case IDB_PLUGINTESTALL:
        {
            RefreshPanels = TRUE;
            if (Plugins.TestAll(HWindow)) // at least one plugin was loaded, we have fresher data ...
            {
                RefreshListView();
            }
            return 0;
        }

        case IDB_PLUGINFOCUS:
        {
            CPluginData* p = GetSelectedPlugin();
#ifdef _WIN64 // FIXME_X64_WINSCP - this will probably need to be solved differently... (ignoring the missing WinSCP in the x64 version of Salamander)
            char bufText[MAX_PATH + 200];
            if (p != NULL && IsPluginUnsupportedOnX64(p->DLLName))
            {
                // inform the user that this plugin is available only in the 32-bit version (x86)
                // IDS_PLUGINISX86ONLY is not an ideal text but I don't care, it will do,
                // and we won't bother translators unnecessarily
                sprintf(bufText, LoadStr(IDS_PLUGINISX86ONLY), p->Name);
                SalMessageBox(HWindow, bufText, LoadStr(IDS_INFOTITLE), MB_OK | MB_ICONINFORMATION);
                return 0;
            }
#endif // _WIN64
            if (p != NULL)
            {
                char buf[MAX_PATH];
                char* s = p->DLLName;
                if ((*s != '\\' || *(s + 1) != '\\') && // not UNC
                    (*s == 0 || *(s + 1) != ':'))       // not "c:" -> relative path to plugins subdirectory
                {
                    GetModuleFileName(HInstance, buf, MAX_PATH);
                    s = strrchr(buf, '\\') + 1;
                    strcpy(s, "plugins\\");
                    strcat(s, p->DLLName);
                    s = buf;
                }
                strcpy(FocusPlugin, s);
                PostMessage(HWindow, WM_COMMAND, IDOK, 0);
            }
            return 0;
        }

        case IDB_PLUGINUPDATES:
        {
            CPluginData* samandarin;
            if (GetLoadedSamandarinUpdateNotifier(&samandarin))
            {
                BOOL unselect;
                samandarin->ExecuteMenuItem2(MainWindow->GetActivePanel(), HWindow, -1, 2, unselect);
            }
            return 0;
        }

        case IDB_PLUGINUNLOAD:
        {
            RefreshPanels = TRUE;
            CPluginData* p = GetSelectedPlugin();
            if (p != NULL)
            {
                p->Unload(HWindow, TRUE);
                RefreshListView(); // a DLL was loaded, we have fresher data ...
            }
            return 0;
        }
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

        if (ShouldUsePluginsDarkPalette())
        {
            HWND ctrl = reinterpret_cast<HWND>(lParam);
            if (ctrl != NULL)
            {
                int ctrlId = GetDlgCtrlID(ctrl);
                auto applyColors = [&](bool transparent) {
                    HDC dc = reinterpret_cast<HDC>(wParam);
                    HBRUSH dialogBrush = HDialogBrush != NULL ? HDialogBrush : GetSysColorBrush(COLOR_BTNFACE);
                    if (dc == NULL)
                        return reinterpret_cast<LRESULT>(dialogBrush);
                    const COLORREF background = DarkModeGetColors().background;
                    const COLORREF text = DarkModeGetColors().readableText;
                    SetTextColor(dc, text);
                    SetBkColor(dc, background);
                    SetBkMode(dc, transparent ? TRANSPARENT : OPAQUE);
                    return reinterpret_cast<LRESULT>(dialogBrush);
                };

                switch (ctrlId)
                {
                case IDC_PLUGINDESCRIPTION:
                case IDC_PLUGINCOPYRIGHT:
                case IDC_PLUGINWWW:
                case IDC_PLUGINEXTENSIONS:
                case IDC_PLUGINFSNAME:
                case IDC_PLUGINFUNCTIONS:
                case IDC_PLUGINSECURITY:
                case IDC_PLUGINHEADER:
                case IDC_PLUGINSHOWINBAR:
                case IDC_PLUGINSHOWINCHDRV:
                    return applyColors(true);

                case IDC_PLUGINTHUMBNAILS:
                    if (uMsg == WM_CTLCOLOREDIT)
                        return applyColors(false);
                    break;
                }
            }
        }
        if (handled)
            return brush;
        break;
    }

    case WM_THEMECHANGED:
    {
        ApplyTheme();
        return TRUE;
    }

    case WM_SETTINGCHANGE:
    {
        if (DarkModeHandleSettingChange(uMsg, lParam))
            ApplyTheme();
        return TRUE;
    }

    case WM_SYSCOLORCHANGE:
    {
        ApplyTheme();
        return TRUE;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CPluginKeys
//

void GetKeyName(UINT vk, char* buff)
{
    LONG scan = (LONG)MapVirtualKey(vk, 0) << 16;
    GetKeyNameText(scan, buff, 50);
}

void GetHotKeyText(WORD hotKey, char* buff)
{
    BYTE wVirtKey = LOBYTE(hotKey);
    BYTE wMods = HIBYTE(hotKey);
    buff[0] = 0;
    if (wVirtKey != 0 || wMods != 0)
    {
        const char* plus = "+";
        if (wMods & HOTKEYF_CONTROL)
        {
            GetKeyName(VK_CONTROL, buff);
            lstrcat(buff, plus);
        }
        if (wMods & HOTKEYF_SHIFT)
        {
            GetKeyName(VK_SHIFT, buff + lstrlen(buff));
            lstrcat(buff, plus);
        }
        if (wMods & HOTKEYF_ALT)
        {
            GetKeyName(VK_MENU, buff + lstrlen(buff));
            lstrcat(buff, plus);
        }
        GetKeyName(wVirtKey, buff + lstrlen(buff));
    }
}

CPluginKeys::CPluginKeys(HWND hParent, CPluginData* plugin)
    : CCommonDialog(HLanguage, IDD_PLUGINKEYS, IDD_PLUGINKEYS, hParent)
{
    HListView = NULL;
    Header = NULL;
    Plugin = plugin;
    Reset = FALSE;
    HotKeys = (DWORD*)malloc(sizeof(DWORD) * Plugin->MenuItems.Count);
    if (HotKeys == NULL)
        TRACE_E(LOW_MEMORY);
    else
    {
        int i;
        for (i = 0; i < Plugin->MenuItems.Count; i++)
            HotKeys[i] = Plugin->MenuItems[i]->HotKey;
    }
}

CPluginKeys::~CPluginKeys()
{
    if (HotKeys != NULL)
        free(HotKeys);
}

BOOL CPluginKeys::IsGood()
{
    return HotKeys != NULL;
}

void CPluginKeys::Transfer(CTransferInfo& ti)
{
    if (ti.Type == ttDataFromWindow)
    {
        int i;
        for (i = 0; i < Plugin->MenuItems.Count; i++)
        {
            if (HotKeys[i] != 0)
            {
                WORD hotKey = HOTKEY_GET(HotKeys[i]);
                Plugins.RemoveHotKey(hotKey, NULL);        // remove 'hotKey' from all plugins
                Plugin->MenuItems[i]->HotKey = HotKeys[i]; // assign it to us
            }
        }
    }
}

void CPluginKeys::InitColumns()
{
    CALL_STACK_MESSAGE1("CPluginKeys::InitColumns()");
    LV_COLUMN lvc;
    int header[2] = {IDS_PLUGIN_COMMAND, IDS_PLUGIN_KEY};

    lvc.mask = LVCF_FMT | LVCF_TEXT | LVCF_SUBITEM;
    lvc.fmt = LVCFMT_LEFT;
    int i;
    for (i = 0; i < 2; i++) // create columns
    {
        lvc.pszText = LoadStr(header[i]);
        lvc.iSubItem = i;
        ListView_InsertColumn(HListView, i, &lvc);
    }
}

void CPluginKeys::SetColumnWidths()
{
    RECT r;
    GetClientRect(HListView, &r);
    ListView_SetColumnWidth(HListView, 0, (int)((double)r.right * 0.70));
    // the last column will occupy the remaining space
    ListView_SetColumnWidth(HListView, 1, LVSCW_AUTOSIZE_USEHEADER);
}

void CPluginKeys::RefreshListView(BOOL setOnly)
{
    SendMessage(HListView, WM_SETREDRAW, FALSE, 0);

    HIMAGELIST hIcons = ImageList_LoadBitmap(HInstance, MAKEINTRESOURCE(IDB_MENUITEMS), 13, 0, RGB(255, 0, 255)); // destruction is handled by the listview
    HIMAGELIST hOldIcons = ListView_SetImageList(HListView, hIcons, LVSIL_SMALL);
    if (hOldIcons != NULL)
        ImageList_Destroy(hOldIcons);

    if (!setOnly)
        ListView_DeleteAllItems(HListView);

    int row = 0;
    int level = 0; // indentation
    int i;
    for (i = 0; i < Plugin->MenuItems.Count; i++)
    {
        CPluginMenuItem* item = Plugin->MenuItems[i];
        if (item->Type == pmitEndSubmenu && level > 0)
            level--;
        if ((item->Type != pmitItemOrSeparator && item->Type != pmitStartSubmenu) || item->Name == NULL)
            continue;

        if (!setOnly)
        {
            LVITEM lvi;
            lvi.mask = LVIF_IMAGE | LVIF_TEXT | LVIF_INDENT | LVIF_PARAM;
            lvi.iImage = item->Type == pmitStartSubmenu ? 1 : 0;
            lvi.iItem = row;
            lvi.iSubItem = 0;
            char pszTextBuff[] = "";
            lvi.pszText = pszTextBuff;
            lvi.iIndent = level;
            lvi.lParam = i; // for identification
            ListView_InsertItem(HListView, &lvi);
        }
        // command name
        char buff[500];
        lstrcpyn(buff, item->Name, 500);
        RemoveAmpersands(buff);

        // remove the hint from the text if present
        if ((item->HotKey & HOTKEY_HINT) != 0)
        {
            char* p = buff;
            while (*p != 0)
            {
                if (*p == '\t')
                {
                    *p = 0;
                    break;
                }
                p++;
            }
        }

        ListView_SetItemText(HListView, row, 0, buff);
        // shortcut key
        GetHotKeyText(LOWORD(HotKeys[i]), buff);
        ListView_SetItemText(HListView, row, 1, buff);
        row++;
        if (item->Type == pmitStartSubmenu)
            level++;
    }

    if (!setOnly)
    {
        DWORD state = LVIS_SELECTED | LVIS_FOCUSED;
        ListView_SetItemState(HListView, 0, state, state);
        ListView_EnsureVisible(HListView, 0, FALSE);
    }

    SendMessage(HListView, WM_SETREDRAW, TRUE, 0);
}

CPluginMenuItem*
CPluginKeys::GetItem(int index)
{
    LVITEM lvi;
    lvi.iItem = index;
    lvi.iSubItem = 0;
    lvi.mask = LVIF_PARAM;
    ListView_GetItem(HListView, &lvi);
    int i = (int)lvi.lParam;
    if (i >= 0 && i < Plugin->MenuItems.Count)
        return Plugin->MenuItems[i];
    return NULL;
}

CPluginMenuItem*
CPluginKeys::GetSelectedItem(int* orgIndex)
{
    int index = ListView_GetNextItem(HListView, -1, LVNI_SELECTED);
    if (index == -1)
        return NULL;
    if (orgIndex != NULL)
    {
        LVITEM lvi;
        lvi.iItem = index;
        lvi.iSubItem = 0;
        lvi.mask = LVIF_PARAM;
        ListView_GetItem(HListView, &lvi);
        *orgIndex = (int)lvi.lParam;
    }
    return GetItem(index);
}

WORD CPluginKeys::GetHotKey(BYTE* virtKey, BYTE* mods)
{
    WORD hotKey = (WORD)SendDlgItemMessage(HWindow, IDC_PLUGINKEY, HKM_GETHOTKEY, 0, 0);
    if (virtKey != NULL)
        *virtKey = LOBYTE(hotKey);
    if (mods != NULL)
        *mods = HIBYTE(hotKey);
    return hotKey;
}

void CPluginKeys::EnableButtons()
{
    // get the selected item
    int orgIndex;
    CPluginMenuItem* item = GetSelectedItem(&orgIndex);
    BOOL keyAssigned = ((item != NULL) && (HotKeys[orgIndex] & HOTKEY_MASK) != 0);
    BOOL validItem = ((item != NULL) && (item->Type == pmitItemOrSeparator)); // separators are filtered out

    // get the hotkey
    BYTE virtKey;
    WORD hotKey = GetHotKey(&virtKey, NULL);
    BOOL valiKey = (virtKey != 0) && !IsSalHotKey(hotKey);

    BOOL changeFocus = FALSE;
    HWND focus = GetFocus();

    EnableWindow(GetDlgItem(HWindow, IDC_PLUGINKEY), validItem);
    if (GetDlgItem(HWindow, IDC_ASSIGN) == focus && !(validItem && valiKey))
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDC_ASSIGN), validItem && valiKey);
    if (GetDlgItem(HWindow, IDC_REMOVE) == focus && !(validItem && keyAssigned))
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDC_REMOVE), validItem && keyAssigned);

    if (changeFocus)
    {
        PostMessage(focus, BM_SETSTYLE, BS_PUSHBUTTON, TRUE);
        focus = GetDlgItem(HWindow, IDOK);
        PostMessage(focus, BM_SETSTYLE, BS_DEFPUSHBUTTON, TRUE);
        SetFocus(HListView);
    }
}

void CPluginKeys::HandleConflictWarning()
{
    char buff[500];
    buff[0] = 0;

    BYTE virtKey;
    WORD hotKey = GetHotKey(&virtKey);
    if (virtKey != 0)
    {
        // does the hot key belong to Salamander?
        if (IsSalHotKey(hotKey))
        {
            strcpy(buff, LoadStr(IDS_HOTKEY_SAL_CONFLICT));
        }

        // search in ours
        if (buff[0] == 0)
        {
            int i;
            for (i = 0; i < Plugin->MenuItems.Count; i++)
            {
                if (HOTKEY_GET(HotKeys[i]) == hotKey)
                {
                    sprintf(buff, LoadStr(IDS_HOTKEY_PLUGIN_CONFLICT), Plugin->Name);
                    break;
                }
            }
        }

        // search in other plugins
        if (buff[0] == 0)
        {
            int pluginIndex;
            int menuItemIndex;
            if (Plugins.FindHotKey(hotKey, TRUE, Plugin, &pluginIndex, &menuItemIndex))
            {
                CPluginData* plugin = Plugins.Get(pluginIndex);
                sprintf(buff, LoadStr(IDS_HOTKEY_PLUGIN_CONFLICT), plugin->Name);
            }
        }
    }
    SetDlgItemText(HWindow, IDC_CONFLICT_WARNING, buff);
}

INT_PTR
CPluginKeys::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CPluginKeys::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // dialog box title
        char buff[500];
        char buff2[500];
        GetWindowText(HWindow, buff, 500);
        sprintf(buff2, buff, Plugin->Name);
        SetWindowText(HWindow, buff2);

        // listview setup
        HListView = GetDlgItem(HWindow, IDL_COMMANDS);
        ListView_SetExtendedListViewStyleEx(HListView, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT);

        // header line
        Header = new CToolbarHeader(HWindow, IDC_PLUGINHEADER, HListView, 0);
        if (Header == NULL)
            TRACE_E(LOW_MEMORY);

        // insert columns
        InitColumns();

        // insert items
        RefreshListView(FALSE);

        // set column widths
        SetColumnWidths();

        EnableButtons();
        HandleConflictWarning();

        break;
    }

    case WM_SYSCOLORCHANGE:
    {
        ListView_SetBkColor(HListView, GetSysColor(COLOR_WINDOW));
        break;
    }

    case WM_SYSCOMMAND:
    {
        // suppress the beep when entering keys such as Alt+Shift+Z (for example)
        if (wParam == SC_KEYMENU && GetFocus() == GetDlgItem(HWindow, IDC_PLUGINKEY))
        {
            SetWindowLongPtr(HWindow, DWLP_MSGRESULT, 0);
            return TRUE;
        }
        break;
    }

    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case IDC_PLUGINKEY:
        {
            if (HIWORD(wParam) == EN_CHANGE)
            {
                EnableButtons();
                HandleConflictWarning();
            }
            break;
        }

        case IDC_ASSIGN:
        {
            int orgIndex;
            CPluginMenuItem* item = GetSelectedItem(&orgIndex);
            WORD hotKey = GetHotKey();
            // remove redundancies
            int i;
            for (i = 0; i < Plugin->MenuItems.Count; i++)
                if (HOTKEY_GET(HotKeys[i]) == hotKey)
                    HotKeys[i] = 0;
            HotKeys[orgIndex] = (HotKeys[orgIndex] & ~HOTKEY_MASK) | HOTKEY_DIRTY; // protect this change from being overridden by the plugin's Connect()
            HotKeys[orgIndex] |= (DWORD)hotKey;
            SendDlgItemMessage(HWindow, IDC_PLUGINKEY, HKM_SETHOTKEY, 0, 0);
            EnableButtons();
            HandleConflictWarning();
            RefreshListView(TRUE);
            return 0;
        }

        case IDC_REMOVE:
        {
            int orgIndex;
            CPluginMenuItem* item = GetSelectedItem(&orgIndex);
            BOOL keyAssigned = ((item != NULL) && (HotKeys[orgIndex] & HOTKEY_MASK) != 0);
            if (keyAssigned)
            {
                HotKeys[orgIndex] = (HotKeys[orgIndex] & ~HOTKEY_MASK) | HOTKEY_DIRTY; // protect this change from being overridden by the plugin's Connect()
                EnableButtons();
                HandleConflictWarning();
                RefreshListView(TRUE);
            }
            return 0;
        }

        case IDC_RESET:
        {
            char buf[MAX_PATH + 100];
            sprintf(buf, LoadStr(IDS_PLUGINRESETKEYS), Plugin->Name);
            if (SalMessageBox(HWindow, buf, LoadStr(IDS_INFOTITLE), MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
            {
                int i;
                for (i = 0; i < Plugin->MenuItems.Count; i++)
                    Plugin->MenuItems[i]->HotKey = 0; // clear hotkeys, the next Connect() will restore them
                Reset = TRUE;
                PostMessage(HWindow, WM_COMMAND, IDCANCEL, 0);
            }
            return 0;
        }
        }
        break;
    }

    case WM_NOTIFY:
    {
        if (wParam == IDL_COMMANDS)
        {
            switch (((LPNMHDR)lParam)->code)
            {
            case LVN_ITEMCHANGED:
            {
                int i;
                for (i = 0; i < ListView_GetItemCount(HListView); i++)
                {
                    CPluginMenuItem* item = GetItem(i);
                    if (item == NULL || item->Type == pmitStartSubmenu)
                    {
                        // clear SELECTION
                        ListView_SetItemState(HListView, i, 0, LVIS_SELECTED);
                    }
                }

                EnableButtons();
                return 0;
            }
            }
        }
        break;
    }
    }
    return CCommonDialog::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CArchiveUpdateDlg
//

CArchiveUpdateDlg::CArchiveUpdateDlg(HWND hParent, CFileTimeStamps* fileStamps, CFilesWindow* panel)
    : CCommonDialog(HLanguage, IDD_ARCHIVEUPDATE, IDD_ARCHIVEUPDATE, hParent)
{
    FileStamps = fileStamps;
    Panel = panel;
}

void CArchiveUpdateDlg::EnableButtons()
{
    int sel = (int)SendMessage(GetDlgItem(HWindow, IDL_UPDATEDFILES), LB_GETSELCOUNT, 0, 0);

    HWND focus = GetFocus();
    BOOL changeFocus = FALSE;
    if (GetDlgItem(HWindow, IDB_COPYSELTO) == focus && sel == 0)
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_COPYSELTO), sel != 0);
    if (GetDlgItem(HWindow, IDB_IGNORESEL) == focus && sel == 0)
        changeFocus = TRUE;
    EnableWindow(GetDlgItem(HWindow, IDB_IGNORESEL), sel != 0);
    if (changeFocus)
    {
        PostMessage(focus, BM_SETSTYLE, BS_PUSHBUTTON, TRUE);
        focus = GetDlgItem(HWindow, IDOK);
        PostMessage(focus, BM_SETSTYLE, BS_DEFPUSHBUTTON, TRUE);
        SetFocus(focus);
    }
}

INT_PTR
CArchiveUpdateDlg::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CArchiveUpdateDlg::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        SetDlgItemText(HWindow, IDT_ARCHIVENAME, FileStamps->GetZIPFile());
        HWND list = GetDlgItem(HWindow, IDL_UPDATEDFILES);
        FileStamps->AddFilesToListBox(list);
        SendMessage(list, LB_SETSEL, TRUE, -1);
        PostMessage(HWindow, WM_COMMAND, MAKELONG(IDL_UPDATEDFILES, LBN_SELCHANGE), (LPARAM)list);
        break;
    }

    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case IDL_UPDATEDFILES:
        {
            if (HIWORD(wParam) == LBN_SELCHANGE)
            {
                EnableButtons();
            }
            break;
        }

        case IDCANCEL:
        {
            if (SendMessage(GetDlgItem(HWindow, IDL_UPDATEDFILES), LB_GETCOUNT, 0, 0) != 0)
            { // only if there are some files in the listbox
                if (SalMessageBox(HWindow, LoadStr(IDS_ARCREALLYIGNOREALL), LoadStr(IDS_QUESTION),
                                  MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES)
                {
                    return 0; // cancel of cancel
                }
            }
            break;
        }

        case IDB_COPYSELTO:
        {
            HWND list = GetDlgItem(HWindow, IDL_UPDATEDFILES);
            int selCount = (int)SendMessage(list, LB_GETSELCOUNT, 0, 0);
            if (selCount > 0)
            {
                int* indexes = new int[selCount];
                if (indexes != NULL)
                {
                    SendMessage(list, LB_GETSELITEMS, selCount, (LPARAM)indexes);
                    IntSort(indexes, 0, selCount - 1); // indexes may not be sorted, so sort them just in case

                    char path[MAX_PATH];
                    char* initPath;
                    strcpy(path, FileStamps->GetZIPFile());
                    if (!CutDirectory(path))
                        initPath = NULL;
                    else
                        initPath = path;
                    if (Panel->CheckPath(TRUE, initPath) != ERROR_SUCCESS)
                        initPath = NULL;

                    // let the selected files be copied
                    FileStamps->CopyFilesTo(HWindow, indexes, selCount, initPath);

                    delete indexes;
                }
                else
                    TRACE_E(LOW_MEMORY);
            }
            return 0;
        }

        case IDB_IGNORESEL:
        {
            HWND list = GetDlgItem(HWindow, IDL_UPDATEDFILES);
            int selCount = (int)SendMessage(list, LB_GETSELCOUNT, 0, 0);
            if (selCount > 0)
            {
                if (SalMessageBox(HWindow, LoadStr(IDS_ARCREALLYIGNORESEL), LoadStr(IDS_QUESTION),
                                  MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_ICONQUESTION | MB_DEFBUTTON2) == IDYES)
                {
                    int* indexes = new int[selCount];
                    if (indexes != NULL)
                    {
                        SendMessage(list, LB_GETSELITEMS, selCount, (LPARAM)indexes);
                        IntSort(indexes, 0, selCount - 1);     // indexes may not be sorted, so sort them just in case
                        FileStamps->Remove(indexes, selCount); // remove selected files

                        // refill the listbox
                        SendMessage(list, LB_RESETCONTENT, 0, 0);
                        FileStamps->AddFilesToListBox(list);
                        PostMessage(HWindow, WM_COMMAND, MAKELONG(IDL_UPDATEDFILES, LBN_SELCHANGE), (LPARAM)list);

                        if (SendMessage(list, LB_GETCOUNT, 0, 0) == 0) // this was "ignore all"
                        {
                            PostMessage(HWindow, WM_COMMAND, IDCANCEL, 0);
                        }

                        delete indexes;
                    }
                    else
                        TRACE_E(LOW_MEMORY);
                }
            }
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
// CCfgPageConfirmations
//

CCfgPageConfirmations::CCfgPageConfirmations()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_CONFIRMATIONS, IDD_CFGPAGE_CONFIRMATIONS, PSP_USETITLE, NULL),
      List(20, 5)
{
    HTreeView = NULL;
    DisableNotification = FALSE;
}

void CCfgPageConfirmations::Transfer(CTransferInfo& ti)
{
    DisableNotification = TRUE;
    int i;
    for (i = 0; i < List.Count; i++)
    {
        CConfirmationItem* cnfrm = &List[i];
        if (ti.Type == ttDataToWindow)
        {
            cnfrm->Checked = *cnfrm->Variable;
            TreeView_SetItemState(HTreeView, cnfrm->HTreeItem,
                                  INDEXTOSTATEIMAGEMASK(cnfrm->Checked ? 2 : 1),
                                  TVIS_STATEIMAGEMASK);
        }
        else
        {
            // Read the checkbox state directly from the tree control when applying the page.
            // This keeps the saved configuration in sync even if the tree-view notification
            // for a checkbox toggle was not delivered before OK/Apply processing.
            cnfrm->Checked = ((TreeView_GetItemState(HTreeView, cnfrm->HTreeItem,
                                                     TVIS_STATEIMAGEMASK) &
                               TVIS_STATEIMAGEMASK) >>
                              12) == 2;
            *cnfrm->Variable = cnfrm->Checked;
        }
    }
    DisableNotification = FALSE;
}

HTREEITEM
CCfgPageConfirmations::AddItem(HTREEITEM hParent, int iImage, int textResID, int* value, int sectionIcon)
{
    TVINSERTSTRUCT tvis;
    tvis.hParent = hParent;
    tvis.hInsertAfter = TVI_LAST;
    tvis.item.mask = TVIF_TEXT | TVIF_STATE; // | TVIF_PARAM;
    tvis.item.state = 0;
    if (iImage != -1)
    {
        tvis.item.mask |= TVIF_IMAGE | TVIF_SELECTEDIMAGE;
        tvis.item.iImage = iImage;
        tvis.item.iSelectedImage = iImage;
        tvis.item.state |= TVIS_EXPANDED;
    }
    else if (sectionIcon != -1)
    {
        tvis.item.mask |= TVIF_IMAGE | TVIF_SELECTEDIMAGE;
        tvis.item.iImage = sectionIcon;
        tvis.item.iSelectedImage = sectionIcon;
    }

    tvis.item.pszText = LoadStr(textResID);
    tvis.item.stateMask = tvis.item.state;

    HTREEITEM ret = TreeView_InsertItem(HTreeView, &tvis);
    if (iImage == -1)
    {
        CConfirmationItem item;
        item.HTreeItem = ret;
        item.Variable = value;
        item.Checked = 0;
        List.Add(item); // put the leaf handles into an array for easy access
    }
    else
    {
        // section header - remove checkbox completely (state image 0 = no checkbox)
        TreeView_SetItemState(HTreeView, ret, 0, TVIS_STATEIMAGEMASK);
    }
    return ret;
}

void CCfgPageConfirmations::InitTree()
{
    // Confirm On (icon: exclamation = 0)
    HConfirmOn = AddItem(NULL, 0, IDS_CNFRM_CONFIRMON, NULL);
    HTREEITEM hFirst = AddItem(HConfirmOn, -1, IDS_CNFRM_FILEDIRDEL, &Configuration.CnfrmFileDirDel, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_NEDIRDEL, &Configuration.CnfrmNEDirDel, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_FILEOVER, &Configuration.CnfrmFileOver, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_SHFILEDEL, &Configuration.CnfrmSHFileDel, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_SHDIRDEL, &Configuration.CnfrmSHDirDel, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_SHFILEOVER, &Configuration.CnfrmSHFileOver, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_DIRALREADYEXISTS, &Configuration.CnfrmDirOver, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_NTFSPRESS, &Configuration.CnfrmNTFSPress, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_NTFSCRYPT, &Configuration.CnfrmNTFSCrypt, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_DAD, &Configuration.CnfrmDragDrop, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_UMDIFFDLG, &Configuration.CnfrmShowNamesToCompare, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_DSTIGNORED, &Configuration.CnfrmDSTShiftsIgnored, 0);
    AddItem(HConfirmOn, -1, IDS_CNFRM_DSTCANIGN, &Configuration.CnfrmDSTShiftsOccured, 0);

    // Show message (icon: question = 1)
    HShowMessage = AddItem(NULL, 1, IDS_CNFRM_SHOWMESSAGE, NULL);
    AddItem(HShowMessage, -1, IDS_CNFRM_CLOSEARCHIVE, &Configuration.CnfrmCloseArchive, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_CLOSEFIND, &Configuration.CnfrmCloseFind, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_STOPFIND, &Configuration.CnfrmStopFind, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_CREATEPATH, &Configuration.CnfrmCreatePath, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_ALWAYSONTOP, &Configuration.CnfrmAlwaysOnTop, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_ONSALCLOSE, &Configuration.CnfrmOnSalClose, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_DETACHCLOSE, &Configuration.CnfrmDetachClose, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_DETACHTABCLOSE, &Configuration.CnfrmDetachTabClose, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_ONSENDEMAIL, &Configuration.CnfrmSendEmail, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_ONADDTOARCHIVE, &Configuration.CnfrmAddToArchive, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_ONCREATEDIR, &Configuration.CnfrmCreateDir, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_COPYMOVEOPTNS, &Configuration.CnfrmCopyMoveOptionsNS, 1);
    AddItem(HShowMessage, -1, IDS_CNFRM_CONFIRMDELETEEXTINFO, &Configuration.CnfrmConfirmDeleteExtInfo, 1);

    // Errors and Failures (icon: error = 2)
    HErrorsAndFailures = AddItem(NULL, 2, IDS_CNFRM_ERRORSFAILURES, NULL);
    AddItem(HErrorsAndFailures, -1, IDS_CNFRM_CHANGEDIRHISTORYERR, &Configuration.CnfrmChangeDirHistoryErr, 2);

    // select the first usable item
    TreeView_Select(HTreeView, hFirst, TVGN_CARET);
}

HIMAGELIST
CCfgPageConfirmations::CreateImageList()
{
    int iconSize = IconSizes[ICONSIZE_16];
    HIMAGELIST hIL = ImageList_Create(iconSize, iconSize, ILC_COLOR32 | ILC_MASK, 0, 4);

    HICON hIcon;
    LoadIconWithScaleDown(NULL, (PCWSTR)IDI_EXCLAMATION, iconSize, iconSize, &hIcon);
    ImageList_AddIcon(hIL, hIcon);
    DestroyIcon(hIcon);

    LoadIconWithScaleDown(NULL, (PCWSTR)IDI_QUESTION, iconSize, iconSize, &hIcon);
    ImageList_AddIcon(hIL, hIcon);
    DestroyIcon(hIcon);

    LoadIconWithScaleDown(HInstance, (PCWSTR)IDI_CONFIRM_ERRORS, iconSize, iconSize, &hIcon);
    ImageList_AddIcon(hIL, hIcon);
    DestroyIcon(hIcon);

    return hIL;
}

int CCfgPageConfirmations::FindInList(HTREEITEM hTreeItem)
{
    int i;
    for (i = 0; i < List.Count; i++)
    {
        if (List[i].HTreeItem == hTreeItem)
            return i;
    }
    return -1;
}

static HTREEITEM
GetConfirmationsTreeItemFromPoint(HWND hTreeView, POINT pt)
{
    TVHITTESTINFO hit;
    memset(&hit, 0, sizeof(hit));
    hit.pt = pt;
    HTREEITEM hItem = TreeView_HitTest(hTreeView, &hit);
    if (hItem != NULL && (hit.flags & (TVHT_ONITEM | TVHT_ONITEMRIGHT)) != 0)
        return hItem;

    hItem = TreeView_GetFirstVisible(hTreeView);
    while (hItem != NULL)
    {
        RECT r;
        if (TreeView_GetItemRect(hTreeView, hItem, &r, FALSE) &&
            pt.y >= r.top && pt.y < r.bottom)
        {
            return hItem;
        }
        hItem = TreeView_GetNextVisible(hTreeView, hItem);
    }
    return NULL;
}

INT_PTR
CCfgPageConfirmations::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        HTreeView = GetDlgItem(HWindow, IDC_CNFRM_TREE);

        DWORD style = (DWORD)GetWindowLongPtr(HTreeView, GWL_STYLE);
        style |= TVS_CHECKBOXES | TVS_FULLROWSELECT;
        SetWindowLongPtr(HTreeView, GWL_STYLE, style);

        dmlib::setDarkTreeViewCheckboxes(HTreeView);

        HImageList = CreateImageList();
        TreeView_SetImageList(HTreeView, HImageList, TVSIL_NORMAL);
        InitTree();

        // dialog elements should stretch with the dialog size, set split controls
        ElasticVerticalLayout(1, IDC_CNFRM_TREE);

        break;
    }

    case WM_DESTROY:
    {
        // according to MSDN, TreeView does not destroy the image list, but the W2K checked build complains 
        // during the following ImageList_Destroy call, so remove the image list just to be safe
        if (HTreeView != NULL)
            TreeView_SetImageList(HTreeView, NULL, TVSIL_NORMAL);
        if (HImageList != NULL)
        {
            ImageList_Destroy(HImageList);
            HImageList = NULL;
        }
        break;
    }

    case WM_NOTIFY:
    {
        if (DisableNotification)
            break;
        if (wParam == IDC_CNFRM_TREE)
        {
            LPNMHDR nmh = (LPNMHDR)lParam;
            if (nmh->code == TVN_ITEMCHANGED)
            {
                LPNMTREEVIEW pnmtv = (LPNMTREEVIEW)lParam;
                if ((pnmtv->itemNew.state & TVIS_STATEIMAGEMASK) != (pnmtv->itemOld.state & TVIS_STATEIMAGEMASK))
                {
                    int index = FindInList(pnmtv->itemNew.hItem);
                    if (index != -1)
                    {
                        List[index].Checked = ((pnmtv->itemNew.state & TVIS_STATEIMAGEMASK) >> 12) == 2;
                    }
                    else
                    {
                        // section header - remove checkbox completely
                        TreeView_SetItemState(HTreeView, pnmtv->itemNew.hItem,
                                              0, TVIS_STATEIMAGEMASK);
                    }
                }
            }
            if (nmh->code == NM_CLICK || nmh->code == NM_DBLCLK)
            {
                POINT pt;
                DWORD pos = GetMessagePos();
                pt.x = GET_X_LPARAM(pos);
                pt.y = GET_Y_LPARAM(pos);
                ScreenToClient(HTreeView, &pt);
                HTREEITEM hItem = GetConfirmationsTreeItemFromPoint(HTreeView, pt);
                if (hItem != NULL)
                {
                    TreeView_SelectItem(HTreeView, hItem);
                    if (nmh->code == NM_DBLCLK)
                    {
                        int index = FindInList(hItem);
                        if (index != -1)
                        {
                            List[index].Checked = !List[index].Checked;
                            TreeView_SetItemState(HTreeView, hItem,
                                                  INDEXTOSTATEIMAGEMASK(List[index].Checked ? 2 : 1),
                                                  TVIS_STATEIMAGEMASK);
                        }
                    }
                }
            }
        }
        break;
    }

    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageDrives
//

static const char* WIN32_LONG_PATHS_REG_KEY = "SYSTEM\\CurrentControlSet\\Control\\FileSystem";
static const char* WIN32_LONG_PATHS_REG_VALUE = "LongPathsEnabled";

static BOOL ReadWin32LongPathsEnabled(BOOL* enabled)
{
    if (enabled != NULL)
        *enabled = FALSE;

    HKEY key;
    LONG res = RegOpenKeyEx(HKEY_LOCAL_MACHINE, WIN32_LONG_PATHS_REG_KEY, 0,
                            KEY_QUERY_VALUE, &key);
    if (res != ERROR_SUCCESS)
        return FALSE;

    DWORD value = 0;
    DWORD type = REG_DWORD;
    DWORD size = sizeof(value);
    res = RegQueryValueEx(key, WIN32_LONG_PATHS_REG_VALUE, NULL, &type, (BYTE*)&value, &size);
    RegCloseKey(key);

    if (res == ERROR_FILE_NOT_FOUND)
        res = ERROR_SUCCESS;
    if (res == ERROR_SUCCESS && enabled != NULL)
        *enabled = (type == REG_DWORD && size == sizeof(value) && value != 0);
    return res == ERROR_SUCCESS;
}

static BOOL CanWriteWin32LongPathsEnabled()
{
    HKEY key;
    LONG res = RegOpenKeyEx(HKEY_LOCAL_MACHINE, WIN32_LONG_PATHS_REG_KEY, 0,
                            KEY_SET_VALUE, &key);
    if (res == ERROR_SUCCESS)
        RegCloseKey(key);
    return res == ERROR_SUCCESS;
}

static DWORD WriteWin32LongPathsEnabled(BOOL enabled)
{
    HKEY key;
    LONG res = RegOpenKeyEx(HKEY_LOCAL_MACHINE, WIN32_LONG_PATHS_REG_KEY, 0,
                            KEY_SET_VALUE, &key);
    if (res != ERROR_SUCCESS)
        return (DWORD)res;

    DWORD value = enabled ? 1 : 0;
    res = RegSetValueEx(key, WIN32_LONG_PATHS_REG_VALUE, 0, REG_DWORD, (const BYTE*)&value, sizeof(value));
    RegCloseKey(key);
    return (DWORD)res;
}

CCfgPageDrives::CCfgPageDrives(BOOL focusIfPathIsInaccessibleGoTo)
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_DRIVES, IDD_CFGPAGE_DRIVES, PSP_USETITLE, NULL)
{
    IfPathIsInaccessibleGoToChanged = FALSE;
    FocusIfPathIsInaccessibleGoTo = focusIfPathIsInaccessibleGoTo;
    Win32LongPathsEnabled = FALSE;
    Win32LongPathsCanWrite = FALSE;
    HWin32LongPathsToolTip = NULL;
}

void CCfgPageDrives::Transfer(CTransferInfo& ti)
{
    ti.CheckBox(IDC_DRVSPEC_FLOPPYMON, Configuration.DrvSpecFloppyMon);
    ti.CheckBox(IDC_DRVSPEC_FLOPPYSIMPLE, Configuration.DrvSpecFloppySimple);
    ti.CheckBox(IDC_DRVSPEC_REMOVABLEMON, Configuration.DrvSpecRemovableMon);
    ti.CheckBox(IDC_DRVSPEC_REMOVABLESIMPLE, Configuration.DrvSpecRemovableSimple);
    ti.CheckBox(IDC_DRVSPEC_FIXEDMON, Configuration.DrvSpecFixedMon);
    ti.CheckBox(IDC_DRVSPEC_FIXEDSIMPLE, Configuration.DrvSpecFixedSimple);
    ti.CheckBox(IDC_DRVSPEC_CDROMMON, Configuration.DrvSpecCDROMMon);
    ti.CheckBox(IDC_DRVSPEC_CDROMSIMPLE, Configuration.DrvSpecCDROMSimple);
    ti.CheckBox(IDC_DRVSPEC_REMOTEMON, Configuration.DrvSpecRemoteMon);
    ti.CheckBox(IDC_DRVSPEC_REMOTESIMPLE, Configuration.DrvSpecRemoteSimple);
    ti.CheckBox(IDC_DRVSPEC_REMOTEACT, Configuration.DrvSpecRemoteDoNotRefreshOnAct);

    const int oldRemovableFreeSpacePolicy = Configuration.RemovableFreeSpacePolicy;
    const int oldRemoteFreeSpacePolicy = Configuration.RemoteFreeSpacePolicy;
    const int freeSpaceControls[] = {IDC_DRVSPEC_REMOVABLESPACE, IDC_DRVSPEC_REMOTESPACE};
    int* freeSpacePolicies[] = {&Configuration.RemovableFreeSpacePolicy, &Configuration.RemoteFreeSpacePolicy};
    const int freeSpaceModes[] = {IDS_DRIVE_SPACE_NO_QUERY, IDS_DRIVE_SPACE_QUERY_ONCE, IDS_DRIVE_SPACE_KEEP_UPDATED};
    for (int i = 0; i < 2; ++i)
    {
        if (ti.Type == ttDataToWindow)
        {
            SendDlgItemMessage(HWindow, freeSpaceControls[i], CB_RESETCONTENT, 0, 0);
            for (int mode = 0; mode < 3; ++mode)
                SendDlgItemMessage(HWindow, freeSpaceControls[i], CB_ADDSTRING, 0, (LPARAM)LoadStr(freeSpaceModes[mode]));
            int policy = *freeSpacePolicies[i];
            SendDlgItemMessage(HWindow, freeSpaceControls[i], CB_SETCURSEL,
                               (unsigned)policy <= 2 ? policy : 0, 0);
        }
        else
        {
            int policy = (int)SendDlgItemMessage(HWindow, freeSpaceControls[i], CB_GETCURSEL, 0, 0);
            *freeSpacePolicies[i] = (unsigned)policy <= 2 ? policy : 0;
        }
    }

    if (ti.Type != ttDataToWindow)
    {
        DriveFreeSpaceSetPolicies(static_cast<DriveFreeSpaceMode>(Configuration.RemovableFreeSpacePolicy),
                                 static_cast<DriveFreeSpaceMode>(Configuration.RemoteFreeSpacePolicy));
        if (oldRemovableFreeSpacePolicy != Configuration.RemovableFreeSpacePolicy ||
            oldRemoteFreeSpacePolicy != Configuration.RemoteFreeSpacePolicy)
        {
            PostMessage(MainWindow->HWindow, WM_USER_DRIVES_CHANGE, 0, 0);
        }
    }

    char path[SAL_MAX_PATH];
    char newPath[SAL_MAX_PATH];
    if (ti.Type == ttDataToWindow)
    {
        GetIfPathIsInaccessibleGoTo(path);
        ti.EditLine(IDE_DRVSPEC_ONERRGOTO, path, SAL_MAX_PATH);
        IfPathIsInaccessibleGoToChanged = FALSE;

        ReadWin32LongPathsEnabled(&Win32LongPathsEnabled);
        Win32LongPathsCanWrite = CanWriteWin32LongPathsEnabled();
        ti.CheckBox(IDC_DRVSPEC_LONGPATHS, Win32LongPathsEnabled);
        HWND hLongPaths = GetDlgItem(HWindow, IDC_DRVSPEC_LONGPATHS);
        EnableWindow(hLongPaths, Win32LongPathsCanWrite);
        if (!Win32LongPathsCanWrite)
        {
            if (HWin32LongPathsToolTip == NULL)
            {
                HWin32LongPathsToolTip = CreateWindowEx(0, TOOLTIPS_CLASS, NULL, TTS_NOPREFIX | TTS_ALWAYSTIP,
                                                        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                                                        HWindow, NULL, HInstance, NULL);
                if (HWin32LongPathsToolTip != NULL)
                {
                    TOOLINFO toolInfo;
                    memset(&toolInfo, 0, sizeof(toolInfo));
                    toolInfo.cbSize = sizeof(toolInfo);
                    toolInfo.uFlags = TTF_SUBCLASS;
                    toolInfo.hwnd = HWindow;
                    toolInfo.uId = IDC_DRVSPEC_LONGPATHS;
                    toolInfo.hinst = HInstance;
                    toolInfo.lpszText = LoadStr(IDS_LONGPATHS_ADMINTOOLTIP);
                    GetWindowRect(hLongPaths, &toolInfo.rect);
                    MapWindowPoints(NULL, HWindow, (LPPOINT)&toolInfo.rect, 2);
                    SendMessage(HWin32LongPathsToolTip, TTM_ADDTOOL, 0, (LPARAM)&toolInfo);
                    SendMessage(HWin32LongPathsToolTip, TTM_SETDELAYTIME, TTDT_INITIAL, 400);
                    SendMessage(HWin32LongPathsToolTip, TTM_SETDELAYTIME, TTDT_AUTOPOP, 10000);
                }
            }
        }
        else if (HWin32LongPathsToolTip != NULL)
        {
            DestroyWindow(HWin32LongPathsToolTip);
            HWin32LongPathsToolTip = NULL;
        }
    }
    else
    {
        if (Win32LongPathsCanWrite)
        {
            BOOL newWin32LongPathsEnabled = Win32LongPathsEnabled;
            ti.CheckBox(IDC_DRVSPEC_LONGPATHS, newWin32LongPathsEnabled);
            if (newWin32LongPathsEnabled != Win32LongPathsEnabled)
            {
                DWORD res = WriteWin32LongPathsEnabled(newWin32LongPathsEnabled);
                if (res == ERROR_SUCCESS)
                {
                    Win32LongPathsEnabled = newWin32LongPathsEnabled;
                    SalMessageBox(HWindow, LoadStr(IDS_LONGPATHS_RESTART), LoadStr(IDS_INFOTITLE), MB_OK | MB_ICONINFORMATION);
                }
                else
                {
                    char buf[512];
                    _snprintf_s(buf, _TRUNCATE, LoadStr(IDS_LONGPATHS_SETERROR), GetErrorText(res));
                    SalMessageBox(HWindow, buf, LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                }
            }
        }

        if (IfPathIsInaccessibleGoToChanged) // change only if the user actually edited the path
        {
            ti.EditLine(IDE_DRVSPEC_ONERRGOTO, newPath, SAL_MAX_PATH);
            GetIfPathIsInaccessibleGoTo(path, TRUE);
            if (IsTheSamePath(path, newPath)) // user wants to go to My Documents
            {
                Configuration.IfPathIsInaccessibleGoToIsMyDocs = TRUE;
                Configuration.IfPathIsInaccessibleGoTo[0] = 0;
            }
            else
            {
                Configuration.IfPathIsInaccessibleGoToIsMyDocs = FALSE;
                lstrcpyn(Configuration.IfPathIsInaccessibleGoTo, newPath, SAL_MAX_PATH);
            }
        }
    }
}

INT_PTR
CCfgPageDrives::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_DESTROY:
    {
        if (HWin32LongPathsToolTip != NULL)
        {
            DestroyWindow(HWin32LongPathsToolTip);
            HWin32LongPathsToolTip = NULL;
        }
        break;
    }

    case WM_PAINT:
    {
        // Horrible mess - I need a message that arrives
        // after WM_INITDIALOG so we can set the focus
        // hopefully this will survive until the next Salamander version :-)
        if (FocusIfPathIsInaccessibleGoTo)
        {
            SendMessage(HWindow, WM_NEXTDLGCTL, (WPARAM)GetDlgItem(HWindow, IDE_DRVSPEC_ONERRGOTO), TRUE);
            FocusIfPathIsInaccessibleGoTo = FALSE;
        }
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDB_BROWSECOMMAND)
        {
            char path[MAX_PATH];
            GetDlgItemText(HWindow, IDE_DRVSPEC_ONERRGOTO, path, MAX_PATH);
            if (GetTargetDirectory(HWindow, HWindow, LoadStr(IDS_BROWSEONERRGOTOTITLE),
                                   LoadStr(IDS_BROWSEONERRGOTOTEXT), path, FALSE, path))
            {
                SetDlgItemText(HWindow, IDE_DRVSPEC_ONERRGOTO, path);
            }
        }
        if (HIWORD(wParam) == EN_CHANGE && LOWORD(wParam) == IDE_DRVSPEC_ONERRGOTO)
            IfPathIsInaccessibleGoToChanged = TRUE;
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageViewEdit
//

CCfgPageViewEdit::CCfgPageViewEdit()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_VIEWEDIT /*, empty page has no help */, PSP_USETITLE, NULL)
{
}

//
// ****************************************************************************
// CCfgPageFileAssociations
//

CCfgPageFileAssociations::CCfgPageFileAssociations()
    : CCommonPropSheetPage(LoadStr(IDS_FILEASSOCIATIONS), HLanguage,
                           IDD_CFGPAGE_FILEASSOCIATIONS, IDD_CFGPAGE_FILEASSOCIATIONS,
                           PSP_USETITLE, NULL),
       MatrixImageList(NULL), Selected(-1), SelectedCategory(0), SelectedOperation(0), SelectedMatrixRow(-1),
       FilterCategory(-1), FilterArchiveOperation(-1), FilterProvenance(-1), FilterSource(-1), ConflictsOnly(FALSE), Updating(FALSE), StatusConflict(FALSE),
       SortColumn(0), SortAscending(TRUE)
{
}

const char* CCfgPageFileAssociations::CategoryText(
    Salamander::FileAssociations::Category category) const
{
    switch (category)
    {
    case Salamander::FileAssociations::Category::View:
        return LoadStr(IDS_FILEASSOCIATION_VIEW);
    case Salamander::FileAssociations::Category::AlternateView:
        return LoadStr(IDS_FILEASSOCIATION_ALTERNATE_VIEW);
    case Salamander::FileAssociations::Category::Edit:
        return LoadStr(IDS_FILEASSOCIATION_EDIT);
    case Salamander::FileAssociations::Category::PanelArchive:
        return LoadStr(IDS_FILEASSOCIATION_PANEL_ARCHIVE);
    }
    return "";
}

const char* CCfgPageFileAssociations::OperationText(
    Salamander::FileAssociations::PanelOperation operation) const
{
    switch (operation)
    {
    case Salamander::FileAssociations::PanelOperation::NotApplicable:
        return LoadStr(IDS_FILEASSOCIATION_NOT_APPLICABLE);
    case Salamander::FileAssociations::PanelOperation::ListUnpack:
        return LoadStr(IDS_FILEASSOCIATION_LIST_UNPACK);
    case Salamander::FileAssociations::PanelOperation::DeletePack:
        return LoadStr(IDS_FILEASSOCIATION_DELETE_PACK);
    }
    return "";
}

const char* CCfgPageFileAssociations::TargetText(
    Salamander::FileAssociations::TargetKind target) const
{
    switch (target)
    {
    case Salamander::FileAssociations::TargetKind::BuiltIn:
        return LoadStr(IDS_FILEASSOCIATION_BUILT_IN);
    case Salamander::FileAssociations::TargetKind::Plugin:
        return LoadStr(IDS_FILEASSOCIATION_PLUGIN);
    case Salamander::FileAssociations::TargetKind::CustomViewer:
        return LoadStr(IDS_FILEASSOCIATION_CUSTOM_VIEWER);
    case Salamander::FileAssociations::TargetKind::CustomEditor:
        return LoadStr(IDS_FILEASSOCIATION_CUSTOM_EDITOR);
    case Salamander::FileAssociations::TargetKind::Unassigned:
        return LoadStr(IDS_FILEASSOCIATION_UNASSIGNED_TARGET);
    }
    return "";
}

static std::string LegacyEditorApplicationName(const std::string& pattern)
{
    if (MainWindow == NULL || MainWindow->EditorMasks == NULL ||
        MainWindow->EditorMasks->Count == 0)
        return std::string();

    CEditorMasksItem* match = NULL;
    CEditorMasksItem* first = NULL;
    for (int i = 0; i < MainWindow->EditorMasks->Count; ++i)
    {
        CEditorMasksItem* item = MainWindow->EditorMasks->At(i);
        if (item == NULL || item->Masks == NULL || item->Command == NULL)
            continue;
        if (first == NULL)
            first = item;

        const char* masks = item->Masks->GetMasksString();
        const char* begin = masks;
        for (const char* current = masks;; ++current)
        {
            if (*current != ';' && *current != 0)
                continue;
            const char* left = begin;
            const char* right = current;
            while (left < right && (*left == ' ' || *left == '\t'))
                ++left;
            while (right > left && (right[-1] == ' ' || right[-1] == '\t'))
                --right;
            if (static_cast<size_t>(right - left) == pattern.size() &&
                _strnicmp(left, pattern.c_str(), pattern.size()) == 0)
            {
                match = item;
                break;
            }
            if (*current == 0)
                break;
            begin = current + 1;
        }
        if (match != NULL)
            break;
    }
    if (match == NULL)
        match = first;
    if (match == NULL || match->Command == NULL)
        return std::string();

    std::string command(match->Command);
    size_t start = 0;
    while (start < command.size() && (command[start] == ' ' || command[start] == '\t'))
        ++start;
    size_t end = command.size();
    if (start < end && command[start] == '"')
    {
        ++start;
        end = command.find('"', start);
        if (end == std::string::npos)
            end = command.size();
    }
    else
    {
        end = command.find_first_of(" \t", start);
        if (end == std::string::npos)
            end = command.size();
    }
    std::string executable = command.substr(start, end - start);
    const size_t separator = executable.find_last_of("\\/");
    if (separator != std::string::npos)
        executable.erase(0, separator + 1);
    return executable;
}

const char* CCfgPageFileAssociations::ProvenanceText(
    Salamander::FileAssociations::Provenance provenance) const
{
    switch (provenance)
    {
    case Salamander::FileAssociations::Provenance::Default:
        return LoadStr(IDS_FILEASSOCIATION_DEFAULT);
    case Salamander::FileAssociations::Provenance::User:
        return LoadStr(IDS_FILEASSOCIATION_USER);
    case Salamander::FileAssociations::Provenance::Legacy:
        return LoadStr(IDS_FILEASSOCIATION_DEFAULT);
    case Salamander::FileAssociations::Provenance::Disabled:
        return LoadStr(IDS_FILEASSOCIATION_DISABLED);
    case Salamander::FileAssociations::Provenance::Conflict:
        return LoadStr(IDS_FILEASSOCIATION_CONFLICT);
    }
    return "";
}

void CCfgPageFileAssociations::SetStatus(const char* text, BOOL conflict)
{
    StatusConflict = conflict;
    SetDlgItemText(HWindow, IDC_FILEASSOCIATION_STATUS, text != NULL ? text : "");
    HWND status = GetDlgItem(HWindow, IDC_FILEASSOCIATION_STATUS);
    if (status != NULL)
        InvalidateRect(status, NULL, TRUE);
}

std::string CCfgPageFileAssociations::MatrixCellText(int index, bool archive) const
{
    if (index < 0 || index >= static_cast<int>(Rows.size()))
        return std::string("-");

    const Salamander::FileAssociations::Association& item = Rows[index];
    if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Unassigned)
        return std::string("-");

    std::vector<char> displayName(1024);
    const char* target = TargetText(item.AssociationTarget.Kind);
    if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::BuiltIn &&
        (item.AssociationCategory == Salamander::FileAssociations::Category::View ||
         item.AssociationCategory == Salamander::FileAssociations::Category::AlternateView))
        target = LoadStr(IDS_FILEASSOCIATION_INTERNAL_VIEWER);
    else if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::BuiltIn &&
             item.AssociationCategory == Salamander::FileAssociations::Category::Edit)
    {
        if (!item.AssociationTarget.StableId.empty() &&
            _stricmp(item.AssociationTarget.StableId.c_str(), "legacy-editor") != 0)
            target = item.AssociationTarget.StableId.c_str();
        else
        {
            const std::string application = LegacyEditorApplicationName(item.Pattern);
            target = application.empty() ? LoadStr(IDS_FILEASSOCIATION_NO_LEGACY_EDITOR)
                                         : application.c_str();
        }
    }
    else if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::BuiltIn &&
             item.AssociationCategory == Salamander::FileAssociations::Category::PanelArchive)
        target = LoadStr(IDS_FILEASSOCIATION_ARCHIVE_PANEL_TARGET);
    else if (!item.AssociationTarget.DisplayLabel.empty())
        target = item.AssociationTarget.DisplayLabel.c_str();
    else if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Plugin &&
             !item.AssociationTarget.StableId.empty())
    {
        const int pluginIndex = Plugins.FindByStableId(item.AssociationTarget.StableId.c_str());
        CPluginData* plugin = pluginIndex >= 0 ? Plugins.Get(pluginIndex) : NULL;
        if (plugin != NULL)
        {
            plugin->GetDisplayName(displayName.data(), static_cast<int>(displayName.size()));
            target = displayName.data();
        }
        else
            target = item.AssociationTarget.StableId.c_str();
    }
    else if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomViewer ||
             item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomEditor)
    {
        const Salamander::FileAssociations::CustomHandlerKind kind =
            item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomViewer
                ? Salamander::FileAssociations::CustomHandlerKind::Viewer
                : Salamander::FileAssociations::CustomHandlerKind::Editor;
        const Salamander::FileAssociations::CustomHandler* handler =
            Salamander::FileAssociations::FindCustomHandler(
                kind, item.AssociationTarget.StableId.c_str());
        if (handler != NULL)
            target = handler->Name.c_str();
    }
    (void)archive;
    return std::string(target);
}

std::string CCfgPageFileAssociations::MatrixEditCellText(const MatrixRow& row) const
{
    if (row.Edit >= 0)
    {
        const std::string cellText = MatrixCellText(row.Edit, false);
        if (row.Pattern != "*.*" || (!cellText.empty() && cellText != "-" &&
                                     _stricmp(cellText.c_str(), "legacy-editor") != 0))
            return cellText;
    }
    else if (row.Pattern != "*.*")
        return MatrixCellText(row.Edit, false);

    for (size_t i = 0; i < Rows.size(); ++i)
        if (_stricmp(Rows[i].Pattern.c_str(), "*.*") == 0 &&
            Rows[i].AssociationCategory == Salamander::FileAssociations::Category::Edit)
        {
            const std::string editText = MatrixCellText(static_cast<int>(i), false);
            if (!editText.empty() && editText != "-" &&
                _stricmp(editText.c_str(), "legacy-editor") != 0)
                return editText;
            break;
        }

    const std::string application = LegacyEditorApplicationName(row.Pattern);
    return application.empty() ? std::string(LoadStr(IDS_FILEASSOCIATION_NO_LEGACY_EDITOR))
                               : application;
}

int CCfgPageFileAssociations::MatrixTargetIconIndex(int associationIndex)
{
    if (associationIndex < 0 || associationIndex >= static_cast<int>(Rows.size()) ||
        MatrixImageList == NULL)
        return I_IMAGENONE;

    const Salamander::FileAssociations::Target& target = Rows[associationIndex].AssociationTarget;
    if (target.Kind != Salamander::FileAssociations::TargetKind::Plugin)
        return I_IMAGENONE;

    const bool extensionTarget = IsExtensionViewerLabel(target.DisplayLabel);
    const std::string key = extensionTarget ? "extension:" + target.DisplayLabel
                                            : "plugin:" + target.StableId;
    for (size_t i = 0; i < TargetIcons.size(); ++i)
        if (TargetIcons[i].Key == key)
            return TargetIcons[i].ImageIndex;

    int iconWidth = 0;
    int iconHeight = 0;
    if (!ImageList_GetIconSize(MatrixImageList, &iconWidth, &iconHeight) ||
        iconWidth <= 0 || iconWidth != iconHeight)
        return I_IMAGENONE;

    int imageIndex = -1;
    if (extensionTarget)
    {
        Salamatrix::Extensions::IExtensionsService* service = QueryExtensionService();
        if (service != NULL)
        {
            for (int i = 0; i < service->GetExtensionCount(); ++i)
            {
                Salamatrix::Extensions::ExtensionInfo extension;
                if (!service->GetExtensionInfo(i, &extension))
                    continue;
                const size_t extensionNameLength = strlen(extension.Descriptor.Name);
                if (extensionNameLength == 0 ||
                    _strnicmp(extension.Descriptor.Name, target.DisplayLabel.c_str(), extensionNameLength) != 0 ||
                    (target.DisplayLabel.size() > extensionNameLength &&
                     strncmp(target.DisplayLabel.c_str() + extensionNameLength, " - ", 3) != 0))
                    continue;
                const char* lightPath = extension.Descriptor.IconPath;
                const char* preferredPath = DarkModeIsWindowsDarkSchemeSelected() &&
                                                    extension.Descriptor.IconDarkPath[0] != 0
                                                ? extension.Descriptor.IconDarkPath
                                                : lightPath;
                HBITMAP bitmap = NULL;
                BOOL rendered = preferredPath[0] != 0 &&
                                RenderSVGIconBitmapFromFile(preferredPath, iconWidth, TRUE, &bitmap);
                if (!rendered && preferredPath != lightPath)
                {
                    if (bitmap != NULL)
                        HANDLES(DeleteObject(bitmap));
                    bitmap = NULL;
                    rendered = RenderSVGIconBitmapFromFile(lightPath, iconWidth, TRUE, &bitmap);
                }
                if (rendered && bitmap != NULL)
                    imageIndex = ImageList_Add(MatrixImageList, bitmap, NULL);
                if (bitmap != NULL)
                    HANDLES(DeleteObject(bitmap));
                break;
            }
        }
    }

    if (imageIndex < 0 && !target.StableId.empty())
    {
        const int pluginIndex = Plugins.FindByStableId(target.StableId.c_str());
        CPluginData* plugin = pluginIndex >= 0 ? Plugins.Get(pluginIndex) : NULL;
        if (plugin != NULL && plugin->PluginIcons != NULL && plugin->PluginIconIndex >= 0)
        {
            CIconList* icons = plugin->PluginIcons;
            HICON icon = icons->GetIcon(plugin->PluginIconIndex, TRUE);
            if (icon != NULL)
            {
                imageIndex = ImageList_AddIcon(MatrixImageList, icon);
                HANDLES(DestroyIcon(icon));
            }
        }
    }

    if (imageIndex < 0)
    {
        HICON icon = SalLoadIcon(HInstance, IDI_PLUGIN, iconWidth);
        if (icon != NULL)
        {
            imageIndex = ImageList_AddIcon(MatrixImageList, icon);
            HANDLES(DestroyIcon(icon));
        }
    }
    TargetIcons.push_back({key, imageIndex});
    return imageIndex >= 0 ? imageIndex : I_IMAGENONE;
}

bool CCfgPageFileAssociations::IsExtensionViewerLabel(const std::string& label) const
{
    if (label.empty())
        return false;

    Salamatrix::Extensions::IExtensionsService* service = QueryExtensionService();
    if (service == NULL)
        return false;

    for (int i = 0; i < service->GetExtensionCount(); ++i)
    {
        Salamatrix::Extensions::ExtensionInfo extension;
        if (!service->GetExtensionInfo(i, &extension))
            continue;
        const size_t nameLength = strlen(extension.Descriptor.Name);
        if (nameLength != 0 && _strnicmp(extension.Descriptor.Name, label.c_str(), nameLength) == 0 &&
            (label.size() == nameLength || strncmp(label.c_str() + nameLength, " - ", 3) == 0))
            return true;
    }
    return false;
}

std::string CCfgPageFileAssociations::MatrixConflictDetails(
    const Salamander::FileAssociations::Association& item) const
{
    std::vector<std::string> competingTargets;
    for (size_t i = 0; i < Rows.size(); ++i)
    {
        const Salamander::FileAssociations::Association& candidate = Rows[i];
        if (candidate.Pattern != item.Pattern ||
            candidate.AssociationCategory != item.AssociationCategory ||
            candidate.Operation != item.Operation ||
            candidate.AssociationProvenance != Salamander::FileAssociations::Provenance::Conflict)
            continue;
        std::string target = MatrixCellText(static_cast<int>(i), false);
        if (std::find(competingTargets.begin(), competingTargets.end(), target) !=
            competingTargets.end() && !candidate.AssociationTarget.StableId.empty())
            target += " (" + candidate.AssociationTarget.StableId + ")";
        if (std::find(competingTargets.begin(), competingTargets.end(), target) ==
            competingTargets.end())
            competingTargets.push_back(target);
    }

    if (competingTargets.size() < 2)
        return std::string(LoadStr(IDS_FILEASSOCIATION_STATUS_CONFLICT));

    std::string category = CategoryText(item.AssociationCategory);
    if (item.AssociationCategory == Salamander::FileAssociations::Category::PanelArchive)
    {
        category += " - ";
        category += OperationText(item.Operation);
    }
    std::string targetList;
    const size_t shownTargets = std::min<size_t>(3, competingTargets.size());
    for (size_t i = 0; i < shownTargets; ++i)
    {
        if (!targetList.empty())
            targetList += ", ";
        targetList += competingTargets[i];
    }
    char detail[1024];
    _snprintf(detail, sizeof(detail), LoadStr(IDS_FILEASSOCIATION_CONFLICT_DETAIL),
              item.Pattern.c_str(), category.c_str(), targetList.c_str());
    detail[sizeof(detail) - 1] = 0;
    std::string result(detail);
    if (competingTargets.size() > shownTargets)
    {
        char more[64];
        _snprintf(more, sizeof(more), LoadStr(IDS_FILEASSOCIATION_CONFLICT_MORE),
                  static_cast<unsigned>(competingTargets.size() - shownTargets));
        more[sizeof(more) - 1] = 0;
        result += more;
    }
    return result;
}

LRESULT CALLBACK CCfgPageFileAssociations::ConflictStatusSubclassProc(
    HWND window, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR subclassId,
    DWORD_PTR referenceData)
{
    CCfgPageFileAssociations* page = reinterpret_cast<CCfgPageFileAssociations*>(referenceData);
    if (message == WM_ERASEBKGND && page != NULL && page->StatusConflict)
        return 1;
    if (message == WM_PAINT && page != NULL && page->StatusConflict)
    {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        if (dc != NULL)
        {
            RECT rect;
            GetClientRect(window, &rect);
            HWND parent = ::GetParent(window);
            HBRUSH background = parent != NULL
                                    ? reinterpret_cast<HBRUSH>(SendMessage(parent, WM_CTLCOLORSTATIC,
                                                                          reinterpret_cast<WPARAM>(dc),
                                                                          reinterpret_cast<LPARAM>(window)))
                                    : NULL;
            if (background == NULL)
                background = GetSysColorBrush(COLOR_BTNFACE);
            FillRect(dc, &rect, background);

            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, Configuration.UseWindowsDarkMode
                                 ? RGB(255, 128, 105) : RGB(176, 24, 24));
            HFONT font = reinterpret_cast<HFONT>(SendMessage(window, WM_GETFONT, 0, 0));
            HGDIOBJ oldFont = font != NULL ? SelectObject(dc, font) : NULL;
            const int length = GetWindowTextLength(window);
            std::vector<TCHAR> text(static_cast<size_t>(length) + 1, 0);
            if (!text.empty())
            {
                GetWindowText(window, text.data(), static_cast<int>(text.size()));
                DrawText(dc, text.data(), -1, &rect,
                         DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX | DT_END_ELLIPSIS);
            }
            if (oldFont != NULL)
                SelectObject(dc, oldFont);
        }
        EndPaint(window, &paint);
        return 0;
    }
    if (message == WM_NCDESTROY)
    {
        RemoveWindowSubclass(window, ConflictStatusSubclassProc, subclassId);
        return DefSubclassProc(window, message, wParam, lParam);
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

Salamander::FileAssociations::Provenance
CCfgPageFileAssociations::MatrixStatusProvenance(const MatrixRow& row) const
{
    // The row badge summarizes the whole pattern. User choices and explicit
    // disable overrides take precedence over retained plugin conflict rows.
    Salamander::FileAssociations::Provenance overrideProvenance =
        Salamander::FileAssociations::Provenance::Default;
    for (size_t i = 0; i < Rows.size(); ++i)
    {
        if (Rows[i].Pattern != row.Pattern)
            continue;
        if (Rows[i].AssociationProvenance == Salamander::FileAssociations::Provenance::User)
            return Salamander::FileAssociations::Provenance::User;
        if (Rows[i].AssociationProvenance == Salamander::FileAssociations::Provenance::Disabled)
            overrideProvenance = Salamander::FileAssociations::Provenance::Disabled;
    }
    if (overrideProvenance == Salamander::FileAssociations::Provenance::Disabled)
        return overrideProvenance;
    if (row.Conflict)
        return Salamander::FileAssociations::Provenance::Conflict;

    const int indexes[5] = {row.View, row.AlternateView, row.Edit, row.ListUnpack, row.DeletePack};
    for (int i = 0; i < 5; ++i)
    {
        if (indexes[i] < 0)
            continue;
        const Salamander::FileAssociations::Provenance provenance =
            Rows[indexes[i]].AssociationProvenance;
        return provenance == Salamander::FileAssociations::Provenance::Legacy
            ? Salamander::FileAssociations::Provenance::Default : provenance;
    }
    return Salamander::FileAssociations::Provenance::Default;
}

std::string CCfgPageFileAssociations::MatrixStatusText(const MatrixRow& row) const
{
    return std::string(ProvenanceText(MatrixStatusProvenance(row)));
}

int CCfgPageFileAssociations::MatrixSourceKind(const MatrixRow& row) const
{
    const int indexes[5] = {row.View, row.AlternateView, row.Edit, row.ListUnpack, row.DeletePack};
    for (int i = 0; i < 5; ++i)
        if (indexes[i] >= 0 &&
            (Rows[indexes[i]].SourceProvenance == Salamander::FileAssociations::Provenance::User ||
             Rows[indexes[i]].AssociationProvenance == Salamander::FileAssociations::Provenance::User))
            return 0;

    for (int i = 0; i < 5; ++i)
    {
        if (indexes[i] < 0)
            continue;
        const Salamander::FileAssociations::Association& item = Rows[indexes[i]];
        if (IsExtensionViewerLabel(item.AssociationTarget.DisplayLabel))
            return 2;
        if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Plugin)
            return 1;
        if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::BuiltIn)
            return 3;
        if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Unassigned)
            return 0;
    }
    return 3;
}

std::string CCfgPageFileAssociations::MatrixSourceText(const MatrixRow& row) const
{
    const char* sourceLabels[4] = {LoadStr(IDS_FILEASSOCIATION_USER),
                                   LoadStr(IDS_FILEASSOCIATION_PLUGIN),
                                   LoadStr(IDS_FILEASSOCIATION_EXTENSION),
                                   LoadStr(IDS_FILEASSOCIATION_BUILT_IN)};
    return std::string(sourceLabels[MatrixSourceKind(row)]);
}

void CCfgPageFileAssociations::UpdateCategoryTabs()
{
    const int allButton = IDB_FILEASSOCIATION_TAB_ALL;
    char allLabel[128];
    _snprintf(allLabel, sizeof(allLabel), "%s (%u)", LoadStr(IDS_FILEASSOCIATION_FILTER_ALL),
              static_cast<unsigned>(MatrixRows.size()));
    allLabel[sizeof(allLabel) - 1] = 0;
    SetDlgItemText(HWindow, allButton, allLabel);
    InvalidateRect(GetDlgItem(HWindow, allButton), NULL, TRUE);
    const int buttonIds[4] = {IDB_FILEASSOCIATION_TAB_VIEW, IDB_FILEASSOCIATION_TAB_ALT,
                              IDB_FILEASSOCIATION_TAB_EDIT, IDB_FILEASSOCIATION_TAB_ARCHIVE};
    const Salamander::FileAssociations::Category categories[4] = {
        Salamander::FileAssociations::Category::View,
        Salamander::FileAssociations::Category::AlternateView,
        Salamander::FileAssociations::Category::Edit,
        Salamander::FileAssociations::Category::PanelArchive};
    for (int category = 0; category < 4; ++category)
    {
        size_t count = 0;
        for (size_t row = 0; row < MatrixRows.size(); ++row)
        {
            const MatrixRow& item = MatrixRows[row];
            bool included = false;
            if (category == 0)
                included = item.View >= 0;
            else if (category == 1)
                included = item.AlternateView >= 0;
            else if (category == 2)
                included = item.Edit >= 0;
            else if (FilterCategory == 3 &&
                     FilterArchiveOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack))
                included = item.DeletePack >= 0;
            else if (FilterCategory == 3 &&
                     FilterArchiveOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack))
                included = item.ListUnpack >= 0;
            else
                included = item.ListUnpack >= 0 || item.DeletePack >= 0;
            if (included)
                ++count;
        }
        char label[128];
        _snprintf(label, sizeof(label), "%s (%u)", CategoryText(categories[category]),
                  static_cast<unsigned>(count));
        label[sizeof(label) - 1] = 0;
        SetDlgItemText(HWindow, buttonIds[category], label);
        InvalidateRect(GetDlgItem(HWindow, buttonIds[category]), NULL, TRUE);
    }
    size_t conflictCount = 0;
    for (size_t i = 0; i < MatrixRows.size(); ++i)
        if (MatrixStatusProvenance(MatrixRows[i]) ==
            Salamander::FileAssociations::Provenance::Conflict)
            ++conflictCount;
    char conflictLabel[80];
    _snprintf(conflictLabel, sizeof(conflictLabel), LoadStr(IDS_FILEASSOCIATION_CONFLICTS_COUNT),
              static_cast<unsigned>(conflictCount));
    conflictLabel[sizeof(conflictLabel) - 1] = 0;
    SetDlgItemText(HWindow, IDC_FILEASSOCIATION_FILTER_CONFLICTS, conflictLabel);
    InvalidateRect(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU), NULL, TRUE);
}

bool CCfgPageFileAssociations::MatrixRowVisible(const MatrixRow& row) const
{
    char search[256];
    GetDlgItemText(HWindow, IDE_FILEASSOCIATION_SEARCH, search, sizeof(search));
    if (search[0] != 0)
    {
        const size_t searchLength = strlen(search);
        bool found = false;
        for (size_t i = 0; i + searchLength <= row.Pattern.size(); ++i)
            if (_strnicmp(row.Pattern.c_str() + i, search, searchLength) == 0)
            {
                found = true;
                break;
            }
        if (!found)
            return false;
    }
    if (ConflictsOnly && MatrixStatusProvenance(row) !=
                             Salamander::FileAssociations::Provenance::Conflict)
        return false;
    if (FilterCategory >= 0)
    {
        if (FilterCategory == 3)
        {
            if (row.ListUnpack < 0 && row.DeletePack < 0)
                return false;
            if (FilterArchiveOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack) && row.DeletePack < 0)
                return false;
            if (FilterArchiveOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack) && row.ListUnpack < 0)
                return false;
        }
        else
        {
            const int indexes[3] = {row.View, row.AlternateView, row.Edit};
            if (FilterCategory >= 3 ||
                (indexes[FilterCategory] < 0 &&
                 !(FilterCategory == 2 && row.Pattern == "*.*")))
                return false;
        }
    }
    if (FilterProvenance >= 0)
    {
        bool found = false;
        const int indexes[5] = {row.View, row.AlternateView, row.Edit, row.ListUnpack, row.DeletePack};
        for (int i = 0; i < 5; ++i)
            if (indexes[i] >= 0)
            {
                const Salamander::FileAssociations::Association& item = Rows[indexes[i]];
                const int state = item.AssociationProvenance == Salamander::FileAssociations::Provenance::Legacy
                                      ? static_cast<int>(Salamander::FileAssociations::Provenance::Default)
                                      : static_cast<int>(item.AssociationProvenance);
                if (state == FilterProvenance)
                    found = true;
            }
        if (!found)
            return false;
    }
    if (FilterSource >= 0)
    {
        if (FilterSource != MatrixSourceKind(row))
            return false;
    }
    return true;
}

int CCfgPageFileAssociations::SelectedAssociationIndex(const MatrixRow& row) const
{
    if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::View))
        return row.View;
    if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::AlternateView))
        return row.AlternateView;
    if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::Edit))
        return row.Edit;
    return SelectedOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack)
               ? row.DeletePack
               : row.ListUnpack;
}

void CCfgPageFileAssociations::UpdateActionTabSelection()
{
    int tabIndex = SelectedCategory;
    if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::PanelArchive))
        tabIndex = SelectedOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack)
                       ? 3 : 4;
    const int tabIds[5] = {IDB_FILEASSOCIATION_ACTION_VIEW, IDB_FILEASSOCIATION_ACTION_ALT,
                           IDB_FILEASSOCIATION_ACTION_EDIT, IDB_FILEASSOCIATION_ACTION_PACK,
                           IDB_FILEASSOCIATION_ACTION_UNPACK};
    if (tabIndex < 0 || tabIndex >= 5)
        return;
    for (int i = 0; i < 5; ++i)
        InvalidateRect(GetDlgItem(HWindow, tabIds[i]), NULL, TRUE);
}

void CCfgPageFileAssociations::RebuildMatrix()
{
    MatrixRows.clear();
    for (size_t i = 0; i < Rows.size(); ++i)
    {
        int rowIndex = -1;
        for (size_t j = 0; j < MatrixRows.size(); ++j)
            if (MatrixRows[j].Pattern == Rows[i].Pattern)
                rowIndex = static_cast<int>(j);
        if (rowIndex < 0)
        {
            MatrixRow row;
            row.Pattern = Rows[i].Pattern;
            MatrixRows.push_back(row);
            rowIndex = static_cast<int>(MatrixRows.size()) - 1;
        }

        MatrixRow& row = MatrixRows[rowIndex];
        const Salamander::FileAssociations::Association& item = Rows[i];
        int* slot = NULL;
        if (item.AssociationCategory == Salamander::FileAssociations::Category::View)
            slot = &row.View;
        else if (item.AssociationCategory == Salamander::FileAssociations::Category::AlternateView)
            slot = &row.AlternateView;
        else if (item.AssociationCategory == Salamander::FileAssociations::Category::Edit)
            slot = &row.Edit;
        else if (item.Operation == Salamander::FileAssociations::PanelOperation::DeletePack)
            slot = &row.DeletePack;
        else
            slot = &row.ListUnpack;

        const Salamander::FileAssociations::Provenance provenance = item.AssociationProvenance;
        const int priority = (provenance == Salamander::FileAssociations::Provenance::User ||
                              provenance == Salamander::FileAssociations::Provenance::Disabled) ? 5 :
                             provenance == Salamander::FileAssociations::Provenance::Conflict ? 4 :
                             provenance == Salamander::FileAssociations::Provenance::Legacy ? 2 : 1;
        const int currentPriority = *slot < 0 ? 0 :
                                     (Rows[*slot].AssociationProvenance == Salamander::FileAssociations::Provenance::User ||
                                      Rows[*slot].AssociationProvenance == Salamander::FileAssociations::Provenance::Disabled) ? 5 :
                                     Rows[*slot].AssociationProvenance == Salamander::FileAssociations::Provenance::Conflict ? 4 :
                                     Rows[*slot].AssociationProvenance == Salamander::FileAssociations::Provenance::Legacy ? 2 : 1;
        if (priority > currentPriority)
            *slot = static_cast<int>(i);
    }

    for (size_t rowIndex = 0; rowIndex < MatrixRows.size(); ++rowIndex)
    {
        MatrixRow& row = MatrixRows[rowIndex];
        for (size_t i = 0; i < Rows.size() && !row.Conflict; ++i)
        {
            const Salamander::FileAssociations::Association& conflict = Rows[i];
            if (conflict.Pattern != row.Pattern ||
                conflict.AssociationProvenance != Salamander::FileAssociations::Provenance::Conflict)
                continue;

            bool overridden = false;
            for (size_t j = 0; j < Rows.size(); ++j)
            {
                const Salamander::FileAssociations::Association& overrideItem = Rows[j];
                if (overrideItem.Pattern == conflict.Pattern &&
                    overrideItem.AssociationCategory == conflict.AssociationCategory &&
                    overrideItem.Operation == conflict.Operation &&
                    (overrideItem.AssociationProvenance == Salamander::FileAssociations::Provenance::User ||
                     overrideItem.AssociationProvenance == Salamander::FileAssociations::Provenance::Disabled))
                {
                    overridden = true;
                    break;
                }
            }
            if (!overridden)
                row.Conflict = true;
        }
    }

    std::stable_sort(MatrixRows.begin(), MatrixRows.end(), [this](const MatrixRow& left, const MatrixRow& right) {
        std::string leftText;
        std::string rightText;
        switch (SortColumn)
        {
        case 0: leftText = left.Pattern; rightText = right.Pattern; break;
        case 1: leftText = MatrixCellText(left.View, false); rightText = MatrixCellText(right.View, false); break;
        case 2: leftText = MatrixCellText(left.AlternateView, false); rightText = MatrixCellText(right.AlternateView, false); break;
        case 3: leftText = MatrixEditCellText(left); rightText = MatrixEditCellText(right); break;
        case 4: leftText = MatrixCellText(left.DeletePack, true); rightText = MatrixCellText(right.DeletePack, true); break;
        case 5: leftText = MatrixCellText(left.ListUnpack, true); rightText = MatrixCellText(right.ListUnpack, true); break;
        case 6: leftText = MatrixStatusText(left); rightText = MatrixStatusText(right); break;
        case 7: leftText = MatrixSourceText(left); rightText = MatrixSourceText(right); break;
        }
        const int comparison = _stricmp(leftText.c_str(), rightText.c_str());
        return SortAscending ? comparison < 0 : comparison > 0;
    });
}

void CCfgPageFileAssociations::PopulateTargetKindChoices()
{
    Updating = TRUE;
    HWND combo = GetDlgItem(HWindow, IDC_FILEASSOCIATION_TARGETKIND);
    SendMessage(combo, CB_RESETCONTENT, 0, 0);
    const int choices[] = {
        static_cast<int>(Salamander::FileAssociations::TargetKind::BuiltIn),
        static_cast<int>(Salamander::FileAssociations::TargetKind::Plugin),
        FileAssociationTargetExtensionsChoice,
        static_cast<int>(SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::Edit)
                             ? Salamander::FileAssociations::TargetKind::CustomEditor
                             : Salamander::FileAssociations::TargetKind::CustomViewer),
        static_cast<int>(Salamander::FileAssociations::TargetKind::Unassigned)};
    const bool customAllowed =
        SelectedCategory != static_cast<int>(Salamander::FileAssociations::Category::PanelArchive);
    for (size_t i = 0; i < _countof(choices); ++i)
    {
        if (!customAllowed &&
            (choices[i] == static_cast<int>(Salamander::FileAssociations::TargetKind::CustomViewer) ||
             choices[i] == static_cast<int>(Salamander::FileAssociations::TargetKind::CustomEditor)))
            continue;
        const int choice = choices[i];
        const char* label = choice == FileAssociationTargetExtensionsChoice
                                ? LoadStr(IDS_FILEASSOCIATION_EXTENSIONS)
                                : TargetText(static_cast<Salamander::FileAssociations::TargetKind>(choice));
        const int index = static_cast<int>(SendMessage(combo, CB_ADDSTRING, 0, (LPARAM)label));
        SendMessage(combo, CB_SETITEMDATA, index, choice);
    }
    Updating = FALSE;
}

void CCfgPageFileAssociations::PopulateTargetCatalog()
{
    Updating = TRUE;
    HWND catalog = GetDlgItem(HWindow, IDC_FILEASSOCIATION_TARGETCATALOG);
    SendMessage(catalog, CB_RESETCONTENT, 0, 0);
    TargetCatalog.clear();

    const int selectedTargetItem = static_cast<int>(SendDlgItemMessage(
        HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETITEMDATA,
        SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETCURSEL, 0, 0), 0));
    const bool extensionsChoice = selectedTargetItem == FileAssociationTargetExtensionsChoice;
    const Salamander::FileAssociations::TargetKind kind = extensionsChoice
        ? Salamander::FileAssociations::TargetKind::Plugin
        : static_cast<Salamander::FileAssociations::TargetKind>(selectedTargetItem);
    if (kind == Salamander::FileAssociations::TargetKind::BuiltIn)
    {
        if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::Edit))
        {
            const std::string pattern = Selected >= 0 && Selected < static_cast<int>(Rows.size())
                                            ? Rows[Selected].Pattern : std::string();
            const std::string application = LegacyEditorApplicationName(pattern);
            const std::string displayName = application.empty()
                ? std::string(LoadStr(IDS_FILEASSOCIATION_NO_LEGACY_EDITOR)) : application;
            TargetCatalog.push_back({"legacy-editor", displayName, kind});
        }
        else if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::PanelArchive))
            TargetCatalog.push_back({"legacy", LoadStr(IDS_FILEASSOCIATION_ARCHIVE_PANEL_TARGET), kind});
        else
            TargetCatalog.push_back({"internal", LoadStr(IDS_FILEASSOCIATION_INTERNAL_VIEWER), kind});
    }
    else if (extensionsChoice)
    {
        if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::View) ||
            SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::AlternateView))
        {
            for (int pluginIndex = 0; pluginIndex < Plugins.GetCount(); ++pluginIndex)
            {
                CPluginData* plugin = Plugins.Get(pluginIndex);
                if (plugin == NULL || !plugin->SupportViewer || plugin->GetStableId()[0] == 0)
                    continue;
                for (size_t labelIndex = 0; labelIndex < plugin->ViewerLabels.size(); ++labelIndex)
                {
                    const std::string& label = plugin->ViewerLabels[labelIndex];
                    if (IsExtensionViewerLabel(label))
                        TargetCatalog.push_back({plugin->GetStableId(), label, kind, label});
                }
            }
        }
    }
    else if (kind == Salamander::FileAssociations::TargetKind::Plugin)
    {
        for (int i = 0; i < Plugins.GetCount(); ++i)
        {
            CPluginData* plugin = Plugins.Get(i);
            if (plugin == NULL || plugin->GetStableId()[0] == 0)
                continue;
            if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::PanelArchive) &&
                SelectedOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack) &&
                !plugin->SupportPanelView)
                continue;
            if (SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::PanelArchive) &&
                SelectedOperation == static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack) &&
                !plugin->SupportPanelEdit)
                continue;
            if (SelectedCategory != static_cast<int>(Salamander::FileAssociations::Category::PanelArchive) &&
                !plugin->SupportViewer)
                continue;
            std::vector<char> displayName(1024);
            plugin->GetDisplayName(displayName.data(), static_cast<int>(displayName.size()));
            bool extensionHost = false;
            for (size_t labelIndex = 0; labelIndex < plugin->ViewerLabels.size(); ++labelIndex)
                if (IsExtensionViewerLabel(plugin->ViewerLabels[labelIndex]))
                    extensionHost = true;
            if (!extensionHost)
                TargetCatalog.push_back({plugin->GetStableId(), displayName.data(), kind});
        }
    }
    else if (kind == Salamander::FileAssociations::TargetKind::CustomViewer ||
             kind == Salamander::FileAssociations::TargetKind::CustomEditor)
    {
        const Salamander::FileAssociations::CustomHandlerKind handlerKind =
            kind == Salamander::FileAssociations::TargetKind::CustomViewer
                ? Salamander::FileAssociations::CustomHandlerKind::Viewer
                : Salamander::FileAssociations::CustomHandlerKind::Editor;
        const std::vector<Salamander::FileAssociations::CustomHandler>& handlers =
            Salamander::FileAssociations::GetCustomHandlers(handlerKind);
        for (size_t i = 0; i < handlers.size(); ++i)
            TargetCatalog.push_back({handlers[i].Id, handlers[i].Name, kind, handlers[i].Name});
    }
    else
        TargetCatalog.push_back({"", LoadStr(IDS_FILEASSOCIATION_UNASSIGNED_TARGET), kind});

    if (TargetCatalog.empty())
        TargetCatalog.push_back({"", LoadStr(IDS_FILEASSOCIATION_NO_TARGETS), kind});

    for (size_t i = 0; i < TargetCatalog.size(); ++i)
    {
        int item = static_cast<int>(SendMessage(catalog, CB_ADDSTRING, 0,
                                                (LPARAM)TargetCatalog[i].DisplayName.c_str()));
        SendMessage(catalog, CB_SETITEMDATA, item, static_cast<LPARAM>(i));
    }
    SendMessage(catalog, CB_SETCURSEL, TargetCatalog.empty() ? -1 : 0, 0);
    Updating = FALSE;
}

void CCfgPageFileAssociations::LoadSelectedControls()
{
    Updating = TRUE;
    const int selectedCount = ListView_GetSelectedCount(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS));
    if (Selected < 0 || Selected >= static_cast<int>(Rows.size()))
    {
        if (SelectedCategory != static_cast<int>(Salamander::FileAssociations::Category::PanelArchive))
            SelectedOperation = static_cast<int>(Salamander::FileAssociations::PanelOperation::NotApplicable);
        UpdateActionTabSelection();
        SetDlgItemText(HWindow, IDB_FILEASSOCIATION_ADD, LoadStr(IDS_FILEASSOCIATION_ADD_SHORT));
        const std::string pattern = SelectedMatrixRow >= 0 &&
                                    SelectedMatrixRow < static_cast<int>(MatrixRows.size())
                                        ? MatrixRows[SelectedMatrixRow].Pattern : std::string();
        if (pattern.empty())
            SetDlgItemText(HWindow, IDC_STATIC_1, LoadStr(IDS_FILEASSOCIATION_DETAILS));
        else
        {
            char detailTitle[256];
            _snprintf(detailTitle, sizeof(detailTitle), "%s: %s",
                      LoadStr(IDS_FILEASSOCIATION_DETAILS), pattern.c_str());
            detailTitle[sizeof(detailTitle) - 1] = 0;
            SetDlgItemText(HWindow, IDC_STATIC_1, detailTitle);
        }
        PostMessage(HWindow, WM_SIZE, SIZE_RESTORED, 0);
        SetDlgItemText(HWindow, IDE_FILEASSOCIATION_PATTERN, pattern.c_str());
        EnableWindow(GetDlgItem(HWindow, IDE_FILEASSOCIATION_PATTERN), TRUE);
        PopulateTargetKindChoices();
        SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_SETCURSEL, 0, 0);
        PopulateTargetCatalog();
        SetStatus(LoadStr(IDS_FILEASSOCIATION_GUIDANCE));
        Updating = FALSE;
        return;
    }

    const Salamander::FileAssociations::Association& item = Rows[Selected];
    SetDlgItemText(HWindow, IDB_FILEASSOCIATION_ADD, LoadStr(IDS_FILEASSOCIATION_ADD_SHORT));
    PostMessage(HWindow, WM_SIZE, SIZE_RESTORED, 0);
    char detailTitle[256];
    if (selectedCount > 1)
        _snprintf(detailTitle, sizeof(detailTitle), LoadStr(IDS_FILEASSOCIATION_MULTISELECT),
                  static_cast<unsigned>(selectedCount));
    else
        _snprintf(detailTitle, sizeof(detailTitle), "%s: %s", LoadStr(IDS_FILEASSOCIATION_DETAILS),
                  item.Pattern.c_str());
    detailTitle[sizeof(detailTitle) - 1] = 0;
    SetDlgItemText(HWindow, IDC_STATIC_1, detailTitle);
    // The action is selected by the matrix cell or the action tab. Keep that
    // selection authoritative; deriving it from the row's default association
    // would silently switch a clicked non-View action back to View.
    UpdateActionTabSelection();
    SetDlgItemText(HWindow, IDE_FILEASSOCIATION_PATTERN,
                   selectedCount > 1 ? detailTitle : item.Pattern.c_str());
    EnableWindow(GetDlgItem(HWindow, IDE_FILEASSOCIATION_PATTERN), selectedCount <= 1);
    PopulateTargetKindChoices();
    const int targetChoice = item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Plugin &&
                             IsExtensionViewerLabel(item.AssociationTarget.DisplayLabel)
                                 ? FileAssociationTargetExtensionsChoice
                                 : static_cast<int>(item.AssociationTarget.Kind);
    const int targetChoiceCount = static_cast<int>(SendDlgItemMessage(
        HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETCOUNT, 0, 0));
    for (int i = 0; i < targetChoiceCount; ++i)
        if ((int)SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETITEMDATA, i, 0) == targetChoice)
            SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_SETCURSEL, i, 0);
    PopulateTargetCatalog();
    int fallbackCatalogIndex = -1;
    int matchingCatalogIndex = -1;
    for (size_t i = 0; i < TargetCatalog.size(); ++i)
        if (TargetCatalog[i].StableId == item.AssociationTarget.StableId &&
            TargetCatalog[i].Kind == item.AssociationTarget.Kind)
        {
            if (fallbackCatalogIndex < 0)
                fallbackCatalogIndex = static_cast<int>(i);
            if (TargetCatalog[i].DisplayLabel == item.AssociationTarget.DisplayLabel)
            {
                matchingCatalogIndex = static_cast<int>(i);
                break;
            }
        }
    const int selectedCatalogIndex = matchingCatalogIndex >= 0
                                         ? matchingCatalogIndex : fallbackCatalogIndex;
    SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_SETCURSEL, -1, 0);
    if (selectedCatalogIndex >= 0)
    {
        const int catalogCount = static_cast<int>(SendDlgItemMessage(
            HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETCOUNT, 0, 0));
        for (int comboIndex = 0; comboIndex < catalogCount; ++comboIndex)
            if (static_cast<int>(SendDlgItemMessage(
                    HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETITEMDATA,
                    comboIndex, 0)) == selectedCatalogIndex)
            {
                SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETCATALOG,
                                   CB_SETCURSEL, comboIndex, 0);
                break;
            }
    }
    const Salamander::FileAssociations::Association* conflictItem = NULL;
    if (selectedCount <= 1)
    {
        for (size_t i = 0; i < Rows.size(); ++i)
        {
            if (Rows[i].Pattern != item.Pattern ||
                Rows[i].AssociationCategory != item.AssociationCategory ||
                Rows[i].Operation != item.Operation ||
                Rows[i].AssociationProvenance != Salamander::FileAssociations::Provenance::Conflict)
                continue;
            bool overridden = false;
            for (size_t j = 0; j < Rows.size(); ++j)
                if (Rows[j].Pattern == Rows[i].Pattern &&
                    Rows[j].AssociationCategory == Rows[i].AssociationCategory &&
                    Rows[j].Operation == Rows[i].Operation &&
                    (Rows[j].AssociationProvenance == Salamander::FileAssociations::Provenance::User ||
                     Rows[j].AssociationProvenance == Salamander::FileAssociations::Provenance::Disabled))
                {
                    overridden = true;
                    break;
                }
            if (!overridden)
            {
                conflictItem = &Rows[i];
                break;
            }
        }
    }
    if (conflictItem != NULL)
    {
        const std::string details = MatrixConflictDetails(*conflictItem);
        SetStatus(details.c_str(), TRUE);
    }
    else
        SetStatus(LoadStr(IDS_FILEASSOCIATION_GUIDANCE));
    Updating = FALSE;
}

void CCfgPageFileAssociations::RefreshList()
{
    Updating = TRUE;
    RebuildMatrix();
    UpdateCategoryTabs();
    if (ListView_GetSelectedCount(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS)) <= 1 &&
        Selected >= 0 && Selected < static_cast<int>(Rows.size()))
    {
        SelectedMatrixRow = -1;
        for (size_t i = 0; i < MatrixRows.size(); ++i)
            if (MatrixRows[i].Pattern == Rows[Selected].Pattern)
            {
                SelectedMatrixRow = static_cast<int>(i);
                break;
            }
    }
    HWND list = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
    ListView_SetItemState(list, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
    ListView_DeleteAllItems(list);
    size_t visibleCount = 0;
    size_t visibleConflicts = 0;
    for (size_t i = 0; i < MatrixRows.size(); ++i)
    {
        if (!MatrixRowVisible(MatrixRows[i]))
            continue;
        ++visibleCount;
        if (MatrixStatusProvenance(MatrixRows[i]) ==
            Salamander::FileAssociations::Provenance::Conflict)
            ++visibleConflicts;
        const MatrixRow& row = MatrixRows[i];
        LVITEM item;
        ZeroMemory(&item, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM | LVIF_IMAGE;
        item.iImage = I_IMAGENONE;
        item.iItem = ListView_GetItemCount(list);
        item.pszText = const_cast<char*>(row.Pattern.c_str());
        item.lParam = static_cast<LPARAM>(i);
        const int listIndex = ListView_InsertItem(list, &item);
        if (listIndex >= 0)
        {
            const std::string view = MatrixCellText(row.View, false);
            const std::string alternateView = MatrixCellText(row.AlternateView, false);
            const std::string edit = MatrixEditCellText(row);
            const std::string pack = MatrixCellText(row.DeletePack, true);
            const std::string unpack = MatrixCellText(row.ListUnpack, true);
            const std::string status = MatrixStatusText(row);
            ListView_SetItemText(list, listIndex, 1, const_cast<char*>(view.c_str()));
            ListView_SetItemText(list, listIndex, 2, const_cast<char*>(alternateView.c_str()));
            ListView_SetItemText(list, listIndex, 3, const_cast<char*>(edit.c_str()));
            ListView_SetItemText(list, listIndex, 4, const_cast<char*>(pack.c_str()));
            ListView_SetItemText(list, listIndex, 5, const_cast<char*>(unpack.c_str()));
            ListView_SetItemText(list, listIndex, 6, const_cast<char*>(status.c_str()));
            const std::string source = MatrixSourceText(row);
            ListView_SetItemText(list, listIndex, 7, const_cast<char*>(source.c_str()));
            const int associationIndexes[5] = {row.View, row.AlternateView, row.Edit,
                                                row.DeletePack, row.ListUnpack};
            for (int subItem = 1; subItem <= 5; ++subItem)
            {
                LVITEM imageItem;
                ZeroMemory(&imageItem, sizeof(imageItem));
                imageItem.mask = LVIF_IMAGE;
                imageItem.iItem = listIndex;
                imageItem.iSubItem = subItem;
                imageItem.iImage = MatrixTargetIconIndex(associationIndexes[subItem - 1]);
                ListView_SetItem(list, &imageItem);
            }
        }
    }
    char summary[160];
    _snprintf(summary, sizeof(summary), LoadStr(IDS_FILEASSOCIATION_LEGEND),
              static_cast<unsigned>(visibleCount), static_cast<unsigned>(MatrixRows.size()),
              static_cast<unsigned>(visibleConflicts));
    summary[sizeof(summary) - 1] = 0;
    SetDlgItemText(HWindow, IDC_FILEASSOCIATION_LEGEND, summary);
    if (SelectedMatrixRow >= 0)
    {
        for (int i = 0; i < ListView_GetItemCount(list); ++i)
        {
            LVITEM item;
            ZeroMemory(&item, sizeof(item));
            item.mask = LVIF_PARAM;
            item.iItem = i;
            if (ListView_GetItem(list, &item) && item.lParam == SelectedMatrixRow)
            {
                ListView_SetItemState(list, i, LVIS_SELECTED | LVIS_FOCUSED,
                                      LVIS_SELECTED | LVIS_FOCUSED);
                ListView_EnsureVisible(list, i, FALSE);
                break;
            }
        }
    }
    Updating = FALSE;
    LoadSelectedControls();
    InvalidateRect(list, NULL, FALSE);
}

BOOL CCfgPageFileAssociations::ReadControls(
    Salamander::FileAssociations::Association& item, std::string* error,
    const std::string* fallbackPattern, BOOL readPatternControl)
{
    const std::string originalPattern = item.Pattern;
    const Salamander::FileAssociations::Category originalCategory = item.AssociationCategory;
    const Salamander::FileAssociations::PanelOperation originalOperation = item.Operation;
    const Salamander::FileAssociations::Target originalTarget = item.AssociationTarget;
    const auto isBlankPattern = [](const std::string& value) -> bool
    {
        return value.find_first_not_of(" \t\r\n") == std::string::npos;
    };
    const Salamander::FileAssociations::TargetKind previousTargetKind = item.AssociationTarget.Kind;
    const std::string previousStableId = item.AssociationTarget.StableId;
    std::vector<char> pattern(1024);
    HWND matrix = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
    if (!readPatternControl)
    {
        if (fallbackPattern != NULL && !isBlankPattern(*fallbackPattern))
            item.Pattern = *fallbackPattern;
    }
    else if (ListView_GetSelectedCount(matrix) > 1)
    {
        // The pattern editor shows a multi-select summary. The association to
        // carry through Apply must come from the focused matrix row instead.
        if (isBlankPattern(item.Pattern) && fallbackPattern != NULL &&
            !isBlankPattern(*fallbackPattern))
            item.Pattern = *fallbackPattern;
        if (isBlankPattern(item.Pattern))
        {
            int matrixRow = ListView_GetNextItem(matrix, -1, LVNI_FOCUSED);
            LVITEM focusedItem;
            ZeroMemory(&focusedItem, sizeof(focusedItem));
            focusedItem.mask = LVIF_PARAM;
            focusedItem.iItem = matrixRow;
            if (matrixRow >= 0 && ListView_GetItem(matrix, &focusedItem) &&
                focusedItem.lParam >= 0 &&
                focusedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                item.Pattern = MatrixRows[focusedItem.lParam].Pattern;

            if (isBlankPattern(item.Pattern) && SelectedMatrixRow >= 0 &&
                SelectedMatrixRow < static_cast<int>(MatrixRows.size()))
                item.Pattern = MatrixRows[SelectedMatrixRow].Pattern;

            if (isBlankPattern(item.Pattern))
            {
                for (int row = 0; row < ListView_GetItemCount(matrix); ++row)
                {
                    if ((ListView_GetItemState(matrix, row, LVIS_SELECTED) & LVIS_SELECTED) == 0)
                        continue;
                    LVITEM selectedItem;
                    ZeroMemory(&selectedItem, sizeof(selectedItem));
                    selectedItem.mask = LVIF_PARAM;
                    selectedItem.iItem = row;
                    if (ListView_GetItem(matrix, &selectedItem) && selectedItem.lParam >= 0 &&
                        selectedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                    {
                        item.Pattern = MatrixRows[selectedItem.lParam].Pattern;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        GetDlgItemText(HWindow, IDE_FILEASSOCIATION_PATTERN, pattern.data(),
                       static_cast<int>(pattern.size()));
        item.Pattern = pattern.data();
        if (isBlankPattern(item.Pattern) && fallbackPattern != NULL &&
            !isBlankPattern(*fallbackPattern))
            item.Pattern = *fallbackPattern;
        if (isBlankPattern(item.Pattern))
            item.Pattern = originalPattern;
        if (isBlankPattern(item.Pattern) && SelectedMatrixRow >= 0 &&
            SelectedMatrixRow < static_cast<int>(MatrixRows.size()))
            item.Pattern = MatrixRows[SelectedMatrixRow].Pattern;
        if (isBlankPattern(item.Pattern))
        {
            int selectedRow = ListView_GetNextItem(matrix, -1, LVNI_SELECTED);
            LVITEM selectedItem;
            ZeroMemory(&selectedItem, sizeof(selectedItem));
            selectedItem.mask = LVIF_PARAM;
            selectedItem.iItem = selectedRow;
            if (selectedRow >= 0 && ListView_GetItem(matrix, &selectedItem) &&
                selectedItem.lParam >= 0 &&
                selectedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                item.Pattern = MatrixRows[selectedItem.lParam].Pattern;
        }
    }
    item.AssociationCategory = static_cast<Salamander::FileAssociations::Category>(SelectedCategory);
    item.Operation = static_cast<Salamander::FileAssociations::PanelOperation>(SelectedOperation);
    const int selectedTargetItem = static_cast<int>(SendDlgItemMessage(
        HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETITEMDATA,
        SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETCURSEL, 0, 0), 0));
    const int catalogSelection = static_cast<int>(SendDlgItemMessage(
        HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETCURSEL, 0, 0));
    int catalogItem = catalogSelection >= 0
        ? static_cast<int>(SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETCATALOG,
                                              CB_GETITEMDATA, catalogSelection, 0))
        : -1;
    bool catalogItemValid = catalogItem >= 0 &&
                            catalogItem < static_cast<int>(TargetCatalog.size());
    std::vector<char> selectedTargetName(1024, 0);
    if (catalogSelection >= 0)
        SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETLBTEXT,
                           catalogSelection, reinterpret_cast<LPARAM>(selectedTargetName.data()));
    if (catalogItemValid && TargetCatalog[catalogItem].DisplayName != selectedTargetName.data())
    {
        catalogItem = -1;
        catalogItemValid = false;
    }
    if (!catalogItemValid && selectedTargetName[0] != 0)
    {
        int matchingCatalogItem = -1;
        bool ambiguousDisplayName = false;
        for (size_t i = 0; i < TargetCatalog.size(); ++i)
            if (TargetCatalog[i].DisplayName == selectedTargetName.data())
            {
                if (matchingCatalogItem >= 0)
                {
                    ambiguousDisplayName = true;
                    break;
                }
                matchingCatalogItem = static_cast<int>(i);
            }
        if (!ambiguousDisplayName)
            catalogItem = matchingCatalogItem;
        catalogItemValid = catalogItem >= 0 &&
                           catalogItem < static_cast<int>(TargetCatalog.size());
    }
    if (catalogSelection >= 0 && !catalogItemValid)
    {
        if (error != NULL)
            *error = selectedTargetItem == FileAssociationTargetExtensionsChoice
                ? LoadStr(IDS_FILEASSOCIATION_SELECT_EXTENSION)
                : selectedTargetItem == static_cast<int>(Salamander::FileAssociations::TargetKind::Plugin)
                    ? LoadStr(IDS_FILEASSOCIATION_SELECT_PLUGIN)
                    : LoadStr(IDS_FILEASSOCIATION_NO_TARGETS);
        return FALSE;
    }
    const Salamander::FileAssociations::TargetKind requestedKind =
        selectedTargetItem == FileAssociationTargetExtensionsChoice
            ? Salamander::FileAssociations::TargetKind::Plugin
            : static_cast<Salamander::FileAssociations::TargetKind>(selectedTargetItem);
    item.AssociationTarget.Kind = catalogItemValid
        ? TargetCatalog[catalogItem].Kind : requestedKind;
    if (catalogItemValid)
    {
        item.AssociationTarget.StableId = TargetCatalog[catalogItem].StableId;
        item.AssociationTarget.DisplayLabel = TargetCatalog[catalogItem].DisplayLabel;
    }
    else if (previousTargetKind == item.AssociationTarget.Kind &&
             (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Plugin ||
              item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomViewer ||
              item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomEditor) &&
             !previousStableId.empty())
    {
        item.AssociationTarget.StableId = previousStableId;
        item.AssociationTarget.DisplayLabel.clear();
    }
    else
    {
        item.AssociationTarget.StableId.clear();
        item.AssociationTarget.DisplayLabel.clear();
    }
    if (item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::Plugin &&
        item.AssociationTarget.StableId.empty())
    {
        if (error != NULL)
            *error = LoadStr(IDS_FILEASSOCIATION_SELECT_PLUGIN);
        return FALSE;
    }
    if (selectedTargetItem == FileAssociationTargetExtensionsChoice &&
        item.AssociationTarget.DisplayLabel.empty())
    {
        if (error != NULL)
            *error = LoadStr(IDS_FILEASSOCIATION_SELECT_EXTENSION);
        return FALSE;
    }
    if ((item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomViewer ||
         item.AssociationTarget.Kind == Salamander::FileAssociations::TargetKind::CustomEditor) &&
        item.AssociationTarget.StableId.empty())
    {
        if (error != NULL)
            *error = LoadStr(IDS_FILEASSOCIATION_NO_TARGETS);
        return FALSE;
    }
    if (isBlankPattern(item.Pattern))
    {
        if (error != NULL)
            *error = LoadStr(IDS_FILEASSOCIATION_PATTERN_EMPTY);
        return FALSE;
    }

    const bool associationChanged = item.Pattern != originalPattern ||
        item.AssociationCategory != originalCategory || item.Operation != originalOperation ||
        item.AssociationTarget.Kind != originalTarget.Kind ||
        item.AssociationTarget.StableId != originalTarget.StableId ||
        item.AssociationTarget.DisplayLabel != originalTarget.DisplayLabel;
    if (associationChanged)
    {
        if (item.AssociationTarget.Kind != Salamander::FileAssociations::TargetKind::Unassigned)
        {
            item.AssociationProvenance = Salamander::FileAssociations::Provenance::User;
            item.SourceProvenance = Salamander::FileAssociations::Provenance::User;
        }
    }
    return TRUE;
}

BOOL CCfgPageFileAssociations::BuildCandidate(
    Salamander::FileAssociations::CFileAssociationModel& candidate,
    std::string* error)
{
    std::vector<Salamander::FileAssociations::Association> editedRows = Rows;
    if (ListView_GetSelectedCount(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS)) <= 1 &&
        Selected >= 0 && Selected < static_cast<int>(Rows.size()))
    {
        Salamander::FileAssociations::Association item = editedRows[Selected];
        const std::string fallbackPattern = item.Pattern;
        if (!ReadControls(item, error, &fallbackPattern))
            return FALSE;
        editedRows[Selected] = item;
    }

    if (!candidate.ReplaceAssociations(editedRows, error))
        return FALSE;
    Rows.swap(editedRows);
    return TRUE;
}

void CCfgPageFileAssociations::Transfer(CTransferInfo& ti)
{
    if (ti.Type != ttDataToWindow)
    {
        Salamander::FileAssociations::CFileAssociationModel candidate;
        std::string error;
        // The active page was already validated by CTreePropHolderDlg before it
        // transfers the pages. Keep transfer based on the validated row model;
        // rereading the controls here can reject a valid OK after an action-tab
        // change and leave the Configuration window open after other pages saved.
        if (!candidate.ReplaceAssociations(Rows, &error))
        {
            SetStatus(error.c_str());
            ti.ErrorOn(IDC_FILEASSOCIATION_STATUS);
            return;
        }

        if (!Salamander::FileAssociations::ReplaceCanonicalAssociationsForConfiguration(
                candidate, &error))
        {
            SetStatus(error.c_str());
            // Runtime projection failures are represented as a successful
            // model replacement with a blocked projection state. A FALSE
            // result therefore means the candidate itself was rejected.
            ti.ErrorOn(IDC_FILEASSOCIATION_STATUS);
        }
        return;
    }

    Salamander::FileAssociations::CFileAssociationModel model;
    std::string error;
    if (!Salamander::FileAssociations::EnsureCanonicalAssociationsMaterializedForConfiguration(&error))
    {
        Rows.clear();
        Selected = -1;
        SetStatus(error.c_str());
        return;
    }
    if (!Salamander::FileAssociations::CopyCanonicalAssociationsForConfiguration(&model, &error))
    {
        Rows.clear();
        Selected = -1;
        SetStatus(error.c_str());
        return;
    }
    Rows = model.Associations();
    Selected = -1;
    SelectedCategory = static_cast<int>(Salamander::FileAssociations::Category::View);
    SelectedOperation = static_cast<int>(Salamander::FileAssociations::PanelOperation::NotApplicable);
    RebuildMatrix();
    SelectedMatrixRow = MatrixRows.empty() ? -1 : 0;
    if (SelectedMatrixRow >= 0)
    {
        const MatrixRow& firstRow = MatrixRows[SelectedMatrixRow];
        if (firstRow.View >= 0)
            Selected = firstRow.View;
        else if (firstRow.AlternateView >= 0)
        {
            Selected = firstRow.AlternateView;
            SelectedCategory = static_cast<int>(Salamander::FileAssociations::Category::AlternateView);
        }
        else if (firstRow.Edit >= 0)
        {
            Selected = firstRow.Edit;
            SelectedCategory = static_cast<int>(Salamander::FileAssociations::Category::Edit);
        }
        else if (firstRow.DeletePack >= 0)
        {
            Selected = firstRow.DeletePack;
            SelectedCategory = static_cast<int>(Salamander::FileAssociations::Category::PanelArchive);
            SelectedOperation = static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack);
        }
        else if (firstRow.ListUnpack >= 0)
        {
            Selected = firstRow.ListUnpack;
            SelectedCategory = static_cast<int>(Salamander::FileAssociations::Category::PanelArchive);
            SelectedOperation = static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack);
        }
    }
    RefreshList();
}

void CCfgPageFileAssociations::Validate(CTransferInfo& ti)
{
    std::string error;
    if (ListView_GetSelectedCount(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS)) <= 1 &&
        Selected >= 0 && Selected < static_cast<int>(Rows.size()))
    {
        Salamander::FileAssociations::Association item = Rows[Selected];
        const std::string fallbackPattern = item.Pattern;
        if (!ReadControls(item, &error, &fallbackPattern))
        {
            SetStatus(error.c_str());
            ti.ErrorOn(IDE_FILEASSOCIATION_PATTERN);
            return;
        }
        std::string normalizedPattern;
        if (!Salamander::FileAssociations::CFileAssociationModel::NormalizePattern(
                item.Pattern.c_str(), &normalizedPattern, &error))
        {
            SetStatus(error.c_str());
            ti.ErrorOn(IDE_FILEASSOCIATION_PATTERN);
            return;
        }
        item.Pattern = normalizedPattern;
        Rows[Selected] = item;
        RefreshList();
    }
    SetStatus(LoadStr(IDS_FILEASSOCIATION_STATUS_READY));
}

void CCfgPageFileAssociations::PaintMatrix(HDC hdc)
{
    HWND list = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
    RECT client;
    if (hdc == NULL || list == NULL || !GetClientRect(list, &client))
        return;

    RECT body = client;
    HWND header = ListView_GetHeader(list);
    RECT headerRect;
    if (header != NULL && GetWindowRect(header, &headerRect))
    {
        MapWindowPoints(NULL, list, reinterpret_cast<POINT*>(&headerRect), 2);
        body.top = max(body.top, min(body.bottom, headerRect.bottom));
    }
    if (body.top >= body.bottom || body.right <= body.left)
        return;

    HDC buffer = CreateCompatibleDC(hdc);
    HBITMAP bitmap = CreateCompatibleBitmap(hdc, client.right - client.left,
                                            client.bottom - client.top);
    if (buffer == NULL || bitmap == NULL)
    {
        if (bitmap != NULL) DeleteObject(bitmap);
        if (buffer != NULL) DeleteDC(buffer);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(buffer, bitmap);

    const bool dark = Configuration.UseWindowsDarkMode != FALSE;
    const COLORREF backgroundColor = dark ? RGB(56, 56, 56) : GetSysColor(COLOR_WINDOW);
    const COLORREF textColor = dark ? RGB(255, 255, 255) : GetSysColor(COLOR_WINDOWTEXT);
    HBRUSH background = CreateSolidBrush(backgroundColor);
    if (background == NULL)
    {
        SelectObject(buffer, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(buffer);
        return;
    }

    const int savedDc = SaveDC(buffer);
    if (savedDc == 0)
    {
        DeleteObject(background);
        SelectObject(buffer, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(buffer);
        return;
    }

    IntersectClipRect(buffer, body.left, body.top, body.right, body.bottom);
    FillRect(buffer, &body, background);
    const HFONT font = reinterpret_cast<HFONT>(SendMessage(list, WM_GETFONT, 0, 0));
    if (font != NULL)
        SelectObject(buffer, font);
    SetBkMode(buffer, TRANSPARENT);

    const int count = ListView_GetItemCount(list);
    const int topIndex = count > 0 ? ListView_GetTopIndex(list) : 0;
    const int pageCount = max(1, ListView_GetCountPerPage(list));
    const int lastIndex = min(count - 1, topIndex + pageCount);
    for (int rowIndex = topIndex; rowIndex <= lastIndex; ++rowIndex)
    {
        LVITEM item;
        ZeroMemory(&item, sizeof(item));
        item.mask = LVIF_PARAM;
        item.iItem = rowIndex;
        if (!ListView_GetItem(list, &item) || item.lParam < 0 ||
            item.lParam >= static_cast<LPARAM>(MatrixRows.size()))
            continue;

        RECT rowRect;
        if (!ListView_GetItemRect(list, rowIndex, &rowRect, LVIR_BOUNDS) ||
            rowRect.top >= client.bottom || rowRect.bottom <= client.top)
            continue;

        const MatrixRow& row = MatrixRows[item.lParam];
        const bool selected = (ListView_GetItemState(list, rowIndex, LVIS_SELECTED) & LVIS_SELECTED) != 0;
        const COLORREF rowColor = selected ? GetSysColor(COLOR_HIGHLIGHT) : backgroundColor;
        SetTextColor(buffer, selected ? GetSysColor(COLOR_HIGHLIGHTTEXT) : textColor);

        for (int column = 0; column < 8; ++column)
        {
            RECT cell;
            if (!ListView_GetSubItemRect(list, rowIndex, column, LVIR_BOUNDS, &cell))
                continue;
            RECT content = cell;
            InflateRect(&content, -1, -1);
            HBRUSH cellBrush = CreateSolidBrush(rowColor);
            if (cellBrush != NULL)
            {
                FillRect(buffer, &content, cellBrush);
                DeleteObject(cellBrush);
            }

            if (column == 6)
            {
                const Salamander::FileAssociations::Provenance state = MatrixStatusProvenance(row);
                char text[128] = {};
                ListView_GetItemText(list, rowIndex, column, text, _countof(text));
                COLORREF badgeColor = dark ? RGB(106, 80, 170) : RGB(225, 215, 250);
                switch (state)
                {
                case Salamander::FileAssociations::Provenance::User:
                    badgeColor = dark ? RGB(32, 120, 55) : RGB(205, 238, 215); break;
                case Salamander::FileAssociations::Provenance::Disabled:
                    badgeColor = dark ? RGB(115, 115, 115) : RGB(225, 225, 225); break;
                case Salamander::FileAssociations::Provenance::Conflict:
                    badgeColor = dark ? RGB(190, 64, 58) : RGB(250, 210, 205); break;
                default: break;
                }
                SIZE textSize = {0, 0};
                GetTextExtentPoint32(buffer, text, static_cast<int>(strlen(text)), &textSize);
                const int pillHeight = max(1, min(content.bottom - content.top - 2, 16));
                const int pillWidth = max(1, min(content.right - content.left - 6, textSize.cx + 16));
                RECT pill = {content.left + 3,
                             content.top + (content.bottom - content.top - pillHeight) / 2,
                             content.left + 3 + pillWidth,
                             content.top + (content.bottom - content.top - pillHeight) / 2 + pillHeight};
                HBRUSH pillBrush = CreateSolidBrush(badgeColor);
                HPEN pillPen = CreatePen(PS_SOLID, 1, badgeColor);
                if (pillBrush != NULL && pillPen != NULL)
                {
                    const int badgeDc = SaveDC(buffer);
                    if (badgeDc != 0)
                    {
                        SelectObject(buffer, pillBrush);
                        SelectObject(buffer, pillPen);
                        RoundRect(buffer, pill.left, pill.top, pill.right, pill.bottom, pillHeight, pillHeight);
                        SetBkMode(buffer, TRANSPARENT);
                        SetBkColor(buffer, badgeColor);
                        SetTextColor(buffer, dark ? RGB(255, 255, 255) : RGB(25, 25, 25));
                        DrawText(buffer, text, -1, &pill,
                                 DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                        RestoreDC(buffer, badgeDc);
                    }
                }
                if (pillBrush != NULL) DeleteObject(pillBrush);
                if (pillPen != NULL) DeleteObject(pillPen);
                continue;
            }

            RECT textRect = content;
            textRect.left += 4;
            LVITEM imageItem;
            ZeroMemory(&imageItem, sizeof(imageItem));
            imageItem.mask = LVIF_IMAGE;
            imageItem.iItem = rowIndex;
            imageItem.iSubItem = column;
            if (column > 0 && MatrixImageList != NULL &&
                ListView_GetItem(list, &imageItem) && imageItem.iImage >= 0)
            {
                int iconWidth = 0;
                int iconHeight = 0;
                ImageList_GetIconSize(MatrixImageList, &iconWidth, &iconHeight);
                ImageList_Draw(MatrixImageList, imageItem.iImage, buffer, content.left + 4,
                               content.top + max(0, (content.bottom - content.top - iconHeight) / 2),
                               ILD_TRANSPARENT);
                textRect.left += iconWidth + 8;
            }
            char cellText[1024] = {};
            ListView_GetItemText(list, rowIndex, column, cellText, _countof(cellText));
            SetBkMode(buffer, TRANSPARENT);
            SetBkColor(buffer, rowColor);
            DrawText(buffer, cellText, -1, &textRect,
                     DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }

    HPEN gridPen = CreatePen(PS_SOLID, 1, dark ? RGB(92, 92, 92) : GetSysColor(COLOR_3DSHADOW));
    if (gridPen != NULL)
    {
        const int gridDc = SaveDC(buffer);
        if (gridDc != 0)
        {
            SelectObject(buffer, gridPen);
            const int visibleCount = count > topIndex ? min(count - topIndex, pageCount + 1) : 0;
            RECT firstRow = {};
            int rowHeight = 0;
            if (visibleCount > 0 && ListView_GetItemRect(list, topIndex, &firstRow, LVIR_BOUNDS))
                rowHeight = firstRow.bottom - firstRow.top;
            for (int row = 0; row < visibleCount; ++row)
            {
                RECT rowRect;
                if (ListView_GetItemRect(list, topIndex + row, &rowRect, LVIR_BOUNDS) &&
                    rowRect.bottom >= body.top && rowRect.top < body.bottom)
                {
                    MoveToEx(buffer, body.left, rowRect.bottom - 1, NULL);
                    LineTo(buffer, body.right, rowRect.bottom - 1);
                }
            }
            if (rowHeight > 0 && visibleCount > 0)
            {
                RECT lastRow;
                if (ListView_GetItemRect(list, topIndex + visibleCount - 1, &lastRow, LVIR_BOUNDS))
                    for (int y = lastRow.bottom + rowHeight - 1; y < body.bottom; y += rowHeight)
                    {
                        MoveToEx(buffer, body.left, y, NULL);
                        LineTo(buffer, body.right, y);
                    }
            }
            RECT columnRect;
            for (int column = 0; column < 8; ++column)
                if (visibleCount > 0 && ListView_GetSubItemRect(list, topIndex, column, LVIR_BOUNDS, &columnRect))
                {
                    MoveToEx(buffer, columnRect.right - 1, body.top, NULL);
                    LineTo(buffer, columnRect.right - 1, body.bottom);
                }
            RestoreDC(buffer, gridDc);
        }
        DeleteObject(gridPen);
    }

    RestoreDC(buffer, savedDc);
    BitBlt(hdc, body.left, body.top, body.right - body.left, body.bottom - body.top,
           buffer, body.left, body.top, SRCCOPY);
    DeleteObject(background);
    SelectObject(buffer, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(buffer);
}

LRESULT CALLBACK CCfgPageFileAssociations::MatrixListSubclassProc(
    HWND window, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR subclassId,
    DWORD_PTR referenceData)
{
    if (message == WM_ERASEBKGND)
        return 1;
    if (message == WM_PAINT && referenceData != 0)
    {
        CCfgPageFileAssociations* page = reinterpret_cast<CCfgPageFileAssociations*>(referenceData);
        PAINTSTRUCT paint;
        HDC hdc = BeginPaint(window, &paint);
        if (hdc != NULL)
            page->PaintMatrix(hdc);
        EndPaint(window, &paint);
        return 0;
    }
    else if (message == WM_NCDESTROY)
    {
        RemoveWindowSubclass(window, MatrixListSubclassProc, subclassId);
        return DefSubclassProc(window, message, wParam, lParam);
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

INT_PTR CCfgPageFileAssociations::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_APP_FILEASSOCIATION_SELECTMATRIXCELL:
    {
        const int subItem = static_cast<int>(wParam);
        const int matrixRow = static_cast<int>(lParam);
        if (subItem < 1 || subItem > 5 || matrixRow < 0 ||
            matrixRow >= static_cast<int>(MatrixRows.size()))
            return TRUE;

        SelectedMatrixRow = matrixRow;
        SelectedCategory = subItem <= 3
                               ? subItem - 1
                               : static_cast<int>(Salamander::FileAssociations::Category::PanelArchive);
        SelectedOperation = subItem == 4
                                ? static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack)
                                : static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack);
        Selected = SelectedAssociationIndex(MatrixRows[matrixRow]);
        if (Selected >= 0)
            LoadSelectedControls();
        else
        {
            UpdateActionTabSelection();
            Updating = TRUE;
            const auto selectComboData = [this](int controlId, int value)
            {
                const int count = static_cast<int>(SendDlgItemMessage(HWindow, controlId, CB_GETCOUNT, 0, 0));
                for (int i = 0; i < count; ++i)
                    if (static_cast<int>(SendDlgItemMessage(HWindow, controlId, CB_GETITEMDATA, i, 0)) == value)
                    {
                        SendDlgItemMessage(HWindow, controlId, CB_SETCURSEL, i, 0);
                        break;
                    }
            };
            SetDlgItemText(HWindow, IDE_FILEASSOCIATION_PATTERN, MatrixRows[matrixRow].Pattern.c_str());
            PopulateTargetKindChoices();
            selectComboData(IDC_FILEASSOCIATION_TARGETKIND,
                            static_cast<int>(Salamander::FileAssociations::TargetKind::Unassigned));
            PopulateTargetCatalog();
            Updating = FALSE;
        }
        PostMessage(HWindow, WM_SIZE, SIZE_RESTORED, 0);
        return TRUE;
    }
    case WM_SHOWWINDOW:
        if (wParam != 0 && HWindow != NULL)
        {
            RefreshList();
            const int selectedKindIndex = static_cast<int>(SendDlgItemMessage(
                HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETCURSEL, 0, 0));
            if (selectedKindIndex >= 0)
            {
                const int selectedKind = static_cast<int>(SendDlgItemMessage(
                    HWindow, IDC_FILEASSOCIATION_TARGETKIND, CB_GETITEMDATA,
                    selectedKindIndex, 0));
                if (selectedKind == static_cast<int>(Salamander::FileAssociations::TargetKind::CustomViewer) ||
                    selectedKind == static_cast<int>(Salamander::FileAssociations::TargetKind::CustomEditor))
                {
                    std::string selectedId;
                    const int selectedCatalogIndex = static_cast<int>(SendDlgItemMessage(
                        HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETCURSEL, 0, 0));
                    const int selectedCatalogItem = selectedCatalogIndex >= 0
                        ? static_cast<int>(SendDlgItemMessage(
                              HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETITEMDATA,
                              selectedCatalogIndex, 0))
                        : -1;
                    if (selectedCatalogItem >= 0 &&
                        selectedCatalogItem < static_cast<int>(TargetCatalog.size()))
                        selectedId = TargetCatalog[selectedCatalogItem].StableId;
                    PopulateTargetCatalog();
                    for (size_t i = 0; i < TargetCatalog.size(); ++i)
                        if (TargetCatalog[i].StableId == selectedId)
                        {
                            const int catalogCount = static_cast<int>(SendDlgItemMessage(
                                HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETCOUNT, 0, 0));
                            for (int comboIndex = 0; comboIndex < catalogCount; ++comboIndex)
                                if (static_cast<int>(SendDlgItemMessage(
                                        HWindow, IDC_FILEASSOCIATION_TARGETCATALOG, CB_GETITEMDATA,
                                        comboIndex, 0)) == static_cast<int>(i))
                                {
                                    SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_TARGETCATALOG,
                                                       CB_SETCURSEL, comboIndex, 0);
                                    break;
                                }
                            break;
                        }
                }
            }
        }
        break;
    case WM_INITDIALOG:
    {
        HWND list = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
        SetWindowSubclass(list, MatrixListSubclassProc, 1, reinterpret_cast<DWORD_PTR>(this));
        const int tabIds[5] = {IDB_FILEASSOCIATION_TAB_ALL, IDB_FILEASSOCIATION_TAB_VIEW,
                               IDB_FILEASSOCIATION_TAB_ALT, IDB_FILEASSOCIATION_TAB_EDIT,
                               IDB_FILEASSOCIATION_TAB_ARCHIVE};
        for (int i = 0; i < 5; ++i)
            SetWindowLongPtr(GetDlgItem(HWindow, tabIds[i]), GWL_STYLE,
                             GetWindowLongPtr(GetDlgItem(HWindow, tabIds[i]), GWL_STYLE) | BS_OWNERDRAW);
        SetWindowLongPtr(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU), GWL_STYLE,
                         GetWindowLongPtr(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU), GWL_STYLE) | BS_OWNERDRAW);
        ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES |
                                                LVS_EX_DOUBLEBUFFER | LVS_EX_SUBITEMIMAGES);
        const int iconSize = GetIconSizeForSystemDPI(ICONSIZE_16);
        MatrixImageList = ImageList_Create(iconSize, iconSize, ILC_COLOR32 | ILC_MASK, 8, 8);
        if (MatrixImageList != NULL)
        {
            ImageList_SetBkColor(MatrixImageList, Configuration.UseWindowsDarkMode
                                                       ? RGB(56, 56, 56)
                                                       : GetSysColor(COLOR_WINDOW));
            ListView_SetImageList(list, MatrixImageList, LVSIL_SMALL);
        }
        DarkModeUpdateListViewColors(list);
        ListView_SetBkColor(list, Configuration.UseWindowsDarkMode ? RGB(56, 56, 56) : GetSysColor(COLOR_WINDOW));
        ListView_SetTextBkColor(list, Configuration.UseWindowsDarkMode ? RGB(56, 56, 56) : GetSysColor(COLOR_WINDOW));
        ListView_SetTextColor(list, Configuration.UseWindowsDarkMode ? RGB(255, 255, 255) : GetSysColor(COLOR_WINDOWTEXT));
    const int columnTextIds[8] = {
            IDS_FILEASSOCIATION_PATTERN,
            IDS_FILEASSOCIATION_VIEW,
            IDS_FILEASSOCIATION_ALTERNATE_VIEW,
            IDS_FILEASSOCIATION_EDIT,
        IDS_FILEASSOCIATION_PANEL_ARCHIVE,
        IDS_FILEASSOCIATION_PANEL_ARCHIVE,
        IDS_FILEASSOCIATION_STATUS,
        IDS_FILEASSOCIATION_SOURCE};
        const int columnWidths[8] = {110, 95, 95, 70, 115, 115, 75, 70};
        for (int i = 0; i < 8; ++i)
        {
            LVCOLUMN column;
            ZeroMemory(&column, sizeof(column));
            column.mask = LVCF_TEXT | LVCF_WIDTH;
            std::string archiveColumn;
            if (i == 4 || i == 5)
            {
                archiveColumn = LoadStr(IDS_FILEASSOCIATION_PANEL_ARCHIVE);
                archiveColumn += " - ";
                std::string operationLabel(LoadStr(i == 4 ? IDS_TBTT_PACK : IDS_TBTT_UNPACK));
                const size_t shortcut = operationLabel.find('\t');
                if (shortcut != std::string::npos)
                    operationLabel.erase(shortcut);
                archiveColumn += operationLabel;
                column.pszText = const_cast<char*>(archiveColumn.c_str());
            }
            else
                column.pszText = LoadStr(columnTextIds[i]);
            column.cx = WinLibDPIFromLogical(HWindow, columnWidths[i]);
            ListView_InsertColumn(list, i, &column);
        }
        SetDlgItemText(HWindow, IDC_STATIC_1, LoadStr(IDS_FILEASSOCIATION_DETAILS));
        SetDlgItemText(HWindow, IDC_STATIC_2, LoadStr(IDS_FILEASSOCIATION_DETAILS));
        SetDlgItemText(HWindow, IDC_STATIC_3, LoadStr(IDS_FILEASSOCIATION_PATTERN));
        SetDlgItemText(HWindow, IDC_STATIC_4, LoadStr(IDS_FILEASSOCIATION_CATEGORY));
        SetDlgItemText(HWindow, IDC_STATIC_6, LoadStr(IDS_FILEASSOCIATION_TARGET));
        SetDlgItemText(HWindow, IDC_STATIC_7, LoadStr(IDS_FILEASSOCIATION_TARGET_ID));
        const int actionTabIds[5] = {IDB_FILEASSOCIATION_ACTION_VIEW, IDB_FILEASSOCIATION_ACTION_ALT,
                                     IDB_FILEASSOCIATION_ACTION_EDIT, IDB_FILEASSOCIATION_ACTION_PACK,
                                     IDB_FILEASSOCIATION_ACTION_UNPACK};
        const int actionCategories[5] = {
            static_cast<int>(Salamander::FileAssociations::Category::View),
            static_cast<int>(Salamander::FileAssociations::Category::AlternateView),
            static_cast<int>(Salamander::FileAssociations::Category::Edit),
            static_cast<int>(Salamander::FileAssociations::Category::PanelArchive),
            static_cast<int>(Salamander::FileAssociations::Category::PanelArchive)};
        const int actionOperations[5] = {
            static_cast<int>(Salamander::FileAssociations::PanelOperation::NotApplicable),
            static_cast<int>(Salamander::FileAssociations::PanelOperation::NotApplicable),
            static_cast<int>(Salamander::FileAssociations::PanelOperation::NotApplicable),
            static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack),
            static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack)};
        for (int i = 0; i < 5; ++i)
        {
            std::string tabText = CategoryText(
                static_cast<Salamander::FileAssociations::Category>(actionCategories[i]));
            if (i >= 3)
            {
                std::string operationText(LoadStr(i == 3 ? IDS_TBTT_PACK : IDS_TBTT_UNPACK));
                const size_t shortcut = operationText.find('\t');
                if (shortcut != std::string::npos)
                    operationText.erase(shortcut);
                tabText += " - ";
                tabText += operationText;
            }
            SetDlgItemText(HWindow, actionTabIds[i], tabText.c_str());
            SetWindowLongPtr(GetDlgItem(HWindow, actionTabIds[i]), GWL_STYLE,
                             GetWindowLongPtr(GetDlgItem(HWindow, actionTabIds[i]), GWL_STYLE) | BS_OWNERDRAW);
        }
        SelectedCategory = actionCategories[0];
        SelectedOperation = actionOperations[0];
        UpdateActionTabSelection();
        SetDlgItemText(HWindow, IDC_FILEASSOCIATION_FILTER_CONFLICTS,
                       LoadStr(IDS_FILEASSOCIATION_FILTER_CONFLICTS));
        HWND status = GetDlgItem(HWindow, IDC_FILEASSOCIATION_STATUS);
        if (status != NULL)
            SetWindowSubclass(status, ConflictStatusSubclassProc,
                              0x46415354, reinterpret_cast<DWORD_PTR>(this));
        SetDlgItemText(HWindow, IDC_FILEASSOCIATION_LEGEND, LoadStr(IDS_FILEASSOCIATION_LEGEND));
        SetDlgItemText(HWindow, IDB_FILEASSOCIATION_DELETE, LoadStr(IDS_FILEASSOCIATION_DELETE));
        SetDlgItemText(HWindow, IDB_FILEASSOCIATION_RESET, LoadStr(IDS_FILEASSOCIATION_RESET));
        SetDlgItemText(HWindow, IDB_FILEASSOCIATION_UNASSIGNED,
                       LoadStr(IDS_FILEASSOCIATION_UNASSIGNED));
        SetDlgItemText(HWindow, IDB_FILEASSOCIATION_ADD, LoadStr(IDS_FILEASSOCIATION_ADD_SHORT));
        SetDlgItemText(HWindow, IDB_FILEASSOCIATION_APPLY, LoadStr(IDS_FILEASSOCIATION_APPLY));
        SetDlgItemText(HWindow, IDC_FILEASSOCIATION_HELP, LoadStr(IDS_BUTTON_HELP));
        FilterCategory = -1;
        wchar_t searchCue[256];
        searchCue[0] = L'\0';
        MultiByteToWideChar(CP_ACP, 0, LoadStr(IDS_FILEASSOCIATION_SEARCH), -1,
                            searchCue, _countof(searchCue));
        SendMessageW(GetDlgItem(HWindow, IDE_FILEASSOCIATION_SEARCH), EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(searchCue));
        HWND stateFilter = GetDlgItem(HWindow, IDC_FILEASSOCIATION_FILTER_PROVENANCE);
        LRESULT filterIndex = SendMessage(stateFilter, CB_ADDSTRING, 0,
                                          (LPARAM)LoadStr(IDS_FILEASSOCIATION_FILTER_STATES));
        SendMessage(stateFilter, CB_SETITEMDATA, filterIndex, -1);
        const int states[4] = {
            static_cast<int>(Salamander::FileAssociations::Provenance::Default),
            static_cast<int>(Salamander::FileAssociations::Provenance::User),
            static_cast<int>(Salamander::FileAssociations::Provenance::Conflict),
            static_cast<int>(Salamander::FileAssociations::Provenance::Disabled)};
        const int stateTextIds[4] = {IDS_FILEASSOCIATION_DEFAULT, IDS_FILEASSOCIATION_USER_DEFINED,
                                     IDS_FILEASSOCIATION_CONFLICT, IDS_FILEASSOCIATION_DISABLED};
        for (int i = 0; i < 4; ++i)
        {
            filterIndex = SendMessage(stateFilter, CB_ADDSTRING, 0, (LPARAM)LoadStr(stateTextIds[i]));
            SendMessage(stateFilter, CB_SETITEMDATA, filterIndex, states[i]);
        }
        SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_PROVENANCE, CB_SETCURSEL, 0, 0);
        HWND sourceFilter = GetDlgItem(HWindow, IDC_FILEASSOCIATION_FILTER_SOURCE);
        filterIndex = SendMessage(sourceFilter, CB_ADDSTRING, 0,
                                  (LPARAM)LoadStr(IDS_FILEASSOCIATION_FILTER_SOURCES));
        SendMessage(sourceFilter, CB_SETITEMDATA, filterIndex, -1);
        const int sourceTextIds[4] = {IDS_FILEASSOCIATION_USER, IDS_FILEASSOCIATION_PLUGIN,
                                      IDS_FILEASSOCIATION_EXTENSION, IDS_FILEASSOCIATION_BUILT_IN};
        for (int i = 0; i < 4; ++i)
        {
            filterIndex = SendMessage(sourceFilter, CB_ADDSTRING, 0, (LPARAM)LoadStr(sourceTextIds[i]));
            SendMessage(sourceFilter, CB_SETITEMDATA, filterIndex, i);
        }
        SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_SOURCE, CB_SETCURSEL, 0, 0);
        PopulateTargetKindChoices();
        PopulateTargetCatalog();
        RECT clientRect;
        GetClientRect(HWindow, &clientRect);
        SendMessage(HWindow, WM_SIZE, SIZE_RESTORED,
                    MAKELPARAM(clientRect.right - clientRect.left, clientRect.bottom - clientRect.top));
        UpdateWindow(HWindow);
        UpdateCategoryTabs();
        break;
    }

    case WM_SIZE:
    {
        // CPropSheetPage applies its generic elastic anchors from the dialog
        // template. Run the association-specific layout after those anchors,
        // otherwise they move the detail controls and the last tab/button back
        // to their template positions on every resize.
        const INT_PTR baseResult = CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
        if (HWindow != NULL && wParam != SIZE_MINIMIZED)
        {
            RECT clientRect;
            GetClientRect(HWindow, &clientRect);
            const int width = WinLibDPIToLogical(HWindow, max(0, clientRect.right - clientRect.left));
            const int height = WinLibDPIToLogical(HWindow, max(0, clientRect.bottom - clientRect.top));
            const int left = 4;
            const int right = max(left + 1, width - 4);
            const bool compact = width < 620;
            const int listTop = compact ? 86 : 62;
            const int actionHeight = 20;
            const int buttonTop = max(listTop + 80, height - actionHeight - 6);
            const int detailBottom = buttonTop - 10;
            const int detailHeight = 152;
            const int detailTop = max(listTop + 44, detailBottom - detailHeight);
            const int listBottom = max(listTop + 44, detailTop - 22);
            const int filterTop = 30;
            const int secondFilterTop = 58;
            const int filterHeight = 20;
            char addLabel[80];
            GetDlgItemText(HWindow, IDB_FILEASSOCIATION_ADD, addLabel, sizeof(addLabel));
            const int addWidth = min(max(132, static_cast<int>(strlen(addLabel)) * 7 + 24), max(132, width / 3));

            const int buttonIds[4] = {IDB_FILEASSOCIATION_DELETE, IDB_FILEASSOCIATION_RESET,
                                      IDB_FILEASSOCIATION_UNASSIGNED, IDC_FILEASSOCIATION_HELP};
            const int gap = 5;
            const int usableWidth = max(4, right - left);
            const int searchWidth = compact ? max(120, usableWidth - 2 * 88 - 2 * gap)
                                            : max(120, usableWidth - 3 * 92 - addWidth - 4 * gap);
            const int searchLeft = left;
            const int provenanceLeft = searchLeft + searchWidth + gap;
            const int sourceLeft = provenanceLeft + 88 + gap;
            const int conflictLeft = compact ? left : sourceLeft + 88 + gap;
            const int addLeft = right - addWidth;
            const int actionTabLeft = 78;
            const int actionTabGap = 3;
            const int actionTabWidth = max(1, (right - 8 - actionTabLeft - 4 * actionTabGap) / 5);

            struct ControlLayout
            {
                int id;
                int left;
                int top;
                int right;
                int bottom;
            };
            const ControlLayout controls[] = {
                {IDE_FILEASSOCIATION_SEARCH, searchLeft, filterTop, provenanceLeft - gap, filterTop + filterHeight},
                {IDC_FILEASSOCIATION_FILTER_PROVENANCE, provenanceLeft, filterTop, provenanceLeft + 88, filterTop + filterHeight},
                {IDC_FILEASSOCIATION_FILTER_SOURCE, sourceLeft, filterTop, sourceLeft + 88, filterTop + filterHeight},
                {IDC_FILEASSOCIATION_FILTER_CONFLICTS, conflictLeft, compact ? secondFilterTop : filterTop,
                 compact ? addLeft - gap : conflictLeft + 90,
                 (compact ? secondFilterTop : filterTop) + filterHeight},
                {IDB_FILEASSOCIATION_ADD, addLeft, compact ? secondFilterTop : filterTop,
                 right, (compact ? secondFilterTop : filterTop) + filterHeight},
                {IDL_FILEASSOCIATIONS, 4, listTop, right, listBottom},
                {IDC_FILEASSOCIATION_LEGEND, 4, listBottom + 2, right, detailTop - 2},
                {IDC_STATIC_2, 4, detailTop, right, detailBottom},
                {IDC_STATIC_1, 12, detailTop + 2, right - 8, detailTop + 17},
                {IDC_STATIC_3, 10, detailTop + 23, 58, detailTop + 38},
                {IDE_FILEASSOCIATION_PATTERN, 62, detailTop + 20, right - 8, detailTop + 38},
                {IDC_STATIC_4, 10, detailTop + 51, 70, detailTop + 69},
                {IDB_FILEASSOCIATION_ACTION_VIEW, actionTabLeft, detailTop + 50,
                 actionTabLeft + actionTabWidth, detailTop + 70},
                {IDB_FILEASSOCIATION_ACTION_ALT, actionTabLeft + actionTabWidth + actionTabGap,
                 detailTop + 50, actionTabLeft + 2 * actionTabWidth + actionTabGap, detailTop + 70},
                {IDB_FILEASSOCIATION_ACTION_EDIT, actionTabLeft + 2 * (actionTabWidth + actionTabGap),
                 detailTop + 50, actionTabLeft + 3 * actionTabWidth + 2 * actionTabGap, detailTop + 70},
                {IDB_FILEASSOCIATION_ACTION_PACK, actionTabLeft + 3 * (actionTabWidth + actionTabGap),
                 detailTop + 50, actionTabLeft + 4 * actionTabWidth + 3 * actionTabGap, detailTop + 70},
                {IDB_FILEASSOCIATION_ACTION_UNPACK, actionTabLeft + 4 * (actionTabWidth + actionTabGap),
                 detailTop + 50, right - 8, detailTop + 70},
                {IDC_STATIC_6, 18, detailTop + 78, 82, detailTop + 93},
                {IDC_FILEASSOCIATION_TARGETKIND, 88, detailTop + 75, right - 16, detailTop + 93},
                {IDC_STATIC_7, 18, detailTop + 103, 82, detailTop + 118},
                {IDC_FILEASSOCIATION_TARGETCATALOG, 88, detailTop + 100, right - 16, detailTop + 118},
                {IDC_FILEASSOCIATION_STATUS, 18, detailTop + 126, right - 92, detailBottom - 8},
                {IDB_FILEASSOCIATION_APPLY, right - 86, detailTop + 124, right - 16, detailBottom - 8},
                {0, 0, 0, 0, 0}};
            for (size_t i = 0; i < sizeof(controls) / sizeof(controls[0]); ++i)
            {
                const ControlLayout& control = controls[i];
                if (control.id == 0)
                    continue;
                MoveWindow(GetDlgItem(HWindow, control.id),
                           WinLibDPIFromLogical(HWindow, control.left),
                           WinLibDPIFromLogical(HWindow, control.top),
                           WinLibDPIFromLogical(HWindow, max(0, control.right - control.left)),
                            WinLibDPIFromLogical(HWindow, max(0, control.bottom - control.top)), TRUE);
            }
            const int tabIds[5] = {IDB_FILEASSOCIATION_TAB_ALL, IDB_FILEASSOCIATION_TAB_VIEW,
                                   IDB_FILEASSOCIATION_TAB_ALT, IDB_FILEASSOCIATION_TAB_EDIT,
                                   IDB_FILEASSOCIATION_TAB_ARCHIVE};
            const int tabGap = 4;
            const int tabWidth = max(1, (usableWidth - 4 * tabGap) / 5);
            for (int i = 0; i < 5; ++i)
            {
                const int tabLeft = 4 + i * (tabWidth + tabGap);
                const int tabRight = i == 4 ? right : tabLeft + tabWidth;
                MoveWindow(GetDlgItem(HWindow, tabIds[i]),
                           WinLibDPIFromLogical(HWindow, tabLeft),
                           WinLibDPIFromLogical(HWindow, 3),
                           WinLibDPIFromLogical(HWindow, tabRight - tabLeft),
                           WinLibDPIFromLogical(HWindow, 24), TRUE);
            }
            const int archiveArrowWidth = min(22, max(16, tabWidth / 4));
            const int archiveTabLeft = 4 + 4 * (tabWidth + tabGap);
            MoveWindow(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE),
                       WinLibDPIFromLogical(HWindow, archiveTabLeft),
                       WinLibDPIFromLogical(HWindow, 3),
                       WinLibDPIFromLogical(HWindow, max(1, right - archiveArrowWidth - archiveTabLeft)),
                       WinLibDPIFromLogical(HWindow, 24), TRUE);
            MoveWindow(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU),
                       WinLibDPIFromLogical(HWindow, right - archiveArrowWidth),
                       WinLibDPIFromLogical(HWindow, 3),
                       WinLibDPIFromLogical(HWindow, archiveArrowWidth),
                       WinLibDPIFromLogical(HWindow, 24), TRUE);
            const int buttonGap = 5;
            const int buttonWidth = max(1, (usableWidth - 3 * buttonGap) / 4);
            for (int i = 0; i < 4; ++i)
            {
                const int buttonLeft = left + i * (buttonWidth + buttonGap);
                const int buttonRight = i == 3 ? right : buttonLeft + buttonWidth;
                MoveWindow(GetDlgItem(HWindow, buttonIds[i]),
                           WinLibDPIFromLogical(HWindow, buttonLeft),
                           WinLibDPIFromLogical(HWindow, buttonTop),
                           WinLibDPIFromLogical(HWindow, buttonRight - buttonLeft),
                           WinLibDPIFromLogical(HWindow, actionHeight), TRUE);
            }

            HWND detailCaption = GetDlgItem(HWindow, IDC_STATIC_1);
            char captionText[256] = {};
            GetDlgItemText(HWindow, IDC_STATIC_1, captionText, _countof(captionText));
            HDC captionDc = GetDC(HWindow);
            if (detailCaption != NULL && captionDc != NULL)
            {
                const HFONT captionFont = reinterpret_cast<HFONT>(SendMessage(detailCaption, WM_GETFONT, 0, 0));
                const int savedCaptionDc = SaveDC(captionDc);
                if (savedCaptionDc != 0)
                {
                    if (captionFont != NULL)
                        SelectObject(captionDc, captionFont);
                    SIZE captionSize = {0, 0};
                    GetTextExtentPoint32(captionDc, captionText,
                                        static_cast<int>(strlen(captionText)), &captionSize);
                    RECT captionRect;
                    if (GetWindowRect(detailCaption, &captionRect))
                    {
                        MapWindowPoints(NULL, HWindow, reinterpret_cast<POINT*>(&captionRect), 2);
                        const int padding = WinLibDPIFromLogical(HWindow, 8);
                        RECT pageClient;
                        GetClientRect(HWindow, &pageClient);
                        const int captionWidth = min(captionSize.cx + padding,
                                                     max(0, pageClient.right - captionRect.left));
                        MoveWindow(detailCaption, captionRect.left, captionRect.top, captionWidth,
                                   captionRect.bottom - captionRect.top, TRUE);
                    }
                    RestoreDC(captionDc, savedCaptionDc);
                }
            }
            if (captionDc != NULL)
                ReleaseDC(HWindow, captionDc);
        }
        HWND list = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
        const bool dark = Configuration.UseWindowsDarkMode != FALSE;
        const COLORREF background = dark ? RGB(56, 56, 56) : GetSysColor(COLOR_WINDOW);
        ListView_SetBkColor(list, background);
        ListView_SetTextBkColor(list, background);
        ListView_SetTextColor(list, dark ? RGB(255, 255, 255) : GetSysColor(COLOR_WINDOWTEXT));
        if (MatrixImageList != NULL)
            ImageList_SetBkColor(MatrixImageList, background);
        return baseResult;
    }

    case WM_DRAWITEM:
        if (wParam == IDB_FILEASSOCIATION_TAB_ALL || wParam == IDB_FILEASSOCIATION_TAB_VIEW ||
            wParam == IDB_FILEASSOCIATION_TAB_ALT ||
            wParam == IDB_FILEASSOCIATION_TAB_EDIT || wParam == IDB_FILEASSOCIATION_TAB_ARCHIVE ||
            wParam == IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU ||
            (wParam >= IDB_FILEASSOCIATION_ACTION_VIEW && wParam <= IDB_FILEASSOCIATION_ACTION_UNPACK))
        {
            DRAWITEMSTRUCT* item = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            const bool actionTab = wParam >= IDB_FILEASSOCIATION_ACTION_VIEW &&
                                   wParam <= IDB_FILEASSOCIATION_ACTION_UNPACK;
            const int tabIndex = actionTab
                                     ? static_cast<int>(wParam) - IDB_FILEASSOCIATION_ACTION_VIEW
                                     : wParam == IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU
                                           ? 3 : static_cast<int>(wParam) - IDB_FILEASSOCIATION_TAB_VIEW;
            const bool selected = actionTab
                                      ? (tabIndex < 3 ? SelectedCategory == tabIndex
                                                      : SelectedCategory == static_cast<int>(Salamander::FileAssociations::Category::PanelArchive) &&
                                                            SelectedOperation == (tabIndex == 3
                                                                ? static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack)
                                                                : static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack)))
                                      : wParam == IDB_FILEASSOCIATION_TAB_ALL
                                            ? FilterCategory < 0 : tabIndex == FilterCategory;
            const bool dark = Configuration.UseWindowsDarkMode != FALSE;
            const COLORREF background = selected ? RGB(25, 99, 171) :
                                        dark ? RGB(48, 48, 48) : GetSysColor(COLOR_BTNFACE);
            const COLORREF foreground = selected || dark ? RGB(255, 255, 255) : GetSysColor(COLOR_BTNTEXT);
            HBRUSH brush = CreateSolidBrush(background);
            FillRect(item->hDC, &item->rcItem, brush);
            DeleteObject(brush);
            FrameRect(item->hDC, &item->rcItem,
                      GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_3DSHADOW));
            SetBkMode(item->hDC, TRANSPARENT);
            SetTextColor(item->hDC, foreground);
            char label[128];
            GetWindowText(item->hwndItem, label, sizeof(label));
            DrawText(item->hDC, label, -1, &item->rcItem,
                     DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            if (wParam == IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU)
            {
                const int centerX = (item->rcItem.left + item->rcItem.right) / 2;
                const int centerY = (item->rcItem.top + item->rcItem.bottom) / 2;
                POINT arrow[] = {{centerX - 4, centerY - 2},
                                 {centerX + 4, centerY - 2},
                                 {centerX, centerY + 3}};
                HBRUSH arrowBrush = CreateSolidBrush(foreground);
                HGDIOBJ oldArrowBrush = SelectObject(item->hDC, arrowBrush);
                HGDIOBJ oldArrowPen = SelectObject(item->hDC, GetStockObject(NULL_PEN));
                Polygon(item->hDC, arrow, _countof(arrow));
                SelectObject(item->hDC, oldArrowPen);
                SelectObject(item->hDC, oldArrowBrush);
                DeleteObject(arrowBrush);
            }
            return TRUE;
        }
        break;

    case WM_COMMAND:
        if (Updating)
            break;
        switch (LOWORD(wParam))
        {
        case IDB_FILEASSOCIATION_ACTION_VIEW:
        case IDB_FILEASSOCIATION_ACTION_ALT:
        case IDB_FILEASSOCIATION_ACTION_EDIT:
        case IDB_FILEASSOCIATION_ACTION_PACK:
        case IDB_FILEASSOCIATION_ACTION_UNPACK:
        {
            const int action = LOWORD(wParam) - IDB_FILEASSOCIATION_ACTION_VIEW;
            if (action < 3)
            {
                SelectedCategory = action;
                SelectedOperation = static_cast<int>(Salamander::FileAssociations::PanelOperation::NotApplicable);
            }
            else
            {
                SelectedCategory = static_cast<int>(Salamander::FileAssociations::Category::PanelArchive);
                SelectedOperation = action == 3
                    ? static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack)
                    : static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack);
            }
            Selected = SelectedMatrixRow >= 0 && SelectedMatrixRow < static_cast<int>(MatrixRows.size())
                           ? SelectedAssociationIndex(MatrixRows[SelectedMatrixRow]) : -1;
            LoadSelectedControls();
            break;
        }
        case IDB_FILEASSOCIATION_TAB_ALL:
            FilterCategory = -1;
            FilterArchiveOperation = -1;
            RefreshList();
            InvalidateRect(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ALL), NULL, TRUE);
            break;
        case IDB_FILEASSOCIATION_TAB_VIEW:
        case IDB_FILEASSOCIATION_TAB_ALT:
        case IDB_FILEASSOCIATION_TAB_EDIT:
        case IDB_FILEASSOCIATION_TAB_ARCHIVE:
            FilterCategory = LOWORD(wParam) - IDB_FILEASSOCIATION_TAB_VIEW;
            FilterArchiveOperation = -1;
            RefreshList();
            InvalidateRect(GetDlgItem(HWindow, LOWORD(wParam)), NULL, TRUE);
            break;
        case IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU:
        {
            HMENU menu = CreatePopupMenu();
            if (menu != NULL)
            {
                std::string packLabel(LoadStr(IDS_TBTT_PACK));
                std::string unpackLabel(LoadStr(IDS_TBTT_UNPACK));
                const size_t packShortcut = packLabel.find('\t');
                const size_t unpackShortcut = unpackLabel.find('\t');
                if (packShortcut != std::string::npos) packLabel.erase(packShortcut);
                if (unpackShortcut != std::string::npos) unpackLabel.erase(unpackShortcut);
                AppendMenu(menu, MF_STRING, 1, packLabel.c_str());
                AppendMenu(menu, MF_STRING, 2, unpackLabel.c_str());
                RECT buttonRect;
                GetWindowRect(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU), &buttonRect);
                const UINT command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN,
                                                    buttonRect.left, buttonRect.bottom, 0, HWindow, NULL);
                DestroyMenu(menu);
                if (command == 1 || command == 2)
                {
                    FilterCategory = 3;
                    FilterArchiveOperation = command == 1
                        ? static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack)
                        : static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack);
                    RefreshList();
                    InvalidateRect(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE), NULL, TRUE);
                    InvalidateRect(GetDlgItem(HWindow, IDB_FILEASSOCIATION_TAB_ARCHIVE_MENU), NULL, TRUE);
                }
            }
            break;
        }
        case IDE_FILEASSOCIATION_SEARCH:
            if (HIWORD(wParam) == EN_CHANGE)
                RefreshList();
            break;
        case IDC_FILEASSOCIATION_FILTER_CATEGORY:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                FilterCategory = (int)SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_CATEGORY,
                                                          CB_GETCURSEL, 0, 0) - 1;
                RefreshList();
            }
            break;
        case IDC_FILEASSOCIATION_FILTER_PROVENANCE:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                FilterProvenance = (int)SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_PROVENANCE,
                                                            CB_GETITEMDATA,
                                                            SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_PROVENANCE,
                                                                               CB_GETCURSEL, 0, 0), 0);
                RefreshList();
            }
            break;
        case IDC_FILEASSOCIATION_FILTER_SOURCE:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                FilterSource = static_cast<int>(SendDlgItemMessage(
                    HWindow, IDC_FILEASSOCIATION_FILTER_SOURCE, CB_GETITEMDATA,
                    SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_SOURCE, CB_GETCURSEL, 0, 0), 0));
                RefreshList();
            }
            break;
        case IDC_FILEASSOCIATION_FILTER_CONFLICTS:
            if (HIWORD(wParam) == BN_CLICKED)
            {
                ConflictsOnly = IsDlgButtonChecked(HWindow, IDC_FILEASSOCIATION_FILTER_CONFLICTS) == BST_CHECKED;
                RefreshList();
            }
            break;
        case IDC_FILEASSOCIATION_TARGETKIND:
            if (HIWORD(wParam) == CBN_SELCHANGE)
                PopulateTargetCatalog();
            break;
        case IDB_FILEASSOCIATION_ADD:
        {
            std::vector<char> patternInput(SAL_MAX_PATH, 0);
            CTruncatedString subject;
            subject.Set(LoadStr(IDS_FILEASSOCIATION_NEW_PATTERN_PROMPT), NULL);
            CCopyMoveDialog dialog(HWindow, patternInput.data(), static_cast<int>(patternInput.size()),
                                   LoadStr(IDS_FILEASSOCIATION_NEW_PATTERN_TITLE), &subject,
                                   IDD_RENAMEDIALOG, NULL, 0, FALSE);
            if (dialog.Execute() != IDOK)
                break;

            std::string normalizedPattern;
            std::string error;
            if (!Salamander::FileAssociations::CFileAssociationModel::NormalizePattern(
                    patternInput.data(), &normalizedPattern, &error))
            {
                SalMessageBox(HWindow, LoadStr(IDS_FILEASSOCIATION_PATTERN_INVALID),
                              LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                break;
            }

            bool alreadyExists = false;
            for (size_t i = 0; i < MatrixRows.size(); ++i)
                if (MatrixRows[i].Pattern == normalizedPattern)
                {
                    alreadyExists = true;
                    break;
                }
            if (alreadyExists)
            {
                SalMessageBox(HWindow, LoadStr(IDS_FILEASSOCIATION_PATTERN_EXISTS),
                              LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
                break;
            }

            Salamander::FileAssociations::Association item;
            item.Pattern = normalizedPattern;
            item.AssociationCategory = static_cast<Salamander::FileAssociations::Category>(SelectedCategory);
            if (item.AssociationCategory == Salamander::FileAssociations::Category::PanelArchive)
            {
                if (SelectedOperation != static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack) &&
                    SelectedOperation != static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack))
                    SelectedOperation = static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack);
                item.Operation = static_cast<Salamander::FileAssociations::PanelOperation>(SelectedOperation);
            }
            else
                item.Operation = Salamander::FileAssociations::PanelOperation::NotApplicable;
            item.AssociationTarget = Salamander::FileAssociations::Target(
                Salamander::FileAssociations::TargetKind::Unassigned);
            item.AssociationProvenance = Salamander::FileAssociations::Provenance::Disabled;
            item.SourceProvenance = Salamander::FileAssociations::Provenance::User;
            Rows.push_back(item);
            Selected = static_cast<int>(Rows.size()) - 1;
            SelectedMatrixRow = -1;

            // Make the newly created pattern visible even when the user started
            // from a category, source, state, conflict, or search filter.
            FilterCategory = -1;
            FilterArchiveOperation = -1;
            FilterProvenance = -1;
            FilterSource = -1;
            ConflictsOnly = FALSE;
            SetDlgItemText(HWindow, IDE_FILEASSOCIATION_SEARCH, "");
            SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_PROVENANCE, CB_SETCURSEL, 0, 0);
            SendDlgItemMessage(HWindow, IDC_FILEASSOCIATION_FILTER_SOURCE, CB_SETCURSEL, 0, 0);
            CheckDlgButton(HWindow, IDC_FILEASSOCIATION_FILTER_CONFLICTS, BST_UNCHECKED);
            ListView_SetItemState(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS), -1, 0, LVIS_SELECTED);
            RefreshList();
            break;
        }
        case IDB_FILEASSOCIATION_APPLY:
        {
            HWND matrix = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
            std::vector<std::string> selectedPatterns;
            const auto appendPattern = [&selectedPatterns](const std::string& pattern)
            {
                std::string normalized;
                if (!Salamander::FileAssociations::CFileAssociationModel::NormalizePattern(
                        pattern.c_str(), &normalized, NULL))
                    return;
                if (std::find(selectedPatterns.begin(), selectedPatterns.end(), normalized) ==
                    selectedPatterns.end())
                    selectedPatterns.push_back(normalized);
            };
            for (int row = 0; row < ListView_GetItemCount(matrix); ++row)
            {
                if ((ListView_GetItemState(matrix, row, LVIS_SELECTED) & LVIS_SELECTED) == 0)
                    continue;
                LVITEM selectedItem;
                ZeroMemory(&selectedItem, sizeof(selectedItem));
                selectedItem.mask = LVIF_PARAM;
                selectedItem.iItem = row;
                if (ListView_GetItem(matrix, &selectedItem) && selectedItem.lParam >= 0 &&
                    selectedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                {
                    appendPattern(MatrixRows[selectedItem.lParam].Pattern);
                }
            }
            const bool multiSelect =
                ListView_GetSelectedCount(matrix) > 1 && selectedPatterns.size() > 1;
            std::string focusedPattern;
            if (multiSelect)
            {
                int focusedRow = ListView_GetNextItem(matrix, -1, LVNI_FOCUSED);
                LVITEM focusedItem;
                ZeroMemory(&focusedItem, sizeof(focusedItem));
                focusedItem.mask = LVIF_PARAM;
                focusedItem.iItem = focusedRow;
                if (focusedRow >= 0 && ListView_GetItem(matrix, &focusedItem) &&
                    focusedItem.lParam >= 0 &&
                    focusedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                    focusedPattern = MatrixRows[focusedItem.lParam].Pattern;

                // A ListView can retain focus on an unselected row after the
                // selection is changed with the mouse. Only use the focus row
                // as the editor anchor when it is actually in the selection.
                if (std::find(selectedPatterns.begin(), selectedPatterns.end(), focusedPattern) ==
                    selectedPatterns.end())
                    focusedPattern = selectedPatterns[0];
            }
            else if (!selectedPatterns.empty())
                focusedPattern = selectedPatterns[0];

            if (selectedPatterns.empty())
            {
                int focusedRow = ListView_GetNextItem(matrix, -1, LVNI_FOCUSED);
                if (focusedRow < 0)
                    focusedRow = ListView_GetNextItem(matrix, -1, LVNI_SELECTED);
                LVITEM focusedItem;
                ZeroMemory(&focusedItem, sizeof(focusedItem));
                focusedItem.mask = LVIF_PARAM;
                focusedItem.iItem = focusedRow;
                if (focusedRow >= 0 && ListView_GetItem(matrix, &focusedItem) &&
                    focusedItem.lParam >= 0 &&
                    focusedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                    appendPattern(MatrixRows[focusedItem.lParam].Pattern);
            }

            if (selectedPatterns.empty() && SelectedMatrixRow >= 0 &&
                SelectedMatrixRow < static_cast<int>(MatrixRows.size()))
                appendPattern(MatrixRows[SelectedMatrixRow].Pattern);
            if (selectedPatterns.empty() && Selected >= 0 &&
                Selected < static_cast<int>(Rows.size()))
                appendPattern(Rows[Selected].Pattern);

            if (focusedPattern.empty() && !selectedPatterns.empty())
                focusedPattern = selectedPatterns[0];

            Salamander::FileAssociations::Association item;
            item.AssociationCategory =
                static_cast<Salamander::FileAssociations::Category>(SelectedCategory);
            item.Operation =
                static_cast<Salamander::FileAssociations::PanelOperation>(SelectedOperation);
            item.Pattern = focusedPattern;
            item.AssociationTarget = Salamander::FileAssociations::Target(
                Salamander::FileAssociations::TargetKind::Unassigned);
            item.AssociationProvenance = Salamander::FileAssociations::Provenance::User;
            item.SourceProvenance = Salamander::FileAssociations::Provenance::User;
            std::string error;
            if (focusedPattern.empty())
            {
                std::vector<char> patternText(1024, 0);
                GetDlgItemText(HWindow, IDE_FILEASSOCIATION_PATTERN, patternText.data(),
                               static_cast<int>(patternText.size()));
                appendPattern(patternText.data());
                if (!selectedPatterns.empty())
                    focusedPattern = selectedPatterns[0];
            }
            if (focusedPattern.empty())
            {
                SetStatus(LoadStr(IDS_FILEASSOCIATION_PATTERN_EMPTY));
                break;
            }
            if (!ReadControls(item, &error, &focusedPattern, FALSE))
            {
                SetStatus(error.c_str());
                break;
            }
            // ReadControls owns only the action and target selectors here. Keep
            // the selected matrix pattern authoritative even if the disabled
            // Pattern edit still contains a multi-select summary or stale text.
            if (focusedPattern.empty())
                focusedPattern = item.Pattern;
            if (focusedPattern.empty())
            {
                SetStatus(LoadStr(IDS_FILEASSOCIATION_PATTERN_EMPTY));
                break;
            }
            item.Pattern = focusedPattern;
            std::string normalizedPattern;
            if (!Salamander::FileAssociations::CFileAssociationModel::NormalizePattern(
                    item.Pattern.c_str(), &normalizedPattern, &error))
            {
                SetStatus(error.c_str());
                break;
            }
            item.Pattern = normalizedPattern;
            if (!multiSelect)
            {
                focusedPattern = normalizedPattern;
                if (selectedPatterns.empty())
                    selectedPatterns.push_back(normalizedPattern);
                else
                    selectedPatterns[0] = normalizedPattern;
            }
            if (selectedPatterns.empty())
                selectedPatterns.push_back(normalizedPattern);

            const std::vector<Salamander::FileAssociations::Association> originalRows = Rows;
            for (size_t p = 0; p < selectedPatterns.size(); ++p)
            {
                Salamander::FileAssociations::Association overrideItem = item;
                overrideItem.Pattern = selectedPatterns[p];
                overrideItem.AssociationProvenance =
                    Salamander::FileAssociations::Provenance::User;
                overrideItem.SourceProvenance =
                    Salamander::FileAssociations::Provenance::User;

                bool replacedUserOverride = false;
                for (size_t i = Rows.size(); i > 0; --i)
                {
                    Salamander::FileAssociations::Association& existing = Rows[i - 1];
                    if (existing.Pattern == overrideItem.Pattern &&
                        existing.AssociationCategory == overrideItem.AssociationCategory &&
                        existing.Operation == overrideItem.Operation &&
                        (existing.AssociationProvenance ==
                             Salamander::FileAssociations::Provenance::User ||
                         existing.AssociationProvenance ==
                             Salamander::FileAssociations::Provenance::Disabled))
                    {
                        existing = overrideItem;
                        replacedUserOverride = true;
                    }
                }
                if (!replacedUserOverride)
                    Rows.push_back(overrideItem);
            }

            Salamander::FileAssociations::CFileAssociationModel candidate;
            if (!candidate.ReplaceAssociations(Rows, &error))
            {
                Rows = originalRows;
                RefreshList();
                SetStatus(error.c_str());
                break;
            }

            std::string commitError;
            if (!Salamander::FileAssociations::ReplaceCanonicalAssociationsForConfiguration(
                    candidate, &commitError))
            {
                Rows = originalRows;
                RefreshList();
                SetStatus(commitError.c_str());
                break;
            }
            if (!Salamander::FileAssociations::SaveCanonicalAssociationsForLifecycle(
                    ConfigurationStorage, &commitError))
            {
                Salamander::FileAssociations::CFileAssociationModel previousModel;
                if (previousModel.ReplaceAssociations(originalRows, NULL))
                {
                    Salamander::FileAssociations::ReplaceCanonicalAssociationsForConfiguration(
                        previousModel, NULL);
                    Salamander::FileAssociations::SaveCanonicalAssociationsForLifecycle(
                        ConfigurationStorage, NULL);
                }
                Rows = originalRows;
                RefreshList();
                SetStatus(commitError.c_str());
                break;
            }
            if (!ConfigurationStorage.Flush(FALSE))
            {
                Salamander::FileAssociations::CFileAssociationModel previousModel;
                if (previousModel.ReplaceAssociations(originalRows, NULL))
                {
                    Salamander::FileAssociations::ReplaceCanonicalAssociationsForConfiguration(
                        previousModel, NULL);
                    Salamander::FileAssociations::SaveCanonicalAssociationsForLifecycle(
                        ConfigurationStorage, NULL);
                    ConfigurationStorage.Flush(FALSE);
                }
                Rows = originalRows;
                RefreshList();
                SetStatus(LoadStr(IDS_ERRORSAVECONFIG));
                break;
            }

            Salamander::FileAssociations::CFileAssociationModel savedModel;
            if (!Salamander::FileAssociations::CopyCanonicalAssociationsForConfiguration(
                    &savedModel, &commitError))
            {
                Rows = originalRows;
                RefreshList();
                SetStatus(commitError.c_str());
                break;
            }

            Rows = savedModel.Associations();
            Selected = -1;
            for (size_t i = Rows.size(); i > 0; --i)
                if (Rows[i - 1].Pattern == focusedPattern &&
                    Rows[i - 1].AssociationCategory == item.AssociationCategory &&
                    Rows[i - 1].Operation == item.Operation &&
                    Rows[i - 1].AssociationProvenance ==
                        Salamander::FileAssociations::Provenance::User)
                {
                    Selected = static_cast<int>(i - 1);
                    break;
                }
            if (Selected < 0 && !Rows.empty())
                Selected = static_cast<int>(Rows.size()) - 1;
            RefreshList();
            break;
        }
        case IDB_FILEASSOCIATION_DELETE:
            {
                HWND matrix = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
                std::vector<std::string> selectedPatterns;
                for (int row = 0; row < ListView_GetItemCount(matrix); ++row)
                {
                    if ((ListView_GetItemState(matrix, row, LVIS_SELECTED) & LVIS_SELECTED) == 0)
                        continue;
                    LVITEM selectedItem;
                    ZeroMemory(&selectedItem, sizeof(selectedItem));
                    selectedItem.mask = LVIF_PARAM;
                    selectedItem.iItem = row;
                    if (ListView_GetItem(matrix, &selectedItem) && selectedItem.lParam >= 0 &&
                        selectedItem.lParam < static_cast<LPARAM>(MatrixRows.size()))
                    {
                        const std::string& pattern = MatrixRows[selectedItem.lParam].Pattern;
                        if (std::find(selectedPatterns.begin(), selectedPatterns.end(), pattern) ==
                            selectedPatterns.end())
                            selectedPatterns.push_back(pattern);
                    }
                }

                if (selectedPatterns.empty() && SelectedMatrixRow >= 0 &&
                    SelectedMatrixRow < static_cast<int>(MatrixRows.size()))
                    selectedPatterns.push_back(MatrixRows[SelectedMatrixRow].Pattern);
                if (selectedPatterns.empty() && Selected >= 0 &&
                    Selected < static_cast<int>(Rows.size()))
                    selectedPatterns.push_back(Rows[Selected].Pattern);

                if (!selectedPatterns.empty() &&
                    SalMessageBox(HWindow, LoadStr(IDS_FILEASSOCIATION_DELETE_PATTERN_CONFIRM),
                                  LoadStr(IDS_QUESTION),
                                  MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_DEFBUTTON2 |
                                      MB_ICONQUESTION) == IDYES)
                {
                    for (size_t i = Rows.size(); i > 0; --i)
                        if (std::find(selectedPatterns.begin(), selectedPatterns.end(),
                                      Rows[i - 1].Pattern) != selectedPatterns.end())
                            Rows.erase(Rows.begin() + i - 1);

                    Selected = -1;
                    SelectedMatrixRow = -1;
                    RefreshList();
                }
            }
            break;
        case IDB_FILEASSOCIATION_RESET:
            if (Selected >= 0 && Selected < static_cast<int>(Rows.size()))
            {
                if (Rows[Selected].AssociationProvenance == Salamander::FileAssociations::Provenance::User ||
                    Rows[Selected].AssociationProvenance == Salamander::FileAssociations::Provenance::Disabled)
                    Rows.erase(Rows.begin() + Selected);
                if (Selected >= static_cast<int>(Rows.size()))
                    Selected = static_cast<int>(Rows.size()) - 1;
                SelectedMatrixRow = -1;
                RefreshList();
            }
            break;
        case IDB_FILEASSOCIATION_UNASSIGNED:
            if (Selected >= 0 && Selected < static_cast<int>(Rows.size()))
            {
                Salamander::FileAssociations::Association disabled = Rows[Selected];
                for (size_t i = Rows.size(); i > 0; --i)
                {
                    const Salamander::FileAssociations::Association& item = Rows[i - 1];
                    if (item.Pattern == disabled.Pattern &&
                        item.AssociationCategory == disabled.AssociationCategory &&
                        item.Operation == disabled.Operation &&
                        (item.AssociationProvenance == Salamander::FileAssociations::Provenance::User ||
                         item.AssociationProvenance == Salamander::FileAssociations::Provenance::Disabled))
                        Rows.erase(Rows.begin() + i - 1);
                }
                disabled.AssociationTarget = Salamander::FileAssociations::Target(
                    Salamander::FileAssociations::TargetKind::Unassigned);
                disabled.AssociationProvenance = Salamander::FileAssociations::Provenance::Disabled;
                disabled.SourceProvenance = Salamander::FileAssociations::Provenance::User;
                Rows.push_back(disabled);
                Selected = static_cast<int>(Rows.size()) - 1;
                RefreshList();
            }
            break;
        case IDC_FILEASSOCIATION_HELP:
            SetStatus(LoadStr(IDS_FILEASSOCIATION_GUIDANCE));
            break;
        }
        break;
    case WM_CTLCOLORSTATIC:
    {
        HWND status = GetDlgItem(HWindow, IDC_FILEASSOCIATION_STATUS);
        if (reinterpret_cast<HWND>(lParam) == status && StatusConflict)
        {
            LRESULT brush = 0;
            const bool themed = DarkModeHandleCtlColor(uMsg, wParam, lParam, brush);
            HDC dc = reinterpret_cast<HDC>(wParam);
            if (dc != NULL)
            {
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, Configuration.UseWindowsDarkMode
                                     ? RGB(255, 128, 105) : RGB(176, 24, 24));
            }
            if (themed)
                return brush;
            return reinterpret_cast<INT_PTR>(GetSysColorBrush(COLOR_BTNFACE));
        }
        break;
    }
    case WM_NOTIFY:
    if (reinterpret_cast<LPNMHDR>(lParam)->idFrom == IDL_FILEASSOCIATIONS)
        {
            LPNMHDR header = reinterpret_cast<LPNMHDR>(lParam);
            if (!Updating && header->code == LVN_ITEMCHANGED)
            {
                const NMLISTVIEW* notification = reinterpret_cast<const NMLISTVIEW*>(lParam);
                if ((notification->uChanged & LVIF_STATE) != 0 &&
                    (notification->uNewState & LVIS_SELECTED) != 0 &&
                    (notification->uOldState & LVIS_SELECTED) == 0)
                {
                    LVITEM item;
                    ZeroMemory(&item, sizeof(item));
                    item.mask = LVIF_PARAM;
                    item.iItem = notification->iItem;
                    if (ListView_GetItem(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS), &item) &&
                        item.lParam >= 0 && item.lParam < static_cast<LPARAM>(MatrixRows.size()))
                    {
                        if (SelectedMatrixRow != static_cast<int>(item.lParam))
                        {
                            SelectedMatrixRow = static_cast<int>(item.lParam);
                            const MatrixRow& row = MatrixRows[SelectedMatrixRow];
                            if (row.View >= 0) SelectedCategory = 0;
                            else if (row.AlternateView >= 0) SelectedCategory = 1;
                            else if (row.Edit >= 0) SelectedCategory = 2;
                            else SelectedCategory = 3;
                            if (SelectedCategory == 3)
                                SelectedOperation = row.ListUnpack >= 0
                                                        ? static_cast<int>(Salamander::FileAssociations::PanelOperation::ListUnpack)
                                                        : static_cast<int>(Salamander::FileAssociations::PanelOperation::DeletePack);
                            Selected = SelectedAssociationIndex(row);
                            LoadSelectedControls();
                        }
                    }
                }
                return 0;
            }
            if (!Updating && header->code == LVN_COLUMNCLICK)
            {
                const NMLISTVIEW* click = reinterpret_cast<const NMLISTVIEW*>(lParam);
                if (click->iSubItem == SortColumn)
                    SortAscending = !SortAscending;
                else
                {
                    SortColumn = click->iSubItem;
                    SortAscending = TRUE;
                }
                HWND list = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
                HWND headerWindow = ListView_GetHeader(list);
                for (int i = 0; i < 8; ++i)
                {
                    HDITEM headerItem;
                    ZeroMemory(&headerItem, sizeof(headerItem));
                    headerItem.mask = HDI_FORMAT;
                    if (Header_GetItem(headerWindow, i, &headerItem))
                    {
                        headerItem.fmt &= ~(HDF_SORTUP | HDF_SORTDOWN);
                        if (i == SortColumn)
                            headerItem.fmt |= SortAscending ? HDF_SORTUP : HDF_SORTDOWN;
                        Header_SetItem(headerWindow, i, &headerItem);
                    }
                }
                RefreshList();
                return 0;
            }
            if (!Updating && header->code == NM_CLICK)
            {
                const NMITEMACTIVATE* click = reinterpret_cast<const NMITEMACTIVATE*>(lParam);
                if (click->iItem >= 0 && click->iItem < ListView_GetItemCount(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS)))
                {
                    LVITEM item;
                    ZeroMemory(&item, sizeof(item));
                    item.mask = LVIF_PARAM;
                    item.iItem = click->iItem;
                    if (ListView_GetItem(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS), &item) &&
                        item.lParam >= 0 && item.lParam < static_cast<LPARAM>(MatrixRows.size()) &&
                        click->iSubItem >= 1 && click->iSubItem <= 5)
                    {
                        // Defer until the list-view finishes its selection
                        // notifications, which otherwise restore the row's
                        // default (View) association over the clicked cell.
                        PostMessage(HWindow, WM_APP_FILEASSOCIATION_SELECTMATRIXCELL,
                                    click->iSubItem, item.lParam);
                    }
                }
                return 0;
            }
        }
        break;
    case WM_DESTROY:
        if (MatrixImageList != NULL)
        {
            ListView_SetImageList(GetDlgItem(HWindow, IDL_FILEASSOCIATIONS), NULL, LVSIL_SMALL);
            ImageList_Destroy(MatrixImageList);
            MatrixImageList = NULL;
            TargetIcons.clear();
        }
        break;
    }
    const INT_PTR baseResult = CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
    if (uMsg == WM_INITDIALOG || uMsg == WM_THEMECHANGED ||
        uMsg == WM_SETTINGCHANGE || uMsg == WM_SYSCOLORCHANGE)
    {
        // Shared property-page theme handling resets list-view colors. Reapply
        // the explicit matrix palette after the base handler has completed.
        HWND list = GetDlgItem(HWindow, IDL_FILEASSOCIATIONS);
        const bool dark = Configuration.UseWindowsDarkMode != FALSE;
        const COLORREF background = dark ? RGB(56, 56, 56) : GetSysColor(COLOR_WINDOW);
        ListView_SetBkColor(list, background);
        ListView_SetTextBkColor(list, background);
        ListView_SetTextColor(list, dark ? RGB(255, 255, 255) : GetSysColor(COLOR_WINDOWTEXT));
        if (MatrixImageList != NULL)
            ImageList_SetBkColor(MatrixImageList, background);
        InvalidateRect(list, NULL, TRUE);
    }
    return baseResult;
}

//
// ****************************************************************************
// CCfgPageViewers
//

CCfgPageViewers::CCfgPageViewers(BOOL alternative)
    : CCommonPropSheetPage(alternative ? LoadStr(IDS_ALTVIEWERS) : NULL, HLanguage,
                           IDD_CFGPAGE_VIEWERS, IDD_CFGPAGE_VIEWERS, PSP_USETITLE, NULL),
      ViewerMasks(10, 5)
{
    Alternative = alternative;
    SourceViewerMasks = Alternative ? MainWindow->AltViewerMasks : MainWindow->ViewerMasks;
    ViewerMasks.Load(*SourceViewerMasks);
    DisableNotification = FALSE;
    EditLB = NULL;
}

void CCfgPageViewers::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageViewers::Transfer()");
    if (ti.Type == ttDataToWindow)
    {
        Dirty = FALSE;
        // populate the list of viewers
        int i;
        for (i = 0; i < ViewerMasks.Count; i++)
            EditLB->AddItem((INT_PTR)ViewerMasks[i]);
        DisableNotification = TRUE;
        EditLB->SetCurSel(0);
        DisableNotification = FALSE;
        LoadControls();
        EnableControls();
    }
    else
    {
        MainWindow->EnterViewerMasksCS();
        SourceViewerMasks->Load(ViewerMasks);
        MainWindow->LeaveViewerMasksCS();
    }
}

void CCfgPageViewers::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageViewers::Validate()");
    if (Dirty)
    {
        int i;
        for (i = 0; i < ViewerMasks.Count; i++)
        {
            CMaskGroup masks(ViewerMasks[i]->Masks->GetMasksString());
            int errorPos1, errorPos2;
            const char* forbiddenChar = strchr(masks.GetMasksString(), '|');
            if (forbiddenChar != NULL || !masks.PrepareMasks(errorPos1))
            {
                if (forbiddenChar != NULL)
                    errorPos1 = (int)(forbiddenChar - masks.GetMasksString());
                EditLB->SetCurSel(i);
                SalMessageBox(HWindow, LoadStr(IDS_INCORRECTSYNTAX), LoadStr(IDS_ERRORTITLE),
                              MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDL_FILEMASKS);
                PostMessage(HWindow, WM_USER_EDIT, errorPos1, errorPos1 + 1);
                return;
            }

            CViewerMasksItem* item = ViewerMasks[i];
            if (item->ViewerType == VIEWER_EXTERNAL)
            {
                if (!ValidateCommandFile(HWindow, item->Command, errorPos1, errorPos2))
                {
                    EditLB->SetCurSel(i);
                    ti.ErrorOn(IDE_COMMAND);
                    PostMessage(GetDlgItem(HWindow, IDE_COMMAND), EM_SETSEL,
                                errorPos1, errorPos2);
                    return;
                }
                if (!ValidateArguments(HWindow, item->Arguments, errorPos1, errorPos2))
                {
                    EditLB->SetCurSel(i);
                    ti.ErrorOn(IDE_ARGUMENTS);
                    PostMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_SETSEL,
                                errorPos1, errorPos2);
                    return;
                }
                if (!ValidateInitDir(HWindow, item->InitDir, errorPos1, errorPos2))
                {
                    EditLB->SetCurSel(i);
                    ti.ErrorOn(IDE_INITDIR);
                    PostMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_SETSEL,
                                errorPos1, errorPos2);
                    return;
                }
            }
        }
    }
}

void CCfgPageViewers::LoadControls()
{
    CALL_STACK_MESSAGE1("CCfgPageViewers::LoadControls()");
    INT_PTR itemID;
    EditLB->GetCurSelItemID(itemID);
    BOOL empty = FALSE;
    if (itemID == -1)
        empty = TRUE;

    CViewerMasksItem* item = NULL;
    if (!empty)
        item = (CViewerMasksItem*)itemID;
    DisableNotification = TRUE;

    // Rebuild the type list for the selected association. A framework plug-in
    // can expose several delegated viewers through one native viewer interface;
    // each registered identity must therefore have its own combo-box item.
    HWND hCombo = GetDlgItem(HWindow, IDC_VIEW_TYPE);
    SendMessage(hCombo, CB_RESETCONTENT, 0, 0);
    SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_VIEWER_EXTERNAL));
    SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)LoadStr(IDS_VIEWER_INTERNAL));

    int type = item == NULL ? 2 : item->ViewerType;
    int cmbSel = type == VIEWER_EXTERNAL ? 0 :
                 type == VIEWER_INTERNAL ? 1 : -1;
    int viewerCount = 0;
    int viewerIndex;
    while ((viewerIndex = Plugins.GetViewerIndex(viewerCount++)) != -1)
    {
        CPluginData* plugin = Plugins.Get(viewerIndex);
        if (plugin == NULL)
        {
            TRACE_E("Unexpected situation in CCfgPageViewers::LoadControls().");
            continue;
        }

        const BOOL selectedPlugin = item != NULL &&
                                    item->ViewerType == -viewerIndex - 1;
        const BOOL selectedGeneric = selectedPlugin &&
                                     (item->ViewerLabel == NULL ||
                                      item->ViewerLabel[0] == 0);
        if (plugin->ViewerLabels.empty() || selectedGeneric)
        {
            char buf[MAX_PATH];
            plugin->GetDisplayName(buf, MAX_PATH);
            const int comboIndex = static_cast<int>(
                SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)buf));
            if (comboIndex != CB_ERR && comboIndex != CB_ERRSPACE)
            {
                SendMessage(hCombo, CB_SETITEMDATA, comboIndex,
                            static_cast<LPARAM>(viewerIndex) << 1);
                if (selectedGeneric)
                    cmbSel = comboIndex;
            }
        }

        for (size_t labelIndex = 0;
             labelIndex < plugin->ViewerLabels.size(); ++labelIndex)
        {
            const std::string& label = plugin->ViewerLabels[labelIndex];
            const int comboIndex = static_cast<int>(SendMessage(
                hCombo, CB_ADDSTRING, 0, (LPARAM)label.c_str()));
            if (comboIndex == CB_ERR || comboIndex == CB_ERRSPACE)
                continue;
            SendMessage(hCombo, CB_SETITEMDATA, comboIndex,
                        (static_cast<LPARAM>(viewerIndex) << 1) | 1);
            if (selectedPlugin && item->ViewerLabel != NULL &&
                _stricmp(item->ViewerLabel, label.c_str()) == 0)
                cmbSel = comboIndex;
        }
    }
    SendMessage(hCombo, CB_SETCURSEL, cmbSel, 0);
    SendMessage(GetDlgItem(HWindow, IDE_COMMAND), EM_LIMITTEXT, MAX_PATH - 1, 0);
    SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_LIMITTEXT, MAX_PATH - 1, 0);
    SendMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_LIMITTEXT, MAX_PATH - 1, 0);
    SendMessage(GetDlgItem(HWindow, IDE_COMMAND), WM_SETTEXT, 0,
                (LPARAM)(empty ? "" : item->Command));
    SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), WM_SETTEXT, 0,
                (LPARAM)(empty ? "" : item->Arguments));
    SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_SETSEL, 0, -1); // so the browse overwrites the content
    SendMessage(GetDlgItem(HWindow, IDE_INITDIR), WM_SETTEXT, 0,
                (LPARAM)(empty ? "" : item->InitDir));
    SendMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_SETSEL, 0, -1); // so the browse overwrites the content
    DisableNotification = FALSE;
}

void CCfgPageViewers::StoreControls()
{
    CALL_STACK_MESSAGE1("CCfgPageViewers::StoreControls()");
    int index;
    EditLB->GetCurSel(index);
    if (!DisableNotification && index >= 0 && index < EditLB->GetCount())
    {
        Dirty = TRUE;
        CViewerMasksItem* item = ViewerMasks[index];

        char command[MAX_PATH];
        char arguments[MAX_PATH];
        char initdir[MAX_PATH];
        SendMessage(GetDlgItem(HWindow, IDE_COMMAND), WM_GETTEXT,
                    MAX_PATH, (LPARAM)command);
        SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), WM_GETTEXT,
                    MAX_PATH, (LPARAM)arguments);
        SendMessage(GetDlgItem(HWindow, IDE_INITDIR), WM_GETTEXT,
                    MAX_PATH, (LPARAM)initdir);
        item->Set(item->Masks->GetMasksString(), command, arguments, initdir);

        int cmbSel = (int)SendDlgItemMessage(HWindow, IDC_VIEW_TYPE, CB_GETCURSEL, 0, 0);
        int type;
        switch (cmbSel)
        {
        case 0:
            type = VIEWER_EXTERNAL;
            break;
        case 1:
            type = VIEWER_INTERNAL;
            break;

        default:
        {
            const LRESULT viewerData = SendDlgItemMessage(
                HWindow, IDC_VIEW_TYPE, CB_GETITEMDATA, cmbSel, 0);
            if (viewerData != CB_ERR)
            {
                const int viewerIndex = static_cast<int>(viewerData >> 1);
                type = -viewerIndex - 1;
                if ((viewerData & 1) != 0)
                {
                    const LRESULT labelLength = SendDlgItemMessage(
                        HWindow, IDC_VIEW_TYPE, CB_GETLBTEXTLEN, cmbSel, 0);
                    if (labelLength != CB_ERR)
                    {
                        std::vector<char> label(static_cast<size_t>(labelLength) + 1);
                        SendDlgItemMessage(HWindow, IDC_VIEW_TYPE, CB_GETLBTEXT,
                                           cmbSel, (LPARAM)label.data());
                        item->SetViewerLabel(label.data());
                    }
                }
                else
                    item->SetViewerLabel("");
            }
            else
            {
                TRACE_E("Unexpected situation in CCfgPageViewers::StoreControls().");
                type = VIEWER_INTERNAL;
            }
            break;
        }
        }
        if (type >= 0 && item->ViewerType != type)
            item->SetViewerLabel("");
        item->ViewerType = type;
    }
}

void CCfgPageViewers::EnableControls()
{
    CALL_STACK_MESSAGE1("CCfgPageViewers::EnableControls()");
    BOOL validItem = TRUE;
    INT_PTR itemID;
    EditLB->GetCurSelItemID(itemID);
    if (itemID == -1)
        validItem = FALSE;

    EnableWindow(GetDlgItem(HWindow, IDC_VIEW_TYPE), validItem);

    int type = (int)SendDlgItemMessage(HWindow, IDC_VIEW_TYPE, CB_GETCURSEL, 0, 0);
    BOOL external = (type == VIEWER_EXTERNAL);
    EnableWindow(GetDlgItem(HWindow, IDE_COMMAND), validItem & external);
    EnableWindow(GetDlgItem(HWindow, IDE_ARGUMENTS), validItem & external);
    EnableWindow(GetDlgItem(HWindow, IDE_INITDIR), validItem & external);

    EnableWindow(GetDlgItem(HWindow, IDB_BROWSECOMMAND), validItem & external);
    EnableWindow(GetDlgItem(HWindow, IDB_BROWSEARGUMENTS), validItem & external);
    EnableWindow(GetDlgItem(HWindow, IDB_BROWSEINITDIR), validItem & external);
}

INT_PTR
CCfgPageViewers::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CCfgPageViewers::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);

    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        EditLB = new CEditListBox(HWindow, IDL_FILEMASKS);
        if (EditLB == NULL)
            TRACE_E(LOW_MEMORY);
        else
        {
            EditLB->MakeHeader(IDS_MASKSHDR);
            EditLB->EnableDrag(::GetParent(HWindow));
        }
        ChangeToArrowButton(HWindow, IDB_BROWSECOMMAND);
        ChangeToArrowButton(HWindow, IDB_BROWSEARGUMENTS);
        ChangeToArrowButton(HWindow, IDB_BROWSEINITDIR);

        // dialog elements should stretch with the dialog size, set split controls
        ElasticVerticalLayout(1, IDL_FILEMASKS);

        break;
    }

    case WM_USER_EDIT:
    {
        SetFocus(GetDlgItem(HWindow, IDL_FILEMASKS));
        EditLB->OnBeginEdit((int)wParam, (int)lParam);
        return 0;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == EN_CHANGE || (LOWORD(wParam) == IDC_VIEW_TYPE && HIWORD(wParam) == CBN_SELCHANGE))
        {
            EnableControls();
            StoreControls();
        }

        if (LOWORD(wParam) == IDL_FILEMASKS && HIWORD(wParam) == LBN_SELCHANGE)
        {
            EditLB->OnSelChanged();
            LoadControls();
            EnableControls();
        }

        switch (LOWORD(wParam))
        {
        case IDB_BROWSECOMMAND:
        {
            TrackExecuteMenu(HWindow, IDB_BROWSECOMMAND, IDE_COMMAND, FALSE,
                             CommandExecutes, IDS_EXEFILTER);
            return 0;
        }

        case IDB_BROWSEARGUMENTS:
        {
            TrackExecuteMenu(HWindow, IDB_BROWSEARGUMENTS, IDE_ARGUMENTS, FALSE,
                             ArgumentsExecutes);
            return 0;
        }

        case IDB_BROWSEINITDIR:
        {
            TrackExecuteMenu(HWindow, IDB_BROWSEINITDIR, IDE_INITDIR, FALSE,
                             InitDirExecutes);
            return 0;
        }
        }
        break;
    }

    case WM_NOTIFY:
    {
        /*
      LRESULT result;
      if (EditLB->OnWMNotify(lParam, result)) 
      {
        SetWindowLongPtr(HWindow, DWLP_MSGRESULT, result);
        return 0;
      }
*/
        NMHDR* nmhdr = (NMHDR*)lParam;
        switch (nmhdr->idFrom)
        {
        case IDL_FILEMASKS:
        {
            switch (nmhdr->code)
            {
            case EDTLBN_GETDISPINFO:
            {
                EDTLB_DISPINFO* dispInfo = (EDTLB_DISPINFO*)lParam;
                if (dispInfo->ToDo == edtlbGetData)
                {
                    lstrcpyn(dispInfo->Buffer, ((CViewerMasksItem*)dispInfo->ItemID)->Masks->GetMasksString(), MAX_PATH);
                    SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE);
                    return TRUE;
                }
                else
                {
                    Dirty = TRUE;
                    CViewerMasksItem* item;
                    if (dispInfo->ItemID == -1)
                    {
                        item = new CViewerMasksItem();
                        if (item == NULL)
                        {
                            TRACE_E(LOW_MEMORY);
                            SetWindowLongPtr(HWindow, DWLP_MSGRESULT, TRUE);
                            return TRUE;
                        }
                        ViewerMasks.Add(item);
                        item->Set(dispInfo->Buffer, item->Command, item->Arguments, item->InitDir);
                        EditLB->SetItemData((INT_PTR)item);
                    }
                    else
                    {
                        item = (CViewerMasksItem*)dispInfo->ItemID;
                        item->Set(dispInfo->Buffer, item->Command, item->Arguments, item->InitDir);
                    }

                    LoadControls();
                    EnableControls();
                    SetWindowLongPtr(HWindow, DWLP_MSGRESULT, TRUE);
                    return TRUE;
                }
                break;
            }
                /*
            case EDTLBN_MOVEITEM:
            {
              EDTLB_DISPINFO *dispInfo = (EDTLB_DISPINFO *)lParam;
              int index;
              EditLB->GetCurSel(index);
              int srcIndex = index;
              int dstIndex = index + (dispInfo->Up ? -1 : 1);

              char buf[sizeof(CViewerMasksItem)];
              memcpy(buf, ViewerMasks[srcIndex], sizeof(CViewerMasksItem));
              memcpy(ViewerMasks[srcIndex], ViewerMasks[dstIndex], sizeof(CViewerMasksItem));
              memcpy(ViewerMasks[dstIndex], buf, sizeof(CViewerMasksItem));

              SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE);  // allow swapping
              return TRUE;
            }
*/
            case EDTLBN_MOVEITEM2:
            {
                EDTLB_DISPINFO* dispInfo = (EDTLB_DISPINFO*)lParam;
                int index;
                EditLB->GetCurSel(index);
                int srcIndex = index;
                int dstIndex = dispInfo->NewIndex;

                char buf[sizeof(CViewerMasksItem)];
                memcpy(buf, ViewerMasks[srcIndex], sizeof(CViewerMasksItem));
                if (srcIndex < dstIndex)
                {
                    int i;
                    for (i = srcIndex; i < dstIndex; i++)
                        memcpy(ViewerMasks[i], ViewerMasks[i + 1], sizeof(CViewerMasksItem));
                }
                else
                {
                    int i;
                    for (i = srcIndex; i > dstIndex; i--)
                        memcpy(ViewerMasks[i], ViewerMasks[i - 1], sizeof(CViewerMasksItem));
                }
                memcpy(ViewerMasks[dstIndex], buf, sizeof(CViewerMasksItem));

                SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE); // allow change
                return TRUE;
            }

            case EDTLBN_DELETEITEM:
            {
                int index;
                EditLB->GetCurSel(index);
                ViewerMasks.Delete(index);
                SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE); // allow deletion
                return TRUE;
            }
            }
            break;
        }
        }
        break;
    }

    case WM_DRAWITEM:
    {
        int idCtrl = (int)wParam;
        if (idCtrl == IDL_FILEMASKS)
        {
            EditLB->OnDrawItem(lParam);
            return TRUE;
        }
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageEditors
//

CCfgPageCustomHandlers::CCfgPageCustomHandlers(BOOL viewers)
    : CCommonPropSheetPage(NULL, HLanguage,
                           viewers ? IDD_CFGPAGE_CUSTOMVIEWERS : IDD_CFGPAGE_CUSTOMEDITORS,
                           viewers ? IDD_CFGPAGE_CUSTOMVIEWERS : IDD_CFGPAGE_CUSTOMEDITORS,
                           PSP_USETITLE, NULL),
      Viewers(viewers), SelectedRow(-1), AddingNew(FALSE)
{
}

void CCfgPageCustomHandlers::Transfer(CTransferInfo& ti)
{
    if (ti.Type == ttDataToWindow)
    {
        const Salamander::FileAssociations::CustomHandlerKind kind = Viewers
            ? Salamander::FileAssociations::CustomHandlerKind::Viewer
            : Salamander::FileAssociations::CustomHandlerKind::Editor;
        Handlers = Salamander::FileAssociations::GetCustomHandlers(kind);
        SelectedRow = Handlers.empty() ? -1 : 0;
        AddingNew = FALSE;
        RefreshList();
        LoadSelected();
        UpdateButtons();
    }
    else
    {
        // The detail fields are a draft until the page Save button is
        // pressed. Confirming the whole Configuration dialog with OK must
        // apply a modified draft as well; otherwise the saved handler (and
        // therefore F4) keeps launching the previously configured command.
        SaveDraftIfModified();
        const Salamander::FileAssociations::CustomHandlerKind kind = Viewers
            ? Salamander::FileAssociations::CustomHandlerKind::Viewer
            : Salamander::FileAssociations::CustomHandlerKind::Editor;
        std::string error;
        if (!Salamander::FileAssociations::ReplaceCustomHandlers(kind, Handlers, &error))
            SalMessageBox(HWindow, LoadStr(IDS_CUSTOM_HANDLER_INVALID), LoadStr(IDS_ERRORTITLE),
                          MB_OK | MB_ICONEXCLAMATION);
        else if (!Salamander::FileAssociations::EnsureCanonicalAssociationsMaterializedForConfiguration(
                     &error))
            TRACE_E("Unable to refresh File Associations after saving custom handlers: " << error);
    }
}

void CCfgPageCustomHandlers::RefreshList()
{
    HWND list = GetDlgItem(HWindow, IDL_CUSTOM_HANDLERS);
    if (list == NULL)
        return;
    ListView_DeleteAllItems(list);
    for (size_t i = 0; i < Handlers.size(); ++i)
    {
        LVITEM item;
        ZeroMemory(&item, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = static_cast<int>(i);
        item.pszText = const_cast<char*>(Handlers[i].Name.c_str());
        item.lParam = static_cast<LPARAM>(i);
        const int index = ListView_InsertItem(list, &item);
        ListView_SetItemText(list, index, 1,
                             const_cast<char*>(Handlers[i].Command.c_str()));
        ListView_SetItemText(list, index, 2,
                             const_cast<char*>(Handlers[i].Arguments.c_str()));
        ListView_SetItemText(list, index, 3,
                             const_cast<char*>(Handlers[i].InitDir.c_str()));
    }
    if (SelectedRow >= 0 && SelectedRow < static_cast<int>(Handlers.size()))
        ListView_SetItemState(list, SelectedRow, LVIS_SELECTED | LVIS_FOCUSED,
                              LVIS_SELECTED | LVIS_FOCUSED);
}

void CCfgPageCustomHandlers::LoadSelected()
{
    const bool valid = SelectedRow >= 0 && SelectedRow < static_cast<int>(Handlers.size());
    const Salamander::FileAssociations::CustomHandler empty;
    const Salamander::FileAssociations::CustomHandler& item =
        valid ? Handlers[SelectedRow] : empty;
    SetDlgItemText(HWindow, IDE_CUSTOM_HANDLER_NAME, item.Name.c_str());
    SetDlgItemText(HWindow, IDE_COMMAND, item.Command.c_str());
    SetDlgItemText(HWindow, IDE_ARGUMENTS, item.Arguments.c_str());
    SetDlgItemText(HWindow, IDE_INITDIR, item.InitDir.c_str());
}

void CCfgPageCustomHandlers::BeginNew()
{
    HWND list = GetDlgItem(HWindow, IDL_CUSTOM_HANDLERS);
    if (list != NULL)
        ListView_SetItemState(list, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);

    // Deselecting the list can synchronously notify the dialog. Commit the new
    // draft state afterwards so a list notification cannot restore the old row.
    SelectedRow = -1;
    AddingNew = TRUE;
    SetDlgItemText(HWindow, IDE_CUSTOM_HANDLER_NAME, "");
    SetDlgItemText(HWindow, IDE_COMMAND, "");
    SetDlgItemText(HWindow, IDE_ARGUMENTS, "");
    SetDlgItemText(HWindow, IDE_INITDIR, "");
    UpdateButtons();
    SetFocus(GetDlgItem(HWindow, IDE_CUSTOM_HANDLER_NAME));
}

void CCfgPageCustomHandlers::DeleteCurrent()
{
    if (SelectedRow < 0 || SelectedRow >= static_cast<int>(Handlers.size()))
        return;

    Salamander::FileAssociations::CFileAssociationModel associations;
    if (!Salamander::FileAssociations::CopyCanonicalAssociationsForConfiguration(
            &associations, NULL))
    {
        SalMessageBox(HWindow, LoadStr(IDS_CUSTOM_HANDLER_ASSOCIATIONS_UNAVAILABLE),
                      LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
        return;
    }
    const Salamander::FileAssociations::TargetKind targetKind = Viewers
        ? Salamander::FileAssociations::TargetKind::CustomViewer
        : Salamander::FileAssociations::TargetKind::CustomEditor;
    for (size_t i = 0; i < associations.Associations().size(); ++i)
    {
        const Salamander::FileAssociations::Association& association =
            associations.Associations()[i];
        if (association.AssociationTarget.Kind == targetKind &&
            _stricmp(association.AssociationTarget.StableId.c_str(),
                     Handlers[SelectedRow].Id.c_str()) == 0)
        {
            SalMessageBox(HWindow, LoadStr(IDS_CUSTOM_HANDLER_IN_USE),
                          LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
            return;
        }
    }

    if (SalMessageBox(HWindow, LoadStr(IDS_CUSTOM_HANDLER_DELETE_CONFIRM), LoadStr(IDS_QUESTION),
                      MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_DEFBUTTON2 | MB_ICONQUESTION) != IDYES)
        return;

    std::vector<Salamander::FileAssociations::CustomHandler> replacement = Handlers;
    replacement.erase(replacement.begin() + SelectedRow);
    const Salamander::FileAssociations::CustomHandlerKind kind = Viewers
        ? Salamander::FileAssociations::CustomHandlerKind::Viewer
        : Salamander::FileAssociations::CustomHandlerKind::Editor;
    std::string error;
    if (!Salamander::FileAssociations::ReplaceCustomHandlers(kind, replacement, &error))
    {
        SalMessageBox(HWindow, LoadStr(IDS_CUSTOM_HANDLER_INVALID), LoadStr(IDS_ERRORTITLE),
                      MB_OK | MB_ICONEXCLAMATION);
        return;
    }

    Handlers.swap(replacement);
    if (Handlers.empty())
        SelectedRow = -1;
    else if (SelectedRow >= static_cast<int>(Handlers.size()))
        SelectedRow = static_cast<int>(Handlers.size()) - 1;
    AddingNew = FALSE;
    RefreshList();
    LoadSelected();
    UpdateButtons();
}

void CCfgPageCustomHandlers::UpdateButtons()
{
    const BOOL validItem = SelectedRow >= 0 && SelectedRow < static_cast<int>(Handlers.size());
    EnableWindow(GetDlgItem(HWindow, IDB_CUSTOM_HANDLER_DELETE), validItem && !AddingNew);
}

BOOL CCfgPageCustomHandlers::SaveCurrent()
{
    std::vector<char> name(SAL_MAX_PATH), command(SAL_MAX_PATH), arguments(SAL_MAX_PATH), initDir(SAL_MAX_PATH);
    GetDlgItemText(HWindow, IDE_CUSTOM_HANDLER_NAME, name.data(), static_cast<int>(name.size()));
    GetDlgItemText(HWindow, IDE_COMMAND, command.data(), static_cast<int>(command.size()));
    GetDlgItemText(HWindow, IDE_ARGUMENTS, arguments.data(), static_cast<int>(arguments.size()));
    GetDlgItemText(HWindow, IDE_INITDIR, initDir.data(), static_cast<int>(initDir.size()));
    if (name[0] == 0 || command[0] == 0)
    {
        SalMessageBox(HWindow, LoadStr(IDS_CUSTOM_HANDLER_REQUIRED),
                      LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }

    int error1 = 0, error2 = 0;
    if (!ValidateCommandFile(HWindow, command.data(), error1, error2) ||
        !ValidateArguments(HWindow, arguments.data(), error1, error2) ||
        !ValidateInitDir(HWindow, initDir.data(), error1, error2))
        return FALSE;

    // The fields were loaded from the selected row, so saving them edits
    // that row — including when the user renamed it. Looking the row up by
    // the typed name instead would create a new handler with a new ID on
    // rename and leave every association pointing at the old command.
    int existingRow = -1;
    if (!AddingNew && SelectedRow >= 0 && SelectedRow < static_cast<int>(Handlers.size()))
        existingRow = SelectedRow;
    else
        for (size_t i = 0; i < Handlers.size(); ++i)
            if (_stricmp(Handlers[i].Name.c_str(), name.data()) == 0)
            {
                existingRow = static_cast<int>(i);
                break;
            }

    Salamander::FileAssociations::CustomHandler handler;
    if (existingRow >= 0)
        handler.Id = Handlers[existingRow].Id;
    else
    {
        const char* prefix = Viewers ? "custom-viewer-" : "custom-editor-";
        unsigned long nextId = 1;
        for (;; ++nextId)
        {
            char id[64];
            _snprintf_s(id, _countof(id), _TRUNCATE, "%s%lu", prefix, nextId);
            bool used = false;
            for (size_t i = 0; i < Handlers.size(); ++i)
                if (_stricmp(Handlers[i].Id.c_str(), id) == 0)
                    used = true;
            if (!used)
            {
                handler.Id = id;
                break;
            }
        }
    }
    handler.Name = name.data();
    handler.Command = command.data();
    handler.Arguments = arguments.data();
    handler.InitDir = initDir.data();

    std::vector<Salamander::FileAssociations::CustomHandler> replacement = Handlers;
    int savedRow = existingRow;
    if (existingRow >= 0)
        replacement[existingRow] = handler;
    else
    {
        replacement.push_back(handler);
        savedRow = static_cast<int>(replacement.size()) - 1;
    }

    const Salamander::FileAssociations::CustomHandlerKind kind = Viewers
        ? Salamander::FileAssociations::CustomHandlerKind::Viewer
        : Salamander::FileAssociations::CustomHandlerKind::Editor;
    std::string error;
    if (!Salamander::FileAssociations::ReplaceCustomHandlers(kind, replacement, &error))
    {
        SalMessageBox(HWindow,
                      error.find("unique") != std::string::npos
                          ? LoadStr(IDS_CUSTOM_HANDLER_DUPLICATE)
                          : LoadStr(IDS_CUSTOM_HANDLER_INVALID),
                      LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }
    Handlers.swap(replacement);
    SelectedRow = savedRow;
    AddingNew = FALSE;
    RefreshList();
    LoadSelected();
    UpdateButtons();
    // The global handler definition changed immediately above, so rebuild
    // the custom viewer/editor runtime rows now instead of waiting for a
    // later full projection that an unrelated association can block.
    Salamander::FileAssociations::RefreshCustomHandlerAssociationsForLifecycle(NULL);
    return TRUE;
}

bool CCfgPageCustomHandlers::DraftDiffersFromSelectedHandler()
{
    if (HWindow == NULL)
        return false;
    std::vector<char> name(SAL_MAX_PATH), command(SAL_MAX_PATH), arguments(SAL_MAX_PATH), initDir(SAL_MAX_PATH);
    GetDlgItemText(HWindow, IDE_CUSTOM_HANDLER_NAME, name.data(), static_cast<int>(name.size()));
    GetDlgItemText(HWindow, IDE_COMMAND, command.data(), static_cast<int>(command.size()));
    GetDlgItemText(HWindow, IDE_ARGUMENTS, arguments.data(), static_cast<int>(arguments.size()));
    GetDlgItemText(HWindow, IDE_INITDIR, initDir.data(), static_cast<int>(initDir.size()));
    if (AddingNew || SelectedRow < 0 || SelectedRow >= static_cast<int>(Handlers.size()))
        return name[0] != 0 || command[0] != 0 || arguments[0] != 0 || initDir[0] != 0;

    const Salamander::FileAssociations::CustomHandler& handler = Handlers[SelectedRow];
    return strcmp(name.data(), handler.Name.c_str()) != 0 ||
           strcmp(command.data(), handler.Command.c_str()) != 0 ||
           strcmp(arguments.data(), handler.Arguments.c_str()) != 0 ||
           strcmp(initDir.data(), handler.InitDir.c_str()) != 0;
}

void CCfgPageCustomHandlers::SaveDraftIfModified()
{
    if (DraftDiffersFromSelectedHandler())
        SaveCurrent();
}

INT_PTR CCfgPageCustomHandlers::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        HWND list = GetDlgItem(HWindow, IDL_CUSTOM_HANDLERS);
        ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
        DarkModeUpdateListViewColors(list);
        const COLORREF listBackground = Configuration.UseWindowsDarkMode
                                            ? RGB(23, 23, 23) : GetSysColor(COLOR_WINDOW);
        ListView_SetBkColor(list, listBackground);
        ListView_SetTextBkColor(list, listBackground);
        ListView_SetTextColor(list, Configuration.UseWindowsDarkMode
                                        ? RGB(255, 255, 255) : GetSysColor(COLOR_WINDOWTEXT));
        LVCOLUMN column;
        ZeroMemory(&column, sizeof(column));
        column.mask = LVCF_TEXT | LVCF_WIDTH;
        column.cx = WinLibDPIFromLogical(HWindow, 110);
        column.pszText = const_cast<char*>(LoadStr(IDS_CUSTOM_HANDLER_COLUMN_NAME));
        ListView_InsertColumn(list, 0, &column);
        column.cx = WinLibDPIFromLogical(HWindow, 150);
        column.pszText = const_cast<char*>(LoadStr(IDS_CUSTOM_HANDLER_COLUMN_COMMAND));
        ListView_InsertColumn(list, 1, &column);
        column.cx = WinLibDPIFromLogical(HWindow, 145);
        column.pszText = const_cast<char*>(LoadStr(IDS_CUSTOM_HANDLER_COLUMN_ARGUMENTS));
        ListView_InsertColumn(list, 2, &column);
        column.cx = WinLibDPIFromLogical(HWindow, 170);
        column.pszText = const_cast<char*>(LoadStr(IDS_CUSTOM_HANDLER_COLUMN_INITIAL_DIRECTORY));
        ListView_InsertColumn(list, 3, &column);
        SetDlgItemText(HWindow, IDC_CUSTOM_HANDLER_NAME_LABEL, LoadStr(IDS_CUSTOM_HANDLER_NAME));
        SetDlgItemText(HWindow, IDC_CUSTOM_HANDLER_COMMAND_LABEL, LoadStr(IDS_CUSTOM_HANDLER_COMMAND));
        SetDlgItemText(HWindow, IDC_CUSTOM_HANDLER_ARGUMENTS_LABEL, LoadStr(IDS_CUSTOM_HANDLER_ARGUMENTS));
        SetDlgItemText(HWindow, IDC_CUSTOM_HANDLER_INITDIR_LABEL, LoadStr(IDS_CUSTOM_HANDLER_INITIAL_DIRECTORY));
        SetDlgItemText(HWindow, IDC_STATIC_1, LoadStr(IDS_CUSTOM_HANDLER_DETAILS));
        SetDlgItemText(HWindow, IDC_STATIC_2, LoadStr(Viewers ? IDS_CUSTOM_HANDLER_VIEWERS_HELP
                                                              : IDS_CUSTOM_HANDLER_EDITORS_HELP));
        SetDlgItemText(HWindow, IDB_CUSTOM_HANDLER_ADD_NEW, LoadStr(IDS_CUSTOM_HANDLER_ADD_NEW));
        SetDlgItemText(HWindow, IDB_CUSTOM_HANDLER_DELETE, LoadStr(IDS_CUSTOM_HANDLER_DELETE));
        SetDlgItemText(HWindow, IDB_CUSTOM_HANDLER_SAVE, LoadStr(IDS_CUSTOM_HANDLER_SAVE));
        SendMessage(GetDlgItem(HWindow, IDE_CUSTOM_HANDLER_NAME), EM_LIMITTEXT, SAL_MAX_PATH - 1, 0);
        SendMessage(GetDlgItem(HWindow, IDE_COMMAND), EM_LIMITTEXT, SAL_MAX_PATH - 1, 0);
        SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_LIMITTEXT, SAL_MAX_PATH - 1, 0);
        SendMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_LIMITTEXT, SAL_MAX_PATH - 1, 0);
        ChangeToArrowButton(HWindow, IDB_BROWSECOMMAND);
        ChangeToArrowButton(HWindow, IDB_BROWSEARGUMENTS);
        ChangeToArrowButton(HWindow, IDB_BROWSEINITDIR);
        ElasticVerticalLayout(1, IDL_CUSTOM_HANDLERS);
        UpdateButtons();
        break;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDB_CUSTOM_HANDLER_ADD_NEW && HIWORD(wParam) == BN_CLICKED)
        {
            BeginNew();
            return TRUE;
        }
        if (LOWORD(wParam) == IDB_CUSTOM_HANDLER_DELETE && HIWORD(wParam) == BN_CLICKED)
        {
            DeleteCurrent();
            return 0;
        }
        if (LOWORD(wParam) == IDB_CUSTOM_HANDLER_SAVE && HIWORD(wParam) == BN_CLICKED)
        {
            SaveCurrent();
            return 0;
        }
        if (LOWORD(wParam) == IDB_BROWSECOMMAND)
        {
            TrackExecuteMenu(HWindow, IDB_BROWSECOMMAND, IDE_COMMAND, FALSE,
                             CommandExecutes, IDS_EXEFILTER);
            return 0;
        }
        if (LOWORD(wParam) == IDB_BROWSEARGUMENTS)
        {
            TrackExecuteMenu(HWindow, IDB_BROWSEARGUMENTS, IDE_ARGUMENTS, FALSE,
                             ArgumentsExecutes);
            return 0;
        }
        if (LOWORD(wParam) == IDB_BROWSEINITDIR)
        {
            TrackExecuteMenu(HWindow, IDB_BROWSEINITDIR, IDE_INITDIR, FALSE,
                             InitDirExecutes);
            return 0;
        }
        break;
    case WM_NOTIFY:
    {
        NMHDR* header = reinterpret_cast<NMHDR*>(lParam);
        if (header != NULL && header->idFrom == IDL_CUSTOM_HANDLERS &&
            header->code == LVN_ITEMCHANGED)
        {
            NMLISTVIEW* changed = reinterpret_cast<NMLISTVIEW*>(lParam);
            if ((changed->uNewState & LVIS_SELECTED) != 0)
            {
                SelectedRow = changed->iItem;
                AddingNew = FALSE;
                LoadSelected();
                UpdateButtons();
            }
        }
        break;
    }
    }
    const INT_PTR result = CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
    if (uMsg == WM_INITDIALOG || uMsg == WM_SIZE)
    {
        HWND save = GetDlgItem(HWindow, IDB_CUSTOM_HANDLER_SAVE);
        RECT client;
        RECT saveRect;
        if (save != NULL && GetClientRect(HWindow, &client) &&
            GetWindowRect(save, &saveRect))
        {
            MapWindowPoints(NULL, HWindow, reinterpret_cast<POINT*>(&saveRect), 2);
            const int rightMargin = WinLibDPIFromLogical(HWindow, 8);
            SetWindowPos(save, NULL, client.right - rightMargin - (saveRect.right - saveRect.left),
                         saveRect.top, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
        }

        HWND list = GetDlgItem(HWindow, IDL_CUSTOM_HANDLERS);
        RECT listClient;
        if (list != NULL && GetClientRect(list, &listClient) && Header_GetItemCount(ListView_GetHeader(list)) == 4)
        {
            const int width = max(0, listClient.right - listClient.left);
            ListView_SetColumnWidth(list, 0, width * 20 / 100);
            ListView_SetColumnWidth(list, 1, width * 26 / 100);
            ListView_SetColumnWidth(list, 2, width * 24 / 100);
            ListView_SetColumnWidth(list, 3, width - width * 20 / 100 - width * 26 / 100 - width * 24 / 100);
        }
    }
    return result;
}

CCfgPageEditors::CCfgPageEditors()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_EDITORS, IDD_CFGPAGE_EDITORS, PSP_USETITLE, NULL),
      EditorMasks(10, 5)
{
    SourceEditorMasks = MainWindow->EditorMasks;
    EditorMasks.Load(*SourceEditorMasks);
    DisableNotification = FALSE;
    EditLB = NULL;
}

void CCfgPageEditors::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageEditors::Transfer()");
    if (ti.Type == ttDataToWindow)
    {
        Dirty = FALSE;
        int i;
        for (i = 0; i < EditorMasks.Count; i++)
            EditLB->AddItem((INT_PTR)EditorMasks[i]);
        EditLB->SetCurSel(0);
        LoadControls();
        EnableControls();
    }
    else
    {
        SourceEditorMasks->Load(EditorMasks);
    }
}

void CCfgPageEditors::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageEditors::Validate()");
    if (Dirty)
    {
        int i;
        for (i = 0; i < EditorMasks.Count; i++)
        {
            CMaskGroup masks(EditorMasks[i]->Masks->GetMasksString());
            int errorPos1, errorPos2;
            if (!masks.PrepareMasks(errorPos1))
            {
                EditLB->SetCurSel(i);
                SalMessageBox(HWindow, LoadStr(IDS_INCORRECTSYNTAX), LoadStr(IDS_ERRORTITLE),
                              MB_OK | MB_ICONEXCLAMATION);
                ti.ErrorOn(IDL_FILEMASKS);
                PostMessage(HWindow, WM_USER_EDIT, errorPos1, errorPos1 + 1);
                return;
            }

            CEditorMasksItem* item = EditorMasks[i];
            if (!ValidateCommandFile(HWindow, item->Command, errorPos1, errorPos2))
            {
                EditLB->SetCurSel(i);
                ti.ErrorOn(IDE_COMMAND);
                PostMessage(GetDlgItem(HWindow, IDE_COMMAND), EM_SETSEL,
                            errorPos1, errorPos2);
                return;
            }
            if (!ValidateArguments(HWindow, item->Arguments, errorPos1, errorPos2))
            {
                EditLB->SetCurSel(i);
                ti.ErrorOn(IDE_ARGUMENTS);
                PostMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_SETSEL,
                            errorPos1, errorPos2);
                return;
            }
            if (!ValidateInitDir(HWindow, item->InitDir, errorPos1, errorPos2))
            {
                EditLB->SetCurSel(i);
                ti.ErrorOn(IDE_INITDIR);
                PostMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_SETSEL,
                            errorPos1, errorPos2);
                return;
            }
        }
    }
}

void CCfgPageEditors::LoadControls()
{
    CALL_STACK_MESSAGE1("CCfgPageEditors::LoadControls()");
    INT_PTR itemID;
    EditLB->GetCurSelItemID(itemID);
    BOOL empty = FALSE;
    if (itemID == -1)
        empty = TRUE;

    CEditorMasksItem* item = NULL;
    if (!empty)
        item = (CEditorMasksItem*)itemID;
    DisableNotification = TRUE;
    SendMessage(GetDlgItem(HWindow, IDE_COMMAND), EM_LIMITTEXT, MAX_PATH - 1, 0);
    SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_LIMITTEXT, MAX_PATH - 1, 0);
    SendMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_LIMITTEXT, MAX_PATH - 1, 0);
    SendMessage(GetDlgItem(HWindow, IDE_COMMAND), WM_SETTEXT, 0,
                (LPARAM)(empty ? "" : item->Command));
    SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), WM_SETTEXT, 0,
                (LPARAM)(empty ? "" : item->Arguments));
    SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), EM_SETSEL, 0, -1); // so the browse overwrites the content
    SendMessage(GetDlgItem(HWindow, IDE_INITDIR), WM_SETTEXT, 0,
                (LPARAM)(empty ? "" : item->InitDir));
    SendMessage(GetDlgItem(HWindow, IDE_INITDIR), EM_SETSEL, 0, -1); // so the browse overwrites the content
    DisableNotification = FALSE;
}

void CCfgPageEditors::StoreControls()
{
    int index;
    EditLB->GetCurSel(index);
    if (!DisableNotification && index >= 0 && index < EditLB->GetCount())
    {
        Dirty = TRUE;
        CEditorMasksItem* item = EditorMasks[index];

        char command[MAX_PATH];
        char arguments[MAX_PATH];
        char initdir[MAX_PATH];
        SendMessage(GetDlgItem(HWindow, IDE_COMMAND), WM_GETTEXT,
                    MAX_PATH, (LPARAM)command);
        SendMessage(GetDlgItem(HWindow, IDE_ARGUMENTS), WM_GETTEXT,
                    MAX_PATH, (LPARAM)arguments);
        SendMessage(GetDlgItem(HWindow, IDE_INITDIR), WM_GETTEXT,
                    MAX_PATH, (LPARAM)initdir);
        item->Set(item->Masks->GetMasksString(), command, arguments, initdir);
    }
}

void CCfgPageEditors::EnableControls()
{
    CALL_STACK_MESSAGE1("CCfgPageEditors::EnableControls()");
    BOOL validItem = TRUE;
    INT_PTR itemID;
    EditLB->GetCurSelItemID(itemID);
    if (itemID == -1)
        validItem = FALSE;

    EnableWindow(GetDlgItem(HWindow, IDE_COMMAND), validItem);
    EnableWindow(GetDlgItem(HWindow, IDE_ARGUMENTS), validItem);
    EnableWindow(GetDlgItem(HWindow, IDE_INITDIR), validItem);

    EnableWindow(GetDlgItem(HWindow, IDB_BROWSECOMMAND), validItem);
    EnableWindow(GetDlgItem(HWindow, IDB_BROWSEARGUMENTS), validItem);
    EnableWindow(GetDlgItem(HWindow, IDB_BROWSEINITDIR), validItem);
}

INT_PTR
CCfgPageEditors::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CCfgPageEditors::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);

    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        EditLB = new CEditListBox(HWindow, IDL_FILEMASKS);
        if (EditLB == NULL)
            TRACE_E(LOW_MEMORY);
        else
        {
            EditLB->MakeHeader(IDS_MASKSHDR);
            EditLB->EnableDrag(::GetParent(HWindow));
        }
        ChangeToArrowButton(HWindow, IDB_BROWSECOMMAND);
        ChangeToArrowButton(HWindow, IDB_BROWSEARGUMENTS);
        ChangeToArrowButton(HWindow, IDB_BROWSEINITDIR);

        // dialog elements should stretch with the dialog size, set split controls
        ElasticVerticalLayout(1, IDL_FILEMASKS);

        break;
    }

    case WM_USER_EDIT:
    {
        SetFocus(GetDlgItem(HWindow, IDL_FILEMASKS));
        EditLB->OnBeginEdit((int)wParam, (int)lParam);
        return 0;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == EN_CHANGE || HIWORD(wParam) == BN_CLICKED)
        {
            EnableControls();
            StoreControls();
        }

        if (LOWORD(wParam) == IDL_FILEMASKS && HIWORD(wParam) == LBN_SELCHANGE)
        {
            EditLB->OnSelChanged();
            EnableControls();
            LoadControls();
        }

        switch (LOWORD(wParam))
        {
        case IDB_BROWSECOMMAND:
        {
            TrackExecuteMenu(HWindow, IDB_BROWSECOMMAND, IDE_COMMAND, FALSE,
                             CommandExecutes, IDS_EXEFILTER);
            return 0;
        }

        case IDB_BROWSEARGUMENTS:
        {
            TrackExecuteMenu(HWindow, IDB_BROWSEARGUMENTS, IDE_ARGUMENTS, FALSE,
                             ArgumentsExecutes);
            return 0;
        }

        case IDB_BROWSEINITDIR:
        {
            TrackExecuteMenu(HWindow, IDB_BROWSEINITDIR, IDE_INITDIR, FALSE,
                             InitDirExecutes);
            return 0;
        }
        }
        break;
    }

    case WM_NOTIFY:
    {
        /*
      LRESULT result;
      if (EditLB->OnWMNotify(lParam, result)) 
      {
        SetWindowLongPtr(HWindow, DWLP_MSGRESULT, result);
        return 0;
      }
*/
        NMHDR* nmhdr = (NMHDR*)lParam;
        switch (nmhdr->idFrom)
        {
        case IDL_FILEMASKS:
        {
            switch (nmhdr->code)
            {
            case EDTLBN_GETDISPINFO:
            {
                EDTLB_DISPINFO* dispInfo = (EDTLB_DISPINFO*)lParam;
                if (dispInfo->ToDo == edtlbGetData)
                {
                    lstrcpyn(dispInfo->Buffer, ((CEditorMasksItem*)dispInfo->ItemID)->Masks->GetMasksString(), MAX_PATH);
                    SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE);
                    return TRUE;
                }
                else
                {
                    Dirty = TRUE;
                    CEditorMasksItem* item;
                    if (dispInfo->ItemID == -1)
                    {
                        item = new CEditorMasksItem();
                        if (item == NULL)
                        {
                            TRACE_E(LOW_MEMORY);
                            SetWindowLongPtr(HWindow, DWLP_MSGRESULT, TRUE);
                            return TRUE;
                        }
                        EditorMasks.Add(item);
                        item->Set(dispInfo->Buffer, item->Command, item->Arguments, item->InitDir);
                        EditLB->SetItemData((INT_PTR)item);
                    }
                    else
                    {
                        item = (CEditorMasksItem*)dispInfo->ItemID;
                        item->Set(dispInfo->Buffer, item->Command, item->Arguments, item->InitDir);
                    }

                    EnableControls();
                    LoadControls();
                    SetWindowLongPtr(HWindow, DWLP_MSGRESULT, TRUE);
                    return TRUE;
                }
                break;
            }
                /*
            case EDTLBN_MOVEITEM:
            {
              EDTLB_DISPINFO *dispInfo = (EDTLB_DISPINFO *)lParam;
              int index;
              EditLB->GetCurSel(index);
              int srcIndex = index;
              int dstIndex = index + (dispInfo->Up ? -1 : 1);

              char buf[sizeof(CEditorMasksItem)];
              memcpy(buf, EditorMasks[srcIndex], sizeof(CEditorMasksItem));
              memcpy(EditorMasks[srcIndex], EditorMasks[dstIndex], sizeof(CEditorMasksItem));
              memcpy(EditorMasks[dstIndex], buf, sizeof(CEditorMasksItem));

              SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE);  // allow swapping
              return TRUE;
            }
*/
            case EDTLBN_MOVEITEM2:
            {
                EDTLB_DISPINFO* dispInfo = (EDTLB_DISPINFO*)lParam;
                int index;
                EditLB->GetCurSel(index);
                int srcIndex = index;
                int dstIndex = dispInfo->NewIndex;

                char buf[sizeof(CEditorMasksItem)];
                memcpy(buf, EditorMasks[srcIndex], sizeof(CEditorMasksItem));
                if (srcIndex < dstIndex)
                {
                    int i;
                    for (i = srcIndex; i < dstIndex; i++)
                        memcpy(EditorMasks[i], EditorMasks[i + 1], sizeof(CEditorMasksItem));
                }
                else
                {
                    int i;
                    for (i = srcIndex; i > dstIndex; i--)
                        memcpy(EditorMasks[i], EditorMasks[i - 1], sizeof(CEditorMasksItem));
                }
                memcpy(EditorMasks[dstIndex], buf, sizeof(CEditorMasksItem));

                SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE); // allow change
                return TRUE;
            }

            case EDTLBN_DELETEITEM:
            {
                int index;
                EditLB->GetCurSel(index);
                EditorMasks.Delete(index);
                SetWindowLongPtr(HWindow, DWLP_MSGRESULT, FALSE); // allow deletion
                return TRUE;
            }
            }
            break;
        }
        }
        break;
    }

    case WM_DRAWITEM:
    {
        int idCtrl = (int)wParam;
        if (idCtrl == IDL_FILEMASKS)
        {
            EditLB->OnDrawItem(lParam);
            return TRUE;
        }
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageMainWindow
//

CMainWindowIconItem MainWindowIcons[MAINWINDOWICONS_COUNT] =
    {
        {IDI_SALAMANDER_CLASSIC, IDS_SALAMANDERICON_DEFAULT}, // classic default icon
        {IDI_SALAMANDER_RED, IDS_SALAMANDERICON_RED},
        {IDI_SALAMANDER_GREEN, IDS_SALAMANDERICON_GREEN},
        {IDI_SALAMANDER_BLUE, IDS_SALAMANDERICON_BLUE},
        {IDI_SALAMANDER_SAMANDARIN, IDS_SALAMANDERICON_SAMANDARIN},
};

static const char* EXECUTE_TEMPLATE_DEFAULTCOMSPEC = "TemplateDefaultCOMSPEC";
static const char* EXECUTE_TEMPLATE_POWERSHELL = "TemplatePowerShell";
static const char* EXECUTE_TEMPLATE_POWERSHELL7 = "TemplatePowerShell7";
static const char* EXECUTE_TEMPLATE_POWERSHELL7_PATH = "C:\\Program Files\\PowerShell\\7\\pwsh.exe";

static CExecuteItem CommandShellApplicationExecutes[] =
    {
        {EXECUTE_BROWSE, IDS_EXECUTE_BROWSE, EIF_REPLACE_ALL},
        {EXECUTE_SEPARATOR, 0, 0},
        {EXECUTE_WINDIR, IDS_EXECUTE_WINDIR, EIF_VARIABLE},
        {EXECUTE_SYSDIR, IDS_EXECUTE_SYSDIR, EIF_VARIABLE},
        {EXECUTE_SALDIR, IDS_EXECUTE_SALDIR, EIF_VARIABLE},
        {EXECUTE_SEPARATOR, 0, 0},
        {EXECUTE_ENV, IDS_EXECUTE_ENV, EIF_CURSOR_1},
        {EXECUTE_SEPARATOR, 0, 0},
        {EXECUTE_SUBMENUSTART, IDS_EXECUTE_TEMPLATES, 0},
        {EXECUTE_TEMPLATE_DEFAULTCOMSPEC, IDS_EXECUTE_TEMPLATE_DEFAULTCOMSPEC, EIF_NO_INSERT},
        {EXECUTE_TEMPLATE_POWERSHELL, IDS_EXECUTE_TEMPLATE_POWERSHELL, EIF_NO_INSERT},
        {EXECUTE_TEMPLATE_POWERSHELL7, IDS_EXECUTE_TEMPLATE_POWERSHELL7, EIF_NO_INSERT},
        {EXECUTE_SUBMENUEND, 0, 0},
        {EXECUTE_TERMINATOR, 0, 0},
};


static BOOL FileExists(const char* path)
{
    DWORD attrs = GetFileAttributes(path);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static BOOL FileExistsWPath(const wchar_t* path)
{
    DWORD attrs = GetFileAttributesW(path);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static BOOL DirectoryExistsWPath(const wchar_t* path)
{
    DWORD attrs = GetFileAttributesW(path);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

static void AppendPathW(std::wstring& path, const wchar_t* suffix)
{
    if (!path.empty() && path[path.size() - 1] != L'\\')
        path += L'\\';
    path += suffix;
}

static std::string WideToAnsi(const std::wstring& value)
{
    if (value.empty())
        return std::string();
    int len = WideCharToMultiByte(CP_ACP, 0, value.c_str(), (int)value.size(), NULL, 0, NULL, NULL);
    if (len <= 0)
        return std::string();
    std::string out;
    out.resize(len);
    WideCharToMultiByte(CP_ACP, 0, value.c_str(), (int)value.size(), &out[0], len, NULL, NULL);
    return out;
}

static std::string Utf8ToAnsi(const std::string& value)
{
    if (value.empty())
        return std::string();
    int wideLen = MultiByteToWideChar(CP_UTF8, 0, value.c_str(), (int)value.size(), NULL, 0);
    if (wideLen <= 0)
        return value;
    std::wstring wide;
    wide.resize(wideLen);
    MultiByteToWideChar(CP_UTF8, 0, value.c_str(), (int)value.size(), &wide[0], wideLen);
    return WideToAnsi(wide);
}

static BOOL StoreWindowsTerminalPath(char* wtPath, int wtPathSize, const std::wstring& widePath)
{
    std::string path = WideToAnsi(widePath);
    if (path.empty())
        return FALSE;
    lstrcpyn(wtPath, path.c_str(), wtPathSize);
    return TRUE;
}

static BOOL FindWindowsTerminal(char* wtPath, int wtPathSize)
{
    wchar_t widePath[SAL_MAX_PATH];
    DWORD foundLen = SearchPathW(NULL, L"wt.exe", NULL, ARRAYSIZE(widePath), widePath, NULL);
    if (foundLen > 0 && foundLen < ARRAYSIZE(widePath) && StoreWindowsTerminalPath(wtPath, wtPathSize, widePath))
        return TRUE;

    wchar_t localAppData[SAL_MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, SHGFP_TYPE_CURRENT, localAppData) == S_OK)
    {
        std::wstring path = localAppData;
        AppendPathW(path, L"Microsoft\\WindowsApps\\wt.exe");
        if (FileExistsWPath(path.c_str()) && StoreWindowsTerminalPath(wtPath, wtPathSize, path))
            return TRUE;
    }
    wtPath[0] = 0;
    return FALSE;
}

static void AddExistingSettingsPath(std::vector<std::wstring>& paths, const std::wstring& base, const wchar_t* suffix)
{
    std::wstring path = base;
    AppendPathW(path, suffix);
    if (FileExistsWPath(path.c_str()))
        paths.push_back(path);
}

static BOOL ReadTextFileWPath(const wchar_t* path, std::string& text)
{
    HANDLE file = HANDLES_Q(CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL));
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    DWORD size = GetFileSize(file, NULL);
    if (size == INVALID_FILE_SIZE || size > 1024 * 1024)
    {
        HANDLES(CloseHandle(file));
        return FALSE;
    }
    text.resize(size);
    DWORD read = 0;
    BOOL ok = size == 0 ? TRUE : ReadFile(file, &text[0], size, &read, NULL);
    HANDLES(CloseHandle(file));
    if (!ok)
        return FALSE;
    text.resize(read);
    return TRUE;
}

static void AddFragmentJsonFiles(std::vector<std::wstring>& paths, const std::wstring& directory, int depth = 0)
{
    if (depth > 6 || !DirectoryExistsWPath(directory.c_str()))
        return;

    std::wstring mask = directory;
    AppendPathW(mask, L"*");
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW(mask.c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do
    {
        if (wcscmp(data.cFileName, L".") == 0 || wcscmp(data.cFileName, L"..") == 0)
            continue;
        std::wstring child = directory;
        AppendPathW(child, data.cFileName);
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
            AddFragmentJsonFiles(paths, child, depth + 1);
        else
        {
            const wchar_t* ext = wcsrchr(data.cFileName, L'.');
            if (ext != NULL && _wcsicmp(ext, L".json") == 0)
                paths.push_back(child);
        }
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

struct CWindowsTerminalProfile
{
    std::string Name;
    std::string Guid;
    std::string CommandLine;
    std::string Icon;
    std::string Source;
};

static void InferWindowsTerminalProfileCommandLine(CWindowsTerminalProfile& profile);
static BOOL IsWindowsTerminalCommandLineSupported(const CWindowsTerminalProfile& profile);

static BOOL IsJsonEscaped(const std::string& json, size_t pos)
{
    size_t slashCount = 0;
    while (pos > 0 && json[--pos] == '\\')
        slashCount++;
    return (slashCount & 1) != 0;
}

static size_t FindJsonStringEnd(const std::string& json, size_t quote)
{
    for (size_t i = quote + 1; i < json.size(); i++)
        if (json[i] == '"' && !IsJsonEscaped(json, i))
            return i;
    return std::string::npos;
}

static BOOL SkipJsonComment(const std::string& json, size_t& pos)
{
    if (json[pos] != '/' || pos + 1 >= json.size())
        return FALSE;
    if (json[pos + 1] == '/')
    {
        pos += 2;
        while (pos < json.size() && json[pos] != '\r' && json[pos] != '\n')
            pos++;
        return TRUE;
    }
    if (json[pos + 1] == '*')
    {
        pos += 2;
        while (pos + 1 < json.size() && !(json[pos] == '*' && json[pos + 1] == '/'))
            pos++;
        if (pos + 1 < json.size())
            pos++;
        return TRUE;
    }
    return FALSE;
}

static void StripJsonComments(std::string& json)
{
    BOOL inString = FALSE;
    for (size_t i = 0; i < json.size(); i++)
    {
        if (json[i] == '"' && !IsJsonEscaped(json, i))
        {
            inString = !inString;
            continue;
        }
        if (inString || json[i] != '/' || i + 1 >= json.size())
            continue;

        size_t commentStart = i;
        if (SkipJsonComment(json, i))
        {
            for (size_t c = commentStart; c <= i && c < json.size(); c++)
                if (json[c] != '\r' && json[c] != '\n')
                    json[c] = ' ';
        }
    }
}

static size_t FindMatchingJsonChar(const std::string& json, size_t open, char openCh, char closeCh)
{
    int depth = 0;
    for (size_t i = open; i < json.size(); i++)
    {
        if (json[i] == '"')
        {
            i = FindJsonStringEnd(json, i);
            if (i == std::string::npos)
                return std::string::npos;
            continue;
        }
        if (json[i] == openCh)
            depth++;
        else if (json[i] == closeCh && --depth == 0)
            return i;
    }
    return std::string::npos;
}

static void AppendUtf8Codepoint(std::string& value, unsigned code)
{
    if (code < 0x80)
        value.push_back((char)code);
    else if (code < 0x800)
    {
        value.push_back((char)(0xC0 | (code >> 6)));
        value.push_back((char)(0x80 | (code & 0x3F)));
    }
    else
    {
        value.push_back((char)(0xE0 | (code >> 12)));
        value.push_back((char)(0x80 | ((code >> 6) & 0x3F)));
        value.push_back((char)(0x80 | (code & 0x3F)));
    }
}

static int HexDigitValue(char ch)
{
    if (ch >= '0' && ch <= '9')
        return ch - '0';
    if (ch >= 'a' && ch <= 'f')
        return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F')
        return ch - 'A' + 10;
    return -1;
}

static BOOL FindJsonStringProperty(const std::string& json, size_t objectStart, size_t objectEnd, const char* property, std::string& value)
{
    std::string key = "\"";
    key += property;
    key += "\"";
    size_t pos = objectStart;
    while ((pos = json.find(key, pos)) != std::string::npos && pos < objectEnd)
    {
        if (pos > objectStart && (isalnum((unsigned char)json[pos - 1]) || json[pos - 1] == '_'))
        {
            pos += key.size();
            continue;
        }
        size_t colon = json.find(':', pos + key.size());
        if (colon == std::string::npos || colon >= objectEnd)
            return FALSE;
        size_t quote = colon + 1;
        while (quote < objectEnd && (json[quote] == ' ' || json[quote] == '\t' || json[quote] == '\r' || json[quote] == '\n'))
            quote++;
        if (quote >= objectEnd || json[quote] != '"')
            return FALSE;

        value.clear();
        for (size_t i = quote + 1; i < objectEnd; i++)
        {
            char ch = json[i];
            if (ch == '"')
                return TRUE;
            if (ch == '\\' && i + 1 < objectEnd)
            {
                ch = json[++i];
                switch (ch)
                {
                case 'n': ch = '\n'; break;
                case 'r': ch = '\r'; break;
                case 't': ch = '\t'; break;
                case 'u':
                {
                    if (i + 4 < objectEnd)
                    {
                        unsigned code = 0;
                        BOOL ok = TRUE;
                        for (int h = 0; h < 4; h++)
                        {
                            int v = HexDigitValue(json[i + 1 + h]);
                            if (v < 0)
                                ok = FALSE;
                            code = (code << 4) | (unsigned)max(v, 0);
                        }
                        if (ok)
                        {
                            AppendUtf8Codepoint(value, code);
                            i += 4;
                            continue;
                        }
                    }
                    break;
                }
                }
            }
            value.push_back(ch);
        }
        return FALSE;
    }
    return FALSE;
}


static BOOL FindJsonBoolProperty(const std::string& json, size_t objectStart, size_t objectEnd, const char* property, BOOL& value)
{
    std::string key = "\"";
    key += property;
    key += "\"";
    size_t pos = objectStart;
    while ((pos = json.find(key, pos)) != std::string::npos && pos < objectEnd)
    {
        if (pos > objectStart && (isalnum((unsigned char)json[pos - 1]) || json[pos - 1] == '_'))
        {
            pos += key.size();
            continue;
        }
        size_t colon = json.find(':', pos + key.size());
        if (colon == std::string::npos || colon >= objectEnd)
            return FALSE;
        size_t boolStart = colon + 1;
        while (boolStart < objectEnd && (json[boolStart] == ' ' || json[boolStart] == '\t' || json[boolStart] == '\r' || json[boolStart] == '\n'))
            boolStart++;
        if (boolStart + 4 <= objectEnd && memcmp(json.c_str() + boolStart, "true", 4) == 0)
        {
            value = TRUE;
            return TRUE;
        }
        if (boolStart + 5 <= objectEnd && memcmp(json.c_str() + boolStart, "false", 5) == 0)
        {
            value = FALSE;
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

static BOOL FindJsonPropertyObjectOrArray(const std::string& json, size_t objectStart, size_t objectEnd, const char* property,
                                          char openCh, char closeCh, size_t& valueStart, size_t& valueEnd)
{
    std::string key = "\"";
    key += property;
    key += "\"";
    size_t pos = json.find(key, objectStart);
    if (pos == std::string::npos || pos >= objectEnd)
        return FALSE;
    pos = json.find(':', pos + key.size());
    if (pos == std::string::npos || pos >= objectEnd)
        return FALSE;
    pos++;
    while (pos < objectEnd && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n'))
        pos++;
    if (pos >= objectEnd || json[pos] != openCh)
        return FALSE;
    size_t end = FindMatchingJsonChar(json, pos, openCh, closeCh);
    if (end == std::string::npos || end >= objectEnd)
        return FALSE;
    valueStart = pos;
    valueEnd = end;
    return TRUE;
}

static BOOL IsSameWindowsTerminalProfileIdentity(const CWindowsTerminalProfile& profile, const std::string& name, const std::string& guid)
{
    if (!guid.empty() && !profile.Guid.empty())
        return _stricmp(profile.Guid.c_str(), guid.c_str()) == 0;
    return !profile.Name.empty() && _stricmp(profile.Name.c_str(), name.c_str()) == 0;
}

static void AddWindowsTerminalProfileFromObject(const std::string& json, size_t objectStart, size_t objectEnd,
                                                std::vector<CWindowsTerminalProfile>& profiles,
                                                std::vector<CWindowsTerminalProfile>& hiddenProfiles)
{
    std::string name;
    BOOL hasName = FindJsonStringProperty(json, objectStart, objectEnd, "name", name) && !name.empty();
    if (hasName)
        name = Utf8ToAnsi(name);

    std::string guid;
    if (FindJsonStringProperty(json, objectStart, objectEnd, "guid", guid))
        guid = Utf8ToAnsi(guid);

    BOOL hidden = FALSE;
    if (FindJsonBoolProperty(json, objectStart, objectEnd, "hidden", hidden) && hidden)
    {
        if (hasName || !guid.empty())
        {
            CWindowsTerminalProfile hiddenProfile;
            hiddenProfile.Name = name;
            hiddenProfile.Guid = guid;
            hiddenProfiles.push_back(hiddenProfile);
        }
        return;
    }

    if (!hasName)
        return;

    BOOL duplicate = FALSE;
    for (size_t i = 0; i < profiles.size(); i++)
        if (IsSameWindowsTerminalProfileIdentity(profiles[i], name, guid))
            duplicate = TRUE;
    for (size_t i = 0; i < hiddenProfiles.size(); i++)
        if (IsSameWindowsTerminalProfileIdentity(hiddenProfiles[i], name, guid))
            duplicate = TRUE;
    if (duplicate)
        return;

    CWindowsTerminalProfile profile;
    profile.Name = name;
    profile.Guid = guid;
    if (FindJsonStringProperty(json, objectStart, objectEnd, "commandline", profile.CommandLine))
        profile.CommandLine = Utf8ToAnsi(profile.CommandLine);
    if (FindJsonStringProperty(json, objectStart, objectEnd, "icon", profile.Icon))
        profile.Icon = Utf8ToAnsi(profile.Icon);
    if (FindJsonStringProperty(json, objectStart, objectEnd, "source", profile.Source))
        profile.Source = Utf8ToAnsi(profile.Source);
    InferWindowsTerminalProfileCommandLine(profile);
    if (!IsWindowsTerminalCommandLineSupported(profile))
        return;
    profiles.push_back(profile);
}

static BOOL FindNextProfileObjectInArray(const std::string& json, size_t arrayEnd, size_t& pos,
                                         size_t& objectStart, size_t& objectEnd)
{
    while (pos < arrayEnd)
    {
        if (json[pos] == '"')
        {
            pos = FindJsonStringEnd(json, pos);
            if (pos == std::string::npos)
                return FALSE;
        }
        else if (json[pos] == '/')
        {
            if (!SkipJsonComment(json, pos))
                pos++;
        }
        else if (json[pos] == '{')
        {
            objectStart = pos;
            objectEnd = FindMatchingJsonChar(json, objectStart, '{', '}');
            if (objectEnd == std::string::npos || objectEnd > arrayEnd)
                return FALSE;
            pos = objectEnd + 1;
            return TRUE;
        }
        else
            pos++;
    }
    return FALSE;
}

static void CollectProfilesFromArray(const std::string& json, size_t arrayStart, size_t arrayEnd,
                                     std::vector<CWindowsTerminalProfile>& profiles,
                                     std::vector<CWindowsTerminalProfile>& hiddenProfiles)
{
    size_t pos = arrayStart + 1;
    size_t objectStart;
    size_t objectEnd;
    while (FindNextProfileObjectInArray(json, arrayEnd, pos, objectStart, objectEnd))
        AddWindowsTerminalProfileFromObject(json, objectStart, objectEnd, profiles, hiddenProfiles);
}

static void CollectProfilesFromJson(const std::string& json, std::vector<CWindowsTerminalProfile>& profiles,
                                    std::vector<CWindowsTerminalProfile>& hiddenProfiles)
{
    size_t rootEnd = json.size();
    size_t profilesStart;
    size_t profilesEnd;
    if (FindJsonPropertyObjectOrArray(json, 0, rootEnd, "profiles", '{', '}', profilesStart, profilesEnd))
    {
        size_t listStart;
        size_t listEnd;
        if (FindJsonPropertyObjectOrArray(json, profilesStart, profilesEnd, "list", '[', ']', listStart, listEnd))
            CollectProfilesFromArray(json, listStart, listEnd, profiles, hiddenProfiles);
    }
    else if (FindJsonPropertyObjectOrArray(json, 0, rootEnd, "profiles", '[', ']', profilesStart, profilesEnd))
        CollectProfilesFromArray(json, profilesStart, profilesEnd, profiles, hiddenProfiles);
}

static void AddWindowsTerminalSettingsPaths(std::vector<std::wstring>& paths, const std::wstring& localAppData)
{
    // Prefer the settings store used by the normal wt.exe alias; fall back to Preview/unpackaged only when needed.
    size_t before = paths.size();
    AddExistingSettingsPath(paths, localAppData, L"Packages\\Microsoft.WindowsTerminal_8wekyb3d8bbwe\\LocalState\\settings.json");
    if (paths.size() == before)
        AddExistingSettingsPath(paths, localAppData, L"Packages\\Microsoft.WindowsTerminalPreview_8wekyb3d8bbwe\\LocalState\\settings.json");
    if (paths.size() == before)
        AddExistingSettingsPath(paths, localAppData, L"Microsoft\\Windows Terminal\\settings.json");
}

static void CollectWindowsTerminalProfiles(std::vector<CWindowsTerminalProfile>& profiles)
{
    wchar_t localAppData[SAL_MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, SHGFP_TYPE_CURRENT, localAppData) != S_OK)
        return;

    std::vector<CWindowsTerminalProfile> hiddenProfiles;

    std::vector<std::wstring> paths;
    AddWindowsTerminalSettingsPaths(paths, localAppData);

    std::wstring fragments = localAppData;
    AppendPathW(fragments, L"Microsoft\\Windows Terminal\\Fragments");
    AddFragmentJsonFiles(paths, fragments);

    wchar_t programData[SAL_MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_COMMON_APPDATA, NULL, SHGFP_TYPE_CURRENT, programData) == S_OK)
    {
        fragments = programData;
        AppendPathW(fragments, L"Microsoft\\Windows Terminal\\Fragments");
        AddFragmentJsonFiles(paths, fragments);
    }

    for (size_t p = 0; p < paths.size(); p++)
    {
        std::string json;
        if (ReadTextFileWPath(paths[p].c_str(), json))
        {
            StripJsonComments(json);
            CollectProfilesFromJson(json, profiles, hiddenProfiles);
        }
    }
}

static void AppendMenuQuotedArg(char* args, int argsSize, const char* text)
{
    strncat_s(args, argsSize, "\"", _TRUNCATE);
    for (const char* s = text; *s != 0; s++)
    {
        if (*s == '"')
            strncat_s(args, argsSize, "\\\"", _TRUNCATE);
        else
        {
            char ch[2] = {*s, 0};
            strncat_s(args, argsSize, ch, _TRUNCATE);
        }
    }
    strncat_s(args, argsSize, "\"", _TRUNCATE);
}

static void AppendQuotedArgString(std::string& args, const char* text)
{
    args += '"';
    for (const char* s = text; *s != 0; s++)
    {
        if (*s == '"')
            args += "\\\"";
        else
            args += *s;
    }
    args += '"';
}

static const char* FindTextI(const char* text, const char* needle)
{
    size_t needleLen = strlen(needle);
    if (needleLen == 0)
        return text;
    for (const char* s = text; *s != 0; s++)
        if (_strnicmp(s, needle, needleLen) == 0)
            return s;
    return NULL;
}

static BOOL ContainsTextI(const std::string& text, const char* needle)
{
    size_t needleLen = strlen(needle);
    if (needleLen == 0)
        return TRUE;
    for (size_t i = 0; i < text.size(); i++)
        if (_strnicmp(text.c_str() + i, needle, needleLen) == 0)
            return TRUE;
    return FALSE;
}

static void CopyFirstCommandToken(const char* commandLine, char* exe, int exeSize)
{
    exe[0] = 0;
    while (*commandLine == ' ' || *commandLine == '\t')
        commandLine++;
    BOOL quoted = *commandLine == '"';
    if (quoted)
        commandLine++;
    int pos = 0;
    while (*commandLine != 0 && pos < exeSize - 1)
    {
        if (quoted ? *commandLine == '"' : (*commandLine == ' ' || *commandLine == '\t'))
            break;
        exe[pos++] = *commandLine++;
    }
    exe[pos] = 0;
}

static BOOL ContainsCommandLineSwitch(const std::string& commandLine, const char* sw)
{
    size_t swLen = strlen(sw);
    for (size_t i = 0; i < commandLine.size(); i++)
    {
        if ((i == 0 || commandLine[i - 1] == ' ' || commandLine[i - 1] == '\t' || commandLine[i - 1] == '"') &&
            _strnicmp(commandLine.c_str() + i, sw, swLen) == 0 &&
            (commandLine[i + swLen] == 0 || commandLine[i + swLen] == ' ' || commandLine[i + swLen] == '\t' || commandLine[i + swLen] == '"'))
            return TRUE;
    }
    return FALSE;
}

static BOOL IsBashLikeCommandLine(const std::string& commandLine)
{
    return ContainsTextI(commandLine, "bash") || ContainsTextI(commandLine, "sh.exe") ||
           ContainsTextI(commandLine, "zsh") || ContainsTextI(commandLine, "cygwin") ||
           ContainsTextI(commandLine, "git-bash") || ContainsTextI(commandLine, "mingw") ||
           ContainsTextI(commandLine, "msys");
}

static BOOL IsWindowsTerminalCommandLineSupported(const CWindowsTerminalProfile& profile)
{
    return !profile.CommandLine.empty() &&
           (ContainsTextI(profile.CommandLine, "pwsh") || ContainsTextI(profile.CommandLine, "powershell") ||
            ContainsTextI(profile.CommandLine, "cmd") || ContainsTextI(profile.CommandLine, "wsl") ||
            IsBashLikeCommandLine(profile.CommandLine));
}

static void AppendProfileCommandLine(char* args, int argsSize, const std::string& commandLine);

static const char* FindCommandLineSwitch(const std::string& commandLine, const char* sw)
{
    size_t swLen = strlen(sw);
    for (size_t i = 0; i < commandLine.size(); i++)
    {
        if ((i == 0 || commandLine[i - 1] == ' ' || commandLine[i - 1] == '\t' || commandLine[i - 1] == '"') &&
            _strnicmp(commandLine.c_str() + i, sw, swLen) == 0 &&
            (commandLine[i + swLen] == 0 || commandLine[i + swLen] == ' ' || commandLine[i + swLen] == '\t' || commandLine[i + swLen] == '"'))
            return commandLine.c_str() + i;
    }
    return NULL;
}

static BOOL AppendComposedBashCommand(char* args, int argsSize, const std::string& commandLine)
{
    const char* commandSwitch = FindCommandLineSwitch(commandLine, "-lc");
    if (commandSwitch == NULL)
        commandSwitch = FindCommandLineSwitch(commandLine, "-c");
    if (commandSwitch == NULL)
        return FALSE;

    const char* commandArgument = commandSwitch;
    while (*commandArgument != 0 && *commandArgument != ' ' && *commandArgument != '\t')
        commandArgument++;
    while (*commandArgument == ' ' || *commandArgument == '\t')
        commandArgument++;
    if (*commandArgument != '"')
        return FALSE;

    const char* commandEnd = commandArgument + 1;
    BOOL escaped = FALSE;
    while (*commandEnd != 0)
    {
        if (!escaped && *commandEnd == '"')
            break;
        escaped = !escaped && *commandEnd == '\\';
        if (*commandEnd != '\\')
            escaped = FALSE;
        commandEnd++;
    }
    if (*commandEnd != '"')
        return FALSE;

    AppendProfileCommandLine(args, argsSize, std::string(commandLine.c_str(), commandEnd - commandLine.c_str()));
    strncat_s(args, argsSize, "; eval {command}", _TRUNCATE);
    strncat_s(args, argsSize, commandEnd, _TRUNCATE);
    return TRUE;
}

static void AppendBashCommandExecution(char* args, int argsSize, const std::string& commandLine)
{
    // Git Bash/Cygwin/MSYS Windows Terminal profiles usually keep startup flags in the
    // profile commandline.  Do not append {command} as a positional script argument;
    // ask the shell to execute it explicitly.  If the profile already has -c/-lc, merge
    // Salamander's command into that existing shell command string.
    if (AppendComposedBashCommand(args, argsSize, commandLine))
        return;

    AppendProfileCommandLine(args, argsSize, commandLine);
    if (ContainsCommandLineSwitch(commandLine, "--login") || ContainsCommandLineSwitch(commandLine, "-l"))
        strncat_s(args, argsSize, " -c \"eval {command}\"", _TRUNCATE);
    else
        strncat_s(args, argsSize, " -lc \"eval {command}\"", _TRUNCATE);
}

static void AppendProfileCommandLine(char* args, int argsSize, const std::string& commandLine)
{
    const char* start = commandLine.c_str();
    while (*start == ' ' || *start == '\t')
        start++;
    strncat_s(args, argsSize, " ", _TRUNCATE);
    if (*start == '"')
    {
        strncat_s(args, argsSize, start, _TRUNCATE);
        return;
    }

    const char* tokenEnd = start;
    BOOL firstTokenCanBePathWithSpaces = FALSE;
    while (*tokenEnd != 0 && *tokenEnd != ' ' && *tokenEnd != '\t')
    {
        if (*tokenEnd == ':' || *tokenEnd == '\\' || *tokenEnd == '/')
            firstTokenCanBePathWithSpaces = TRUE;
        tokenEnd++;
    }

    if (firstTokenCanBePathWithSpaces)
    {
        // Only complete and quote the launcher token.  Do not scan into later
        // arguments such as cmd.exe /k "...\VsDevCmd.bat", where the .bat is an
        // initializer argument rather than the Windows Terminal commandline launcher.
        const char* searchEnd = start;
        while (*searchEnd != 0 && *searchEnd != '"')
            searchEnd++;

        const char* extensions[] = {".exe", ".cmd", ".bat", ".com"};
        const char* exeEnd = NULL;
        for (int e = 0; e < _countof(extensions); e++)
        {
            const char* found = FindTextI(start, extensions[e]);
            if (found != NULL && found < searchEnd && (exeEnd == NULL || found < exeEnd))
                exeEnd = found + strlen(extensions[e]);
        }
        if (exeEnd != NULL)
        {
            BOOL needsQuotes = FALSE;
            for (const char* s = start; s < exeEnd; s++)
                if (*s == ' ' || *s == '\t')
                    needsQuotes = TRUE;
            if (needsQuotes)
            {
                strncat_s(args, argsSize, "\"", _TRUNCATE);
                size_t len = exeEnd - start;
                std::string exe(start, len);
                strncat_s(args, argsSize, exe.c_str(), _TRUNCATE);
                strncat_s(args, argsSize, "\"", _TRUNCATE);
                strncat_s(args, argsSize, exeEnd, _TRUNCATE);
                return;
            }
        }
    }
    strncat_s(args, argsSize, start, _TRUNCATE);
}

static void InferWindowsTerminalProfileCommandLine(CWindowsTerminalProfile& profile)
{
    if (!profile.CommandLine.empty())
        return;
    if (ContainsTextI(profile.Source, "Windows.Terminal.PowershellCore") ||
        ContainsTextI(profile.Name, "PowerShell 7") || ContainsTextI(profile.Name, "pwsh"))
        profile.CommandLine = "pwsh.exe";
    else if (ContainsTextI(profile.Source, "Windows.Terminal.WindowsPowerShell") ||
             ContainsTextI(profile.Name, "Windows PowerShell"))
        profile.CommandLine = "powershell.exe";
    else if (ContainsTextI(profile.Name, "PowerShell"))
        profile.CommandLine = "pwsh.exe";
    else if (ContainsTextI(profile.Name, "Command Prompt") || ContainsTextI(profile.Name, "cmd"))
        profile.CommandLine = "cmd.exe";
    else if (ContainsTextI(profile.Name, "Ubuntu") || ContainsTextI(profile.Name, "Debian") ||
             ContainsTextI(profile.Name, "SLES") || ContainsTextI(profile.Name, "kali") ||
             ContainsTextI(profile.Source, "Windows.Terminal.Wsl"))
    {
        profile.CommandLine = "wsl.exe -d ";
        AppendQuotedArgString(profile.CommandLine, profile.Name.c_str());
    }
}

static void AppendWindowsTerminalProfileCommand(char* args, int argsSize, const CWindowsTerminalProfile& profile)
{
    if (IsBashLikeCommandLine(profile.CommandLine))
    {
        AppendBashCommandExecution(args, argsSize, profile.CommandLine);
        return;
    }

    AppendProfileCommandLine(args, argsSize, profile.CommandLine);
    if (ContainsTextI(profile.CommandLine, "pwsh") || ContainsTextI(profile.CommandLine, "powershell"))
    {
        if (ContainsCommandLineSwitch(profile.CommandLine, "-Command") ||
            ContainsCommandLineSwitch(profile.CommandLine, "-CommandWithArgs") ||
            ContainsCommandLineSwitch(profile.CommandLine, "-c"))
            strncat_s(args, argsSize, " \"; {command}\"", _TRUNCATE);
        else
            strncat_s(args, argsSize, " -NoExit -Command \"& {command}\"", _TRUNCATE);
    }
    else if (ContainsTextI(profile.CommandLine, "cmd"))
    {
        if (ContainsCommandLineSwitch(profile.CommandLine, "/K") || ContainsCommandLineSwitch(profile.CommandLine, "/C"))
            strncat_s(args, argsSize, " & \"{command}\"", _TRUNCATE);
        else
            strncat_s(args, argsSize, " /K \"{command}\"", _TRUNCATE);
    }
    else if (ContainsTextI(profile.CommandLine, "wsl"))
        strncat_s(args, argsSize, " --exec sh -lc \"eval {command}\"", _TRUNCATE);
}

static void SetWindowsTerminalProfileTemplate(HWND hWindow, const char* wtPath, const CWindowsTerminalProfile& profile)
{
    char args[CONFIG_COMMANDLINEARGS_MAXLEN];
    lstrcpyn(args, "-d . -p ", ARRAYSIZE(args));
    AppendMenuQuotedArg(args, ARRAYSIZE(args), !profile.Guid.empty() ? profile.Guid.c_str() : profile.Name.c_str());
    AppendWindowsTerminalProfileCommand(args, ARRAYSIZE(args), profile);

    SetDlgItemText(hWindow, IDC_CMDLINEAPP_PATH, wtPath[0] != 0 ? wtPath : "wt.exe");
    SetDlgItemText(hWindow, IDC_CMDLINEAPP_ARGS, args);
}

static int GetMenuIconSize()
{
    return GetIconSizeForSystemDPI(ICONSIZE_16);
}

HBITMAP CreateMenuBitmapFromIcon(HICON hIcon)
{
    if (hIcon == NULL)
        return NULL;
    int iconSize = GetMenuIconSize();
    HDC hDC = HANDLES(GetDC(NULL));
    if (hDC == NULL)
        return NULL;
    HDC hMemDC = HANDLES(CreateCompatibleDC(hDC));
    HANDLES(ReleaseDC(NULL, hDC));
    if (hMemDC == NULL)
        return NULL;

    BITMAPINFOHEADER bmhdr;
    memset(&bmhdr, 0, sizeof(bmhdr));
    bmhdr.biSize = sizeof(bmhdr);
    bmhdr.biWidth = iconSize;
    bmhdr.biHeight = -iconSize;
    bmhdr.biPlanes = 1;
    bmhdr.biBitCount = 32;
    bmhdr.biCompression = BI_RGB;
    void* bits = NULL;
    HBITMAP hBitmap = HANDLES(CreateDIBSection(hMemDC, (CONST BITMAPINFO*)&bmhdr, DIB_RGB_COLORS, &bits, NULL, 0));
    BOOL drawn = FALSE;
    if (hBitmap != NULL && bits != NULL)
    {
        memset(bits, 0, static_cast<size_t>(iconSize) * iconSize * 4);
        HGDIOBJ hOldBitmap = SelectObject(hMemDC, hBitmap);
        if (hOldBitmap != NULL)
        {
            drawn = DrawIconEx(hMemDC, 0, 0, hIcon, iconSize, iconSize, 0, NULL, DI_NORMAL);
            SelectObject(hMemDC, hOldBitmap);
        }
    }
    HANDLES(DeleteDC(hMemDC));
    if (!drawn && hBitmap != NULL)
    {
        HANDLES(DeleteObject(hBitmap));
        hBitmap = NULL;
    }
    return hBitmap;
}


static HBITMAP LoadBuiltinShellSVG(const char* svgName)
{
    HBITMAP hBitmap = NULL;
    RenderSVGIconBitmap(svgName, GetMenuIconSize(), TRUE, &hBitmap);
    return hBitmap;
}

static BOOL IsDeveloperProfile(const CWindowsTerminalProfile& profile)
{
    return ContainsTextI(profile.Name, "Developer ") &&
           (ContainsTextI(profile.Name, "Visual Studio") || ContainsTextI(profile.Name, " VS"));
}

static HBITMAP ComposeVisualStudioOverlay(HBITMAP hBase)
{
    HBITMAP hVisualStudio = LoadBuiltinShellSVG("VisualStudio");
    if (hBase == NULL || hVisualStudio == NULL)
    {
        if (hVisualStudio != NULL)
            HANDLES(DeleteObject(hVisualStudio));
        return hBase;
    }

    HDC hDC = HANDLES(GetDC(NULL));
    HDC hDstDC = HANDLES(CreateCompatibleDC(hDC));
    HDC hSrcDC = HANDLES(CreateCompatibleDC(hDC));
    HBITMAP hOldDst = (HBITMAP)SelectObject(hDstDC, hBase);
    HBITMAP hOldSrc = (HBITMAP)SelectObject(hSrcDC, hVisualStudio);
    BLENDFUNCTION bf;
    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;
    int iconSize = GetMenuIconSize();
    int overlaySize = max(1, iconSize / 2);
    AlphaBlend(hDstDC, iconSize - overlaySize, iconSize - overlaySize, overlaySize, overlaySize,
               hSrcDC, 0, 0, iconSize, iconSize, bf);
    SelectObject(hSrcDC, hOldSrc);
    SelectObject(hDstDC, hOldDst);
    HANDLES(DeleteDC(hSrcDC));
    HANDLES(DeleteDC(hDstDC));
    HANDLES(ReleaseDC(NULL, hDC));
    HANDLES(DeleteObject(hVisualStudio));
    return hBase;
}

static HBITMAP LoadBuiltinWindowsTerminalProfileBitmap(const CWindowsTerminalProfile& profile)
{
    HBITMAP hBitmap = NULL;
    if (ContainsTextI(profile.Name, "Azure Cloud Shell"))
        hBitmap = LoadBuiltinShellSVG("AzureCloudShell");
    else if (ContainsTextI(profile.CommandLine, "pwsh") || ContainsTextI(profile.Name, "PowerShell 7"))
        hBitmap = LoadBuiltinShellSVG("PowerShell");
    else if (ContainsTextI(profile.CommandLine, "powershell") || ContainsTextI(profile.Name, "Windows PowerShell"))
        hBitmap = LoadBuiltinShellSVG("WindowsPowerShell");
    else if (ContainsTextI(profile.Name, "PowerShell"))
        hBitmap = LoadBuiltinShellSVG("PowerShell");

    if (IsDeveloperProfile(profile))
    {
        if (hBitmap == NULL)
        {
            CWindowsTerminalProfile inferred = profile;
            InferWindowsTerminalProfileCommandLine(inferred);
            if (ContainsTextI(inferred.CommandLine, "cmd"))
                hBitmap = LoadBuiltinShellSVG("CommandPrompt");
            else if (ContainsTextI(inferred.CommandLine, "powershell"))
                hBitmap = LoadBuiltinShellSVG("WindowsPowerShell");
            else if (ContainsTextI(inferred.CommandLine, "pwsh"))
                hBitmap = LoadBuiltinShellSVG("PowerShell");
        }
        hBitmap = ComposeVisualStudioOverlay(hBitmap);
    }
    return hBitmap;
}

static int GetWindowsTerminalProfileImageIndex(const CWindowsTerminalProfile& profile)
{
    if (IsDeveloperProfile(profile))
        return -1; // developer profiles use composed base-shell + Visual Studio overlay bitmaps
    if (ContainsTextI(profile.Name, "Command Prompt") || ContainsTextI(profile.Name, "cmd"))
        return IDX_TB_COMMANDPROMPT;
    if (ContainsTextI(profile.Name, "Azure Cloud Shell"))
        return IDX_TB_AZURECLOUDSHELL;
    if (_stricmp(profile.Name.c_str(), "PowerShell") == 0 ||
        ContainsTextI(profile.CommandLine, "pwsh") || ContainsTextI(profile.Name, "PowerShell 7"))
        return IDX_TB_POWERSHELL;
    if (ContainsTextI(profile.CommandLine, "powershell") || ContainsTextI(profile.Name, "Windows PowerShell"))
        return IDX_TB_WINDOWSPOWERSHELL;
    if (ContainsTextI(profile.Name, "PowerShell"))
        return IDX_TB_POWERSHELL;
    return -1;
}

static HBITMAP LoadWindowsTerminalProfileBitmap(const CWindowsTerminalProfile& profile)
{
    HBITMAP hBuiltin = LoadBuiltinWindowsTerminalProfileBitmap(profile);
    if (hBuiltin != NULL)
        return hBuiltin;

    SHFILEINFO shfi;
    memset(&shfi, 0, sizeof(shfi));
    if (!profile.Icon.empty() && FileExists(profile.Icon.c_str()) &&
        SHGetFileInfo(profile.Icon.c_str(), 0, &shfi, sizeof(shfi), SHGFI_ICON | SHGFI_SMALLICON) != 0)
    {
        HBITMAP hBitmap = CreateMenuBitmapFromIcon(shfi.hIcon);
        DestroyIcon(shfi.hIcon);
        return hBitmap;
    }
    if (!profile.CommandLine.empty())
    {
        char exe[SAL_MAX_PATH];
        CopyFirstCommandToken(profile.CommandLine.c_str(), exe, ARRAYSIZE(exe));
        if (FileExists(exe) && SHGetFileInfo(exe, 0, &shfi, sizeof(shfi), SHGFI_ICON | SHGFI_SMALLICON) != 0)
        {
            HBITMAP hBitmap = CreateMenuBitmapFromIcon(shfi.hIcon);
            DestroyIcon(shfi.hIcon);
            return hBitmap;
        }
    }
    return NULL;
}


static HICON CreateIconFromBitmap(HBITMAP hColorBitmap, int iconSize)
{
    if (hColorBitmap == NULL)
        return NULL;

    const int maskStride = ((iconSize + 15) / 16) * 2;
    BYTE* maskBits = (BYTE*)calloc(maskStride, iconSize);
    if (maskBits == NULL)
        return NULL;

    BITMAP bitmap;
    memset(&bitmap, 0, sizeof(bitmap));
    if (GetObject(hColorBitmap, sizeof(bitmap), &bitmap) == sizeof(bitmap) &&
        bitmap.bmBits != NULL && bitmap.bmBitsPixel == 32)
    {
        BYTE* colorBits = (BYTE*)bitmap.bmBits;
        int width = min(iconSize, bitmap.bmWidth);
        int height = min(iconSize, abs(bitmap.bmHeight));
        for (int y = 0; y < height; y++)
        {
            BYTE* src = colorBits + y * bitmap.bmWidthBytes;
            BYTE* dst = maskBits + y * maskStride;
            for (int x = 0; x < width; x++)
            {
                BYTE alpha = src[x * 4 + 3];
                if (alpha < 16)
                    dst[x / 8] |= 0x80 >> (x % 8); // 1 means transparent in an icon mask
            }
        }
    }

    HBITMAP hMaskBitmap = HANDLES(CreateBitmap(iconSize, iconSize, 1, 1, maskBits));
    free(maskBits);
    if (hMaskBitmap == NULL)
        return NULL;

    ICONINFO iconInfo;
    memset(&iconInfo, 0, sizeof(iconInfo));
    iconInfo.fIcon = TRUE;
    iconInfo.hbmMask = hMaskBitmap;
    iconInfo.hbmColor = hColorBitmap;
    HICON hIcon = CreateIconIndirect(&iconInfo);
    HANDLES(DeleteObject(hMaskBitmap));
    return hIcon;
}

static HICON CreateMenuIconFromBitmap(HBITMAP hBitmap)
{
    if (hBitmap == NULL)
        return NULL;

    HICON hIcon = CreateIconFromBitmap(hBitmap, GetMenuIconSize());
    HANDLES(DeleteObject(hBitmap));
    return hIcon;
}

static HICON AddMenuIcon(std::vector<HICON>& icons, HICON hIcon)
{
    if (hIcon != NULL)
        icons.push_back(hIcon);
    return hIcon;
}

static void DestroyMenuIcons(std::vector<HICON>& icons)
{
    for (size_t i = 0; i < icons.size(); i++)
        DestroyIcon(icons[i]);
    icons.clear();
}

static BOOL InsertCommandShellMenuItem(CMenuPopup* popup, DWORD id, const char* text, int imageIndex = -1, HICON hIcon = NULL, CMenuPopup* subMenu = NULL)
{
    MENU_ITEM_INFO mii;
    memset(&mii, 0, sizeof(mii));
    mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_STATE;
    mii.Type = MENU_TYPE_STRING;
    mii.ID = id;
    mii.String = (char*)text;
    mii.State = 0;
    if (imageIndex >= 0)
    {
        mii.Mask |= MENU_MASK_IMAGEINDEX;
        mii.ImageIndex = imageIndex;
    }
    else if (hIcon != NULL)
    {
        mii.Mask |= MENU_MASK_ICON;
        mii.HIcon = hIcon;
    }
    if (subMenu != NULL)
    {
        mii.Mask |= MENU_MASK_SUBMENU;
        mii.SubMenu = subMenu;
    }
    return popup->InsertItem(0xFFFFFFFF, TRUE, &mii);
}

static BOOL InsertCommandShellMenuSeparator(CMenuPopup* popup)
{
    MENU_ITEM_INFO mii;
    memset(&mii, 0, sizeof(mii));
    mii.Mask = MENU_MASK_TYPE;
    mii.Type = MENU_TYPE_SEPARATOR;
    return popup->InsertItem(0xFFFFFFFF, TRUE, &mii);
}

static CMenuPopup* NewCommandShellMenuPopup()
{
#ifdef new
#undef new
#define RESTORE_DEBUG_NEW_MACRO
#endif
    CMenuPopup* popup = new (std::nothrow) CMenuPopup();
#ifdef RESTORE_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_DEBUG_NEW_MACRO
#endif
    return popup;
}

static const CExecuteItem* TrackCommandShellApplicationMenu(HWND hWindow, std::string& wtProfile)
{
    char wtPath[SAL_MAX_PATH];
    std::vector<CWindowsTerminalProfile> wtProfiles;
    if (FindWindowsTerminal(wtPath, ARRAYSIZE(wtPath)))
        CollectWindowsTerminalProfiles(wtProfiles);

    HWND hButton = GetDlgItem(hWindow, IDC_CMDLINEAPP_BROWSE);
    RECT r;
    GetWindowRect(hButton, &r);

    std::vector<HICON> menuIcons;

    CMenuPopup popup;
    CMenuPopup* templatesPopup = NewCommandShellMenuPopup();
    CMenuPopup* windowsTerminalPopup = NewCommandShellMenuPopup();
    if (templatesPopup == NULL || windowsTerminalPopup == NULL)
    {
        if (templatesPopup != NULL)
            delete templatesPopup;
        if (windowsTerminalPopup != NULL)
            delete windowsTerminalPopup;
        return NULL;
    }

    popup.SetImageList(HGrayToolBarImageList);
    popup.SetHotImageList(HHotToolBarImageList);
    templatesPopup->SetImageList(HGrayToolBarImageList);
    templatesPopup->SetHotImageList(HHotToolBarImageList);
    windowsTerminalPopup->SetImageList(HGrayToolBarImageList);
    windowsTerminalPopup->SetHotImageList(HHotToolBarImageList);

    InsertCommandShellMenuItem(&popup, 1, LoadStr(IDS_EXECUTE_BROWSE));
    InsertCommandShellMenuSeparator(&popup);
    InsertCommandShellMenuItem(&popup, 3, LoadStr(IDS_EXECUTE_WINDIR));
    InsertCommandShellMenuItem(&popup, 4, LoadStr(IDS_EXECUTE_SYSDIR));
    InsertCommandShellMenuItem(&popup, 5, LoadStr(IDS_EXECUTE_SALDIR));
    InsertCommandShellMenuSeparator(&popup);
    InsertCommandShellMenuItem(&popup, 7, LoadStr(IDS_EXECUTE_ENV));
    InsertCommandShellMenuSeparator(&popup);

    InsertCommandShellMenuItem(templatesPopup, 100, LoadStr(IDS_EXECUTE_TEMPLATE_DEFAULTCOMSPEC), IDX_TB_COMMANDPROMPT);
    InsertCommandShellMenuItem(templatesPopup, 101, LoadStr(IDS_EXECUTE_TEMPLATE_POWERSHELL), IDX_TB_WINDOWSPOWERSHELL);
    if (FileExists(EXECUTE_TEMPLATE_POWERSHELL7_PATH))
        InsertCommandShellMenuItem(templatesPopup, 102, LoadStr(IDS_EXECUTE_TEMPLATE_POWERSHELL7), IDX_TB_POWERSHELL);

    if (!wtProfiles.empty())
    {
        InsertCommandShellMenuSeparator(templatesPopup);
        for (size_t i = 0; i < wtProfiles.size(); i++)
        {
            UINT id = 200 + (UINT)i;
            int imageIndex = GetWindowsTerminalProfileImageIndex(wtProfiles[i]);
            HICON hIcon = NULL;
            if (imageIndex < 0)
                hIcon = AddMenuIcon(menuIcons, CreateMenuIconFromBitmap(LoadWindowsTerminalProfileBitmap(wtProfiles[i])));
            InsertCommandShellMenuItem(windowsTerminalPopup, id, wtProfiles[i].Name.c_str(), imageIndex, hIcon);
        }
        InsertCommandShellMenuItem(templatesPopup, 0, LoadStr(IDS_EXECUTE_WINDOWS_TERMINAL), IDX_TB_WINDOWSTERMINAL, NULL, windowsTerminalPopup);
        windowsTerminalPopup = NULL; // ownership moved to templatesPopup
    }
    InsertCommandShellMenuItem(&popup, 0, LoadStr(IDS_EXECUTE_TEMPLATES), -1, NULL, templatesPopup);
    templatesPopup = NULL; // ownership moved to popup
    if (windowsTerminalPopup != NULL)
    {
        delete windowsTerminalPopup;
        windowsTerminalPopup = NULL;
    }

    DWORD cmd = popup.Track(MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON,
                            r.right, r.top, hWindow, &r);
    DestroyMenuIcons(menuIcons);

    if (cmd == 0)
    {
        return NULL;
    }
    if (cmd == 1)
    {
        BrowseCommand(hWindow, IDC_CMDLINEAPP_PATH, IDS_EXEFILTER);
        return NULL;
    }
    if (cmd >= 200 && cmd < 200 + wtProfiles.size())
    {
        wtProfile = wtProfiles[cmd - 200].Name;
        SetWindowsTerminalProfileTemplate(hWindow, wtPath, wtProfiles[cmd - 200]);
        return NULL;
    }
    if (cmd == 3 || cmd == 4 || cmd == 5 || cmd == 7)
    {
        const char* text = cmd == 3 ? "$(WinDir)" : cmd == 4 ? "$(SysDir)" : cmd == 5 ? "$(SalDir)" : "$[]";
        HWND hEdit = GetDlgItem(hWindow, IDC_CMDLINEAPP_PATH);
        SendMessage(hEdit, EM_REPLACESEL, TRUE, (LPARAM)text);
        if (cmd == 7)
        {
            DWORD start;
            DWORD end;
            SendMessage(hEdit, EM_GETSEL, (WPARAM)&start, (LPARAM)&end);
            SendMessage(hEdit, EM_SETSEL, end - 1, end - 1);
        }
        SetFocus(hEdit);
        return NULL;
    }
    static CExecuteItem selected;
    selected.Keyword = "";
    selected.Flags = EIF_NO_INSERT;
    selected.NameResID = cmd == 100 ? IDS_EXECUTE_TEMPLATE_DEFAULTCOMSPEC :
                         cmd == 101 ? IDS_EXECUTE_TEMPLATE_POWERSHELL : IDS_EXECUTE_TEMPLATE_POWERSHELL7;
    return &selected;
}

#define COMMAND_SHELL_PLACEHOLDER_SUBCLASS_ID 1

static void PaintCommandShellPlaceholder(HWND hWindow, HFONT hPlaceholderFont)
{
    if (GetWindowTextLength(hWindow) != 0)
        return;
    if (GetDlgCtrlID(hWindow) == IDC_CMDLINEAPP_ARGS && IsWindowEnabled(hWindow))
        return;

    HDC hDC = GetDC(hWindow);
    if (hDC == NULL)
        return;

    RECT r;
    SendMessage(hWindow, EM_GETRECT, 0, (LPARAM)&r);
    SetBkMode(hDC, TRANSPARENT);
    SetTextColor(hDC, DarkModeShouldUseDarkColors() ? RGB(0xA0, 0xA0, 0xA0)
                                                     : GetSysColor(COLOR_GRAYTEXT));

    HFONT hOldFont = NULL;
    if (hPlaceholderFont != NULL)
        hOldFont = (HFONT)SelectObject(hDC, hPlaceholderFont);

    DrawText(hDC, LoadStr(IDS_CMDLINEAPP_PLACEHOLDER), -1, &r,
             DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

    if (hOldFont != NULL)
        SelectObject(hDC, hOldFont);
    ReleaseDC(hWindow, hDC);
}

static LRESULT CALLBACK
CommandShellPlaceholderEditProc(HWND hWindow, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
{
    switch (uMsg)
    {
    case WM_PAINT:
    {
        LRESULT res = DefSubclassProc(hWindow, uMsg, wParam, lParam);
        PaintCommandShellPlaceholder(hWindow, (HFONT)dwRefData);
        return res;
    }

    case WM_CHAR:
    case WM_KEYDOWN:
    case WM_SETTEXT:
    case WM_ENABLE:
    case WM_CUT:
    case WM_PASTE:
    case WM_CLEAR:
    case WM_UNDO:
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
    {
        LRESULT res = DefSubclassProc(hWindow, uMsg, wParam, lParam);
        InvalidateRect(hWindow, NULL, TRUE);
        return res;
    }

    case WM_NCDESTROY:
    {
        RemoveWindowSubclass(hWindow, CommandShellPlaceholderEditProc, uIdSubclass);
        break;
    }
    }

    return DefSubclassProc(hWindow, uMsg, wParam, lParam);
}

CCfgPageMainWindow::CCfgPageMainWindow()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_MAINWINDOW, IDD_CFGPAGE_MAINWINDOW, PSP_USETITLE, NULL)
{
    HIconsList = NULL;
    HCommandShellPlaceholderFont = NULL;
}

CCfgPageMainWindow::~CCfgPageMainWindow()
{
    if (HIconsList != NULL)
        ImageList_Destroy(HIconsList);
    if (HCommandShellPlaceholderFont != NULL)
        HANDLES(DeleteObject(HCommandShellPlaceholderFont));
}

void CCfgPageMainWindow::LoadControls()
{
}

void CCfgPageMainWindow::EnableControls()
{
    BOOL usePrefix = IsDlgButtonChecked(HWindow, IDC_TITLEBAR_PREFIX);
    EnableWindow(GetDlgItem(HWindow, IDC_TITLEBAR_PREFIX_TEXT), usePrefix);

    BOOL hasShellApplication = GetWindowTextLength(GetDlgItem(HWindow, IDC_CMDLINEAPP_PATH)) > 0;
    HWND hArguments = GetDlgItem(HWindow, IDC_CMDLINEAPP_ARGS);
    EnableWindow(hArguments, hasShellApplication);
    if (!hasShellApplication)
        SetWindowText(hArguments, "");
}

void CCfgPageMainWindow::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageMainWindow::Transfer()");

    if (ti.Type == ttDataToWindow)
    {
        int resIDs[3] = {IDS_TITLEBAR_DIRECTORY, IDS_TITLEBAR_COMPOSITE, IDS_TITLEBAR_FULLPATH}; // must correspond with TITLE_BAR_MODE_xxx
        int i;
        for (i = 0; i < 3; i++)
            SendDlgItemMessage(HWindow, IDC_TITLEBAR_MODE, CB_ADDSTRING, 0, (LPARAM)LoadStr(resIDs[i]));
    }

    ti.CheckBox(IDC_STATUSAREA, Configuration.StatusArea);
    ti.CheckBox(IDC_SPLASHSCREEN, Configuration.ShowSplashScreen);
    ti.CheckBox(IDC_TITLEBAR_PATH, Configuration.TitleBarShowPath);
    if (ti.Type == ttDataToWindow)
        SendDlgItemMessage(HWindow, IDC_TITLEBAR_MODE, CB_SETCURSEL, Configuration.TitleBarMode, 0);
    else
        Configuration.TitleBarMode = (int)SendDlgItemMessage(HWindow, IDC_TITLEBAR_MODE, CB_GETCURSEL, 0, 0);

    // back up data so we can detect change
    BOOL oldUseTitleBarPrefix = Configuration.UseTitleBarPrefix;
    char oldTitleBarPrefix[TITLE_PREFIX_MAX];
    lstrcpyn(oldTitleBarPrefix, Configuration.TitleBarPrefix, TITLE_PREFIX_MAX);

    ti.CheckBox(IDC_TITLEBAR_PREFIX, Configuration.UseTitleBarPrefix);
    ti.EditLine(IDC_TITLEBAR_PREFIX_TEXT, Configuration.TitleBarPrefix, TITLE_PREFIX_MAX);
    ti.EditLine(IDC_CMDLINEAPP_PATH, Configuration.CommandLineApplication, SAL_MAX_PATH);
    ti.EditLine(IDC_CMDLINEAPP_ARGS, Configuration.CommandLineArguments, CONFIG_COMMANDLINEARGS_MAXLEN);

    if (ti.Type == ttDataFromWindow)
    {
        // if the user changed prefix settings, remove any command line option
        if (Configuration.UseTitleBarPrefix != oldUseTitleBarPrefix ||
            Configuration.UseTitleBarPrefix && strcmp(Configuration.TitleBarPrefix, oldTitleBarPrefix) != 0)
        {
            Configuration.UseTitleBarPrefixForced = FALSE;
            Configuration.TitleBarPrefixForced[0] = 0;
        }
    }

    int oldMainWindowIconIndex = Configuration.MainWindowIconIndex;
    if (ti.Type == ttDataToWindow)
        SendDlgItemMessage(HWindow, IDC_TITLEBAR_ICON_INDEX, CB_SETCURSEL, Configuration.MainWindowIconIndex, 0);
    else
    {
        Configuration.MainWindowIconIndex = (int)SendDlgItemMessage(HWindow, IDC_TITLEBAR_ICON_INDEX, CB_GETCURSEL, 0, 0);
        if (Configuration.MainWindowIconIndex != oldMainWindowIconIndex)
            Configuration.MainWindowIconIndexForced = -1; // a change occurred, clear any command line option
    }

    if (ti.Type == ttDataToWindow)
    {
        EnableControls();
    }
}

void CCfgPageMainWindow::Validate(CTransferInfo& ti)
{
}

BOOL CCfgPageMainWindow::InitIconCombobox()
{
    HWND hCombo = GetDlgItem(HWindow, IDC_TITLEBAR_ICON_INDEX);

    // get the position of the original combobox
    RECT r;
    GetWindowRect(hCombo, &r);
    POINT p;
    p.x = r.left;
    p.y = r.top;
    ScreenToClient(HWindow, &p);

    // create the EX version capable of displaying an image list
    HWND hNewCombo = CreateWindowEx(0, WC_COMBOBOXEX, NULL,
                                    WS_BORDER | WS_CHILD | CBS_DROPDOWNLIST | WS_TABSTOP,
                                    0, 0, 0, (MAINWINDOWICONS_COUNT + 1) * (r.bottom - r.top), // give it some reserve so the list is not clipped on HDPI
                                    HWindow,
                                    NULL,
                                    HInstance,
                                    NULL);
    SetWindowLongPtr(hNewCombo, GWLP_ID, IDC_TITLEBAR_ICON_INDEX);

    // since Vista, if font aliasing is set to Standard, the combobox had aliased font while the rest of the dialog 
    // had the classic non-aliased one; set the correct font
    HFONT hFont = (HFONT)SendMessage(hCombo, WM_GETFONT, 0, 0);
    SendMessage(hNewCombo, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));

    HIconsList = ImageList_Create(16, 16, GetImageListColorFlags() | ILC_MASK, 0, 1);

    COMBOBOXEXITEM cbei;
    cbei.mask = CBEIF_TEXT | CBEIF_IMAGE | CBEIF_SELECTEDIMAGE;
    int i;
    for (i = 0; i < MAINWINDOWICONS_COUNT; i++)
    {
        HICON hIcon = LoadIcon(HInstance, MAKEINTRESOURCE(MainWindowIcons[i].IconResID));
        ImageList_AddIcon(HIconsList, hIcon);
        DestroyIcon(hIcon);

        cbei.iItem = i;
        cbei.pszText = LoadStr(MainWindowIcons[i].TextResID);
        cbei.iImage = i;
        cbei.iSelectedImage = i;
        SendMessage(hNewCombo, CBEM_INSERTITEM, 0, (LPARAM)&cbei);
    }

    SendMessage(hNewCombo, CBEM_SETIMAGELIST, 0, (LPARAM)HIconsList);

    SetWindowPos(hNewCombo, hCombo, p.x, p.y, r.right - r.left, r.bottom - r.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    DestroyWindow(hCombo);

    return TRUE;
}

void CCfgPageMainWindow::InitCommandShellPlaceholders()
{
    HFONT hFont = (HFONT)SendDlgItemMessage(HWindow, IDC_CMDLINEAPP_PATH, WM_GETFONT, 0, 0);
    if (hFont != NULL)
    {
        LOGFONT logFont;
        if (GetObject(hFont, sizeof(LOGFONT), &logFont) == sizeof(LOGFONT))
        {
            logFont.lfItalic = TRUE;
            HCommandShellPlaceholderFont = HANDLES(CreateFontIndirect(&logFont));
        }
    }

    HWND hShellApplication = GetDlgItem(HWindow, IDC_CMDLINEAPP_PATH);
    if (hShellApplication != NULL)
        SetWindowSubclass(hShellApplication, CommandShellPlaceholderEditProc,
                          COMMAND_SHELL_PLACEHOLDER_SUBCLASS_ID, (DWORD_PTR)HCommandShellPlaceholderFont);

    HWND hArguments = GetDlgItem(HWindow, IDC_CMDLINEAPP_ARGS);
    if (hArguments != NULL)
        SetWindowSubclass(hArguments, CommandShellPlaceholderEditProc,
                          COMMAND_SHELL_PLACEHOLDER_SUBCLASS_ID, (DWORD_PTR)HCommandShellPlaceholderFont);
}

void CCfgPageMainWindow::ApplyCommandShellTemplate(int templateNameResID)
{
    switch (templateNameResID)
    {
    case IDS_EXECUTE_TEMPLATE_DEFAULTCOMSPEC:
    {
        SetDlgItemText(HWindow, IDC_CMDLINEAPP_PATH, "");
        SetDlgItemText(HWindow, IDC_CMDLINEAPP_ARGS, "");
        break;
    }

    case IDS_EXECUTE_TEMPLATE_POWERSHELL:
    {
        SetDlgItemText(HWindow, IDC_CMDLINEAPP_PATH, "powershell");
        SetDlgItemText(HWindow, IDC_CMDLINEAPP_ARGS, "-NoExit \"& {command}\"");
        break;
    }

    case IDS_EXECUTE_TEMPLATE_POWERSHELL7:
    {
        SetDlgItemText(HWindow, IDC_CMDLINEAPP_PATH, EXECUTE_TEMPLATE_POWERSHELL7_PATH);
        SetDlgItemText(HWindow, IDC_CMDLINEAPP_ARGS, "-NoExit -WorkingDirectory . -Command \"& {command}\"");
        break;
    }

    }

    HWND hShellApplication = GetDlgItem(HWindow, IDC_CMDLINEAPP_PATH);
    if (hShellApplication != NULL)
        InvalidateRect(hShellApplication, NULL, TRUE);

    HWND hArguments = GetDlgItem(HWindow, IDC_CMDLINEAPP_ARGS);
    if (hArguments != NULL)
        InvalidateRect(hArguments, NULL, TRUE);
}

INT_PTR
CCfgPageMainWindow::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // replace the existing combobox for icon color selection with its EX version
        InitIconCombobox();
        ChangeToArrowButton(HWindow, IDC_CMDLINEAPP_BROWSE);
        InitCommandShellPlaceholders();

        break;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == BN_CLICKED)
        {
            EnableControls();
        }

        switch (LOWORD(wParam))
        {
        case IDC_CMDLINEAPP_PATH:
            if (HIWORD(wParam) == EN_CHANGE)
                EnableControls();
            break;

        case IDC_CMDLINEAPP_BROWSE:
        {
            std::string wtProfile;
            const CExecuteItem* item = TrackCommandShellApplicationMenu(HWindow, wtProfile);
            if (item != NULL && (item->Flags & EIF_NO_INSERT))
                ApplyCommandShellTemplate(item->NameResID);
            EnableControls();
            return 0;
        }
        }
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageAppearance
//

static const UINT WM_APP_APPEARANCE_RESTORE_FONT_PREVIEWS = WM_APP + 0x3A9;

static int GetAppearanceFontPointSize(HWND window, const LOGFONT& logFont)
{
    HDC dc = HANDLES(GetDC(window));
    int pointSize = dc != NULL ? MulDiv(abs(logFont.lfHeight), 72, GetDeviceCaps(dc, LOGPIXELSY)) : 8;
    if (dc != NULL)
        HANDLES(ReleaseDC(window, dc));
    return max(1, pointSize);
}

static BOOL ChooseAppearanceMenuFont(HWND owner, LOGFONT* logFont)
{
    if (logFont->lfFaceName[0] == 0)
        GetEffectiveDialogLogFont(logFont, owner);
    CHOOSEFONT cf;
    memset(&cf, 0, sizeof(cf));
    cf.lStructSize = sizeof(cf);
    cf.hwndOwner = owner;
    cf.lpLogFont = logFont;
    cf.iPointSize = GetAppearanceFontPointSize(owner, *logFont) * 10;
    cf.Flags = CF_NOVERTFONTS | CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT;
    DarkModePrepareChooseFont(&cf);
    return ChooseFont(&cf) != 0;
}

CCfgPageAppearance::CCfgPageAppearance()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_APPEARANCE, IDD_CFGPAGE_APPEARANCE, PSP_USETITLE, NULL)
{
    HPanelFont = NULL;
    HDialogFont = NULL;
    HMenuFont = NULL;
    HPanelContextMenuFont = NULL;
    LocalUseCustomPanelFont = UseCustomPanelFont;
    memcpy(&LocalPanelLogFont, &LogFont, sizeof(LocalPanelLogFont));
    LocalDialogFontMode = DialogFontMode;
    memcpy(&LocalDialogLogFont, &DialogLogFont, sizeof(LocalDialogLogFont));
    LocalDialogFontPointSize = DialogFontPointSize;
    LocalUseCustomMenuFont = UseCustomMenuFont;
    memcpy(&LocalMenuLogFont, &MenuLogFont, sizeof(LocalMenuLogFont));
    LocalUsePanelFontForMenu = UsePanelFontForMenu;
    LocalUseCustomPanelContextMenuFont = UseCustomPanelContextMenuFont;
    memcpy(&LocalPanelContextMenuLogFont, &PanelContextMenuLogFont,
           sizeof(LocalPanelContextMenuLogFont));
    LocalUsePanelFontForPanelContextMenu = UsePanelFontForPanelContextMenu;
    GetEffectiveDialogLogFont(&OriginalEffectiveDialogFont);
    DialogFontRestartMessageShown = FALSE;
    NotificationEnabled = TRUE;
}

CCfgPageAppearance::~CCfgPageAppearance()
{
    if (HPanelFont != NULL)
        HANDLES(DeleteObject(HPanelFont));
    if (HDialogFont != NULL)
        HANDLES(DeleteObject(HDialogFont));
    if (HMenuFont != NULL)
        HANDLES(DeleteObject(HMenuFont));
    if (HPanelContextMenuFont != NULL)
        HANDLES(DeleteObject(HPanelContextMenuFont));
}

void CCfgPageAppearance::LoadFontPreview(int editID, HFONT* previewFont, LOGFONT logFont,
                                         int pointSize, int descriptionID)
{
    HWND hEdit = GetDlgItem(HWindow, editID);
    logFont.lfHeight = GetWindowFontHeight(hEdit); // use the edit line's font size for font preview
    if (*previewFont != NULL)
        HANDLES(DeleteObject(*previewFont));
    *previewFont = HANDLES(CreateFontIndirect(&logFont));

    SendMessage(hEdit, WM_SETFONT, (WPARAM)*previewFont, MAKELPARAM(TRUE, 0));
    char buf[LF_FACESIZE + 200];
    _snprintf_s(buf, _TRUNCATE, "%d pt. %s (%s)",
                pointSize,
                logFont.lfFaceName,
                LoadStr(descriptionID));
    SetWindowText(hEdit, buf);
}

void CCfgPageAppearance::LoadControls()
{
    CALL_STACK_MESSAGE1("CCfgPageAppearance::LoadControls()");

    LOGFONT panelFont;
    if (LocalUseCustomPanelFont)
        panelFont = LocalPanelLogFont;
    else
        GetSystemGUIFont(&panelFont);

    HDC hDC = HANDLES(GetDC(HWindow));
    int panelPointSize = MulDiv(-panelFont.lfHeight, 72, GetDeviceCaps(hDC, LOGPIXELSY));
    LoadFontPreview(IDE_PANELFONT, &HPanelFont, panelFont, panelPointSize,
                    LocalUseCustomPanelFont ? IDS_FONTDESCRIPTION_CST : IDS_FONTDESCRIPTION_DEF);

    LOGFONT dialogFont;
    int dialogDescription;
    int dialogPointSize;
    if (LocalDialogFontMode == DIALOG_FONT_PANEL)
    {
        dialogFont = panelFont;
        dialogPointSize = panelPointSize;
        dialogDescription = IDS_FONTDESCRIPTION_PANEL;
    }
    else if (LocalDialogFontMode == DIALOG_FONT_CUSTOM)
    {
        dialogFont = LocalDialogLogFont;
        dialogPointSize = LocalDialogFontPointSize;
        dialogDescription = IDS_FONTDESCRIPTION_CST;
    }
    else
    {
        memset(&dialogFont, 0, sizeof(dialogFont));
        dialogFont.lfWeight = FW_NORMAL;
        dialogFont.lfCharSet = DEFAULT_CHARSET;
        lstrcpyn(dialogFont.lfFaceName, _T("MS Shell Dlg"), LF_FACESIZE);
        dialogPointSize = 8;
        dialogDescription = IDS_FONTDESCRIPTION_DEF;
    }
    LoadFontPreview(IDE_DIALOGFONT, &HDialogFont, dialogFont, dialogPointSize, dialogDescription);

    LOGFONT menuFont = LocalUsePanelFontForMenu ? panelFont
                       : LocalUseCustomMenuFont ? LocalMenuLogFont : dialogFont;
    LoadFontPreview(IDE_MENUFONT, &HMenuFont, menuFont,
                    LocalUseCustomMenuFont ? GetAppearanceFontPointSize(HWindow, menuFont)
                                           : LocalUsePanelFontForMenu ? panelPointSize : dialogPointSize,
                    LocalUseCustomMenuFont ? IDS_FONTDESCRIPTION_CST
                    : LocalUsePanelFontForMenu ? IDS_FONTDESCRIPTION_PANEL : IDS_FONTDESCRIPTION_UI);

    LOGFONT panelContextMenuFont = LocalUsePanelFontForPanelContextMenu ? panelFont
                                  : LocalUseCustomPanelContextMenuFont
                                      ? LocalPanelContextMenuLogFont
                                      : dialogFont;
    LoadFontPreview(IDE_PANELCONTEXTMENUFONT, &HPanelContextMenuFont, panelContextMenuFont,
                    LocalUseCustomPanelContextMenuFont
                        ? GetAppearanceFontPointSize(HWindow, panelContextMenuFont)
                        : LocalUsePanelFontForPanelContextMenu ? panelPointSize : dialogPointSize,
                    LocalUseCustomPanelContextMenuFont ? IDS_FONTDESCRIPTION_CST
                    : LocalUsePanelFontForPanelContextMenu ? IDS_FONTDESCRIPTION_PANEL : IDS_FONTDESCRIPTION_UI);

    HANDLES(ReleaseDC(HWindow, hDC));
}

void CCfgPageAppearance::EnableControls()
{
    BOOL pathInTitle = IsDlgButtonChecked(HWindow, IDC_TITLEBAR_PATH);
    EnableWindow(GetDlgItem(HWindow, IDC_TITLEBAR_MODE), pathInTitle);

    BOOL panelTooltips = IsDlgButtonChecked(HWindow, IDC_PANELTOOLTIPS) == BST_CHECKED;
    EnableWindow(GetDlgItem(HWindow, IDC_PANELTOOLTIPTHUMBNAILS), panelTooltips);
}

void CCfgPageAppearance::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageAppearance::Transfer()");

    ti.CheckBox(IDC_FULLROWSELECT, Configuration.FullRowSelect);       // mutually exclusive with FullRowHighlight
    ti.CheckBox(IDC_FULLROWHIGHLIGHT, Configuration.FullRowHighlight); // mutually exclusive with FullRowSelect
    ti.CheckBox(IDC_ICONTINCTURE, Configuration.UseIconTincture);
    ti.CheckBox(IDC_PANELCAPTION, Configuration.ShowPanelCaption);
    ti.CheckBox(IDC_PANELZOOM, Configuration.ShowPanelZoom);
    ti.CheckBox(IDC_PANELTREEVIEW, Configuration.TreeViewVisible);
    ti.CheckBox(IDC_PANELTOOLTIPS, Configuration.PanelTooltips);
    ti.CheckBox(IDC_PANELTOOLTIPTHUMBNAILS, Configuration.PanelTooltipThumbnails);
    ti.CheckBox(IDC_SINGLECLICK, Configuration.SingleClick);

    ti.EditLine(IDC_INFOLINECONTENT, Configuration.InfoLineContent, 200);
    ti.EditLine(IDC_THUMBNAILSIZE, Configuration.ThumbnailSize);
    if (ti.Type == ttDataFromWindow)
        Configuration.ThumbnailSize = min(THUMBNAIL_SIZE_MAX, max(THUMBNAIL_SIZE_MIN, Configuration.ThumbnailSize));
    else
        SendDlgItemMessage(HWindow, IDC_THUMBNAILSIZE, EM_LIMITTEXT, 4, 0);

    if (ti.Type == ttDataToWindow)
    {
        EnableControls();
        LoadControls();
    }

    if (ti.Type == ttDataFromWindow)
    {
        UseCustomPanelFont = LocalUseCustomPanelFont;
        memcpy(&LogFont, &LocalPanelLogFont, sizeof(LocalPanelLogFont));
        DialogFontMode = LocalDialogFontMode;
        memcpy(&DialogLogFont, &LocalDialogLogFont, sizeof(DialogLogFont));
        DialogFontPointSize = LocalDialogFontPointSize;
        UseCustomMenuFont = LocalUseCustomMenuFont;
        memcpy(&MenuLogFont, &LocalMenuLogFont, sizeof(MenuLogFont));
        UsePanelFontForMenu = LocalUsePanelFontForMenu;
        UseCustomPanelContextMenuFont = LocalUseCustomPanelContextMenuFont;
        memcpy(&PanelContextMenuLogFont, &LocalPanelContextMenuLogFont,
               sizeof(PanelContextMenuLogFont));
        UsePanelFontForPanelContextMenu = LocalUsePanelFontForPanelContextMenu;

        LOGFONT effectiveDialogFont;
        GetEffectiveDialogLogFont(&effectiveDialogFont);
        if (!DialogFontRestartMessageShown &&
            memcmp(&OriginalEffectiveDialogFont, &effectiveDialogFont, sizeof(effectiveDialogFont)) != 0)
        {
            DialogFontRestartMessageShown = TRUE;
            SalMessageBox(HWindow, LoadStr(IDS_DIALOGFONT_RESTART), LoadStr(IDS_INFOTITLE),
                          MB_OK | MB_ICONINFORMATION);
        }
    }
}

void CCfgPageAppearance::Validate(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageAppearance::Validate()");
    HWND hWnd;
    if (ti.GetControl(hWnd, IDC_INFOLINECONTENT))
    {
        char buff[MAX_PATH];
        SendMessage(hWnd, WM_GETTEXT, MAX_PATH, (LPARAM)buff);
        int errorPos1, errorPos2;
        if (!ValidateInfoLineItems(HWindow, buff, errorPos1, errorPos2))
        {
            ti.ErrorOn(IDC_INFOLINECONTENT);
            PostMessage(hWnd, EM_SETSEL, errorPos1, errorPos2);
            return;
        }
    }
}

INT_PTR
CCfgPageAppearance::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        ChangeToArrowButton(HWindow, IDC_INFOLINEBROWSE);
        new CButton(HWindow, IDB_PANELFONT, BTF_RIGHTARROW);
        new CButton(HWindow, IDB_DIALOGFONT, BTF_RIGHTARROW);
        new CButton(HWindow, IDB_MENUFONT, BTF_RIGHTARROW);
        new CButton(HWindow, IDB_PANELCONTEXTMENUFONT, BTF_RIGHTARROW);

        // attach the UpDown control to the edit line
        int resID[] = {IDC_THUMBNAILSIZE, -1};
        int upDownID[] = {IDC_THUMBNAILSIZE_UPDOWN};
        int i;
        for (i = 0; resID[i] != -1; i++)
        {
            HWND hEdit = GetDlgItem(HWindow, resID[i]);
            HWND hWnd = CreateUpDownControl(WS_VISIBLE | WS_CHILD | UDS_SETBUDDYINT |
                                                UDS_ALIGNRIGHT | UDS_ARROWKEYS | UDS_NOTHOUSANDS,
                                            0, 0, 0, 0, HWindow, upDownID[i], HInstance,
                                            hEdit, THUMBNAIL_SIZE_MAX, THUMBNAIL_SIZE_MIN, 0);
            // move the UpDown control in the z-order right after the edit line; otherwise
            // drawing the dialog on a slow machine looked odd
            // (the UpDown was drawn only after all the other controls)
            SetWindowPos(hWnd, hEdit, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
            DarkModeApplyUpDownSubclass(hWnd);
        }

        // The property sheet applies the configured UI font after this handler
        // returns. Restore the two intentional font previews afterwards.
        PostMessage(HWindow, WM_APP_APPEARANCE_RESTORE_FONT_PREVIEWS, 0, 0);

        break;
    }

    case WM_APP_APPEARANCE_RESTORE_FONT_PREVIEWS:
    {
        if (HPanelFont != NULL)
            SendDlgItemMessage(HWindow, IDE_PANELFONT, WM_SETFONT, (WPARAM)HPanelFont, TRUE);
        if (HDialogFont != NULL)
            SendDlgItemMessage(HWindow, IDE_DIALOGFONT, WM_SETFONT, (WPARAM)HDialogFont, TRUE);
        if (HMenuFont != NULL)
            SendDlgItemMessage(HWindow, IDE_MENUFONT, WM_SETFONT, (WPARAM)HMenuFont, TRUE);
        if (HPanelContextMenuFont != NULL)
            SendDlgItemMessage(HWindow, IDE_PANELCONTEXTMENUFONT, WM_SETFONT,
                               (WPARAM)HPanelContextMenuFont, TRUE);
        return 0;
    }

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == BN_CLICKED)
        {
            EnableControls();
        }

        if (NotificationEnabled && HIWORD(wParam) == EN_CHANGE && LOWORD(wParam) == IDC_THUMBNAILSIZE)
        {
            // notification about changes in the edit line
            CTransferInfo ti(HWindow, ttDataFromWindow);
            int value;
            ti.EditLine(IDC_THUMBNAILSIZE, value); // the slider enforces the bounds itself
        }

        switch (LOWORD(wParam))
        {
        case IDC_FULLROWSELECT:
        {
            if (IsDlgButtonChecked(HWindow, IDC_FULLROWSELECT) == BST_CHECKED)
                CheckDlgButton(HWindow, IDC_FULLROWHIGHLIGHT, BST_UNCHECKED);
            return 0;
        }

        case IDC_FULLROWHIGHLIGHT:
        {
            if (IsDlgButtonChecked(HWindow, IDC_FULLROWHIGHLIGHT) == BST_CHECKED)
                CheckDlgButton(HWindow, IDC_FULLROWSELECT, BST_UNCHECKED);
            return 0;
        }

        case IDB_PANELFONT:
        {
            /* used by the export_mnu.py script which generates salmenu.mnu for the Translator
   keep synchronized with the InsertMenu() call below...
MENU_TEMPLATE_ITEM CfgPageAppearanceMenu[] = 
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_USEDEFAULTFONT
  {MNTT_IT, IDS_USEUIFONT
  {MNTT_IT, IDS_USECUSTOMFONT
  {MNTT_PE, 0
};
*/
            HMENU hMenu = CreatePopupMenu();
            BOOL cstFont = LocalUseCustomPanelFont;
            InsertMenu(hMenu, 0xFFFFFFFF, cstFont ? 0 : MF_CHECKED | MF_BYCOMMAND | MF_STRING, 1, LoadStr(IDS_USEDEFAULTFONT));
            InsertMenu(hMenu, 0xFFFFFFFF, MF_BYCOMMAND | MF_STRING, 2, LoadStr(IDS_USEUIFONT));
            InsertMenu(hMenu, 0xFFFFFFFF, cstFont ? MF_CHECKED : 0 | MF_BYCOMMAND | MF_STRING, 3, LoadStr(IDS_USECUSTOMFONT));

            TPMPARAMS tpmPar;
            tpmPar.cbSize = sizeof(tpmPar);
            GetWindowRect((HWND)lParam, &tpmPar.rcExclude);
            DWORD cmd = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_RIGHTBUTTON, tpmPar.rcExclude.right, tpmPar.rcExclude.top,
                                         HWindow, &tpmPar);
            if (cmd != 0)
            {
                if (cmd == 1) // standard font
                {
                    LocalUseCustomPanelFont = FALSE;
                    LoadControls();
                }
                if (cmd == 2) // copy UI font
                {
                    if (LocalDialogFontMode == DIALOG_FONT_PANEL)
                    {
                        if (!LocalUseCustomPanelFont)
                            GetSystemGUIFont(&LocalPanelLogFont);
                    }
                    else if (LocalDialogFontMode == DIALOG_FONT_CUSTOM)
                        LocalPanelLogFont = LocalDialogLogFont;
                    else
                    {
                        memset(&LocalPanelLogFont, 0, sizeof(LocalPanelLogFont));
                        LocalPanelLogFont.lfWeight = FW_NORMAL;
                        LocalPanelLogFont.lfCharSet = DEFAULT_CHARSET;
                        lstrcpyn(LocalPanelLogFont.lfFaceName, _T("MS Shell Dlg"), LF_FACESIZE);
                        LocalPanelLogFont.lfHeight = -MulDiv(8, WinLibDPIGetWindowDPI(HWindow), 72);
                    }
                    LocalUseCustomPanelFont = TRUE;
                    LoadControls();
                }
                if (cmd == 3) // custom font
                {
                    CHOOSEFONT cf;
                    memset(&cf, 0, sizeof(CHOOSEFONT));
                    cf.lStructSize = sizeof(CHOOSEFONT);
                    cf.hwndOwner = HWindow;
                    cf.lpLogFont = &LocalPanelLogFont;
                    cf.iPointSize = 10;
                    cf.Flags = CF_NOVERTFONTS | CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT;
                    DarkModePrepareChooseFont(&cf);
                    if (ChooseFont(&cf) != 0)
                    {
                        LocalUseCustomPanelFont = TRUE;
                        LoadControls();
                    }
                    return 0;
                }
            }
            return 0;
        }

        case IDB_DIALOGFONT:
        {
            /* used by the export_mnu.py script which generates salmenu.mnu for the Translator
   keep synchronized with the InsertMenu() calls below...
MENU_TEMPLATE_ITEM CfgPageDialogFontMenu[] =
{
  {MNTT_PB, 0
  {MNTT_IT, IDS_USEDEFAULTFONT
  {MNTT_IT, IDS_USEPANELFONT
  {MNTT_IT, IDS_USECUSTOMFONT
  {MNTT_PE, 0
};
*/
            HMENU hMenu = CreatePopupMenu();
            InsertMenu(hMenu, 0xFFFFFFFF, LocalDialogFontMode == DIALOG_FONT_DEFAULT ? MF_CHECKED | MF_BYCOMMAND | MF_STRING : MF_BYCOMMAND | MF_STRING,
                       1, LoadStr(IDS_USEDEFAULTFONT));
            InsertMenu(hMenu, 0xFFFFFFFF, LocalDialogFontMode == DIALOG_FONT_PANEL ? MF_CHECKED | MF_BYCOMMAND | MF_STRING : MF_BYCOMMAND | MF_STRING,
                       2, LoadStr(IDS_USEPANELFONT));
            InsertMenu(hMenu, 0xFFFFFFFF, LocalDialogFontMode == DIALOG_FONT_CUSTOM ? MF_CHECKED | MF_BYCOMMAND | MF_STRING : MF_BYCOMMAND | MF_STRING,
                       3, LoadStr(IDS_USECUSTOMFONT));

            TPMPARAMS tpmPar;
            tpmPar.cbSize = sizeof(tpmPar);
            GetWindowRect((HWND)lParam, &tpmPar.rcExclude);
            DWORD cmd = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_RIGHTBUTTON,
                                         tpmPar.rcExclude.right, tpmPar.rcExclude.top, HWindow, &tpmPar);
            if (cmd == 1 || cmd == 2)
            {
                LocalDialogFontMode = cmd == 1 ? DIALOG_FONT_DEFAULT : DIALOG_FONT_PANEL;
                LoadControls();
            }
            else if (cmd == 3)
            {
                if (LocalDialogLogFont.lfFaceName[0] == 0)
                {
                    memset(&LocalDialogLogFont, 0, sizeof(LocalDialogLogFont));
                    LocalDialogLogFont.lfWeight = FW_NORMAL;
                    LocalDialogLogFont.lfCharSet = DEFAULT_CHARSET;
                    lstrcpyn(LocalDialogLogFont.lfFaceName, _T("MS Shell Dlg"), LF_FACESIZE);
                }
                LocalDialogLogFont.lfHeight = -MulDiv(LocalDialogFontPointSize,
                                                      WinLibDPIGetWindowDPI(HWindow), 72);
                CHOOSEFONT cf;
                memset(&cf, 0, sizeof(cf));
                cf.lStructSize = sizeof(cf);
                cf.hwndOwner = HWindow;
                cf.lpLogFont = &LocalDialogLogFont;
                cf.iPointSize = LocalDialogFontPointSize * 10;
                cf.Flags = CF_NOVERTFONTS | CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_LIMITSIZE;
                cf.nSizeMin = 6;
                cf.nSizeMax = 24;
                DarkModePrepareChooseFont(&cf);
                if (ChooseFont(&cf) != 0)
                {
                    LocalDialogFontPointSize = max(6, min(24, (cf.iPointSize + 5) / 10));
                    LocalDialogFontMode = DIALOG_FONT_CUSTOM;
                    LoadControls();
                }
            }
            DestroyMenu(hMenu);
            return 0;
        }

        case IDB_MENUFONT:
        case IDB_PANELCONTEXTMENUFONT:
        {
            BOOL* useCustom = LOWORD(wParam) == IDB_MENUFONT
                                  ? &LocalUseCustomMenuFont
                                  : &LocalUseCustomPanelContextMenuFont;
            BOOL* usePanelFont = LOWORD(wParam) == IDB_MENUFONT
                                     ? &LocalUsePanelFontForMenu
                                     : &LocalUsePanelFontForPanelContextMenu;
            LOGFONT* logFont = LOWORD(wParam) == IDB_MENUFONT
                                    ? &LocalMenuLogFont
                                    : &LocalPanelContextMenuLogFont;
            HMENU hMenu = CreatePopupMenu();
            InsertMenu(hMenu, 0xFFFFFFFF, (!*useCustom && !*usePanelFont ? MF_CHECKED : 0) | MF_BYCOMMAND | MF_STRING,
                       1, LoadStr(IDS_USEDEFAULTUIFONT));
            InsertMenu(hMenu, 0xFFFFFFFF, (*usePanelFont ? MF_CHECKED : 0) | MF_BYCOMMAND | MF_STRING,
                       2, LoadStr(IDS_USEPANELFONT));
            InsertMenu(hMenu, 0xFFFFFFFF, (*useCustom ? MF_CHECKED : 0) | MF_BYCOMMAND | MF_STRING,
                       3, LoadStr(IDS_USECUSTOMFONT));
            TPMPARAMS tpmPar;
            tpmPar.cbSize = sizeof(tpmPar);
            GetWindowRect((HWND)lParam, &tpmPar.rcExclude);
            DWORD cmd = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_RIGHTBUTTON,
                                         tpmPar.rcExclude.right, tpmPar.rcExclude.top, HWindow, &tpmPar);
            if (cmd == 1)
            {
                *useCustom = FALSE;
                *usePanelFont = FALSE;
                LoadControls();
            }
            else if (cmd == 2)
            {
                *useCustom = FALSE;
                *usePanelFont = TRUE;
                LoadControls();
            }
            else if (cmd == 3 && ChooseAppearanceMenuFont(HWindow, logFont))
            {
                *useCustom = TRUE;
                *usePanelFont = FALSE;
                LoadControls();
            }
            DestroyMenu(hMenu);
            return 0;
        }

        case IDC_INFOLINEBROWSE:
        {
            TrackExecuteMenu(HWindow, IDC_INFOLINEBROWSE, IDC_INFOLINECONTENT, FALSE,
                             InfoLineContentItems);
            return 0;
        }
        }
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageChangeDrive
//

const int DRIVES_COUNT = 'z' - 'a' + 1;
const char FIRST_DRIVE = 'a'; // use 'A' here if uppercase letters are desired
static const UINT WM_APP_CHANGE_DRIVE_APPLY_CAPTION_FONT = WM_APP + 0x3AA;

// restrict the listbox so clicks outside existing items have no effect
class CDriveListBox : public CWindow
{
public:
    CDriveListBox(HWND hDlg, int ctrlID) : CWindow(hDlg, ctrlID) {}

protected:
    virtual LRESULT WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        switch (uMsg)
        {
        case WM_LBUTTONDOWN:
        {
            if (GetFocus() != HWindow)
                SendMessage(GetParent(HWindow), WM_NEXTDLGCTL, (WPARAM)HWindow, TRUE);
            int index = LOWORD(SendMessage(HWindow, LB_ITEMFROMPOINT, 0,
                                           MAKELPARAM(LOWORD(lParam), HIWORD(lParam))));
            if (index < 0 || index >= DRIVES_COUNT)
                return 0; // nonsense, ignore it

            // ignore clicks outside an item
            RECT r;
            SendMessage(HWindow, LB_GETITEMRECT, index, (LPARAM)&r);
            POINT pt;
            pt.x = LOWORD(lParam);
            pt.y = HIWORD(lParam);
            if (!PtInRect(&r, pt))
                return 0;

            break;
        }

        case WM_LBUTTONDBLCLK:
        {
            SendMessage(HWindow, WM_LBUTTONDOWN, wParam, lParam);
            return 0;
        }
        }
        return CWindow::WindowProc(uMsg, wParam, lParam);
    }
};

CCfgPageChangeDrive::CCfgPageChangeDrive()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_CHANGEDRIVE, IDD_CFGPAGE_CHANGEDRIVE, PSP_USETITLE, NULL)
{
    CharSize.cx = 0;
    CharSize.cy = 0;
    HBlockList = NULL;
    BlockHeader = NULL;
    HiddenWslOrder = -1;
}

static void CopyChangeDriveBlockText(char* dest, int destChars, char block)
{
    const char* source = LoadStr(block == 'h' ? IDS_CHD_HOTPATHSFIRST : block == 'w' ? IDS_CHD_WSL
                                                                                      : IDS_CHD_PLUGINFIRST);
    int out = 0;
    if (destChars <= 0)
        return;
    for (int index = 0; source != NULL && source[index] != 0 && out + 1 < destChars; ++index)
    {
        if (source[index] == '&' && source[index + 1] != '&')
            continue;
        if (source[index] == '&')
            ++index;
        dest[out++] = source[index];
    }
    dest[out] = 0;
}

void CCfgPageChangeDrive::FillBlockOrderList()
{
    if (HBlockList == NULL)
        return;
    Configuration.NormalizeChangeDriveBlockOrder();
    ListView_DeleteAllItems(HBlockList);
    const char* order = Configuration.ChangeDriveBlockOrder;
    for (int index = 0; order[index] != 0; ++index)
    {
        char text[200];
        CopyChangeDriveBlockText(text, sizeof(text), order[index]);
        LVITEM item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = index;
        item.pszText = text;
        item.lParam = (LPARAM)order[index];
        ListView_InsertItem(HBlockList, &item);
    }
    if (ListView_GetItemCount(HBlockList) > 0)
    {
        ListView_SetItemState(HBlockList, 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(HBlockList, 0, FALSE);
    }
    SyncWslBlockOrderRow();
}

static int FindChangeDriveBlockRow(HWND list, char block)
{
    if (list == NULL)
        return -1;
    const int count = ListView_GetItemCount(list);
    for (int index = 0; index < count; ++index)
    {
        LVITEM item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_PARAM;
        item.iItem = index;
        if (ListView_GetItem(list, &item) && (char)item.lParam == block)
            return index;
    }
    return -1;
}

void CCfgPageChangeDrive::SyncWslBlockOrderRow()
{
    if (HBlockList == NULL)
        return;
    const BOOL showWsl = IsDlgButtonChecked(HWindow, IDC_CHD_SHOWWSLDRIVEBAR) == BST_CHECKED;
    const int existing = FindChangeDriveBlockRow(HBlockList, 'w');
    if (showWsl)
    {
        if (existing >= 0)
        {
            HiddenWslOrder = -1;
            EnableBlockOrderButtons();
            return;
        }
        const int count = ListView_GetItemCount(HBlockList);
        int target = HiddenWslOrder;
        if (target < 0 || target > count)
            target = count;
        char text[200];
        CopyChangeDriveBlockText(text, sizeof(text), 'w');
        LVITEM item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = target;
        item.pszText = text;
        item.lParam = (LPARAM)'w';
        ListView_InsertItem(HBlockList, &item);
        ListView_SetItemState(HBlockList, target, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(HBlockList, target, FALSE);
        HiddenWslOrder = -1;
    }
    else if (existing >= 0)
    {
        const UINT state = ListView_GetItemState(HBlockList, existing, LVIS_SELECTED | LVIS_FOCUSED);
        HiddenWslOrder = existing;
        ListView_DeleteItem(HBlockList, existing);
        const int count = ListView_GetItemCount(HBlockList);
        if ((state & LVIS_SELECTED) != 0 && count > 0)
        {
            const int select = existing < count ? existing : count - 1;
            ListView_SetItemState(HBlockList, select, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(HBlockList, select, FALSE);
        }
    }
    EnableBlockOrderButtons();
}

void CCfgPageChangeDrive::EnableBlockOrderButtons()
{
    if (BlockHeader == NULL || HBlockList == NULL)
        return;
    const int count = ListView_GetItemCount(HBlockList);
    const int index = ListView_GetNextItem(HBlockList, -1, LVNI_SELECTED);
    DWORD mask = 0;
    if (index > 0)
        mask |= TLBHDRMASK_TOP | TLBHDRMASK_UP;
    if (index >= 0 && index + 1 < count)
        mask |= TLBHDRMASK_DOWN | TLBHDRMASK_BOTTOM;
    BlockHeader->EnableToolbar(mask);
}

void CCfgPageChangeDrive::MoveBlockOrder(BOOL up, BOOL toEnd)
{
    if (HBlockList == NULL)
        return;
    const int count = ListView_GetItemCount(HBlockList);
    const int index = ListView_GetNextItem(HBlockList, -1, LVNI_SELECTED);
    if (index < 0 || count < 2)
        return;
    int target = toEnd ? (up ? 0 : count - 1) : (up ? index - 1 : index + 1);
    if (target < 0 || target >= count || target == index)
        return;

    LVITEM item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = index;
    if (!ListView_GetItem(HBlockList, &item))
        return;
    const char block = (char)item.lParam;
    char text[200];
    CopyChangeDriveBlockText(text, sizeof(text), block);
    ListView_DeleteItem(HBlockList, index);
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT | LVIF_PARAM;
    item.iItem = target;
    item.pszText = text;
    item.lParam = (LPARAM)block;
    ListView_InsertItem(HBlockList, &item);
    ListView_SetItemState(HBlockList, target, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    ListView_EnsureVisible(HBlockList, target, FALSE);
    SetFocus(HBlockList);
    EnableBlockOrderButtons();
}

void CCfgPageChangeDrive::ReadBlockOrder(char* order, int orderChars)
{
    if (order == NULL || orderChars <= 1)
        return;
    order[0] = 0;
    if (HBlockList == NULL)
        return;
    const int count = ListView_GetItemCount(HBlockList);
    int out = 0;
    for (int index = 0; index < count && out + 1 < orderChars; ++index)
    {
        LVITEM item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_PARAM;
        item.iItem = index;
        if (!ListView_GetItem(HBlockList, &item))
            continue;
        const char block = (char)item.lParam;
        if (block != 'p' && block != 'h' && block != 'w')
            continue;
        order[out++] = block;
    }
    order[out] = 0;
    // The checkbox hides the WSL row. Put that block back at the index it had
    // so OK does not move it to the end while the option is off.
    if (HiddenWslOrder >= 0 && out + 1 < orderChars)
    {
        BOOL seenWsl = FALSE;
        for (int index = 0; index < out; ++index)
        {
            if (order[index] == 'w')
                seenWsl = TRUE;
        }
        if (!seenWsl)
        {
            int insertAt = HiddenWslOrder;
            if (insertAt > out)
                insertAt = out;
            for (int index = out; index > insertAt; --index)
                order[index] = order[index - 1];
            order[insertAt] = 'w';
            order[++out] = 0;
        }
    }
}

void CCfgPageChangeDrive::SetDrivesToListbox(int resID, DWORD drives)
{
    HWND hList = GetDlgItem(HWindow, resID);
    int i;
    for (i = 0; i < DRIVES_COUNT; i++)
    {
        BOOL select = (drives & (1 << i)) != 0;
        SendMessage(hList, LB_SETSEL, select, i);
    }
    // focus at the end; move it back to the beginning
    SendMessage(hList, LB_SETCARETINDEX, 0, FALSE);
}

DWORD
CCfgPageChangeDrive::GetDrivesFromListbox(int resID)
{
    HWND hList = GetDlgItem(HWindow, resID);
    DWORD drives = 0;
    int i;
    for (i = 0; i < DRIVES_COUNT; i++)
    {
        BOOL selected = (BOOL)SendMessage(hList, LB_GETSEL, i, 0);
        if (selected)
            drives |= (1 << i);
    }
    return drives;
}

void CCfgPageChangeDrive::EnableMountFolderControls()
{
    BOOL enableMountFolders = IsDlgButtonChecked(HWindow, IDC_CHD_SHOWMOUNTFOLDERS) == BST_CHECKED;
    int mode = (int)SendDlgItemMessage(HWindow, IDC_CHD_MOUNTFOLDERS_MODE, CB_GETCURSEL, 0, 0);
    BOOL displayPath = mode != MOUNTED_VOLUME_PATH_MODE_NONE;

    EnableWindow(GetDlgItem(HWindow, IDC_CHD_MOUNTFOLDERS_LABEL), enableMountFolders);
    EnableWindow(GetDlgItem(HWindow, IDC_CHD_MOUNTFOLDERS_MODE), enableMountFolders);
    if (!displayPath)
        CheckDlgButton(HWindow, IDC_CHD_MOUNTFOLDERS_VOLUMENAME, BST_CHECKED);
    EnableWindow(GetDlgItem(HWindow, IDC_CHD_MOUNTFOLDERS_VOLUMENAME), enableMountFolders && displayPath);
    EnableWindow(GetDlgItem(HWindow, IDC_CHD_MOUNTFOLDERS_DRIVEBAR), enableMountFolders);
    EnableWindow(GetDlgItem(HWindow, IDC_CHD_SHOWWINDOWSSANDBOX), enableMountFolders);
}

void CCfgPageChangeDrive::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageChangeDrive::Transfer()");

    int oldChangeDriveShowMountFolders = Configuration.ChangeDriveShowMountFolders;
    int oldChangeDriveMountFoldersMode = Configuration.ChangeDriveMountFoldersMode;
    int oldChangeDriveMountFoldersName = Configuration.ChangeDriveMountFoldersName;
    int oldChangeDriveMountFoldersDriveBar = Configuration.ChangeDriveMountFoldersDriveBar;
    int oldChangeDriveShowWindowsSandbox = Configuration.ChangeDriveShowWindowsSandbox;
    int oldChangeDriveHotPathsFirst = Configuration.ChangeDriveHotPathsFirst;
    int oldChangeDriveShowWslDriveBar = Configuration.ChangeDriveShowWslDriveBar;
    char oldChangeDriveBlockOrder[sizeof(Configuration.ChangeDriveBlockOrder)];
    lstrcpyn(oldChangeDriveBlockOrder, Configuration.ChangeDriveBlockOrder, sizeof(oldChangeDriveBlockOrder));

    if (Configuration.ChangeDriveMountFoldersMode == MOUNTED_VOLUME_PATH_MODE_NONE)
        Configuration.ChangeDriveMountFoldersName = TRUE;

    ti.CheckBox(IDC_CHD_SHOWMOUNTFOLDERS, Configuration.ChangeDriveShowMountFolders);
    ti.CheckBox(IDC_CHD_MOUNTFOLDERS_VOLUMENAME, Configuration.ChangeDriveMountFoldersName);
    ti.CheckBox(IDC_CHD_MOUNTFOLDERS_DRIVEBAR, Configuration.ChangeDriveMountFoldersDriveBar);
    ti.CheckBox(IDC_CHD_SHOWWINDOWSSANDBOX, Configuration.ChangeDriveShowWindowsSandbox);
    ti.CheckBox(IDC_CHD_SHOWMYDOC, Configuration.ChangeDriveShowMyDoc);
    ti.CheckBox(IDC_CHD_SHOW3DOBJECTS, Configuration.ChangeDriveShow3DObjects);
    ti.CheckBox(IDC_CHD_SHOWDESKTOP, Configuration.ChangeDriveShowDesktop);
    ti.CheckBox(IDC_CHD_SHOWDOWNLOADS, Configuration.ChangeDriveShowDownloads);
    ti.CheckBox(IDC_CHD_SHOWMUSIC, Configuration.ChangeDriveShowMusic);
    ti.CheckBox(IDC_CHD_SHOWPICTURES, Configuration.ChangeDriveShowPictures);
    ti.CheckBox(IDC_CHD_SHOWVIDEOS, Configuration.ChangeDriveShowVideos);
    ti.CheckBox(IDC_CHD_SHOWANOTHER, Configuration.ChangeDriveShowAnother);
    ti.CheckBox(IDC_CHD_SHOWWSLDRIVEBAR, Configuration.ChangeDriveShowWslDriveBar);
    ti.CheckBox(IDC_CHD_SHOWNET, Configuration.ChangeDriveShowNet);
    ti.CheckBox(IDC_CHD_SHOWCLOUDSTORAGE, Configuration.ChangeDriveCloudStorage);

    if (ti.Type == ttDataToWindow)
    {
        SetDlgItemText(HWindow, IDC_CHD_SHOWWSLDRIVEBAR, LoadStr(IDS_CHD_WSL));
        SetDlgItemText(HWindow, IDC_CHD_BLOCKORDER_LABEL, LoadStr(IDS_CHD_BLOCKORDER));
        const BOOL wslAvailable = IsWslAvailable();
        EnableWindow(GetDlgItem(HWindow, IDC_CHD_SHOWWSLDRIVEBAR), wslAvailable);
        FillBlockOrderList();

        const int MODE_ITEMS = 4;
        int modes[MODE_ITEMS] = {TITLE_BAR_MODE_DIRECTORY, TITLE_BAR_MODE_COMPOSITE, TITLE_BAR_MODE_FULLPATH,
                                 MOUNTED_VOLUME_PATH_MODE_NONE};
        int resIDs[MODE_ITEMS] = {IDS_TITLEBAR_DIRECTORY, IDS_TITLEBAR_COMPOSITE, IDS_TITLEBAR_FULLPATH,
                                  IDS_MOUNTFOLDERS_NONE};
        SendDlgItemMessage(HWindow, IDC_CHD_MOUNTFOLDERS_MODE, CB_RESETCONTENT, 0, 0);
        BOOL selected = FALSE;
        for (int i = 0; i < MODE_ITEMS; i++)
        {
            SendDlgItemMessage(HWindow, IDC_CHD_MOUNTFOLDERS_MODE, CB_ADDSTRING, 0, (LPARAM)LoadStr(resIDs[i]));
            if (!selected && Configuration.ChangeDriveMountFoldersMode == modes[i])
            {
                SendDlgItemMessage(HWindow, IDC_CHD_MOUNTFOLDERS_MODE, CB_SETCURSEL, i, 0);
                selected = TRUE;
            }
        }
        if (!selected)
            SendDlgItemMessage(HWindow, IDC_CHD_MOUNTFOLDERS_MODE, CB_SETCURSEL, 0, 0);
        EnableMountFolderControls();

        SetDrivesToListbox(IDL_CHD_DRIVES, Configuration.VisibleDrives);
        SetDrivesToListbox(IDL_CHD_SEPARATORS, Configuration.SeparatedDrives);
        if (Plugins.GetFirstNethoodPluginFSName())
            EnableWindow(GetDlgItem(HWindow, IDC_CHD_SHOWNET), FALSE);
    }
    else
    {
        ReadBlockOrder(Configuration.ChangeDriveBlockOrder, sizeof(Configuration.ChangeDriveBlockOrder));
        Configuration.NormalizeChangeDriveBlockOrder();
        int index = (int)SendDlgItemMessage(HWindow, IDC_CHD_MOUNTFOLDERS_MODE, CB_GETCURSEL, 0, 0);
        int modes[4] = {TITLE_BAR_MODE_DIRECTORY, TITLE_BAR_MODE_COMPOSITE, TITLE_BAR_MODE_FULLPATH,
                        MOUNTED_VOLUME_PATH_MODE_NONE};
        Configuration.ChangeDriveMountFoldersMode = index >= 0 && index < 4 ? modes[index] : TITLE_BAR_MODE_DIRECTORY;
        if (Configuration.ChangeDriveMountFoldersMode == MOUNTED_VOLUME_PATH_MODE_NONE)
            Configuration.ChangeDriveMountFoldersName = TRUE;
        if (oldChangeDriveShowMountFolders != Configuration.ChangeDriveShowMountFolders ||
            oldChangeDriveMountFoldersMode != Configuration.ChangeDriveMountFoldersMode ||
            oldChangeDriveMountFoldersName != Configuration.ChangeDriveMountFoldersName ||
            oldChangeDriveMountFoldersDriveBar != Configuration.ChangeDriveMountFoldersDriveBar ||
            oldChangeDriveShowWindowsSandbox != Configuration.ChangeDriveShowWindowsSandbox ||
            oldChangeDriveHotPathsFirst != Configuration.ChangeDriveHotPathsFirst ||
            strcmp(oldChangeDriveBlockOrder, Configuration.ChangeDriveBlockOrder) != 0 ||
            oldChangeDriveShowWslDriveBar != Configuration.ChangeDriveShowWslDriveBar)
        {
            PostMessage(MainWindow->HWindow, WM_USER_DRIVES_CHANGE, 0, 0);
        }
        Configuration.VisibleDrives = GetDrivesFromListbox(IDL_CHD_DRIVES);
        Configuration.SeparatedDrives = GetDrivesFromListbox(IDL_CHD_SEPARATORS);
    }
}

void CCfgPageChangeDrive::InitList(int resID)
{
    HWND hList = GetDlgItem(HWindow, resID);

    RECT r;
    GetWindowRect(hList, &r);

    SendMessage(hList, LB_SETCOLUMNWIDTH, CharSize.cx + 2, 0);
    // set the height according to the controls; LBS_NOINTEGRALHEIGHT is used because with some fonts the height would otherwise be zero
    SendMessage(hList, LB_SETITEMHEIGHT, 0, MAKELPARAM(/*CharSize.cy + 3*/ r.bottom - r.top - 4, 0));
    SendMessage(hList, LB_SETCOUNT, DRIVES_COUNT, 0);
}

void CCfgPageChangeDrive::ApplyMountFoldersCaptionFontAndSize()
{
    HWND mountFolders = GetDlgItem(HWindow, IDC_CHD_SHOWMOUNTFOLDERS);
    HWND groupBox = GetDlgItem(HWindow, IDC_STATIC_5);
    if (mountFolders == NULL || groupBox == NULL)
        return;

    // CCommonPropSheetPage applies the final default/custom dialog font after
    // the concrete WM_INITDIALOG handler returns. Copy that final groupbox font
    // only now, then measure exactly the font path used by darkmodelib.
    HFONT groupFont = (HFONT)SendMessage(groupBox, WM_GETFONT, 0, 0);
    if (groupFont != NULL)
        SendMessage(mountFolders, WM_SETFONT, (WPARAM)groupFont, FALSE);

    RECT mountFoldersRect;
    if (!GetWindowRect(mountFolders, &mountFoldersRect))
        return;

    HTHEME theme = OpenThemeData(mountFolders, L"Button");
    HDC dc = HANDLES(GetDC(mountFolders));
    if (theme != NULL && dc != NULL)
    {
        int textLength = GetWindowTextLengthW(mountFolders);
        std::wstring text(textLength + 1, L'\0');
        GetWindowTextW(mountFolders, &text[0], textLength + 1);

        RECT textExtent = {};
        SIZE glyphSize = {};
        BOOL textMeasured = FALSE;
        if (GetPropW(mountFolders, L"Darkmodelib.Button.UseConfiguredFont") != NULL && groupFont != NULL)
        {
            HFONT oldFont = (HFONT)SelectObject(dc, groupFont);
            textMeasured = DrawTextW(dc, text.c_str(), -1, &textExtent,
                                     DT_SINGLELINE | DT_CALCRECT) != 0;
            SelectObject(dc, oldFont);
        }
        else
        {
            textMeasured = SUCCEEDED(GetThemeTextExtent(theme, dc, BP_GROUPBOX, GBS_NORMAL,
                                                       text.c_str(), -1, DT_SINGLELINE,
                                                       NULL, &textExtent));
        }
        if (textMeasured &&
            SUCCEEDED(GetThemePartSize(theme, dc, BP_CHECKBOX, CBS_UNCHECKEDNORMAL,
                                       NULL, TS_DRAW, &glyphSize)))
        {
            int captionMargin = MulDiv(4, GetDPIForWindow(HWindow), USER_DEFAULT_SCREEN_DPI);
            int glyphGap = MulDiv(3, GetDPIForWindow(HWindow), USER_DEFAULT_SCREEN_DPI);
            int width = glyphSize.cx + glyphGap + textExtent.right - textExtent.left + captionMargin;
            SetWindowPos(mountFolders, NULL, 0, 0, width,
                         mountFoldersRect.bottom - mountFoldersRect.top,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    if (dc != NULL)
        HANDLES(ReleaseDC(mountFolders, dc));
    if (theme != NULL)
        CloseThemeData(theme);
    InvalidateRect(mountFolders, NULL, TRUE);
}

INT_PTR
CCfgPageChangeDrive::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDC_CHD_BLOCKORDER_LABEL)
        {
            if (GetFocus() != HBlockList && HBlockList != NULL)
                SetFocus(HBlockList);
            switch (HIWORD(wParam))
            {
            case TLBHDR_TOP:
                MoveBlockOrder(TRUE, TRUE);
                break;
            case TLBHDR_UP:
                MoveBlockOrder(TRUE, FALSE);
                break;
            case TLBHDR_DOWN:
                MoveBlockOrder(FALSE, FALSE);
                break;
            case TLBHDR_BOTTOM:
                MoveBlockOrder(FALSE, TRUE);
                break;
            }
            break;
        }
        if (LOWORD(wParam) == IDC_CHD_SHOWMOUNTFOLDERS && HIWORD(wParam) == BN_CLICKED)
        {
            EnableMountFolderControls();
        }
        if (LOWORD(wParam) == IDC_CHD_SHOWWSLDRIVEBAR && HIWORD(wParam) == BN_CLICKED)
            SyncWslBlockOrderRow();
        if (LOWORD(wParam) == IDC_CHD_MOUNTFOLDERS_MODE && HIWORD(wParam) == CBN_SELCHANGE)
            EnableMountFolderControls();
        if (LOWORD(wParam) == IDL_CHD_DRIVES || LOWORD(wParam) == IDL_CHD_SEPARATORS)
        {
            if (HIWORD(wParam) == LBN_SETFOCUS || HIWORD(wParam) == LBN_KILLFOCUS)
            {
                InvalidateRect((HWND)lParam, NULL, TRUE);
                return 0;
            }
        }
        break;
    }

    case WM_INITDIALOG:
    {
        HWND mountFolders = GetDlgItem(HWindow, IDC_CHD_SHOWMOUNTFOLDERS);
        SetPropW(mountFolders,
                 L"Darkmodelib.Button.UseGroupboxCaptionStyle", reinterpret_cast<HANDLE>(1));
        PostMessage(HWindow, WM_APP_CHANGE_DRIVE_APPLY_CAPTION_FONT, 0, 0);

        int staticsArr[] = {IDC_STATIC_6, IDS_CHD_HOTPATHS, IDC_STATIC_7, IDS_CHD_PLUGINS, IDC_STATIC_8, 0};
        CondenseStaticTexts(HWindow, staticsArr);

        // store dimensions of the largest character in CharSize
        HFONT hFont = (HFONT)SendDlgItemMessage(HWindow, IDL_CHD_DRIVES, WM_GETFONT, 0, 0);
        HDC hDC = HANDLES(GetDC(HWindow));
        HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);
        char buff[] = " :";
        int i;
        for (i = 0; i < DRIVES_COUNT; i++)
        {
            buff[0] = FIRST_DRIVE + i;
            SIZE sz;
            GetTextExtentPoint32(hDC, buff, 2, &sz);
            if (sz.cx > CharSize.cx || sz.cy > CharSize.cy)
                CharSize = sz;
        }
        SelectObject(hDC, hOldFont);
        HANDLES(ReleaseDC(HWindow, hDC));

        // improved list boxes -- double-click works, clicks outside an item are ignored
        new CDriveListBox(HWindow, IDL_CHD_DRIVES);
        new CDriveListBox(HWindow, IDL_CHD_SEPARATORS);

        // setup listboxes
        InitList(IDL_CHD_DRIVES);
        InitList(IDL_CHD_SEPARATORS);

        // HINTS for Drives, Hot Paths, Plugins
        CHyperLink* hl;
        hl = new CHyperLink(HWindow, IDS_CHD_HOTPATHS, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_CHDHOTPATHS_HINT));
        hl = new CHyperLink(HWindow, IDS_CHD_PLUGINS, STF_DOTUNDERLINE);
        if (hl != NULL)
            hl->SetActionShowHint(LoadStr(IDS_CHDPLUGINS_HINT));

        HBlockList = GetDlgItem(HWindow, IDC_CHD_BLOCKORDER);
        if (HBlockList != NULL)
        {
            ListView_SetExtendedListViewStyleEx(HBlockList, LVS_EX_FULLROWSELECT, LVS_EX_FULLROWSELECT);
            LONG style = GetWindowLong(HBlockList, GWL_STYLE);
            SetWindowLong(HBlockList, GWL_STYLE, style | LVS_NOCOLUMNHEADER);
            RECT listRect;
            GetClientRect(HBlockList, &listRect);
            LVCOLUMN column;
            memset(&column, 0, sizeof(column));
            column.mask = LVCF_WIDTH;
            column.cx = listRect.right - listRect.left;
            if (column.cx < 1)
                column.cx = 1;
            ListView_InsertColumn(HBlockList, 0, &column);
#ifdef new
#undef new
#define RESTORE_CHANGE_DRIVE_ORDER_HEADER_DEBUG_NEW_MACRO
#endif
            BlockHeader = new (std::nothrow) CToolbarHeader(HWindow, IDC_CHD_BLOCKORDER_LABEL, HBlockList,
                                                            TLBHDRMASK_TOP | TLBHDRMASK_UP | TLBHDRMASK_DOWN | TLBHDRMASK_BOTTOM);
#ifdef RESTORE_CHANGE_DRIVE_ORDER_HEADER_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_CHANGE_DRIVE_ORDER_HEADER_DEBUG_NEW_MACRO
#endif
            if (BlockHeader == NULL)
                TRACE_E(LOW_MEMORY);
            else
                BlockHeader->EnableToolbar(0);
        }

        if (!IsWslAvailable())
        {
            HWND unavailable = GetDlgItem(HWindow, IDC_CHD_SHOWWSLDRIVEBAR);
            HWND tooltip = CreateWindowEx(0, TOOLTIPS_CLASS, NULL, TTS_NOPREFIX | TTS_ALWAYSTIP,
                                           CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                                           HWindow, NULL, HInstance, NULL);
            if (tooltip != NULL && unavailable != NULL)
            {
                TOOLINFO toolInfo;
                memset(&toolInfo, 0, sizeof(toolInfo));
                toolInfo.cbSize = sizeof(toolInfo);
                toolInfo.uFlags = TTF_SUBCLASS;
                toolInfo.hwnd = HWindow;
                toolInfo.uId = IDC_CHD_SHOWWSLDRIVEBAR;
                toolInfo.hinst = HInstance;
                static char wslUnavailableTip[300];
                lstrcpyn(wslUnavailableTip, LoadStr(IDS_CHD_WSL_NOTFOUND), sizeof(wslUnavailableTip));
                toolInfo.lpszText = wslUnavailableTip;
                GetWindowRect(unavailable, &toolInfo.rect);
                MapWindowPoints(NULL, HWindow, (LPPOINT)&toolInfo.rect, 2);
                SendMessage(tooltip, TTM_ADDTOOL, 0, (LPARAM)&toolInfo);
                SendMessage(tooltip, TTM_SETDELAYTIME, TTDT_INITIAL, 400);
                SendMessage(tooltip, TTM_SETMAXTIPWIDTH, 0, 300);
            }
        }

        break;
    }

    case WM_SIZE:
    {
        const INT_PTR result = CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
        if (HBlockList != NULL)
        {
            RECT listRect;
            GetClientRect(HBlockList, &listRect);
            int width = listRect.right - listRect.left;
            if (width < 1)
                width = 1;
            ListView_SetColumnWidth(HBlockList, 0, width);
        }
        return result;
    }

    case WM_NOTIFY:
    {
        LPNMHDR header = (LPNMHDR)lParam;
        if (header->idFrom == IDC_CHD_BLOCKORDER &&
            (header->code == LVN_ITEMCHANGED || header->code == NM_CLICK || header->code == NM_SETFOCUS))
            EnableBlockOrderButtons();
        break;
    }

    case WM_APP_CHANGE_DRIVE_APPLY_CAPTION_FONT:
        ApplyMountFoldersCaptionFontAndSize();
        return 0;

    case WM_DRAWITEM:
    {
        LPDRAWITEMSTRUCT lpdis = (LPDRAWITEMSTRUCT)lParam;
        if ((int)lpdis->itemID >= 0 && (int)lpdis->itemID < DRIVES_COUNT)
        {
            RECT r = lpdis->rcItem;
            HDC hDC = lpdis->hDC;

            BOOL selected = (lpdis->itemState & ODS_SELECTED) != 0;
            BOOL focused = (GetFocus() == lpdis->hwndItem);

            const bool useDark = DarkModeShouldUseDarkColors();
            const DarkModeColors& darkColors = DarkModeGetColors();

            COLORREF bkBrushColor;
            if (useDark)
                bkBrushColor = darkColors.background;
            else
                bkBrushColor = GetSysColor(COLOR_WINDOW);
            HBRUSH bkBrush = CreateSolidBrush(bkBrushColor);
            FillRect(hDC, &r, bkBrush);
            DeleteObject(bkBrush);

            if (selected)
            {
                RECT rr = r;
                InflateRect(&rr, -1, -1);
                COLORREF selColor;
                if (useDark)
                    selColor = RGB(0x33, 0x33, 0x33);
                else
                    selColor = GetSysColor(focused ? COLOR_HIGHLIGHT : COLOR_3DFACE);
                HBRUSH selBrush = CreateSolidBrush(selColor);
                FillRect(hDC, &rr, selBrush);
                DeleteObject(selBrush);
            }

            COLORREF textColor;
            if (useDark)
                textColor = darkColors.readableText;
            else if (selected)
                textColor = GetSysColor(focused ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT);
            else
                textColor = GetSysColor(COLOR_GRAYTEXT);

            SetTextColor(hDC, textColor);
            SetBkMode(hDC, TRANSPARENT);
            RECT dr = r;
            char text[] = " :";
            text[0] = FIRST_DRIVE + lpdis->itemID;
            DrawText(hDC, text, 2, &dr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            if (lpdis->itemState & ODS_FOCUS)
            {
                SetTextColor(hDC, useDark ? darkColors.readableText : GetSysColor(COLOR_WINDOWTEXT));
                DrawFocusRect(hDC, &r);
            }
        }
        return TRUE;
    }

    case WM_CHARTOITEM:
    {
        int index = LowerCase[LOBYTE(LOWORD(wParam))] - 'a';
        HWND hList = (HWND)lParam;
        SendMessage(hList, LB_SETCARETINDEX, index, FALSE);
        BOOL selected = (BOOL)SendMessage(hList, LB_GETSEL, index, 0);
        SendMessage(hList, LB_SETSEL, !selected, index);
        return -1;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPagePanels
//

CCfgPagePanels::CCfgPagePanels()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_PANELS, IDD_CFGPAGE_PANELS, PSP_USETITLE, NULL)
{
}

void CCfgPagePanels::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPagePanels::Transfer()");

    int oldUseTabs = Configuration.UsePanelTabs;
    int oldSortUsesLocale = Configuration.SortUsesLocale;
    int oldSortDetectNumbers = Configuration.SortDetectNumbers;

    // keep values in Configuration.FileNameFormat for backward compatibility
    const int MANGLE_ITEMS = 6;
    int mangles[MANGLE_ITEMS] = {4 /*ONTHEDISK*/, 5 /*EXPLORER*/, 6 /*VC*/, 7 /*PARTMIXEDCASE*/, 2 /*LOWERCASE*/, 3 /*UPPERCASE*/};

    const int SIZE_ITEMS = 3;
    int sizes[SIZE_ITEMS] = {SIZE_FORMAT_BYTES, SIZE_FORMAT_KB, SIZE_FORMAT_MIXED};

    if (ti.Type == ttDataToWindow)
    {
        int resIDs[MANGLE_ITEMS] = {IDS_NAMEMANGLE_ONTHEDISK, IDS_NAMEMANGLE_EXPLORER, IDS_NAMEMANGLE_VC, IDS_NAMEMANGLE_PARTMIXEDCASE, IDS_NAMEMANGLE_LOWERCASE, IDS_NAMEMANGLE_UPPERCASE}; // must correspond with TITLE_BAR_MODE_xxx
        BOOL selected = FALSE;
        int i;
        for (i = 0; i < MANGLE_ITEMS; i++)
        {
            SendDlgItemMessage(HWindow, IDC_NAMEMANGLE, CB_ADDSTRING, 0, (LPARAM)LoadStr(resIDs[i]));
            if (!selected && Configuration.FileNameFormat == mangles[i])
            {
                SendDlgItemMessage(HWindow, IDC_NAMEMANGLE, CB_SETCURSEL, i, 0);
                selected = TRUE;
            }
        }
        if (!selected)
            SendDlgItemMessage(HWindow, IDC_NAMEMANGLE, CB_SETCURSEL, 0, 0); // ONTHEDISK

        int resID2s[SIZE_ITEMS] = {IDS_SIZEMODE_BYTES, IDS_SIZEMODE_KB, IDS_SIZEMODE_MIXED}; // must correspond with TITLE_BAR_MODE_xxx
        selected = FALSE;
        for (i = 0; i < SIZE_ITEMS; i++)
        {
            SendDlgItemMessage(HWindow, IDC_SIZEFORMAT, CB_ADDSTRING, 0, (LPARAM)LoadStr(resID2s[i]));
            if (!selected && Configuration.SizeFormat == sizes[i])
            {
                SendDlgItemMessage(HWindow, IDC_SIZEFORMAT, CB_SETCURSEL, i, 0);
                selected = TRUE;
            }
        }
        if (!selected)
            SendDlgItemMessage(HWindow, IDC_SIZEFORMAT, CB_SETCURSEL, 0, 0); // SIZE_FORMAT_BYTES
    }
    else
    {
        int index = (int)SendDlgItemMessage(HWindow, IDC_NAMEMANGLE, CB_GETCURSEL, 0, 0);
        if (index < 0 || index >= MANGLE_ITEMS)
            index = 0; // ONTHEDISK
        Configuration.FileNameFormat = mangles[index];

        index = (int)SendDlgItemMessage(HWindow, IDC_SIZEFORMAT, CB_GETCURSEL, 0, 0);
        if (index < 0 || index >= SIZE_ITEMS)
            index = 0; // SIZE_FORMAT_BYTES
        Configuration.SizeFormat = sizes[index];
    }

    ti.CheckBox(IDC_PANELS_USETABS, Configuration.UsePanelTabs);
    // Older language modules may not yet contain this optional display control.
    if (GetDlgItem(HWindow, IDC_BRANCH_RELATIVE_PATHS) != NULL)
        ti.CheckBox(IDC_BRANCH_RELATIVE_PATHS, Configuration.BranchViewRelativePaths);
    ti.CheckBox(IDC_NOTHIDDENSYSTEM, Configuration.NotHiddenSystemFiles);
    ti.CheckBox(IDC_INCLUDEDIRS, Configuration.IncludeDirs);
    ti.CheckBox(IDC_DISABLEDANDD, Configuration.UseDragDropMinTime);
    ti.EditLine(IDE_DRAGDROPDELAY, Configuration.DragDropMinTime);
    ti.CheckBox(IDC_QUICKSEARCH_ALT, Configuration.QuickSearchEnterAlt);
    ti.CheckBox(IDE_PRIMARYCTXMENU, Configuration.PrimaryContextMenu);
    ti.CheckBox(IDC_SHIFTFORHOTPATHS, Configuration.ShiftForHotPaths);
    ti.CheckBox(IDC_CLICKTORENAME, Configuration.ClickQuickRename);
    ti.CheckBox(IDC_SORTUSESLOCALE, Configuration.SortUsesLocale);
    ti.CheckBox(IDC_SORTDETECTNUMBERS, Configuration.SortDetectNumbers);
    ti.CheckBox(IDC_SORTNEWERONTOP, Configuration.SortNewerOnTop);
    ti.CheckBox(IDC_SORTDIRSBYEXT, Configuration.SortDirsByExt);
    ti.CheckBox(IDC_SORTDIRSBYNAME, Configuration.SortDirsByName);

    if (ti.Type == ttDataToWindow)
        EnableControls();
    else
    {
        if (oldUseTabs != Configuration.UsePanelTabs)
            MainWindow->HandlePanelTabsEnabledChange(oldUseTabs != 0);

        if (oldSortUsesLocale != Configuration.SortUsesLocale ||
            oldSortDetectNumbers != Configuration.SortDetectNumbers)
        {
            int totalPanels = MainWindow->LeftPanelTabs.Count + MainWindow->RightPanelTabs.Count +
                              MainWindow->GetDetachedTabCount();
            TDirectArray<CFilesWindow*> panels(totalPanels, totalPanels);
            for (int i = 0; i < MainWindow->LeftPanelTabs.Count; i++)
                panels.Add(MainWindow->LeftPanelTabs[i]);
            for (int i = 0; i < MainWindow->RightPanelTabs.Count; i++)
                panels.Add(MainWindow->RightPanelTabs[i]);
            for (int i = 0; i < MainWindow->GetDetachedTabCount(); ++i)
                panels.Add(MainWindow->GetDetachedTabAt(i));

            for (int i = 0; i < panels.Count; i++)
            {
                CFilesWindow* panel = panels[i];
                if (panel != NULL)
                {
                    if (panel->UseSystemIcons || panel->UseThumbnails)
                        panel->SleepIconCacheThread();
                    panel->SortDirectory();
                    if (panel->UseSystemIcons || panel->UseThumbnails)
                        panel->WakeupIconCacheThread();
                    if (panel == MainWindow->LeftPanel || panel == MainWindow->RightPanel)
                        panel->RefreshListBox(-1, -1, -1, FALSE, FALSE);
                }
            }
        }
    }
}

void CCfgPagePanels::EnableControls()
{
    BOOL useDDMin = IsDlgButtonChecked(HWindow, IDC_DISABLEDANDD);
    EnableWindow(GetDlgItem(HWindow, IDE_DRAGDROPDELAY), useDDMin);
}

INT_PTR
CCfgPagePanels::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
    {
        if (HIWORD(wParam) == BN_CLICKED)
        {
            EnableControls();
            if (LOWORD(wParam) == IDC_PANELS_USETABS)
            {
                BOOL useTabs = IsDlgButtonChecked(HWindow, IDC_PANELS_USETABS) == BST_CHECKED;
                SendMessage(::GetParent(HWindow), WM_CFG_UPDATE_TABS_VISIBILITY, useTabs, 0);
            }
        }
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

//
// ****************************************************************************
// CCfgPageTabs
//

CCfgPageTabs::CCfgPageTabs()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_TABS, IDD_CFGPAGE_TABS, PSP_USETITLE, NULL)
{
    activeBorderColorBtn = NULL;
    tabActiveBorderColor = CLR_INVALID;
}

static COLORREF TabActiveBorderGetDefaultColor()
{
    COLORREF borderColor;
    if (CurrentColors != NULL)
        borderColor = GetCOLORREF(CurrentColors[ACTIVE_CAPTION_BK]);
    else if (DarkModeShouldUseDarkColors())
        borderColor = DarkModeGetDialogBackgroundColor();
    else
        borderColor = GetSysColor(COLOR_ACTIVECAPTION);
    return LightenColorSimple(borderColor, 96);
}

void CCfgPageTabs::UpdateColorButton()
{
    if (activeBorderColorBtn != NULL)
    {
        BOOL checked = SendDlgItemMessage(HWindow, IDC_TABS_ACTIVEBORDER, BM_GETCHECK, 0, 0) == BST_CHECKED;
        EnableWindow(activeBorderColorBtn->HWindow, checked);
    }
}

INT_PTR CCfgPageTabs::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        INT_PTR ret = CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
        tabActiveBorderColor = Configuration.TabActiveBorderColor;
        activeBorderColorBtn = new CColorArrowButton(HWindow, IDC_TABS_ACTIVEBORDER_COLOR, TRUE);
        COLORREF color = (tabActiveBorderColor != CLR_INVALID) ? tabActiveBorderColor : TabActiveBorderGetDefaultColor();
        activeBorderColorBtn->SetColor(color, color);
        UpdateColorButton();
        return ret;
    }

    case WM_COMMAND:
    {
        WORD cmd = LOWORD(wParam);
        WORD code = HIWORD(wParam);

        if (cmd == IDC_TABS_ACTIVEBORDER && code == BN_CLICKED)
        {
            UpdateColorButton();
            break;
        }

        if (cmd == IDC_TABS_ACTIVEBORDER_COLOR && code == BN_CLICKED)
        {
            HMENU hMenu = CreatePopupMenu();
            if (hMenu != NULL)
            {
                BOOL isCustom = (tabActiveBorderColor != CLR_INVALID);
                InsertMenu(hMenu, 0xFFFFFFFF, isCustom ? MF_CHECKED : 0 | MF_BYCOMMAND | MF_STRING, 1, LoadStr(IDS_TABBORDER_CUSTOM_COLOR));
                InsertMenu(hMenu, 0xFFFFFFFF, isCustom ? 0 : MF_CHECKED | MF_BYCOMMAND | MF_STRING, 2, LoadStr(IDS_TABBORDER_AUTO_COLOR));

                TPMPARAMS tpmPar;
                tpmPar.cbSize = sizeof(tpmPar);
                GetWindowRect(activeBorderColorBtn->HWindow, &tpmPar.rcExclude);
                DWORD result = TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_RIGHTBUTTON,
                                                tpmPar.rcExclude.right, tpmPar.rcExclude.top, HWindow, &tpmPar);
                if (result == 1)
                {
                    CHOOSECOLOR cc;
                    cc.lStructSize = sizeof(cc);
                    cc.hwndOwner = HWindow;
                    cc.lpCustColors = (LPDWORD)CustomColors;
                    cc.rgbResult = (tabActiveBorderColor != CLR_INVALID) ? tabActiveBorderColor : TabActiveBorderGetDefaultColor();
                    cc.Flags = CC_RGBINIT | CC_FULLOPEN;
                    DarkModePrepareChooseColor(&cc);
                    if (ChooseColor(&cc) == TRUE)
                    {
                        tabActiveBorderColor = cc.rgbResult;
                        activeBorderColorBtn->SetColor(cc.rgbResult, cc.rgbResult);
                    }
                }
                else if (result == 2)
                {
                    tabActiveBorderColor = CLR_INVALID;
                    COLORREF color = TabActiveBorderGetDefaultColor();
                    activeBorderColorBtn->SetColor(color, color);
                }
                DestroyMenu(hMenu);
            }
            return TRUE;
        }
        break;
    }

    case WM_NOTIFY:
    {
        NMHDR* nmhdr = reinterpret_cast<NMHDR*>(lParam);
        if (nmhdr->code == PSN_KILLACTIVE)
        {
            Configuration.TabActiveBorderColor = tabActiveBorderColor;
        }
        break;
    }
    }

    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}

void CCfgPageTabs::Transfer(CTransferInfo& ti)
{
    CALL_STACK_MESSAGE1("CCfgPageTabs::Transfer()");

    const int MODE_ITEMS = 3;
    int modes[MODE_ITEMS] = {TITLE_BAR_MODE_DIRECTORY, TITLE_BAR_MODE_COMPOSITE, TITLE_BAR_MODE_FULLPATH};

    int oldMinWidth = Configuration.TabButtonMinWidth;
    int oldMaxWidth = Configuration.TabButtonMaxWidth;
    int oldCustomHeight = Configuration.TabButtonCustomHeight;
    int oldActiveBorder = Configuration.TabActiveBorder;
    COLORREF oldActiveBorderColor = Configuration.TabActiveBorderColor;
    int oldCloseButtonActive = Configuration.TabCloseButtonActive;
    int oldCloseButtonAll = Configuration.TabCloseButtonAll;

    ti.EditLine(IDC_TABS_MINWIDTH, Configuration.TabButtonMinWidth);
    ti.EditLine(IDC_TABS_MAXWIDTH, Configuration.TabButtonMaxWidth);
    ti.EditLine(IDC_TABS_HEIGHT, Configuration.TabButtonCustomHeight);
    ti.CheckBox(IDC_TABS_ACTIVEBORDER, Configuration.TabActiveBorder);
    ti.CheckBox(IDC_TABS_CLOSEBUTTONACTIVE, Configuration.TabCloseButtonActive);
    ti.CheckBox(IDC_TABS_CLOSEBUTTONALL, Configuration.TabCloseButtonAll);

    if (ti.Type == ttDataToWindow)
    {
        int resIDs[MODE_ITEMS] = {IDS_TITLEBAR_DIRECTORY, IDS_TITLEBAR_COMPOSITE, IDS_TITLEBAR_FULLPATH};
        SendDlgItemMessage(HWindow, IDC_TABS_MODE, CB_RESETCONTENT, 0, 0);
        BOOL selected = FALSE;
        for (int i = 0; i < MODE_ITEMS; i++)
        {
            SendDlgItemMessage(HWindow, IDC_TABS_MODE, CB_ADDSTRING, 0, (LPARAM)LoadStr(resIDs[i]));
            if (!selected && Configuration.TabCaptionMode == modes[i])
            {
                SendDlgItemMessage(HWindow, IDC_TABS_MODE, CB_SETCURSEL, i, 0);
                selected = TRUE;
            }
        }
        if (!selected)
            SendDlgItemMessage(HWindow, IDC_TABS_MODE, CB_SETCURSEL, 0, 0);

        const int ALIGN_ITEMS = 2;
        int alignments[ALIGN_ITEMS] = {TAB_CAPTION_ALIGN_LEFT, TAB_CAPTION_ALIGN_CENTER};
        int alignResIDs[ALIGN_ITEMS] = {IDS_TABCAPTIONALIGN_LEFT, IDS_TABCAPTIONALIGN_CENTER};
        SendDlgItemMessage(HWindow, IDC_TABS_ALIGN, CB_RESETCONTENT, 0, 0);
        selected = FALSE;
        for (int i = 0; i < ALIGN_ITEMS; ++i)
        {
            SendDlgItemMessage(HWindow, IDC_TABS_ALIGN, CB_ADDSTRING, 0, (LPARAM)LoadStr(alignResIDs[i]));
            if (!selected && Configuration.TabCaptionAlignment == alignments[i])
            {
                SendDlgItemMessage(HWindow, IDC_TABS_ALIGN, CB_SETCURSEL, i, 0);
                selected = TRUE;
            }
        }
        if (!selected)
            SendDlgItemMessage(HWindow, IDC_TABS_ALIGN, CB_SETCURSEL, 1, 0);

        SendDlgItemMessage(HWindow, IDC_TABS_MINWIDTH, EM_LIMITTEXT, 4, 0);
        SendDlgItemMessage(HWindow, IDC_TABS_MAXWIDTH, EM_LIMITTEXT, 4, 0);
        SendDlgItemMessage(HWindow, IDC_TABS_HEIGHT, EM_LIMITTEXT, 4, 0);
    }
    else
    {
        const int ALIGN_ITEMS = 2;
        int alignments[ALIGN_ITEMS] = {TAB_CAPTION_ALIGN_LEFT, TAB_CAPTION_ALIGN_CENTER};
        int index = (int)SendDlgItemMessage(HWindow, IDC_TABS_MODE, CB_GETCURSEL, 0, 0);
        if (index < 0 || index >= MODE_ITEMS)
            index = 0;
        int alignIndex = (int)SendDlgItemMessage(HWindow, IDC_TABS_ALIGN, CB_GETCURSEL, 0, 0);
        if (alignIndex < 0 || alignIndex >= ALIGN_ITEMS)
            alignIndex = 1;

        if (Configuration.TabButtonMinWidth < 0)
            Configuration.TabButtonMinWidth = 0;
        if (Configuration.TabButtonMaxWidth < 0)
            Configuration.TabButtonMaxWidth = 0;
        if (Configuration.TabButtonCustomHeight < 0)
            Configuration.TabButtonCustomHeight = 0;
        if (Configuration.TabButtonMinWidth > 0 && Configuration.TabButtonMaxWidth > 0 &&
            Configuration.TabButtonMinWidth > Configuration.TabButtonMaxWidth)
            Configuration.TabButtonMinWidth = Configuration.TabButtonMaxWidth;

        Configuration.TabActiveBorderColor = tabActiveBorderColor;
        int oldMode = Configuration.TabCaptionMode;
        Configuration.TabCaptionMode = modes[index];
        bool modeChanged = (Configuration.TabCaptionMode != oldMode);
        int newAlignment = alignments[alignIndex];
        bool alignmentChanged = (Configuration.TabCaptionAlignment != newAlignment);
        Configuration.TabCaptionAlignment = newAlignment;
        bool minChanged = (Configuration.TabButtonMinWidth != oldMinWidth);
        bool maxChanged = (Configuration.TabButtonMaxWidth != oldMaxWidth);
        bool customHeightChanged = (Configuration.TabButtonCustomHeight != oldCustomHeight);
        bool activeBorderChanged = (Configuration.TabActiveBorder != oldActiveBorder);
        bool activeBorderColorChanged = (Configuration.TabActiveBorderColor != oldActiveBorderColor);
        bool closeActiveChanged = (Configuration.TabCloseButtonActive != oldCloseButtonActive);
        bool closeAllChanged = (Configuration.TabCloseButtonAll != oldCloseButtonAll);
        if ((modeChanged || minChanged || maxChanged || activeBorderChanged || activeBorderColorChanged ||
             alignmentChanged || closeActiveChanged || closeAllChanged || customHeightChanged) &&
            MainWindow != NULL)
            MainWindow->RefreshPanelTabLayout(customHeightChanged);
    }
}

//
// ****************************************************************************
// CTaskListDialog
//

CTaskListDialog::CTaskListDialog(HWND parent) : CCommonDialog(HLanguage, IDD_TASKLIST, IDD_TASKLIST, parent)
{
    DisplayedVersion = 0;
}

void CTaskListDialog::Refresh()
{
    CALL_STACK_MESSAGE1("CTaskListDialog::Refresh()");

    HWND list = GetDlgItem(HWindow, IDC_SALAMLIST);
    if (list == NULL)
    {
        TRACE_E("Unexpected situation in CTaskListDialog::Refresh()");
        return;
    }

    // save the text of the previously selected item
    char oldSelected[250];
    int oldIndex = (int)SendMessage(list, LB_GETCURSEL, 0, 0);
    if (oldIndex == LB_ERR || SendMessage(list, LB_GETTEXT, oldIndex, (LPARAM)oldSelected) == LB_ERR)
        oldSelected[0] = 0;

    SendMessage(list, LB_RESETCONTENT, 0, 0);

    CProcessListItem items[MAX_TL_ITEMS];
    int c = TaskList.GetItems(items, &DisplayedVersion);
    DWORD PID = GetCurrentProcessId();
    int i;
    for (i = 0; i < c; i++)
    {
        char date[50], time[50];
        if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, &items[i].StartTime, NULL, time, 50) == 0)
        {
            sprintf(time, "%u:%02u:%02u", items[i].StartTime.wHour, items[i].StartTime.wMinute,
                    items[i].StartTime.wSecond);
        }
        if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &items[i].StartTime, NULL, date, 50) == 0)
        {
            sprintf(date, "%u.%u.%u", items[i].StartTime.wDay, items[i].StartTime.wMonth,
                    items[i].StartTime.wYear);
        }

        char buf[100];
        sprintf(buf, LoadStr(IDS_TASKLISTLINE), items[i].PID, date, time,
                (items[i].PID == PID ? LoadStr(IDS_TASKLISTCURLINE) : ""));
        SendMessage(list, LB_ADDSTRING, 0, (LPARAM)buf);

        if (strcmp(buf, oldSelected) == 0)
            SendMessage(list, LB_SETCURSEL, i, 0);
    }
    if (SendMessage(list, LB_GETCURSEL, 0, 0) == LB_ERR)
        SendMessage(list, LB_SETCURSEL, 0, 0); // fallback
}

DWORD
CTaskListDialog::GetCurPID()
{
    HWND list = GetDlgItem(HWindow, IDC_SALAMLIST);
    if (list != NULL)
    {
        int i = (int)SendMessage(list, LB_GETCARETINDEX, 0, 0);
        char buf[100];
        if (SendMessage(list, LB_GETTEXT, i, (LPARAM)buf) != LB_ERR)
        {
            char* s = buf + 4;
            char* end = s;
            while (*end != ' ' && *end != 0)
                end++;
            *end = 0;
            return atoi(s);
        }
    }
    return -1;
}

INT_PTR
CTaskListDialog::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CTaskListDialog::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        Refresh();
        SetTimer(HWindow, IDT_UPDATETASKLIST, 200, NULL);
        break;
    }

    case WM_DESTROY:
    {
        KillTimer(HWindow, IDT_UPDATETASKLIST);
        break;
    }

    case WM_TIMER:
    {
        if (wParam == IDT_UPDATETASKLIST)
        {
            DWORD version;
            TaskList.GetItems(NULL, &version);
            if (version > DisplayedVersion)
                Refresh();
            return 0;
        }
        break;
    }

    case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case IDB_BREAKTASK:
        {
            DWORD pid = GetCurPID();
            if (pid == GetCurrentProcessId())
            {
                SalMessageBox(HWindow, LoadStr(IDS_CURRENTPROCESSBREAK), LoadStr(IDS_ERRORTITLE),
                              MB_OK | MB_ICONEXCLAMATION);
                return 0;
            }
            if (pid != -1)
            {
                if (SalMessageBox(HWindow, LoadStr(IDS_CONFIRM_BREAK), LoadStr(IDS_QUESTION),
                                  MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_ICONQUESTION) == IDYES)
                {
                    if (!TaskList.FireEvent(TASKLIST_TODO_BREAK, pid))
                    {
                        TRACE_I("Unable to deliver break-message.");
                    }
                }
            }
            return 0;
        }

        case IDB_KILLTASK:
        {
            DWORD pid = GetCurPID();
            if (pid == GetCurrentProcessId())
            {
                if (SalMessageBox(HWindow, LoadStr(IDS_CURRENTPROCESSTERMINATE), LoadStr(IDS_QUESTION),
                                  MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_DEFBUTTON2 | MB_ICONQUESTION) == IDYES)
                {
                    TRACE_I("CTaskListDialog::DialogProc(IDB_KILLTASK): calling ExitProcess(668).");
                    // ExitProcess(668);
                    TerminateProcess(GetCurrentProcess(), 668); // harder exit (this call still performs some operations)
                }
                return 0;
            }
            if (pid != -1)
            {
                if (SalMessageBox(HWindow, LoadStr(IDS_CONFIRM_TERMINATE), LoadStr(IDS_QUESTION),
                                  MB_YESNO | MSGBOXEX_ESCAPEENABLED | MB_ICONQUESTION) == IDYES)
                {
                    if (!TaskList.FireEvent(TASKLIST_TODO_TERMINATE, pid))
                    {
                        TRACE_I("Unable to deliver terminate-message.");
                    }
                }
            }
            return 0;
        }

        case IDB_SHOWTASK:
        {
            DWORD pid = GetCurPID();
            if (pid != -1)
            {
                TaskList.FireEvent(TASKLIST_TODO_HIGHLIGHT, pid);
            }
            return 0;
        }

        case IDB_REFRESHLIST:
        {
            Refresh();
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
// CCfgPageKeyboard
//

CCfgPageKeyboard::CCfgPageKeyboard()
    : CCommonPropSheetPage(NULL, HLanguage, IDD_CFGPAGE_KEYBOARD, IDD_CFGPAGE_KEYBOARD, PSP_USETITLE, NULL)
{
}

void
CCfgPageKeyboard::Transfer(CTransferInfo& ti)
{
    ti.RadioButton(IDC_KEYBOARD_BACKSPACE_PARENT, 0, Configuration.BackspaceAction);
    ti.RadioButton(IDC_KEYBOARD_BACKSPACE_HISTORY, 1, Configuration.BackspaceAction);
}

INT_PTR
CCfgPageKeyboard::DialogProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CTaskListDialog::DialogProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        int staticsArr[] = {IDC_STATIC_2, IDC_KEYBOARD_SHORTCUTS, 0};
        CondenseStaticTexts(HWindow, staticsArr);

        CHyperLink* hl = new CHyperLink(HWindow, IDC_KEYBOARD_SHORTCUTS);
        if (hl != NULL)
            hl->SetActionPostCommand(CM_HELP_KEYBOARD);
        //        hl->SetActionOpen("https://www.altap.cz/salam_en/features/keyboard.html"); // beware, one more occurrence
        break;
    }

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == CM_HELP_KEYBOARD)
        {
            OpenHtmlHelp(NULL, HWindow, HHCDisplayContext, CM_HELP_KEYBOARD, FALSE);
            return 0;
        }
        break;
    }
    }
    return CCommonPropSheetPage::DialogProc(uMsg, wParam, lParam);
}
