// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Keep several newsletter items and choose the active ones in file order. | The Help menu can show every annotation that is valid now. | | Grok 4.7 |
// | 2026-12-10 | Decide when a newsletter annotation is valid and which title to show. | The Help menu can show one localized item without downloading the annotation itself. | | Grok 4.7 |
#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <string>
#include <vector>

namespace SamandarinNative
{
constexpr int kNewsletterSchemaVersion = 1;
constexpr std::size_t kNewsletterTitleLimit = 128;
constexpr std::size_t kNewsletterUrlLimit = 2048;
constexpr std::size_t kNewsletterMenuItemLimit = 64;
constexpr std::size_t kNewsletterStoredItemLimit = 64;

enum class NewsletterInstantKind
{
    Start,
    End,
};

struct NewsletterAnnotation
{
    std::uint64_t ValidFrom = 0;
    std::uint64_t ValidTo = 0;
    std::wstring Url;
    std::map<std::wstring, std::wstring> Titles;
};

inline bool IsNewsletterDigit(wchar_t character)
{
    return character >= L'0' && character <= L'9';
}

inline std::wstring TrimNewsletterText(std::wstring value)
{
    const std::size_t first = value.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) return std::wstring();
    const std::size_t last = value.find_last_not_of(L" \t\r\n");
    return value.substr(first, last - first + 1);
}

inline wchar_t LowerNewsletterAscii(wchar_t character)
{
    return character >= L'A' && character <= L'Z'
               ? static_cast<wchar_t>(character - L'A' + L'a')
               : character;
}

inline std::wstring FoldNewsletterLanguage(std::wstring value)
{
    std::wstring folded;
    folded.reserve(value.size());
    for (wchar_t character : value)
    {
        if (character == L'-' || character == L'_' || character == L' ' || character == L'.')
            continue;
        folded.push_back(LowerNewsletterAscii(character));
    }
    return folded;
}

inline std::wstring CanonicalNewsletterLanguage(const std::wstring& folded)
{
    if (folded == L"en" || folded == L"eng" || folded == L"english") return L"english";
    if (folded == L"cs" || folded == L"cz" || folded == L"ces" || folded == L"cze" || folded == L"czech")
        return L"czech";
    if (folded == L"sk" || folded == L"slk" || folded == L"slo" || folded == L"slovak") return L"slovak";
    if (folded == L"sl" || folded == L"slv" || folded == L"slovenian") return L"slovenian";
    if (folded == L"de" || folded == L"deu" || folded == L"ger" || folded == L"german") return L"german";
    if (folded == L"fr" || folded == L"fra" || folded == L"fre" || folded == L"french") return L"french";
    if (folded == L"nl" || folded == L"nld" || folded == L"dut" || folded == L"dutch") return L"dutch";
    if (folded == L"hu" || folded == L"hun" || folded == L"hungarian") return L"hungarian";
    if (folded == L"ro" || folded == L"ron" || folded == L"rum" || folded == L"romanian") return L"romanian";
    if (folded == L"ru" || folded == L"rus" || folded == L"russian") return L"russian";
    if (folded == L"es" || folded == L"spa" || folded == L"spanish") return L"spanish";
    if (folded == L"pt" || folded == L"por" || folded == L"ptbr" || folded == L"ptpt" || folded == L"portuguese")
        return L"portuguese";
    if (folded == L"pl" || folded == L"pol" || folded == L"polish") return L"polish";
    if (folded == L"it" || folded == L"ita" || folded == L"italian") return L"italian";
    if (folded == L"sv" || folded == L"swe" || folded == L"swedish") return L"swedish";
    if (folded == L"da" || folded == L"dan" || folded == L"danish") return L"danish";
    if (folded == L"nb" || folded == L"nn" || folded == L"no" || folded == L"nob" || folded == L"nno" ||
        folded == L"nor" || folded == L"nbno" || folded == L"nnno" || folded == L"norwegian")
        return L"norwegian";
    if (folded == L"fi" || folded == L"fin" || folded == L"finnish") return L"finnish";
    if (folded == L"tr" || folded == L"tur" || folded == L"turkish") return L"turkish";
    if (folded == L"el" || folded == L"ell" || folded == L"gre" || folded == L"greek") return L"greek";
    if (folded == L"bg" || folded == L"bul" || folded == L"bulgarian") return L"bulgarian";
    if (folded == L"uk" || folded == L"ukr" || folded == L"ukrainian") return L"ukrainian";
    if (folded == L"hr" || folded == L"hrv" || folded == L"croatian") return L"croatian";
    if (folded == L"ca" || folded == L"cat" || folded == L"catalan") return L"catalan";
    if (folded == L"ar" || folded == L"ara" || folded == L"arabic") return L"arabic";
    if (folded == L"he" || folded == L"heb" || folded == L"iw" || folded == L"hebrew") return L"hebrew";
    if (folded == L"ja" || folded == L"jpn" || folded == L"japanese") return L"japanese";
    if (folded == L"ko" || folded == L"kor" || folded == L"korean") return L"korean";
    if (folded == L"vi" || folded == L"vie" || folded == L"vietnamese") return L"vietnamese";
    if (folded == L"id" || folded == L"ind" || folded == L"indonesian") return L"indonesian";
    if (folded == L"lt" || folded == L"lit" || folded == L"lithuanian") return L"lithuanian";
    if (folded == L"zh" || folded == L"zho" || folded == L"chi" || folded == L"chs" || folded == L"zhcn" ||
        folded == L"zhhans" || folded == L"chinese" || folded == L"chinesesimplified")
        return L"chinesesimplified";
    if (folded == L"zht" || folded == L"zhtw" || folded == L"zhhk" || folded == L"zhhant" || folded == L"cht" ||
        folded == L"chinesetraditional")
        return L"chinesetraditional";
    return folded;
}

