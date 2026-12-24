// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Test Sally adapter UTF-8 and UTF-16 conversions. | Plugin sources keep UTF-8 while Sally SDK 109 uses wide paths and names. | | Grok 4.7 |

#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "../../salamatrix-host/salamatrix_host_bridge.h"

static int Fail(const char* message)
{
    fprintf(stderr, "%s\n", message);
    return 1;
}

int main()
{
    const char* utf8 = "Salamatrix-\xC5\xBElu\xC5\xA5ou\xC4\x8Dk\xC3\xBD";
    wchar_t wide[64];
    char roundtrip[64];
    int chars = SalamatrixUtf8ToWide(utf8, wide, 64);
    if (chars <= 0)
        return Fail("UTF-8 to UTF-16 conversion failed");
    if (wcscmp(wide, L"Salamatrix-\x017Elu\x0165ou\x010Dk\x00FD") != 0)
        return Fail("UTF-8 to UTF-16 produced the wrong text");
    int bytes = SalamatrixWideToUtf8(wide, roundtrip, 64);
    if (bytes <= 0)
        return Fail("UTF-16 to UTF-8 conversion failed");
    if (strcmp(roundtrip, utf8) != 0)
        return Fail("UTF round-trip changed the text");
    if (SalamatrixUtf8ToWide(NULL, wide, 64) != 0)
        return Fail("NULL UTF-8 input was not rejected");
    return 0;
}
