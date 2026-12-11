/*
| Date | Summary | Reason | Ticket | Model |
| 2026-12-10 | Combine copy publication and scoped directory metadata. | Keep storage-sensitive streams flushed and accept only supported directory attributes. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | gpt-6.2-sol |
| 2026-12-10 | Flush a stream whose compression or sparseness was copied. | An ordinary file can skip the disk wait, but NTFS drops that storage without a flush. | | Grok 4.7 |
| 2026-12-10 | Do not flush every newly copied file. | The source remains, and a flush made each file wait for the disk and scanner. | | Grok 4.7 |
| 2026-12-10 | Accept archive and read-only bits on a copied directory. | Explorer folders are not exactly FILE_ATTRIBUTE_DIRECTORY, so protected folder copies were rejected. | | Grok 4.7 |
| 2026-12-10 | Validate ordinary source directory attributes for scoped copies. | Preserve basic flags without allowing links or special storage. | | GPT-6 |
| 2026-12-02 | Name shared UAC operations by their current role. | Avoid historical pilot terminology without changing behavior. | | GPT-6 |
| 2026-12-02 | Clarify the protected copy security comment. | Describe the current access policy without a pilot label. | | GPT-6 |
| 2026-11-15 | Clarify protected copy stream validation. | Document bounded inventory and verified stage writes. | #731 | GPT-6 |
| 2026-11-15 | Explain protected copy lifetime and staging. | Document the broker's existing I/O and publication boundaries. | | GPT-6 |
| 2026-11-11 | Keep verified move copies pending with their exact attributes and destination security. | Share read-only rollback and staged publication with F6 overwrite. | | GPT-6.1 Sol |
| 2026-11-11 | Stream large attributed overwrite inputs and their named streams. | Remove native overwrite snapshot limits without changing ZIP extraction. | | GPT-6.1 Sol |
| 2026-11-11 | Stream native copies beyond the snapshot budget and preserve ordinary attributes. | Keep read-only staging rollback armed without widening ZIP or EFS contracts. | | GPT-6.1 Sol |
| 2026-11-09 | Hold the overwrite journal at copy publication. | Coordinate the final rename without locking during data transfer. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Carry the known total alongside copy progress. | Use the verified manifest or raw stream size when available. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Count staged copy bytes. | Report progress for regular, named and sparse streams. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Combine compressed stream transfer with exact security. | Keep both staging checks active through publication. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Preserve sparse named streams on dense file copies. | Decide the named stream storage from its own handle. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Preserve named streams on sparse file copies. | Reuse stream storage checks for sparse F5 with or without exact security. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Expose an active copy checkpoint to the native fixture. | Test cancellation and host loss after staged bytes exist. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Page through sparse allocated ranges. | Continue after a full range buffer without losing holes or data. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Allow verified stream reads while the base has delete access. | Keep overwrite receipt verification on the pinned replacement. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Share stream storage verification with compressed F5. | Preserve the main stream and named streams together without relaxing the staged publication checks. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Preserve LZNT1 in guarded named streams. | Verify each stream format before committing the move. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Preserve sparsity per locked F6 data stream. | Copy the allocated ranges of both default and named streams. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Apply the F6 budget to streamed copies and inventories. | Keep F5 and ZIP on their current limits. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Copy from the locked F6 stream handles. | Reuse the named-stream staging path without reopening a sealed stream. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Share the NTFS stream-name validation. | Use the same component rules when checking for preexisting stream handles. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Preserve LZNT1 from a guarded source. | Query the compression format through a handle that can be asynchronous. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Copy sparse extents from a guarded source handle. | Preserve holes without releasing the source oplock. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Publish a copy of a guarded move source. | Read the overlapped source without releasing its lock and retain the exact destination handle. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Cancel active protected transfers. | Keep the progress dialog responsive and wait for the actual broker outcome. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Preserve named data streams when copying protected permissions. | Combine the existing staged security and stream validation. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Allow reading the audit ACL of a reference child. | Verify the destination policy for EFS publication. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Publish ZIP entry bytes directly from the verified manifest. | Avoid duplicating each decoded file in the broker. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Publish verified ZIP output from a staged file. | Commit into a vacant name only and discard partial writes. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Return a distinct failure for EFS sources and staging. | Refuse a copy that could silently decrypt an encrypted file. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Preserve a verified protected DACL and owner and group at file creation. | Require exact readback and avoid elevating security privileges. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Preserve LZNT1 compression on a verified staged file. | Validate compression and basic attributes before publishing the copy. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Preserve sparse allocation in the default one-file F5 pilot. | Copy allocated ranges into a sparse stage before publishing. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Preserve bounded NTFS data streams on a verified staged file. | Publish the file and its named streams together. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Allow explicitly omitting named data streams from one file copy. | Retain extended-attribute and file identity checks. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Check tree cancellation while copying staged data. | Stop before publishing the staged tree. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Apply tree staging integrity before copying bytes. | Keep the one-file path unchanged and verify protection on staged files. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Share copying from a held file handle. | Let tree staging pin source handles and journal created file identities. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Share the transfer connection guard. | Check for disconnect before the native operation. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Bound copy size and monitor the broker connection. | Abort staging on timeout, disconnect or unexpected data. | | GPT-6.1 Sol (Codex) |
| 2026-11-08 | Copy one ordinary file between verified NTFS directory handles. | Stage and publish a complete copy without replacing a destination. | | GPT-6.1 Sol (Codex) |
*/
#pragma once

#include "renameleaf.h"
#include "uacoperations.h"
#include "copytreeacl.h"
#include <objbase.h>
#include <winioctl.h>
#include <algorithm>
#include <memory>
#include <vector>

extern "C" NTSYSAPI NTSTATUS NTAPI NtQueryInformationFile(
    HANDLE, PIO_STATUS_BLOCK, PVOID, ULONG, FILE_INFORMATION_CLASS);

