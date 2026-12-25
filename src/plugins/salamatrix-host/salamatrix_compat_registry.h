// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated declaration for CSalamatrixCompatRegistry. Do not edit by hand.
#pragma once

class CSalamatrixCompatRegistry : public CSalamanderRegistryAbstract
{
public:
    virtual BOOL WINAPI ClearKey(HKEY key);
    virtual BOOL WINAPI CreateKey(HKEY key, const char* name, HKEY& createdKey);
    virtual BOOL WINAPI OpenKey(HKEY key, const char* name, HKEY& openedKey);
    virtual void WINAPI CloseKey(HKEY key);
    virtual BOOL WINAPI DeleteKey(HKEY key, const char* name);
    virtual BOOL WINAPI GetValue(HKEY key, const char* name, DWORD type, void* buffer, DWORD bufferSize);
    virtual BOOL WINAPI SetValue(HKEY key, const char* name, DWORD type, const void* data, DWORD dataSize);
    virtual BOOL WINAPI DeleteValue(HKEY key, const char* name);
    virtual BOOL WINAPI GetSize(HKEY key, const char* name, DWORD type, DWORD& bufferSize);
};
