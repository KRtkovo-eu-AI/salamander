// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Rename Samandarin plugin entry points for Sally builds. | Sally loads SDK 109 exports while plugin sources keep the SDK 107 entry. | | Grok 4.7 |

#pragma once

#ifdef SALAMATRIX_HOST_SALLY

#ifdef SalamanderPluginEntry
#undef SalamanderPluginEntry
#endif
#ifdef SalamanderPluginGetReqVer
#undef SalamanderPluginGetReqVer
#endif

#define SalamanderPluginEntry SalamatrixCompatPluginEntry
#define SalamanderPluginGetReqVer SalamatrixCompatPluginGetReqVer

class CSalamanderPluginEntryAbstract;
class CPluginInterfaceAbstract;

extern "C" int WINAPI SalamatrixCompatPluginGetReqVer();
extern "C" CPluginInterfaceAbstract* WINAPI SalamatrixCompatPluginEntry(
    CSalamanderPluginEntryAbstract* salamander);

#endif
