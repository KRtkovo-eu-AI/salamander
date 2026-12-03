// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Accept icon batches up to the runtime frame limit. | A 64 KiB reply cannot carry several PNG icons. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |

#include "precomp.h"
#include "luaruntime.h"
#include "luaruntime.rh"
#include "versinfo.rh2"
#include "../shared/runtime_configuration.h"
#include "../salamatrix/salamatrix_runtime_frame_queue.h"
#include <strsafe.h>
#include <vector>

namespace
{
RuntimeConfiguration::Settings RuntimeSettings;
const RuntimeConfiguration::TextIds RuntimeTextIds = {
    IDS_RUNTIME_CONFIG_TITLE, IDS_RUNTIME_EXECUTABLE_IN_USE,
    IDS_RUNTIME_NOT_FOUND, IDS_RUNTIME_USE_CUSTOM,
    IDS_RUNTIME_CUSTOM_EXECUTABLE, IDS_RUNTIME_FILE_FILTER,
    IDS_RUNTIME_OK, IDS_RUNTIME_CANCEL, IDS_RUNTIME_UI_UNAVAILABLE,
    IDS_RUNTIME_CUSTOM_REQUIRED, IDS_RUNTIME_CUSTOM_INVALID};

static bool GetEnvironmentString(
    const wchar_t* name,
    std::wstring& value)
{
    value.clear();
    DWORD required = GetEnvironmentVariableW(name, NULL, 0);
    if (required == 0)
        return false;
    std::vector<wchar_t> buffer(static_cast<size_t>(required));
    DWORD length = GetEnvironmentVariableW(
        name, &buffer[0], required);
    if (length == 0 || length >= required)
        return false;
    value.assign(&buffer[0], length);
    return true;
}

static bool GetModulePathString(HMODULE module, std::wstring& value)
{
    value.clear();
    DWORD capacity = SAL_MAX_PATH;
    for (int attempt = 0; attempt < 8; ++attempt)
    {
        std::vector<wchar_t> buffer(static_cast<size_t>(capacity));
        DWORD length = GetModuleFileNameW(
            module, &buffer[0], capacity);
        if (length == 0)
            return false;
        if (length < capacity - 1)
        {
            value.assign(&buffer[0], length);
            return true;
        }
        capacity *= 2;
    }
    return false;
}

static bool SearchPathString(
    const wchar_t* fileName,
    std::wstring& value)
{
    value.clear();
    DWORD capacity = SAL_MAX_PATH;
    for (int attempt = 0; attempt < 8; ++attempt)
    {
        std::vector<wchar_t> buffer(static_cast<size_t>(capacity));
        DWORD length = SearchPathW(
            NULL, fileName, NULL, capacity, &buffer[0], NULL);
        if (length == 0)
            return false;
        if (length < capacity)
        {
            value.assign(&buffer[0], length);
            return true;
        }
        capacity = length + 1;
    }
    return false;
}

static std::wstring ToWin32Path(const std::wstring& value)
{
    if (value.size() < MAX_PATH || value.compare(0, 4, L"\\\\?\\") == 0)
        return value;
    if (value.size() >= 2 && value[0] == L'\\' && value[1] == L'\\')
        return L"\\\\?\\UNC\\" + value.substr(2);
    return L"\\\\?\\" + value;
}

static bool AppendQuotedArgument(std::wstring& command, const wchar_t* value)
{
    if (value == NULL)
        return false;
    command.push_back(L'"');
    size_t backslashes = 0;
    for (const wchar_t* current = value; *current != L'\0'; ++current)
    {
        if (*current == L'\\') { ++backslashes; continue; }
        if (*current == L'"') { command.append(backslashes * 2 + 1, L'\\'); command.push_back(L'"'); }
        else { command.append(backslashes, L'\\'); command.push_back(*current); }
        backslashes = 0;
    }
    command.append(backslashes * 2, L'\\');
    command.push_back(L'"');
    return true;
}

static bool AppendUtf8QuotedArgument(std::wstring& command, const char* value)
{
    if (value == NULL)
        return false;
    int required = MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS, value, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    if (required <= 0)
    {
        required = MultiByteToWideChar(CP_ACP, 0, value, -1, NULL, 0);
        codePage = CP_ACP;
    }
    if (required <= 0)
        return false;
    std::vector<wchar_t> converted(static_cast<size_t>(required));
    if (MultiByteToWideChar(
            codePage,
            codePage == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0,
            value,
            -1,
            &converted[0],
            required) <= 0)
        return false;
    return AppendQuotedArgument(command, &converted[0]);
}

static bool AppendBase64Utf8QuotedArgument(
    std::wstring& command,
    const char* value)
{
    if (value == NULL)
        return false;
    static const char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    const unsigned char* bytes =
        reinterpret_cast<const unsigned char*>(value);
    const size_t length = strlen(value);
    std::wstring encoded;
    encoded.reserve(((length + 2) / 3) * 4);
    for (size_t offset = 0; offset < length; offset += 3)
    {
        const unsigned int first = bytes[offset];
        const unsigned int second =
            offset + 1 < length ? bytes[offset + 1] : 0;
        const unsigned int third =
            offset + 2 < length ? bytes[offset + 2] : 0;
        encoded.push_back(alphabet[first >> 2]);
        encoded.push_back(alphabet[((first & 0x03) << 4) | (second >> 4)]);
        encoded.push_back(
            offset + 1 < length
                ? alphabet[((second & 0x0f) << 2) | (third >> 6)]
                : '=');
        encoded.push_back(
            offset + 2 < length ? alphabet[third & 0x3f] : '=');
    }
    return AppendQuotedArgument(command, encoded.c_str());
}

static void SetRuntimeText(
    const std::string& value,
    wchar_t* output,
    int outputCount,
    DWORD* outputLength)
{
    if (output == NULL || outputCount <= 0)
        return;

    int converted = MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS, value.c_str(),
        static_cast<int>(value.size()), output, outputCount - 1);
    if (converted == 0)
    {
        converted = MultiByteToWideChar(
            CP_ACP, 0, value.c_str(), static_cast<int>(value.size()),
            output, outputCount - 1);
    }
    if (converted < 0)
        converted = 0;
    output[converted] = L'\0';
    if (outputLength != NULL)
        *outputLength = static_cast<DWORD>(converted);
}