namespace UacCopyLeaf
{
enum class StreamPolicy { RequireDefault, IgnoreNamed, PreserveNamed };
using StageVerifier = bool (*)(HANDLE, bool);

namespace Detail
{
inline DWORD CheckPlainStreamsAndEa(HANDLE file, bool directory, StreamPolicy policy, bool checkEa = true)
{
    if (policy == StreamPolicy::RequireDefault)
    {
        alignas(LONGLONG) BYTE streamBuffer[1024]{};
        if (GetFileInformationByHandleEx(file, FileStreamInfo, streamBuffer, sizeof(streamBuffer)))
        {
            const auto& stream = *reinterpret_cast<const FILE_STREAM_INFO*>(streamBuffer);
            constexpr std::wstring_view defaultStream = L"::$DATA";
            if (directory || stream.NextEntryOffset || stream.StreamNameLength != defaultStream.size() * sizeof(wchar_t) ||
                std::wstring_view(stream.StreamName, defaultStream.size()) != defaultStream)
                return ERROR_NOT_SUPPORTED;
        }
        else
        {
            const DWORD error = GetLastError();
            if (!directory || error != ERROR_HANDLE_EOF)
                return error == ERROR_MORE_DATA || error == ERROR_INSUFFICIENT_BUFFER ? ERROR_NOT_SUPPORTED : error;
        }
    }

    if (!checkEa)
        return ERROR_SUCCESS;
    IO_STATUS_BLOCK io{};
    ULONG eaSize = 0;
    constexpr auto eaClass = static_cast<FILE_INFORMATION_CLASS>(7); // FileEaInformation
    const NTSTATUS status = NtQueryInformationFile(file, &io, &eaSize, sizeof(eaSize), eaClass);
    if (status < 0)
        return RtlNtStatusToDosError(status);
    return eaSize ? ERROR_NOT_SUPPORTED : ERROR_SUCCESS;
}

inline DWORD ReadPlainMetadata(HANDLE file, FILE_BASIC_INFO& basic, bool directory = false,
                              StreamPolicy policy = StreamPolicy::RequireDefault,
                              DWORD allowedAttributes = Uac::plainCopyAttributes, bool checkEa = true)
{
    if (!GetFileInformationByHandleEx(file, FileBasicInfo, &basic, sizeof(basic)))
        return GetLastError();
    if (basic.FileAttributes & FILE_ATTRIBUTE_ENCRYPTED)
        return ERROR_FILE_ENCRYPTED;
    const bool validFile = basic.FileAttributes && !(basic.FileAttributes & ~allowedAttributes);
    if (directory ? !Uac::IsNativeCopyDirectory(basic.FileAttributes) : !validFile)
        return ERROR_NOT_SUPPORTED;
    return CheckPlainStreamsAndEa(file, directory, policy, checkEa);
}

// Directory-entry copies preserve basic flags without admitting reparse points,
// compression, encryption, or alternate data streams to this operation.
inline DWORD ReadCopyDirectoryMetadata(HANDLE file, FILE_BASIC_INFO& basic)
{
    if (!GetFileInformationByHandleEx(file, FileBasicInfo, &basic, sizeof(basic))) return GetLastError();
    if (!Uac::IsNativeCopyDirectory(basic.FileAttributes)) return ERROR_NOT_SUPPORTED;
    return CheckPlainStreamsAndEa(file, true, StreamPolicy::RequireDefault, true);
}

inline bool SameBasicMetadata(const FILE_BASIC_INFO& first, const FILE_BASIC_INFO& second)
{
    return first.ChangeTime.QuadPart == second.ChangeTime.QuadPart &&
           first.CreationTime.QuadPart == second.CreationTime.QuadPart &&
           first.LastWriteTime.QuadPart == second.LastWriteTime.QuadPart &&
           first.FileAttributes == second.FileAttributes;
}

inline DWORD CopiedAttributes(DWORD attributes)
{
    return (attributes & ~(FILE_ATTRIBUTE_NORMAL | FILE_ATTRIBUTE_SPARSE_FILE)) | FILE_ATTRIBUTE_ARCHIVE;
}

inline DWORD StageFile(HANDLE parent, HANDLE& file, std::wstring& name, bool readSecurity,
                       PSECURITY_DESCRIPTOR security = nullptr, bool readData = false, bool readAudit = false)
{
    GUID id{};
    WCHAR guid[39]{};
    if (FAILED(CoCreateGuid(&id)) || !StringFromGUID2(id, guid, ARRAYSIZE(guid)))
        return ERROR_GEN_FAILURE;
    name = std::wstring(L".samandarin-copy-") + guid + L".tmp";
    const ACCESS_MASK access = FILE_WRITE_DATA | FILE_WRITE_ATTRIBUTES | DELETE |
                               (readSecurity || security ? READ_CONTROL : 0) | (readData ? FILE_READ_DATA : 0) |
                               (readAudit ? ACCESS_SYSTEM_SECURITY : 0);
    return UacRenameLeaf::Detail::OpenFile(parent, name, file, access, 0, FILE_CREATE, FILE_DELETE_ON_CLOSE, security);
}

inline DWORD CheckCancelled(HANDLE cancel, HANDLE connection, ULONGLONG deadline)
{
    if (const DWORD error = UacRenameLeaf::Detail::CheckTransferConnection(connection, deadline))
        return error;
    if (!cancel)
        return ERROR_SUCCESS;
    const DWORD result = WaitForSingleObject(cancel, 0);
    if (result == WAIT_TIMEOUT)
        return ERROR_SUCCESS;
    if (result == WAIT_FAILED)
        return GetLastError();
    return result == WAIT_OBJECT_0 ? ERROR_CANCELLED : ERROR_INVALID_HANDLE;
}

// Keep the OVERLAPPED and its buffer alive until cancellation has actually
// completed, including when the host disconnects during the transfer.
inline DWORD FinishOverlappedCopyIo(HANDLE file, OVERLAPPED& io, BOOL completed,
                                    DWORD& bytes, HANDLE cancel, HANDLE connection, ULONGLONG deadline)
{
    if (!completed)
    {
        const DWORD started = GetLastError();
        if (started != ERROR_IO_PENDING)
            return started;
        for (;;)
        {
            const DWORD state = WaitForSingleObject(io.hEvent, 50);
            if (state == WAIT_OBJECT_0)
                break;
            const DWORD error = state == WAIT_TIMEOUT ? CheckCancelled(cancel, connection, deadline) : GetLastError();
            if (error)
            {
                CancelIoEx(file, &io);
                GetOverlappedResult(file, &io, &bytes, TRUE);
                return error;
            }
        }
    }
    return GetOverlappedResult(file, &io, &bytes, FALSE) ? ERROR_SUCCESS : GetLastError();
}

inline DWORD ReadOverlappedBlock(HANDLE source, BYTE* buffer, DWORD length, ULONGLONG position, HANDLE event,
                                 DWORD& bytes, HANDLE cancel, HANDLE connection, ULONGLONG deadline)
{
    OVERLAPPED io{};
    io.Offset = static_cast<DWORD>(position);
    io.OffsetHigh = static_cast<DWORD>(position >> 32);
    io.hEvent = event;
    const BOOL completed = ReadFile(source, buffer, length, nullptr, &io);
    return FinishOverlappedCopyIo(source, io, completed, bytes, cancel, connection, deadline);
}

#ifdef SAM_UAC_COPY_FAULT_TEST
void AfterCopyBlockForTest(HANDLE target, HANDLE connection);
#endif

struct PublicationGate
{
    DWORD (*acquire)(void* context, HANDLE connection, ULONGLONG deadline);
    void* context;
};

struct CopyProgress
{
    DWORD (*advance)(void* context, ULONGLONG bytes, ULONGLONG total);
    void* context;
    ULONGLONG total = 0;

