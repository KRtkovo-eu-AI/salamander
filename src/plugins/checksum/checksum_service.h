// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <windows.h>

enum SalamanderChecksumAlgorithmV1
{
    SalamanderChecksumCrc32 = 0x00000001,
    SalamanderChecksumMd5 = 0x00000002,
    SalamanderChecksumSha1 = 0x00000004,
    SalamanderChecksumSha256 = 0x00000008,
    SalamanderChecksumSha512 = 0x00000010,
};

struct SalamanderChecksumHashResultV1
{
    DWORD StructSize;
    DWORD Reserved;
    ULONGLONG FileSize;
    BYTE Crc32[4];
    BYTE Md5[16];
    BYTE Sha1[20];
    BYTE Sha256[32];
    BYTE Sha512[64];
};

typedef BOOL(WINAPI* SalamanderChecksumProgressCallbackV1)(
    void* context, ULONGLONG fileDone, ULONGLONG fileTotal);

typedef DWORD(WINAPI* SalamanderChecksumHashFileV1Function)(
    const wchar_t* path,
    DWORD algorithms,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext);

#define SALAMANDER_CHECKSUM_HASH_FILE_V1 "SalamanderChecksumHashFileV1"