static void SetRuntimeFailure(
    Salamatrix::Runtime::RuntimeExecutionResult* result,
    HRESULT errorCode,
    const wchar_t* message)
{
    result->Status = Salamatrix::Runtime::RuntimeExecutionStatusFailed;
    result->ErrorCode = errorCode;
    result->ExitCode = 0;
    result->ProcessId = 0;
    result->OutputLength = 0;
    result->Output[0] = L'\0';
    StringCchCopyW(result->Message, _countof(result->Message), message);
}

static void SetRuntimeSessionDiagnosticFailure(
    Salamatrix::Runtime::RuntimeSessionDiagnostic* diagnostic,
    DWORD exitCode)
{
    if (diagnostic == NULL || exitCode == 0)
        return;
    diagnostic->ErrorCode = E_FAIL;
    StringCchPrintfW(
        diagnostic->Message,
        _countof(diagnostic->Message),
        L"Runtime worker exited with code %lu",
        exitCode);
}

} // namespace

class CLuaRuntimeSession : public Salamatrix::Runtime::IRuntimeSession
{
private:
    HANDLE m_hProcess;
    HANDLE m_hThread;
    HANDLE m_hInput;
    HANDLE m_hOutput;
    Salamatrix::Runtime::RuntimeExecutionRequest::RuntimeHostDispatchProc
        m_pHostDispatch;
    void* m_pHostDispatchContext;
    DWORD m_processId;
    mutable Salamatrix::Runtime::RuntimeSessionState m_state;
    mutable DWORD m_exitCode;
    mutable CRITICAL_SECTION m_lock;
    std::string m_pending;
    Salamatrix::Runtime::RuntimeFrameQueue m_eventQueue;

    CLuaRuntimeSession(
        HANDLE process,
        HANDLE thread,
        HANDLE input,
        HANDLE output,
        Salamatrix::Runtime::RuntimeExecutionRequest::RuntimeHostDispatchProc
            hostDispatch,
        void* hostDispatchContext)
        : m_hProcess(process),
          m_hThread(thread),
          m_hInput(input),
          m_hOutput(output),
          m_pHostDispatch(hostDispatch),
          m_pHostDispatchContext(hostDispatchContext),
          m_processId(process == NULL ? 0 : GetProcessId(process)),
          m_state(Salamatrix::Runtime::RuntimeSessionStateRunning),
          m_exitCode(0)
    {
        InitializeCriticalSection(&m_lock);
        m_eventQueue.Start(this);
    }

    static BOOL ReadAvailable(
        HANDLE output,
        std::string& pending)
    {
        DWORD available = 0;
        while (PeekNamedPipe(output, NULL, 0, NULL, &available, NULL) &&
               available != 0)
        {
            char buffer[2048];
            DWORD toRead = available < sizeof(buffer) ? available : sizeof(buffer);
            DWORD read = 0;
            if (!ReadFile(output, buffer, toRead, &read, NULL) || read == 0)
                return FALSE;
            if (pending.size() + read > Salamatrix::Runtime::Protocol::MaxFrameBytes)
                return FALSE;
            pending.append(buffer, buffer + read);
        }
        return TRUE;
    }

public:
    static CLuaRuntimeSession* Create(
        HANDLE process,
        HANDLE thread,
        HANDLE input,
        HANDLE output,
        Salamatrix::Runtime::RuntimeExecutionRequest::RuntimeHostDispatchProc
            hostDispatch,
        void* hostDispatchContext)
    {
        return new CLuaRuntimeSession(
            process,
            thread,
            input,
            output,
            hostDispatch,
            hostDispatchContext);
    }

    virtual ~CLuaRuntimeSession()
    {
        Stop();
        m_eventQueue.Shutdown();
        DeleteCriticalSection(&m_lock);
    }

    virtual BOOL WINAPI IsAlive() const
    {
        EnterCriticalSection(&m_lock);
        BOOL alive = m_hProcess != NULL &&
                     WaitForSingleObject(m_hProcess, 0) == WAIT_TIMEOUT;
        LeaveCriticalSection(&m_lock);
        return alive;
    }

    virtual BOOL WINAPI GetExitCode(DWORD* exitCode) const
    {
        if (exitCode == NULL)
            return FALSE;
        *exitCode = 0;
        EnterCriticalSection(&m_lock);
        if (m_hProcess == NULL)
        {
            if (m_exitCode != 0)
                *exitCode = m_exitCode;
            LeaveCriticalSection(&m_lock);
            return m_exitCode != 0;
        }

        if (WaitForSingleObject(m_hProcess, 0) == WAIT_TIMEOUT)
        {
            LeaveCriticalSection(&m_lock);
            return FALSE;
        }

        BOOL result = GetExitCodeProcess(m_hProcess, exitCode);
        if (result)
        {
            m_exitCode = *exitCode;
            if (m_state != Salamatrix::Runtime::RuntimeSessionStateStopped)
                m_state = (*exitCode == 0)
                              ? Salamatrix::Runtime::RuntimeSessionStateExited
                              : Salamatrix::Runtime::RuntimeSessionStateFailed;
        }
        LeaveCriticalSection(&m_lock);
        return result;
    }