    DWORD Advance(ULONGLONG bytes) const { return bytes ? advance(context, bytes, total) : ERROR_SUCCESS; }
};

inline DWORD CopyData(HANDLE source, HANDLE target, ULONGLONG remaining,
                       HANDLE cancel, HANDLE connection, ULONGLONG deadline, bool overlappedSource = false,
                       ULONGLONG position = 0, const CopyProgress* progress = nullptr)
{
    std::vector<BYTE> buffer(64 * 1024);
    const DWORD bufferSize = static_cast<DWORD>(buffer.size());
    const std::unique_ptr<void, decltype(&CloseHandle)> event(
        overlappedSource ? CreateEventW(nullptr, TRUE, FALSE, nullptr) : nullptr, CloseHandle);
    if (overlappedSource && !event)
        return GetLastError();
    while (remaining)
    {
        if (const DWORD error = CheckCancelled(cancel, connection, deadline))
            return error;
        DWORD read = 0;
        const DWORD requested = remaining < bufferSize ? static_cast<DWORD>(remaining) : bufferSize;
        if (overlappedSource)
        {
            if (DWORD error = ReadOverlappedBlock(source, buffer.data(), requested, position, event.get(),
                                                  read, cancel, connection, deadline))
                return error;
        }
        else if (!ReadFile(source, buffer.data(), requested, &read, nullptr))
            return GetLastError();
        if (!read)
            return ERROR_HANDLE_EOF;
        remaining -= read;
        position += read;

        for (DWORD offset = 0; offset < read;)
        {
            DWORD written = 0;
            if (!WriteFile(target, buffer.data() + offset, read - offset, &written, nullptr))
                return GetLastError();
            if (!written)
                return ERROR_WRITE_FAULT;
            offset += written;
        }
        if (progress)
            if (const DWORD error = progress->Advance(read))
                return error;
#ifdef SAM_UAC_COPY_FAULT_TEST
        AfterCopyBlockForTest(target, connection);
#endif
    }
    return ERROR_SUCCESS;
}

inline DWORD ReadCompression(HANDLE file, USHORT& format)
{
    FILE_COMPRESSION_INFO info{};
    if (!GetFileInformationByHandleEx(file, FileCompressionInfo, &info, sizeof(info)))
        return GetLastError();
    format = info.CompressionFormat;
    return ERROR_SUCCESS;
}

inline DWORD SetCompression(HANDLE file, USHORT format)
{
    DWORD bytes = 0;
    return DeviceIoControl(file, FSCTL_SET_COMPRESSION, &format, sizeof(format), nullptr, 0, &bytes, nullptr)
        ? ERROR_SUCCESS : GetLastError();
}

inline DWORD CopySparseData(HANDLE source, HANDLE target, LONGLONG size,
                            HANDLE cancel, HANDLE connection, ULONGLONG deadline, bool overlappedSource,
                            const CopyProgress* progress = nullptr)
{
    DWORD bytes = 0;
    if (!DeviceIoControl(target, FSCTL_SET_SPARSE, nullptr, 0, nullptr, 0, &bytes, nullptr))
        return GetLastError();
    LARGE_INTEGER eof{};
    eof.QuadPart = size;
    if (!SetFilePointerEx(target, eof, nullptr, FILE_BEGIN) || !SetEndOfFile(target))
        return GetLastError();
    if (!size)
        return ERROR_SUCCESS;

    std::vector<FILE_ALLOCATED_RANGE_BUFFER> ranges(4096);
    const auto capacity = static_cast<DWORD>(ranges.size() * sizeof(ranges[0]));
    const std::unique_ptr<void, decltype(&CloseHandle)> event(
        overlappedSource ? CreateEventW(nullptr, TRUE, FALSE, nullptr) : nullptr, CloseHandle);
    if (overlappedSource && !event)
        return GetLastError();

    LONGLONG previousEnd = 0;
    while (previousEnd < size)
    {
        if (const DWORD error = CheckCancelled(cancel, connection, deadline))
            return error;
        const LONGLONG queryStart = previousEnd;
        FILE_ALLOCATED_RANGE_BUFFER request{};
        request.FileOffset.QuadPart = queryStart;
        request.Length.QuadPart = size - queryStart;
        bytes = 0;
        OVERLAPPED io{};
        io.hEvent = event.get();
        const BOOL completed = DeviceIoControl(source, FSCTL_QUERY_ALLOCATED_RANGES, &request, sizeof(request),
                                               ranges.data(), capacity, &bytes, overlappedSource ? &io : nullptr);
        const DWORD result = overlappedSource
            ? FinishOverlappedCopyIo(source, io, completed, bytes, cancel, connection, deadline)
            : completed ? ERROR_SUCCESS : GetLastError();
        if (result != ERROR_SUCCESS && result != ERROR_MORE_DATA)
            return result;
        if (bytes > capacity || bytes % sizeof(ranges[0]))
            return ERROR_INVALID_DATA;

        for (size_t index = 0; index < bytes / sizeof(ranges[0]); ++index)
        {
            const auto& range = ranges[index];
            const LONGLONG offset = range.FileOffset.QuadPart;
            if (offset < 0 || offset >= size || range.Length.QuadPart <= 0)
                return ERROR_INVALID_DATA;
            // NTFS may round the query start down. Ignore any prefix we copied
            // on the previous page, but reject unordered ranges within a page.
            const LONGLONG start = (std::max)(offset, queryStart);
            const LONGLONG end = offset + (std::min)(range.Length.QuadPart, size - offset);
            if (end <= queryStart && index == 0)
                continue;
            if (start < previousEnd || end <= start)
                return ERROR_INVALID_DATA;
            LARGE_INTEGER position{};
            position.QuadPart = start;
            if ((!overlappedSource && !SetFilePointerEx(source, position, nullptr, FILE_BEGIN)) ||
                !SetFilePointerEx(target, position, nullptr, FILE_BEGIN))
                return GetLastError();
            if (progress)
                if (const DWORD error = progress->Advance(start - previousEnd))
                    return error;
            if (const DWORD error = CopyData(source, target, end - start, cancel, connection, deadline, overlappedSource, start, progress))
                return error;
            previousEnd = end;
        }
        if (result == ERROR_SUCCESS)
            break;
        if (previousEnd <= queryStart)
            return ERROR_INVALID_DATA;
    }
    return progress ? progress->Advance(size - previousEnd) : ERROR_SUCCESS;
}

struct DataStream
{
    std::wstring suffix;
    ULONGLONG size;

