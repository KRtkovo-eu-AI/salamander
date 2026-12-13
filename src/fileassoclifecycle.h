// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-14 | Refresh custom handler runtime rows independently of the full projection. | Editing a named editor must reach F4 even when an unrelated association blocks the all-or-nothing projection. | https://github.com/KRtkovo-eu-AI/salamander/issues/989 | meta/muse-ember-1.1:free |
// | 2026-12-13 | Reproject canonical associations after late plugin registration. | Plugin Connect calls during startup registration can rewrite archive owners after the configuration-load projection has already run. | https://github.com/KRtkovo-eu-AI/salamander/issues/987 | meta/muse-ember-1.1:free |
// | 2026-11-08 | Expose transactional canonical model editing. | Allow the configuration page to replace validated associations without mutating legacy runtime state on failure. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Add guarded canonical association lifecycle hooks. | Keep legacy runtime configuration active until a complete projection adapter is registered. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |

#pragma once

#include "fileassocprojection.h"

class CConfigurationStorage;

namespace Salamander
{
namespace FileAssociations
{

void RegisterCanonicalRuntimeProjection(const RuntimeProjectionOperations& operations);
void ClearCanonicalRuntimeProjection();

// A malformed canonical root is reported as a load failure. A missing or
// unprojectable root is retained internally but does not replace legacy runtime
// structures or fail the surrounding configuration load.
BOOL LoadCanonicalAssociationsForLifecycle(CConfigurationStorage& storage,
                                           std::string* error = NULL);

// Saving is deliberately a no-op until the canonical model has been loaded
// and projected successfully. This prevents an empty or blocked state from
// creating or overwriting the canonical root.
BOOL SaveCanonicalAssociationsForLifecycle(CConfigurationStorage& storage,
                                           std::string* error = NULL);

// Materialize legacy/default rows into an already loaded empty lifecycle model.
// This is idempotent and lets configuration pages refresh without restarting
// after a clean configuration or an in-process migration.
BOOL EnsureCanonicalAssociationsMaterializedForConfiguration(std::string* error = NULL);

// Re-run the runtime projection for an already materialized model. Used
// after late startup plugin registration, whose Connect calls can rewrite
// legacy runtime owners (archive formats, viewer masks) after the initial
// configuration-load projection. An unmaterialized model stays deferred to
// the configuration page, as before.
BOOL ReprojectCanonicalAssociationsForLifecycle(std::string* error = NULL);

// Rebuild only the runtime rows that reference custom viewers/editors from
// the current handler definitions. Used after a handler definition changes
// and as a fallback when an unrelated association blocks the full
// projection, so F4/F3 do not keep launching a stale named handler.
BOOL RefreshCustomHandlerAssociationsForLifecycle(std::string* error = NULL);

BOOL CopyCanonicalAssociationsForConfiguration(CFileAssociationModel* model,
                                                std::string* error = NULL);
BOOL ReplaceCanonicalAssociationsForConfiguration(const CFileAssociationModel& model,
                                                   std::string* error = NULL);

bool IsCanonicalRuntimeLoaded();
bool IsCanonicalRuntimeProjectionBlocked();
const RuntimeProjectionReport& GetCanonicalRuntimeProjectionReport();

} // namespace FileAssociations
} // namespace Salamander
