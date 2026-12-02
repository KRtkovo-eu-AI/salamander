// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Resume a directory without its trailing separator. | Opening that path as a file reports that the path cannot be found. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Finish interrupted copies from the recovery prompt. | Yes and No match the text, and a stale journal does not open on a new configuration. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Fill the recovery prompt without a runtime format string. | The localized text stays translatable, and sprintf only formats a literal number. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Persist copy, move, and delete progress. | A crash can show what finished and can remove only a verified move source. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |

#include "precomp.h"

#include "opjournal.h"

#include "cfgdlg.h"
#include "common/widepath.h"
#include "consts.h"
#include "pathops.h"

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

// CreateFile on "C:\dir\" returns ERROR_PATH_NOT_FOUND even when the directory
// exists. A drive root keeps its separator; every other trailing separator is
// removed before the path is stored or opened.
template <typename Char>
void StripTrailingSeparators(std::basic_string<Char>& path)
{
    const Char backslash = static_cast<Char>('\\');
    const Char slash = static_cast<Char>('/');
    const Char colon = static_cast<Char>(':');
    const Char question = static_cast<Char>('?');
    while (path.size() > 1 && (path.back() == backslash || path.back() == slash))
    {
        if (path.size() == 3 && path[1] == colon)
            break;
        if (path.size() == 7 && path[0] == backslash && path[1] == backslash &&
            path[2] == question && path[3] == backslash && path[5] == colon)
            break;
        if (path.size() <= 2)
            break;
        path.pop_back();
    }
}

std::string CleanPath(const char* text)
{
    std::string value = CleanField(text);
    StripTrailingSeparators(value);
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
        item.Source = CleanPath(line.substr(second + 1, third - second - 1).c_str());
        item.Target = CleanPath(line.substr(third + 1).c_str());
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
    StripTrailingSeparators(wide);
    return SalPathAddExtendedPrefixW(wide.c_str());
}

BOOL FileSize(const std::wstring& path, unsigned long long* size, bool* directory)
{
    WIN32_FILE_ATTRIBUTE_DATA info;
    if (path.empty() || size == NULL || directory == NULL ||
        !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &info))
        return FALSE;
    *directory = (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
    *size = (static_cast<unsigned long long>(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
    return TRUE;
}

BOOL MatchingFiles(const std::wstring& source, const std::wstring& target)
{
    unsigned long long sourceSize = 0;
    unsigned long long targetSize = 0;
    bool sourceDirectory = false;
    bool targetDirectory = false;
    if (!FileSize(source, &sourceSize, &sourceDirectory) ||
        !FileSize(target, &targetSize, &targetDirectory))
        return FALSE;
    if (sourceDirectory || targetDirectory)
        return FALSE;
    return sourceSize == targetSize;
}

void ClearReadOnly(const std::wstring& path)
{
    const DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_READONLY) != 0)
        SetFileAttributesW(path.c_str(), attributes & ~FILE_ATTRIBUTE_READONLY);
}

std::wstring PathLeaf(const std::wstring& path)
{
    const size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos)
        return path;
    return path.substr(slash + 1);
}

std::wstring ParentDirectory(const std::wstring& path)
{
    const size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos || slash == 0)
        return std::wstring();
    // \\?\C:\name keeps the drive root, including the trailing separator.
    if (path.compare(0, 4, L"\\\\?\\") == 0 && slash == 6 && path.size() > 6 && path[5] == L':')
        return path.substr(0, slash + 1);
    if (slash == 2 && path[1] == L':')
        return path.substr(0, slash + 1);
    return path.substr(0, slash);
}