    bool operator==(const DataStream& other) const { return suffix == other.suffix && size == other.size; }
};

inline bool IsNamedDataStream(std::wstring_view suffix)
{
    constexpr std::wstring_view type = L":$DATA";
    return suffix.size() > type.size() + 1 && suffix.front() == L':' &&
           suffix.substr(suffix.size() - type.size()) == type &&
           UacDirectoryLeaf::IsComponent(suffix.substr(1, suffix.size() - 1 - type.size()));
}

// Validate the NTFS stream inventory and its total byte budget before the
// broker opens named streams from the approved source.
inline DWORD ReadDataStreams(HANDLE file, std::vector<DataStream>& streams, ULONGLONG maxBytes = Uac::maxBoundedCopyBytes)
{
    constexpr size_t maxStreams = 64;
    constexpr size_t headerSize = offsetof(FILE_STREAM_INFO, StreamName);
    std::vector<ULONGLONG> buffer(64 * 1024 / sizeof(ULONGLONG));
    const auto bytes = buffer.size() * sizeof(ULONGLONG);
    if (!GetFileInformationByHandleEx(file, FileStreamInfo, buffer.data(), static_cast<DWORD>(bytes)))
        return GetLastError();

    streams.clear();
    ULONGLONG total = 0;
    bool mainFound = false;
    for (size_t offset = 0; ; )
    {
        if (bytes - offset < headerSize || streams.size() == maxStreams)
            return ERROR_NOT_SUPPORTED;
        const auto& entry = *reinterpret_cast<const FILE_STREAM_INFO*>(reinterpret_cast<const BYTE*>(buffer.data()) + offset);
        const size_t next = entry.NextEntryOffset;
        const size_t available = next ? next : bytes - offset;
        if ((next && (next % alignof(ULONGLONG) || next > bytes - offset)) || available < headerSize ||
            entry.StreamNameLength % sizeof(wchar_t) || entry.StreamNameLength > available - headerSize ||
            entry.StreamSize.QuadPart < 0)
            return ERROR_INVALID_DATA;

        const auto size = static_cast<ULONGLONG>(entry.StreamSize.QuadPart);
        if (size > maxBytes - total)
            return ERROR_FILE_TOO_LARGE;
        total += size;
        const std::wstring_view suffix(entry.StreamName, entry.StreamNameLength / sizeof(wchar_t));
        if (suffix == L"::$DATA")
        {
            if (mainFound)
                return ERROR_INVALID_DATA;
            mainFound = true;
        }
        else if (!IsNamedDataStream(suffix))
            return ERROR_NOT_SUPPORTED;
        streams.push_back({std::wstring(suffix), size});
        if (!next)
            break;
        offset += next;
    }
    std::sort(streams.begin(), streams.end(), [](const DataStream& a, const DataStream& b) { return a.suffix < b.suffix; });
    return mainFound ? ERROR_SUCCESS : ERROR_INVALID_DATA;
}

using StreamHandle = std::unique_ptr<void, decltype(&CloseHandle)>;

inline DWORD OpenDataStream(HANDLE parent, std::wstring_view leaf, const DataStream& stream, const FILE_ID_INFO& identity,
                            bool create, StreamHandle& opened, bool preserveStorage = false, bool shareDelete = false,
                            bool nativeAttributes = false)
{
    // The suffix came from FileStreamInfo and contains one validated component.
    // The base name is pinned by the caller. Open relative to its verified parent.
    const auto name = std::wstring(leaf) + stream.suffix;
    HANDLE raw = nullptr;
    const ACCESS_MASK access = create ? FILE_WRITE_DATA | (preserveStorage ? FILE_READ_DATA : 0) : FILE_READ_DATA;
    const ULONG sharing = create ? FILE_SHARE_DELETE : FILE_SHARE_READ | (shareDelete ? FILE_SHARE_DELETE : 0);
    DWORD error = UacRenameLeaf::Detail::OpenFile(parent, name, raw, access, sharing,
                                                 create ? FILE_CREATE : FILE_OPEN, 0);
    if (error)
        return error;
    opened.reset(raw);
    FILE_ID_INFO actual{};
    FILE_BASIC_INFO basic{};
    LARGE_INTEGER size{};
    if (!GetFileInformationByHandleEx(raw, FileIdInfo, &actual, sizeof(actual)) ||
        !GetFileInformationByHandleEx(raw, FileBasicInfo, &basic, sizeof(basic)) || !GetFileSizeEx(raw, &size))
        return GetLastError();
    if (!UacRenameLeaf::Detail::SameSource(actual, identity) ||
        size.QuadPart < 0 || static_cast<ULONGLONG>(size.QuadPart) != (create ? 0 : stream.size))
        return ERROR_FILE_INVALID;
    const DWORD attributes = basic.FileAttributes;
    const bool supported = nativeAttributes
        ? Uac::IsNativePlainCopyFile(attributes) || (preserveStorage &&
            (Uac::IsNativeDefaultCopyFile(attributes) || Uac::IsNativeCompressedCopyFile(attributes)))
        : Uac::IsPlainCopyFile(attributes) || (preserveStorage &&
            (Uac::IsDefaultCopyFile(attributes) || Uac::IsCompressedCopyFile(attributes)));
    return supported ? ERROR_SUCCESS : ERROR_NOT_SUPPORTED;
}

class CopySecuritySnapshot
{
public:
    DWORD Read(HANDLE file)
    {
        // This copy path copies discretionary access only. Refuse explicit security
        // policy that could constrain access beyond the DACL.
        PSECURITY_DESCRIPTOR rawPolicy = nullptr;
        PACL policy = nullptr;
        constexpr SECURITY_INFORMATION policyInfo = LABEL_SECURITY_INFORMATION | ATTRIBUTE_SECURITY_INFORMATION |
                                                    SCOPE_SECURITY_INFORMATION;
        const DWORD policyError = GetSecurityInfo(file, SE_FILE_OBJECT, policyInfo,
                                                  nullptr, nullptr, nullptr, &policy, &rawPolicy);
        const std::unique_ptr<void, decltype(&LocalFree)> policyDescriptor(rawPolicy, LocalFree);
        if (policyError)
            return policyError;
        if (policy && policy->AceCount)
            return ERROR_NOT_SUPPORTED;

        PSECURITY_DESCRIPTOR raw = nullptr;
        constexpr SECURITY_INFORMATION info = OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION;
        const DWORD error = GetSecurityInfo(file, SE_FILE_OBJECT, info, &owner, &group, &dacl, nullptr, &raw);
        descriptor.reset(raw);
        if (error)
            return error;
        SECURITY_DESCRIPTOR_CONTROL control{};
        DWORD revision = 0;
        if (!GetSecurityDescriptorControl(raw, &control, &revision))
            return GetLastError();
        if (!owner || !group || !dacl || !(control & SE_DACL_PROTECTED) || !IsValidAcl(dacl))
            return ERROR_NOT_SUPPORTED;
        if (!GetAclInformation(dacl, &size, sizeof(size), AclSizeInformation))
            return GetLastError();
        if (size.AclBytesInUse < sizeof(ACL) || size.AclBytesInUse > dacl->AclSize)
            return ERROR_INVALID_ACL;
        for (DWORD index = 0; index < size.AceCount; ++index)
        {
            void* ace = nullptr;
            if (!GetAce(dacl, index, &ace))
                return GetLastError();
            if (static_cast<const ACE_HEADER*>(ace)->AceFlags & INHERITED_ACE)
                return ERROR_NOT_SUPPORTED;
        }
        return ERROR_SUCCESS;
    }

