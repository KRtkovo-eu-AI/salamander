// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-12 | Re-resolve legacy archive targets by stable plugin identity. | Keep panel archive dispatch aligned with File Associations when stored runtime plugin indexes are stale. | https://github.com/KRtkovo-eu-AI/salamander/issues/987 | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-14 | Mark and isolate user-selected runtime association targets. | Make Viewer, Alternate View, Editor, Pack, and Unpack honor explicit matrix rows across overlapping and grouped masks. |  | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-14 | Commit only the runtime-association domains changed by the projection. | An unrelated archive-index conflict must not roll back a Viewer, Alternate View, or Editor override. |  | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-13 | Keep diagnostic conflict candidates out of runtime projection. | An unavailable unselected default must not roll back unrelated user-selected handlers. |  | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-09 | Put user association targets ahead of copied runtime defaults. | Make first-match viewer/editor lookup honor explicit overrides instead of stale plugin rows. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
// | 2026-11-09 | Resolve Built-in legacy editor associations. | Preserve the configured editor command when an association selects legacy-editor. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Project saved custom viewers and editors into legacy runtime tables. | Make custom targets selected in the association matrix executable. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Restore migrated viewer owner labels during projection. | Keep extension ownership visible in the legacy viewer table and on subsequent saves. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Preserve imported legacy rows during projection. | Existing runtime rows already contain command metadata unavailable in the canonical record, so unchanged legacy rows must remain active while user edits are resolved. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-08 | Add the stable plugin runtime resolver. | Map canonical plugin targets to current runtime indexes only when plugin capabilities support the requested association. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |

#include "precomp.h"
#include "fileassocruntimeadapter.h"
#include "cfgdlg.h"
#include "mainwnd.h"
#include "pack.h"
#include "plugins.h"

namespace Salamander
{
namespace FileAssociations
{

namespace
{

bool IsLegacyPanelArchivePlugin(const Association& association)
{
    return association.AssociationProvenance == Provenance::Legacy &&
           association.AssociationCategory == Category::PanelArchive &&
           association.AssociationTarget.Kind == TargetKind::Plugin;
}

struct StagedArchiveTarget
{
    std::string Extension;
    PanelOperation Operation;
    int ArchiveIndex;
};

struct RuntimeAdapterContext
{
    CMainWindow* MainWindow;
    PluginRuntimeResolverContext Resolver;
    CViewerMasks StagedViewers;
    CViewerMasks StagedAlternateViewers;
    CEditorMasks StagedEditors;
    CPackerFormatConfig StagedPacker;
    std::vector<StagedArchiveTarget> StagedArchiveTargets;
    bool PackerLoaded;
    bool PackerChanged;

