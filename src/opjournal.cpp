// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Fill the recovery prompt without a runtime format string. | The localized text stays translatable, and sprintf only formats a literal number. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Persist copy, move, and delete progress. | A crash can show what finished and can remove only a verified move source. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |

#include "precomp.h"

#include "opjournal.h"

#include "common/widepath.h"
#include "consts.h"

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace
{

struct JournalItem
{
    std::string Kind;
    std::string State;
    std::string Source;
    std::string Target;
};

INIT_ONCE JournalOnce = INIT_ONCE_STATIC_INIT;
CRITICAL_SECTION JournalLock;
HANDLE JournalFile = INVALID_HANDLE_VALUE;
bool JournalLoaded = false;
std::map<std::string, JournalItem> JournalItems;

std::string ItemKey(const std::string& source, const std::string& target)
{
    return source + "\n" + target;
}

BOOL CALLBACK InitJournal(PINIT_ONCE, PVOID, PVOID*)
{
    InitializeCriticalSection(&JournalLock);
    return TRUE;
}

void LockJournal()
{
    InitOnceExecuteOnce(&JournalOnce, InitJournal, NULL, NULL);
    EnterCriticalSection(&JournalLock);
}

std::string CleanField(const char* text)
{
    std::string value = text != NULL ? text : "";
    for (size_t index = 0; index < value.size(); ++index)
    {
        if (value[index] == '\t' || value[index] == '\r' || value[index] == '\n')
            value[index] = ' ';
    }
    return value;
}

std::wstring JournalPath()
{
    char directory[MAX_PATH];
    directory[0] = 0;
    if (!CreateOurPathInRoamingAPPDATA(directory) || directory[0] == 0)
        return std::wstring();
    std::wstring path = SalMultiByteToWidePath(directory, CP_ACP);
    if (path.empty() || path.size() + 24 >= SAL_MAX_PATH)
        return std::wstring();
    if (path.back() != L'\\')
        path += L'\\';
    path += L"operation-journal.log";
    return path;
}

void ParseJournal(const std::string& text)
{
    JournalItems.clear();
    size_t lineStart = 0;
    while (lineStart < text.size())
    {
        size_t lineEnd = text.find('\n', lineStart);
        if (lineEnd == std::string::npos)
            break;
        std::string line = text.substr(lineStart, lineEnd - lineStart);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        lineStart = lineEnd + 1;
        const size_t first = line.find('\t');
        const size_t second = first == std::string::npos ? std::string::npos : line.find('\t', first + 1);
        const size_t third = second == std::string::npos ? std::string::npos : line.find('\t', second + 1);
        if (first == std::string::npos || second == std::string::npos || third == std::string::npos)
            continue;
        JournalItem item;
        item.Kind = line.substr(0, first);
        item.State = line.substr(first + 1, second - first - 1);
        item.Source = line.substr(second + 1, third - second - 1);
        item.Target = line.substr(third + 1);
        JournalItems[ItemKey(item.Source, item.Target)] = item;
    }
}

void EnsureLoaded()
{
    if (JournalLoaded)
        return;
    JournalLoaded = true;
    const std::wstring path = JournalPath();
    if (path.empty())
        return;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return;
    LARGE_INTEGER size;
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart < 64 * 1024 * 1024)
    {
        std::string text(static_cast<size_t>(size.QuadPart), '\0');
        DWORD read = 0;
        if (ReadFile(file, &text[0], static_cast<DWORD>(text.size()), &read, NULL))
            text.resize(read);
        else
            text.clear();
        ParseJournal(text);
    }
    CloseHandle(file);
}

BOOL AppendLine(const std::string& line)
{
    if (JournalFile == INVALID_HANDLE_VALUE)
    {
        const std::wstring path = JournalPath();
        if (path.empty())
            return FALSE;
        JournalFile = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ, NULL,
                                  OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (JournalFile == INVALID_HANDLE_VALUE)
            return FALSE;
    }
    DWORD written = 0;
    const BOOL ok = WriteFile(JournalFile, line.data(), static_cast<DWORD>(line.size()), &written, NULL) &&
                    written == line.size();
    if (ok)
        FlushFileBuffers(JournalFile);
    return ok;
}

BOOL Unresolved(const std::string& state)
{
    return state == "pending" || state == "copied" || state == "failed";
}

std::wstring WideOperationPath(const std::string& text)
{
    if (text.empty())
        return std::wstring();
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.c_str(), -1, NULL, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (count <= 0)
    {
        count = MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, NULL, 0);
        codePage = CP_ACP;
        flags = 0;
    }
    if (count <= 1)
        return std::wstring();
    std::wstring wide(static_cast<size_t>(count), L'\0');
    if (MultiByteToWideChar(codePage, flags, text.c_str(), -1, &wide[0], count) <= 0)
        return std::wstring();
    wide.resize(static_cast<size_t>(count - 1));
    return SalPathAddExtendedPrefixW(wide.c_str());
}