    PSECURITY_DESCRIPTOR Descriptor() const { return descriptor.get(); }

    DWORD Verify(HANDLE file) const
    {
        CopySecuritySnapshot current;
        if (const DWORD error = current.Read(file))
            return error;
        if (!EqualSid(owner, current.owner) || !EqualSid(group, current.group) ||
            dacl->AclRevision != current.dacl->AclRevision || size.AceCount != current.size.AceCount ||
            size.AclBytesInUse != current.size.AclBytesInUse ||
            std::memcmp(dacl + 1, current.dacl + 1, size.AclBytesInUse - sizeof(ACL)) != 0)
            return ERROR_FILE_INVALID;
        return ERROR_SUCCESS;
    }

private:
    std::unique_ptr<void, decltype(&LocalFree)> descriptor{nullptr, LocalFree};
    PSID owner = nullptr;
    PSID group = nullptr;
    PACL dacl = nullptr;
    ACL_SIZE_INFORMATION size{};
};

struct CopySourceLocation
{
    HANDLE parent;
    std::wstring_view leaf;
    const FILE_ID_INFO& identity;
    StageVerifier verifyStage;
    const std::vector<HANDLE>* lockedInputs = nullptr;
    const std::vector<DataStream>* lockedInventory = nullptr;
};

// Copy the verified source's default and named streams into the protected
// overwrite stage, then confirm that both inventories still match.
inline DWORD CopyOverwriteStreams(HANDLE source, const CopySourceLocation& location, HANDLE parent,
                                  std::wstring_view stageLeaf, HANDLE stage, ULONGLONG expectedSize,
                                  HANDLE connection, ULONGLONG deadline, const CopyProgress* progress = nullptr)
{
    std::vector<DataStream> inventory;
    DWORD error = ReadDataStreams(source, inventory, Uac::maxNativeCopyBytes);
    if (error)
        return error;
    const bool named = inventory.size() > 1;
    if (named && (!location.verifyStage || !location.verifyStage(stage, false)))
        return ERROR_ACCESS_DENIED;

    std::vector<StreamHandle> inputs;
    for (const auto& stream : inventory)
    {
        if (stream.suffix == L"::$DATA")
        {
            if (stream.size != expectedSize)
                return ERROR_FILE_INVALID;
            continue;
        }
        StreamHandle input(nullptr, CloseHandle);
        if ((error = OpenDataStream(location.parent, location.leaf, stream, location.identity, false, input, false, false, true)))
            return error;
        inputs.push_back(std::move(input));
    }

    if ((error = CopyData(source, stage, expectedSize, nullptr, connection, deadline, false, 0, progress)))
        return error;
    FILE_ID_INFO targetId{};
    if (named && !GetFileInformationByHandleEx(stage, FileIdInfo, &targetId, sizeof(targetId)))
        return GetLastError();
    size_t index = 0;
    std::vector<StreamHandle> outputs;
    for (const auto& stream : inventory)
    {
        if (stream.suffix == L"::$DATA")
            continue;
        StreamHandle output(nullptr, CloseHandle);
        if ((error = OpenDataStream(parent, stageLeaf, stream, targetId, true, output)) ||
            (error = CopyData(inputs[index++].get(), output.get(), stream.size, nullptr, connection, deadline, false, 0, progress)))
            return error;
        if (!FlushFileBuffers(output.get()))
            return GetLastError();
        outputs.push_back(std::move(output));
    }

    std::vector<DataStream> current;
    if ((error = ReadDataStreams(source, current, Uac::maxNativeCopyBytes)) || current != inventory ||
        (error = ReadDataStreams(stage, current, Uac::maxNativeCopyBytes)) || current != inventory)
        return error ? error : ERROR_FILE_INVALID;
    return ERROR_SUCCESS;
}

// The brokered copy path stages data under a verified parent before publishing
// it; move callers may retain the staged handle for their own publication step.
inline DWORD CopyOpenedFile(HANDLE source, HANDLE targetParent, std::wstring_view targetName,
                            HANDLE cancel, HANDLE connection, ULONGLONG deadline, ULONGLONG expectedSize,
                            FILE_BASIC_INFO& basic, FILE_ID_INFO* created = nullptr,
                            const UacCopyTree::Detail::StageProtection* protection = nullptr,
                            StreamPolicy policy = StreamPolicy::RequireDefault,
                            const CopySourceLocation* location = nullptr, bool preserveCompression = false,
                            const CopySecuritySnapshot* copySecurity = nullptr,
                            StreamHandle* moveTarget = nullptr, DWORD moveAttributes = 0,
                            const CopyProgress* progress = nullptr, const PublicationGate* gate = nullptr,
                            bool pendingPublication = false, PSECURITY_DESCRIPTOR destinationSecurity = nullptr,
                            bool destinationAudit = true, bool flushBeforePublish = true)
{
    if ((pendingPublication && !moveTarget) ||
        (!destinationAudit && (!pendingPublication || !destinationSecurity)) ||
        (destinationSecurity && (!pendingPublication || !moveTarget || copySecurity || protection)))
        return ERROR_INVALID_PARAMETER;
    if (moveTarget && (*moveTarget || policy == StreamPolicy::IgnoreNamed || copySecurity ||
        (policy == StreamPolicy::PreserveNamed && (!location || !location->lockedInputs || !location->lockedInventory))))
        return ERROR_INVALID_PARAMETER;
    if (copySecurity && !location)
        return ERROR_INVALID_PARAMETER;
    if ((preserveCompression || copySecurity) && policy == StreamPolicy::IgnoreNamed)
        return ERROR_INVALID_PARAMETER;
    DWORD allowedAttributes = Uac::nativeCopyAttributes;
    if (preserveCompression)
        allowedAttributes = Uac::nativeCompressedCopyAttributes;
    else if (moveTarget)
        allowedAttributes = Uac::crossVolumeMoveAttributes;
    else if (location && policy == StreamPolicy::PreserveNamed)
        allowedAttributes |= FILE_ATTRIBUTE_SPARSE_FILE;
    DWORD error = ReadPlainMetadata(source, basic, false, policy, allowedAttributes);
    if (error)
        return error;
    const DWORD expectedAttributes = moveAttributes ? moveAttributes : basic.FileAttributes;
    if (moveAttributes && (!moveTarget ||
        ((expectedAttributes ^ basic.FileAttributes) & ~(FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_NORMAL))))
        return ERROR_FILE_INVALID;
    USHORT format = COMPRESSION_FORMAT_NONE;
    if (preserveCompression)
    {
        if (!Uac::IsNativeCompressedCopyFile(basic.FileAttributes))
            return ERROR_NOT_SUPPORTED;
        if ((error = ReadCompression(source, format)) != ERROR_SUCCESS)
            return error;
        if (format != COMPRESSION_FORMAT_LZNT1)
            return ERROR_NOT_SUPPORTED;
    }
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(source, &size))
        return GetLastError();
    const ULONGLONG maxBytes = moveTarget ? Uac::maxCrossVolumeMoveBytes : Uac::maxNativeCopyBytes;
    if (size.QuadPart < 0 || static_cast<ULONGLONG>(size.QuadPart) > maxBytes)
        return ERROR_FILE_TOO_LARGE;
    if (expectedSize != MAXULONGLONG && static_cast<ULONGLONG>(size.QuadPart) != expectedSize)
        return ERROR_FILE_INVALID;

