// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Name shared UAC operations by their current role. | Avoid historical pilot terminology without changing behavior. | | GPT-6 |
// | 2026-11-15 | Explain protected EFS copy. | Describe the verified encrypted transfer boundary. | #731 | GPT-6 |
// | 2026-11-09 | Forward the EFS publication gate. | Share the overwrite interlock without adding it to raw export and import. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Publish encrypted import progress. | Use the exported raw buffer size without estimating plaintext work. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Preserve and verify EFS alternate data streams. | Keep the source stream inventory consistent through encrypted export and publication. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Pass the audit verification mode to publication. | Enforce full destination checks for elevated copies. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Connect EFS Raw, staging and publication. | Copy the verified encrypted object with no plaintext fallback. | | GPT-6.1 Sol (Codex) |
#pragma once

#include "efspublish.h"
#include "efsraw.h"

namespace UacEfsWorkspace
{
// Keep EFS data encrypted: verify both parents and the source, export through
// a private alias, then import and publish only the verified encrypted payload.
inline DWORD CopyVerifiedFile(HANDLE sourceParent, const UacDirectoryLeaf::ParentIdentity& expectedSourceParent,
                              const FILE_ID_INFO& expectedSource, std::wstring_view sourceLeaf,
                              HANDLE target, const UacDirectoryLeaf::ParentIdentity& expectedTarget,
                              std::wstring_view targetLeaf, ULONGLONG size,
                              HANDLE privateParent, const FILE_ID_INFO& privateId, HANDLE journal,
                              PSECURITY_DESCRIPTOR security, HANDLE connection, ULONGLONG deadline, bool readAudit = false,
                              const UacCopyLeaf::Detail::CopyProgress* progress = nullptr,
                              const UacCopyLeaf::Detail::PublicationGate* gate = nullptr)
{
    using namespace Detail;
    if (!UacDirectoryLeaf::IsComponent(sourceLeaf) || !UacDirectoryLeaf::IsComponent(targetLeaf))
        return ERROR_INVALID_NAME;
    if (size > Uac::maxBoundedCopyBytes)
        return ERROR_FILE_TOO_LARGE;
    if (expectedSource.VolumeSerialNumber != privateId.VolumeSerialNumber ||
        expectedTarget.file.VolumeSerialNumber != privateId.VolumeSerialNumber)
        return ERROR_NOT_SAME_DEVICE;
    DWORD error = UacRenameLeaf::Detail::CheckTransferConnection(connection, deadline);
    if (error)
        return error;
    UacDirectoryLeaf::ParentIdentity actual;
    if ((error = UacDirectoryLeaf::ReadParentIdentity(sourceParent, actual)) != ERROR_SUCCESS)
        return error;
    if (!UacDirectoryLeaf::SameParent(actual, expectedSourceParent))
        return ERROR_FILE_INVALID;
    if ((error = UacDirectoryLeaf::ReadParentIdentity(target, actual)) != ERROR_SUCCESS)
        return error;
    if (!UacDirectoryLeaf::SameParent(actual, expectedTarget))
        return ERROR_FILE_INVALID;

    Workspace workspace;
    auto copy = [&]() -> DWORD {
        HANDLE raw = nullptr;
        // Keep a metadata handle while opening the raw export on the private alias.
        // The raw export must still be able to open the verified private alias.
        error = UacRenameLeaf::Detail::OpenSource(sourceParent, sourceLeaf, raw, FILE_READ_EA, FILE_SHARE_READ);
        if (error)
            return error;
        const Handle source(raw, CloseHandle);
        if ((error = CheckFile(source.get(), expectedSource, false)) != ERROR_SUCCESS)
            return error;
        LARGE_INTEGER bytes{};
        if (!GetFileSizeEx(source.get(), &bytes))
            return GetLastError();
        if (bytes.QuadPart < 0 || static_cast<ULONGLONG>(bytes.QuadPart) != size)
            return ERROR_FILE_INVALID;

        if ((error = workspace.Create(privateParent, privateId, journal, source.get(), expectedSource, security)) != ERROR_SUCCESS ||
            (error = workspace.CreatePayload(security)) != ERROR_SUCCESS)
            return error;

        constexpr DWORD pathFlags = VOLUME_NAME_GUID | FILE_NAME_OPENED;
        const DWORD capacity = GetFinalPathNameByHandleW(workspace.Directory(), nullptr, 0, pathFlags);
        if (!capacity)
            return GetLastError();
        if (capacity > UacDirectoryLeaf::maxNativeName)
            return ERROR_FILENAME_EXCED_RANGE;
        std::wstring path(capacity, L'\0');
        const DWORD length = GetFinalPathNameByHandleW(workspace.Directory(), path.data(), capacity, pathFlags);
        if (!length)
            return GetLastError();
        if (length >= capacity)
            return ERROR_FILE_INVALID;
        path.resize(length);
        path += L'\\';

        // EFS Raw emits framing and encryption metadata in addition to the file.
        constexpr size_t maxRawBytes = 2 * Uac::maxBoundedCopyBytes;
        FILE_BASIC_INFO basic{};
        std::vector<BYTE> encrypted;
        std::vector<UacCopyLeaf::Detail::DataStream> streams;
        {
            UacEfsRaw::Context input;
            error = input.Open((path + sourceName).c_str(), 0);
            if (error)
                return error;
            if (!GetFileInformationByHandleEx(source.get(), FileBasicInfo, &basic, sizeof(basic)) ||
                !GetFileSizeEx(source.get(), &bytes))
                return GetLastError();
            if (!Uac::IsEncryptedCopyFile(basic.FileAttributes) ||
                bytes.QuadPart < 0 || static_cast<ULONGLONG>(bytes.QuadPart) != size)
                return ERROR_FILE_INVALID;
            if ((error = UacCopyLeaf::Detail::CheckPlainStreamsAndEa(source.get(), false,
                                                                    UacCopyLeaf::StreamPolicy::PreserveNamed)) != ERROR_SUCCESS ||
                (error = UacCopyLeaf::Detail::ReadDataStreams(source.get(), streams)) != ERROR_SUCCESS)
                return error;
            error = input.Read(encrypted, maxRawBytes, deadline, connection);
            if (error)
                return error;
            // EFS protects the streams it opened, but a new named stream can
            // appear during export. Verify the list under the same context.
            FILE_BASIC_INFO current{};
            if (!GetFileInformationByHandleEx(source.get(), FileBasicInfo, &current, sizeof(current)))
                return GetLastError();
            if (!UacCopyLeaf::Detail::SameBasicMetadata(basic, current))
                return ERROR_FILE_INVALID;
            if ((error = UacCopyLeaf::Detail::CheckPlainStreamsAndEa(source.get(), false,
                                                                    UacCopyLeaf::StreamPolicy::PreserveNamed)) != ERROR_SUCCESS ||
                (error = VerifyStreams(source.get(), streams)) != ERROR_SUCCESS)
                return error;
        }
        {
            UacEfsRaw::Context output;
            error = output.Open((path + payloadName).c_str(), CREATE_FOR_IMPORT);
            if (!error)
            {
                UacCopyLeaf::Detail::CopyProgress importProgress{};
                if (progress)
                {
                    importProgress = *progress;
                    importProgress.total = encrypted.size();
                }
                error = output.Write(encrypted, deadline, connection, progress ? &importProgress : nullptr);
            }
            if (error)
                return error;
        }
        return PublishPayload(workspace, target, expectedTarget, targetLeaf, size, basic, connection, deadline, readAudit, &streams, gate);
    };
    error = copy();
    return workspace.Cleanup() ? ERROR_PARTIAL_COPY : error;
}
}
