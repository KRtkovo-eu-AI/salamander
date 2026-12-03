# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Encode a photographed share link as a QR symbol. | The extension can show the returned URL without a third-party QR library. | https://github.com/KRtkovo-eu-AI/salamander/issues/878 | Grok 4.7 |
"""Byte-mode QR encoder for versions 1 through 10 at error correction M.

The implementation follows ISO/IEC 18004. Versions 1-10 at every mask match
the qrcode byte-mode encoder; the regression test locks those matrices.
"""

from __future__ import annotations

# (ecc codewords per block, group1 blocks, group1 data, group2 blocks, group2 data)
LEVEL_M = {
    1: (10, 1, 16, 0, 0),
    2: (16, 1, 28, 0, 0),
    3: (26, 1, 44, 0, 0),
    4: (18, 2, 32, 0, 0),
    5: (24, 2, 43, 0, 0),
    6: (16, 4, 27, 0, 0),
    7: (18, 4, 31, 0, 0),
    8: (22, 2, 38, 2, 39),
    9: (22, 3, 36, 2, 37),
    10: (26, 4, 43, 1, 44),
}
ALIGNMENT = {
    1: [],
    2: [6, 18],
    3: [6, 22],
    4: [6, 26],
    5: [6, 30],
    6: [6, 34],
    7: [6, 22, 38],
    8: [6, 24, 42],
    9: [6, 26, 46],
    10: [6, 28, 50],
}
# Error-correction level M (00) combined with mask 0..7, already BCH-encoded.
FORMAT_M = (
    0x5412,
    0x5125,
    0x5E7C,
    0x5B4B,
    0x45F9,
    0x40CE,
    0x4F97,
    0x4AA0,
)
VERSION_INFO = {
    7: 0x07C94,
    8: 0x085BC,
    9: 0x09A99,
    10: 0x0A4D3,
}


def _gf_tables():
    exp = [0] * 512
    log = [0] * 256
    value = 1
    for index in range(255):
        exp[index] = value
        log[value] = index
        value <<= 1
        if value >= 256:
            value ^= 0x11D
    for index in range(255, 512):
        exp[index] = exp[index - 255]
    return exp, log


_EXP, _LOG = _gf_tables()


def _mul(left, right):
    if left == 0 or right == 0:
        return 0
    return _EXP[_LOG[left] + _LOG[right]]


def _generator(length):
    poly = [1]
    for index in range(length):
        poly = _poly_mul(poly, [1, _EXP[index]])
    return poly


def _poly_mul(left, right):
    result = [0] * (len(left) + len(right) - 1)
    for i, a in enumerate(left):
        for j, b in enumerate(right):
            result[i + j] ^= _mul(a, b)
    return result


def _remainder(data, generator):
    padded = list(data) + [0] * (len(generator) - 1)
    for index in range(len(data)):
        coefficient = padded[index]
        if coefficient == 0:
            continue
        for offset, value in enumerate(generator):
            padded[index + offset] ^= _mul(value, coefficient)
    return padded[-(len(generator) - 1) :]


def _bits(value, count):
    return [(value >> shift) & 1 for shift in range(count - 1, -1, -1)]


def _data_codewords(payload, version, capacity):
    count_bits = 16 if version >= 10 else 8
    bits = _bits(0b0100, 4) + _bits(len(payload), count_bits)
    for byte in payload:
        bits.extend(_bits(byte, 8))
    capacity_bits = capacity * 8
    bits.extend([0] * min(4, capacity_bits - len(bits)))
    while len(bits) % 8:
        bits.append(0)
    pad = (0xEC, 0x11)
    pad_index = 0
    while len(bits) < capacity_bits:
        bits.extend(_bits(pad[pad_index], 8))
        pad_index ^= 1
    codewords = []
    for index in range(0, capacity_bits, 8):
        value = 0
        for bit in bits[index : index + 8]:
            value = (value << 1) | bit
        codewords.append(value)
    return codewords


def _blocks(codewords, spec):
    ecc, g1_count, g1_data, g2_count, g2_data = spec
    generator = _generator(ecc)
    blocks = []
    offset = 0
    for count, data_len in ((g1_count, g1_data), (g2_count, g2_data)):
        for _ in range(count):
            data = codewords[offset : offset + data_len]
            offset += data_len
            blocks.append((data, _remainder(data, generator)))
    return blocks


def _interleave(blocks):
    result = []
    longest = max(len(data) for data, _ in blocks)
    for index in range(longest):
        for data, _ in blocks:
            if index < len(data):
                result.append(data[index])
    ecc_len = len(blocks[0][1])
    for index in range(ecc_len):
        for _, ecc in blocks:
            result.append(ecc[index])
    return result


