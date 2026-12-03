// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Share private RAW reader interfaces | Read container-specific photo metadata consistently | | GPT-6 |

#pragma once

#include <windows.h>
#include <libexif/exif-data.h>

#ifdef __cplusplus
extern "C" {
#endif

BOOL exif_read_at(HANDLE file, LONGLONG offset, void* buffer, DWORD size);
BOOL has_camera_metadata(ExifData* data);
ExifData* read_wic_raw_exif(const wchar_t* path);
ExifData* read_ciff_exif(HANDLE file);

#ifdef __cplusplus
}
#endif
