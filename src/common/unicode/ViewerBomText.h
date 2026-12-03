// SPDX-FileCopyrightText: 2026 Sally Authors (0xeb)
// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-License-Identifier: GPL-2.0-or-later
/*
| Date | Summary | Reason | Ticket | Model |
| 2026-12-03 | Expose suffix mapping and plain UTF-8 wrap indexing. | Avoid repeated work when laying out long viewer lines. | https://github.com/KRtkovo-eu-AI/salamander/issues/894 | GPT-6 |
*/

#pragma once

#include <cstdint>
#include <cwchar>
#include <string>
#include <vector>

namespace Salamander::Unicode
{

enum class BomEncoding
{
    LegacyBytes,
    Utf8,
    Utf16Le,
    Utf16Be,
};

struct BomInfo
{
    BomEncoding Encoding = BomEncoding::LegacyBytes;
    std::int64_t TextOffset = 0;
};

struct DecodedRun
{
    std::wstring Text;
    std::vector<std::size_t> CellTextIndex;
    std::vector<std::int64_t> RawStart;
    std::vector<std::int64_t> RawEnd;
    std::vector<std::uint32_t> Scalars;
    std::size_t RawBytesConsumed = 0;

    void Clear();
    std::size_t CellCount() const { return RawStart.size(); }
    std::size_t TextIndexForCellEnd(std::size_t cell) const;
    void AppendCell(std::uint32_t scalar, std::int64_t rawStart, std::int64_t rawEnd);
    void AppendRun(const DecodedRun& other);
};

// Maps user-visible text elements (caret stops / grapheme clusters) back to
// the scalar cells and raw file offsets kept by DecodedRun.  CellBoundary
// starts at the supplied cell and ends at CellCount(), in coordinates of the original run.
struct TextElementMap
{
    std::vector<std::size_t> CellBoundary;

    std::size_t Count() const { return CellBoundary.empty() ? 0 : CellBoundary.size() - 1; }
    std::size_t CellStart(std::size_t element) const { return CellBoundary[element]; }
    std::size_t CellEnd(std::size_t element) const { return CellBoundary[element + 1]; }
};

struct LiteralMatch
{
    std::size_t CellIndex = 0;
    std::size_t CellCount = 0;
    std::int64_t RawStart = 0;
    std::int64_t RawEnd = 0;
};

BomInfo DetectBom(const std::uint8_t* data, std::size_t size);
BomInfo DetectTextEncoding(const std::uint8_t* data, std::size_t size);
bool IsLikelyUtf8NoBom(const std::uint8_t* data, std::size_t size);
bool IsDecodedEncoding(BomEncoding encoding);
const char* EncodingDisplayName(BomEncoding encoding, std::int64_t textOffset = 0);
std::int64_t AlignToCodeUnit(BomEncoding encoding, std::int64_t offset, std::int64_t textOffset);

DecodedRun DecodeBytes(BomEncoding encoding, const std::uint8_t* data, std::size_t size,
                       std::int64_t rawOffset, bool flush);
TextElementMap BuildTextElementMap(const DecodedRun& run, std::size_t firstCell = 0);

// bytes[0] starts the last row in rowStarts. Append each wrap inside a run of
// single-cell ASCII characters. Leave the remaining row to full Unicode layout.
void AppendPlainUtf8WrapRows(const std::uint8_t* bytes, std::size_t size, int columns,
                             std::vector<std::int64_t>& rowStarts);

std::size_t CountPatternCells(const std::wstring& pattern);
bool FindLiteralForward(const DecodedRun& run, const std::wstring& pattern, bool caseSensitive,
                        bool wholeWords, std::size_t startCell, LiteralMatch& match);
bool FindLiteralBackward(const DecodedRun& run, const std::wstring& pattern, bool caseSensitive,
                         bool wholeWords, std::size_t cellLimit, LiteralMatch& match);

// Line breaks of decoded text for the regular-expression search (CR, LF, NUL; CR LF is
// two break cells, the second one ends the line).
bool IsLineBreakScalar(std::uint32_t scalar);
// Letter, digit or '_' (the whole-words test of the literal search).
bool IsWordScalar(std::uint32_t scalar);

// UTF-8 text of the cells [firstCell, endCell) of 'run', for searching decoded text with
// the UTF-8 mode of the regular expressions. cellByte[i] is the byte offset of cell
// firstCell + i, byteCell[b] the index (relative to firstCell) of the cell holding byte b;
// both get one extra entry for the end. Invalid scalars are encoded as U+FFFD.
void EncodeCellsUtf8(const DecodedRun& run, std::size_t firstCell, std::size_t endCell, std::string& text,
                     std::vector<std::size_t>& cellByte, std::vector<std::size_t>& byteCell);

} // namespace Salamander::Unicode
