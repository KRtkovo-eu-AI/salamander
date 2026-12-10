// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Stamp check completions with the updater epoch. | A close can ignore a startup update notice without dropping a newer check. | | Grok 4.7 |
// | 2026-12-10 | Queue newsletter annotation downloads on the updater worker. | Help reads the cached title without opening its own connection. | | Grok 4.7 |
// | 2026-12-02 | Route automatic checks through the UI thread for installed-package snapshots. | Preserve host enumeration and one-row-per-proxy behavior without worker-thread host calls. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-02 | Carry settings from the UI thread through native check completion. | Salamander configuration callbacks are main-thread-only. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-01 | Carry the caller's result-dialog policy through asynchronous checks. | Configuration checks update stored release state without opening success dialogs. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-28 | Add asynchronous catalog-icon worker handoff. | Keep image downloads off the dialog thread while restoring the original icon loading behavior. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-28 | Distinguish native installer errors from release-check errors. | Show the correct localized status after a scheduled installation fails. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-28 | Define native updater worker and UI handoff contracts. | Keep network work off the Salamander UI thread. | | openrouter/openai/gpt-6-luna-pro |
#pragma once

#include "samandarin.h"
#include "native_catalog.h"

namespace SamandarinNative
{
struct CheckCompletion
{
    HWND Owner = nullptr;
    std::wstring CurrentVersion;
    std::wstring LatestVersion;
    std::wstring Error;
    std::wstring CatalogError;
    bool UserInitiated = false;
    bool ShowIfCurrent = false;
    bool ShowResultDialogs = true;
    bool NoPublishedReleases = false;
    bool NotifyRelease = false;
    bool InstallError = false;
    bool SettingsValid = false;
    LONG ResultEpoch = 0;
    NativeUpdateSettings Settings = {};
    std::vector<PluginUpdateRow> PluginRows;
};

struct CatalogCompletion
{
    HWND Target = nullptr;
    std::vector<PluginUpdateRow> Rows;
    std::vector<std::wstring> Errors;
    bool Success = false;
};

struct CatalogIconsCompletion
{
    HWND Target = nullptr;
    std::vector<CatalogIconImage> Images;
};

struct InstallCompletion
{
    HWND Target = nullptr;
    std::wstring Status;
    std::wstring Error;
    std::vector<std::wstring> WebUrls;
    bool Success = false;
};

bool NativeUi_Initialize(HWND parent);
void NativeUi_Shutdown();
HWND NativeUi_GetMessageWindow();
BOOL NativeUi_ShowConfiguration(HWND parent, const NativeUpdateSettings& settings,
                                const std::wstring& currentVersion);
BOOL NativeUi_ShowPluginUpdates(HWND parent);
void NativeUi_NotifyColorsChanged();
void NativeUi_PostCheckCompletion(CheckCompletion* completion);
void NativeUi_PostCatalogCompletion(CatalogCompletion* completion);
void NativeUi_PostCatalogIcons(CatalogIconsCompletion* completion);
void NativeUi_PostInstallCompletion(InstallCompletion* completion);
bool NativeUi_PostAutomaticCheckRequest();
} // namespace SamandarinNative

namespace SamandarinNative
{
void NativeUpdater_RequestCatalogRefresh(HWND target);
void NativeUpdater_QueueAutomaticCheck();
bool NativeUpdater_IsCurrentCheckEpoch(LONG epoch);
void NativeUpdater_UpdateSettingsSnapshot(const NativeUpdateSettings& settings);
void NativeUpdater_RequestCatalogIcons(HWND target, const std::vector<PluginUpdateRow>& rows);
void NativeUpdater_CancelCatalogIcons(HWND target);
void NativeUpdater_QueueInstallPlan(HWND target, std::vector<PluginUpdateRow> packages,
                                    std::vector<std::wstring> webUrls);
void NativeUpdater_QueueNewsletterFetch();
}
