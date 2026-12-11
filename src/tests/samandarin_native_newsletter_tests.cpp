// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Check that several newsletter items keep their published order. | Expired entries must not hide or reorder the ones that are still valid. | | Grok 4.7 |
// | 2026-12-10 | Keep the surrogate-pair title check inside the 128-character limit. | The Win32 test placed the pair after the limit and expected it to remain. | | Grok 4.7 |
// | 2026-12-10 | Check newsletter validity, language fallback and https links. | The Help item must follow the annotation window and the active language. | | Grok 4.7 |

#include "../plugins/samandarin/native_newsletter_policy.h"

#include <cstdio>
#include <initializer_list>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace
{
int Checks = 0;
int Failures = 0;

void Check(bool passed, const char* description)
{
    ++Checks;
    if (passed) return;
    ++Failures;
    std::fprintf(stderr, "FAIL: %s\n", description);
}

bool Instant(const wchar_t* text, SamandarinNative::NewsletterInstantKind kind, std::uint64_t* value)
{
    return SamandarinNative::ParseNewsletterInstant(text, kind, value);
}

SamandarinNative::NewsletterAnnotation Annotation(const wchar_t* from, const wchar_t* to, const wchar_t* url,
                                                  std::initializer_list<std::pair<const wchar_t*, const wchar_t*>> titles)
{
    std::map<std::wstring, std::wstring> localized;
    for (const auto& title : titles)
        localized[title.first] = title.second;
    SamandarinNative::NewsletterAnnotation annotation;
    Check(SamandarinNative::BuildNewsletterAnnotation(1, from, to, url, localized, &annotation),
          "a well-formed annotation is accepted");
    return annotation;
}
} // namespace

