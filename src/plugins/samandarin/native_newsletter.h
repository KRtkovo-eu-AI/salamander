// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Fetch the newsletter annotation on the updater worker. | Help can ask for a cached title without contacting the site itself. | | Grok 4.7 |
#pragma once

namespace SamandarinNative
{
void Newsletter_Fetch(volatile LONG* cancelFlag);
bool Newsletter_ClaimRefresh();
void Newsletter_ReleaseRefreshClaim();
} // namespace SamandarinNative
