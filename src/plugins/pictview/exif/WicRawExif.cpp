// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Read EXIF exposed by RAW codecs | Support camera containers without a native TIFF directory | | GPT-6 |

#include <windows.h>
#include <wincodec.h>
#include <wincodecsdk.h>
#include <wrl/client.h>
#include <cstdlib>
#include "RawExif.h"

#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")

using Microsoft::WRL::ComPtr;

namespace
{
// Serialize just the codec's IFD, including its EXIF/GPS subdirectories, at
// offset eight in a little-endian TIFF. libexif then provides the same tag IDs,
// translated titles and value formatting as it does for the other readers.
ExifData* ReadIfd(IWICComponentFactory* factory, IWICMetadataReader* reader)
{
    ComPtr<IWICMetadataWriter> writer;
    ComPtr<IWICPersistStream> persist;
    ULARGE_INTEGER estimate = {};
    if (FAILED(factory->CreateMetadataWriterFromReader(reader, nullptr, &writer)) ||
        FAILED(writer.As(&persist)) || FAILED(persist->GetSizeMax(&estimate)) ||
        estimate.QuadPart > 16 * 1024 * 1024)
        return nullptr;

    // Include the TIFF header and space for alignment of out-of-line values.
    const DWORD capacity = static_cast<DWORD>(estimate.QuadPart) + 32;
    BYTE* tiff = static_cast<BYTE*>(calloc(1, capacity));
    if (!tiff)
        return nullptr;
    const BYTE header[] = {'I', 'I', 42, 0, 8, 0, 0, 0};
    memcpy(tiff, header, sizeof(header));
    ComPtr<IWICStream> stream;
    LARGE_INTEGER start = {};
    start.QuadPart = sizeof(header);
    ExifData* data = nullptr;
    if (SUCCEEDED(factory->CreateStream(&stream)) &&
        SUCCEEDED(stream->InitializeFromMemory(tiff, capacity)) &&
        SUCCEEDED(stream->Seek(start, STREAM_SEEK_SET, nullptr)) &&
        SUCCEEDED(persist->SaveEx(stream.Get(), WICPersistOptionLittleEndian, FALSE)))
    {
        data = exif_data_new();
        if (data)
        {
            exif_data_load_tiff_ifd(data, EXIF_IFD_0, tiff, capacity);
            if (!has_camera_metadata(data))
            {
                exif_data_unref(data);
                data = nullptr;
            }
        }
    }
    stream.Reset();
    free(tiff);
    return data;
}

ExifData* ReadRawMetadata(const wchar_t* path)
{
    ComPtr<IWICComponentFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    GUID format = {};
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) ||
        FAILED(factory->CreateDecoderFromFilename(path, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder)) ||
        FAILED(decoder->GetContainerFormat(&format)) ||
        (format != GUID_ContainerFormatRaw && format != GUID_ContainerFormatAdng))
        return nullptr;

    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICMetadataBlockReader> blocks;
    UINT count = 0;
    if (FAILED(decoder->GetFrame(0, &frame)) || FAILED(frame.As(&blocks)) || FAILED(blocks->GetCount(&count)))
        return nullptr;
    for (UINT i = 0; i < count; ++i)
    {
        ComPtr<IWICMetadataReader> reader;
        if (SUCCEEDED(blocks->GetReaderByIndex(i, &reader)) &&
            SUCCEEDED(reader->GetMetadataFormat(&format)) && format == GUID_MetadataFormatIfd)
            return ReadIfd(factory.Get(), reader.Get());
    }
    return nullptr;
}
} // namespace

extern "C" ExifData* read_wic_raw_exif(const wchar_t* path)
{
    const HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(init) && init != RPC_E_CHANGED_MODE)
        return nullptr;
    ExifData* data = ReadRawMetadata(path);
    if (SUCCEEDED(init))
        CoUninitialize();
    return data;
}