int main()
{
    using SamandarinNative::BuildNewsletterAnnotation;
    using SamandarinNative::IsNewsletterActive;
    using SamandarinNative::IsNewsletterUrlAllowed;
    using SamandarinNative::NewsletterAnnotation;
    using SamandarinNative::NewsletterInstantKind;
    using SamandarinNative::NormalizeNewsletterLanguage;
    using SamandarinNative::ParseNewsletterSchemaVersion;
    using SamandarinNative::ResolveNewsletterTitle;
    using SamandarinNative::SanitizeNewsletterTitle;
    using SamandarinNative::SelectActiveNewsletterItems;

    std::uint64_t epoch = 1;
    Check(Instant(L"1970-01-01T00:00:00Z", NewsletterInstantKind::Start, &epoch) &&
              epoch == 116444736000000000ULL,
          "the Unix epoch converts to the Windows FILETIME epoch");
    std::uint64_t windowsEpoch = 1;
    Check(Instant(L"1601-01-01T00:00:00Z", NewsletterInstantKind::Start, &windowsEpoch) && windowsEpoch == 0,
          "the Windows FILETIME epoch is midnight on 1601-01-01");

    std::uint64_t dayStart = 0;
    std::uint64_t dayEnd = 0;
    std::uint64_t nextDay = 0;
    Check(Instant(L"2026-12-10", NewsletterInstantKind::Start, &dayStart) &&
              Instant(L"2026-12-10", NewsletterInstantKind::End, &dayEnd) &&
              Instant(L"2026-12-11T00:00:00Z", NewsletterInstantKind::Start, &nextDay) &&
              dayEnd + 1 == nextDay && dayStart < dayEnd,
          "a calendar date covers that UTC day through its last 100-nanosecond tick");

    std::uint64_t zulu = 0;
    std::uint64_t offset = 0;
    std::uint64_t previousEvening = 0;
    Check(Instant(L"2026-12-10T01:00:00+01:00", NewsletterInstantKind::Start, &offset) &&
              Instant(L"2026-12-10T00:00:00Z", NewsletterInstantKind::Start, &zulu) && offset == zulu,
          "a positive offset is converted to UTC");
    Check(Instant(L"2026-12-10T00:30:00+01:00", NewsletterInstantKind::Start, &offset) &&
              Instant(L"2026-12-09T23:30:00Z", NewsletterInstantKind::Start, &previousEvening) &&
              offset == previousEvening,
          "an offset can move the instant to the previous UTC day");

    std::uint64_t whole = 0;
    std::uint64_t half = 0;
    Check(Instant(L"1970-01-01T00:00:00Z", NewsletterInstantKind::Start, &whole) &&
              Instant(L"1970-01-01T00:00:00.5Z", NewsletterInstantKind::End, &half) &&
              half == whole + 5000000ULL,
          "a one-digit fraction fills the remaining 100-nanosecond places");

    Check(Instant(L"2024-02-29", NewsletterInstantKind::Start, &whole) &&
              Instant(L"2000-02-29", NewsletterInstantKind::Start, &whole),
          "leap days are accepted in leap years");
    Check(!Instant(L"2023-02-29", NewsletterInstantKind::Start, &whole) &&
              !Instant(L"1900-02-29", NewsletterInstantKind::Start, &whole) &&
              !Instant(L"1970-13-01", NewsletterInstantKind::Start, &whole) &&
              !Instant(L"1970-01-01T24:00:00Z", NewsletterInstantKind::Start, &whole) &&
              !Instant(L"1970-01-01T00:00:00", NewsletterInstantKind::Start, &whole) &&
              !Instant(L"1970-01-01T00:00:00+1:00", NewsletterInstantKind::Start, &whole),
          "impossible dates and timestamps without a zone are rejected");

    Check(NormalizeNewsletterLanguage(L"cs") == L"czech" &&
              NormalizeNewsletterLanguage(L"zh-TW") == L"chinesetraditional" &&
              NormalizeNewsletterLanguage(L"pt-BR") == L"portuguese" &&
              NormalizeNewsletterLanguage(L"slo") == L"slovak" &&
              NormalizeNewsletterLanguage(L"sl") == L"slovenian" &&
              NormalizeNewsletterLanguage(L"english.slg") == L"english",
          "language aliases use the Salamander language names");
    int schema = 0;
    Check(ParseNewsletterSchemaVersion(L"1", &schema) && schema == 1 &&
              ParseNewsletterSchemaVersion(L" 1 ", &schema) &&
              !ParseNewsletterSchemaVersion(L"2", &schema) &&
              !ParseNewsletterSchemaVersion(L"1.0", &schema),
          "only annotation schema 1 is accepted");

    Check(SanitizeNewsletterTitle(L" Hello\r\n\tworld ") == L"Hello world",
          "menu titles collapse whitespace and line breaks");
    Check(SanitizeNewsletterTitle(L"&").empty() && SanitizeNewsletterTitle(L"&&") == L"&&",
          "a mnemonic marker alone is not a title, while a doubled ampersand is visible");
    std::wstring limited(128, L'A');
    limited.push_back(static_cast<wchar_t>(0xD83D));
    limited.push_back(static_cast<wchar_t>(0xDE00));
    const std::wstring truncated = SanitizeNewsletterTitle(limited);
    Check(truncated.size() == 128 && truncated.back() == L'A',
          "title truncation does not keep a surrogate pair past the limit");
    if (sizeof(wchar_t) == 2)
    {
        std::wstring pair(127, L'A');
        pair.push_back(static_cast<wchar_t>(0xD83D));
        pair.push_back(static_cast<wchar_t>(0xDE00));
        const std::wstring kept = SanitizeNewsletterTitle(pair);
        Check(kept.size() == 129 && SamandarinNative::IsUtf16HighSurrogate(kept[127]) &&
                  SamandarinNative::IsUtf16LowSurrogate(kept[128]),
              "a surrogate pair inside the title limit stays together");
        std::wstring broken = L"A";
        broken.push_back(static_cast<wchar_t>(0xD83D));
        broken += L"B";
        Check(SanitizeNewsletterTitle(broken) == L"AB", "an unpaired surrogate is removed");
    }

    Check(IsNewsletterUrlAllowed(L"https://samandarin.krtkovo.eu/newsletter/example?lang=cs") &&
              !IsNewsletterUrlAllowed(L"http://samandarin.krtkovo.eu/newsletter") &&
              !IsNewsletterUrlAllowed(L"https://user:secret@samandarin.krtkovo.eu/newsletter") &&
              !IsNewsletterUrlAllowed(L"javascript:alert(1)") &&
              !IsNewsletterUrlAllowed(L"https://samandarin.krtkovo.eu/news letter"),
          "only absolute https addresses without credentials are links");

    const NewsletterAnnotation december = Annotation(
        L"2026-12-01", L"2026-12-31", L"https://samandarin.krtkovo.eu/newsletter/example",
        {{L"english", L"&What's new"}, {L"cs", L"&Co je nového"}, {L"czech", L"&Česky"}});
    std::uint64_t during = 0;
    std::uint64_t before = 0;
    std::uint64_t after = 0;
    std::uint64_t first = 0;
    std::uint64_t last = 0;
    Check(Instant(L"2026-12-10T12:00:00Z", NewsletterInstantKind::Start, &during) &&
              Instant(L"2026-11-30T23:59:59Z", NewsletterInstantKind::Start, &before) &&
              Instant(L"2027-01-01T00:00:00Z", NewsletterInstantKind::Start, &after) &&
              Instant(L"2026-12-01T00:00:00Z", NewsletterInstantKind::Start, &first) &&
              Instant(L"2026-12-31", NewsletterInstantKind::End, &last),
          "the December sample instants parse");
    Check(IsNewsletterActive(december, during) && IsNewsletterActive(december, first) &&
              IsNewsletterActive(december, last) && !IsNewsletterActive(december, before) &&
              !IsNewsletterActive(december, after),
          "the annotation is visible only inside its inclusive UTC window");
    Check(ResolveNewsletterTitle(december, {L"czech"}) == L"&Česky" &&
              ResolveNewsletterTitle(december, {L"cs"}) == L"&Česky",
          "an explicit language name wins over its alias");
    Check(ResolveNewsletterTitle(december, {L"klingon"}) == L"&What's new",
          "an unknown language falls back to English");

    std::map<std::wstring, std::wstring> czechOnly;
    czechOnly[L"czech"] = L"&Co je nového";
    NewsletterAnnotation czechAnnotation;
    Check(BuildNewsletterAnnotation(1, L"2026-12-01", L"2026-12-31",
                                    L"https://samandarin.krtkovo.eu/newsletter/example", czechOnly,
                                    &czechAnnotation) &&
              ResolveNewsletterTitle(czechAnnotation, {L"english"}) == L"&Co je nového",
          "a missing English title falls back to another available title");

    NewsletterAnnotation rejected;
    std::map<std::wstring, std::wstring> english;
    english[L"english"] = L"&What's new";
    Check(!BuildNewsletterAnnotation(2, L"2026-12-01", L"2026-12-31",
                                     L"https://samandarin.krtkovo.eu/newsletter/example", english, &rejected) &&
              !BuildNewsletterAnnotation(1, L"2026-12-31", L"2026-12-01",
                                         L"https://samandarin.krtkovo.eu/newsletter/example", english, &rejected) &&
              !BuildNewsletterAnnotation(1, L"2026-12-01", L"2026-12-31", L"http://example.com", english, &rejected) &&
              !BuildNewsletterAnnotation(1, L"2026-12-01", L"2026-12-31",
                                         L"https://samandarin.krtkovo.eu/newsletter/example",
                                         std::map<std::wstring, std::wstring>{{L"english", L"&"}}, &rejected),
          "a future schema, reversed window, insecure link or empty title is ignored");

    const NewsletterAnnotation notes = Annotation(
        L"2026-12-15", L"2027-01-15", L"https://samandarin.krtkovo.eu/newsletter/notes",
        {{L"english", L"&Release notes"}});
    const NewsletterAnnotation past = Annotation(
        L"2026-11-01", L"2026-11-30", L"https://samandarin.krtkovo.eu/newsletter/past",
        {{L"english", L"&Past"}});
    std::uint64_t december20 = 0;
    Check(Instant(L"2026-12-20T12:00:00Z", NewsletterInstantKind::Start, &december20),
          "20 December 2026 parses");
    const std::vector<NewsletterAnnotation> fileItems = {december, past, notes, december};
    const std::vector<NewsletterAnnotation> shown = SelectActiveNewsletterItems(fileItems, december20, 16);
    Check(shown.size() == 3 && shown[0].Url == december.Url && shown[1].Url == notes.Url &&
              shown[2].Url == december.Url,
          "active items stay in annotation order and an expired item is skipped");
    const std::vector<NewsletterAnnotation> capped = SelectActiveNewsletterItems(fileItems, december20, 2);
    Check(capped.size() == 2 && capped[0].Url == december.Url && capped[1].Url == notes.Url,
          "the menu keeps only the first active items");
    Check(SelectActiveNewsletterItems(fileItems, december20, 0).empty(),
          "a zero menu limit shows nothing");

    std::printf("Samandarin newsletter annotation: %d checks, %d failures\n", Checks, Failures);
    return Failures == 0 ? 0 : 1;
}