    const bool sparse = (basic.FileAttributes & FILE_ATTRIBUTE_SPARSE_FILE) != 0;
    const bool preserveStreamStorage = sparse || preserveCompression || moveTarget != nullptr;
    std::vector<DataStream> streams;
    std::vector<HANDLE> inputs;
    std::vector<StreamHandle> openedInputs, outputs;
    if (policy == StreamPolicy::PreserveNamed)
    {
        if (!location)
            return ERROR_INVALID_PARAMETER;
        if ((error = ReadDataStreams(source, streams, maxBytes)) != ERROR_SUCCESS)
            return error;
        if (location->lockedInventory && streams != *location->lockedInventory)
            return ERROR_FILE_INVALID;
        for (const auto& stream : streams)
        {
            if (stream.suffix == L"::$DATA")
            {
                if (stream.size != static_cast<ULONGLONG>(size.QuadPart))
                    return ERROR_FILE_INVALID;
                continue;
            }
            if (location->lockedInputs)
            {
                if (inputs.size() >= location->lockedInputs->size())
                    return ERROR_FILE_INVALID;
                inputs.push_back((*location->lockedInputs)[inputs.size()]);
            }
            else
            {
                StreamHandle input(nullptr, CloseHandle);
                error = OpenDataStream(location->parent, location->leaf, stream, location->identity, false, input, true, false, true);
                if (error)
                    return error;
                inputs.push_back(input.get());
                openedInputs.push_back(std::move(input));
            }
        }
        if (location->lockedInputs && inputs.size() != location->lockedInputs->size())
            return ERROR_FILE_INVALID;
    }

    std::wstring stageName;
    HANDLE rawTarget = nullptr;
    PSECURITY_DESCRIPTOR stageDescriptor = protection ? protection->File() : nullptr;
    if (copySecurity)
        stageDescriptor = copySecurity->Descriptor();
    if (destinationSecurity)
        stageDescriptor = destinationSecurity;
    if ((error = StageFile(targetParent, rawTarget, stageName, !inputs.empty(),
                           stageDescriptor, preserveCompression || moveTarget, destinationSecurity && destinationAudit)) != ERROR_SUCCESS)
        return error;
    StreamHandle target(rawTarget, CloseHandle);
    if (protection && (error = protection->Check(target.get(), false)) != ERROR_SUCCESS)
        return error;
    if ((copySecurity || !inputs.empty()) && (!location->verifyStage || !location->verifyStage(target.get(), false)))
        return ERROR_ACCESS_DENIED;
    if (copySecurity && (error = copySecurity->Verify(target.get())) != ERROR_SUCCESS)
        return error;
    FILE_BASIC_INFO targetBasic{};
    if (!GetFileInformationByHandleEx(target.get(), FileBasicInfo, &targetBasic, sizeof(targetBasic)))
        return GetLastError();
    if (targetBasic.FileAttributes & FILE_ATTRIBUTE_ENCRYPTED)
        return ERROR_FILE_ENCRYPTED;
    if (!Uac::IsPlainCopyFile(targetBasic.FileAttributes) &&
        !(preserveCompression && Uac::IsCompressedCopyFile(targetBasic.FileAttributes)))
        return ERROR_NOT_SUPPORTED;
    if (preserveCompression && (error = SetCompression(target.get(), format)) != ERROR_SUCCESS)
        return error;
    error = sparse ? CopySparseData(source, target.get(), size.QuadPart, cancel, connection, deadline, moveTarget != nullptr, progress)
                   : CopyData(source, target.get(), size.QuadPart, cancel, connection, deadline, moveTarget != nullptr, 0, progress);
    if (error)
        return error;