    virtual BOOL WINAPI SendFrame(const char* bytes, DWORD count)
    {
        if (bytes == NULL || count == 0 ||
            count > Salamatrix::Runtime::Protocol::MaxFrameBytes)
            return FALSE;

        EnterCriticalSection(&m_lock);
        if (m_hInput == NULL || m_hProcess == NULL ||
            WaitForSingleObject(m_hProcess, 0) != WAIT_TIMEOUT)
        {
            LeaveCriticalSection(&m_lock);
            return FALSE;
        }

        DWORD offset = 0;
        BOOL result = TRUE;
        while (offset < count)
        {
            DWORD written = 0;
            if (!WriteFile(m_hInput, bytes + offset, count - offset, &written, NULL) ||
                written == 0)
            {
                result = FALSE;
                break;
            }
            offset += written;
        }
        LeaveCriticalSection(&m_lock);
        return result;
    }

    virtual BOOL WINAPI QueueFrame(const char* bytes, DWORD count)
    {
        return m_eventQueue.Queue(bytes, count);
    }

    virtual BOOL WINAPI ReceiveFrame(
        char* bytes,
        DWORD capacity,
        DWORD timeoutMs,
        DWORD* received)
    {
        if (received != NULL)
            *received = 0;
        if (bytes == NULL || capacity < 2 || received == NULL)
            return FALSE;

        ULONGLONG start = GetTickCount64();
        for (;;)
        {
            EnterCriticalSection(&m_lock);
            if (m_hOutput == NULL || !ReadAvailable(m_hOutput, m_pending))
            {
                LeaveCriticalSection(&m_lock);
                return FALSE;
            }

            std::string::size_type newline = m_pending.find('\n');
            if (newline != std::string::npos)
            {
                size_t frameBytes = newline + 1;
                if (frameBytes >= capacity)
                {
                    m_pending.clear();
                    LeaveCriticalSection(&m_lock);
                    return FALSE;
                }
                memcpy(bytes, m_pending.data(), frameBytes);
                bytes[frameBytes] = '\0';
                *received = static_cast<DWORD>(frameBytes);
                m_pending.erase(0, frameBytes);
                LeaveCriticalSection(&m_lock);
                return TRUE;
            }
            BOOL alive = m_hProcess != NULL &&
                         WaitForSingleObject(m_hProcess, 0) == WAIT_TIMEOUT;
            LeaveCriticalSection(&m_lock);
            if (!alive)
                return FALSE;
            if (timeoutMs != INFINITE && GetTickCount64() - start >= timeoutMs)
                return FALSE;
            Sleep(5);
        }
    }

    virtual BOOL WINAPI Pump(DWORD timeoutMs)
    {
        if (m_pHostDispatch == NULL)
            return FALSE;

        std::vector<char> frameBytes(Salamatrix::Runtime::Protocol::MaxFrameBytes);
        DWORD received = 0;
        if (!ReceiveFrame(
                &frameBytes[0],
                static_cast<DWORD>(frameBytes.size()),
                timeoutMs,
                &received))
        {
            return FALSE;
        }

        Salamatrix::Runtime::Protocol::LineCodec codec;
        Salamatrix::Runtime::Protocol::Frame frame;
        BOOL complete = FALSE;
        if (!codec.Append(&frameBytes[0], received, &frame, &complete) ||
            !complete)
        {
            return FALSE;
        }
        if (frame.Type == Salamatrix::Runtime::Protocol::MessageShutdown)
        {
            Stop();
            return FALSE;
        }

        std::vector<char> response(Salamatrix::Runtime::Protocol::MaxFrameBytes);
        DWORD responseLength = 0;
        BOOL dispatched = m_pHostDispatch(
            m_pHostDispatchContext,
            frame.Type,
            frame.Id,
            frame.PayloadJson.c_str(),
            &response[0],
            static_cast<DWORD>(response.size()),
            &responseLength);
        if (responseLength == 0)
        {
            const char* fallback =
                dispatched ? "{\"ok\":true}" :
                             "{\"ok\":false,\"error\":\"host_dispatch_failed\"}";
            responseLength = static_cast<DWORD>(strlen(fallback));
            memcpy(&response[0], fallback, responseLength);
        }

        std::string encoded;
        if (!Salamatrix::Runtime::Protocol::LineCodec::Encode(
                dispatched
                    ? Salamatrix::Runtime::Protocol::MessageResult
                    : Salamatrix::Runtime::Protocol::MessageError,
                frame.Id,
                std::string(&response[0], responseLength),
                &encoded))
        {
            return FALSE;
        }
        return SendFrame(encoded.c_str(), static_cast<DWORD>(encoded.size()));
    }

    virtual void WINAPI Stop()
    {
        m_eventQueue.Shutdown();
        EnterCriticalSection(&m_lock);
        if (m_hInput != NULL)
        {
            CloseHandle(m_hInput);
            m_hInput = NULL;
        }
        if (m_hProcess != NULL)
        {
            DWORD exitCode = 0;
            BOOL processAlive = (WaitForSingleObject(m_hProcess, 0) == WAIT_TIMEOUT);
            if (processAlive)
            {
                m_state = Salamatrix::Runtime::RuntimeSessionStateStopped;
                TerminateProcess(m_hProcess, 1);
                WaitForSingleObject(m_hProcess, 1000);
            }
            if (GetExitCodeProcess(m_hProcess, &exitCode))
            {
                m_exitCode = exitCode;
                if (!processAlive)
                {
                    m_state = (exitCode == 0)
                                  ? Salamatrix::Runtime::RuntimeSessionStateExited
                                  : Salamatrix::Runtime::RuntimeSessionStateFailed;
                }
            }
            if (WaitForSingleObject(m_hProcess, 0) == WAIT_TIMEOUT)
            {
                m_state = Salamatrix::Runtime::RuntimeSessionStateStopped;
                if (m_exitCode == 0)
                    m_exitCode = 1;
            }
            CloseHandle(m_hProcess);
            m_hProcess = NULL;
        }
        if (m_hThread != NULL)
        {
            CloseHandle(m_hThread);
            m_hThread = NULL;
        }
        if (m_hOutput != NULL)
        {
            CloseHandle(m_hOutput);
            m_hOutput = NULL;
        }
        LeaveCriticalSection(&m_lock);
    }

