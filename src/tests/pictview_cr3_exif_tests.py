# SPDX-FileCopyrightText: 2026 Samandarin Contributors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Read synthetic Canon CR3 metadata with the PictView EXIF DLL. | Cover split TIFF directories and long Unicode paths. | | GPT-6 |
"""Run against the exif.dll built by pictview_thumbnail_paths_tests.py."""

import ctypes
from pathlib import Path
import struct
import sys
import tempfile


def box(name, payload):
    return struct.pack(">I4s", 8 + len(payload), name) + payload


def tiff(entries):
    # Each Canon metadata box starts its own TIFF offset space.
    directory = bytearray(struct.pack("<H", len(entries)))
    values = bytearray()
    value_offset = 8 + 2 + len(entries) * 12 + 4
    for tag, field_type, count, value in entries:
        if len(value) > 4:
            pointer = struct.pack("<I", value_offset + len(values))
            values.extend(value)
            if len(values) % 2:
                values.append(0)
            value = pointer
        directory.extend(struct.pack("<HHI4s", tag, field_type, count, value))
    return b"II*\0\x08\0\0\0" + directory + bytes(4) + values


CANON_UUID = bytes.fromhex("85c0b687820f11e08111f4ce462b6a48")


def cr3_container(movie):
    # A movie box can carry a 64-bit size even in a small file.
    return (box(b"ftyp", b"crx \0\0\0\x01crx isom") +
            struct.pack(">I4sQ", 1, b"moov", len(movie) + 16) + movie)


def cr3_fixture():
    model = b"Example Camera\0"
    capture = b"2001:02:03 04:05:06\0"
    lens = b"Example Lens\0"
    image = tiff([(0x0110, 2, len(model), model),
                  (0x0112, 3, 1, struct.pack("<H", 8))])
    photo = tiff([(0x829A, 5, 1, struct.pack("<II", 1, 125)),
                  (0x829D, 5, 1, struct.pack("<II", 28, 10)),
                  (0x8827, 3, 1, struct.pack("<H", 400)),
                  (0x9000, 7, 4, b"0231"),
                  (0x9003, 2, len(capture), capture),
                  (0xA434, 2, len(lens), lens)])
    gps = tiff([(0x0001, 2, 2, b"N\0")])
    metadata = box(b"CMT1", image) + box(b"CMT2", photo) + box(b"CMT4", gps)
    return cr3_container(box(b"uuid", CANON_UUID + metadata))


def main(dll_path):
    dll = ctypes.WinDLL(str(dll_path))
    callback_type = ctypes.WINFUNCTYPE(ctypes.c_int, ctypes.c_uint32, ctypes.c_char_p,
                                      ctypes.c_char_p, ctypes.c_char_p, ctypes.c_ssize_t)
    get_wide = dll.EXIFGetInfoW
    get_narrow = dll.EXIFGetInfo
    shared = [ctypes.c_int, callback_type, ctypes.c_ssize_t]
    get_wide.argtypes = [ctypes.c_wchar_p, *shared]
    get_narrow.argtypes = [ctypes.c_char_p, *shared]
    get_wide.restype = get_narrow.restype = ctypes.c_int
    rows = []

    @callback_type
    def collect(tag, title, description, value, context):
        rows.append((tag, title, value))
        return 1

    # Keep the extended prefix on fixture setup and cleanup, including deeply nested children.
    temp_root = str(Path(tempfile.gettempdir()).resolve())
    prefix = "\\\\?\\"
    if temp_root.startswith("\\\\"):
        temp_root = "UNC\\" + temp_root[2:]
    with tempfile.TemporaryDirectory(dir=prefix + temp_root) as temp:
        folder = Path(temp)
        while len(str(folder)) < 260:
            folder /= "Žluťoučký_東京_" + "x" * 36
        path = folder / "snímek.cr3"
        path.parent.mkdir(parents=True)
        valid = cr3_fixture()
        path.write_bytes(valid)
        normal_path = str(path).removeprefix(prefix)
        if normal_path.startswith("UNC\\"):
            normal_path = "\\\\" + normal_path[4:]
        assert get_wide(normal_path, 0, collect, 0), "Cannot read CR3 EXIF on wide path"
        wide_rows = list(rows)
        rows.clear()
        assert get_narrow(normal_path.encode("utf-8"), 0, collect, 0), "Cannot read CR3 EXIF on UTF-8 path"
        assert rows == wide_rows, "File exports must enumerate the same metadata"

        sibling = box(b"CMT2", tiff([(0x8827, 3, 1, struct.pack("<H", 400))]))
        for label, payload in (("truncated movie", valid[:-1]),
                               ("CMT2 outside Canon UUID", cr3_container(box(b"uuid", CANON_UUID) + sibling))):
            path.write_bytes(payload)
            rows.clear()
            assert not get_wide(normal_path, 0, collect, 0), label
            assert not rows, label

    expected = {
        0x0110: b"Example Camera",
        0x0112: b"Left-bottom",
        0x829A: b"1/125 sec.",
        0x829D: b"f/2.8",
        0x8827: b"400",
        0x9003: b"2001:02:03 04:05:06",
        0xA434: b"Example Lens",
        0x0001: b"N",
    }
    for tag, value in expected.items():
        actual = [text for number, _, text in wide_rows if number == tag]
        assert actual == [value], f"Tag {tag:#06x}: expected {value!r}, got {actual!r}"
    assert (0x0001, b"North or South Latitude", b"N") in wide_rows, "GPS tag must use the GPS IFD"
    print("PictView CR3 EXIF: image, exposure and GPS metadata on a long Unicode path passed.")


if __name__ == "__main__":
    main(Path(sys.argv[1]).resolve())
