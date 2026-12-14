# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-14 | Regress unsaved custom handler drafts and blocked-projection editor refresh. | Ensure OK applies field edits, renames keep the handler identity, and F4 rows refresh even when the full projection is blocked. | https://github.com/KRtkovo-eu-AI/salamander/issues/989 | meta/muse-ember-1.1:free |
# | 2026-12-13 | Regress stale archive-owner repair across migration, projection, and startup registration. | Ensure ZIP ownership survives plugin-list rebuilds instead of reverting to the copied legacy index owner. | https://github.com/KRtkovo-eu-AI/salamander/issues/987 | meta/muse-ember-1.1:free |
# | 2026-12-12 | Regress custom-handler runtime refresh on Configuration OK. | Ensure accepted command, argument, and initial-directory edits replace the copied runtime handler. | https://github.com/KRtkovo-eu-AI/salamander/issues/989 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-12 | Regress stale plugin indexes in legacy archive associations. | Ensure stable ZIP targets shown in File Associations are reprojected into panel dispatch. | https://github.com/KRtkovo-eu-AI/salamander/issues/987 | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Regress confirmed full-pattern association deletion. | Remove all actions for selected patterns while keeping Set Unassigned as a separate target operation. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Regress custom-handler Add New layout and Save alignment. | Keep Add New/Delete equal-width on the left while preserving Save's original size and right alignment. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Regress custom-handler Add draft reset. | Ensure Add clears the selection and all detail fields before returning focus for a new handler. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Regress ZIP open, editor precedence, and handler-reference safety. | Keep archive dispatch consistent with Ctrl+PgDown, prefer specific editor masks, and prevent deleting referenced handlers. | https://github.com/KRtkovo-eu-AI/salamander/issues/873 | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-14 | Regress authoritative runtime handler selection. | Ensure explicit user targets beat wildcard fallback rows for viewer/editor actions and exact archive extension mappings. |  | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-14 | Regress independent runtime projection domains. | Ensure an unchanged packer table cannot reject Viewer, Alternate View, or Editor overrides. |  | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-13 | Regress runtime projection with unavailable conflict candidates. | Ensure diagnostic plugin conflicts cannot roll back a valid User override during Apply or startup. |  | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-13 | Regress association edits saved through Configuration OK. | Ensure validated action-control changes become User overrides and project into runtime handlers. |  | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-10 | Regress User badge and Conflicts filter consistency. | Ensure one user-first row status drives its text, color, conflict count, and checkbox filtering. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-10 | Regress conflict state after persisted user override reload. | Ensure conflict recomputation preserves User status for an overridden exact action key. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-10 | Guard association row badge provenance precedence. | Keep resolved user overrides visible in Status and Source without hiding remaining conflicts. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-10 | Regress in-place association pattern normalization. | Catch the input/output alias that made Apply's full-model replacement clear each row's pattern before validating it. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-10 | Guard pattern-key separation during Apply. | Catch regressions where reading action fields overwrites the selected matrix pattern with stale edit text. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-10 | Check association Apply input and persistence flow. | Guard the selected pattern fallback, user override commit, storage flush, and table reload against regressions. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-10 | Align lifecycle contract with materialized-state persistence. | Check the current storage guard instead of the removed projection-success flag. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-09 | Check association matrix selection and dark badge colors. | Keep neutral data cells, full-row selection, and readable status badges across themes. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
# | 2026-11-09 | Check first-start plugin rows and extension owner labels. | Prevent startup ordering, migration, projection, and localized owner-display regressions for issue #733. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-09 | Check immediate clean/default materialization. | Keep migrated association rows visible without requiring a restart after lifecycle load or page refresh. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-09 | Check the property-holder minimum and list-view color contract. | Keep the canonical page below the parent buttons and make provenance colors effective in dark mode. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-09 | Check narrow association layouts and loss-aware mask groups. | Prevent localized action buttons from escaping the page and prevent legacy `|` exclusions from becoming fake extensions. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check responsive matrix and Internal Viewer registration. | Prevent regressions in headers, scrolling, page navigation and access to the existing viewer settings. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check matrix filters and localized target states. | Keep the redesigned association page usable for archive-only rows, disabled overrides, and missing targets. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check resource-table separators. | Prevent rc.exe crashes caused by trailing commas after STRINGTABLE values. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check canonical editor provenance and multi-row editing. | Prevent the new page from hiding row origin metadata or making Add / Update unable to create additional entries. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check the canonical association configuration page. | Prevent the implementation from stopping at backend projection while the legacy pages remain the only UI. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check qualified lifecycle adapter calls. | Keep source-contract checks aligned with the namespace-qualified C++ integration points. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check stable plugin runtime resolution. | Ensure canonical plugin targets use persisted identities and capability checks instead of session ordinals. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-08 | Check transactional runtime projection callbacks. | Keep incomplete target resolution from mutating the legacy runtime projection. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-07 | Check the runtime projection gate. | Keep target-only migration explicit until legacy command and session-index projection is implemented. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-07 | Check migration target identity and commit boundaries. | Prevent unassigned or partially imported legacy records from entering canonical state. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-07 | Check storage adapters and loss-aware migration. | Keep portable configuration storage explicit and prevent lossy legacy masks from entering the canonical model. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-07 | Check complete association record persistence. | Prevent numeric registry gaps from being accepted as a truncated canonical model. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-07 | Check lossless canonical persistence loading. | Prevent serialized conflicts and provenance from being rewritten during transactional load. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-07 | Verify the canonical file-association model contract. | Guard normalization, provenance layering, and blocking pattern conflicts before registry/UI integration. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |

