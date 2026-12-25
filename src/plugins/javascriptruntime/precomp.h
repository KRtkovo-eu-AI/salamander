// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Include the Sally host remapping header. | Sally builds keep SDK 107 plugin sources while exporting SDK 109 entry points. | | Grok 4.7 |

#pragma once

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <commctrl.h>
#include <string.h>
#include <stdio.h>
#include <vector>

#include "../shared/spl_com.h"
#include "../shared/spl_base.h"
#include "../shared/spl_gen.h"
#include "../shared/spl_gui.h"
#include "versinfo.rh2"
#include "../salamatrix/salamatrix_runtime_api.h"
#include "javascriptruntime.h"

#ifdef SALAMATRIX_HOST_SALLY
#include "../salamatrix-host/salamatrix_host_sally.h"
#endif


