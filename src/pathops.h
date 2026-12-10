// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Replace one protected file through the UAC broker. | Configuration stored in Program Files can be saved without a second helper process. | | Grok 4.7 |
// | 2026-12-09 | Copy a directory tree through one UAC broker consent. | Plug-in package updates can replace protected files without a separate elevated process. | | Grok 4.7 |
// | 2026-12-08 | Wait for a panel delete in the file progress dialog. | Same Files can delete through the native worker, including Shift+Delete. | | Grok 4.7 |
// | 2026-12-02 | Open Tree View file commands from the node menu. | Copy, move, delete, rename, a new folder, and properties use the selected path. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-12-02 | Share native icon lookup and explicit-path file operations. | Salamatrix, Tree View, and plug-ins use one host implementation. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |

#pragma once

#include "plugins/shared/spl_gen.h"

// pngBytes is allocated with malloc. The caller releases it with free.
BOOL SalLookupFileIconPng(const char* path, int sizePixels, BOOL fallbackToDefault,
                          BOOL directoryHint, BYTE** pngBytes, DWORD* pngSize,
                          int* width, int* height, BOOL* usedFallback);

void SalCopyMovePaths(BOOL copy, const wchar_t* const* paths, int pathCount,
                      const wchar_t* destination, CSalamanderPathOperationResult* result);
// panelProgress runs the panel file-operation worker and waits until its
// progress dialog closes. invertRecycleBin matches Shift+Delete. The default
// remains the shell delete selected by permanent.
void SalDeletePaths(const wchar_t* const* paths, int pathCount, BOOL permanent,
                    CSalamanderPathOperationResult* result,
                    BOOL panelProgress = FALSE, BOOL invertRecycleBin = FALSE);
void SalRenamePath(const wchar_t* path, const wchar_t* newName,
                   CSalamanderPathOperationResult* result);
void SalCreateDirectoryPath(const wchar_t* path, CSalamanderPathOperationResult* result);

// Copies the contents of sourceDirectory into an existing targetDirectory.
// The UAC broker is asked once for the whole tree. The return value is a Win32
// error; ERROR_SHARING_VIOLATION means one or more files stayed locked.
DWORD SalCopyDirectoryTreeElevated(HWND owner, const wchar_t* sourceDirectory,
                                   const wchar_t* targetDirectory);

// Replaces or creates targetFile from sourceFile. The broker is asked once.
// ERROR_CANCELLED means the consent dialog was dismissed.
DWORD SalReplaceFileElevated(HWND owner, const wchar_t* sourceFile, const wchar_t* targetFile);

// When a Tree View has focus, copy, move, delete, rename, a new folder, and
// properties operate on the selected node. Returns TRUE when the command was consumed.
BOOL SalTryTreeViewFileCommand(UINT command);

// Shows those commands for the tree item under the cursor. (-1, -1) uses the selection.
BOOL SalShowTreeViewContextMenu(HWND tree, int screenX, int screenY);