inline std::wstring NormalizeNewsletterLanguage(std::wstring value)
{
    value = TrimNewsletterText(std::move(value));
    if (value.size() >= 4 && LowerNewsletterAscii(value[value.size() - 4]) == L'.' &&
        LowerNewsletterAscii(value[value.size() - 3]) == L's' &&
        LowerNewsletterAscii(value[value.size() - 2]) == L'l' &&
        LowerNewsletterAscii(value[value.size() - 1]) == L'g')
        value.resize(value.size() - 4);
    return CanonicalNewsletterLanguage(FoldNewsletterLanguage(std::move(value)));
}

inline bool IsNewsletterLeapYear(int year)
{
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

inline int NewsletterDaysInMonth(int year, int month)
{
    static const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && IsNewsletterLeapYear(year)) return 29;
    return days[month];
}

inline bool ReadNewsletterDigits(const std::wstring& text, std::size_t* position, int count, int* value)
{
    if (position == nullptr || value == nullptr || count <= 0) return false;
    if (*position + static_cast<std::size_t>(count) > text.size()) return false;
    int parsed = 0;
    for (int index = 0; index < count; ++index)
    {
        const wchar_t character = text[*position + static_cast<std::size_t>(index)];
        if (!IsNewsletterDigit(character)) return false;
        parsed = parsed * 10 + static_cast<int>(character - L'0');
    }
    *position += static_cast<std::size_t>(count);
    *value = parsed;
    return true;
}

