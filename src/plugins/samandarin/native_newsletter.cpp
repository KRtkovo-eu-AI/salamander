// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Read every newsletter item and open the one chosen in Help. | One annotation file can publish several links, each with its own window. | | Grok 4.7 |
// | 2026-12-10 | Export the newsletter entry points only through dllexport. | The Win32 warning build rejects a second /EXPORT of the same stdcall name. | | Grok 4.7 |
// | 2026-12-10 | Download and cache the newsletter annotation in the update notifier. | The Help menu reads a localized title only through this plugin. | | Grok 4.7 |

#include "precomp.h"
#include "native_newsletter.h"
#include "native_newsletter_policy.h"
#include "native_http.h"
#include "native_json.h"
#include "native_updater.h"
#include "native_utils.h"

#include <shellapi.h>

namespace SamandarinNative
{
namespace
{
const wchar_t* const kNewsletterAnnotationUrl = L"https://samandarin.krtkovo.eu/newsletter/annotation.json";
constexpr size_t kNewsletterMaximumBytes = 256 * 1024;
constexpr ULONGLONG kNewsletterSuccessIntervalMs = 30ull * 60ull * 1000ull;
constexpr ULONGLONG kNewsletterFailureIntervalMs = 5ull * 60ull * 1000ull;

struct NewsletterCache
{
    SRWLOCK Lock = SRWLOCK_INIT;
    bool HasAnnotation = false;
    bool RefreshQueued = false;
    ULONGLONG NextFetchTick = 0;
    std::vector<NewsletterAnnotation> Items;
    std::vector<std::wstring> MenuUrls;
};

NewsletterCache gNewsletter;

bool IsCancelled(volatile LONG* cancelFlag)
{
    return cancelFlag != nullptr && InterlockedCompareExchange(cancelFlag, 0, 0) != 0;
}

std::uint64_t CurrentFileTime()
{
    FILETIME fileTime = {};
    GetSystemTimeAsFileTime(&fileTime);
    ULARGE_INTEGER value = {};
    value.LowPart = fileTime.dwLowDateTime;
    value.HighPart = fileTime.dwHighDateTime;
    return value.QuadPart;
}

std::wstring SchemaText(const SamandarinJson::Value* value)
{
    if (value == nullptr) return std::wstring();
    if (value->Kind == SamandarinJson::Value::Type::String ||
        value->Kind == SamandarinJson::Value::Type::Number)
        return value->Text;
    return std::wstring();
}

std::wstring RequiredString(const SamandarinJson::Value& object, const wchar_t* name)
{
    const SamandarinJson::Value* value = object.Find(name);
    if (value == nullptr || value->Kind != SamandarinJson::Value::Type::String) return std::wstring();
    return value->Text;
}

bool ParseNewsletterItem(const SamandarinJson::Value& object, int schema, NewsletterAnnotation* annotation)
{
    const SamandarinJson::Value* title = object.Find(L"title");
    if (title == nullptr || title->Kind != SamandarinJson::Value::Type::Object) return false;
    std::map<std::wstring, std::wstring> titles;
    for (const auto& entry : title->Object)
    {
        if (entry.second.Kind != SamandarinJson::Value::Type::String) continue;
        titles.insert(std::make_pair(entry.first, entry.second.Text));
    }
    return BuildNewsletterAnnotation(schema, RequiredString(object, L"validFrom"), RequiredString(object, L"validTo"),
                                     RequiredString(object, L"url"), titles, annotation);
}

bool ParseNewsletterDocument(const std::string& utf8, std::vector<NewsletterAnnotation>* items)
{
    if (items == nullptr) return false;
    items->clear();
    SamandarinJson::Value root;
    if (!SamandarinJson::ParseUtf8(utf8, &root, nullptr) ||
        root.Kind != SamandarinJson::Value::Type::Object)
        return false;
    int schema = 0;
    if (!ParseNewsletterSchemaVersion(SchemaText(root.Find(L"schemaVersion")), &schema)) return false;
    const SamandarinJson::Value* list = root.Find(L"items");
    if (list != nullptr)
    {
        if (list->Kind != SamandarinJson::Value::Type::Array) return false;
        for (const SamandarinJson::Value& element : list->Array)
        {
            if (items->size() >= kNewsletterStoredItemLimit) break;
            if (element.Kind != SamandarinJson::Value::Type::Object) continue;
            NewsletterAnnotation item;
            if (ParseNewsletterItem(element, schema, &item)) items->push_back(std::move(item));
        }
        return true;
    }
    NewsletterAnnotation single;
    if (!ParseNewsletterItem(root, schema, &single)) return false;
    items->push_back(std::move(single));
    return true;
}

bool DownloadNewsletter(std::vector<NewsletterAnnotation>* items, volatile LONG* cancelFlag)
{
    if (items == nullptr || IsCancelled(cancelFlag)) return false;
    HttpResponse response;
    std::wstring error;
    if (!HttpGet(kNewsletterAnnotationUrl, kNewsletterMaximumBytes, &response, &error, cancelFlag, true, true) ||
        response.StatusCode != 200)
        return false;
    return ParseNewsletterDocument(response.Body, items);
}

void StoreNewsletterResult(bool succeeded, const std::vector<NewsletterAnnotation>& items)
{
    AcquireSRWLockExclusive(&gNewsletter.Lock);
    if (succeeded)
    {
        gNewsletter.Items = items;
        gNewsletter.HasAnnotation = true;
    }
    gNewsletter.NextFetchTick = GetTickCount64() +
                                (succeeded ? kNewsletterSuccessIntervalMs : kNewsletterFailureIntervalMs);
    gNewsletter.RefreshQueued = false;
    ReleaseSRWLockExclusive(&gNewsletter.Lock);
}

std::vector<std::wstring> CurrentLanguageCandidates()
{
    std::vector<std::wstring> candidates;
    if (HLanguage != nullptr)
    {
        const std::wstring language = GetFileNameWithoutExtension(GetModulePath(HLanguage));
        if (!language.empty()) candidates.push_back(language);
    }
    candidates.push_back(L"english");
    return candidates;
}

bool CopyMenuTitle(const std::wstring& title, wchar_t* buffer, int titleCch)
{
    if (buffer == nullptr || titleCch <= 1 || title.empty() || title.size() >= static_cast<std::size_t>(titleCch))
        return false;
    for (std::size_t index = 0; index < title.size(); ++index)
        buffer[index] = title[index];
    buffer[title.size()] = L'\0';
    return true;
}

std::vector<NewsletterAnnotation> CurrentActiveItems(std::size_t limit)
{
    const std::uint64_t now = CurrentFileTime();
    AcquireSRWLockShared(&gNewsletter.Lock);
    std::vector<NewsletterAnnotation> active;
    if (gNewsletter.HasAnnotation)
        active = SelectActiveNewsletterItems(gNewsletter.Items, now, limit);
    ReleaseSRWLockShared(&gNewsletter.Lock);
    return active;
}

std::wstring CurrentMenuTitle()
{
    const std::vector<NewsletterAnnotation> active = CurrentActiveItems(1);
    if (active.empty()) return std::wstring();
    return ResolveNewsletterTitle(active.front(), CurrentLanguageCandidates());
}

std::wstring CurrentNewsletterUrl()
{
    const std::vector<NewsletterAnnotation> active = CurrentActiveItems(1);
    if (active.empty()) return std::wstring();
    return active.front().Url;
}

bool LaunchNewsletterUrl(HWND owner, const std::wstring& url)
{
    if (!IsNewsletterUrlAllowed(url)) return false;
    const HINSTANCE result = ShellExecuteW(owner, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32)
    {
        if (SalamanderGeneral != nullptr)
        {
            SalamanderGeneral->SalMessageBox(owner, LoadStr(IDS_OPEN_BROWSER_ERROR), LoadStr(IDS_PLUGINNAME),
                                             MB_OK | MB_ICONERROR);
        }
        return false;
    }
    return true;
}
} // namespace

void Newsletter_Fetch(volatile LONG* cancelFlag)
{
    std::vector<NewsletterAnnotation> items;
    const bool succeeded = DownloadNewsletter(&items, cancelFlag);
    StoreNewsletterResult(succeeded, items);
}

bool Newsletter_ClaimRefresh()
{
    const ULONGLONG now = GetTickCount64();
    AcquireSRWLockExclusive(&gNewsletter.Lock);
    const bool due = !gNewsletter.RefreshQueued &&
                     (gNewsletter.NextFetchTick == 0 || now >= gNewsletter.NextFetchTick);
    if (due) gNewsletter.RefreshQueued = true;
    ReleaseSRWLockExclusive(&gNewsletter.Lock);
    return due;
}

void Newsletter_ReleaseRefreshClaim()
{
    AcquireSRWLockExclusive(&gNewsletter.Lock);
    gNewsletter.RefreshQueued = false;
    ReleaseSRWLockExclusive(&gNewsletter.Lock);
}

bool QueryNewsletterMenuTitle(wchar_t* title, int titleCch)
{
    const std::wstring text = CurrentMenuTitle();
    NativeUpdater_QueueNewsletterFetch();
    return CopyMenuTitle(text, title, titleCch);
}

int QueryNewsletterMenuItems(wchar_t* titles, int titleCapacity, int capacity)
{
    if (titles == nullptr || titleCapacity <= 1 || capacity <= 0)
    {
        NativeUpdater_QueueNewsletterFetch();
        return 0;
    }
    if (static_cast<std::size_t>(capacity) > kNewsletterMenuItemLimit)
        capacity = static_cast<int>(kNewsletterMenuItemLimit);

    const std::vector<std::wstring> candidates = CurrentLanguageCandidates();
    const std::uint64_t now = CurrentFileTime();
    int written = 0;
    AcquireSRWLockExclusive(&gNewsletter.Lock);
    gNewsletter.MenuUrls.clear();
    if (gNewsletter.HasAnnotation)
    {
        const std::vector<NewsletterAnnotation> active =
            SelectActiveNewsletterItems(gNewsletter.Items, now, static_cast<std::size_t>(capacity));
        for (const NewsletterAnnotation& item : active)
        {
            const std::wstring title = ResolveNewsletterTitle(item, candidates);
            if (title.empty() || title.size() >= static_cast<std::size_t>(titleCapacity)) continue;
            wchar_t* slot = titles + static_cast<std::size_t>(written) * static_cast<std::size_t>(titleCapacity);
            for (std::size_t index = 0; index < title.size(); ++index)
                slot[index] = title[index];
            slot[title.size()] = L'\0';
            gNewsletter.MenuUrls.push_back(item.Url);
            ++written;
        }
    }
    ReleaseSRWLockExclusive(&gNewsletter.Lock);
    NativeUpdater_QueueNewsletterFetch();
    return written;
}

bool OpenNewsletter(HWND owner)
{
    return LaunchNewsletterUrl(owner, CurrentNewsletterUrl());
}

bool OpenNewsletterItem(HWND owner, int index)
{
    std::wstring url;
    AcquireSRWLockShared(&gNewsletter.Lock);
    if (index >= 0 && static_cast<std::size_t>(index) < gNewsletter.MenuUrls.size())
        url = gNewsletter.MenuUrls[static_cast<std::size_t>(index)];
    ReleaseSRWLockShared(&gNewsletter.Lock);
    return LaunchNewsletterUrl(owner, url);
}
} // namespace SamandarinNative

