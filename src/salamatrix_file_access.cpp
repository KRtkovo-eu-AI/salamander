// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Forward per-session progress status visibility. | Existing extension callers retain the shown-status default while new callers may hide it. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Keep the elevated-read lock for the life of the process. | Exit destroyed the static lock and then EndElevatedRead wrote through its debug record. | | Grok 4.7 |
// | 2026-12-03 | Open the file-operation progress dialog for an extension. | A search needs the copy dialog, with the file name and both progress bars. | | Grok 4.7 |
// | 2026-12-03 | Include the host plug-in class and leave its progress dialog alone. | Extensions already open the Salamatrix file progress dialog. | | Grok 4.7 |
// | 2026-12-03 | Let extensions read protected files and see who holds a file. | Same Files can finish a search when a file is locked or needs the UAC broker. | | Grok 4.7 |

#include "precomp.h"

#include "plugins.h"
#include "filelock.h"
#include "worker.h"
#include "uacbroker/uacoperations.h"

#include <algorithm>
#include <bcrypt.h>
#include <memory>
#include <new>
#include <vector>

#pragma comment(lib, "bcrypt.lib")

namespace
{
const int MaximumReadRoots = 8;
const int MaximumListPage = 128;

struct ElevatedReadState
{
    Uac::ListingSession* Session;
    DWORD Refusal;
    bool Starting;
    int Users;
    bool CloseRequested;
    std::wstring ListedPath;
    std::vector<WIN32_FIND_DATAW> ListedEntries;
    CRITICAL_SECTION Lock;
    bool LockReady;

    ElevatedReadState()
        : Session(NULL), Refusal(0), Starting(false), Users(0),
          CloseRequested(false), LockReady(false)
    {
        InitializeCriticalSection(&Lock);
        LockReady = true;
    }

    // This object is created once on the heap and never destroyed. A
    // destructor would run during CRT shutdown, delete the critical section,
    // and the later CSalamanderGeneral destructor would enter that section.
};

ElevatedReadState* CreateElevatedState()
{
#pragma push_macro("new")
#undef new
    ElevatedReadState* created = new (std::nothrow) ElevatedReadState();
#pragma pop_macro("new")
    return created;
}

ElevatedReadState* TryElevatedState()
{
    static ElevatedReadState* state = CreateElevatedState();
    return state;
}

class ElevatedReadGuard
{
public:
    explicit ElevatedReadGuard(CRITICAL_SECTION& lock)
        : Lock(lock)
    {
        EnterCriticalSection(&Lock);
    }

