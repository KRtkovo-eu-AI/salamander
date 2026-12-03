// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Share the ReFS block-clone attempt. | The serial and parallel copy workers use one fallback path. | https://github.com/KRtkovo-eu-AI/salamander/issues/860 | Grok 4.7 |

#pragma once

// Copies the main stream with FSCTL_DUPLICATE_EXTENTS_TO_FILE when both
// handles are on one volume that supports block cloning. A failed attempt
// leaves both file pointers at offset 0 so the ordinary read/write loop can
// continue. isCancelled may be NULL.
BOOL TryRefsBlockClone(HANDLE source, HANDLE target, unsigned __int64 fileSize,
                       BOOL (*isCancelled)(void* context), void* context);
