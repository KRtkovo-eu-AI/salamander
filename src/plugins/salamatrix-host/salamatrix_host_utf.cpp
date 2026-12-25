// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Convert UTF-8 and UTF-16 for the Sally host adapter. | Sally SDK 109 is wide while Salamatrix plugin sources keep UTF-8. | | Grok 4.7 |

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "salamatrix_host_bridge.h"

int SalamatrixUtf8ToWide(const char* utf8, wchar_t* out, int outChars)
{
    if (out == NULL || outChars <= 0)
        return 0;
    out[0] = 0;
    if (utf8 == NULL)
        return 0;
    int written = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, out, outChars);
    if (written <= 0)
    {
        written = MultiByteToWideChar(CP_ACP, 0, utf8, -1, out, outChars);
        if (written <= 0)
        {
            out[0] = 0;
            return 0;
        }
    }
    return written - 1;
}

int SalamatrixWideToUtf8(const wchar_t* wide, char* out, int outBytes)
{
    if (out == NULL || outBytes <= 0)
        return 0;
    out[0] = 0;
    if (wide == NULL)
        return 0;
    int written = WideCharToMultiByte(CP_UTF8, 0, wide, -1, out, outBytes, NULL, NULL);
    if (written <= 0)
    {
        out[0] = 0;
        return 0;
    }
    return written - 1;
}

char* SalamatrixDupUtf8(const char* utf8)
{
    if (utf8 == NULL)
        return NULL;
    size_t len = strlen(utf8);
    char* copy = static_cast<char*>(malloc(len + 1));
    if (copy == NULL)
        return NULL;
    memcpy(copy, utf8, len + 1);
    return copy;
}

wchar_t* SalamatrixDupWideFromUtf8(const char* utf8)
{
    if (utf8 == NULL)
        return NULL;
    int chars = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, NULL, 0);
    if (chars <= 0)
        chars = MultiByteToWideChar(CP_ACP, 0, utf8, -1, NULL, 0);
    if (chars <= 0)
        return NULL;
    wchar_t* copy = static_cast<wchar_t*>(malloc(static_cast<size_t>(chars) * sizeof(wchar_t)));
    if (copy == NULL)
        return NULL;
    if (MultiByteToWideChar(CP_UTF8, 0, utf8, -1, copy, chars) <= 0)
        MultiByteToWideChar(CP_ACP, 0, utf8, -1, copy, chars);
    return copy;
}

char* SalamatrixDupUtf8FromWide(const wchar_t* wide)
{
    if (wide == NULL)
        return NULL;
    int bytes = WideCharToMultiByte(CP_UTF8, 0, wide, -1, NULL, 0, NULL, NULL);
    if (bytes <= 0)
        return NULL;
    char* copy = static_cast<char*>(malloc(static_cast<size_t>(bytes)));
    if (copy == NULL)
        return NULL;
    WideCharToMultiByte(CP_UTF8, 0, wide, -1, copy, bytes, NULL, NULL);
    return copy;
}

void SalamatrixFreeUtf8(char* text)
{
    free(text);
}

void SalamatrixFreeWide(wchar_t* text)
{
    free(text);
}