    ~ElevatedReadGuard()
    {
        LeaveCriticalSection(&Lock);
    }

private:
    CRITICAL_SECTION& Lock;
    ElevatedReadGuard(const ElevatedReadGuard&);
    ElevatedReadGuard& operator=(const ElevatedReadGuard&);
};

Uac::ListingSession* CreateListingSession()
{
    try
    {
        return new Uac::ListingSession();
    }
    catch (const std::bad_alloc&)
    {
        return NULL;
    }
}

bool NormalizeReadPath(const wchar_t* input, std::wstring& output)
{
    output.clear();
    if (input == NULL || input[0] == L'\0')
        return false;
    std::wstring text(input);
    if (text.compare(0, 8, L"\\\\?\\UNC\\") == 0)
        text = L"\\\\" + text.substr(8);
    else if (text.compare(0, 4, L"\\\\?\\") == 0)
        text = text.substr(4);
    std::wstring full(32768, L'\0');
    const DWORD count = GetFullPathNameW(text.c_str(), static_cast<DWORD>(full.size()), &full[0], NULL);
    if (count == 0 || count >= full.size())
        return false;
    full.resize(count);
    while (full.size() > 3 && (full.back() == L'\\' || full.back() == L'/'))
        full.pop_back();
    output.swap(full);
    return output.size() >= 3;
}

std::wstring ExtendedReadPath(const std::wstring& path)
{
    if (path.compare(0, 4, L"\\\\?\\") == 0)
        return path;
    if (path.compare(0, 2, L"\\\\") == 0)
        return L"\\\\?\\UNC\\" + path.substr(2);
    return L"\\\\?\\" + path;
}

void ClearElevatedSession(ElevatedReadState& state)
{
    delete state.Session;
    state.Session = NULL;
    state.ListedPath.clear();
    state.ListedEntries.clear();
    state.Starting = false;
    state.CloseRequested = false;
}

Uac::ListingSession* AcquireElevatedSession(ElevatedReadState& state, DWORD* error)
{
    ElevatedReadGuard guard(state.Lock);
    if (state.Starting)
    {
        *error = ERROR_BUSY;
        return NULL;
    }
    if (state.Session == NULL)
    {
        *error = state.Refusal != 0 ? state.Refusal : ERROR_ACCESS_DENIED;
        return NULL;
    }
    state.Users++;
    *error = ERROR_SUCCESS;
    return state.Session;
}

void ReleaseElevatedSession(ElevatedReadState& state)
{
    ElevatedReadGuard guard(state.Lock);
    if (state.Users > 0)
        state.Users--;
    if (state.CloseRequested && state.Users == 0)
        ClearElevatedSession(state);
}

bool HashHandle(HANDLE file, ULONGLONG size, BYTE hash[32], DWORD* error)
{
    BCRYPT_ALG_HANDLE algorithm = NULL;
    BCRYPT_HASH_HANDLE hasher = NULL;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, NULL, 0);
    if (status < 0)
    {
        *error = ERROR_GEN_FAILURE;
        return false;
    }
    status = BCryptCreateHash(algorithm, &hasher, NULL, 0, NULL, 0, 0);
    std::vector<BYTE> buffer(Uac::archiveReadBlock);
    ULONGLONG offset = 0;
    bool ok = status >= 0;
    while (ok && offset < size)
    {
        const DWORD ask = static_cast<DWORD>(
            std::min<ULONGLONG>(buffer.size(), size - offset));
        DWORD read = 0;
        if (!ReadFile(file, &buffer[0], ask, &read, NULL) || read == 0)
        {
            *error = GetLastError();
            if (*error == ERROR_SUCCESS)
                *error = ERROR_READ_FAULT;
            ok = false;
            break;
        }
        if (BCryptHashData(hasher, &buffer[0], read, 0) < 0)
        {
            *error = ERROR_GEN_FAILURE;
            ok = false;
            break;
        }
        offset += read;
    }
    if (ok && BCryptFinishHash(hasher, hash, 32, 0) < 0)
    {
        *error = ERROR_GEN_FAILURE;
        ok = false;
    }
    if (hasher != NULL)
        BCryptDestroyHash(hasher);
    if (algorithm != NULL)
        BCryptCloseAlgorithmProvider(algorithm, 0);
    return ok;
}

DWORD HashElevatedFile(Uac::ListingSession* session, const std::wstring& path,
                       BYTE hash[32], ULONGLONG* size)
{
    if (session == NULL || !session->Contains(path))
        return ERROR_ACCESS_DENIED;
    ULONGLONG fileSize = 0;
    FILETIME modified = {};
    Uac::ArchiveRevision revision = {};
    DWORD error = session->OpenContent(path, fileSize, modified, revision);
    if (error != ERROR_SUCCESS)
        return error;
    std::vector<BYTE> buffer(Uac::archiveReadBlock);
    BCRYPT_ALG_HANDLE algorithm = NULL;
    BCRYPT_HASH_HANDLE hasher = NULL;
    const NTSTATUS status = BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, NULL, 0);
    bool ok = status >= 0 && BCryptCreateHash(algorithm, &hasher, NULL, 0, NULL, 0, 0) >= 0;
    ULONGLONG offset = 0;
    error = ok ? ERROR_SUCCESS : ERROR_GEN_FAILURE;
    while (ok && offset < fileSize)
    {
        const DWORD ask = static_cast<DWORD>(
            std::min<ULONGLONG>(buffer.size(), fileSize - offset));
        error = session->ReadContent(offset, &buffer[0], ask);
        if (error != ERROR_SUCCESS)
        {
            ok = false;
            break;
        }
        if (BCryptHashData(hasher, &buffer[0], ask, 0) < 0)
        {
            error = ERROR_GEN_FAILURE;
            ok = false;
            break;
        }
        offset += ask;
    }
    if (ok && fileSize == 0 && BCryptFinishHash(hasher, hash, 32, 0) < 0)
        error = ERROR_GEN_FAILURE;
    else if (ok && fileSize != 0 && BCryptFinishHash(hasher, hash, 32, 0) < 0)
        error = ERROR_GEN_FAILURE;
    else if (ok)
        error = ERROR_SUCCESS;
    if (hasher != NULL)
        BCryptDestroyHash(hasher);
    if (algorithm != NULL)
        BCryptCloseAlgorithmProvider(algorithm, 0);
    session->CloseContent();
    if (error == ERROR_SUCCESS && size != NULL)
        *size = fileSize;
    return error;
}

