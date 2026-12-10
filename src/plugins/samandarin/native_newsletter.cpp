// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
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
    NewsletterAnnotation Annotation;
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

bool ParseNewsletterDocument(const std::string& utf8, NewsletterAnnotation* annotation)
{
    if (annotation == nullptr) return false;
    SamandarinJson::Value root;
    if (!SamandarinJson::ParseUtf8(utf8, &root, nullptr) ||
        root.Kind != SamandarinJson::Value::Type::Object)
        return false;
    int schema = 0;
    if (!ParseNewsletterSchemaVersion(SchemaText(root.Find(L"schemaVersion")), &schema)) return false;
    const SamandarinJson::Value* title = root.Find(L"title");
    if (title == nullptr || title->Kind != SamandarinJson::Value::Type::Object) return false;
    std::map<std::wstring, std::wstring> titles;
    for (const auto& entry : title->Object)
    {
        if (entry.second.Kind != SamandarinJson::Value::Type::String) continue;
        titles.insert(std::make_pair(entry.first, entry.second.Text));
    }
    return BuildNewsletterAnnotation(schema, RequiredString(root, L"validFrom"), RequiredString(root, L"validTo"),
                                     RequiredString(root, L"url"), titles, annotation);
}

bool DownloadNewsletter(NewsletterAnnotation* annotation, volatile LONG* cancelFlag)
{
    if (annotation == nullptr || IsCancelled(cancelFlag)) return false;
    HttpResponse response;
    std::wstring error;
    if (!HttpGet(kNewsletterAnnotationUrl, kNewsletterMaximumBytes, &response, &error, cancelFlag, true, true) ||
        response.StatusCode != 200)
        return false;
    return ParseNewsletterDocument(response.Body, annotation);
}

void StoreNewsletterResult(bool succeeded, const NewsletterAnnotation& annotation)
{
    AcquireSRWLockExclusive(&gNewsletter.Lock);
    if (succeeded)
    {
        gNewsletter.Annotation = annotation;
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

std::wstring CurrentMenuTitle()
{
    const std::vector<std::wstring> candidates = CurrentLanguageCandidates();
    const std::uint64_t now = CurrentFileTime();
    AcquireSRWLockShared(&gNewsletter.Lock);
    std::wstring title;
    if (gNewsletter.HasAnnotation && IsNewsletterActive(gNewsletter.Annotation, now))
        title = ResolveNewsletterTitle(gNewsletter.Annotation, candidates);
    ReleaseSRWLockShared(&gNewsletter.Lock);
    return title;
}

std::wstring CurrentNewsletterUrl()
{
    const std::uint64_t now = CurrentFileTime();
    AcquireSRWLockShared(&gNewsletter.Lock);
    std::wstring url;
    if (gNewsletter.HasAnnotation && IsNewsletterActive(gNewsletter.Annotation, now))
        url = gNewsletter.Annotation.Url;
    ReleaseSRWLockShared(&gNewsletter.Lock);
    return url;
}
} // namespace

void Newsletter_Fetch(volatile LONG* cancelFlag)
{
    NewsletterAnnotation annotation;
    const bool succeeded = DownloadNewsletter(&annotation, cancelFlag);
    StoreNewsletterResult(succeeded, annotation);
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

bool OpenNewsletter(HWND owner)
{
    const std::wstring url = CurrentNewsletterUrl();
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
} // namespace SamandarinNative

extern "C" __declspec(dllexport) BOOL __stdcall Samandarin_QueryNewsletterMenuTitle(wchar_t* title, int titleCch)
{
    CSamandarinNativeCall nativeCall;
    if (!nativeCall.IsAllowed()) return FALSE;
    return SamandarinNative::QueryNewsletterMenuTitle(title, titleCch) ? TRUE : FALSE;
}

extern "C" __declspec(dllexport) BOOL __stdcall Samandarin_OpenNewsletter(HWND owner)
{
    CSamandarinNativeCall nativeCall;
    if (!nativeCall.IsAllowed()) return FALSE;
    return SamandarinNative::OpenNewsletter(owner) ? TRUE : FALSE;
}

#if defined(_M_IX86)
#pragma comment(linker, "/EXPORT:Samandarin_QueryNewsletterMenuTitle=_Samandarin_QueryNewsletterMenuTitle@8")
#pragma comment(linker, "/EXPORT:Samandarin_OpenNewsletter=_Samandarin_OpenNewsletter@4")
#endif
