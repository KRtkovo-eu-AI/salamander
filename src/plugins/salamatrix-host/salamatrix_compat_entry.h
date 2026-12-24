// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated declaration for CSalamatrixCompatEntry. Do not edit by hand.
#pragma once

class CSalamatrixCompatEntry : public CSalamanderPluginEntryAbstract
{
public:
    virtual int WINAPI GetVersion();
    virtual HWND WINAPI GetParentWindow();
    virtual CSalamanderDebugAbstract* WINAPI GetSalamanderDebug();
    virtual BOOL WINAPI SetBasicPluginData(const char* pluginName, DWORD functions, const char* version, const char* copyright, const char* description, const char* regKeyName, const char* extensions, const char* fsName);
    virtual CSalamanderGeneralAbstract* WINAPI GetSalamanderGeneral();
    virtual DWORD WINAPI GetLoadInformation();
    virtual HINSTANCE WINAPI LoadLanguageModule(HWND parent, const char* pluginName);
    virtual WORD WINAPI GetCurrentSalamanderLanguageID();
    virtual CSalamanderGUIAbstract* WINAPI GetSalamanderGUI();
    virtual CSalamanderSafeFileAbstract* WINAPI GetSalamanderSafeFile();
    virtual void WINAPI SetPluginHomePageURL(const char* url);
    virtual BOOL WINAPI AddFSName(const char* fsName, int* newFSNameIndex);
    virtual void WINAPI SetPluginSettingsImport(CPluginSettingsImportAbstract* handler);
};
