// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
/*
| Date | Summary | Reason | Ticket | Model |
| 2026-12-03 | Check suffix maps and plain UTF-8 wrap boundaries against full text layout. | Preserve source offsets around tabs, mixed scripts and buffer edges in long viewer lines. | https://github.com/KRtkovo-eu-AI/salamander/issues/894 | GPT-6 |
| 2026-11-04 | Assert precomposed Czech letters stay separate text elements. | Wrap used merged diacritic letters and hid characters at wrap boundaries. | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
*/

#include "../common/unicode/ViewerBomText.h"

#include <cstdio>
#include <cstdlib>
#include <string>

using Salamander::Unicode::BomEncoding;
using Salamander::Unicode::BuildTextElementMap;
using Salamander::Unicode::DecodeBytes;

namespace
{

void Check(bool condition, const char* message)
{
    if (!condition)
    {
        std::fprintf(stderr, "FAILED: %s\n", message);
        std::exit(1);
    }
}

Salamander::Unicode::DecodedRun DecodeUtf8(const std::string& text)
{
    return DecodeBytes(BomEncoding::Utf8,
                       reinterpret_cast<const std::uint8_t*>(text.data()),
                       text.size(), 0, true);
}

void CheckElementCount(const std::string& text, std::size_t expected, const char* message)
{
    Salamander::Unicode::DecodedRun run = DecodeUtf8(text);
    Check(BuildTextElementMap(run).Count() == expected, message);
}

void CheckSuffixBoundaries(const std::string& text)
{
    const auto run = DecodeUtf8(text);
    const auto full = BuildTextElementMap(run);
    for (std::size_t first = 0; first < full.Count(); ++first)
    {
        const auto suffix = BuildTextElementMap(run, full.CellStart(first));
        Check(suffix.Count() == full.Count() - first, "suffix element count must match the full line");
        for (std::size_t i = 0; i < suffix.Count(); ++i)
        {
            Check(suffix.CellStart(i) == full.CellStart(first + i) &&
                      suffix.CellEnd(i) == full.CellEnd(first + i),
                  "suffix boundaries must use the original scalar offsets");
        }
    }
    Check(BuildTextElementMap(run, run.CellCount()).Count() == 0, "empty suffix at end of line");
}

void CheckPlainUtf8WrapRows()
{
    using Salamander::Unicode::AppendPlainUtf8WrapRows;
    // Include all single-cell printable ASCII. Vary the viewport width and
    // amount of data left in the viewer's current read buffer.
    std::string text;
    for (char ch = ' '; ch <= '~'; ++ch)
    {
        if (BuildTextElementMap(DecodeUtf8(std::string("a") + ch)).Count() == 2)
            text.push_back(ch);
    }
    const std::size_t asciiSize = text.size() + 1; // count the 'e' before the accent below
    text += u8"e\u0301\t日本";
    const auto run = DecodeUtf8(text);
    const auto elements = BuildTextElementMap(run);
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(text.data());
    const std::int64_t fileOffset = 123;
    for (int columns : {1, 2, 8, 24, 95, 96})
    {
        for (std::size_t size = 0; size <= text.size(); ++size)
        {
            std::vector<std::int64_t> rows{fileOffset};
            AppendPlainUtf8WrapRows(bytes, size, columns, rows);
            // The final ASCII 'e' can combine with the accent beyond this
            // buffer. Leave its row to the full decoder at that boundary.
            const std::size_t plainSize = size < asciiSize ? size : asciiSize;
            const std::size_t expected = plainSize == 0 ? 1 : 1 + (plainSize - 1) / columns;
            Check(rows.size() == expected, "index every complete plain row, with lookahead");
            for (std::size_t i = 0; i < rows.size(); ++i)
                Check(rows[i] == fileOffset + run.RawStart[elements.CellStart(i * columns)],
                      "plain UTF-8 row must start at the full layout's raw offset");
        }
    }

    for (const std::string& tail : {std::string("\tXYZ"), std::string("\r\nXYZ"),
                                    std::string("\0XYZ", 4), std::string(u8"\u0301XYZ"),
                                    std::string("^XYZ"), std::string("`XYZ"), std::string()})
    {
        const std::string line = "abcdefgh" + tail;
        std::vector<std::int64_t> rows{fileOffset};
        AppendPlainUtf8WrapRows(reinterpret_cast<const std::uint8_t*>(line.data()), line.size(), 4, rows);
        Check(rows == std::vector<std::int64_t>({fileOffset, fileOffset + 4}),
              "tabs, EOL, combining text and EOF require full layout of the last row");
    }
}

} // namespace

