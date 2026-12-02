// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Rewind both clone handles before returning failure. | A constant condition would be a warning, and the ordinary copy still starts at offset zero. | https://github.com/KRtkovo-eu-AI/salamander/issues/860 | Grok 4.7 |
// | 2026-12-02 | Clone same-volume ReFS file data before the byte copy. | Large copies can share extents and still fall back to the ordinary worker. | https://github.com/KRtkovo-eu-AI/salamander/issues/860 | Grok 4.7 |

#include "precomp.h"

#include "refsclone.h"

#include <winioctl.h>

#ifndef FILE_SUPPORTS_BLOCK_REFCOUNTING
#define FILE_SUPPORTS_BLOCK_REFCOUNTING 0x08000000
#endif

#ifndef FSCTL_DUPLICATE_EXTENTS_TO_FILE
#define FSCTL_DUPLICATE_EXTENTS_TO_FILE \
    CTL_CODE(FILE_DEVICE_FILE_SYSTEM, 209, METHOD_BUFFERED, FILE_WRITE_DATA)
#endif

namespace
{

struct SalDuplicateExtentsData
{
    HANDLE FileHandle;
    LARGE_INTEGER SourceFileOffset;
    LARGE_INTEGER TargetFileOffset;
    LARGE_INTEGER ByteCount;
};

struct FileFsSizeInformation
{
    LARGE_INTEGER TotalAllocationUnits;
    LARGE_INTEGER AvailableAllocationUnits;
    ULONG SectorsPerAllocationUnit;
    ULONG BytesPerSector;
};

struct IoStatusBlock
{
    union
    {
        LONG Status;
        void* Pointer;
    };
    ULONG_PTR Information;
};

typedef LONG(NTAPI* QueryVolumeInformationFileFn)(HANDLE, IoStatusBlock*, void*, ULONG, int);

const int FileFsSizeInformationClass = 3;

BOOL Rewind(HANDLE source, HANDLE target)
{
    LARGE_INTEGER zero;
    zero.QuadPart = 0;
    return SetFilePointerEx(source, zero, NULL, FILE_BEGIN) &&
           SetFilePointerEx(target, zero, NULL, FILE_BEGIN);
}

BOOL FailAndRewind(HANDLE source, HANDLE target)
{
    Rewind(source, target);
    return FALSE;
}

BOOL Cancelled(BOOL (*isCancelled)(void*), void* context)
{
    return isCancelled != NULL && isCancelled(context);
}

DWORD ClusterBytes(HANDLE file)
{
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (ntdll == NULL)
        return 0;
    QueryVolumeInformationFileFn query = reinterpret_cast<QueryVolumeInformationFileFn>(
        GetProcAddress(ntdll, "NtQueryVolumeInformationFile"));
    if (query == NULL)
        return 0;
    FileFsSizeInformation info;
    memset(&info, 0, sizeof(info));
    IoStatusBlock status;
    memset(&status, 0, sizeof(status));
    if (query(file, &status, &info, sizeof(info), FileFsSizeInformationClass) < 0)
        return 0;
    if (info.BytesPerSector == 0 || info.SectorsPerAllocationUnit == 0)
        return 0;
    const unsigned __int64 bytes =
        static_cast<unsigned __int64>(info.BytesPerSector) * info.SectorsPerAllocationUnit;
    if (bytes == 0 || bytes > 1024 * 1024 || (bytes & (bytes - 1)) != 0)
        return 0;
    return static_cast<DWORD>(bytes);
}

BOOL SameCloneVolume(HANDLE source, HANDLE target)
{
    BY_HANDLE_FILE_INFORMATION sourceInfo;
    BY_HANDLE_FILE_INFORMATION targetInfo;
    if (!GetFileInformationByHandle(source, &sourceInfo) ||
        !GetFileInformationByHandle(target, &targetInfo))
        return FALSE;
    if (sourceInfo.dwVolumeSerialNumber != targetInfo.dwVolumeSerialNumber)
        return FALSE;
    const unsigned __int64 sourceIndex =
        (static_cast<unsigned __int64>(sourceInfo.nFileIndexHigh) << 32) | sourceInfo.nFileIndexLow;
    const unsigned __int64 targetIndex =
        (static_cast<unsigned __int64>(targetInfo.nFileIndexHigh) << 32) | targetInfo.nFileIndexLow;
    return sourceIndex != targetIndex;
}

BOOL CopyTail(HANDLE source, HANDLE target, unsigned __int64 offset, unsigned __int64 fileSize)
{
    LARGE_INTEGER position;
    position.QuadPart = static_cast<LONGLONG>(offset);
    if (!SetFilePointerEx(source, position, NULL, FILE_BEGIN) ||
        !SetFilePointerEx(target, position, NULL, FILE_BEGIN))
        return FALSE;
    BYTE* buffer = static_cast<BYTE*>(malloc(64 * 1024));
    if (buffer == NULL)
        return FALSE;
    BOOL ok = TRUE;
    unsigned __int64 done = offset;
    while (done < fileSize)
    {
        const DWORD ask = static_cast<DWORD>(
            fileSize - done > 64 * 1024 ? 64 * 1024 : fileSize - done);
        DWORD read = 0;
        DWORD written = 0;
        if (!ReadFile(source, buffer, ask, &read, NULL) || read != ask ||
            !WriteFile(target, buffer, read, &written, NULL) || written != read)
        {
            ok = FALSE;
            break;
        }
        done += read;
    }
    free(buffer);
    return ok && done == fileSize;
}

} // namespace

BOOL TryRefsBlockClone(HANDLE source, HANDLE target, unsigned __int64 fileSize,
                       BOOL (*isCancelled)(void* context), void* context)
{
    if (source == NULL || source == INVALID_HANDLE_VALUE ||
        target == NULL || target == INVALID_HANDLE_VALUE || fileSize == 0)
        return FALSE;
    if (Cancelled(isCancelled, context) || !SameCloneVolume(source, target))
        return FailAndRewind(source, target);
    DWORD flags = 0;
    if (!GetVolumeInformationByHandleW(source, NULL, 0, NULL, NULL, &flags, NULL, 0) ||
        (flags & FILE_SUPPORTS_BLOCK_REFCOUNTING) == 0)
        return FailAndRewind(source, target);
    const DWORD cluster = ClusterBytes(source);
    if (cluster == 0)
        return FailAndRewind(source, target);
    const unsigned __int64 aligned = fileSize - (fileSize % cluster);
    if (aligned == 0)
        return FailAndRewind(source, target);

    LARGE_INTEGER end;
    end.QuadPart = static_cast<LONGLONG>(fileSize);
    LARGE_INTEGER zero;
    zero.QuadPart = 0;
    if (!SetFilePointerEx(target, end, NULL, FILE_BEGIN) || !SetEndOfFile(target) ||
        !SetFilePointerEx(target, zero, NULL, FILE_BEGIN) ||
        !SetFilePointerEx(source, zero, NULL, FILE_BEGIN))
        return FailAndRewind(source, target);

    SalDuplicateExtentsData request;
    memset(&request, 0, sizeof(request));
    request.FileHandle = source;
    request.ByteCount.QuadPart = static_cast<LONGLONG>(aligned);
    DWORD returned = 0;
    const BOOL cloned = DeviceIoControl(
        target, FSCTL_DUPLICATE_EXTENTS_TO_FILE, &request, sizeof(request),
        NULL, 0, &returned, NULL);
    if (!cloned || Cancelled(isCancelled, context))
        return FailAndRewind(source, target);
    if (aligned < fileSize && !CopyTail(source, target, aligned, fileSize))
        return FailAndRewind(source, target);
    return TRUE;
}