extern "C" __declspec(dllexport) BOOL __stdcall Samandarin_QueryNewsletterMenuTitle(wchar_t* title, int titleCch)
{
    CSamandarinNativeCall nativeCall;
    if (!nativeCall.IsAllowed()) return FALSE;
    return SamandarinNative::QueryNewsletterMenuTitle(title, titleCch) ? TRUE : FALSE;
}

extern "C" __declspec(dllexport) int __stdcall Samandarin_QueryNewsletterMenuItems(wchar_t* titles, int titleCapacity,
                                                                                   int capacity)
{
    CSamandarinNativeCall nativeCall;
    if (!nativeCall.IsAllowed()) return 0;
    return SamandarinNative::QueryNewsletterMenuItems(titles, titleCapacity, capacity);
}

extern "C" __declspec(dllexport) BOOL __stdcall Samandarin_OpenNewsletter(HWND owner)
{
    CSamandarinNativeCall nativeCall;
    if (!nativeCall.IsAllowed()) return FALSE;
    return SamandarinNative::OpenNewsletter(owner) ? TRUE : FALSE;
}

extern "C" __declspec(dllexport) BOOL __stdcall Samandarin_OpenNewsletterItem(HWND owner, int index)
{
    CSamandarinNativeCall nativeCall;
    if (!nativeCall.IsAllowed()) return FALSE;
    return SamandarinNative::OpenNewsletterItem(owner, index) ? TRUE : FALSE;
}
