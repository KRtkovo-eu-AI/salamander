// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated stubs for CSalamatrixCompatConnect. Do not edit by hand.
#include "salamatrix_compat_precomp.h"

void WINAPI CSalamatrixCompatConnect::AddCustomPacker(const char* title, const char* defaultExtension, BOOL update)
{
    UNREFERENCED_PARAMETER(title); UNREFERENCED_PARAMETER(defaultExtension); UNREFERENCED_PARAMETER(update);
}

void WINAPI CSalamatrixCompatConnect::AddCustomUnpacker(const char* title, const char* masks, BOOL update)
{
    UNREFERENCED_PARAMETER(title); UNREFERENCED_PARAMETER(masks); UNREFERENCED_PARAMETER(update);
}

void WINAPI CSalamatrixCompatConnect::AddPanelArchiver(const char* extensions, BOOL edit, BOOL updateExts)
{
    UNREFERENCED_PARAMETER(extensions); UNREFERENCED_PARAMETER(edit); UNREFERENCED_PARAMETER(updateExts);
}

void WINAPI CSalamatrixCompatConnect::ForceRemovePanelArchiver(const char* extension)
{
    UNREFERENCED_PARAMETER(extension);
}

void WINAPI CSalamatrixCompatConnect::ForceRemoveViewer(const char* mask)
{
    UNREFERENCED_PARAMETER(mask);
}

void WINAPI CSalamatrixCompatConnect::SetThumbnailLoader(const char* masks)
{
    UNREFERENCED_PARAMETER(masks);
}

void WINAPI CSalamatrixCompatConnect::SetBitmapWithIcons(HBITMAP bitmap)
{
    UNREFERENCED_PARAMETER(bitmap);
}