DWORD ListNormalDirectory(const std::wstring& path, std::vector<WIN32_FIND_DATAW>& entries)
{
    entries.clear();
    const std::wstring extended = ExtendedReadPath(path);
    std::wstring pattern = extended;
    if (!pattern.empty() && pattern.back() != L'\\')
        pattern.push_back(L'\\');
    pattern.push_back(L'*');
    WIN32_FIND_DATAW data;
    memset(&data, 0, sizeof(data));
    HANDLE found = FindFirstFileW(pattern.c_str(), &data);
    if (found == INVALID_HANDLE_VALUE)
        return GetLastError();
    do
    {
        if (wcscmp(data.cFileName, L".") == 0 || wcscmp(data.cFileName, L"..") == 0)
            continue;
        entries.push_back(data);
    } while (FindNextFileW(found, &data));
    const DWORD error = GetLastError();
    FindClose(found);
    if (error != ERROR_NO_MORE_FILES && error != ERROR_SUCCESS)
    {
        entries.clear();
        return error;
    }
    return ERROR_SUCCESS;
}
}

DWORD CSalamanderGeneral::BeginElevatedRead(const wchar_t* const* roots, int rootCount, HWND owner)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::BeginElevatedRead()");
    if (roots == NULL || rootCount < 1 || rootCount > MaximumReadRoots)
        return ERROR_INVALID_PARAMETER;
    std::vector<std::wstring> paths;
    paths.reserve(static_cast<size_t>(rootCount));
    for (int index = 0; index < rootCount; ++index)
    {
        std::wstring path;
        if (!NormalizeReadPath(roots[index], path))
            return ERROR_INVALID_PARAMETER;
        bool duplicate = false;
        for (size_t earlier = 0; earlier < paths.size(); ++earlier)
        {
            if (CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE,
                               paths[earlier].c_str(), -1, path.c_str(), -1) == CSTR_EQUAL)
            {
                duplicate = true;
                break;
            }
        }
        if (!duplicate)
            paths.push_back(path);
    }
    if (paths.empty())
        return ERROR_INVALID_PARAMETER;

    ElevatedReadState* elevated = TryElevatedState();
    if (elevated == NULL)
        return ERROR_NOT_ENOUGH_MEMORY;
    ElevatedReadState& state = *elevated;
    {
        ElevatedReadGuard guard(state.Lock);
        if (state.Users > 0)
            return ERROR_BUSY;
        ClearElevatedSession(state);
        state.Refusal = 0;
        state.Starting = true;
    }

    std::vector<Uac::ListingSession*> prepared;
    prepared.reserve(paths.size());
    DWORD error = ERROR_SUCCESS;
    for (size_t index = 0; index < paths.size(); ++index)
    {
        Uac::ListingSession* scope = CreateListingSession();
        if (scope == NULL || !scope->PrepareFind(paths[index], true, true))
        {
            delete scope;
            error = ERROR_ACCESS_DENIED;
            break;
        }
        prepared.push_back(scope);
    }

    Uac::ListingSession* session = NULL;
    if (error == ERROR_SUCCESS && prepared.size() == 1)
    {
        session = prepared[0];
        prepared.clear();
    }
    else if (error == ERROR_SUCCESS)
    {
        session = CreateListingSession();
        if (session == NULL)
            error = ERROR_NOT_ENOUGH_MEMORY;
        else
        {
            std::vector<std::unique_ptr<Uac::ListingSession>> scopes;
            bool preparedOk = true;
            try
            {
                scopes.reserve(prepared.size());
                for (size_t index = 0; index < prepared.size(); ++index)
                {
                    scopes.push_back(std::unique_ptr<Uac::ListingSession>(prepared[index]));
                    prepared[index] = NULL;
                }
                preparedOk = session->PrepareReadSelection(std::move(scopes));
            }
            catch (const std::bad_alloc&)
            {
                preparedOk = false;
                error = ERROR_NOT_ENOUGH_MEMORY;
            }
            if (error == ERROR_SUCCESS && !preparedOk)
                error = ERROR_ACCESS_DENIED;
        }
    }
    for (size_t index = 0; index < prepared.size(); ++index)
        delete prepared[index];
    if (error != ERROR_SUCCESS)
    {
        delete session;
        ElevatedReadGuard guard(state.Lock);
        state.Starting = false;
        state.Refusal = error;
        return error;
    }

    if (owner == NULL || !IsWindow(owner))
        owner = PluginProgressDialog != NULL && IsWindow(PluginProgressDialog)
                    ? PluginProgressDialog
                    : GetMainWindowHWND();
    error = session->Start(owner, NULL, NULL);
    ElevatedReadGuard guard(state.Lock);
    state.Starting = false;
    if (error != ERROR_SUCCESS || session == NULL || !session->IsOpen())
    {
        delete session;
        state.Refusal = error != ERROR_SUCCESS ? error : ERROR_ACCESS_DENIED;
        return state.Refusal;
    }
    state.Session = session;
    state.Refusal = 0;
    return ERROR_SUCCESS;
}

