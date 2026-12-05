// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-05 | Declare profile-scoped Jump List identity initialization. | Keep each profile's taskbar destinations separate. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |

#pragma once

void CreateJumpList();
BOOL SetCurrentProfileAppUserModelID();
