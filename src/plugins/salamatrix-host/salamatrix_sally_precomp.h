// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Rename Sally SDK types before including SDK 109 headers. | Identically named Samandarin and Sally interfaces have different vtable layouts. | | Grok 4.7 |
// | 2026-12-24 | Compile Sally-facing adapter sources against SDK 109. | Sally host calls use a wide ABI that cannot share a translation unit with the Samandarin SDK. | | Grok 4.7 |

#pragma once

#include "salamatrix_sally_rename.h"

#ifdef TRACE_ENABLE
#undef TRACE_ENABLE
#endif

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <shlobj.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "../shared-sally/spl_com.h"
#include "../shared-sally/spl_base.h"
#include "../shared-sally/spl_gen.h"
#include "../shared-sally/spl_gui.h"
#include "../shared-sally/spl_menu.h"
#include "../shared-sally/spl_fs.h"
#include "../shared-sally/spl_view.h"
#include "../shared-sally/spl_vers.h"
#include "../shared-sally/spl_buffer.h"

#include "salamatrix_host_bridge.h"