void CSalamanderGeneral::EndElevatedRead()
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::EndElevatedRead()");
    ElevatedReadState* elevated = TryElevatedState();
    if (elevated == NULL || !elevated->LockReady)
        return;
    ElevatedReadState& state = *elevated;
    ElevatedReadGuard guard(state.Lock);
    if (state.Users > 0)
    {
        state.CloseRequested = true;
        return;
    }
    ClearElevatedSession(state);
    state.Refusal = 0;
}

int CSalamanderGeneral::QueryFileLockingProcesses(
    const wchar_t* path, CSalamanderGeneralAbstract::CSalamanderLockingProcess* items, int capacity)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::QueryFileLockingProcesses()");
    if (items != NULL && capacity > 0)
        memset(items, 0, sizeof(CSalamanderGeneralAbstract::CSalamanderLockingProcess) * static_cast<size_t>(capacity));
    std::wstring normalized;
    if (!NormalizeReadPath(path, normalized))
        return -1;
    std::vector<CFileLockingProcess> processes;
    if (!GetFileLockingProcesses(normalized, processes))
        return -1;
    const int count = static_cast<int>(processes.size());
    const int copy = items == NULL || capacity < 0 ? 0 : std::min<int>(count, capacity);
    for (int index = 0; index < copy; ++index)
    {
        items[index].ProcessId = processes[static_cast<size_t>(index)].ProcessId;
        items[index].Service = processes[static_cast<size_t>(index)].IsService;
        wcsncpy_s(items[index].Name, processes[static_cast<size_t>(index)].Name.c_str(), _TRUNCATE);
    }
    return count;
}

DWORD CSalamanderGeneral::ListDirectoryPage(
    const wchar_t* path, int offset, int limit,
    WIN32_FIND_DATAW* items, int* returned, int* total)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::ListDirectoryPage()");
    if (returned != NULL)
        *returned = 0;
    if (total != NULL)
        *total = 0;
    if (offset < 0 || limit < 1 || items == NULL || returned == NULL || total == NULL)
        return ERROR_INVALID_PARAMETER;
    if (limit > MaximumListPage)
        limit = MaximumListPage;
    std::wstring normalized;
    if (!NormalizeReadPath(path, normalized))
        return ERROR_INVALID_PARAMETER;

    ElevatedReadState* elevated = TryElevatedState();
    if (elevated == NULL)
        return ERROR_NOT_ENOUGH_MEMORY;
    ElevatedReadState& state = *elevated;
    bool cached = false;
    {
        ElevatedReadGuard guard(state.Lock);
        cached = state.ListedPath == normalized;
        if (cached)
        {
            const int available = static_cast<int>(state.ListedEntries.size());
            *total = available;
            if (offset >= available)
                return ERROR_SUCCESS;
            const int count = std::min<int>(limit, available - offset);
            for (int index = 0; index < count; ++index)
                items[index] = state.ListedEntries[static_cast<size_t>(offset + index)];
            *returned = count;
            return ERROR_SUCCESS;
        }
    }

    std::vector<WIN32_FIND_DATAW> entries;
    DWORD error = ListNormalDirectory(normalized, entries);
    if (error == ERROR_ACCESS_DENIED)
    {
        DWORD sessionError = ERROR_SUCCESS;
        Uac::ListingSession* session = AcquireElevatedSession(state, &sessionError);
        if (session != NULL)
        {
            if (session->Contains(normalized))
            {
                try
                {
                    error = session->ListPanel(normalized, entries);
                }
                catch (const std::bad_alloc&)
                {
                    error = ERROR_NOT_ENOUGH_MEMORY;
                }
            }
            ReleaseElevatedSession(state);
        }
        else if (sessionError != ERROR_SUCCESS && sessionError != ERROR_ACCESS_DENIED)
            error = sessionError;
    }
    if (error != ERROR_SUCCESS)
        return error;

    ElevatedReadGuard guard(state.Lock);
    state.ListedPath = normalized;
    state.ListedEntries.swap(entries);
    const int available = static_cast<int>(state.ListedEntries.size());
    *total = available;
    if (offset >= available)
        return ERROR_SUCCESS;
    const int count = std::min<int>(limit, available - offset);
    for (int index = 0; index < count; ++index)
        items[index] = state.ListedEntries[static_cast<size_t>(offset + index)];
    *returned = count;
    return ERROR_SUCCESS;
}

