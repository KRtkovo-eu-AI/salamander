// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Drop the Sally entry object after PluginEntry returns. | The host entry lives on the stack only for that call. | | Grok 4.7 |
// | 2026-12-24 | Export the Sally SDK 109 plugin entry points. | Stock Sally loads only plugins that report LAST_VERSION_OF_SALAMANDER 109. | | Grok 4.7 |

#include "salamatrix_sally_precomp.h"

extern "C" void* SalamatrixGetCompatEntryObject(void);
extern "C" void* WINAPI SalamatrixCompatPluginEntry(void* salamander);

int WINAPI SalamanderPluginGetReqVer()
{
    return LAST_VERSION_OF_SALAMANDER;
}

CPluginInterfaceAbstract* WINAPI SalamanderPluginEntry(CSalamanderPluginEntryAbstract* salamander)
{
    if (salamander == NULL)
        return NULL;
    SalamatrixHostSetSallyEntry(salamander);
    SalamatrixCompatEnsureMainThreadWindow();
    void* compat = SalamatrixCompatPluginEntry(SalamatrixGetCompatEntryObject());
    SalamatrixHostDropSallyEntryObject();
    if (compat == NULL)
        return NULL;
    SalamatrixHostSetCompatPlugin(compat);
    return static_cast<CPluginInterfaceAbstract*>(SalamatrixSallyWrapPlugin(compat));
}
