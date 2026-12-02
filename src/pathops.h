// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Share native icon lookup and explicit-path file operations. | Salamatrix, Tree View, and plug-ins use one host implementation. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |

#pragma once

#include "plugins/shared/spl_gen.h"

// pngBytes is allocated with malloc. The caller releases it with free.
BOOL SalLookupFileIconPng(const char* path, int sizePixels, BOOL fallbackToDefault,
                          BOOL directoryHint, BYTE** pngBytes, DWORD* pngSize,
                          int* width, int* height, BOOL* usedFallback);

void SalCopyMovePaths(BOOL copy, const wchar_t* const* paths, int pathCount,
                      const wchar_t* destination, CSalamanderPathOperationResult* result);
void SalDeletePaths(const wchar_t* const* paths, int pathCount, BOOL permanent,
                    CSalamanderPathOperationResult* result);
void SalRenamePath(const wchar_t* path, const wchar_t* newName,
                   CSalamanderPathOperationResult* result);
void SalCreateDirectoryPath(const wchar_t* path, CSalamanderPathOperationResult* result);

// When a Tree View has focus, F5/F6/F8/rename operate on the selected node.
// Returns TRUE when the command was consumed.
BOOL SalTryTreeViewFileCommand(UINT command);