    virtual BOOL WINAPI GetDiagnostic(
        Salamatrix::Runtime::RuntimeSessionDiagnostic* diagnostic) const
    {
        if (diagnostic == NULL)
            return FALSE;
        *diagnostic = Salamatrix::Runtime::RuntimeSessionDiagnostic();
        EnterCriticalSection(&m_lock);
        diagnostic->ProcessId = m_processId;
        diagnostic->ExitCode = m_exitCode;
        if (m_hProcess != NULL &&
            WaitForSingleObject(m_hProcess, 0) == WAIT_TIMEOUT)
        {
            diagnostic->State = Salamatrix::Runtime::RuntimeSessionStateRunning;
        }
        else
        {
            DWORD exitCode = 0;
            if (m_hProcess != NULL &&
                GetExitCodeProcess(m_hProcess, &exitCode))
            {
                m_exitCode = exitCode;
                diagnostic->ExitCode = exitCode;
                m_state = (exitCode == 0)
                              ? Salamatrix::Runtime::RuntimeSessionStateExited
                              : Salamatrix::Runtime::RuntimeSessionStateFailed;
            }
            else if (m_hProcess == NULL && m_state == Salamatrix::Runtime::RuntimeSessionStateRunning)
            {
                m_state = m_exitCode == 0
                              ? Salamatrix::Runtime::RuntimeSessionStateExited
                              : Salamatrix::Runtime::RuntimeSessionStateFailed;
            }
            diagnostic->State = m_state;
        }
        if (diagnostic->State == Salamatrix::Runtime::RuntimeSessionStateStopped)
        {
            diagnostic->ErrorCode = HRESULT_FROM_WIN32(ERROR_CANCELLED);
            StringCchCopyW(
                diagnostic->Message,
                _countof(diagnostic->Message),
                L"Runtime worker was stopped by the host.");
        }
        else
        {
            SetRuntimeSessionDiagnosticFailure(diagnostic, diagnostic->ExitCode);
        }
        LeaveCriticalSection(&m_lock);
        return TRUE;
    }

    virtual void WINAPI Release()
    {
        delete this;
    }
};

CLuaRuntimeAdapter::CLuaRuntimeAdapter(
    const char* runtimeId,
    const char* displayName,
    const char* languageId,
    const char* fileExtension,
    const wchar_t* environmentVariable,
    const wchar_t* candidateOne,
    const wchar_t* candidateTwo,
    const wchar_t* candidateThree,
    ProcessKind kind)
    : m_pszExtension(fileExtension),
      m_pszEnvironmentVariable(environmentVariable),
      m_pszCandidateOne(candidateOne),
      m_pszCandidateTwo(candidateTwo),
      m_pszCandidateThree(candidateThree),
      m_kind(kind),
      m_bInterpreterResolved(false)
{
    m_oDescriptor.RuntimeId = runtimeId;
    m_oDescriptor.DisplayName = displayName;
    m_oDescriptor.LanguageId = languageId;
    m_oDescriptor.FileExtensions = fileExtension;
    m_oDescriptor.RuntimeVersion = 0x00010000;
    m_oDescriptor.Flags = Salamatrix::Runtime::RuntimeAdapterFlagOutOfProcess |
                          Salamatrix::Runtime::RuntimeAdapterFlagPersistentExtensions;
}

