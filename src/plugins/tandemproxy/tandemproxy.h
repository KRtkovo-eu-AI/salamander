// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Replace the foreign-interface proxy with a host ABI adapter. | Call TC plug-ins through the real entry services and preserve the Open Samandarin vtable. | | openrouter/openai/gpt-6-luna-pro |

#pragma once

#include "../shared/spl_gen.h"

// Tandem Commander is a Salamander fork. Its plug-ins use the standard
// SalamanderPluginEntry export and share the General-interface prefix, then
// append the Tandem-specific methods through interface 111.
#define TANDEMCOMMANDER_PLUGIN_INTERFACE_VERSION 111

// These values are defined by Tandem Commander's interface 109/110/111 SDK.
#define TC_SALUSERDATA_WEBVIEW2 1
#define TC_SALUSERDATA_LOCAL 2
#define TC_SALVIEWERFIND_CASESENSITIVE 0x0001
#define TC_SALVIEWERFIND_WHOLEWORDS 0x0002
#define TC_SALVIEWERFIND_HEXMODE 0x0004
#define TC_SALVIEWERFIND_REGULAR 0x0008
#define TC_SALVIEWERFIND_TEXTSIZE 201
#define TC_SAL_ICONSET_FLUENT 0

// Tandem Commander-specific methods appended after the common General
// interface prefix. This is an internal secondary view; it does not change
// CSalamanderGeneralAbstract's Open Samandarin vtable.
class CTandemCommanderGeneralAbstract : public CSalamanderGeneralCoreAbstract
{
public:
    virtual BOOL WINAPI IsDarkThemeActive() = 0;
    virtual COLORREF WINAPI GetThemeSysColor(int index) = 0;
    virtual HBRUSH WINAPI GetThemeSysColorBrush(int index) = 0;
    virtual void WINAPI ThemeApplyToDialog(HWND hDialog) = 0;
    virtual void WINAPI ThemeApplyToTopLevel(HWND hWindow) = 0;
    virtual BOOL WINAPI ThemeHandleCtlColor(UINT message, WPARAM wParam, LPARAM lParam,
                                            INT_PTR* result) = 0;
    virtual void WINAPI ThemeSubclassPropSheetFrame(HWND hFrame) = 0;

    virtual BOOL WINAPI IsUnattendedClose() = 0;
    virtual void WINAPI SetWindowClosesUnattended(HWND hWindow, BOOL closes) = 0;

    virtual BOOL WINAPI IsPortableEdition() = 0;
    virtual BOOL WINAPI GetUserDataFolderW(int kind, WCHAR* buffer, int bufferSize) = 0;
    virtual BOOL WINAPI GetInstanceScopeSuffix(char* buffer, int bufferSize) = 0;

    virtual BOOL WINAPI GetViewerFindStateW(WCHAR* text, int textSize, DWORD* flags) = 0;
    virtual BOOL WINAPI SetViewerFindStateW(const WCHAR* text, DWORD flags) = 0;

    virtual BOOL WINAPI ViewFileW(const WCHAR* fullName) = 0;
    virtual BOOL WINAPI EditFileW(const WCHAR* fullName) = 0;
    virtual BOOL WINAPI OpenCommandShellW(const WCHAR* folder) = 0;
    virtual BOOL WINAPI CompareFilesW(const WCHAR* first, const WCHAR* second) = 0;
    virtual int WINAPI GetIconSet() = 0;
};

// Tandem Commander interface 104 changed CFileData::NameLen/flag layout while
// Open Samandarin retains its existing plug-in ABI. This adapter deliberately
// preserves the host layout; Git Client's observed focused-item use reads only
// the compatible leading Name pointer. Do not treat TC FS/archiver data as
// fully bridged without explicit CFileData conversion.

// The current Tandem Commander Git Client exports SalamanderPluginEntry and
// requires interface 111. 'module' is already loaded; detection never loads a
// second module or calls plug-in code.
BOOL DetectTandemCommanderPlugin(HINSTANCE module, int pluginInterfaceVersion);

enum TandemCommanderPluginRequestKind
{
    tcprViewFile = 0,
    tcprEditFile = 1,
    tcprOpenShell = 2,
    tcprCompareFiles = 3,
};

// Interface-111 requests are copied from any thread and executed one at a time
// by Salamander's idle loop. Paths remain UTF-16 until the host action starts.
BOOL TandemCommanderPluginRequestAdd(TandemCommanderPluginRequestKind kind,
                                     const WCHAR* first, const WCHAR* second);
BOOL TandemCommanderPluginRequestPending();
void TandemCommanderPluginRequestRunOne();
