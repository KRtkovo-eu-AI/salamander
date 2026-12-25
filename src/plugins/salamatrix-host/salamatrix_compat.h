// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Declare the Samandarin-shaped Sally compatibility facade. | Existing Salamatrix plugin sources keep their char* host calls. | | Grok 4.7 |

#pragma once

#include "salamatrix_compat_generated.h"

extern CSalamatrixCompatGeneral SalamatrixCompatGeneral;
extern CSalamatrixCompatGUI SalamatrixCompatGUI;
extern CSalamatrixCompatDebug SalamatrixCompatDebug;
extern CSalamatrixCompatEntry SalamatrixCompatEntry;
extern CSalamatrixCompatRegistry SalamatrixCompatRegistry;
extern CSalamatrixCompatConnect SalamatrixCompatConnect;

void SalamatrixCompatFillFileData(CFileData& file, const SalamatrixBridgeFile& bridge);
void SalamatrixCompatCaptureFileData(const CFileData& file, SalamatrixBridgeFile& bridge);
void SalamatrixCompatReleaseFileData(CFileData& file);
void SalamatrixCompatEnsureMainThreadWindow(void);
void* SalamatrixCompatWrapView(void* sallyView);
void SalamatrixCompatFlushView(void* compatView);
void* SalamatrixCompatWrapOperations(void* sallyOperations);
void* SalamatrixCompatWrapDirectory(void* sallyDirectory);
void SalamatrixCompatReleaseDirectory(void* compatDirectory);
void SalamatrixCompatReleaseOperations(void* compatOperations);
void* SalamatrixCompatUnwrapIconList(void* compatIconList);