    if (!inputs.empty())
    {
        FILE_ID_INFO targetId{};
        if (!GetFileInformationByHandleEx(target.get(), FileIdInfo, &targetId, sizeof(targetId)))
            return GetLastError();
        for (const auto& stream : streams)
        {
            if (stream.suffix == L"::$DATA")
                continue;
            const HANDLE input = inputs[outputs.size()];
            FILE_BASIC_INFO streamBasic{};
            if (!GetFileInformationByHandleEx(input, FileBasicInfo, &streamBasic, sizeof(streamBasic)))
                return GetLastError();
            const bool sparseStream = (streamBasic.FileAttributes & FILE_ATTRIBUTE_SPARSE_FILE) != 0;
            if (!preserveStreamStorage && !Uac::IsNativeDefaultCopyFile(streamBasic.FileAttributes))
                return ERROR_NOT_SUPPORTED;
            const bool verifyStorage = preserveStreamStorage || sparseStream;
            StreamHandle output(nullptr, CloseHandle);
            error = OpenDataStream(targetParent, stageName, stream, targetId, true, output, verifyStorage);
            if (error)
                return error;
            USHORT sourceFormat = COMPRESSION_FORMAT_NONE;
            if (verifyStorage)
            {
                USHORT targetFormat = COMPRESSION_FORMAT_NONE;
                if ((error = ReadCompression(input, sourceFormat)) != ERROR_SUCCESS ||
                    (error = ReadCompression(output.get(), targetFormat)) != ERROR_SUCCESS)
                    return error;
                if (sourceFormat != COMPRESSION_FORMAT_NONE && (sparseStream || sourceFormat != COMPRESSION_FORMAT_LZNT1))
                    return ERROR_NOT_SUPPORTED;
                if (targetFormat != sourceFormat && (error = SetCompression(output.get(), sourceFormat)) != ERROR_SUCCESS)
                    return error;
            }
            error = sparseStream ? CopySparseData(input, output.get(), static_cast<LONGLONG>(stream.size),
                                                   cancel, connection, deadline, moveTarget != nullptr, progress)
                                 : CopyData(input, output.get(), stream.size, cancel, connection, deadline, moveTarget != nullptr, 0, progress);
            if (!error && !GetFileInformationByHandleEx(output.get(), FileBasicInfo, &streamBasic, sizeof(streamBasic)))
                return GetLastError();
            if (!error && ((streamBasic.FileAttributes & FILE_ATTRIBUTE_SPARSE_FILE) != 0) != sparseStream)
                return ERROR_FILE_INVALID;
            if (error)
                return error;
            if ((flushBeforePublish || verifyStorage) && !FlushFileBuffers(output.get()))
                return GetLastError();
            if (verifyStorage)
            {
                USHORT actualFormat = COMPRESSION_FORMAT_NONE;
                if ((error = ReadCompression(output.get(), actualFormat)) != ERROR_SUCCESS)
                    return error;
                if (actualFormat != sourceFormat)
                    return ERROR_FILE_INVALID;
            }
            outputs.push_back(std::move(output));
        }
    }

    FILE_BASIC_INFO current{};
    if ((error = ReadPlainMetadata(source, current, false, policy, allowedAttributes)) != ERROR_SUCCESS)
        return error;
    if (!SameBasicMetadata(basic, current))
        return ERROR_FILE_INVALID;

    // Follow the ordinary copy behavior when the exact-attribute option is off.
    targetBasic = basic;
    targetBasic.ChangeTime.QuadPart = 0;
    targetBasic.FileAttributes = (preserveCompression || moveAttributes)
                                    ? expectedAttributes & ~FILE_ATTRIBUTE_COMPRESSED
                                    : CopiedAttributes(basic.FileAttributes);
    if (!targetBasic.FileAttributes)
        targetBasic.FileAttributes = FILE_ATTRIBUTE_NORMAL;
    if (targetBasic.FileAttributes & FILE_ATTRIBUTE_READONLY)
    {
        // Arm exact-handle cleanup before setting ReadOnly. This must remain
        // effective if the process dies, not only while C++ destructors run.
        FILE_DISPOSITION_INFO_EX rollback{FILE_DISPOSITION_FLAG_DELETE | FILE_DISPOSITION_FLAG_ON_CLOSE |
                                          FILE_DISPOSITION_FLAG_IGNORE_READONLY_ATTRIBUTE};
        if (!SetFileInformationByHandle(target.get(), FileDispositionInfoEx, &rollback, sizeof(rollback)))
            return GetLastError();
    }
    if (!SetFileInformationByHandle(target.get(), FileBasicInfo, &targetBasic, sizeof(targetBasic)))
        return GetLastError();
    // Ordinary source-retaining copies need no disk wait. Flush the default
    // stream before verifying its compression or sparse allocation.
    if ((flushBeforePublish || preserveCompression || sparse) && !FlushFileBuffers(target.get()))
        return GetLastError();
    if (sparse)
    {
        FILE_BASIC_INFO actual{};
        if (!GetFileInformationByHandleEx(target.get(), FileBasicInfo, &actual, sizeof(actual)))
            return GetLastError();
        if (!(actual.FileAttributes & FILE_ATTRIBUTE_SPARSE_FILE))
            return ERROR_FILE_INVALID;
    }
    if (preserveCompression)
    {
        USHORT actualFormat = COMPRESSION_FORMAT_NONE;
        if ((error = ReadCompression(target.get(), actualFormat)) != ERROR_SUCCESS)
            return error;
        if (actualFormat != format)
            return ERROR_FILE_INVALID;
        if ((error = CheckPlainStreamsAndEa(target.get(), false, policy)) != ERROR_SUCCESS)
            return error;
    }
    if (created && !GetFileInformationByHandleEx(target.get(), FileIdInfo, created, sizeof(*created)))
        return GetLastError();
    if (policy == StreamPolicy::PreserveNamed)
    {
        std::vector<DataStream> currentStreams;
        if ((error = ReadDataStreams(source, currentStreams, maxBytes)) != ERROR_SUCCESS || currentStreams != streams)
            return error ? error : ERROR_FILE_INVALID;
        if ((error = ReadDataStreams(target.get(), currentStreams, maxBytes)) != ERROR_SUCCESS || currentStreams != streams)
            return error ? error : ERROR_FILE_INVALID;
    }
    if (copySecurity)
    {
        if ((error = copySecurity->Verify(source)) != ERROR_SUCCESS ||
            (error = copySecurity->Verify(target.get())) != ERROR_SUCCESS ||
            (error = CheckPlainStreamsAndEa(target.get(), false, policy)) != ERROR_SUCCESS)
            return error;
    }
    if ((error = CheckCancelled(cancel, connection, deadline)) != ERROR_SUCCESS)
        return error;
    if (gate && (error = gate->acquire(gate->context, connection, deadline)) != ERROR_SUCCESS)
        return error;
    if ((error = UacRenameLeaf::Detail::NativeRename(target.get(), targetParent, targetName)) != ERROR_SUCCESS)
        return error;

    if (preserveCompression || moveAttributes)
    {
        // NTFS can set Archive during rename. The exclusive handle still owns the
        // delete-on-close file, so a failure here discards the incomplete result.
        FILE_BASIC_INFO actual{};
        if (!SetFileInformationByHandle(target.get(), FileBasicInfo, &targetBasic, sizeof(targetBasic)) ||
            !GetFileInformationByHandleEx(target.get(), FileBasicInfo, &actual, sizeof(actual)) ||
            !FlushFileBuffers(target.get()))
            return GetLastError();
        if (actual.FileAttributes != expectedAttributes)
            return ERROR_FILE_INVALID;
    }

    if (copySecurity && (error = copySecurity->Verify(target.get())) != ERROR_SUCCESS)
        return error;

