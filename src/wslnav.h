// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Report whether WSL is installed. | The configuration checkbox stays disabled when the registry has no Lxss key. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
// | 2026-12-02 | Enumerate installed WSL distributions from the registry. | Change Drive can list distros and open their roots without starting them. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |

#pragma once

#include <string>
#include <vector>

class CFilesWindow;

// Registry-only view of installed WSL distributions. Listing must not start a
// distribution and must not open \\wsl.localhost.
BOOL IsWslAvailable();
BOOL IsSafeWslDistributionName(const wchar_t* name);
std::wstring WslDistributionUncRoot(const wchar_t* name);
BOOL EnumerateInstalledWslDistributions(std::vector<std::wstring>& names);
char* BuildWslDistributionSignatureAlloc();
BOOL WslUncMatchesPanelPath(const char* panelPath, const char* distributionUncUtf8);
BOOL WslDistributionSignatureChanged();
BOOL OpenWslDistributionPath(CFilesWindow* panel, HWND parent, const char* utf8Unc);