BOOL EnsureDirectoryTree(const std::wstring& directory)
{
    if (directory.empty())
        return FALSE;
    const DWORD existing = GetFileAttributesW(directory.c_str());
    if (existing != INVALID_FILE_ATTRIBUTES)
        return (existing & FILE_ATTRIBUTE_DIRECTORY) != 0;
    size_t start = 0;
    if (directory.size() >= 4 && directory.compare(0, 4, L"\\\\?\\") == 0)
        start = directory.compare(4, 4, L"UNC\\") == 0 ? 8 : 4;
    for (size_t index = start; index < directory.size(); ++index)
    {
        if (directory[index] != L'\\' && directory[index] != L'/')
            continue;
        if (index <= start)
            continue;
        const std::wstring part = directory.substr(0, index);
        if (part.size() == 2 && part[1] == L':')
            continue;
        CreateDirectoryW(part.c_str(), NULL);
    }
    if (CreateDirectoryW(directory.c_str(), NULL))
        return TRUE;
    const DWORD attributes = GetFileAttributesW(directory.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

DWORD CALLBACK ResumeCopyProgress(LARGE_INTEGER, LARGE_INTEGER, LARGE_INTEGER, LARGE_INTEGER,
                                  DWORD, DWORD, HANDLE, HANDLE, LPVOID)
{
    return UserWantsToCancelSafeWaitWindow() ? PROGRESS_CANCEL : PROGRESS_CONTINUE;
}

BOOL ResumeInterruptedFile(bool move, const std::wstring& source, const std::wstring& target)
{
    unsigned long long sourceSize = 0;
    unsigned long long targetSize = 0;
    bool sourceDirectory = false;
    bool targetDirectory = false;
    const BOOL sourceExists = FileSize(source, &sourceSize, &sourceDirectory);
    const BOOL targetExists = FileSize(target, &targetSize, &targetDirectory);
    if (!sourceExists)
        return FALSE;
    if (sourceDirectory)
    {
        // The native copy dialog resumes a directory tree. Moving it here would
        // turn a copy into a move when that dialog cannot start.
        if (!move || targetExists)
            return FALSE;
        return MoveFileExW(source.c_str(), target.c_str(),
                           MOVEFILE_COPY_ALLOWED | MOVEFILE_WRITE_THROUGH);
    }
    if (targetExists && targetDirectory)
        return FALSE;
    // A larger file was not created by this interrupted copy. A same-sized file
    // can be the preallocated destination of a killed copy, so it is written again.
    if (targetExists && targetSize > sourceSize)
        return FALSE;
    if (targetExists && targetSize < sourceSize)
    {
        ClearReadOnly(target);
        if (!DeleteFileW(target.c_str()))
            return FALSE;
    }
    else if (targetExists)
        ClearReadOnly(target);
    const std::wstring parent = ParentDirectory(target);
    if (!parent.empty() && !EnsureDirectoryTree(parent))
        return FALSE;
    if (move && !targetExists)
    {
        if (MoveFileExW(source.c_str(), target.c_str(),
                        MOVEFILE_COPY_ALLOWED | MOVEFILE_WRITE_THROUGH))
            return TRUE;
    }
    if (!CopyFileExW(source.c_str(), target.c_str(), ResumeCopyProgress, NULL, NULL, 0))
        return FALSE;
    if (!MatchingFiles(source, target))
        return FALSE;
    if (!move)
        return TRUE;
    ClearReadOnly(source);
    return DeleteFileW(source.c_str());
}

struct ResumeItem
{
    std::string Key;
    std::wstring Source;
    std::wstring Target;
    bool Move;
};

BOOL SameLeaf(const std::wstring& left, const std::wstring& right)
{
    return CompareStringOrdinal(left.c_str(), -1, right.c_str(), -1, TRUE) == CSTR_EQUAL;
}

std::wstring WithoutExtendedPrefix(const std::wstring& path)
{
    if (path.compare(0, 4, L"\\\\?\\") != 0)
        return path;
    if (path.compare(4, 4, L"UNC\\") == 0)
        return L"\\\\" + path.substr(8);
    return path.substr(4);
}

// 1: the native progress dialog is running. -1: the user declined that dialog.
// 0: the native dialog did not start, so the caller finishes the files itself.
int StartNativeResume(const std::vector<ResumeItem>& items)
{
    if (items.empty() || items.size() > 1024)
        return 0;
    const bool move = items[0].Move;
    std::wstring directory = WithoutExtendedPrefix(ParentDirectory(items[0].Target));
    StripTrailingSeparators(directory);
    if (directory.empty())
        return 0;
    std::vector<std::wstring> sources;
    sources.reserve(items.size());
    for (size_t index = 0; index < items.size(); ++index)
    {
        std::wstring parent = WithoutExtendedPrefix(ParentDirectory(items[index].Target));
        StripTrailingSeparators(parent);
        std::wstring source = WithoutExtendedPrefix(items[index].Source);
        StripTrailingSeparators(source);
        const std::wstring sourceLeaf = PathLeaf(source);
        std::wstring target = WithoutExtendedPrefix(items[index].Target);
        StripTrailingSeparators(target);
        if (items[index].Move != move || parent != directory || sourceLeaf.empty() ||
            !SameLeaf(sourceLeaf, PathLeaf(target)))
            return 0;
        sources.push_back(source);
    }
    std::vector<const wchar_t*> pointers(sources.size(), NULL);
    for (size_t index = 0; index < sources.size(); ++index)
        pointers[index] = sources[index].c_str();
    CSalamanderPathOperationResult result;
    memset(&result, 0, sizeof(result));
    SalCopyMovePaths(move ? FALSE : TRUE, pointers.empty() ? NULL : &pointers[0],
                     static_cast<int>(pointers.size()), directory.c_str(), &result);
    if (result.Code == SAL_PATHOP_CANCEL)
        return -1;
    return result.Started ? 1 : 0;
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
              "Yes finishes interrupted copies and moves and removes sources of verified copies. "
              "A different existing file is left in place. "
              "Discard forgets this record and leaves every file unchanged. "
              "Cancel asks again at the next start.",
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
    if (!Configuration.OperationJournal)
        return;
    if (kind == NULL || state == NULL || source == NULL || source[0] == 0)
        return;
    LockJournal();
    EnsureLoaded();
    JournalItem item;
    item.Kind = CleanField(kind);
    item.State = CleanField(state);
    item.Source = CleanPath(source);
    item.Target = CleanPath(target);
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
        JournalItems.find(ItemKey(CleanPath(source), CleanPath(target)));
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

void RememberLocked(JournalItem item)
{
    const std::string line = item.Kind + "\t" + item.State + "\t" + item.Source + "\t" + item.Target + "\n";
    if (AppendLine(line))
        JournalItems[ItemKey(item.Source, item.Target)] = item;
}

bool SourceStillExists(const JournalItem& item)
{
    unsigned long long size = 0;
    bool directory = false;
    return FileSize(WideOperationPath(item.Source), &size, &directory) == TRUE;
}

void OperationJournalDiscard()
{
    LockJournal();
    EnsureLoaded();
    DeleteJournalFile();
    JournalLoaded = true;
    LeaveCriticalSection(&JournalLock);
}

void OperationJournalOfferRecovery(HWND parent)
{
    if (!Configuration.OperationJournal)
        return;
    LockJournal();
    EnsureLoaded();
    std::vector<std::string> retired;
    for (std::map<std::string, JournalItem>::const_iterator it = JournalItems.begin();
         it != JournalItems.end(); ++it)
    {
        if (!Unresolved(it->second.State))
            continue;
        const bool sourceExists = SourceStillExists(it->second);
        if (it->second.State == "copied")
        {
            if (!sourceExists || !MatchingFiles(WideOperationPath(it->second.Source),
                                                WideOperationPath(it->second.Target)))
                retired.push_back(it->first);
        }
        else if (!sourceExists)
            retired.push_back(it->first);
    }
    for (size_t index = 0; index < retired.size(); ++index)
    {
        const std::map<std::string, JournalItem>::iterator found = JournalItems.find(retired[index]);
        if (found == JournalItems.end())
            continue;
        JournalItem done = found->second;
        done.State = "skipped";
        RememberLocked(done);
    }
    int pending = 0;
    int copied = 0;
    int failed = 0;
    for (std::map<std::string, JournalItem>::const_iterator it = JournalItems.begin();
         it != JournalItems.end(); ++it)
    {
        if (it->second.State == "pending")
            ++pending;
        else if (it->second.State == "copied")
            ++copied;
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
    MSGBOXEX_PARAMS params;
    memset(&params, 0, sizeof(params));
    params.HParent = parent;
    params.Flags = MSGBOXEX_YESNOCANCEL | MB_ICONWARNING;
    params.Caption = LoadStr(IDS_OPJOURNAL_TITLE);
    params.Text = message.c_str();
    char discardId[16];
    sprintf_s(discardId, "%d", DIALOG_NO);
    const char* discardLabel = LoadStr(IDS_OPJOURNAL_DISCARD);
    if (discardLabel == NULL)
        discardLabel = "";
    char aliasBtnNames[300];
    sprintf_s(aliasBtnNames, "%s\t%s", discardId, discardLabel);
    params.AliasBtnNames = aliasBtnNames;
    const int answer = SalMessageBoxEx(&params);
    if (answer == DIALOG_NO)
    {
        LockJournal();
        DeleteJournalFile();
        LeaveCriticalSection(&JournalLock);
        return;
    }
    if (answer != DIALOG_YES)
        return;

    LockJournal();
    std::vector<ResumeItem> resume;
    for (std::map<std::string, JournalItem>::iterator it = JournalItems.begin();
         it != JournalItems.end(); ++it)
    {
        JournalItem item = it->second;
        if (item.State == "copied")
        {
            const std::wstring source = WideOperationPath(item.Source);
            const std::wstring target = WideOperationPath(item.Target);
            ClearReadOnly(source);
            if (MatchingFiles(source, target) && DeleteFileW(source.c_str()))
            {
                item.State = "committed";
                RememberLocked(item);
            }
            continue;
        }
        if (item.State != "pending" && item.State != "failed")
            continue;
        if (item.Kind != "copy" && item.Kind != "move" && item.Kind != "move-dir")
        {
            item.State = "skipped";
            RememberLocked(item);
            continue;
        }
        if (!SourceStillExists(item))
        {
            item.State = "skipped";
            RememberLocked(item);
            continue;
        }
        ResumeItem next;
        next.Key = it->first;
        next.Source = WideOperationPath(item.Source);
        next.Target = WideOperationPath(item.Target);
        next.Move = item.Kind != "copy";
        resume.push_back(next);
    }
    LeaveCriticalSection(&JournalLock);
    if (StartNativeResume(resume) != 0)
        return;

    const BOOL showWait = !resume.empty();
    if (showWait)
        CreateSafeWaitWindow(LoadStr(IDS_OPJOURNAL_TITLE), NULL, 0, TRUE, parent);
    for (size_t index = 0; index < resume.size(); ++index)
    {
        if (UserWantsToCancelSafeWaitWindow())
            break;
        const BOOL finished = ResumeInterruptedFile(resume[index].Move, resume[index].Source,
                                                    resume[index].Target);
        LockJournal();
        const std::map<std::string, JournalItem>::iterator found = JournalItems.find(resume[index].Key);
        if (found != JournalItems.end())
        {
            JournalItem item = found->second;
            unsigned long long sourceSize = 0;
            unsigned long long targetSize = 0;
            bool sourceDirectory = false;
            bool targetDirectory = false;
            const BOOL blocked = !finished &&
                                 FileSize(resume[index].Source, &sourceSize, &sourceDirectory) &&
                                 FileSize(resume[index].Target, &targetSize, &targetDirectory) &&
                                 !targetDirectory && targetSize > sourceSize;
            item.State = finished || blocked ? (finished ? "committed" : "skipped") : "failed";
            RememberLocked(item);
        }
        LeaveCriticalSection(&JournalLock);
    }
    if (showWait)
        DestroySafeWaitWindow();
    OperationJournalSeal();
}
