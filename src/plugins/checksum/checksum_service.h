// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Add a reusable checksum hasher session. | Same Files can hash many candidates without reloading the provider and reallocating its buffer. | | openai/gpt-6-luna-pro |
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

typedef void*(WINAPI* SalamanderChecksumCreateHasherV1Function)(DWORD algorithms);
typedef BOOL(WINAPI* SalamanderChecksumHashFileV2Function)(
    void* session,
    const wchar_t* path,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext);
typedef void(WINAPI* SalamanderChecksumDestroyHasherV1Function)(void* session);

#define SALAMANDER_CHECKSUM_CREATE_HASHER_V1 "SalamanderChecksumCreateHasherV1"
#define SALAMANDER_CHECKSUM_HASH_FILE_V2 "SalamanderChecksumHashFileV2"
#define SALAMANDER_CHECKSUM_DESTROY_HASHER_V1 "SalamanderChecksumDestroyHasherV1"