inline bool CivilDateToFileTime(int year, int month, int day, int hour, int minute, int second,
                                int ticks100ns, std::uint64_t* fileTime)
{
    if (fileTime == nullptr || year < 1601 || year > 9999 || month < 1 || month > 12) return false;
    if (day < 1 || day > NewsletterDaysInMonth(year, month)) return false;
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) return false;
    if (ticks100ns < 0 || ticks100ns >= 10000000) return false;

    int shiftedYear = year;
    const unsigned int shiftedMonth = static_cast<unsigned int>(month);
    shiftedYear -= shiftedMonth <= 2 ? 1 : 0;
    const int era = (shiftedYear >= 0 ? shiftedYear : shiftedYear - 399) / 400;
    const unsigned int yearOfEra = static_cast<unsigned int>(shiftedYear - era * 400);
    const unsigned int dayOfYear =
        (153u * (shiftedMonth + (shiftedMonth > 2 ? static_cast<unsigned int>(-3) : 9u)) + 2u) / 5u +
        static_cast<unsigned int>(day) - 1u;
    const unsigned int dayOfEra = yearOfEra * 365u + yearOfEra / 4u - yearOfEra / 100u + dayOfYear;
    const long long unixDays = static_cast<long long>(era) * 146097LL + static_cast<long long>(dayOfEra) - 719468LL;
    const long long unixSeconds = unixDays * 86400LL + static_cast<long long>(hour) * 3600LL +
                                  static_cast<long long>(minute) * 60LL + second;
    const long long fileSeconds = unixSeconds + 11644473600LL;
    if (fileSeconds < 0) return false;
    *fileTime = static_cast<std::uint64_t>(fileSeconds) * 10000000ULL + static_cast<unsigned int>(ticks100ns);
    return true;
}

inline bool AddNewsletterFileTimeMinutes(std::uint64_t value, int minutes, std::uint64_t* result)
{
    if (result == nullptr) return false;
    const long long delta = static_cast<long long>(minutes) * 60LL * 10000000LL;
    if (delta >= 0)
    {
        const auto addend = static_cast<std::uint64_t>(delta);
        if (value > (std::numeric_limits<std::uint64_t>::max)() - addend) return false;
        *result = value + addend;
        return true;
    }
    const auto subtract = static_cast<std::uint64_t>(-delta);
    if (value < subtract) return false;
    *result = value - subtract;
    return true;
}

inline bool ParseNewsletterInstant(const std::wstring& text, NewsletterInstantKind kind, std::uint64_t* fileTime)
{
    if (fileTime == nullptr) return false;
    const std::wstring value = TrimNewsletterText(text);
    std::size_t position = 0;
    int year = 0;
    int month = 0;
    int day = 0;
    if (!ReadNewsletterDigits(value, &position, 4, &year) || position >= value.size() || value[position++] != L'-' ||
        !ReadNewsletterDigits(value, &position, 2, &month) || position >= value.size() || value[position++] != L'-' ||
        !ReadNewsletterDigits(value, &position, 2, &day))
        return false;

    int hour = 0;
    int minute = 0;
    int second = 0;
    int ticks = 0;
    int offsetMinutes = 0;
    if (position == value.size())
    {
        if (kind == NewsletterInstantKind::End)
        {
            hour = 23;
            minute = 59;
            second = 59;
            ticks = 9999999;
        }
    }
    else
    {
        const wchar_t separator = value[position++];
        if (separator != L'T' && separator != L't') return false;
        if (!ReadNewsletterDigits(value, &position, 2, &hour) || position >= value.size() || value[position++] != L':' ||
            !ReadNewsletterDigits(value, &position, 2, &minute) || position >= value.size() || value[position++] != L':' ||
            !ReadNewsletterDigits(value, &position, 2, &second))
            return false;
        if (position < value.size() && value[position] == L'.')
        {
            ++position;
            int digits = 0;
            if (position >= value.size() || !IsNewsletterDigit(value[position])) return false;
            while (position < value.size() && IsNewsletterDigit(value[position]))
            {
                if (digits < 7) ticks = ticks * 10 + static_cast<int>(value[position] - L'0');
                ++position;
                ++digits;
            }
            while (digits < 7)
            {
                ticks *= 10;
                ++digits;
            }
        }
        if (position >= value.size()) return false;
        const wchar_t zone = value[position++];
        if (zone == L'Z' || zone == L'z')
        {
            if (position != value.size()) return false;
        }
        else if (zone == L'+' || zone == L'-')
        {
            int offsetHour = 0;
            int offsetMinute = 0;
            if (!ReadNewsletterDigits(value, &position, 2, &offsetHour) || position >= value.size() ||
                value[position++] != L':' || !ReadNewsletterDigits(value, &position, 2, &offsetMinute) ||
                position != value.size() || offsetHour > 23 || offsetMinute > 59)
                return false;
            offsetMinutes = offsetHour * 60 + offsetMinute;
            if (zone == L'-') offsetMinutes = -offsetMinutes;
        }
        else
            return false;
    }

    std::uint64_t local = 0;
    if (!CivilDateToFileTime(year, month, day, hour, minute, second, ticks, &local)) return false;
    return AddNewsletterFileTimeMinutes(local, -offsetMinutes, fileTime);
}