def _place(version, codewords):
    size = 21 + (version - 1) * 4
    module = [[None] * size for _ in range(size)]

    def fill(row, col, value):
        module[row][col] = value

    def finder(row, col):
        for y in range(-1, 8):
            for x in range(-1, 8):
                yy, xx = row + y, col + x
                if not (0 <= yy < size and 0 <= xx < size):
                    continue
                dark = 0 <= y <= 6 and 0 <= x <= 6 and (
                    y in (0, 6) or x in (0, 6) or (2 <= y <= 4 and 2 <= x <= 4)
                )
                fill(yy, xx, dark)

    finder(0, 0)
    finder(0, size - 7)
    finder(size - 7, 0)
    positions = ALIGNMENT[version]
    for row in positions:
        for col in positions:
            if module[row][col] is not None:
                continue
            for y in range(-2, 3):
                for x in range(-2, 3):
                    dark = max(abs(x), abs(y)) != 1
                    fill(row + y, col + x, dark)
    for index in range(8, size - 8):
        if module[6][index] is None:
            fill(6, index, index % 2 == 0)
        if module[index][6] is None:
            fill(index, 6, index % 2 == 0)
    fill(size - 8, 8, True)
    for index in range(9):
        if module[8][index] is None:
            fill(8, index, False)
        if module[index][8] is None:
            fill(index, 8, False)
    for index in range(8):
        if module[8][size - 1 - index] is None:
            fill(8, size - 1 - index, False)
        if module[size - 1 - index][8] is None:
            fill(size - 1 - index, 8, False)
    if version >= 7:
        for index in range(18):
            bit = (VERSION_INFO[version] >> index) & 1
            row, col = divmod(index, 3)
            fill(row, size - 11 + col, bool(bit))
            fill(size - 11 + col, row, bool(bit))

    bits = []
    for value in codewords:
        bits.extend(_bits(value, 8))
    bit_index = 0
    upward = True
    col = size - 1
    while col > 0:
        if col == 6:
            col -= 1
        rows = range(size - 1, -1, -1) if upward else range(size)
        for row in rows:
            for offset in (0, -1):
                xx = col + offset
                if module[row][xx] is None:
                    dark = bits[bit_index] == 1 if bit_index < len(bits) else False
                    fill(row, xx, dark)
                    bit_index += 1
        upward = not upward
        col -= 2
    return module