BOOL MatchingFiles(const std::wstring& source, const std::wstring& target)
{
    WIN32_FILE_ATTRIBUTE_DATA sourceInfo;
    WIN32_FILE_ATTRIBUTE_DATA targetInfo;
    if (source.empty() || target.empty() ||
        !GetFileAttributesExW(source.c_str(), GetFileExInfoStandard, &sourceInfo) ||
        !GetFileAttributesExW(target.c_str(), GetFileExInfoStandard, &targetInfo))
        return FALSE;
    if ((sourceInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ||
        (targetInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        return FALSE;
    return sourceInfo.nFileSizeLow == targetInfo.nFileSizeLow &&
           sourceInfo.nFileSizeHigh == targetInfo.nFileSizeHigh;
}

std::string FormatThreeCounts(const char* format, int first, int second, int third)
{
    const int values[3] = {first, second, third};
    int used = 0;
    std::string message;
    if (format != NULL)
    {
        for (const char* cursor = format; *cursor != 0 && used >= 0;)
        {
            if (cursor[0] == '%' && cursor[1] == '%')
            {
                message.push_back('%');
                cursor += 2;
                continue;
            }
            if (cursor[0] == '%' && cursor[1] == 'd' && used < 3)
            {
                char number[16];
                sprintf_s(number, "%d", values[used]);
                message += number;
                ++used;
                cursor += 2;
                continue;
            }
            if (cursor[0] == '%')
            {
                used = -1;
                break;
            }
            message.push_back(*cursor);
            ++cursor;
        }
    }
    if (used == 3)
        return message;
    char fallback[1280];
    sprintf_s(fallback,
              "A file operation was interrupted.\n\nPending: %d\n"
              "Verified copies whose sources are still present: %d\nFailed: %d\n\n"
              "An incomplete destination is not a completed operation. "
              "Choose Yes to remove sources of verified copies. "
              "Choose No to leave every file unchanged and forget this record.",
              first, second, third);
    return fallback;
}

void DeleteJournalFile()
{
    if (JournalFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(JournalFile);
        JournalFile = INVALID_HANDLE_VALUE;
    }
    const std::wstring path = JournalPath();
    if (!path.empty())
        DeleteFileW(path.c_str());
    JournalItems.clear();
}

} // namespace

void OperationJournalRecord(const char* kind, const char* source, const char* target,
                            const char* state)
{
    if (kind == NULL || state == NULL || source == NULL || source[0] == 0)
        return;
    LockJournal();
    EnsureLoaded();
    JournalItem item;
    item.Kind = CleanField(kind);
    item.State = CleanField(state);
    item.Source = CleanField(source);
    item.Target = CleanField(target);
    const std::string line = item.Kind + "\t" + item.State + "\t" + item.Source + "\t" + item.Target + "\n";
    if (AppendLine(line))
        JournalItems[ItemKey(item.Source, item.Target)] = item;
    LeaveCriticalSection(&JournalLock);
}

const char* OperationJournalCurrent(const char* source, const char* target)
{
    thread_local std::string current;
    LockJournal();
    EnsureLoaded();
    const std::map<std::string, JournalItem>::const_iterator found =
        JournalItems.find(ItemKey(CleanField(source), CleanField(target)));
    current = found != JournalItems.end() ? found->second.State : "";
    LeaveCriticalSection(&JournalLock);
    return current.empty() ? NULL : current.c_str();
}

void OperationJournalSeal()
{
    LockJournal();
    EnsureLoaded();
    bool unresolved = false;
    for (std::map<std::string, JournalItem>::const_iterator it = JournalItems.begin();
         it != JournalItems.end(); ++it)
    {
        if (Unresolved(it->second.State))
        {
            unresolved = true;
            break;
        }
    }
    if (!unresolved)
        DeleteJournalFile();
    LeaveCriticalSection(&JournalLock);
}

void OperationJournalOfferRecovery(HWND parent)
{
    LockJournal();
    EnsureLoaded();
    int pending = 0;
    int copied = 0;
    int failed = 0;
    std::vector<std::string> copiedKeys;
    for (std::map<std::string, JournalItem>::const_iterator it = JournalItems.begin();
         it != JournalItems.end(); ++it)
    {
        if (it->second.State == "pending")
            ++pending;
        else if (it->second.State == "copied")
        {
            ++copied;
            copiedKeys.push_back(it->first);
        }
        else if (it->second.State == "failed")
            ++failed;
    }
    if (pending == 0 && copied == 0 && failed == 0)
    {
        if (!JournalItems.empty())
            DeleteJournalFile();
        LeaveCriticalSection(&JournalLock);
        return;
    }
    LeaveCriticalSection(&JournalLock);

    const std::string message = FormatThreeCounts(LoadStr(IDS_OPJOURNAL_BODY), pending, copied, failed);
    const UINT flags = copied > 0 ? MB_YESNO | MB_ICONWARNING : MB_OK | MB_ICONWARNING;
    const int answer = SalMessageBox(parent, message.c_str(), LoadStr(IDS_OPJOURNAL_TITLE), flags);
    if (copied > 0 && answer == IDYES)
    {
        LockJournal();
        for (size_t index = 0; index < copiedKeys.size(); ++index)
        {
            const std::map<std::string, JournalItem>::iterator found = JournalItems.find(copiedKeys[index]);
            if (found == JournalItems.end() || found->second.State != "copied")
                continue;
            const std::wstring source = WideOperationPath(found->second.Source);
            const std::wstring target = WideOperationPath(found->second.Target);
            if (!MatchingFiles(source, target))
                continue;
            if (DeleteFileW(source.c_str()))
            {
                JournalItem done = found->second;
                done.State = "committed";
                const std::string line = done.Kind + "\tcommitted\t" + done.Source + "\t" + done.Target + "\n";
                if (AppendLine(line))
                    JournalItems[copiedKeys[index]] = done;
            }
        }
        LeaveCriticalSection(&JournalLock);
        OperationJournalSeal();
        return;
    }
    LockJournal();
    DeleteJournalFile();
    LeaveCriticalSection(&JournalLock);
}