static BOOL ResolveWorkerBootstrapPath(
    CLuaRuntimeAdapter::ProcessKind kind,
    std::wstring* path)
{
    if (path == NULL)
        return FALSE;

    const wchar_t* fileName = NULL;
    switch (kind)
    {
    case CLuaRuntimeAdapter::ProcessKindPython:
        fileName = L"salamatrix_worker.py";
        break;
    case CLuaRuntimeAdapter::ProcessKindLua:
        fileName = L"salamatrix_worker.lua";
        break;
    case CLuaRuntimeAdapter::ProcessKindPhp:
        fileName = L"salamatrix_worker.php";
        break;
    default:
        return FALSE;
    }

    std::wstring root;
    if (!GetEnvironmentString(L"SALAMATRIX_WORKER_ROOT", root))
    {
        HMODULE module = NULL;
        if (!GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&ResolveWorkerBootstrapPath),
                &module))
            return FALSE;
        if (!GetModulePathString(module, root))
            return FALSE;
        std::wstring::size_type slash = root.find_last_of(L"\\/");
        if (slash == std::wstring::npos)
            return FALSE;
        root.resize(slash);
        root.append(L"\\runtime");
    }

    path->assign(root);
    if (!path->empty() && path->back() != L'\\' && path->back() != L'/')
        path->push_back(L'\\');
    path->append(fileName);
    std::wstring filePath = ToWin32Path(*path);
    DWORD attributes = GetFileAttributesW(filePath.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

void CLuaRuntimeAdapter::ResolveInterpreter() const
{
    if (m_bInterpreterResolved)
        return;
    m_bInterpreterResolved = true;
    m_executablePath.clear();

    if (RuntimeSettings.UseCustomExecutable)
    {
        std::wstring customPath = ToWin32Path(RuntimeSettings.CustomExecutablePath);
        DWORD attributes = GetFileAttributesW(customPath.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES &&
            (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
            m_executablePath = RuntimeSettings.CustomExecutablePath;
        return;
    }

    std::wstring configured;
    if (GetEnvironmentString(m_pszEnvironmentVariable, configured))
    {
        std::wstring configuredPath = ToWin32Path(configured);
        DWORD attributes = GetFileAttributesW(configuredPath.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES &&
            (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
        {
            m_executablePath.assign(configured);
            return;
        }

        std::wstring resolved;
        if (SearchPathString(configured.c_str(), resolved))
        {
            m_executablePath.assign(resolved);
            return;
        }
    }

    if (m_kind == ProcessKindLua)
    {
        HMODULE module = NULL;
        std::wstring bundled;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&ResolveWorkerBootstrapPath),
                &module) &&
            GetModulePathString(module, bundled))
        {
            std::wstring::size_type slash = bundled.find_last_of(L"\\/");
            if (slash != std::wstring::npos)
            {
                bundled.resize(slash);
                bundled.append(L"\\runtime\\lua.exe");
                std::wstring bundledPath = ToWin32Path(bundled);
                DWORD attributes = GetFileAttributesW(bundledPath.c_str());
                if (attributes != INVALID_FILE_ATTRIBUTES &&
                    (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
                {
                    m_executablePath.assign(bundled);
                    return;
                }
            }
        }
    }

    const wchar_t* candidates[] = {
        m_pszCandidateOne,
        m_pszCandidateTwo,
        m_pszCandidateThree};
    for (int index = 0; index < _countof(candidates); ++index)
    {
        if (candidates[index] == NULL)
            continue;
        std::wstring resolved;
        if (SearchPathString(candidates[index], resolved))
        {
            m_executablePath.assign(resolved);
            return;
        }
    }
}

const Salamatrix::Runtime::RuntimeAdapterDescriptor* WINAPI
CLuaRuntimeAdapter::GetDescriptor() const
{
    return &m_oDescriptor;
}

BOOL WINAPI CLuaRuntimeAdapter::IsAvailable() const
{
    ResolveInterpreter();
    return m_executablePath.empty() ? FALSE : TRUE;
}

const std::wstring& CLuaRuntimeAdapter::GetExecutablePath() const
{
    ResolveInterpreter();
    return m_executablePath;
}

void CLuaRuntimeAdapter::InvalidateExecutablePath()
{
    m_executablePath.clear();
    m_bInterpreterResolved = false;
}

BOOL WINAPI CLuaRuntimeAdapter::SupportsEntryPoint(
    const char* entryPoint) const
{
    if (entryPoint == NULL || !IsAvailable())
        return FALSE;
    const char* extension = strrchr(entryPoint, '.');
    return extension != NULL && _stricmp(extension, m_pszExtension) == 0;
}

BOOL WINAPI CLuaRuntimeAdapter::Execute(
    const Salamatrix::Runtime::RuntimeExecutionRequest* request,
    Salamatrix::Runtime::RuntimeExecutionResult* result)
{
    if (result == NULL || result->StructSize < sizeof(*result))
        return FALSE;
    *result = Salamatrix::Runtime::RuntimeExecutionResult();

    if (request == NULL || request->StructSize < sizeof(*request) ||
        request->EntryPoint == NULL || !IsAvailable())
    {
        SetRuntimeFailure(
            result,
            E_INVALIDARG,
            L"The external runtime adapter received an invalid request or is unavailable.");
        return FALSE;
    }

    std::wstring command;
    if (!AppendQuotedArgument(command, m_executablePath.c_str()))
    {
        SetRuntimeFailure(result, E_INVALIDARG, L"The runtime executable path is invalid.");
        return FALSE;
    }

    switch (m_kind)
    {
    case ProcessKindPython:
        command.append(L" -u ");
        break;
    case ProcessKindLua:
        command.append(L" ");
        break;
    case ProcessKindPhp:
        command.append(L" -f ");
        break;
    }
    if (!AppendQuotedArgument(command, request->EntryPoint))
    {
        SetRuntimeFailure(result, E_INVALIDARG, L"The script entry point is invalid.");
        return FALSE;
    }

    SECURITY_ATTRIBUTES security;
    memset(&security, 0, sizeof(security));
    security.nLength = sizeof(security);
    security.bInheritHandle = TRUE;

    HANDLE outputRead = NULL;
    HANDLE outputWrite = NULL;
    HANDLE inputHandle = NULL;
    if (!CreatePipe(&outputRead, &outputWrite, &security, 0) ||
        !SetHandleInformation(outputRead, HANDLE_FLAG_INHERIT, 0))
    {
        if (outputRead != NULL)
            CloseHandle(outputRead);
        if (outputWrite != NULL)
            CloseHandle(outputWrite);
        SetRuntimeFailure(
            result,
            HRESULT_FROM_WIN32(GetLastError()),
            L"Unable to create the runtime output pipe.");
        return FALSE;
    }

    inputHandle = CreateFileW(
        L"NUL",
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        &security,
        OPEN_EXISTING,
        0,
        NULL);
    if (inputHandle == INVALID_HANDLE_VALUE)
        inputHandle = NULL;

    STARTUPINFOW startup;
    PROCESS_INFORMATION process;
    memset(&startup, 0, sizeof(startup));
    memset(&process, 0, sizeof(process));
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES | STARTF_FORCEOFFFEEDBACK;
    startup.hStdInput = inputHandle;
    startup.hStdOutput = outputWrite;
    startup.hStdError = outputWrite;

    std::vector<wchar_t> commandLine(command.begin(), command.end());
    commandLine.push_back(L'\0');

    std::wstring workingDirectory;
    if (request->WorkingDirectory != NULL && request->WorkingDirectory[0] != L'\0')
    {
        workingDirectory.assign(request->WorkingDirectory);
    }
    else
    {
        workingDirectory.assign(request->EntryPoint);
        std::wstring::size_type slash = workingDirectory.find_last_of(L"\\/");
        if (slash != std::wstring::npos)
            workingDirectory.resize(slash);
        else
            workingDirectory.clear();
    }

    BOOL created = CreateProcessW(
        NULL,
        &commandLine[0],
        NULL,
        NULL,
        TRUE,
        CREATE_NO_WINDOW,
        NULL,
        workingDirectory.empty() ? NULL : workingDirectory.c_str(),
        &startup,
        &process);
    CloseHandle(outputWrite);
    outputWrite = NULL;
    if (inputHandle != NULL)
        CloseHandle(inputHandle);

    if (!created)
    {
        DWORD error = GetLastError();
        CloseHandle(outputRead);
        SetRuntimeFailure(
            result,
            HRESULT_FROM_WIN32(error),
            L"Unable to start the external script runtime.");
        return FALSE;
    }

    result->ProcessId = process.dwProcessId;
    std::string capturedOutput;
    const size_t maxCapturedOutput = 1024 * 1024;
    bool timedOut = false;
    ULONGLONG startedAt = GetTickCount64();
    DWORD timeout = request->TimeoutMs == 0 ? 120000 : request->TimeoutMs;
    if (timeout > 120000)
        timeout = 120000;

    for (;;)
    {
        DWORD available = 0;
        while (PeekNamedPipe(outputRead, NULL, 0, NULL, &available, NULL) &&
               available != 0)
        {
            char buffer[2048];
            DWORD toRead = available < sizeof(buffer) ? available : sizeof(buffer);
            DWORD read = 0;
            if (!ReadFile(outputRead, buffer, toRead, &read, NULL) || read == 0)
                break;
            if (capturedOutput.size() < maxCapturedOutput)
            {
                size_t remaining = maxCapturedOutput - capturedOutput.size();
                size_t toAppend = read < remaining ? read : remaining;
                capturedOutput.append(buffer, buffer + toAppend);
            }
        }

        DWORD wait = WaitForSingleObject(process.hProcess, 10);
        if (wait == WAIT_OBJECT_0)
            break;
        if (wait == WAIT_FAILED)
        {
            TerminateProcess(process.hProcess, 1);
            break;
        }
        if (GetTickCount64() - startedAt >= timeout)
        {
            timedOut = true;
            TerminateProcess(process.hProcess, 1);
            WaitForSingleObject(process.hProcess, 1000);
            break;
        }
    }

    for (;;)
    {
        DWORD available = 0;
        if (!PeekNamedPipe(outputRead, NULL, 0, NULL, &available, NULL) ||
            available == 0)
            break;
        char buffer[2048];
        DWORD toRead = available < sizeof(buffer) ? available : sizeof(buffer);
        DWORD read = 0;
        if (!ReadFile(outputRead, buffer, toRead, &read, NULL) || read == 0)
            break;
        if (capturedOutput.size() < maxCapturedOutput)
        {
            size_t remaining = maxCapturedOutput - capturedOutput.size();
            size_t toAppend = read < remaining ? read : remaining;
            capturedOutput.append(buffer, buffer + toAppend);
        }
    }

    DWORD exitCode = 1;
    GetExitCodeProcess(process.hProcess, &exitCode);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    CloseHandle(outputRead);

    SetRuntimeText(
        capturedOutput,
        result->Output,
        _countof(result->Output),
        &result->OutputLength);
    result->ExitCode = exitCode;

    if (timedOut)
    {
        result->Status = Salamatrix::Runtime::RuntimeExecutionStatusCancelled;
        result->ErrorCode = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
        StringCchCopyW(
            result->Message,
            _countof(result->Message),
            L"The external script runtime exceeded its execution timeout.");
        return FALSE;
    }

    if (exitCode != 0)
    {
        result->Status = Salamatrix::Runtime::RuntimeExecutionStatusFailed;
        result->ErrorCode = HRESULT_FROM_WIN32(exitCode);
        StringCchPrintfW(
            result->Message,
            _countof(result->Message),
            L"The external script runtime exited with code %lu.",
            exitCode);
        return FALSE;
    }

    result->Status = Salamatrix::Runtime::RuntimeExecutionStatusSucceeded;
    result->ErrorCode = S_OK;
    return TRUE;
}

BOOL WINAPI CLuaRuntimeAdapter::StartPersistent(
    const Salamatrix::Runtime::RuntimeExecutionRequest* request,
    Salamatrix::Runtime::IRuntimeSession** session)
{
    if (session != NULL)
        *session = NULL;
    if (session == NULL || request == NULL ||
        request->StructSize < sizeof(*request) ||
        request->EntryPoint == NULL || !IsAvailable())
    {
        return FALSE;
    }

    std::wstring command;
    if (!AppendQuotedArgument(command, m_executablePath.c_str()))
        return FALSE;
    if ((request->Flags &
         Salamatrix::Runtime::RuntimeExecutionFlagUseWorkerBootstrap) != 0)
    {
        std::wstring bootstrap;
        if (!ResolveWorkerBootstrapPath(m_kind, &bootstrap))
            return FALSE;
        switch (m_kind)
        {
        case ProcessKindPython:
            command.append(L" -u ");
            if (!AppendQuotedArgument(command, bootstrap.c_str()))
                return FALSE;
            command.append(L" --entry ");
            break;
        case ProcessKindLua:
            command.append(L" ");
            if (!AppendQuotedArgument(command, bootstrap.c_str()))
                return FALSE;
            command.append(L" --entry ");
            break;
        case ProcessKindPhp:
            command.append(L" -f ");
            if (!AppendQuotedArgument(command, bootstrap.c_str()))
                return FALSE;
            command.append(L" -- --entry ");
            break;
        }
    }
    else
    {
        switch (m_kind)
        {
        case ProcessKindPython:
            command.append(L" -u ");
            break;
        case ProcessKindLua:
            command.append(L" ");
            break;
        case ProcessKindPhp:
            command.append(L" -f ");
            break;
        }
    }
    if (!AppendQuotedArgument(command, request->EntryPoint))
        return FALSE;
    if ((request->Flags &
         Salamatrix::Runtime::RuntimeExecutionFlagUseWorkerBootstrap) != 0 &&
        request->CommandId != NULL && request->CommandId[0] != '\0')
    {
        command.append(L" --command-id ");
        if (!AppendUtf8QuotedArgument(command, request->CommandId))
            return FALSE;
    }
    if ((request->Flags &
         Salamatrix::Runtime::RuntimeExecutionFlagUseWorkerBootstrap) != 0 &&
        request->CommandHandler != NULL &&
        request->CommandHandler[0] != '\0')
    {
        command.append(L" --command-handler ");
        if (!AppendUtf8QuotedArgument(command, request->CommandHandler))
            return FALSE;
    }
    if ((request->Flags & Salamatrix::Runtime::RuntimeExecutionFlagUseWorkerBootstrap) != 0 &&
        request->InvocationJson != NULL && request->InvocationJson[0] != '\0')
    {
        // The upstream Windows Lua executable exposes narrow argv and converts
        // the wide CreateProcess command line through the active ANSI code page.
        // Keep arbitrary UTF-8 invocation data ASCII-only across that boundary.
        command.append(L" --invocation-json-base64 ");
        if (!AppendBase64Utf8QuotedArgument(command, request->InvocationJson))
            return FALSE;
    }
    if ((request->Flags &
         Salamatrix::Runtime::RuntimeExecutionFlagOneShotWorker) != 0 &&
        (request->Flags &
         Salamatrix::Runtime::RuntimeExecutionFlagUseWorkerBootstrap) != 0)
    {
        command.append(L" --one-shot");
    }

    SECURITY_ATTRIBUTES security;
    memset(&security, 0, sizeof(security));
    security.nLength = sizeof(security);
    security.bInheritHandle = TRUE;

    HANDLE childInput = NULL;
    HANDLE parentInput = NULL;
    HANDLE parentOutput = NULL;
    HANDLE childOutput = NULL;
    if (!CreatePipe(&childInput, &parentInput, &security, 0) ||
        !SetHandleInformation(parentInput, HANDLE_FLAG_INHERIT, 0) ||
        !CreatePipe(&parentOutput, &childOutput, &security, 0) ||
        !SetHandleInformation(parentOutput, HANDLE_FLAG_INHERIT, 0))
    {
        if (childInput != NULL)
            CloseHandle(childInput);
        if (parentInput != NULL)
            CloseHandle(parentInput);
        if (parentOutput != NULL)
            CloseHandle(parentOutput);
        if (childOutput != NULL)
            CloseHandle(childOutput);
        return FALSE;
    }

    HANDLE errorHandle = CreateFileW(
        L"NUL",
        GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        &security,
        OPEN_EXISTING,
        0,
        NULL);
    if (errorHandle == INVALID_HANDLE_VALUE)
        errorHandle = NULL;

    STARTUPINFOW startup;
    PROCESS_INFORMATION process;
    memset(&startup, 0, sizeof(startup));
    memset(&process, 0, sizeof(process));
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES | STARTF_FORCEOFFFEEDBACK;
    startup.hStdInput = childInput;
    startup.hStdOutput = childOutput;
    startup.hStdError = errorHandle;

    std::vector<wchar_t> commandLine(command.begin(), command.end());
    commandLine.push_back(L'\0');
    std::wstring workingDirectory;
    if (request->WorkingDirectory != NULL && request->WorkingDirectory[0] != L'\0')
    {
        workingDirectory.assign(request->WorkingDirectory);
    }
    else
    {
        workingDirectory.assign(request->EntryPoint);
        std::wstring::size_type slash = workingDirectory.find_last_of(L"\\/");
        if (slash != std::wstring::npos)
            workingDirectory.resize(slash);
        else
            workingDirectory.clear();
    }

    BOOL created = CreateProcessW(
        NULL,
        &commandLine[0],
        NULL,
        NULL,
        TRUE,
        CREATE_NO_WINDOW,
        NULL,
        workingDirectory.empty() ? NULL : workingDirectory.c_str(),
        &startup,
        &process);
    CloseHandle(childInput);
    CloseHandle(childOutput);
    if (errorHandle != NULL)
        CloseHandle(errorHandle);
    if (!created)
    {
        CloseHandle(parentInput);
        CloseHandle(parentOutput);
        return FALSE;
    }

    *session = CLuaRuntimeSession::Create(
        process.hProcess,
        process.hThread,
        parentInput,
        parentOutput,
        request->HostDispatch,
        request->HostDispatchContext);
    if (*session == NULL)
    {
        TerminateProcess(process.hProcess, 1);
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        CloseHandle(parentInput);
        CloseHandle(parentOutput);
        return FALSE;
    }
    return TRUE;
}


CPluginInterface PluginInterface;
HINSTANCE DLLInstance = NULL;
HINSTANCE HLanguage = NULL;
CSalamanderGeneralAbstract* SalamanderGeneral = NULL;
static CLuaRuntimeAdapter LuaRuntime(
    "Lua",
    "Lua runtime provider",
    "lua",
    ".lua",
    L"SALAMATRIX_LUA",
    L"lua.exe",
    L"lua55.exe",
    L"lua54.exe",
    CLuaRuntimeAdapter::ProcessKindLua);
static Salamatrix::Runtime::RuntimeProviderRegistration LuaRegistration;

static void UnregisterRuntimeProvider(
    Salamatrix::Runtime::RuntimeProviderRegistration& registration)
{
    if (!registration.IsRegistered())
        return;

    CSalamanderServiceQuery query;
    CSalamanderServiceResult serviceResult;
    memset(&query, 0, sizeof(query));
    memset(&serviceResult, 0, sizeof(serviceResult));
    query.ServiceId = SALAMATRIX_SERVICE_RUNTIME;
    query.MinimumVersion = SALAMATRIX_RUNTIME_VERSION_1_0;

    if (SalamanderGeneral == NULL ||
        !SalamanderGeneral->QueryService(&query, &serviceResult) ||
        serviceResult.Interface == NULL)
    {
        registration = Salamatrix::Runtime::RuntimeProviderRegistration();
        return;
    }

    Salamatrix::Runtime::IRuntimeService* runtimeService =
        static_cast<Salamatrix::Runtime::IRuntimeService*>(
            serviceResult.Interface);
    if (runtimeService != registration.GetService())
    {
        registration = Salamatrix::Runtime::RuntimeProviderRegistration();
        return;
    }

    registration.Unregister();
}

static BOOL TryRegisterLuaRuntime()
{
    if (LuaRegistration.IsRegistered())
        return TRUE;
    if (SalamanderGeneral == NULL)
        return FALSE;
    CSalamanderServiceQuery query;
    CSalamanderServiceResult serviceResult;
    memset(&query, 0, sizeof(query));
    memset(&serviceResult, 0, sizeof(serviceResult));
    query.ServiceId = SALAMATRIX_SERVICE_RUNTIME;
    query.MinimumVersion = SALAMATRIX_RUNTIME_VERSION_1_0;
    if (!SalamanderGeneral->QueryService(&query, &serviceResult) ||
        serviceResult.Interface == NULL)
        return FALSE;
    Salamatrix::Runtime::IRuntimeService* runtime =
        static_cast<Salamatrix::Runtime::IRuntimeService*>(
            serviceResult.Interface);
    if (runtime->FindAdapter("Lua", 0) != NULL)
        return TRUE;
    return LuaRegistration.Register(runtime, &LuaRuntime)
               ? TRUE
               : FALSE;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
        DLLInstance = hinstDLL;
    return TRUE;
}

int WINAPI SalamanderPluginGetReqVer()
{
    return LAST_VERSION_OF_SALAMANDER;
}

CPluginInterfaceAbstract* WINAPI SalamanderPluginEntry(
    CSalamanderPluginEntryAbstract* salamander)
{
    if (salamander == NULL ||
        salamander->GetVersion() < LAST_VERSION_OF_SALAMANDER)
        return NULL;
    SalamanderGeneral = salamander->GetSalamanderGeneral();
    if (SalamanderGeneral == NULL)
        return NULL;
    salamander->SetBasicPluginData(
        "Lua Runtime",
        FUNCTION_AUTOMATIONFRAMEWORK | FUNCTION_CONFIGURATION |
            FUNCTION_LOADSAVECONFIGURATION,
        VERSINFO_VERSION_NO_PLATFORM,
        VERSINFO_COPYRIGHT,
        VERSINFO_DESCRIPTION,
        "LUA.RUNTIME",
        NULL,
        NULL);
    SalamanderGeneral->SetFlagLoadOnSalamanderStart(TRUE);
    salamander->SetPluginHomePageURL("https://samandarin.net/");
    TryRegisterLuaRuntime();
    return &PluginInterface;
}

void WINAPI CPluginInterface::About(HWND parent)
{
    char text[512];
    _snprintf_s(text, _countof(text), _TRUNCATE,
        "Lua Runtime provider\\n\\nRegistered: %s\\nInterpreter available: %s",
        LuaRegistration.IsRegistered() ? "yes" : "no",
        LuaRuntime.IsAvailable() ? "yes" : "no");
    if (SalamanderGeneral != NULL)
        SalamanderGeneral->SalMessageBox(parent, text, "Lua Runtime",
                                         MB_OK | MB_ICONINFORMATION);
}

void WINAPI CPluginInterface::Configuration(HWND parent)
{
    bool useCustom = RuntimeSettings.UseCustomExecutable;
    RuntimeSettings.UseCustomExecutable = false;
    LuaRuntime.InvalidateExecutablePath();
    std::wstring automaticPath = LuaRuntime.GetExecutablePath();
    RuntimeSettings.UseCustomExecutable = useCustom;
    LuaRuntime.InvalidateExecutablePath();
    std::wstring effectivePath = LuaRuntime.GetExecutablePath();
    if (RuntimeConfiguration::ShowDialog(
            parent, SalamanderGeneral, DLLInstance, RuntimeTextIds,
            automaticPath, effectivePath, RuntimeSettings))
        LuaRuntime.InvalidateExecutablePath();
}

BOOL WINAPI CPluginInterface::Release(HWND, BOOL)
{
    UnregisterRuntimeProvider(LuaRegistration);
    SalamanderGeneral = NULL;
    return TRUE;
}

void WINAPI CPluginInterface::LoadConfiguration(
    HWND, HKEY key, CSalamanderRegistryAbstract* registry)
{
    RuntimeConfiguration::Load(key, registry, RuntimeSettings);
    LuaRuntime.InvalidateExecutablePath();
}
void WINAPI CPluginInterface::SaveConfiguration(
    HWND, HKEY key, CSalamanderRegistryAbstract* registry)
{
    RuntimeConfiguration::Save(key, registry, RuntimeSettings);
}
void WINAPI CPluginInterface::Connect(HWND, CSalamanderConnectAbstract*)
{
    TryRegisterLuaRuntime();
}
void WINAPI CPluginInterface::Event(int, DWORD)
{
    TryRegisterLuaRuntime();
}
