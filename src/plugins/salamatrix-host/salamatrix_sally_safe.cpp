// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Provide Sally SDK safe-string helpers for the overlay. | Vendored Sally headers redefine lstrcpy* and the host dbg.cpp is not compiled into the plugin. | | Grok 4.7 |

#include "salamatrix_sally_precomp.h"

extern "C" LPSTR _sal_lstrcpyA(LPSTR dest, LPCSTR src)
{
    if (dest == NULL)
        return NULL;
    if (src == NULL)
    {
        dest[0] = 0;
        return dest;
    }
    return strcpy(dest, src);
}

extern "C" LPWSTR _sal_lstrcpyW(LPWSTR dest, LPCWSTR src)
{
    if (dest == NULL)
        return NULL;
    if (src == NULL)
    {
        dest[0] = 0;
        return dest;
    }
    return wcscpy(dest, src);
}

extern "C" LPSTR _sal_lstrcpynA(LPSTR dest, LPCSTR src, int maxLength)
{
    if (dest == NULL || maxLength <= 0)
        return dest;
    dest[0] = 0;
    if (src == NULL)
        return dest;
    strncpy_s(dest, static_cast<size_t>(maxLength), src, _TRUNCATE);
    return dest;
}

extern "C" LPWSTR _sal_lstrcpynW(LPWSTR dest, LPCWSTR src, int maxLength)
{
    if (dest == NULL || maxLength <= 0)
        return dest;
    dest[0] = 0;
    if (src == NULL)
        return dest;
    wcsncpy_s(dest, static_cast<size_t>(maxLength), src, _TRUNCATE);
    return dest;
}

extern "C" int _sal_lstrlenA(LPCSTR text)
{
    return text != NULL ? static_cast<int>(strlen(text)) : 0;
}

extern "C" int _sal_lstrlenW(LPCWSTR text)
{
    return text != NULL ? static_cast<int>(wcslen(text)) : 0;
}

extern "C" LPSTR _sal_lstrcatA(LPSTR dest, LPCSTR src)
{
    if (dest == NULL)
        return NULL;
    if (src != NULL)
        strcat_s(dest, strlen(dest) + strlen(src) + 1, src);
    return dest;
}

extern "C" LPWSTR _sal_lstrcatW(LPWSTR dest, LPCWSTR src)
{
    if (dest == NULL)
        return NULL;
    if (src != NULL)
        wcscat_s(dest, wcslen(dest) + wcslen(src) + 1, src);
    return dest;
}
