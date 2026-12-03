# SPDX-FileCopyrightText: 2026 Samandarin Contributors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Check original Canon CIFF capture records in both byte orders. | Preserve CRW model, exposure and camera clock. | | GPT-6 (Codex) |
# | 2026-12-03 | Exercise original camera RAW metadata through both file APIs. | Check TIFF variants and Fuji's declared preview alongside CR3. | | GPT-6 |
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


def camera_tiff(order, magic, photo_offset):
    """Place the EXIF IFD away from the image IFD, as in camera originals."""
    header = b"II" if order == "<" else b"MM"
    first_ifd = 24
    header += struct.pack(order + "HI", magic, first_ifd)
    image = struct.pack(order + "H", 2)
    image += struct.pack(order + "HHI4s", 0x0110, 2, 4, b"Cam\0")
    image += struct.pack(order + "HHII", 0x8769, 4, 1, photo_offset)
    photo = struct.pack(order + "HHHIH", 1, 0x8827, 3, 1, 640) + bytes(6)
    return (header.ljust(first_ifd, b"\0") + image + bytes(4)).ljust(photo_offset, b"\0") + photo


def fuji_fixture():
    exif = b"Exif\0\0" + camera_tiff("<", 42, 64)
    jpeg = b"\xff\xd8\xff\xe1" + struct.pack(">H", len(exif) + 2) + exif + b"\xff\xd9"
    header = b"FUJIFILMCCD-RAW ".ljust(84, b"\0") + struct.pack(">II", 160, len(jpeg))
    return header.ljust(160, b"\0") + jpeg


def ciff_heap(order, entries):
    """CIFF offsets are relative to the beginning of each nested heap."""
    data = bytearray()
    table = bytearray(struct.pack(order + "H", len(entries)))
    for tag, value in entries:
        table.extend(struct.pack(order + "HII", tag, len(value), len(data)))
        data.extend(value)
    return data + table + struct.pack(order + "I", len(data))


def ciff_fixture(order, zone=0, zone_info=0):
    header = (b"II" if order == "<" else b"MM") + struct.pack(order + "I", 26) + b"HEAPCCDR" + bytes(12)
    camera = ciff_heap(order, [(0x080A, b"Canon\0Canon EOS D60\0")])
    capture = struct.pack(order + "IiI", 1467566074, zone, zone_info)
    # Actual shutter at word 22 is 7 2/3 stops; target shutter at word 5 is unused.
    shot_info = struct.pack(order + "23h", 46, *([0] * 21), 244)
    photo = ciff_heap(order, [(0x102A, shot_info)])
    props = ciff_heap(order, [(0x2807, camera), (0x180E, capture), (0x300B, photo)])
    return header + ciff_heap(order, [(0x300A, props)])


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
    has_raw_exif = dll.EXIFHasRawMetadataW
    has_raw_exif.argtypes = [ctypes.c_wchar_p]
    has_raw_exif.restype = ctypes.c_int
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

        # A camera's EXIF directory can be beyond the old preview-buffer limit.
        cases = ((".NEF", camera_tiff(">", 42, 9 * 1024 * 1024)),
                 (".ORF", camera_tiff("<", 0x4F52, 128)),
                 (".RW2", camera_tiff("<", 0x55, 128)),
                 (".RAF", fuji_fixture()))
        for suffix, payload in cases:
            sample = path.with_suffix(suffix)
            sample.write_bytes(payload)
            filename = str(Path(normal_path).with_suffix(suffix))
            assert has_raw_exif(filename), f"EXIF command must be available for {suffix}"
            for reader, name in ((get_wide, filename), (get_narrow, filename.encode("utf-8"))):
                rows.clear()
                assert reader(name, 0, collect, 0), suffix
                assert any(tag == 0x0110 and value == b"Cam" for tag, _, value in rows), suffix
                assert any(tag == 0x8827 and value == b"640" for tag, _, value in rows), suffix

        crw = path.with_suffix(".CRW")
        filename = str(Path(normal_path).with_suffix(".CRW"))
        for order, zone, zone_info in (("<", 0, 0), (">", 0, 0), ("<", 0, 0x80000000),
                                       (">", -18000, 0x80000000)):
            crw.write_bytes(ciff_fixture(order, zone, zone_info))
            assert has_raw_exif(filename), "Canon CIFF must enable Show EXIF"
            for reader, name in ((get_wide, filename), (get_narrow, filename.encode("utf-8"))):
                rows.clear()
                assert reader(name, 0, collect, 0), "Cannot read original Canon CIFF"
                for tag, expected_value in ((0x010F, b"Canon"), (0x0110, b"Canon EOS D60"),
                                            (0x829A, b"1/203 sec.")):
                    assert [value for actual, _, value in rows if actual == tag] == [expected_value]
                times = [value for tag, _, value in rows if tag == 0x9003]
                # With a nonzero valid zone, leave interpretation to the codec. The
                # metadata-only fixture has no decodable pixels or codec timestamp.
                assert times == ([] if zone else [b"2016:07:03 17:14:34"])

        valid_crw = ciff_fixture("<")
        wrong_heap = ciff_heap("<", [(0x080A, b"Canon\0Unrelated model\0")])
        for invalid_crw in (valid_crw[:-3], valid_crw[:26] + wrong_heap):
            crw.write_bytes(invalid_crw)
            rows.clear()
            assert not has_raw_exif(filename)
            assert not get_wide(filename, 0, collect, 0) and not rows

        # A TIFF image can have dimensions and pixel layout without camera metadata.
        storage_only = path.with_suffix(".NEF")
        storage_only.write_bytes(tiff([(0x0100, 4, 1, struct.pack("<I", 800)),
                                       (0x0101, 4, 1, struct.pack("<I", 600))]))
        assert not has_raw_exif(str(storage_only)), "Pixel dimensions alone cannot enable Show EXIF"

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
    print("PictView RAW EXIF: CR3, CRW, NEF, ORF, RW2 and RAF metadata on long Unicode paths passed.")


if __name__ == "__main__":
    main(Path(sys.argv[1]).resolve())