inline bool ParseNewsletterSchemaVersion(const std::wstring& text, int* schema)
{
    if (TrimNewsletterText(text) != L"1") return false;
    if (schema != nullptr) *schema = kNewsletterSchemaVersion;
    return true;
}

inline bool IsUtf16HighSurrogate(wchar_t character)
{
    return sizeof(wchar_t) == 2 && character >= 0xD800 && character <= 0xDBFF;
}

inline bool IsUtf16LowSurrogate(wchar_t character)
{
    return sizeof(wchar_t) == 2 && character >= 0xDC00 && character <= 0xDFFF;
}

inline std::wstring SanitizeNewsletterTitle(std::wstring value)
{
    std::wstring cleaned;
    cleaned.reserve(value.size());
    for (std::size_t index = 0; index < value.size();)
    {
        const wchar_t character = value[index];
        if (IsUtf16HighSurrogate(character))
        {
            if (index + 1 < value.size() && IsUtf16LowSurrogate(value[index + 1]))
            {
                cleaned.push_back(character);
                cleaned.push_back(value[index + 1]);
                index += 2;
                continue;
            }
            ++index;
            continue;
        }
        if (IsUtf16LowSurrogate(character))
        {
            ++index;
            continue;
        }
        wchar_t stored = character;
        if (stored < 0x20 || stored == 0x7F) stored = L' ';
        cleaned.push_back(stored);
        ++index;
    }

    std::wstring collapsed;
    collapsed.reserve(cleaned.size());
    bool previousSpace = false;
    for (wchar_t character : cleaned)
    {
        const bool space = character == L' ';
        if (space && previousSpace) continue;
        collapsed.push_back(character);
        previousSpace = space;
    }

    std::size_t begin = 0;
    while (begin < collapsed.size() && collapsed[begin] == L' ') ++begin;
    std::size_t end = collapsed.size();
    while (end > begin && collapsed[end - 1] == L' ') --end;
    collapsed = collapsed.substr(begin, end - begin);

    std::size_t scalars = 0;
    end = 0;
    while (end < collapsed.size() && scalars < kNewsletterTitleLimit)
    {
        if (IsUtf16HighSurrogate(collapsed[end]) && end + 1 < collapsed.size() &&
            IsUtf16LowSurrogate(collapsed[end + 1]))
            end += 2;
        else
            ++end;
        ++scalars;
    }
    collapsed.resize(end);
    while (!collapsed.empty() && collapsed.back() == L' ') collapsed.pop_back();

    bool visible = false;
    for (std::size_t index = 0; index < collapsed.size(); ++index)
    {
        if (collapsed[index] != L'&')
        {
            if (collapsed[index] != L' ') visible = true;
            continue;
        }
        if (index + 1 < collapsed.size() && collapsed[index + 1] == L'&')
        {
            visible = true;
            ++index;
        }
    }
    return visible ? collapsed : std::wstring();
}

inline bool IsNewsletterUrlAllowed(const std::wstring& url)
{
    if (url.empty() || url.size() > kNewsletterUrlLimit || url.size() < 8) return false;
    static const wchar_t prefix[] = L"https://";
    for (std::size_t index = 0; index < 8; ++index)
    {
        if (LowerNewsletterAscii(url[index]) != prefix[index]) return false;
    }
    const std::size_t hostStart = 8;
    std::size_t hostEnd = url.find_first_of(L"/?#", hostStart);
    if (hostEnd == std::wstring::npos) hostEnd = url.size();
    if (hostEnd == hostStart) return false;
    if (url.find(L'@', hostStart) < hostEnd) return false;
    for (wchar_t character : url)
    {
        if (character <= 0x20 || character == 0x7F || character == L'\\' || character == L'"' ||
            character == L'\'' || character == L'<' || character == L'>')
            return false;
    }
    return true;
}