DWORD CSalamanderGeneral::HashFileSha256(
    const wchar_t* path, BYTE hash[32], ULONGLONG* size, BOOL* usedElevation)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::HashFileSha256()");
    if (hash != NULL)
        memset(hash, 0, 32);
    if (size != NULL)
        *size = 0;
    if (usedElevation != NULL)
        *usedElevation = FALSE;
    if (path == NULL || hash == NULL)
        return ERROR_INVALID_PARAMETER;
    std::wstring normalized;
    if (!NormalizeReadPath(path, normalized))
        return ERROR_INVALID_PARAMETER;

    const std::wstring extended = ExtendedReadPath(normalized);
    HANDLE raw = CreateFileW(extended.c_str(), GENERIC_READ,
                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (raw != INVALID_HANDLE_VALUE)
    {
        LARGE_INTEGER fileSize = {};
        if (!GetFileSizeEx(raw, &fileSize) || fileSize.QuadPart < 0)
        {
            const DWORD error = GetLastError();
            CloseHandle(raw);
            return error == ERROR_SUCCESS ? ERROR_READ_FAULT : error;
        }
        DWORD error = ERROR_SUCCESS;
        const bool hashed = HashHandle(raw, static_cast<ULONGLONG>(fileSize.QuadPart), hash, &error);
        CloseHandle(raw);
        if (!hashed)
            return error == ERROR_SUCCESS ? ERROR_READ_FAULT : error;
        if (size != NULL)
            *size = static_cast<ULONGLONG>(fileSize.QuadPart);
        return ERROR_SUCCESS;
    }

    const DWORD openError = GetLastError();
    if (openError != ERROR_ACCESS_DENIED)
        return openError;

    ElevatedReadState* elevated = TryElevatedState();
    if (elevated == NULL)
        return ERROR_NOT_ENOUGH_MEMORY;
    ElevatedReadState& state = *elevated;
    DWORD sessionError = ERROR_SUCCESS;
    Uac::ListingSession* session = AcquireElevatedSession(state, &sessionError);
    if (session == NULL)
        return sessionError;
    if (usedElevation != NULL)
        *usedElevation = TRUE;
    const DWORD hashed = HashElevatedFile(session, normalized, hash, size);
    ReleaseElevatedSession(state);
    return hashed;
}

void* CSalamanderGeneral::OpenOperationProgress(const char* title)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::OpenOperationProgress()");
    return OpenOperationProgressEx(title, TRUE);
}

void* CSalamanderGeneral::OpenOperationProgressEx(
    const char* title, BOOL showStatus)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::OpenOperationProgressEx()");
    if (GetMainWindowHWND() == NULL)
        return NULL;
    return OpenExternalOperationProgress(title, showStatus);
}

BOOL CSalamanderGeneral::UpdateOperationProgressStatus(
    void* session, const char* status)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::UpdateOperationProgressStatus()");
    return UpdateExternalOperationProgressStatus(
        static_cast<CExternalProgressSnapshot*>(session), status);
}

BOOL CSalamanderGeneral::UpdateOperationProgress(
    void* session, const char* operation, const char* source, const char* preposition,
    const char* target, unsigned __int64 fileDone, unsigned __int64 fileTotal,
    unsigned __int64 totalDone, unsigned __int64 totalSize)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::UpdateOperationProgress()");
    return UpdateExternalOperationProgress(
        static_cast<CExternalProgressSnapshot*>(session), operation, source, preposition, target,
        fileDone, fileTotal, totalDone, totalSize);
}

BOOL CSalamanderGeneral::OperationProgressPaused(void* session)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::OperationProgressPaused()");
    return ExternalOperationProgressPaused(static_cast<CExternalProgressSnapshot*>(session));
}

BOOL CSalamanderGeneral::OperationProgressCancelled(void* session)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::OperationProgressCancelled()");
    return ExternalOperationProgressCancelled(static_cast<CExternalProgressSnapshot*>(session));
}

void CSalamanderGeneral::CloseOperationProgress(void* session)
{
    CALL_STACK_MESSAGE1("CSalamanderGeneral::CloseOperationProgress()");
    CloseExternalOperationProgress(static_cast<CExternalProgressSnapshot*>(session));
}
