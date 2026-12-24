// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated declaration for CSalamatrixCompatDirectory. Do not edit by hand.
#pragma once

class CSalamatrixCompatDirectory : public CSalamanderDirectoryAbstract
{
public:
    virtual void WINAPI Clear(CPluginDataInterfaceAbstract* pluginData);
    virtual void WINAPI SetValidData(DWORD validData);
    virtual void WINAPI SetFlags(DWORD flags);
    virtual BOOL WINAPI AddFile(const char* path, CFileData& file, CPluginDataInterfaceAbstract* pluginData);
    virtual BOOL WINAPI AddDir(const char* path, CFileData& dir, CPluginDataInterfaceAbstract* pluginData);
    virtual int WINAPI GetFilesCount() const;
    virtual int WINAPI GetDirsCount() const;
    virtual CFileData const* WINAPI GetFile(int index) const;
    virtual CFileData const* WINAPI GetDir(int index) const;
    virtual CSalamanderDirectoryAbstract const* WINAPI GetSalDir(int index) const;
    virtual void WINAPI SetApproximateCount(int files, int dirs);
};