inline bool BuildNewsletterAnnotation(int schemaVersion, const std::wstring& validFrom,
                                      const std::wstring& validTo, const std::wstring& url,
                                      const std::map<std::wstring, std::wstring>& titles,
                                      NewsletterAnnotation* annotation)
{
    if (annotation == nullptr || schemaVersion != kNewsletterSchemaVersion) return false;
    NewsletterAnnotation parsed;
    if (!ParseNewsletterInstant(validFrom, NewsletterInstantKind::Start, &parsed.ValidFrom) ||
        !ParseNewsletterInstant(validTo, NewsletterInstantKind::End, &parsed.ValidTo) ||
        parsed.ValidFrom > parsed.ValidTo)
        return false;
    parsed.Url = TrimNewsletterText(url);
    if (!IsNewsletterUrlAllowed(parsed.Url)) return false;

    struct PreparedTitle
    {
        std::wstring Canonical;
        std::wstring Title;
        bool Alias = false;
    };
    std::vector<PreparedTitle> prepared;
    prepared.reserve(titles.size());
    for (const auto& entry : titles)
    {
        const std::wstring folded = FoldNewsletterLanguage(entry.first);
        const std::wstring canonical = CanonicalNewsletterLanguage(folded);
        const std::wstring title = SanitizeNewsletterTitle(entry.second);
        if (canonical.empty() || title.empty()) continue;
        PreparedTitle item;
        item.Canonical = canonical;
        item.Title = title;
        item.Alias = folded != canonical;
        prepared.push_back(item);
    }
    for (const PreparedTitle& item : prepared)
    {
        if (!item.Alias) parsed.Titles[item.Canonical] = item.Title;
    }
    for (const PreparedTitle& item : prepared)
    {
        if (item.Alias && parsed.Titles.find(item.Canonical) == parsed.Titles.end())
            parsed.Titles[item.Canonical] = item.Title;
    }
    if (parsed.Titles.empty()) return false;
    *annotation = std::move(parsed);
    return true;
}

inline bool IsNewsletterActive(const NewsletterAnnotation& annotation, std::uint64_t nowFileTime)
{
    return !annotation.Titles.empty() && IsNewsletterUrlAllowed(annotation.Url) &&
           annotation.ValidFrom <= annotation.ValidTo && nowFileTime >= annotation.ValidFrom &&
           nowFileTime <= annotation.ValidTo;
}

inline std::vector<NewsletterAnnotation> SelectActiveNewsletterItems(
    const std::vector<NewsletterAnnotation>& items, std::uint64_t nowFileTime, std::size_t limit)
{
    std::vector<NewsletterAnnotation> active;
    for (const NewsletterAnnotation& item : items)
    {
        if (active.size() >= limit) break;
        if (IsNewsletterActive(item, nowFileTime)) active.push_back(item);
    }
    return active;
}

inline std::wstring ResolveNewsletterTitle(const NewsletterAnnotation& annotation,
                                           const std::vector<std::wstring>& languageCandidates)
{
    for (const std::wstring& candidate : languageCandidates)
    {
        const auto found = annotation.Titles.find(NormalizeNewsletterLanguage(candidate));
        if (found != annotation.Titles.end() && !found->second.empty()) return found->second;
    }
    const auto english = annotation.Titles.find(L"english");
    if (english != annotation.Titles.end() && !english->second.empty()) return english->second;
    for (const auto& entry : annotation.Titles)
    {
        if (!entry.second.empty()) return entry.second;
    }
    return std::wstring();
}
} // namespace SamandarinNative