    // A failure or process exit before the commit discards the staged file.
    if (moveTarget && !FlushFileBuffers(target.get()))
        return GetLastError();
    if (!pendingPublication)
    {
        FILE_DISPOSITION_INFO_EX commit{FILE_DISPOSITION_FLAG_ON_CLOSE};
        if (!SetFileInformationByHandle(target.get(), FileDispositionInfoEx, &commit, sizeof(commit)))
            return GetLastError();
    }
    if (moveTarget)
        *moveTarget = std::move(target);
    return ERROR_SUCCESS;
}
}

// Publish already decoded, verified host bytes into a new regular file.
inline DWORD PublishZipEntry(HANDLE parent, const UacDirectoryLeaf::ParentIdentity& expected,
                             std::wstring_view name, const BYTE* bytes, DWORD count, FILETIME modified,
                             HANDLE connection = nullptr, ULONGLONG deadline = MAXULONGLONG)
{
    if (!UacDirectoryLeaf::IsComponent(name) || count > Uac::maxBoundedCopyBytes)
        return ERROR_INVALID_PARAMETER;
    UacDirectoryLeaf::ParentIdentity actual;
    DWORD error = UacDirectoryLeaf::ReadParentIdentity(parent, actual);
    if (error)
        return error;
    if (!UacDirectoryLeaf::SameParent(expected, actual))
        return ERROR_FILE_INVALID;
    if ((error = Detail::CheckCancelled(nullptr, connection, deadline)) != ERROR_SUCCESS)
        return error;

    HANDLE raw = nullptr;
    std::wstring stageName;
    if ((error = Detail::StageFile(parent, raw, stageName, false)) != ERROR_SUCCESS)
        return error;
    const std::unique_ptr<void, decltype(&CloseHandle)> stage(raw, CloseHandle);
    FILE_BASIC_INFO basic{};
    if (!GetFileInformationByHandleEx(stage.get(), FileBasicInfo, &basic, sizeof(basic)))
        return GetLastError();
    if (basic.FileAttributes & FILE_ATTRIBUTE_ENCRYPTED)
        return ERROR_FILE_ENCRYPTED;
    if (!Uac::IsPlainCopyFile(basic.FileAttributes))
        return ERROR_NOT_SUPPORTED;
    DWORD written = 0;
    if (count && !WriteFile(stage.get(), bytes, count, &written, nullptr))
        return GetLastError();
    if (written != count)
        return ERROR_WRITE_FAULT;
    if (!SetFileTime(stage.get(), nullptr, nullptr, &modified) || !FlushFileBuffers(stage.get()))
        return GetLastError();
    if ((error = Detail::CheckCancelled(nullptr, connection, deadline)) != ERROR_SUCCESS)
        return error;
    if ((error = UacRenameLeaf::Detail::NativeRename(stage.get(), parent, name)) != ERROR_SUCCESS)
        return error;

    FILE_DISPOSITION_INFO_EX commit{FILE_DISPOSITION_FLAG_ON_CLOSE};
    return SetFileInformationByHandle(stage.get(), FileDispositionInfoEx, &commit, sizeof(commit))
        ? ERROR_SUCCESS : GetLastError();
}

// Copies the unnamed stream, supported basic metadata and the selected named
// streams. The new file inherits destination security unless an explicit descriptor is requested.
// The source is kept and the final name cannot replace an existing entry.
inline DWORD CopyVerifiedFile(HANDLE sourceParent, const UacDirectoryLeaf::ParentIdentity& expectedSourceParent,
                              const FILE_ID_INFO& expectedSource, std::wstring_view sourceName,
                              HANDLE targetParent, const UacDirectoryLeaf::ParentIdentity& expectedTargetParent,
                              std::wstring_view targetName, HANDLE cancel = nullptr,
                              HANDLE connection = nullptr, ULONGLONG deadline = MAXULONGLONG,
                              ULONGLONG expectedSize = MAXULONGLONG,
                              StreamPolicy policy = StreamPolicy::RequireDefault,
                              StageVerifier verifyStage = nullptr, bool preserveCompression = false, bool preserveSecurity = false,
                              const Detail::CopyProgress* progress = nullptr, const Detail::PublicationGate* gate = nullptr)
{
    using namespace UacDirectoryLeaf;
    if (!IsComponent(sourceName) || !IsComponent(targetName))
        return ERROR_INVALID_NAME;

    ParentIdentity actualSourceParent;
    DWORD error = ReadParentIdentity(sourceParent, actualSourceParent);
    if (error)
        return error;
    ParentIdentity actualTargetParent;
    error = ReadParentIdentity(targetParent, actualTargetParent);
    if (error)
        return error;
    if (!SameParent(actualSourceParent, expectedSourceParent) ||
        !SameParent(actualTargetParent, expectedTargetParent) ||
        expectedSource.VolumeSerialNumber != actualSourceParent.file.VolumeSerialNumber)
        return ERROR_FILE_INVALID;

    if ((error = Detail::CheckCancelled(cancel, connection, deadline)) != ERROR_SUCCESS)
        return error;

    if (preserveSecurity && (policy == StreamPolicy::IgnoreNamed || !verifyStage))
        return ERROR_INVALID_PARAMETER;
    HANDLE rawSource = nullptr;
    const ACCESS_MASK sourceAccess = FILE_READ_DATA | FILE_READ_EA | (preserveSecurity ? READ_CONTROL : 0);
    error = UacRenameLeaf::Detail::OpenSource(sourceParent, sourceName, rawSource, sourceAccess, FILE_SHARE_READ);
    if (error)
        return error;
    const std::unique_ptr<void, decltype(&CloseHandle)> source(rawSource, CloseHandle);
    FILE_ID_INFO actualSource{};
    if ((error = UacRenameLeaf::Detail::ReadSourceIdentity(source.get(), actualSource)) != ERROR_SUCCESS)
        return error;
    if (!UacRenameLeaf::Detail::SameSource(actualSource, expectedSource))
        return ERROR_FILE_INVALID;
    Detail::CopySecuritySnapshot security;
    if (preserveSecurity)
    {
        if (!verifyStage(source.get(), false))
            return ERROR_ACCESS_DENIED;
        if ((error = security.Read(source.get())) != ERROR_SUCCESS)
            return error;
    }
    FILE_BASIC_INFO basic{};
    const Detail::CopySourceLocation location{sourceParent, sourceName, actualSource, verifyStage};
    return Detail::CopyOpenedFile(source.get(), targetParent, targetName, cancel, connection, deadline,
                                  expectedSize, basic, nullptr, nullptr, policy, &location, preserveCompression, preserveSecurity ? &security : nullptr,
                                  nullptr, 0, progress, gate, false, nullptr, true, /* flushBeforePublish */ false);
}
}
