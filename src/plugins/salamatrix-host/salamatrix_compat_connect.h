// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated declaration for CSalamatrixCompatConnect. Do not edit by hand.
#pragma once

class CSalamatrixCompatConnect : public CSalamanderConnectAbstract
{
public:
    virtual void WINAPI AddCustomPacker(const char* title, const char* defaultExtension, BOOL update);
    virtual void WINAPI AddCustomUnpacker(const char* title, const char* masks, BOOL update);
    virtual void WINAPI AddPanelArchiver(const char* extensions, BOOL edit, BOOL updateExts);
    virtual void WINAPI ForceRemovePanelArchiver(const char* extension);
    virtual void WINAPI AddViewer(const char* masks, BOOL force);
    virtual void WINAPI ForceRemoveViewer(const char* mask);
    virtual void WINAPI AddMenuItem(int iconIndex, const char* name, DWORD hotKey, int id, BOOL callGetState, DWORD state_or, DWORD state_and, DWORD skillLevel);
    virtual void WINAPI AddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState, DWORD state_or, DWORD state_and, DWORD skillLevel);
    virtual void WINAPI AddSubmenuEnd();
    virtual void WINAPI SetChangeDriveMenuItem(const char* title, int iconIndex);
    virtual void WINAPI SetThumbnailLoader(const char* masks);
    virtual void WINAPI SetBitmapWithIcons(HBITMAP bitmap);
    virtual void WINAPI SetPluginIcon(int iconIndex);
    virtual void WINAPI SetPluginMenuAndToolbarIcon(int iconIndex);
    virtual void WINAPI SetIconListForGUI(CGUIIconListAbstract* iconList);
    virtual void WINAPI AddViewerWithLabel(const char* masks, BOOL force, const char* viewerLabel);
};