int main()
{
    CheckPlainUtf8WrapRows();
    CheckSuffixBoundaries(u8"Příliš   👩‍💻   A\u0301    日");
    // Precomposed Czech letters must each be their own wrap/caret column.
    // Windows marks them C3_DIACRITIC|C3_ALPHA; merging them hid characters at
    // Internal Viewer wrap boundaries.
    CheckElementCount("pou\xC5\xBEili", 7, "precomposed Czech letters must not merge into fewer text elements");
    CheckElementCount("p\xC5\x99\xC3\xADli\xC5\xA1", 6, "příliš must count one element per letter");
    CheckElementCount("a\xCC\x81", 1, "combining acute on ASCII still forms one text element");

    // Latin NFD: A + COMBINING ACUTE ACCENT.
    CheckElementCount("A\xCC\x81", 1, "decomposed Latin letter must be one text element");

    // Hebrew SHIN + QAMATS (section 4 of the issue sample).
    CheckElementCount("\xD7\xA9\xD6\xB8", 1, "Hebrew base and niqqud must be one text element");

    // Devanagari KA + VIRAMA + SSA (section 5).
    CheckElementCount("\xE0\xA4\x95\xE0\xA5\x8D\xE0\xA4\xB7", 1,
                      "Indic conjunct must expose one caret stop");

    // Thai KO KAI + MAI EK combining tone mark (section 7).
    CheckElementCount("\xE0\xB8\x81\xE0\xB9\x88", 1,
                      "Thai base and tone mark must be one text element");

    // A compact Zalgo sequence: U plus several stacked combining marks.
    CheckElementCount("U\xCC\xB4\xCC\xA2\xCC\x9B\xCC\xBA\xCC\xB0", 1,
                      "stacked Zalgo marks must stay with their base character");

    CheckElementCount("\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E", 3,
                      "three CJK ideographs must count as three text elements");
    CheckElementCount("\xF0\x9F\x98\x80", 1,
                      "supplementary Unicode scalar must be one text element");
    CheckElementCount("\xF0\x9F\x91\xA9\xE2\x80\x8D\xF0\x9F\x92\xBB", 1,
                      "emoji ZWJ sequence must be one text element");

    Salamander::Unicode::DecodedRun mapped = DecodeUtf8("A\xCC\x81" "B");
    Salamander::Unicode::TextElementMap elements = BuildTextElementMap(mapped);
    Check(elements.Count() == 2, "combined letter followed by ASCII must have two elements");
    Check(elements.CellStart(0) == 0 && elements.CellEnd(0) == 2,
          "first element must cover the base and combining scalar");
    Check(mapped.RawStart[elements.CellStart(0)] == 0 && mapped.RawEnd[elements.CellEnd(0) - 1] == 3,
          "first element must map to all three UTF-8 bytes");
    Check(mapped.RawStart[elements.CellStart(1)] == 3 && mapped.RawEnd[elements.CellEnd(1) - 1] == 4,
          "second element raw range must start after the combined letter");

    Check(std::string(Salamander::Unicode::EncodingDisplayName(BomEncoding::Utf8, 3)) == "UTF-8 BOM",
          "UTF-8 BOM caption name");
    Check(std::string(Salamander::Unicode::EncodingDisplayName(BomEncoding::Utf8, 0)) == "UTF-8 no BOM",
          "UTF-8 no-BOM caption name");
    Check(std::string(Salamander::Unicode::EncodingDisplayName(BomEncoding::Utf16Le)) == "UTF-16 LE",
          "UTF-16 LE caption name");
    Check(std::string(Salamander::Unicode::EncodingDisplayName(BomEncoding::Utf16Be)) == "UTF-16 BE",
          "UTF-16 BE caption name");
    Check(Salamander::Unicode::EncodingDisplayName(BomEncoding::LegacyBytes) == nullptr,
          "legacy encoding keeps the conversion-table caption path");

    // Case-insensitive literal search must fold non-ASCII letters too
    // (CRT towlower folds only A-Z in the "C" locale).
    Salamander::Unicode::DecodedRun czech = DecodeUtf8("Tady je p\xC5\x99\xC3\xADli\xC5\xA1 k\xC5\xAF\xC5\x88.");
    Salamander::Unicode::LiteralMatch match = {};
    Check(Salamander::Unicode::FindLiteralForward(czech, L"PŘÍLIŠ", false, false, 0, match),
          "case-insensitive search must match upper-case Czech letters");
    Check(Salamander::Unicode::FindLiteralForward(czech, L"KŮŇ", false, true, 0, match),
          "case-insensitive whole-word search must match an upper-case Czech word");
    Check(!Salamander::Unicode::FindLiteralForward(czech, L"PŘÍLIŠ", true, false, 0, match),
          "case-sensitive search must not fold Czech letters");
    Salamander::Unicode::DecodedRun cyrillic = DecodeUtf8("\xD0\xB6\xD1\x83\xD0\xBA");    // "жук"
    Check(Salamander::Unicode::FindLiteralForward(cyrillic, L"ЖУК", false, false, 0, match),
          "case-insensitive search must match upper-case Cyrillic letters");
    Check(Salamander::Unicode::FindLiteralBackward(cyrillic, L"ЖУК", false, false, cyrillic.CellCount(), match),
          "backward case-insensitive search must match upper-case Cyrillic letters");

    // Decoded lines are re-encoded as UTF-8 for the regular expressions, with byte <-> cell maps.
    {
        const std::uint8_t utf16[] = {'a', 0, 0x7E, 0x01, 0x3D, 0xD8, 0x00, 0xDE, '\n', 0, 'b', 0}; // až😀\nb
        Salamander::Unicode::DecodedRun run = DecodeBytes(BomEncoding::Utf16Le, utf16, sizeof(utf16), 100, true);
        Check(run.CellCount() == 5, "UTF-16 sample must decode to 5 cells");
        Check(Salamander::Unicode::IsLineBreakScalar(run.Scalars[3]) && !Salamander::Unicode::IsLineBreakScalar(run.Scalars[2]),
              "LF must be a line break, other scalars not");
        std::string text;
        std::vector<std::size_t> cellByte, byteCell;
        Salamander::Unicode::EncodeCellsUtf8(run, 0, 3, text, cellByte, byteCell);
        Check(text == "a\xC5\xBE\xF0\x9F\x98\x80", "cells must be encoded as UTF-8");
        Check(cellByte == std::vector<std::size_t>({0, 1, 3, 7}), "cellByte must hold each cell's byte offset plus the end");
        Check(byteCell == std::vector<std::size_t>({0, 1, 1, 2, 2, 2, 2, 3}), "byteCell must map each byte to its cell plus the end");
        Check(run.RawStart[2] == 104 && run.RawEnd[2] == 108, "the surrogate pair must be one 4-byte cell");
        Salamander::Unicode::EncodeCellsUtf8(run, 4, 5, text, cellByte, byteCell);
        Check(text == "b" && cellByte == std::vector<std::size_t>({0, 1}) && byteCell == std::vector<std::size_t>({0, 1}),
              "a sub-range must be encoded relative to its first cell");
        Salamander::Unicode::EncodeCellsUtf8(run, 2, 2, text, cellByte, byteCell);
        Check(text.empty() && cellByte.size() == 1 && byteCell.size() == 1, "an empty range must give only the end entries");
    }

    std::puts("viewer_unicode_tests passed");
    return 0;
}