    RuntimeAdapterContext()
        : MainWindow(NULL), Resolver(NULL), StagedViewers(10, 5),
          StagedAlternateViewers(10, 5), StagedEditors(10, 5),
          PackerLoaded(false), PackerChanged(false)
    {
    }
};

RuntimeAdapterContext& AdapterContext()
{
    static RuntimeAdapterContext context;
    return context;
}

void RemoveExactViewerRows(CViewerMasks* destination, const std::string& pattern)
{
    if (destination == NULL)
        return;
    for (int i = destination->Count - 1; i >= 0; --i)
    {
        CViewerMasksItem* existing = destination->At(i);
        if (existing != NULL && existing->Masks != NULL &&
            _stricmp(existing->Masks->GetMasksString(), pattern.c_str()) == 0)
            destination->Delete(i);
    }
}

bool AddViewerRow(const Association& association, CViewerMasks* destination,
                  CViewerMasksItem* item)
{
    if (destination == NULL || item == NULL)
        return false;
    item->UserAssociationOverride =
        association.AssociationProvenance == Provenance::User ? TRUE : FALSE;
    if (association.AssociationProvenance == Provenance::User)
    {
        // Existing runtime rows are copied to retain their launch metadata.
        // Remove exact matches and put the user row first so first-match
        // viewer lookup also beats broader plugin fallback masks.
        RemoveExactViewerRows(destination, association.Pattern);
        destination->Insert(0, item);
    }
    else
        destination->Add(item);
    if (!destination->IsGood())
    {
        delete item;
        return false;
    }
    return true;
}

void RemoveExactEditorRows(CEditorMasks* destination, const std::string& pattern)
{
    if (destination == NULL)
        return;
    for (int i = destination->Count - 1; i >= 0; --i)
    {
        CEditorMasksItem* existing = destination->At(i);
        if (existing != NULL && existing->Masks != NULL &&
            _stricmp(existing->Masks->GetMasksString(), pattern.c_str()) == 0)
            destination->Delete(i);
    }
}

bool AddEditorRow(const Association& association, CEditorMasks* destination,
                  CEditorMasksItem* item)
{
    if (destination == NULL || item == NULL)
        return false;
    item->UserAssociationOverride =
        association.AssociationProvenance == Provenance::User ? TRUE : FALSE;
    if (association.AssociationProvenance == Provenance::User)
    {
        RemoveExactEditorRows(destination, association.Pattern);
        destination->Insert(0, item);
    }
    else
        destination->Add(item);
    if (!destination->IsGood())
    {
        delete item;
        return false;
    }
    return true;
}

bool StageViewerAssociation(const Association& association, CViewerMasks* destination,
                            int viewerType)
{
    if (destination == NULL)
        return false;

    CViewerMasksItem* item = new CViewerMasksItem(association.Pattern.c_str(), "", "", "",
                                                   viewerType, FALSE);
    if (!item->IsGood())
    {
        delete item;
        return false;
    }
    if (!association.AssociationTarget.DisplayLabel.empty() &&
        !item->SetViewerLabel(association.AssociationTarget.DisplayLabel.c_str()))
    {
        delete item;
        return false;
    }

    return AddViewerRow(association, destination, item);
}

bool StageCustomViewerAssociation(const Association& association,
                                  CViewerMasks* destination)
{
    const CustomHandler* handler = FindCustomHandler(
        CustomHandlerKind::Viewer, association.AssociationTarget.StableId.c_str());
    if (handler == NULL || destination == NULL)
        return false;
#ifdef new
#undef new
#define RESTORE_CUSTOM_VIEWER_MASK_DEBUG_NEW_MACRO
#endif
    CViewerMasksItem* item = new (std::nothrow) CViewerMasksItem(
        association.Pattern.c_str(), handler->Command.c_str(),
        handler->Arguments.c_str(), handler->InitDir.c_str(), VIEWER_EXTERNAL, FALSE);
#ifdef RESTORE_CUSTOM_VIEWER_MASK_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_CUSTOM_VIEWER_MASK_DEBUG_NEW_MACRO
#endif
    if (item == NULL || !item->IsGood() ||
        !item->SetViewerLabel(handler->Name.c_str()))
    {
        delete item;
        return false;
    }
    return AddViewerRow(association, destination, item);
}

bool StageCustomEditorAssociation(const Association& association,
                                 CEditorMasks* destination)
{
    const CustomHandler* handler = FindCustomHandler(
        CustomHandlerKind::Editor, association.AssociationTarget.StableId.c_str());
    if (handler == NULL || destination == NULL)
        return false;
    std::vector<char> pattern(association.Pattern.begin(), association.Pattern.end());
    std::vector<char> command(handler->Command.begin(), handler->Command.end());
    std::vector<char> arguments(handler->Arguments.begin(), handler->Arguments.end());
    std::vector<char> initDir(handler->InitDir.begin(), handler->InitDir.end());
    pattern.push_back(0);
    command.push_back(0);
    arguments.push_back(0);
    initDir.push_back(0);
#ifdef new
#undef new
#define RESTORE_CUSTOM_EDITOR_MASK_DEBUG_NEW_MACRO
#endif
    CEditorMasksItem* item = new (std::nothrow) CEditorMasksItem(
        &pattern[0], &command[0], &arguments[0], &initDir[0]);
#ifdef RESTORE_CUSTOM_EDITOR_MASK_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_CUSTOM_EDITOR_MASK_DEBUG_NEW_MACRO
#endif
    if (item == NULL || !item->IsGood())
    {
        delete item;
        return false;
    }
    return AddEditorRow(association, destination, item);
}

CEditorMasksItem* FindLegacyEditorForPattern(CEditorMasks* editors,
                                             const std::string& pattern)
{
    if (editors == NULL)
        return NULL;
    CEditorMasksItem* first = NULL;
    for (int i = 0; i < editors->Count; ++i)
    {
        CEditorMasksItem* item = editors->At(i);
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
                return item;
            if (*current == 0)
                break;
            begin = current + 1;
        }
    }
    return first;
}

bool StageLegacyEditorAssociation(const Association& association,
                                  CEditorMasks* source, CEditorMasks* destination)
{
    CEditorMasksItem* handler = FindLegacyEditorForPattern(source, association.Pattern);
    if (handler == NULL || destination == NULL)
        return false;
    std::vector<char> pattern(association.Pattern.begin(), association.Pattern.end());
    pattern.push_back(0);
#ifdef new
#undef new
#define RESTORE_LEGACY_EDITOR_MASK_DEBUG_NEW_MACRO
#endif
    CEditorMasksItem* item = new (std::nothrow) CEditorMasksItem(
        pattern.data(), handler->Command, handler->Arguments, handler->InitDir);
#ifdef RESTORE_LEGACY_EDITOR_MASK_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_LEGACY_EDITOR_MASK_DEBUG_NEW_MACRO
#endif
    if (item == NULL || !item->IsGood())
    {
        delete item;
        return false;
    }
    return AddEditorRow(association, destination, item);
}

bool GetArchiveExtension(const std::string& pattern, std::string* extension)
{
    if (extension == NULL || pattern.size() <= 2 || pattern.compare(0, 2, "*.") != 0)
        return false;

    const std::string value = pattern.substr(2);
    if (value.empty() || value.find_first_of("*?;|/") != std::string::npos)
        return false;

    *extension = value;
    return true;
}

bool StageArchiveAssociation(const Association& association, RuntimeAdapterContext* context)
{
    std::string extension;
    if (context == NULL || !GetArchiveExtension(association.Pattern, &extension))
        return false;

    if (!context->PackerLoaded)
    {
        if (!context->StagedPacker.Load(PackerFormatConfig))
            return false;
        context->PackerLoaded = true;
    }

    const int archiveIndex = context->Resolver.LastResolution.RuntimeArchiveIndex;
    bool staged = false;
    if (association.Operation == PanelOperation::ListUnpack)
        staged = context->StagedPacker.SetAssociationTarget(
            extension.c_str(), FALSE, archiveIndex,
            association.AssociationProvenance == Provenance::User ? TRUE : FALSE) != FALSE;
    else if (association.Operation == PanelOperation::DeletePack)
        staged = context->StagedPacker.SetAssociationTarget(
            extension.c_str(), TRUE, archiveIndex,
            association.AssociationProvenance == Provenance::User ? TRUE : FALSE) != FALSE;
    if (staged)
    {
        context->PackerChanged = true;
        StagedArchiveTarget target;
        target.Extension = extension;
        target.Operation = association.Operation;
        target.ArchiveIndex = archiveIndex;
        context->StagedArchiveTargets.push_back(target);
    }
    return staged;
}

bool BeginRuntimeProjection(void* opaque)
{
    RuntimeAdapterContext* context = static_cast<RuntimeAdapterContext*>(opaque);
    if (context != NULL)
    {
        context->PackerLoaded = false;
        context->PackerChanged = false;
    }
    if (context == NULL || context->MainWindow == NULL || context->MainWindow->ViewerMasks == NULL ||
        context->MainWindow->AltViewerMasks == NULL || context->MainWindow->EditorMasks == NULL)
        return false;

    context->StagedViewers.DestroyMembers();
    context->StagedAlternateViewers.DestroyMembers();
    context->StagedEditors.DestroyMembers();
    context->StagedPacker.DeleteAllFormats();
    context->PackerLoaded = false;
    context->PackerChanged = false;
    context->StagedArchiveTargets.clear();

    // Preserve complete legacy rows while the canonical record only carries
    // the target identity. User rows are layered onto these staged defaults.
    if (!context->StagedViewers.Load(*context->MainWindow->ViewerMasks) ||
        !context->StagedAlternateViewers.Load(*context->MainWindow->AltViewerMasks))
        return false;
    if (!context->StagedEditors.Load(*context->MainWindow->EditorMasks))
        return false;
    return true;
}

bool ApplyRuntimeProjection(const Association& association, void* opaque)
{
    RuntimeAdapterContext* context = static_cast<RuntimeAdapterContext*>(opaque);
    if (context == NULL)
        return false;

    // Legacy viewers/editors and built-in archive rows are copied to retain
    // their runtime metadata. Plugin archive rows carry stable IDs, so rebuild
    // those mappings instead of trusting serialized plugin indexes.
    if (association.AssociationProvenance == Provenance::Conflict ||
        (association.AssociationProvenance == Provenance::Legacy &&
         !IsLegacyPanelArchivePlugin(association)))
        return true;
    if (IsLegacyPanelArchivePlugin(association) &&
        context->Resolver.LastResolution.PluginIndex < 0)
        return true;

    switch (association.AssociationCategory)
    {
    case Category::View:
        if (association.AssociationTarget.Kind == TargetKind::CustomViewer)
            return StageCustomViewerAssociation(association, &context->StagedViewers);
        return StageViewerAssociation(association, &context->StagedViewers,
                                       context->Resolver.LastResolution.RuntimeViewerType);
    case Category::AlternateView:
        if (association.AssociationTarget.Kind == TargetKind::CustomViewer)
            return StageCustomViewerAssociation(association, &context->StagedAlternateViewers);
        return StageViewerAssociation(association, &context->StagedAlternateViewers,
                                       context->Resolver.LastResolution.RuntimeViewerType);
    case Category::PanelArchive:
        return StageArchiveAssociation(association, context);
    case Category::Edit:
        if (association.AssociationTarget.Kind == TargetKind::CustomEditor)
            return StageCustomEditorAssociation(association, &context->StagedEditors);
        if (association.AssociationTarget.Kind == TargetKind::BuiltIn &&
            association.AssociationTarget.StableId == "legacy-editor")
            return StageLegacyEditorAssociation(association, context->MainWindow->EditorMasks,
                                                &context->StagedEditors);
        return false;
    default: return false;
    }
}

void RollbackRuntimeProjection(void* opaque)
{
    RuntimeAdapterContext* context = static_cast<RuntimeAdapterContext*>(opaque);
    if (context == NULL)
        return;
    context->StagedViewers.DestroyMembers();
    context->StagedAlternateViewers.DestroyMembers();
    context->StagedEditors.DestroyMembers();
    context->StagedPacker.DeleteAllFormats();
    context->PackerLoaded = false;
    context->PackerChanged = false;
    context->StagedArchiveTargets.clear();
}

bool CommitRuntimeProjection(void* opaque)
{
    RuntimeAdapterContext* context = static_cast<RuntimeAdapterContext*>(opaque);
    if (context == NULL || context->MainWindow == NULL || context->MainWindow->ViewerMasks == NULL ||
        context->MainWindow->AltViewerMasks == NULL || context->MainWindow->EditorMasks == NULL)
        return false;

    // Viewer/editor-only edits must not be rejected by unrelated archive
    // extension collisions in the already-active packer configuration.
    if (context->PackerChanged && !context->StagedPacker.BuildArray())
    {
        // BuildArray also reports pre-existing collisions in unrelated legacy
        // extensions. Accept its usable partial index only when every changed
        // association resolves to the exact requested packer/unpacker target.
        for (size_t i = 0; i < context->StagedArchiveTargets.size(); ++i)
        {
            const StagedArchiveTarget& target = context->StagedArchiveTargets[i];
            const std::string probeName = "association-override." + target.Extension;
            const int format = context->StagedPacker.PackIsArchive(probeName.c_str()) - 1;
            if (format < 0)
                return false;
            if (target.Operation == PanelOperation::ListUnpack)
            {
                if (context->StagedPacker.GetUnpackerIndex(format) != target.ArchiveIndex)
                    return false;
            }
            else if (target.Operation == PanelOperation::DeletePack)
            {
                if (!context->StagedPacker.GetUsePacker(format) ||
                    context->StagedPacker.GetPackerIndex(format) != target.ArchiveIndex)
                    return false;
            }
            else
                return false;
        }
    }

    context->MainWindow->ViewerMasks->Swap(context->StagedViewers);
    context->MainWindow->AltViewerMasks->Swap(context->StagedAlternateViewers);
    context->MainWindow->EditorMasks->Swap(context->StagedEditors);
    if (context->PackerChanged)
        PackerFormatConfig.Swap(context->StagedPacker);
    return true;
}

} // namespace

bool ResolvePluginRuntimeAssociation(const Association& association, void* context)
{
    const bool legacyPanelArchivePlugin = IsLegacyPanelArchivePlugin(association);
    if (association.AssociationProvenance == Provenance::Conflict ||
        (association.AssociationProvenance == Provenance::Legacy &&
         !legacyPanelArchivePlugin))
        return true;

    PluginRuntimeResolverContext* resolver =
        static_cast<PluginRuntimeResolverContext*>(context);
    if (resolver == NULL)
        return false;
    resolver->LastResolution = PluginRuntimeResolution();

    if (association.AssociationTarget.Kind == TargetKind::CustomViewer)
    {
        resolver->LastResolution = PluginRuntimeResolution();
        return (association.AssociationCategory == Category::View ||
                association.AssociationCategory == Category::AlternateView) &&
               FindCustomHandler(CustomHandlerKind::Viewer,
                                 association.AssociationTarget.StableId.c_str()) != NULL;
    }
    if (association.AssociationTarget.Kind == TargetKind::CustomEditor)
    {
        resolver->LastResolution = PluginRuntimeResolution();
        return association.AssociationCategory == Category::Edit &&
               FindCustomHandler(CustomHandlerKind::Editor,
                                 association.AssociationTarget.StableId.c_str()) != NULL;
    }

    if (association.AssociationTarget.Kind == TargetKind::BuiltIn &&
        (association.AssociationCategory == Category::View ||
         association.AssociationCategory == Category::AlternateView) &&
        association.AssociationTarget.StableId == "internal")
    {
        resolver->LastResolution = PluginRuntimeResolution();
        resolver->LastResolution.RuntimeViewerType = VIEWER_INTERNAL;
        return true;
    }

    if (association.AssociationTarget.Kind == TargetKind::BuiltIn &&
        association.AssociationCategory == Category::Edit &&
        association.AssociationTarget.StableId == "legacy-editor")
    {
        resolver->LastResolution = PluginRuntimeResolution();
        return FindLegacyEditorForPattern(
                   resolver->MainWindow != NULL ? resolver->MainWindow->EditorMasks : NULL,
                   association.Pattern) != NULL;
    }

    if (resolver->Plugins == NULL || association.AssociationTarget.Kind != TargetKind::Plugin ||
        association.AssociationTarget.StableId.empty())
        return legacyPanelArchivePlugin;

    const int pluginIndex = resolver->Plugins->FindByStableId(
        association.AssociationTarget.StableId.c_str());
    if (pluginIndex < 0)
        return legacyPanelArchivePlugin;

    CPluginData* plugin = resolver->Plugins->Get(pluginIndex);
    if (plugin == NULL)
        return legacyPanelArchivePlugin;

    resolver->LastResolution.PluginIndex = pluginIndex;

    switch (association.AssociationCategory)
    {
    case Category::View:
    case Category::AlternateView:
        if (!plugin->SupportViewer)
            return false;
        resolver->LastResolution.RuntimeViewerType = -pluginIndex - 1;
        return true;

    case Category::PanelArchive:
        if (association.Operation == PanelOperation::ListUnpack)
        {
            if (!plugin->SupportPanelView)
            {
                resolver->LastResolution = PluginRuntimeResolution();
                return legacyPanelArchivePlugin;
            }
        }
        else if (association.Operation == PanelOperation::DeletePack)
        {
            if (!plugin->SupportPanelEdit)
            {
                resolver->LastResolution = PluginRuntimeResolution();
                return legacyPanelArchivePlugin;
            }
        }
        else
        {
            resolver->LastResolution = PluginRuntimeResolution();
            return legacyPanelArchivePlugin;
        }

        resolver->LastResolution.RuntimeArchiveIndex = -pluginIndex - 1;
        return true;

    case Category::Edit:
    default:
        return false;
    }
}

void AttachPluginRuntimeResolver(RuntimeProjectionOperations* operations,
                                 PluginRuntimeResolverContext* context)
{
    if (operations == NULL)
        return;
    operations->Resolve = ResolvePluginRuntimeAssociation;
    operations->ResolveContext = context;
}

void AttachPluginRuntimeAdapter(RuntimeProjectionOperations* operations,
                                CMainWindow* mainWindow, CPlugins* plugins)
{
    if (operations == NULL)
        return;

    RuntimeAdapterContext& context = AdapterContext();
    context.MainWindow = mainWindow;
    context.Resolver.Plugins = plugins;
    context.Resolver.MainWindow = mainWindow;
    context.Resolver.LastResolution = PluginRuntimeResolution();
    operations->Begin = BeginRuntimeProjection;
    operations->Resolve = ResolvePluginRuntimeAssociation;
    operations->Apply = ApplyRuntimeProjection;
    operations->Rollback = RollbackRuntimeProjection;
    operations->Commit = CommitRuntimeProjection;
    operations->Context = &context;
    operations->ResolveContext = &context.Resolver;
}

} // namespace FileAssociations
} // namespace Salamander