from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
HEADER = ROOT / "src" / "fileassoc.h"
IMPLEMENTATION = ROOT / "src" / "fileassoc.cpp"
PROJECT = ROOT / "src" / "vcxproj" / "salamand.vcxproj"
FILTERS = ROOT / "src" / "vcxproj" / "salamand.vcxproj.filters"
ARRAY = ROOT / "src" / "common" / "array.h"
PACK_HEADER = ROOT / "src" / "pack.h"
PACK_IMPLEMENTATION = ROOT / "src" / "pack3.cpp"
FILE_ACTIONS = ROOT / "src" / "fileswn5.cpp"
FILE_ACTION_EXECUTION = ROOT / "src" / "fileswn2.cpp"
FILE_ACTION_ARCHIVE_NAVIGATION = ROOT / "src" / "fileswn0.cpp"
LIFECYCLE_HEADER = ROOT / "src" / "fileassoclifecycle.h"
LIFECYCLE_IMPLEMENTATION = ROOT / "src" / "fileassoclifecycle.cpp"
CFG_HEADER = ROOT / "src" / "cfgdlg.h"
DIALOGS4 = ROOT / "src" / "dialogs4.cpp"
DIALOGS5 = ROOT / "src" / "dialogs5.cpp"
LANG_HEADER = ROOT / "src" / "lang" / "lang.rh"
LANG_RESOURCE = ROOT / "src" / "lang" / "lang.rc"
TEXTS_HEADER = ROOT / "src" / "texts.rh2"
TEXTS_RESOURCE = ROOT / "src" / "lang" / "texts.rc2"
SHEETS = ROOT / "src" / "common" / "sheets.cpp"
SALAMDR2 = ROOT / "src" / "salamdr2.cpp"
SALAMATRIX = ROOT / "src" / "plugins" / "salamatrix" / "salamatrix.cpp"
SALAMDR1 = ROOT / "src" / "salamdr1.cpp"


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def main() -> None:
    header = HEADER.read_text(encoding="utf-8")
    implementation = IMPLEMENTATION.read_text(encoding="utf-8")
    migration_header = (ROOT / "src" / "fileassocmigration.h").read_text(encoding="utf-8")
    migration = (ROOT / "src" / "fileassocmigration.cpp").read_text(encoding="utf-8")
    projection_header = (ROOT / "src" / "fileassocprojection.h").read_text(encoding="utf-8")
    projection = (ROOT / "src" / "fileassocprojection.cpp").read_text(encoding="utf-8")
    runtime_adapter_header = (ROOT / "src" / "fileassocruntimeadapter.h").read_text(encoding="utf-8")
    runtime_adapter = (ROOT / "src" / "fileassocruntimeadapter.cpp").read_text(encoding="utf-8")
    plugins_header = (ROOT / "src" / "plugins.h").read_text(encoding="utf-8")
    plugins_implementation = (ROOT / "src" / "plugins2.cpp").read_text(encoding="utf-8")
    lifecycle_header = (ROOT / "src" / "fileassoclifecycle.h").read_text(encoding="utf-8")
    lifecycle = (ROOT / "src" / "fileassoclifecycle.cpp").read_text(encoding="utf-8")
    mainwnd = (ROOT / "src" / "mainwnd2.cpp").read_text(encoding="utf-8")
    array = ARRAY.read_text(encoding="utf-8")
    pack_header = PACK_HEADER.read_text(encoding="utf-8")
    pack_implementation = PACK_IMPLEMENTATION.read_text(encoding="utf-8")
    file_actions = FILE_ACTIONS.read_text(encoding="utf-8")
    file_action_execution = FILE_ACTION_EXECUTION.read_text(encoding="utf-8")
    file_action_archive_navigation = FILE_ACTION_ARCHIVE_NAVIGATION.read_text(encoding="utf-8")
    project = PROJECT.read_text(encoding="utf-8")
    filters = FILTERS.read_text(encoding="utf-8")
    lifecycle_header = LIFECYCLE_HEADER.read_text(encoding="utf-8")
    lifecycle_implementation = LIFECYCLE_IMPLEMENTATION.read_text(encoding="utf-8")
    cfg_header = CFG_HEADER.read_text(encoding="utf-8")
    dialogs4 = DIALOGS4.read_text(encoding="utf-8")
    dialogs5 = DIALOGS5.read_text(encoding="utf-8")
    lang_header = LANG_HEADER.read_text(encoding="utf-8")
    lang_resource = LANG_RESOURCE.read_text(encoding="utf-8")
    texts_header = TEXTS_HEADER.read_text(encoding="utf-8")
    texts_resource = TEXTS_RESOURCE.read_text(encoding="utf-8")
    sheets = SHEETS.read_text(encoding="utf-8")
    salamdr2 = SALAMDR2.read_text(encoding="utf-8")
    salamatrix = SALAMATRIX.read_text(encoding="utf-8")
    salamdr1 = SALAMDR1.read_text(encoding="utf-8")

    for enum_name in ("Category", "PanelOperation", "Provenance", "TargetKind"):
        require(f"enum class {enum_name}" in header, f"missing canonical {enum_name} enum")
    for method in (
        "NormalizePattern",
        "PatternsOverlap",
        "AddLegacy",
        "SetUserTarget",
        "SetUnassigned",
        "ResetUserOverride",
        "Validate",
        "FindExactEffective",
        "Load",
        "Save",
    ):
        require(method in header and method in implementation, f"missing model method: {method}")

    require('value = "*.*"' in implementation, "universal pattern normalization is missing")
    normalize_start = implementation.index("bool CFileAssociationModel::NormalizePattern(")
    normalize_end = implementation.index("bool CFileAssociationModel::PatternsOverlap(", normalize_start)
    normalize_pattern = implementation[normalize_start:normalize_end]
    replace_start = implementation.index("bool CFileAssociationModel::ReplaceAssociations(")
    replace_end = implementation.index("bool CFileAssociationModel::Validate(", replace_start)
    replace_associations = implementation[replace_start:replace_end]
    require("NormalizePattern(item.Pattern.c_str(), &item.Pattern, error)" in replace_associations and
            "const std::string sourcePattern = pattern != NULL ? pattern : \"\";" in normalize_pattern and
            normalize_pattern.index("sourcePattern") < normalize_pattern.index("normalized->clear()") and
            "TrimPattern(sourcePattern.c_str())" in normalize_pattern,
            "in-place ReplaceAssociations normalization must preserve the source pattern before clearing output")
    status_start = dialogs5.index("CCfgPageFileAssociations::MatrixStatusProvenance(")
    status_end = dialogs5.index("int CCfgPageFileAssociations::MatrixSourceKind(", status_start)
    matrix_status = dialogs5[status_start:status_end]
    require(matrix_status.index("Rows[i].Pattern != row.Pattern") <
            matrix_status.index("AssociationProvenance == Salamander::FileAssociations::Provenance::User") <
            matrix_status.index("if (row.Conflict)"),
            "matrix status must prefer user overrides over retained conflicts for the same pattern")
    require("MatrixStatusProvenance(row) !=" in dialogs5 and
            "MatrixStatusProvenance(MatrixRows[i]) ==" in dialogs5 and
            "const Salamander::FileAssociations::Provenance state = MatrixStatusProvenance(row);" in dialogs5,
            "the badge, conflict filter, and conflict counts must share one effective status calculation")
    require("case Salamander::FileAssociations::Provenance::User:\n                    badgeColor = dark ? RGB(32, 120, 55) : RGB(205, 238, 215);" in dialogs5 and
            "case Salamander::FileAssociations::Provenance::Conflict:\n                    badgeColor = dark ? RGB(190, 64, 58) : RGB(250, 210, 205);" in dialogs5,
            "User and Conflict badges must use distinct colors in dark and light schemes")
    require('value = "*." + value' in implementation, "bare extensions must normalize to patterns")
    require("value.find(';')" in implementation and "value.find('|')" in implementation,
            "grouped masks must be rejected by the model")
    require("IsExactOverridePair" in implementation, "default/user layering must be explicit")
    require("const std::vector<Association> previous = Items" in implementation and
            "Items = previous" in implementation,
            "failed user edits must leave the previous model unchanged")
    require("MarkLegacyConflicts" in implementation, "legacy conflicts must remain visible")
    mark_conflicts_start = implementation.index("void CFileAssociationModel::MarkLegacyConflicts()")
    mark_conflicts_end = implementation.index("} // namespace FileAssociations", mark_conflicts_start)
    mark_conflicts = implementation[mark_conflicts_start:mark_conflicts_end]
    require("SameKey(candidate, first.Pattern, first.AssociationCategory," in mark_conflicts and
            "candidate.AssociationProvenance == Provenance::User" in mark_conflicts and
            "candidate.AssociationProvenance == Provenance::Disabled" in mark_conflicts and
            "if (hasUserOverride)\n                continue;" in mark_conflicts,
            "loading must not regenerate a conflict when the exact pattern/action has a user override")
    require("FileAssociationsCurrentSchemaVersion = 1" in implementation,
            "canonical persistence must have an explicit schema version")
    require('const char* const FileAssociationsCount = "Association Count"' in implementation and
            "DWORD associationCount = 0" in implementation and
            "for (DWORD itemIndex = 0; itemIndex < associationCount; ++itemIndex)" in implementation and
            'SetError(error, "file-association record is missing")' in implementation,
            "canonical persistence must reject missing numeric records")
    require('const char* const FileAssociationPattern = "Pattern"' in implementation,
            "association records must persist the normalized pattern")
    require("DisplayLabel" in header and
            'FileAssociationTargetLabel = "Target Label"' in implementation and
            "targetLabel.data()" in implementation and
            "AssociationTarget.DisplayLabel.c_str()" in implementation,
            "canonical targets must persist optional extension owner labels")
    require("CFileAssociationModel loaded" in implementation and
            "Items.swap(loaded.Items)" in implementation,
            "loading must replace the model only after all records are parsed")
    load_start = implementation.index("BOOL CFileAssociationModel::Load(")
    load_end = implementation.index("BOOL CFileAssociationModel::Save(", load_start)
    load_model = implementation[load_start:load_end]
    require(load_model.index("item.AssociationProvenance = item.SourceProvenance") <
            load_model.index("loaded.MarkLegacyConflicts();") and
            "loaded.MarkLegacyConflicts();" in load_model,
            "loading must restore candidate provenance and recompute only unresolved conflicts")
    require("loaded.Items.push_back(item)" in implementation and
            "item.SourceProvenance = static_cast<Provenance>(sourceProvenance)" in implementation,
            "loading must preserve serialized association fields")
    require("Remaining conflicts are diagnostic rows" in implementation and
            "first.AssociationProvenance == Provenance::Conflict" in implementation,
            "persisted legacy conflicts must remain visible during load")
    require("if (error != NULL)\n        error->clear();" in implementation,
            "successful persistence calls must not expose a stale previous error")
    require('SetError(error, "malformed file-association record")' in implementation,
            "malformed records must report an actionable load error")
    require("if (!Validate(error))" in implementation,
            "saving must reject unresolved conflicts")
    require("LoadFromConfigurationStorage" in header and
            "SaveToConfigurationStorage" in header and
            "storage.OpenConfigurationRootKey" in implementation and
            "association storage key is invalid" in implementation,
            "canonical persistence must expose the configuration-storage adapter")
    require("LegacyAssociationCandidate" in migration_header and
            "MigrateLegacyAssociations" in migration_header and
            "CFileAssociationModel staged = *model" in migration and
            "legacy association migration would lose information" in migration,
            "legacy migration must be loss-aware and transactional")
    require("strchr(candidate.Masks, ';')" in migration and
            "strchr(candidate.Masks, '|')" in migration and
            "PrepareMasks" in migration and
            "candidate.AssociationTarget" in migration and
            "target.Kind == TargetKind::Unassigned" in migration,
            "legacy migration must reject grouped, excluded, and malformed masks")
    require("if (!HasStableTargetIdentity(candidate.AssociationTarget)" in migration,
            "legacy migration must require a stable target identity")
    require(migration.index("*model = staged") >
            migration.index("if (localReport.BlockedCount != 0 || localReport.InvalidCount != 0)"),
            "legacy migration must commit only after all candidates pass")
    require("bool RuntimeProjectionBlocked" in migration_header and
            "RuntimeProjectionBlocked(false)" in migration_header and
            "localReport.RuntimeProjectionBlocked = candidateCount != 0" in migration and
            "report->RuntimeProjectionBlocked = true" in migration,
            "legacy migration must expose the guarded runtime projection state")
    require("RuntimeProjectionOperations" in projection_header and
            "RuntimeProjectionResolve" in projection_header and
            "RuntimeProjectionBegin" in projection_header and
            "RuntimeProjectionApply" in projection_header and
            "RuntimeProjectionRollback" in projection_header and
            "RuntimeProjectionCommit" in projection_header and
            "ProjectRuntimeAssociations" in projection_header,
            "runtime projection must require explicit transactional operations")
    require("operations.Begin == NULL" in projection and
            "operations.Resolve == NULL" in projection and
            "operations.Apply == NULL" in projection and
            "operations.Rollback == NULL" in projection and
            "operations.Commit == NULL" in projection and
            "operations.Rollback(operations.Context)" in projection and
            "operations.Commit(operations.Context)" in projection,
            "runtime projection must block unavailable or failed operations transactionally")
    require("RegKeyName" in plugins_header and
            "GetStableId()" in plugins_header and
            "FindByStableId(const char* stableId) const" in plugins_header and
            "pass == 0 ? plugin->GetStableId() : plugin->DLLName" in plugins_implementation and
            "_stricmp(candidate, stableId) == 0" in plugins_implementation,
            "plugins must expose a stable identity lookup independent of session order")
    require("ResolvePluginRuntimeAssociation" in runtime_adapter_header and
            "AttachPluginRuntimeResolver" in runtime_adapter_header and
            "TargetKind::Plugin" in runtime_adapter and
            "SupportViewer" in runtime_adapter and
            "SupportPanelView" in runtime_adapter and
            "SupportPanelEdit" in runtime_adapter and
            "RuntimeViewerType = -pluginIndex - 1" in runtime_adapter and
            "RuntimeArchiveIndex = -pluginIndex - 1" in runtime_adapter,
             "plugin runtime adapter must resolve stable targets and capabilities")
    resolve_runtime_start = runtime_adapter.index("bool ResolvePluginRuntimeAssociation(")
    resolve_runtime_end = runtime_adapter.index("void AttachPluginRuntimeResolver(", resolve_runtime_start)
    resolve_runtime = runtime_adapter[resolve_runtime_start:resolve_runtime_end]
    apply_runtime_start = runtime_adapter.index("bool ApplyRuntimeProjection(")
    apply_runtime_end = runtime_adapter.index("void RollbackRuntimeProjection(", apply_runtime_start)
    apply_runtime = runtime_adapter[apply_runtime_start:apply_runtime_end]
    require("IsReprojectedPanelArchivePlugin(association)" in resolve_runtime and
            "IsReprojectedPanelArchivePlugin(association)" in apply_runtime and
            "association.AssociationProvenance == Provenance::Conflict" in resolve_runtime and
            "association.AssociationProvenance == Provenance::Conflict" in apply_runtime and
            "Provenance::Default" in resolve_runtime and
            "Provenance::Default" in apply_runtime and
            "!reprojectedArchive" in resolve_runtime and
            "!reprojectedArchive" in apply_runtime and
            "context->Resolver.LastResolution.PluginIndex < 0" in apply_runtime and
            "PluginDeclaresArchiveExtension(plugin, extension)" in resolve_runtime and
            "keeping the copied legacy mapping" in apply_runtime,
            "non-user plugin archive rows must resolve stable targets across Legacy, Default, and Conflict provenance while copied rows and non-declaring conflict candidates stay passive")
    require("CorrectedLegacyArchiveTarget" in migration and
            "PluginDeclaresArchiveExtension" in migration and
            "PackerFormatConfig.IsUserOverride(formatIndex, extension)" in migration and
            "AddLegacyArchiveMaskList(&staged, PackerFormatConfig.GetExt(i)," in migration,
            "legacy archive migration must correct stale plugin owners by declared extensions unless the extension is user-owned")
    require("pass == 0 ? plugin->GetStableId() : plugin->DLLName" in plugins_implementation,
            "stable plugin lookup must fall back to DLL-name identity for associations persisted under the other identity form")
    add_viewer_start = runtime_adapter.index("bool AddViewerRow(")
    add_viewer_end = runtime_adapter.index("void RemoveExactEditorRows(", add_viewer_start)
    add_viewer = runtime_adapter[add_viewer_start:add_viewer_end]
    add_editor_start = runtime_adapter.index("bool AddEditorRow(")
    add_editor_end = runtime_adapter.index("bool StageViewerAssociation(", add_editor_start)
    add_editor = runtime_adapter[add_editor_start:add_editor_end]
    require("destination->Insert(0, item);" in add_viewer and
            "item->UserAssociationOverride" in add_viewer and
            "item->UserAssociationOverride" in add_editor and
            "FindUserViewerAssociation(masks, namePart, tmpExt)" in file_actions and
            "FindMostSpecificEditorAssociation(masks, namePart, tmpExt)" in file_actions and
            file_actions.index("FindUserViewerAssociation(masks, namePart, tmpExt)") <
            file_actions.index("for (i = 0; i < masks->Count; i++)", file_actions.index("FindUserViewerAssociation(masks, namePart, tmpExt)")) and
            "FileAssociationPatternSpecificity" in file_actions and
            "viewer = NULL;\n                                continue; // try to find another viewer" in file_actions and
            "if (handlerID != 0xFFFFFFFF)" in file_actions and
            "masks->At(i)->Masks->AgreeMasks(namePart, tmpExt)" in file_actions,
            "explicit user targets must beat wildcard mask order and rejected fallback handlers")
    editor_resolution = file_actions.index(
        "editor = FindMostSpecificEditorAssociation(masks, namePart, tmpExt)")
    editor_fallback = file_actions.index(
        "for (i = 0; i < masks->Count; i++)", editor_resolution)
    editor_resolver_start = file_actions.index(
        "static CEditorMasksItem* FindMostSpecificEditorAssociation(")
    require(editor_resolution < editor_fallback and
            "item->UserAssociationOverride" not in
                file_actions[editor_resolver_start:editor_resolution] and
            "specificity > bestSpecificity" in file_actions[
                editor_resolver_start:editor_resolution],
            "the most-specific Edit mask must beat a broader fallback before legacy mask order")

    execute_start = file_action_execution.index("void CFilesWindow::Execute(int index)")
    execute_end = file_action_execution.index("void CFilesWindow::", execute_start + 1)
    execute = file_action_execution[execute_start:execute_end]
    zip_fallback = execute.index("TryEnterFileAsArchive(index, TRUE)")
    require("IsZipArchiveFileName(file->Name)" in execute and
            "PackerFormatConfig.PackIsArchive(file->Name) == 0" in execute and
            execute.index("IsZipArchiveFileName(file->Name)") < zip_fallback <
            execute.index("BeginStopRefresh();") and
            "BOOL CFilesWindow::TryEnterFileAsArchive(int index, BOOL silentProbe)" in
                file_action_archive_navigation and
            "if (!silentProbe)" in file_action_archive_navigation and
            "return !silentProbe;" in file_action_archive_navigation,
            "default ZIP open must silently probe before shell fallback without probing unrelated files")

    custom_handler_transfer_start = dialogs5.index(
        "void CCfgPageCustomHandlers::Transfer(CTransferInfo& ti)")
    custom_handler_transfer_end = dialogs5.index(
        "void CCfgPageCustomHandlers::RefreshList()", custom_handler_transfer_start)
    custom_handler_transfer = dialogs5[custom_handler_transfer_start:custom_handler_transfer_end]
    replace_handlers = custom_handler_transfer.index(
        "ReplaceCustomHandlers(kind, Handlers, &error)")
    refresh_handlers = custom_handler_transfer.index(
        "EnsureCanonicalAssociationsMaterializedForConfiguration(")
    require(replace_handlers < refresh_handlers,
            "accepting a custom handler definition must refresh the canonical runtime projection so F4 uses its latest fields")
    require(custom_handler_transfer.index("SaveDraftIfModified();") < replace_handlers,
            "Configuration OK must apply unsaved custom handler field edits before replacing the saved handler definitions")
    save_current_start = dialogs5.index("BOOL CCfgPageCustomHandlers::SaveCurrent()")
    save_current_end = dialogs5.index("bool CCfgPageCustomHandlers::DraftDiffersFromSelectedHandler()",
                                      save_current_start)
    save_current = dialogs5[save_current_start:save_current_end]
    require("existingRow = SelectedRow;" in save_current and
            "_stricmp(Handlers[SelectedRow].Name.c_str(), name.data())" not in save_current and
            save_current.index("ReplaceCustomHandlers(kind, replacement, &error)") <
            save_current.index("RefreshCustomHandlerAssociationsForLifecycle(NULL);"),
            "saving an edited handler must keep the selected row identity across renames and refresh its runtime rows immediately")
    require("ProjectCustomHandlerAssociations" in lifecycle_implementation and
            "RefreshCustomHandlerAssociationsForLifecycle" in lifecycle_header and
            lifecycle_implementation.index("ProjectCustomHandlerAssociations(state, &customError);") >
            lifecycle_implementation.index("state.ProjectionBlocked = true;"),
            "a blocked full projection must still refresh custom viewer/editor rows so named handler edits reach F3/F4")

    delete_start = dialogs5.index("void CCfgPageCustomHandlers::DeleteCurrent()")
    delete_end = dialogs5.index("void CCfgPageCustomHandlers::UpdateButtons()", delete_start)
    delete_handler = dialogs5[delete_start:delete_end]
    require("CopyCanonicalAssociationsForConfiguration" in delete_handler and
            "TargetKind::CustomViewer" in delete_handler and
            "TargetKind::CustomEditor" in delete_handler and
            "IDS_CUSTOM_HANDLER_IN_USE" in delete_handler and
            "IDS_CUSTOM_HANDLER_ASSOCIATIONS_UNAVAILABLE" in delete_handler and
            delete_handler.index("CopyCanonicalAssociationsForConfiguration") <
            delete_handler.index("IDS_CUSTOM_HANDLER_DELETE_CONFIRM"),
            "a custom handler referenced by File Associations must not be deleted")
    add_start = dialogs5.index("void CCfgPageCustomHandlers::BeginNew()")
    add_end = dialogs5.index("void CCfgPageCustomHandlers::DeleteCurrent()", add_start)
    add_handler = dialogs5[add_start:add_end]
    add_command_start = dialogs5.index(
        "if (LOWORD(wParam) == IDB_CUSTOM_HANDLER_ADD_NEW && HIWORD(wParam) == BN_CLICKED)")
    add_command_end = dialogs5.index(
        "if (LOWORD(wParam) == IDB_CUSTOM_HANDLER_DELETE", add_command_start)
    add_command = dialogs5[add_command_start:add_command_end]
    require(add_handler.index("ListView_SetItemState") < add_handler.index("SelectedRow = -1;") <
            add_handler.index("AddingNew = TRUE;") and
            all(f'SetDlgItemText(HWindow, {control}, "");' in add_handler for control in (
                "IDE_CUSTOM_HANDLER_NAME", "IDE_COMMAND", "IDE_ARGUMENTS", "IDE_INITDIR")) and
            "SetFocus(GetDlgItem(HWindow, IDE_CUSTOM_HANDLER_NAME));" in add_handler and
            "BeginNew();" in add_command and "return TRUE;" in add_command and
            'IDS_CUSTOM_HANDLER_ADD_NEW, "&Add New"' in texts_resource and
            lang_resource.count("IDB_CUSTOM_HANDLER_ADD_NEW,6,188,80,14,WS_TABSTOP") == 2 and
            lang_resource.count("IDB_CUSTOM_HANDLER_DELETE,89,188,80,14,WS_TABSTOP") == 2 and
            lang_resource.count("IDB_CUSTOM_HANDLER_SAVE,216,188,64,14,WS_TABSTOP") == 2 and
            "HWND save = GetDlgItem(HWindow, IDB_CUSTOM_HANDLER_SAVE);" in dialogs5 and
            "const int rightMargin = WinLibDPIFromLogical(HWindow, 8);" in dialogs5 and
            "client.right - rightMargin - (saveRect.right - saveRect.left)" in dialogs5,
            "Add New and Delete must stay equal-width on the left while Save retains its original right alignment")
    archive_stage_start = runtime_adapter.index("bool StageArchiveAssociation(")
    archive_stage_end = runtime_adapter.index("bool BeginRuntimeProjection(", archive_stage_start)
    archive_stage = runtime_adapter[archive_stage_start:archive_stage_end]
    begin_runtime_start = runtime_adapter.index("bool BeginRuntimeProjection(")
    begin_runtime_end = runtime_adapter.index("bool ApplyRuntimeProjection(", begin_runtime_start)
    begin_runtime = runtime_adapter[begin_runtime_start:begin_runtime_end]
    commit_runtime_start = runtime_adapter.index("bool CommitRuntimeProjection(")
    commit_runtime_end = runtime_adapter.index("} // namespace", commit_runtime_start)
    commit_runtime = runtime_adapter[commit_runtime_start:commit_runtime_end]
    require("bool PackerLoaded;" in runtime_adapter and
            "bool PackerChanged;" in runtime_adapter and
            "if (!context->PackerLoaded)" in archive_stage and
            "context->StagedPacker.Load(PackerFormatConfig)" in archive_stage and
            "SetAssociationTarget(" in archive_stage and
            "context->StagedArchiveTargets.push_back(target);" in archive_stage and
            "context->PackerChanged = true;" in archive_stage and
            "StagedPacker.Load(PackerFormatConfig)" not in begin_runtime and
            "if (context->PackerChanged && !context->StagedPacker.BuildArray())" in commit_runtime and
            "if (context->PackerChanged)\n        PackerFormatConfig.Swap(context->StagedPacker);" in commit_runtime,
             "only Pack/Unpack edits may rebuild and replace the staged packer table")
    require("SetAssociationTarget" in pack_header and
            "SetAssociationTarget" in pack_implementation and
            "IsExtensionInList(data->Ext, extension, extensionLength)" in pack_implementation and
            "for (int i = Formats.Count - 1; i >= 0; --i)" in pack_implementation and
            "MarkFormatAsUserOverride(index)" in pack_implementation,
            "Pack/Unpack overrides must own one exact extension instead of colliding with grouped rows")
    require("struct StagedArchiveTarget" in runtime_adapter and
            "AssociationProvenance" in runtime_adapter and
            "StagedPacker.PackIsArchive(probeName.c_str()) - 1" in runtime_adapter and
            "probeExtension[p] == '#'" in runtime_adapter and
            "context->StagedPacker.GetUnpackerIndex(format) == target.ArchiveIndex" in runtime_adapter and
            "context->StagedPacker.GetPackerIndex(format) == target.ArchiveIndex" in runtime_adapter and
            "target.AssociationProvenance == Provenance::User" in runtime_adapter,
            "unrelated archive-table conflicts must not invalidate verified targets, digit-wildcard probes must expand before lookup, and only user-owned targets may reject the commit")
    require("StagedViewers" in runtime_adapter and
            "StagedAlternateViewers" in runtime_adapter and
            "StagedEditors" in runtime_adapter and
            "StagedPacker" in runtime_adapter and
            "BeginRuntimeProjection" in runtime_adapter and
            "ApplyRuntimeProjection" in runtime_adapter and
            "RollbackRuntimeProjection" in runtime_adapter and
            "CommitRuntimeProjection" in runtime_adapter and
            "context->PackerChanged && !context->StagedPacker.BuildArray()" in runtime_adapter and
            "ViewerMasks->Swap" in runtime_adapter and
            "AltViewerMasks->Swap" in runtime_adapter and
            "EditorMasks->Swap" in runtime_adapter and
            "PackerFormatConfig.Swap" in runtime_adapter,
            "runtime adapter must stage the legacy containers without coupling unchanged packer state")
    require("void Swap(TDirectArray<DATA_TYPE>& source)" in array and
            "void Swap(CArray& source)" in array and
            "CDeleteType deleteType = DeleteType" in array,
            "array ownership swaps must include allocation state and delete policy")
    require("void Swap(CPackerFormatConfig& source)" in pack_header and
            "Formats.Swap(source.Formats)" in pack_implementation and
            "Extensions[i].Swap(source.Extensions[i])" in pack_implementation,
            "packer configuration must swap owning and derived arrays safely")
    require("runtime association target or metadata could not be resolved" in projection,
            "runtime projection must report unresolved target metadata")
    require("RegisterCanonicalRuntimeProjection" in lifecycle_header and
            "ClearCanonicalRuntimeProjection" in lifecycle_header and
            "LoadCanonicalAssociationsForLifecycle" in lifecycle_header and
            "SaveCanonicalAssociationsForLifecycle" in lifecycle_header,
            "canonical lifecycle must expose explicit projection registration and hooks")
    require("CFileAssociationModel loaded" in lifecycle and
            "LoadFromConfigurationStorage" in lifecycle and
            "ProjectRuntimeAssociations" in lifecycle and
            "runtime association projection adapter is not registered" in lifecycle,
            "canonical lifecycle must load temporary state and guard unavailable projection")
    require("if (!state.Loaded || !state.Materialized)" in lifecycle and
            "return TRUE;" in lifecycle,
            "unmaterialized canonical state must not create or overwrite persisted state")
    require("ReplaceAssociations" in header and
            "replacement.reserve(associations.size())" in implementation and
            "Items.swap(candidate.Items)" in implementation,
            "the model must expose atomic replacement for the configuration editor")
    require("CopyCanonicalAssociationsForConfiguration" in lifecycle_header and
            "ReplaceCanonicalAssociationsForConfiguration" in lifecycle_header and
            "EnsureCanonicalAssociationsMaterializedForConfiguration" in lifecycle_header and
            "candidate.ReplaceAssociations(model.Associations(), error)" in lifecycle_implementation and
            "MaterializeLegacyDefaults" in lifecycle_implementation and
            "state.Model.SaveToConfigurationStorage(storage, CanonicalAssociationKey, error)" in lifecycle_implementation and
            "ProjectRuntimeAssociations(state.Model, RegisteredOperations()" in lifecycle_implementation and
            "return ProjectLoadedState(state, error);" in lifecycle_implementation,
            "lifecycle must validate and project UI edits before publishing them")
    require("ReprojectCanonicalAssociationsForLifecycle" in lifecycle_header and
            "ReprojectCanonicalAssociationsForLifecycle" in lifecycle_implementation and
            "!state.Loaded || !state.Materialized" in lifecycle_implementation,
            "lifecycle must expose a guarded reprojection for already materialized models")
    late_registration = salamdr1.index("Plugins.HandleLoadOnStartFlag(MainWindow->HWindow);")
    reproject_at = salamdr1.index(
        "ReprojectCanonicalAssociationsForLifecycle(NULL);", late_registration)
    require(late_registration < reproject_at <
            salamdr1.index("MainWindow->SaveConfig();", reproject_at) and
            '#include "fileassoclifecycle.h"' in salamdr1,
            "startup must reproject canonical associations after late plugin registration and before saving the rebuilt plugin list")
    require("class CCfgPageFileAssociations" in cfg_header and
            "std::vector<Salamander::FileAssociations::Association> Rows" in cfg_header and
            "CopyCanonicalAssociationsForConfiguration" in dialogs5 and
            "ReplaceCanonicalAssociationsForConfiguration" in dialogs5 and
            "BuildCandidate" in dialogs5 and
            "ProvenanceText" in dialogs5 and
            "Rows.push_back(item)" in dialogs5 and
            "IDL_FILEASSOCIATIONS" in dialogs5,
            "the canonical association editor must load, edit, and commit model rows")
    apply_start = dialogs5.index("case IDB_FILEASSOCIATION_APPLY:")
    apply_end = dialogs5.index("case IDB_FILEASSOCIATION_DELETE:", apply_start)
    apply_handler = dialogs5[apply_start:apply_end]
    require("item.Pattern = focusedPattern;" in apply_handler and
            apply_handler.index("item.Pattern = focusedPattern;") <
                apply_handler.index("ReadControls(item, &error, &focusedPattern, FALSE)"),
            "Apply must seed the association pattern before reading action controls")
    require("if (!readPatternControl)" in dialogs5 and
            "item.Pattern = *fallbackPattern;" in dialogs5 and
            "ReadControls(item, &error, &focusedPattern, FALSE)" in apply_handler,
            "Apply must not reread the pattern edit field after resolving the selected matrix key")
    read_controls = apply_handler.index("ReadControls(item, &error, &focusedPattern, FALSE)")
    reassert_pattern = apply_handler.index("item.Pattern = focusedPattern;", read_controls)
    normalize_pattern = apply_handler.index("NormalizePattern(\n                    item.Pattern.c_str()", read_controls)
    require(read_controls < reassert_pattern < normalize_pattern,
            "Apply must restore its resolved selected pattern after reading action controls")
    require("appendPattern(MatrixRows[selectedItem.lParam].Pattern)" in apply_handler and
            "ListView_GetNextItem(matrix, -1, LVNI_FOCUSED)" in apply_handler and
            "GetDlgItemText(HWindow, IDE_FILEASSOCIATION_PATTERN" in apply_handler,
            "Apply must recover its pattern key from selection, focus, or the Pattern field")
    require("Provenance::User" in apply_handler and
            "candidate.ReplaceAssociations(Rows, &error)" in apply_handler and
            "ReplaceCanonicalAssociationsForConfiguration" in apply_handler and
            "SaveCanonicalAssociationsForLifecycle" in apply_handler and
            "ConfigurationStorage.Flush(FALSE)" in apply_handler and
            "CopyCanonicalAssociationsForConfiguration" in apply_handler and
            "Rows = savedModel.Associations();" in apply_handler,
            "Apply must persist a user override and reload the table from canonical state")
    read_controls_start = dialogs5.index("BOOL CCfgPageFileAssociations::ReadControls(")
    read_controls_end = dialogs5.index("BOOL CCfgPageFileAssociations::BuildCandidate(", read_controls_start)
    read_controls = dialogs5[read_controls_start:read_controls_end]
    require("const Salamander::FileAssociations::Target originalTarget = item.AssociationTarget;" in read_controls and
            "const bool associationChanged =" in read_controls and
            "item.AssociationProvenance =" in read_controls and
            "item.AssociationTarget.Kind != Salamander::FileAssociations::TargetKind::Unassigned" in read_controls and
            "Salamander::FileAssociations::Provenance::User" in read_controls and
            "item.SourceProvenance = Salamander::FileAssociations::Provenance::User;" in read_controls,
            "validated edits saved with Configuration OK must become effective user overrides")
    apply_stages = (
        "candidate.ReplaceAssociations(Rows, &error)",
        "ReplaceCanonicalAssociationsForConfiguration(\n                    candidate",
        "SaveCanonicalAssociationsForLifecycle(\n                    ConfigurationStorage",
        "ConfigurationStorage.Flush(FALSE)",
        "CopyCanonicalAssociationsForConfiguration(\n                    &savedModel",
        "Rows = savedModel.Associations();",
    )
    apply_stage_positions = [apply_handler.index(stage) for stage in apply_stages]
    apply_stage_positions.append(apply_handler.index(
        "RefreshList();", apply_handler.index("Rows = savedModel.Associations();")))
    require(apply_stage_positions == sorted(apply_stage_positions),
            "Apply must validate, commit, persist, flush, reload, and refresh in order")
    delete_start = dialogs5.index("case IDB_FILEASSOCIATION_DELETE:")
    delete_end = dialogs5.index("case IDB_FILEASSOCIATION_RESET:", delete_start)
    delete_handler = dialogs5[delete_start:delete_end]
    unassigned_start = dialogs5.index("case IDB_FILEASSOCIATION_UNASSIGNED:", delete_end)
    unassigned_end = dialogs5.index("case IDC_FILEASSOCIATION_HELP:", unassigned_start)
    unassigned_handler = dialogs5[unassigned_start:unassigned_end]
    require("MatrixRows[selectedItem.lParam].Pattern" in delete_handler and
            "IDS_FILEASSOCIATION_DELETE_PATTERN_CONFIRM" in delete_handler and
            "MB_YESNO" in delete_handler and "MB_DEFBUTTON2" in delete_handler and
            "Rows[i - 1].Pattern" in delete_handler and
            "Rows.erase(Rows.begin() + i - 1);" in delete_handler and
            "Selected = -1;" in delete_handler and "SelectedMatrixRow = -1;" in delete_handler and
            "TargetKind::Unassigned" in unassigned_handler and
            "Provenance::Disabled" in unassigned_handler,
            "Delete must confirm and remove every action for a selected pattern while Set Unassigned remains separate")
    require("EnsureCanonicalAssociationsMaterializedForConfiguration(&error)" in dialogs5 and
            dialogs5.index("EnsureCanonicalAssociationsMaterializedForConfiguration(&error)") <
                dialogs5.index("CopyCanonicalAssociationsForConfiguration(&model, &error)"),
            "the association page must materialize clean/default rows before reading lifecycle state")
    require("LegacyRuntimeTarget(item->ViewerType, false," in migration and
            "item->ViewerLabel" in migration and
            "SetViewerLabel(association.AssociationTarget.DisplayLabel.c_str())" in runtime_adapter,
            "viewer labels must survive migration and runtime projection")
    require("RegisteredDuringStartup" in cfg_header and
            "RegisteredDuringStartup = FALSE" in (ROOT / "src" / "dialogs2.cpp").read_text(encoding="utf-8") and
            "RegisteredDuringStartup = item.RegisteredDuringStartup" in (ROOT / "src" / "dialogs2.cpp").read_text(encoding="utf-8") and
            "if (force)\n                    item->RegisteredDuringStartup = TRUE;" in (ROOT / "src" / "plugins1.cpp").read_text(encoding="utf-8") and
            "!preloaded->RegisteredDuringStartup" in salamdr2,
            "viewer startup merging must preserve only first-registration rows")
    require("FindViewerMask" in salamdr2 and
            "MergePreloadedPluginViewerRows" in salamdr2 and
            "preloadedViewers.Load(*viewerMasks)" in salamdr2 and
            "viewerMasks->DestroyMembers()" in salamdr2 and
            "MergePreloadedPluginViewerRows(viewerMasks, &preloadedViewers)" in salamdr2,
            "persisted viewer loading must preserve plugin rows registered before configuration load")
    require("SalamatrixPackages->SetRefreshDeferred(FALSE);" in salamatrix and
            salamatrix.index("SalamatrixPackages->Refresh();") <
                salamatrix.index("SalamatrixPackages->RegisterViewerMasks(salamander);"),
            "Salamatrix package discovery must complete before viewer-mask registration")
    require("BuildLegacyAssociationDefaults" in migration_header and
             "viewerTables[2]" in migration and
             "PackerFormatConfig.GetFormatsCount" in migration and
             "one.find('|')" in migration and
             "report->BlockedCount" in migration,
             "the canonical editor must collect existing viewer, editor, and archive defaults")
    require("MatrixRow" in cfg_header and
            "FilterCategory" in cfg_header and
            "FilterProvenance" in cfg_header and
            "ConflictsOnly" in cfg_header and
            "IDC_FILEASSOCIATION_TARGETCATALOG" in dialogs5 and
            "void CCfgPageFileAssociations::PaintMatrix(HDC hdc)" in dialogs5 and
            "RoundRect(buffer, pill.left" in dialogs5 and
            "SupportPanelView" in dialogs5 and
            "SupportPanelEdit" in dialogs5,
            "the redesigned editor must expose matrix filtering, badges, and compatible target selection")
    require('"SysListView32"' in lang_resource and
            "LVS_REPORT" in lang_resource and
            "WS_HSCROLL" in lang_resource and
            "LVS_OWNERDRAWFIXED" not in lang_resource[lang_resource.index("IDD_CFGPAGE_FILEASSOCIATIONS"):lang_resource.index("IDD_CFGPAGE_VIEWERS")],
            "the association matrix must use a report list view with headers and scrolling")
    require("ListView_InsertColumn" in dialogs5 and
            "ListView_SetItemText" in dialogs5 and
            "LVN_ITEMCHANGED" in dialogs5 and
            "PaintMatrix(hdc)" in dialogs5 and
            "WinLibDPIToLogical(HWindow" in dialogs5 and
             "WinLibDPIFromLogical(HWindow" in dialogs5,
             "the association matrix must support selectable rows, colored cells, and DPI-aware layout")
    require("SetDlgItemText(HWindow, IDC_FILEASSOCIATION_HELP, LoadStr(IDS_BUTTON_HELP))" in dialogs5 and
            "std::string MatrixCellText" in cfg_header and
            "const int buttonIds[4]" in dialogs5 and
            "const ControlLayout controls[]" in dialogs5 and
            "GetClientRect(HWindow" in dialogs5 and
            "RoundRect(buffer, pill.left" in dialogs5 and
            "const COLORREF rowColor = selected" in dialogs5 and
            "SetTextColor(buffer, selected ? GetSysColor(COLOR_HIGHLIGHTTEXT)" in dialogs5,
            "the association page must keep compact help, complete display strings, and every action row inside the client area")
    require("#define _TPD_MIN_PAGE_H 300" in sheets and
            "Reserve the full canonical association page height" in sheets,
            "the property holder must keep the canonical page above its parent action buttons")
    association_validate = dialogs5[dialogs5.index("void CCfgPageFileAssociations::Validate"):dialogs5.index("INT_PTR CCfgPageFileAssociations::DialogProc")]
    require("BuildCandidate" not in association_validate and
            "NormalizePattern" in association_validate and
            "ReadControls" in association_validate,
            "page navigation validation must not reject unrelated whole-model conflicts")
    require("previousStableId" in dialogs5 and
            "previousTargetKind" in dialogs5,
            "unavailable plugin targets must not make page navigation impossible")
    require("DisplayLabel" in dialogs5 and
            "IsExtensionViewerLabel(item.AssociationTarget.DisplayLabel)" in dialogs5 and
            "LoadStr(IDS_FILEASSOCIATION_EXTENSION)" in dialogs5 and
            "IDS_FILEASSOCIATION_EXTENSION" in dialogs5 and
            "item.AssociationTarget.DisplayLabel.clear()" in dialogs5,
            "extension owner labels must be localized and cleared when the target changes")
    require("IDD_CFGPAGE_FILEASSOCIATIONS" in lang_header and
            "IDL_FILEASSOCIATIONS" in lang_resource and
            "IDE_FILEASSOCIATION_PATTERN" in lang_resource and
            "IDC_FILEASSOCIATION_TARGETCATALOG" in lang_resource and
            "IDS_FILEASSOCIATIONS" in texts_header and
            "IDS_FILEASSOCIATION_STATUS_CONFLICT" in texts_resource,
            "the canonical association editor must have resource-backed controls and text")
    require("IDS_FILEASSOCIATION_INTERNAL_VIEWER" in texts_header and
            "IDS_FILEASSOCIATION_LEGACY_RUNTIME" in texts_header and
            "IDS_FILEASSOCIATION_EXTENSION" in texts_header and
            'IDS_FILEASSOCIATION_EXTENSION, "Extension"' in texts_resource and
            "IDS_FILEASSOCIATION_NO_TARGETS" in texts_resource and
            "IDS_FILEASSOCIATION_PATTERN_EMPTY" in texts_resource,
            "new association UI states must use localized resource strings")
    require("IDD_CFGPAGE_FILEASSOCIATIONS DIALOGEX 50, 10, 420, 300" in lang_resource and
            "IDC_FILEASSOCIATION_TARGETCATALOG" in lang_resource and
            "IDC_FILEASSOCIATION_FILTER_PROVENANCE" in lang_resource,
            "the association page resource must contain the redesigned matrix controls")
    association_string_lines = [
        line.strip()
        for line in texts_resource.splitlines()
        if "IDS_FILEASSOCIATION" in line or "IDS_FILELAUNCH_LONGPATH_CAVEAT" in line
    ]
    require(all(not line.endswith('",') for line in association_string_lines),
            "association STRINGTABLE entries must not have trailing commas")
    page_tree = dialogs4[dialogs4.index("Add(&PageAppear"):dialogs4.index("void CConfigurationDlg::EnsureTabsPageVisibility")]
    require("Add(&PageFileAssociations" in page_tree and
            "Add(&PageViewer" in page_tree and
            "Add(&PagePP" in page_tree and
            "Add(&Page13" not in page_tree and
            "Add(&Page14" not in page_tree and
            "Add(&Page15" not in page_tree and
            "Add(&PageP4" not in page_tree,
            "the legacy association pages must not remain in the normal configuration tree")
    require("Salamander::FileAssociations::SaveCanonicalAssociationsForLifecycle" in mainwnd and
            "Salamander::FileAssociations::LoadCanonicalAssociationsForLifecycle" in mainwnd,
            "main lifecycle must invoke guarded canonical load and save hooks")
    require("Salamander::FileAssociations::AttachPluginRuntimeAdapter(&runtimeProjection, this, &Plugins)" in mainwnd and
            "Salamander::FileAssociations::RegisterCanonicalRuntimeProjection(runtimeProjection)" in mainwnd and
            mainwnd.index("Plugins.CheckData();") <
                mainwnd.index("Salamander::FileAssociations::AttachPluginRuntimeAdapter(&runtimeProjection, this, &Plugins)") <
                mainwnd.index("Salamander::FileAssociations::LoadCanonicalAssociationsForLifecycle"),
            "canonical projection must be registered after archive setup and before loading")
    require('Include="..\\fileassocmigration.cpp"' in project and
            'Include="..\\fileassocmigration.h"' in project and
            'Include="..\\fileassocmigration.cpp"' in filters and
            'Include="..\\fileassocmigration.h"' in filters,
            "legacy migration files must be compiled and visible in the project")
    require('Include="..\\fileassocprojection.cpp"' in project and
            'Include="..\\fileassocprojection.h"' in project and
            'Include="..\\fileassocprojection.cpp"' in filters and
            'Include="..\\fileassocprojection.h"' in filters,
            "runtime projection files must be compiled and visible in the project")
    require('Include="..\\fileassocruntimeadapter.cpp"' in project and
            'Include="..\\fileassocruntimeadapter.h"' in project and
            'Include="..\\fileassocruntimeadapter.cpp"' in filters and
            'Include="..\\fileassocruntimeadapter.h"' in filters,
            "plugin runtime adapter files must be compiled and visible in the project")
    require('Include="..\\fileassoclifecycle.cpp"' in project and
            'Include="..\\fileassoclifecycle.h"' in project and
            'Include="..\\fileassoclifecycle.cpp"' in filters and
            'Include="..\\fileassoclifecycle.h"' in filters,
            "canonical lifecycle files must be compiled and visible in the project")
    require("overlapping patterns in one association category are not allowed" in implementation,
            "overlapping patterns must be blocking conflicts")
    require("Provenance::Disabled" in implementation, "explicit Unassigned state is missing")
    require("TargetKind::Unassigned" in implementation, "typed unassigned target is missing")
    require('..\\fileassoc.cpp' in project, "canonical model must be compiled by salamand.vcxproj")
    require('..\\fileassoc.h' in project, "canonical model header must be in salamand.vcxproj")
    require('..\\fileassoc.cpp' in filters and '..\\fileassoc.h' in filters,
            "canonical model files must be visible in the Visual Studio filters")


if __name__ == "__main__":
    main()
