// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Include Shell API headers in the Sally compatibility precompiled header. | WIN32_LEAN_AND_MEAN omits SHGetFileInfo and SHFileOperation. | | Grok 4.7 |
// | 2026-12-24 | Compile the Sally compatibility facade against the Samandarin SDK. | Plugin sources keep SDK 107 types while the adapter talks to Sally through a C bridge. | | Grok 4.7 |

#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <shlobj.h>
#include <shellapi.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "../shared/spl_com.h"
#include "../shared/spl_base.h"
#include "../shared/spl_gen.h"
#include "../shared/spl_gui.h"
#include "../shared/spl_menu.h"
#include "../shared/spl_fs.h"
#include "../shared/spl_view.h"
#include "../shared/spl_vers.h"

#include "salamatrix_host_bridge.h"
#include "salamatrix_compat.h"