def _mask(module, pattern):
    size = len(module)
    masked = [row[:] for row in module]

    def apply(row, col):
        if pattern == 0:
            return (row + col) % 2 == 0
        if pattern == 1:
            return row % 2 == 0
        if pattern == 2:
            return col % 3 == 0
        if pattern == 3:
            return (row + col) % 3 == 0
        if pattern == 4:
            return (row // 2 + col // 3) % 2 == 0
        if pattern == 5:
            return (row * col) % 2 + (row * col) % 3 == 0
        if pattern == 6:
            return ((row * col) % 2 + (row * col) % 3) % 2 == 0
        return ((row + col) % 2 + (row * col) % 3) % 2 == 0

    for row in range(size):
        for col in range(size):
            # Function patterns and reserved areas stay unmasked. They are
            # identified by being set before data placement, so the caller
            # passes a reserved map instead. This function masks every True
            # request; encode() supplies the data-only mask.
            if apply(row, col):
                masked[row][col] = not masked[row][col]
    return masked


def _apply_mask(module, reserved, pattern):
    size = len(module)
    result = [row[:] for row in module]

    def matches(row, col):
        if pattern == 0:
            return (row + col) % 2 == 0
        if pattern == 1:
            return row % 2 == 0
        if pattern == 2:
            return col % 3 == 0
        if pattern == 3:
            return (row + col) % 3 == 0
        if pattern == 4:
            return (row // 2 + col // 3) % 2 == 0
        if pattern == 5:
            return (row * col) % 2 + (row * col) % 3 == 0
        if pattern == 6:
            return ((row * col) % 2 + (row * col) % 3) % 2 == 0
        return ((row + col) % 2 + (row * col) % 3) % 2 == 0

    for row in range(size):
        for col in range(size):
            if not reserved[row][col] and matches(row, col):
                result[row][col] = not result[row][col]
    return result


def _format(module, mask):
    size = len(module)
    bits = _bits(FORMAT_M[mask], 15)
    positions_a = [(8, 0), (8, 1), (8, 2), (8, 3), (8, 4), (8, 5), (8, 7), (8, 8),
                   (7, 8), (5, 8), (4, 8), (3, 8), (2, 8), (1, 8), (0, 8)]
    positions_b = [(size - 1, 8), (size - 2, 8), (size - 3, 8), (size - 4, 8),
                   (size - 5, 8), (size - 6, 8), (size - 7, 8), (8, size - 8),
                   (8, size - 7), (8, size - 6), (8, size - 5), (8, size - 4),
                   (8, size - 3), (8, size - 2), (8, size - 1)]
    for bit, (row, col) in zip(bits, positions_a):
        module[row][col] = bool(bit)
    for bit, (row, col) in zip(bits, positions_b):
        module[row][col] = bool(bit)


def _penalty(module):
    size = len(module)
    score = 0
    for row in module:
        run = 1
        for col in range(1, size):
            if row[col] == row[col - 1]:
                run += 1
                if run == 5:
                    score += 3
                elif run > 5:
                    score += 1
            else:
                run = 1
    for col in range(size):
        run = 1
        for row in range(1, size):
            if module[row][col] == module[row - 1][col]:
                run += 1
                if run == 5:
                    score += 3
                elif run > 5:
                    score += 1
            else:
                run = 1
    for row in range(size - 1):
        for col in range(size - 1):
            if module[row][col] == module[row][col + 1] == module[row + 1][col] == module[row + 1][col + 1]:
                score += 3
    finder = [True, False, True, True, True, False, True]
    for row in module:
        for col in range(size - 6):
            if row[col : col + 7] == finder:
                before = col >= 4 and row[col - 4 : col] == [False, False, False, False]
                after = col + 11 <= size and row[col + 7 : col + 11] == [False, False, False, False]
                if before or after:
                    score += 40
    for col in range(size):
        column = [module[row][col] for row in range(size)]
        for row in range(size - 6):
            if column[row : row + 7] == finder:
                before = row >= 4 and column[row - 4 : row] == [False, False, False, False]
                after = row + 11 <= size and column[row + 7 : row + 11] == [False, False, False, False]
                if before or after:
                    score += 40
    dark = sum(sum(row) for row in module)
    percent = dark * 100 // (size * size)
    score += abs(percent - 50) // 5 * 10
    return score


def capacity(version):
    spec = LEVEL_M[version]
    return spec[1] * spec[2] + spec[3] * spec[4]


def encode(text, mask=None):
    """Return the dark-module matrix for a UTF-8 URL or other short text."""
    payload = text.encode("utf-8")
    version = None
    for candidate in range(1, 11):
        count_bits = 16 if candidate >= 10 else 8
        # Mode, count, payload, and the terminator must fit before padding.
        if 4 + count_bits + len(payload) * 8 <= capacity(candidate) * 8:
            version = candidate
            break
    if version is None:
        raise ValueError("The text is too long for a version 10-M QR symbol")
    spec = LEVEL_M[version]
    codewords = _data_codewords(payload, version, capacity(version))
    placed = _place(version, _interleave(_blocks(codewords, spec)))
    reserved = _reserved(version)
    patterns = range(8) if mask is None else (mask,)
    best = None
    best_score = None
    best_mask = None
    for pattern in patterns:
        masked = _apply_mask(placed, reserved, pattern)
        _format(masked, pattern)
        score = _penalty(masked)
        if best_score is None or score < best_score:
            best = masked
            best_score = score
            best_mask = pattern
    return best, version, best_mask


def _reserved(version):
    size = 21 + (version - 1) * 4
    reserved = [[False] * size for _ in range(size)]

    def mark(row, col):
        if 0 <= row < size and 0 <= col < size:
            reserved[row][col] = True

    def finder(row, col):
        for y in range(-1, 8):
            for x in range(-1, 8):
                mark(row + y, col + x)

    finder(0, 0)
    finder(0, size - 7)
    finder(size - 7, 0)
    for row in ALIGNMENT[version]:
        for col in ALIGNMENT[version]:
            if reserved[row][col]:
                continue
            for y in range(-2, 3):
                for x in range(-2, 3):
                    mark(row + y, col + x)
    for index in range(8, size - 8):
        mark(6, index)
        mark(index, 6)
    mark(size - 8, 8)
    for index in range(9):
        mark(8, index)
        mark(index, 8)
    for index in range(8):
        mark(8, size - 1 - index)
        mark(size - 1 - index, 8)
    if version >= 7:
        for index in range(18):
            row, col = divmod(index, 3)
            mark(row, size - 11 + col)
            mark(size - 11 + col, row)
    return reserved


def bmp(matrix, scale=8, quiet=4):
    """Return a 24-bit BMP of the matrix, black modules on white."""
    modules = len(matrix)
    width = (modules + quiet * 2) * scale
    row_stride = (width * 3 + 3) & ~3
    pixels = bytearray()
    for y in range(width - 1, -1, -1):
        module_y = y // scale - quiet
        row = bytearray()
        for x in range(width):
            module_x = x // scale - quiet
            dark = (
                0 <= module_y < modules
                and 0 <= module_x < modules
                and matrix[module_y][module_x]
            )
            row.extend(b"\x00\x00\x00" if dark else b"\xff\xff\xff")
        row.extend(b"\x00" * (row_stride - width * 3))
        pixels.extend(row)
    header = bytearray(54)
    header[0:2] = b"BM"
    size = 54 + len(pixels)
    header[2:6] = size.to_bytes(4, "little")
    header[10:14] = (54).to_bytes(4, "little")
    header[14:18] = (40).to_bytes(4, "little")
    header[18:22] = width.to_bytes(4, "little", signed=True)
    header[22:26] = width.to_bytes(4, "little", signed=True)
    header[26:28] = (1).to_bytes(2, "little")
    header[28:30] = (24).to_bytes(2, "little")
    header[34:38] = len(pixels).to_bytes(4, "little")
    return bytes(header + pixels)
