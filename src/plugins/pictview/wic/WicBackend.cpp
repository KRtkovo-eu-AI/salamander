// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-06 | Detach fully decoded frames from their file streams. | Let rename release the viewer's own WIC sharing lock. | | GPT-6 |
// | 2026-12-04 | Prepare single-frame RAW images with their normal WIC decoder. | Reuse the full displayed raster and preserve RAW metadata. | | gpt-6.2-sol |
// | 2026-12-03 | Identify RAW frames and select larger DNG images for viewing. | Expose readable camera metadata and avoid displaying a reduced DNG preview. | | GPT-6 (Codex) |
// | 2026-11-21 | Drop the duplicate opaque bitmap when caching. | Leave more space for preparing the next image. | | gpt-6.2-sol |
// | 2026-11-21 | Detach displayed still images without copying their pixels. | Make immediate return reuse the existing bitmap. | | gpt-6.2-sol |
// | 2026-11-21 | Admit speculative decode by dimensions and account for completed images. | Bound memory and permit larger images at higher levels. | | gpt-6.2-sol |
// | 2026-11-21 | Prepare bounded WIC still images on a separate COM apartment. | Transfer only decoded pixels and bitmaps to the viewer. | | gpt-6.2-sol |
// | 2026-11-21 | Measure viewer decode, transform, scale, and paint phases. | Attribute navigation latency without changing image processing. | | GPT-6 (Codex) |
// | 2026-11-05 | Survive faulty shell thumbnail provider SEH. | IThumbnailProvider / IShellItemImageFactory must not terminate Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/773 | Composer |

#include "precomp.h"
#include "WicBackend.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <cwchar>
#include <iomanip>
#include <limits>
#include <memory>
#include <mutex>
#include <new>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include <objbase.h>
#include <shlwapi.h>
#include <shlobj.h>
#include <thumbcache.h>
#include <strsafe.h>
#include <propvarutil.h>
#include <wincodecsdk.h>

#include "../Thumbnailer.h"
#include "../exif/exif.h"
#include "../native/NativeDecoder.h"
#include "../performance.h"
#include "../prefetchbudget.h"
#include "ShellPreviewHost.h"

#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "propsys.lib")
#pragma comment(lib, "shell32.lib")

using namespace std::string_literals;

namespace PictView::Wic
{
namespace
{
constexpr DWORD kBackendVersion = PV_VERSION_156;
constexpr UINT kBytesPerPixel = 4;
constexpr UINT kMaxGdiDimension = static_cast<UINT>(std::numeric_limits<int>::max());

struct GuidMapping
{
    DWORD format;
    GUID container;
    GUID pixelFormat;
};

HRESULT AllocatePixelStorage(FrameData& frame, UINT width, UINT height);
HRESULT FinalizeDecodedFrame(Backend* backend, FrameData& frame);
PVCODE PopulateImageInfo(ImageHandle& handle, LPPVImageInfo info, DWORD bufferSize, bool hasPreviousImage,
                         DWORD previousImageIndex, int currentImage);
bool TryReadUnsignedMetadata(IWICMetadataQueryReader* reader, LPCWSTR name, UINT& value);
DWORD MapGifDisposalToPv(UINT disposal);
LONG ClampUnsignedToLong(ULONGLONG value);
HRESULT EnsureTransparencyMask(FrameData& frame);
DWORD MapPixelFormatToColors(const GUID& guid);
HRESULT CompositeGifFrame(ImageHandle& handle, size_t index);
HRESULT RestoreGifCanvasState(ImageHandle& handle, size_t index);
void FillBufferWithColor(std::vector<BYTE>& buffer, UINT width, UINT height, BYTE r, BYTE g, BYTE b, BYTE a);
void ClearBufferRect(std::vector<BYTE>& buffer, UINT width, UINT height, const RECT& rect, BYTE r, BYTE g, BYTE b,
                     BYTE a);
void ZeroTransparentPixels(std::vector<BYTE>& buffer);
void FillTransparentPixelsWithColor(std::vector<BYTE>& buffer, UINT width, UINT height, UINT stride, BYTE r, BYTE g,
                                    BYTE b, BYTE a);
void PremultiplyGifBuffer(std::vector<BYTE>& buffer, UINT width, UINT height, UINT stride);
void BlendPremultipliedPixel(BYTE* dest, const BYTE* src);
HRESULT CreateSequenceBitmaps(const FrameData& frame, const RECT& rect, HBITMAP& colorBitmap, HBITMAP& maskBitmap);
HRESULT EnsureScaledBitmap(ImageHandle& handle, FrameData& frame, UINT width, UINT height);
DWORD DetermineColorCount(const GUID& pixelFormat, UINT bitsPerPixel, UINT paletteColors, DWORD colorModel);
DWORD DetermineColorModelFromPixelFormat(const GUID& pixelFormat);
HRESULT ConvertBgraSourceToCmyk(IWICImagingFactory* factory, IWICBitmapSource* source,
                                IWICBitmapSource** convertedSource);
bool IsPaletteUnavailable(HRESULT hr);
void UnpremultiplyBuffer(std::vector<BYTE>& buffer, UINT width, UINT height, UINT stride);
HRESULT CopyBgraFromSource(FrameData& frame, IWICBitmapSource* source);
void ApplyGifTransparentIndices(FrameData& frame);
HRESULT PopulateFramePalette(IWICImagingFactory* factory, FrameData& frame);
HPALETTE CreateGdiPalette(const std::vector<RGBQUAD>& entries);
HRESULT BuildIndexedPixelBuffer(FrameData& frame);

struct PixelFormatSelection
{
    GUID pixelFormat;
    UINT paletteEntries;
    bool isIndexed;
    bool isGray;
};

std::wstring ExtractComment(LPPVSaveImageInfo info)
{
    if (!info || !info->Comment || info->CommentSize == 0)
    {
        return std::wstring();
    }

    size_t length = static_cast<size_t>(info->CommentSize);
    if (length == 0)
    {
        return std::wstring();
    }
    if (info->Comment[length - 1] == '\0')
    {
        --length;
    }
    if (length == 0)
    {
        return std::wstring();
    }

    int required = MultiByteToWideChar(CP_ACP, 0, info->Comment, static_cast<int>(length), nullptr, 0);
    if (required <= 0)
    {
        return std::wstring();
    }
    std::wstring result(static_cast<size_t>(required), L'\0');
    MultiByteToWideChar(CP_ACP, 0, info->Comment, static_cast<int>(length), result.data(), required);
    return result;
}

HRESULT TrySetMetadataString(IWICMetadataQueryWriter* writer, LPCWSTR name, const std::wstring& value)
{
    if (!writer || value.empty())
    {
        return S_OK;
    }
    PROPVARIANT prop;
    PropVariantInit(&prop);
    prop.vt = VT_BSTR;
    prop.bstrVal = SysAllocStringLen(value.data(), static_cast<UINT>(value.size()));
    if (!prop.bstrVal)
    {
        return E_OUTOFMEMORY;
    }
    HRESULT hr = writer->SetMetadataByName(name, &prop);
    PropVariantClear(&prop);
    if (hr == WINCODEC_ERR_PROPERTYNOTSUPPORTED || hr == WINCODEC_ERR_PROPERTYNOTFOUND)
    {
        return S_OK;
    }
    return hr;
}

HRESULT ApplyCommentMetadata(const GUID& container, IWICMetadataQueryWriter* writer, const std::wstring& comment)
{
    if (!writer || comment.empty())
    {
        return S_OK;
    }

    if (container == GUID_ContainerFormatGif)
    {
        HRESULT hr = TrySetMetadataString(writer, L"/commentext/{str=Comment}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
    }
    else if (container == GUID_ContainerFormatPng)
    {
        HRESULT hr = TrySetMetadataString(writer, L"/tEXt/{str=Comment}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
        hr = TrySetMetadataString(writer, L"/tEXt/{str=Description}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
    }
    else if (container == GUID_ContainerFormatJpeg)
    {
        HRESULT hr = TrySetMetadataString(writer, L"/comment", comment);
        if (FAILED(hr))
        {
            return hr;
        }
        hr = TrySetMetadataString(writer, L"/ifd/{ushort=270}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
        hr = TrySetMetadataString(writer, L"/app1/ifd/{ushort=270}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
    }
    else if (container == GUID_ContainerFormatTiff)
    {
        HRESULT hr = TrySetMetadataString(writer, L"/ifd/{ushort=270}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
    }
    else if (container == GUID_ContainerFormatBmp)
    {
        HRESULT hr = TrySetMetadataString(writer, L"/ifd/{ushort=270}", comment);
        if (FAILED(hr))
        {
            return hr;
        }
    }
    return S_OK;
}


class PropertyBagWriter
{
public:
    void AddFloat(const wchar_t* name, float value)
    {
        PROPBAG2 option{};
        option.pstrName = const_cast<LPOLESTR>(name);
        option.dwType = PROPBAG2_TYPE_DATA;
        option.vt = VT_R4;
        m_options.push_back(option);

        VARIANT var;
        VariantInit(&var);
        var.vt = VT_R4;
        var.fltVal = value;
        m_values.push_back(var);
    }

    void AddUInt8(const wchar_t* name, BYTE value)
    {
        PROPBAG2 option{};
        option.pstrName = const_cast<LPOLESTR>(name);
        option.dwType = PROPBAG2_TYPE_DATA;
        option.vt = VT_UI1;
        m_options.push_back(option);

        VARIANT var;
        VariantInit(&var);
        var.vt = VT_UI1;
        var.bVal = static_cast<UCHAR>(value);
        m_values.push_back(var);
    }

    void AddBool(const wchar_t* name, bool value)
    {
        PROPBAG2 option{};
        option.pstrName = const_cast<LPOLESTR>(name);
        option.dwType = PROPBAG2_TYPE_DATA;
        option.vt = VT_BOOL;
        m_options.push_back(option);

        VARIANT var;
        VariantInit(&var);
        var.vt = VT_BOOL;
        var.boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
        m_values.push_back(var);
    }

    void AddUInt32(const wchar_t* name, UINT value)
    {
        PROPBAG2 option{};
        option.pstrName = const_cast<LPOLESTR>(name);
        option.dwType = PROPBAG2_TYPE_DATA;
        option.vt = VT_UI4;
        m_options.push_back(option);

        VARIANT var;
        VariantInit(&var);
        var.vt = VT_UI4;
        var.ulVal = value;
        m_values.push_back(var);
    }

    void AddString(const wchar_t* name, const std::wstring& value)
    {
        if (value.empty())
        {
            return;
        }

        PROPBAG2 option{};
        option.pstrName = const_cast<LPOLESTR>(name);
        option.dwType = PROPBAG2_TYPE_DATA;
        option.vt = VT_BSTR;
        m_options.push_back(option);

        VARIANT var;
        VariantInit(&var);
        var.vt = VT_BSTR;
        var.bstrVal = SysAllocStringLen(value.data(), static_cast<UINT>(value.size()));
        if (!var.bstrVal)
        {
            m_options.pop_back();
            return;
        }
        m_values.push_back(var);
    }

    HRESULT Write(IPropertyBag2* bag)
    {
        if (!bag || m_options.empty())
        {
            return S_OK;
        }

        HRESULT hr = bag->Write(static_cast<ULONG>(m_options.size()), m_options.data(), m_values.data());
        if (hr == WINCODEC_ERR_PROPERTYNOTSUPPORTED)
        {
            return S_OK;
        }
        return hr;
    }

    ~PropertyBagWriter()
    {
        for (auto& value : m_values)
        {
            VariantClear(&value);
        }
    }

private:
    std::vector<PROPBAG2> m_options;
    std::vector<VARIANT> m_values;
};

float ClampQualityToFactor(DWORD quality)
{
    if (quality == 0)
    {
        return 0.0f;
    }
    const DWORD clamped = std::min<DWORD>(100, std::max<DWORD>(1, quality));
    return static_cast<float>(clamped) / 100.0f;
}

std::optional<BYTE> MapSubsamplingToWic(DWORD subsampling)
{
    switch (subsampling)
    {
    case 0:
        return static_cast<BYTE>(WICJpegYCrCbSubsampling422);
    case 1:
        return static_cast<BYTE>(WICJpegYCrCbSubsampling444);
    default:
        return std::nullopt;
    }
}

std::optional<RGBQUAD> FindTransparentPixel(IWICBitmapSource* source)
{
    if (!source)
    {
        return std::nullopt;
    }

    UINT width = 0;
    UINT height = 0;
    HRESULT hr = source->GetSize(&width, &height);
    if (FAILED(hr) || width == 0 || height == 0)
    {
        return std::nullopt;
    }

    const size_t stride = static_cast<size_t>(width) * 4u;
    if (stride > std::numeric_limits<UINT>::max())
    {
        return std::nullopt;
    }
    const size_t bufferSize = stride * static_cast<size_t>(height);
    if (bufferSize > std::numeric_limits<UINT>::max())
    {
        return std::nullopt;
    }

    std::vector<BYTE> pixels(bufferSize);
    hr = source->CopyPixels(nullptr, static_cast<UINT>(stride), static_cast<UINT>(pixels.size()), pixels.data());
    if (FAILED(hr))
    {
        return std::nullopt;
    }

    for (size_t y = 0; y < height; ++y)
    {
        const BYTE* row = pixels.data() + y * stride;
        for (size_t x = 0; x < width; ++x)
        {
            const BYTE* pixel = row + x * 4u;
            if (pixel[3] == 0)
            {
                RGBQUAD color{};
                color.rgbBlue = pixel[0];
                color.rgbGreen = pixel[1];
                color.rgbRed = pixel[2];
                color.rgbReserved = 0;
                return color;
            }
        }
    }

    return std::nullopt;
}

BYTE FindClosestPaletteIndex(const std::vector<WICColor>& colors, BYTE red, BYTE green, BYTE blue)
{
    if (colors.empty())
    {
        return 0;
    }

    BYTE bestIndex = 0;
    unsigned int bestDistance = std::numeric_limits<unsigned int>::max();

    for (size_t i = 0; i < colors.size(); ++i)
    {
        const WICColor color = colors[i];
        const BYTE paletteRed = static_cast<BYTE>((color >> 16) & 0xFF);
        const BYTE paletteGreen = static_cast<BYTE>((color >> 8) & 0xFF);
        const BYTE paletteBlue = static_cast<BYTE>(color & 0xFF);

        const int dr = static_cast<int>(paletteRed) - static_cast<int>(red);
        const int dg = static_cast<int>(paletteGreen) - static_cast<int>(green);
        const int db = static_cast<int>(paletteBlue) - static_cast<int>(blue);

        const unsigned int distance = static_cast<unsigned int>(dr * dr + dg * dg + db * db);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            bestIndex = static_cast<BYTE>(i);
        }
    }

    return bestIndex;
}

std::optional<BYTE> DetermineGifTransparency(const PVSaveImageInfo* info, std::vector<WICColor>& colors,
                                             IWICBitmapSource* source)
{
    if (!info)
    {
        for (size_t i = 0; i < colors.size(); ++i)
        {
            if (((colors[i] >> 24) & 0xFFu) == 0)
            {
                return static_cast<BYTE>(i);
            }
        }
        return std::nullopt;
    }

    switch (info->Transp.Flags)
    {
    case PVTF_NONE:
        return std::nullopt;
    case PVTF_INDEX:
        if (info->Transp.Value.Index < colors.size())
        {
            return info->Transp.Value.Index;
        }
        return std::nullopt;
    case PVTF_RGB:
    {
        if (colors.empty())
        {
            return std::nullopt;
        }
        const BYTE red = info->Transp.Value.RGB.Red;
        const BYTE green = info->Transp.Value.RGB.Green;
        const BYTE blue = info->Transp.Value.RGB.Blue;
        const BYTE index = FindClosestPaletteIndex(colors, red, green, blue);
        colors[index] = (static_cast<WICColor>(red) << 16) | (static_cast<WICColor>(green) << 8) |
                        static_cast<WICColor>(blue);
        return index;
    }
    case PVTF_ORIGINAL:
    {
        auto transparentPixel = FindTransparentPixel(source);
        if (!transparentPixel)
        {
            for (size_t i = 0; i < colors.size(); ++i)
            {
                if (((colors[i] >> 24) & 0xFFu) == 0)
                {
                    return static_cast<BYTE>(i);
                }
            }
            return std::nullopt;
        }
        const BYTE index = FindClosestPaletteIndex(colors, transparentPixel->rgbRed, transparentPixel->rgbGreen,
                                                   transparentPixel->rgbBlue);
        colors[index] = (static_cast<WICColor>(transparentPixel->rgbRed) << 16) |
                        (static_cast<WICColor>(transparentPixel->rgbGreen) << 8) |
                        static_cast<WICColor>(transparentPixel->rgbBlue);
        return index;
    }
    default:
        return std::nullopt;
    }
}

double ResolveDpiValue(DWORD requested, double fallback, double defaultValue)
{
    if (requested > 0)
    {
        return static_cast<double>(requested);
    }
    if (std::isfinite(fallback) && fallback > 0.0)
    {
        return fallback;
    }
    return defaultValue;
}

std::optional<BYTE> MapTiffCompression(DWORD compression)
{
    switch (compression)
    {
    case PVCS_DEFAULT:
        return std::nullopt;
    case PVCS_NO_COMPRESSION:
        return static_cast<BYTE>(WICTiffCompressionNone);
    case PVCS_CCITT_3:
        return static_cast<BYTE>(WICTiffCompressionCCITT3);
    case PVCS_CCITT_4:
        return static_cast<BYTE>(WICTiffCompressionCCITT4);
    case PVCS_LZW:
        return static_cast<BYTE>(WICTiffCompressionLZW);
    case PVCS_RLE:
        return static_cast<BYTE>(WICTiffCompressionRLE);
    case PVCS_DEFLATE:
        return static_cast<BYTE>(WICTiffCompressionZIP);
    case PVCS_JPEG_HUFFMAN:
#if defined(WICTiffCompressionJPEG)
        return static_cast<BYTE>(WICTiffCompressionJPEG);
#elif defined(WICTiffCompressionJPEGYCBCR)
        return static_cast<BYTE>(WICTiffCompressionJPEGYCBCR);
#else
        return std::nullopt;
#endif
    default:
        return std::nullopt;
    }
}

std::mutex g_errorMutex;
std::unordered_map<DWORD, std::string> g_errorTexts = {
    {PVC_OK, "OK"},
    {PVC_CANNOT_OPEN_FILE, "Unable to open image."},
    {PVC_UNSUP_FILE_TYPE, "Image format is not supported by the WIC backend."},
    {PVC_UNSUP_OUT_PARAMS, "Requested output parameters are not supported by the WIC backend."},
    {PVC_OUT_OF_MEMORY, "Out of memory."},
    {PVC_INVALID_DIMENSIONS, "Requested dimensions are invalid."},
    {PVC_CANCELED, "Operation canceled."},
    {PVC_GDI_ERROR, "A GDI call failed."},
    {PVC_READING_ERROR, "The image file appears to be corrupt or unreadable."},
    {PVC_WRITING_ERROR, "The image could not be written."},
    {PVC_UNEXPECTED_EOF, "The image data ended unexpectedly."},
};

std::unordered_map<DWORD, std::string> g_customErrorTexts;

void ClearCustomErrorText(DWORD code)
{
    std::lock_guard<std::mutex> lock(g_errorMutex);
    g_customErrorTexts.erase(code);
}

void RecordDetailedError(DWORD code, HRESULT hr, const char* stage)
{
    std::lock_guard<std::mutex> lock(g_errorMutex);
    std::string baseText = "Unknown WIC error.";
    if (stage != nullptr && strncmp(stage, "STL IPreviewHandler", 19) == 0)
    {
        baseText = "The STL IPreviewHandler could not open the file.";
    }
    else if (stage != nullptr && strncmp(stage, "Native decoder", 14) == 0)
    {
        baseText = "The native PictView decoder could not open the file.";
    }
    const auto baseIt = g_errorTexts.find(code);
    if (baseIt != g_errorTexts.end() &&
        (stage == nullptr || (strncmp(stage, "STL IPreviewHandler", 19) != 0 &&
                              strncmp(stage, "Native decoder", 14) != 0)))
    {
        baseText = baseIt->second;
    }

    std::ostringstream stream;
    stream << baseText;
    if (stage && stage[0] != '\0')
    {
        stream << " (stage: " << stage;
    }
    else
    {
        stream << " (stage: unknown";
    }
    stream << ", hr=0x" << std::uppercase << std::hex << std::setfill('0') << std::setw(8)
           << static_cast<unsigned long>(static_cast<DWORD>(hr)) << std::dec << ')';
    g_customErrorTexts[code] = stream.str();
}

bool PathLooksLikeExif(LPCWSTR path)
{
    if (!path)
    {
        return false;
    }
    if (wcsstr(path, L"exif") != nullptr)
    {
        return true;
    }
    if (wcsstr(path, L"{ushort=34665}") != nullptr)
    {
        return true;
    }
    return false;
}

bool QueryReaderContainsExif(IWICMetadataQueryReader* query)
{
    if (!query)
    {
        return false;
    }
    static const wchar_t* kProbePaths[] = {
        L"/ifd/exif:ExifVersion",
        L"/ifd/{ushort=34665}",
        L"/app1/ifd/exif:ExifVersion",
        L"/app1/{ushort=34665}"
    };
    PROPVARIANT value;
    for (const auto* path : kProbePaths)
    {
        PropVariantInit(&value);
        const HRESULT hr = query->GetMetadataByName(path, &value);
        PropVariantClear(&value);
        if (SUCCEEDED(hr))
        {
            return true;
        }
    }

    PropVariantInit(&value);
    const HRESULT ifdHr = query->GetMetadataByName(L"/ifd", &value);
    if (SUCCEEDED(ifdHr))
    {
        bool hasExif = true;
        if (value.vt == VT_UNKNOWN && value.punkVal)
        {
            ComPtr<IWICMetadataQueryReader> nested;
            if (SUCCEEDED(value.punkVal->QueryInterface(IID_PPV_ARGS(&nested))) && nested)
            {
                hasExif = QueryReaderContainsExif(nested.Get());
            }
        }
        PropVariantClear(&value);
        if (hasExif)
        {
            return true;
        }
    }
    else
    {
        PropVariantClear(&value);
    }

    ComPtr<IEnumString> names;
    if (SUCCEEDED(query->GetEnumerator(&names)) && names)
    {
        LPOLESTR rawName = nullptr;
        ULONG fetched = 0;
        while (names->Next(1, &rawName, &fetched) == S_OK)
        {
            if (rawName)
            {
                const bool looksLikeExif = PathLooksLikeExif(rawName);
                if (looksLikeExif)
                {
                    PROPVARIANT enumValue;
                    PropVariantInit(&enumValue);
                    const HRESULT hr = query->GetMetadataByName(rawName, &enumValue);
                    bool hasExif = false;
                    if (SUCCEEDED(hr))
                    {
                        if (enumValue.vt == VT_UNKNOWN && enumValue.punkVal)
                        {
                            ComPtr<IWICMetadataQueryReader> nested;
                            if (SUCCEEDED(enumValue.punkVal->QueryInterface(IID_PPV_ARGS(&nested))) && nested)
                            {
                                hasExif = QueryReaderContainsExif(nested.Get());
                            }
                        }
                        else
                        {
                            hasExif = true;
                        }
                    }
                    PropVariantClear(&enumValue);
                    CoTaskMemFree(rawName);
                    rawName = nullptr;
                    if (hasExif)
                    {
                        return true;
                    }
                }
                if (rawName)
                {
                    CoTaskMemFree(rawName);
                    rawName = nullptr;
                }
            }
        }
    }

    return false;
}

bool ReaderContainsExif(IWICMetadataReader* reader)
{
    if (!reader)
    {
        return false;
    }
    GUID format = {};
    if (SUCCEEDED(reader->GetMetadataFormat(&format)))
    {
        if (format == GUID_MetadataFormatExif || format == GUID_MetadataFormatIfd)
        {
            return true;
        }
    }

    ComPtr<IWICMetadataQueryReader> query;
    if (SUCCEEDED(reader->QueryInterface(IID_PPV_ARGS(&query))) && query)
    {
        if (QueryReaderContainsExif(query.Get()))
        {
            return true;
        }
    }

    ComPtr<IWICMetadataBlockReader> blockReader;
    if (SUCCEEDED(reader->QueryInterface(IID_PPV_ARGS(&blockReader))) && blockReader)
    {
        UINT count = 0;
        if (SUCCEEDED(blockReader->GetCount(&count)))
        {
            for (UINT i = 0; i < count; ++i)
            {
                ComPtr<IWICMetadataReader> child;
                if (SUCCEEDED(blockReader->GetReaderByIndex(i, &child)) && child)
                {
                    if (ReaderContainsExif(child.Get()))
                    {
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

bool SourceContainsExif(IUnknown* source)
{
    if (!source)
    {
        return false;
    }
    ComPtr<IWICMetadataBlockReader> blockReader;
    if (FAILED(source->QueryInterface(IID_PPV_ARGS(&blockReader))) || !blockReader)
    {
        return false;
    }
    UINT count = 0;
    if (FAILED(blockReader->GetCount(&count)))
    {
        return false;
    }
    for (UINT i = 0; i < count; ++i)
    {
        ComPtr<IWICMetadataReader> reader;
        if (SUCCEEDED(blockReader->GetReaderByIndex(i, &reader)) && reader)
        {
            if (ReaderContainsExif(reader.Get()))
            {
                return true;
            }
        }
    }
    return false;
}

bool FrameContainsExif(IWICBitmapFrameDecode* frame)
{
    if (!frame)
    {
        return false;
    }
    if (SourceContainsExif(frame))
    {
        return true;
    }
    ComPtr<IWICMetadataQueryReader> query;
    if (SUCCEEDED(frame->GetMetadataQueryReader(&query)) && query)
    {
        if (QueryReaderContainsExif(query.Get()))
        {
            return true;
        }
    }
    return false;
}

bool RawReaderHasCameraModel(IWICMetadataQueryReader* query)
{
    if (!query)
        return false;
    PROPVARIANT model{};
    const HRESULT hr = query->GetMetadataByName(L"/ifd/{ushort=272}", &model);
    const bool present = SUCCEEDED(hr) &&
                         ((model.vt == VT_LPSTR && model.pszVal && *model.pszVal) ||
                          (model.vt == VT_LPWSTR && model.pwszVal && *model.pwszVal));
    PropVariantClear(&model);
    return present;
}

bool TryExtractDelayHundredths(const PROPVARIANT& value, UINT& hundredths)
{
    switch (value.vt)
    {
    case VT_UI1:
        hundredths = value.bVal;
        return true;
    case VT_UI2:
        hundredths = value.uiVal;
        return true;
    case VT_UI4:
        hundredths = static_cast<UINT>(value.ulVal);
        return true;
    case VT_UI8:
        hundredths = static_cast<UINT>(std::min<ULONGLONG>(value.uhVal.QuadPart,
                                                           static_cast<ULONGLONG>(std::numeric_limits<UINT>::max())));
        return true;
    case VT_UINT:
        hundredths = value.uintVal;
        return true;
    case VT_R4:
        hundredths = static_cast<UINT>(value.fltVal);
        return true;
    case VT_R8:
        hundredths = static_cast<UINT>(value.dblVal);
        return true;
    case (VT_VECTOR | VT_UI1):
        if (value.caub.cElems > 0 && value.caub.pElems)
        {
            hundredths = value.caub.pElems[0];
            return true;
        }
        break;
    case (VT_VECTOR | VT_UI2):
        if (value.caui.cElems > 0 && value.caui.pElems)
        {
            hundredths = value.caui.pElems[0];
            return true;
        }
        break;
    case (VT_VECTOR | VT_UI4):
        if (value.caul.cElems > 0 && value.caul.pElems)
        {
            hundredths = static_cast<UINT>(value.caul.pElems[0]);
            return true;
        }
        break;
    case (VT_VECTOR | VT_UI8):
        if (value.cauh.cElems > 0 && value.cauh.pElems)
        {
            hundredths = static_cast<UINT>(std::min<ULONGLONG>(value.cauh.pElems[0].QuadPart,
                                                               static_cast<ULONGLONG>(std::numeric_limits<UINT>::max())));
            return true;
        }
        break;
    default:
        break;
    }
    return false;
}

bool TryReadDelayHundredths(IWICMetadataQueryReader* reader, LPCWSTR name, UINT& hundredths)
{
    if (!reader || !name)
    {
        return false;
    }
    PROPVARIANT value;
    PropVariantInit(&value);
    const HRESULT hr = reader->GetMetadataByName(name, &value);
    if (FAILED(hr))
    {
        PropVariantClear(&value);
        return false;
    }
    const bool extracted = TryExtractDelayHundredths(value, hundredths);
    PropVariantClear(&value);
    return extracted;
}

bool TryReadUnsignedMetadata(IWICMetadataQueryReader* reader, LPCWSTR name, UINT& value)
{
    if (!reader || !name)
    {
        return false;
    }

    PROPVARIANT rawValue;
    PropVariantInit(&rawValue);
    const HRESULT hr = reader->GetMetadataByName(name, &rawValue);
    if (FAILED(hr))
    {
        PropVariantClear(&rawValue);
        return false;
    }

    UINT extracted = 0;
    const HRESULT convertHr = PropVariantToUInt32(rawValue, &extracted);
    PropVariantClear(&rawValue);
    if (FAILED(convertHr))
    {
        return false;
    }

    value = extracted;
    return true;
}

DWORD ClampDelayHundredthsToMilliseconds(UINT hundredths)
{
    if (hundredths == 0)
    {
        hundredths = 10; // default to 100 ms when delay is unspecified
    }
    const ULONGLONG delayMs64 = static_cast<ULONGLONG>(hundredths) * 10ull;
    return delayMs64 > std::numeric_limits<DWORD>::max() ? std::numeric_limits<DWORD>::max()
                                                         : static_cast<DWORD>(delayMs64);
}

DWORD GetFrameDelayMilliseconds(IWICBitmapFrameDecode* frame)
{
    if (!frame)
    {
        return 0;
    }
    ComPtr<IWICMetadataQueryReader> query;
    if (FAILED(frame->GetMetadataQueryReader(&query)) || !query)
    {
        return 0;
    }

    UINT hundredths = 0;
    static constexpr const wchar_t* kDelayPaths[] = {
        L"/grctlext/DelayTime",            // Some decoders expose DelayTime
        L"/grctlext/Delay",                // WIC animated GIF sample uses Delay
        L"/ifd/{ushort=0x5100}",           // TIFF/PropertyTagFrameDelay
        L"/xmp/GIF:DelayTime",             // XMP GIF namespace (fallback)
        L"/xmp/MM:FrameDelay",             // Additional XMP metadata some encoders emit
        L"/xmp/extensibility/Animation/FrameDelay"
    };
    for (const auto* path : kDelayPaths)
    {
        if (TryReadDelayHundredths(query.Get(), path, hundredths))
        {
            return ClampDelayHundredthsToMilliseconds(hundredths);
        }
    }
    return 0;
}

DWORD MapGifDisposalToPv(UINT disposal)
{
    switch (disposal & 0x7u)
    {
    case 1:
        return PVDM_UNMODIFIED;
    case 2:
        return PVDM_BACKGROUND;
    case 3:
        return PVDM_PREVIOUS;
    default:
        return PVDM_UNDEFINED;
    }
}

const char* LookupError(DWORD code)
{
    std::lock_guard<std::mutex> lock(g_errorMutex);
    const auto customIt = g_customErrorTexts.find(code);
    if (customIt != g_customErrorTexts.end())
    {
        return customIt->second.c_str();
    }
    const auto it = g_errorTexts.find(code);
    if (it != g_errorTexts.end())
    {
        return it->second.c_str();
    }
    static std::string fallback = "Unknown WIC error.";
    return fallback.c_str();
}

ULONGLONG AbsoluteDimension(LONGLONG value)
{
    if (value >= 0)
    {
        return static_cast<ULONGLONG>(value);
    }
    if (value == std::numeric_limits<LONGLONG>::min())
    {
        return static_cast<ULONGLONG>(std::numeric_limits<LONGLONG>::max()) + 1ull;
    }
    return static_cast<ULONGLONG>(-(value + 1)) + 1;
}

LONG ClampUnsignedToLong(ULONGLONG value)
{
    return value > static_cast<ULONGLONG>(std::numeric_limits<LONG>::max())
               ? std::numeric_limits<LONG>::max()
               : static_cast<LONG>(value);
}

DWORD ClampToDword(ULONGLONG value)
{
    return value > static_cast<ULONGLONG>(std::numeric_limits<DWORD>::max())
               ? std::numeric_limits<DWORD>::max()
               : static_cast<DWORD>(value);
}


std::wstring AddExtendedPrefixIfNeeded(const std::wstring& path)
{
    if (path.empty() || path.rfind(L"\\\\?\\", 0) == 0 || path.length() < MAX_PATH)
    {
        return path;
    }
    if (path.rfind(L"\\\\", 0) == 0)
    {
        return std::wstring(L"\\\\?\\UNC\\") + path.substr(2);
    }
    return std::wstring(L"\\\\?\\") + path;
}

DWORD QueryFileSize(const std::wstring& path)
{
    if (path.empty())
    {
        return 0;
    }

    WIN32_FILE_ATTRIBUTE_DATA attributes{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &attributes))
    {
        return 0;
    }

    ULARGE_INTEGER size;
    size.LowPart = attributes.nFileSizeLow;
    size.HighPart = attributes.nFileSizeHigh;
    return ClampToDword(size.QuadPart);
}

size_t NormalizeFrameIndex(const ImageHandle& handle, int requestedIndex, size_t fallbackIndex = 0)
{
    if (handle.frames.empty())
    {
        return 0;
    }

    size_t index = fallbackIndex;
    if (index >= handle.frames.size())
    {
        index = handle.frames.size() - 1;
    }

    if (requestedIndex >= 0)
    {
        index = static_cast<size_t>(requestedIndex);
        if (index >= handle.frames.size())
        {
            index = handle.frames.size() - 1;
        }
    }

    return index;
}

HRESULT PopulateFrameFromBitmapHandle(Backend& backend, FrameData& frame, HBITMAP bitmap)
{
    if (!bitmap)
    {
        return E_INVALIDARG;
    }

    DIBSECTION dib{};
    const int objectSize = GetObjectW(bitmap, sizeof(dib), &dib);
    if (objectSize == 0)
    {
        const DWORD error = GetLastError();
        return HRESULT_FROM_WIN32(error != 0 ? error : ERROR_INVALID_DATA);
    }

    const LONG widthLong = dib.dsBm.bmWidth;
    const LONG heightLong = dib.dsBm.bmHeight;
    if (widthLong <= 0 || heightLong == 0)
    {
        return WINCODEC_ERR_INVALIDPARAMETER;
    }

    const UINT width = static_cast<UINT>(widthLong);
    const UINT height = static_cast<UINT>(heightLong < 0 ? -heightLong : heightLong);

    HRESULT hr = AllocatePixelStorage(frame, width, height);
    if (FAILED(hr))
    {
        return hr;
    }

    frame.rawWidth = width;
    frame.rawHeight = height;
    frame.rawStride = frame.stride;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = static_cast<LONG>(width);
    bmi.bmiHeader.biHeight = -static_cast<LONG>(height);
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc)
    {
        const DWORD error = GetLastError();
        frame.pixels.clear();
        frame.compositedPixels.clear();
        frame.stride = 0;
        return HRESULT_FROM_WIN32(error != 0 ? error : ERROR_NOT_ENOUGH_MEMORY);
    }

    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    const int lines = GetDIBits(dc, bitmap, 0, height, frame.pixels.data(), &bmi, DIB_RGB_COLORS);
    if (oldBitmap)
    {
        SelectObject(dc, oldBitmap);
    }
    DeleteDC(dc);

    if (lines == 0)
    {
        const DWORD error = GetLastError();
        frame.pixels.clear();
        frame.compositedPixels.clear();
        frame.stride = 0;
        return HRESULT_FROM_WIN32(error != 0 ? error : ERROR_INVALID_DATA);
    }

    if (dib.dsBm.bmBitsPixel < 32)
    {
        BYTE* pixels = frame.pixels.data();
        const size_t pixelCount = static_cast<size_t>(width) * height;
        for (size_t i = 0; i < pixelCount; ++i)
        {
            pixels[i * 4 + 3] = 255;
        }
    }

    frame.sourcePixelFormat = GUID_WICPixelFormat32bppBGRA;
    const UINT sourceBits = dib.dsBm.bmBitsPixel > 0 ? static_cast<UINT>(dib.dsBm.bmBitsPixel) : 32u;
    frame.bitsPerPixel = sourceBits;
    frame.reportedBitDepth = sourceBits;
    frame.paletteColorCount = 0;
    frame.colorModel = PVCM_RGB;
    frame.reportedColors = DetermineColorCount(frame.sourcePixelFormat, frame.bitsPerPixel, frame.paletteColorCount,
                                              frame.colorModel);
    frame.realizePalette = false;
    frame.hasGifFrameRect = false;
    frame.gifFrameRect.left = 0;
    frame.gifFrameRect.top = 0;
    frame.gifFrameRect.right = ClampUnsignedToLong(static_cast<ULONGLONG>(width));
    frame.gifFrameRect.bottom = ClampUnsignedToLong(static_cast<ULONGLONG>(height));

    frame.rect.left = 0;
    frame.rect.top = 0;
    frame.rect.right = ClampUnsignedToLong(static_cast<ULONGLONG>(width));
    frame.rect.bottom = ClampUnsignedToLong(static_cast<ULONGLONG>(height));
    frame.disposal = PVDM_UNDEFINED;

    hr = FinalizeDecodedFrame(&backend, frame);
    if (FAILED(hr))
    {
        return hr;
    }
    return S_OK;
}

HRESULT AllocateBuffer(std::vector<BYTE>& buffer, size_t size)
{
    try
    {
        buffer.resize(size);
    }
    catch (const std::bad_alloc&)
    {
        buffer.clear();
        return E_OUTOFMEMORY;
    }
    return S_OK;
}

HRESULT AllocatePixelStorage(FrameData& frame, UINT width, UINT height)
{
    if (width == 0 || height == 0)
    {
        return WINCODEC_ERR_INVALIDPARAMETER;
    }
    if (width > kMaxGdiDimension || height > kMaxGdiDimension)
    {
        return WINCODEC_ERR_INVALIDPARAMETER;
    }

    const ULONGLONG stride64 = static_cast<ULONGLONG>(width) * kBytesPerPixel;
    if (stride64 > std::numeric_limits<UINT>::max())
    {
        return E_OUTOFMEMORY;
    }

    const ULONGLONG buffer64 = stride64 * static_cast<ULONGLONG>(height);
    if (height != 0 && buffer64 / height != stride64)
    {
        return E_OUTOFMEMORY;
    }
    if (buffer64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
    {
        return E_OUTOFMEMORY;
    }
    if (buffer64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()))
    {
        return E_OUTOFMEMORY;
    }

    frame.width = width;
    frame.height = height;
    frame.stride = static_cast<UINT>(stride64);
    frame.rawWidth = width;
    frame.rawHeight = height;
    frame.rawStride = static_cast<UINT>(stride64);
    frame.compositedPixels.clear();

    HRESULT hr = AllocateBuffer(frame.pixels, static_cast<size_t>(buffer64));
    if (FAILED(hr))
    {
        frame.stride = 0;
        return hr;
    }
    return S_OK;
}

const GuidMapping kEncoderMappings[] = {
    {PVF_BMP, GUID_ContainerFormatBmp, GUID_WICPixelFormat32bppBGRA},
    {PVF_PNG, GUID_ContainerFormatPng, GUID_WICPixelFormat32bppBGRA},
    {PVF_JPG, GUID_ContainerFormatJpeg, GUID_WICPixelFormat24bppBGR},
    {PVF_TIFF, GUID_ContainerFormatTiff, GUID_WICPixelFormat32bppBGRA},
    {PVF_GIF, GUID_ContainerFormatGif, GUID_WICPixelFormat8bppIndexed},
    {PVF_ICO, GUID_ContainerFormatIco, GUID_WICPixelFormat32bppBGRA},
};

std::optional<PixelFormatSelection> DeterminePixelFormat(const GuidMapping& mapping, LPPVSaveImageInfo info)
{
    PixelFormatSelection selection{};
    selection.pixelFormat = mapping.pixelFormat;
    selection.paletteEntries = MapPixelFormatToColors(mapping.pixelFormat);
    selection.isIndexed = selection.paletteEntries > 0;
    selection.isGray = false;

    if (!info)
    {
        return selection;
    }

    auto chooseIndexed = [&](UINT colorCount) {
        UINT clamped = std::max<UINT>(colorCount, 2u);
        UINT bits = 0;
        while (((1u << bits) < clamped) && bits < 8)
        {
            ++bits;
        }
        if (bits == 0)
        {
            bits = 1;
        }
        if (bits <= 1)
        {
            selection.pixelFormat = GUID_WICPixelFormat1bppIndexed;
            selection.paletteEntries = 2;
        }
        else if (bits <= 4)
        {
            selection.pixelFormat = GUID_WICPixelFormat4bppIndexed;
            selection.paletteEntries = 1u << 4;
        }
        else
        {
            selection.pixelFormat = GUID_WICPixelFormat8bppIndexed;
            selection.paletteEntries = 1u << bits;
            if (selection.paletteEntries > 256)
            {
                selection.paletteEntries = 256;
            }
        }
        selection.isIndexed = true;
    };

    const DWORD colors = info->Colors;
    if (info->ColorModel == PVCM_GRAYS)
    {
        if (colors == 2)
        {
            chooseIndexed(2);
        }
        else
        {
            selection.pixelFormat = GUID_WICPixelFormat8bppGray;
            selection.paletteEntries = 0;
            selection.isIndexed = false;
        }
        selection.isGray = true;
        return selection;
    }

    if (colors != 0 && colors <= 256)
    {
        chooseIndexed(colors);
        return selection;
    }

    switch (colors)
    {
    case PV_COLOR_HC15:
        selection.pixelFormat = GUID_WICPixelFormat16bppBGR555;
        selection.paletteEntries = 0;
        selection.isIndexed = false;
        return selection;
    case PV_COLOR_HC16:
        selection.pixelFormat = GUID_WICPixelFormat16bppBGR565;
        selection.paletteEntries = 0;
        selection.isIndexed = false;
        return selection;
    case PV_COLOR_TC24:
        selection.pixelFormat = GUID_WICPixelFormat24bppBGR;
        selection.paletteEntries = 0;
        selection.isIndexed = false;
        return selection;
    case PV_COLOR_TC32:
        if (mapping.container == GUID_ContainerFormatJpeg)
        {
            if (info->ColorModel == PVCM_GRAYS)
            {
                selection.pixelFormat = GUID_WICPixelFormat24bppBGR;
            }
            else
            {
                selection.pixelFormat = GUID_WICPixelFormat32bppCMYK;
            }
        }
        else
        {
            selection.pixelFormat = GUID_WICPixelFormat32bppBGRA;
        }
        selection.paletteEntries = 0;
        selection.isIndexed = false;
        return selection;
    default:
        break;
    }

    if (mapping.container == GUID_ContainerFormatJpeg)
    {
        selection.pixelFormat = info->ColorModel == PVCM_GRAYS ? GUID_WICPixelFormat8bppGray : GUID_WICPixelFormat24bppBGR;
        selection.isGray = info->ColorModel == PVCM_GRAYS;
        selection.paletteEntries = 0;
        selection.isIndexed = false;
        return selection;
    }

    return selection;
}

HRESULT CreateDecoder(Backend& backend, const std::wstring& path, IWICBitmapDecoder** decoder)
{
    auto factory = backend.Factory();
    if (!factory)
    {
        return E_POINTER;
    }
    HRESULT hr = factory->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                                    WICDecodeMetadataCacheOnDemand, decoder);
    if (SUCCEEDED(hr) && decoder && *decoder)
    {
        return hr;
    }

    ComPtr<IStream> stream;
    hr = SHCreateStreamOnFileEx(path.c_str(), STGM_READ | STGM_SHARE_DENY_WRITE, FILE_ATTRIBUTE_NORMAL, FALSE, nullptr,
                                &stream);
    if (FAILED(hr) || !stream)
    {
        return hr;
    }
    return factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnDemand, decoder);
}

bool FirstFrameSize(IWICBitmapDecoder* decoder, UINT& width, UINT& height)
{
    ComPtr<IWICBitmapFrameDecode> frame;
    return SUCCEEDED(decoder->GetFrame(0, &frame)) && frame &&
           SUCCEEDED(frame->GetSize(&width, &height)) && width && height;
}

bool IsReducedDngFrame(UINT width, UINT height, UINT rawWidth, UINT rawHeight)
{
    // Keep the default crop when the RAW codec merely adds sensor border pixels.
    return rawWidth >= width && rawHeight >= height &&
           static_cast<ULONGLONG>(rawWidth) * rawHeight / 2 >= static_cast<ULONGLONG>(width) * height;
}

void ChooseDngViewerDecoders(IWICImagingFactory* factory, const std::wstring& path,
                             ComPtr<IWICBitmapDecoder>& preferred, ComPtr<IWICBitmapDecoder>& fallback)
{
    GUID format{};
    UINT count = 0;
    if (FAILED(preferred->GetContainerFormat(&format)) || format != GUID_ContainerFormatAdng ||
        (SUCCEEDED(preferred->GetFrameCount(&count)) && count > 1))
        return;

    ComPtr<IWICBitmapDecoder> raw;
    ComPtr<IWICStream> stream;
    if (FAILED(factory->CreateDecoder(GUID_ContainerFormatRaw, nullptr, &raw)) ||
        FAILED(factory->CreateStream(&stream)) || FAILED(stream->InitializeFromFilename(path.c_str(), GENERIC_READ)) ||
        FAILED(raw->Initialize(stream.Get(), WICDecodeMetadataCacheOnDemand)))
        return;

    UINT rawWidth = 0, rawHeight = 0;
    if (!FirstFrameSize(raw.Get(), rawWidth, rawHeight))
        return;
    fallback = std::move(raw);
    UINT width = 0, height = 0;
    if (!FirstFrameSize(preferred.Get(), width, height) || IsReducedDngFrame(width, height, rawWidth, rawHeight))
        preferred.Swap(fallback);
}

HRESULT CreateDecoderFromMemory(Backend& backend, const BYTE* data, size_t size, IWICBitmapDecoder** decoder)
{
    auto factory = backend.Factory();
    if (!factory || !data || size == 0)
    {
        return E_INVALIDARG;
    }
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!memory)
    {
        return E_OUTOFMEMORY;
    }
    void* locked = GlobalLock(memory);
    if (!locked)
    {
        GlobalFree(memory);
        return E_OUTOFMEMORY;
    }
    memcpy(locked, data, size);
    GlobalUnlock(memory);
    ComPtr<IStream> stream;
    HRESULT hr = CreateStreamOnHGlobal(memory, TRUE, &stream);
    if (FAILED(hr))
    {
        GlobalFree(memory);
        return hr;
    }
    return factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnDemand, decoder);
}

bool IsIgnorableColorProfileError(HRESULT hr)
{
    switch (hr)
    {
    case WINCODEC_ERR_UNSUPPORTEDOPERATION:
    case WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT:
    case WINCODEC_ERR_PROPERTYNOTSUPPORTED:
    case WINCODEC_ERR_UNSUPPORTEDVERSION:
#ifdef WINCODEC_ERR_PROFILENOTASSOCIATED
    case WINCODEC_ERR_PROFILENOTASSOCIATED:
#endif
#ifdef WINCODEC_ERR_PROFILEINVALID
    case WINCODEC_ERR_PROFILEINVALID:
#endif
    case E_NOTIMPL:
        return true;
    default:
        return false;
    }
}

HRESULT ApplyEmbeddedColorProfile(ImageHandle& handle, FrameData& frame)
{
    if (frame.colorConvertedSource)
    {
        return S_OK;
    }

    IWICImagingFactory* factory = handle.backend->Factory();
    if (!factory)
    {
        return E_POINTER;
    }

    UINT contextCount = 0;
    HRESULT hr = frame.frame->GetColorContexts(0, nullptr, &contextCount);
    if (FAILED(hr))
    {
        return hr;
    }
    if (contextCount == 0)
    {
        return WINCODEC_ERR_UNSUPPORTEDOPERATION;
    }

    std::vector<Microsoft::WRL::ComPtr<IWICColorContext>> sourceContexts(contextCount);
    std::vector<IWICColorContext*> rawContexts(contextCount);
    for (UINT i = 0; i < contextCount; ++i)
    {
        hr = factory->CreateColorContext(&sourceContexts[i]);
        if (FAILED(hr))
        {
            return hr;
        }
        rawContexts[i] = sourceContexts[i].Get();
    }

    hr = frame.frame->GetColorContexts(contextCount, rawContexts.data(), &contextCount);
    if (FAILED(hr))
    {
        return hr;
    }
    if (contextCount == 0)
    {
        return WINCODEC_ERR_UNSUPPORTEDOPERATION;
    }

    Microsoft::WRL::ComPtr<IWICColorContext> destinationContext;
    hr = factory->CreateColorContext(&destinationContext);
    if (FAILED(hr))
    {
        return hr;
    }
    hr = destinationContext->InitializeFromExifColorSpace(0x1); // sRGB
    if (FAILED(hr))
    {
        return hr;
    }

    Microsoft::WRL::ComPtr<IWICColorTransform> transform;
    static const GUID kCLSID_WICColorTransform =
        {0xB66F034F, 0xD0E2, 0x40AB, {0xB4, 0x36, 0x6D, 0xE3, 0x9E, 0x32, 0x1A, 0x94}};
    hr = CoCreateInstance(kCLSID_WICColorTransform, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&transform));
    if (FAILED(hr))
    {
        if (hr == REGDB_E_CLASSNOTREG)
        {
            return WINCODEC_ERR_UNSUPPORTEDOPERATION;
        }
        return hr;
    }

    if (rawContexts.empty())
    {
        return WINCODEC_ERR_UNSUPPORTEDOPERATION;
    }
    IWICColorContext* sourceContext = rawContexts[0];
    hr = transform->Initialize(frame.frame.Get(), sourceContext, destinationContext.Get(), GUID_WICPixelFormat32bppBGRA);
    if (FAILED(hr))
    {
        return hr;
    }

    hr = transform.As(&frame.colorConvertedSource);
    return hr;
}

void UnpremultiplyBuffer(std::vector<BYTE>& buffer, UINT width, UINT height, UINT stride)
{
    if (buffer.empty() || width == 0 || height == 0)
    {
        return;
    }

    const size_t rowStride = static_cast<size_t>(stride);
    const size_t expectedStride = static_cast<size_t>(width) * kBytesPerPixel;
    if (rowStride < expectedStride)
    {
        return;
    }

    BYTE* data = buffer.data();
    for (UINT y = 0; y < height; ++y)
    {
        BYTE* row = data + rowStride * static_cast<size_t>(y);
        for (UINT x = 0; x < width; ++x)
        {
            BYTE* pixel = row + static_cast<size_t>(x) * kBytesPerPixel;
            const BYTE alpha = pixel[3];
            if (alpha == 0)
            {
                pixel[0] = 0;
                pixel[1] = 0;
                pixel[2] = 0;
                continue;
            }
            if (alpha == 255)
            {
                continue;
            }

            const unsigned int a = alpha;
            pixel[0] = static_cast<BYTE>((static_cast<unsigned int>(pixel[0]) * 255u + a / 2u) / a);
            pixel[1] = static_cast<BYTE>((static_cast<unsigned int>(pixel[1]) * 255u + a / 2u) / a);
            pixel[2] = static_cast<BYTE>((static_cast<unsigned int>(pixel[2]) * 255u + a / 2u) / a);
        }
    }
}

void PremultiplyGifBuffer(std::vector<BYTE>& buffer, UINT width, UINT height, UINT stride)
{
    if (buffer.empty() || width == 0 || height == 0)
    {
        return;
    }

    const size_t rowStride = static_cast<size_t>(stride);
    for (UINT y = 0; y < height; ++y)
    {
        BYTE* row = buffer.data() + static_cast<size_t>(y) * rowStride;
        for (UINT x = 0; x < width; ++x)
        {
            BYTE* pixel = row + static_cast<size_t>(x) * kBytesPerPixel;
            const BYTE alpha = pixel[3];
            if (alpha < 128)
            {
                pixel[0] = 0;
                pixel[1] = 0;
                pixel[2] = 0;
                pixel[3] = 0;
                continue;
            }
            if (pixel[3] != 255)
            {
                pixel[3] = 255;
            }

            const unsigned int a = pixel[3];
            pixel[0] = static_cast<BYTE>((static_cast<unsigned int>(pixel[0]) * a + 127u) / 255u);
            pixel[1] = static_cast<BYTE>((static_cast<unsigned int>(pixel[1]) * a + 127u) / 255u);
            pixel[2] = static_cast<BYTE>((static_cast<unsigned int>(pixel[2]) * a + 127u) / 255u);
        }
    }
}

HRESULT CopyBgraFromSource(FrameData& frame, IWICBitmapSource* source)
{
    if (!source)
    {
        return E_POINTER;
    }

    UINT width = 0;
    UINT height = 0;
    HRESULT hr = source->GetSize(&width, &height);
    if (FAILED(hr))
    {
        return hr;
    }

    UINT targetWidth = width;
    UINT targetHeight = height;
    if (frame.rawWidth > 0 && frame.rawWidth <= width)
    {
        targetWidth = frame.rawWidth;
    }
    if (frame.rawHeight > 0 && frame.rawHeight <= height)
    {
        targetHeight = frame.rawHeight;
    }

    WICRect rect{};
    rect.X = 0;
    rect.Y = 0;
    rect.Width = static_cast<INT>(targetWidth);
    rect.Height = static_cast<INT>(targetHeight);

    hr = AllocatePixelStorage(frame, targetWidth, targetHeight);
    if (FAILED(hr))
    {
        return hr;
    }

    const UINT bufferSize = static_cast<UINT>(frame.pixels.size());

    hr = source->CopyPixels(&rect, frame.stride, bufferSize, frame.pixels.data());
    if (FAILED(hr))
    {
        frame.pixels.clear();
        frame.compositedPixels.clear();
        frame.stride = 0;
        return hr;
    }

    frame.rawWidth = targetWidth;
    frame.rawHeight = targetHeight;
    frame.rawStride = frame.stride;

    if (frame.pixelsArePremultiplied)
    {
        UnpremultiplyBuffer(frame.pixels, targetWidth, targetHeight, frame.stride);
    }

    ApplyGifTransparentIndices(frame);

    return S_OK;
}

void ApplyGifTransparentIndices(FrameData& frame)
{
    if (!frame.gifHasTransparentColor || !frame.frame)
    {
        return;
    }

    const UINT width = frame.rawWidth > 0 ? frame.rawWidth : frame.width;
    const UINT height = frame.rawHeight > 0 ? frame.rawHeight : frame.height;
    if (width == 0 || height == 0)
    {
        return;
    }

    GUID sourceFormat{};
    if (FAILED(frame.frame->GetPixelFormat(&sourceFormat)))
    {
        return;
    }

    UINT bitsPerPixel = 0;
    if (sourceFormat == GUID_WICPixelFormat8bppIndexed)
    {
        bitsPerPixel = 8;
    }
    else if (sourceFormat == GUID_WICPixelFormat4bppIndexed)
    {
        bitsPerPixel = 4;
    }
#if defined(GUID_WICPixelFormat2bppIndexed)
    else if (sourceFormat == GUID_WICPixelFormat2bppIndexed)
    {
        bitsPerPixel = 2;
    }
#endif
    else if (sourceFormat == GUID_WICPixelFormat1bppIndexed)
    {
        bitsPerPixel = 1;
    }
    else
    {
        return;
    }

    const UINT indexStride = static_cast<UINT>((static_cast<ULONGLONG>(width) * bitsPerPixel + 7ull) / 8ull);
    if (indexStride == 0)
    {
        return;
    }

    const size_t bufferSize = static_cast<size_t>(indexStride) * static_cast<size_t>(height);
    if (bufferSize == 0)
    {
        return;
    }

    std::vector<BYTE> indices;
    if (FAILED(AllocateBuffer(indices, bufferSize)))
    {
        return;
    }

    HRESULT hr = frame.frame->CopyPixels(nullptr, indexStride, static_cast<UINT>(indices.size()), indices.data());
    if (FAILED(hr))
    {
        return;
    }

    auto extractIndex = [bitsPerPixel](const BYTE* row, UINT x) -> BYTE {
        switch (bitsPerPixel)
        {
        case 8:
            return row[x];
        case 4:
        {
            const BYTE packed = row[x / 2];
            if ((x & 1u) == 0)
            {
                return static_cast<BYTE>(packed >> 4);
            }
            return static_cast<BYTE>(packed & 0x0Fu);
        }
        case 2:
        {
            const BYTE packed = row[x / 4];
            const UINT shift = 6u - ((x & 3u) * 2u);
            return static_cast<BYTE>((packed >> shift) & 0x03u);
        }
        case 1:
        default:
        {
            const BYTE packed = row[x / 8];
            const UINT shift = 7u - (x & 7u);
            return static_cast<BYTE>((packed >> shift) & 0x01u);
        }
        }
    };

    BYTE* dstBase = frame.pixels.data();
    const size_t dstStride = static_cast<size_t>(frame.stride);
    const BYTE transparentIndex = frame.gifTransparentIndex;

    for (UINT y = 0; y < height; ++y)
    {
        const BYTE* srcRow = indices.data() + static_cast<size_t>(y) * indexStride;
        BYTE* dstRow = dstBase + static_cast<size_t>(y) * dstStride;
        for (UINT x = 0; x < width; ++x)
        {
            const BYTE paletteIndex = extractIndex(srcRow, x);
            if (paletteIndex != transparentIndex)
            {
                continue;
            }

            BYTE* pixel = dstRow + static_cast<size_t>(x) * kBytesPerPixel;
            pixel[0] = 0;
            pixel[1] = 0;
            pixel[2] = 0;
            pixel[3] = 0;
        }
    }
}

HRESULT CompositeGifFrame(ImageHandle& handle, size_t index)
{
    if (index >= handle.frames.size())
    {
        return E_INVALIDARG;
    }

    FrameData& frame = handle.frames[index];
    const bool multiFrameAnimation = handle.frames.size() > 1;
    const LONG canvasWidthLong = handle.canvasWidth > 0 ? handle.canvasWidth : static_cast<LONG>(frame.width);
    const LONG canvasHeightLong = handle.canvasHeight > 0 ? handle.canvasHeight : static_cast<LONG>(frame.height);
    if (canvasWidthLong <= 0 || canvasHeightLong <= 0)
    {
        return WINCODEC_ERR_INVALIDPARAMETER;
    }

    const UINT canvasWidth = static_cast<UINT>(canvasWidthLong);
    const UINT canvasHeight = static_cast<UINT>(canvasHeightLong);
    const size_t canvasStride = static_cast<size_t>(canvasWidth) * kBytesPerPixel;
    const size_t canvasBytes = canvasStride * static_cast<size_t>(canvasHeight);
    if (canvasStride > static_cast<size_t>(std::numeric_limits<UINT>::max()))
    {
        return E_OUTOFMEMORY;
    }

    handle.canvasWidth = canvasWidthLong;
    handle.canvasHeight = canvasHeightLong;

    if (handle.gifComposeCanvas.size() != canvasBytes)
    {
        try
        {
            handle.gifComposeCanvas.resize(canvasBytes);
        }
        catch (const std::bad_alloc&)
        {
            return E_OUTOFMEMORY;
        }
    }

    const BYTE backgroundR = GetRValue(handle.formatInfo.GIF.BgColor);
    const BYTE backgroundG = GetGValue(handle.formatInfo.GIF.BgColor);
    const BYTE backgroundB = GetBValue(handle.formatInfo.GIF.BgColor);
    const BYTE backgroundA = handle.gifHasBackgroundColor ? handle.gifBackgroundAlpha : 0;
    if (index == 0 || !handle.gifCanvasInitialized)
    {
        FillBufferWithColor(handle.gifComposeCanvas, canvasWidth, canvasHeight, backgroundR, backgroundG, backgroundB,
                            backgroundA);
        handle.gifCanvasInitialized = true;
        handle.gifSavedCanvas.clear();
    }
    else
    {
        FrameData& previous = handle.frames[index - 1];
        const RECT& previousLogicalRect = previous.hasGifFrameRect ? previous.gifFrameRect : previous.rect;
        switch (previous.disposal)
        {
        case PVDM_BACKGROUND:
            ClearBufferRect(handle.gifComposeCanvas, canvasWidth, canvasHeight, previousLogicalRect, backgroundR,
                            backgroundG, backgroundB, backgroundA);
            handle.gifSavedCanvas.clear();
            break;
        case PVDM_PREVIOUS:
            if (handle.gifSavedCanvas.size() == canvasBytes)
            {
                try
                {
                    handle.gifComposeCanvas = handle.gifSavedCanvas;
                }
                catch (const std::bad_alloc&)
                {
                    return E_OUTOFMEMORY;
                }
            }
            else
            {
                FillBufferWithColor(handle.gifComposeCanvas, canvasWidth, canvasHeight, backgroundR, backgroundG,
                                    backgroundB, backgroundA);
            }
            handle.gifSavedCanvas.clear();
            break;
        default:
            handle.gifSavedCanvas.clear();
            break;
        }
    }

    if (frame.disposal == PVDM_PREVIOUS)
    {
        try
        {
            handle.gifSavedCanvas = handle.gifComposeCanvas;
            frame.disposalBuffer = handle.gifSavedCanvas;
        }
        catch (const std::bad_alloc&)
        {
            handle.gifSavedCanvas.clear();
            frame.disposalBuffer.clear();
            return E_OUTOFMEMORY;
        }
    }
    else
    {
        handle.gifSavedCanvas.clear();
        frame.disposalBuffer.clear();
    }

    const UINT sourceWidth = frame.rawWidth > 0 ? frame.rawWidth : frame.width;
    const UINT sourceHeight = frame.rawHeight > 0 ? frame.rawHeight : frame.height;
    const UINT sourceStride = frame.rawStride > 0 ? frame.rawStride : frame.stride;
    std::vector<BYTE> raw;
    raw.swap(frame.pixels);
    if (!raw.empty())
    {
        PremultiplyGifBuffer(raw, sourceWidth, sourceHeight, sourceStride);
    }

    const RECT& destinationRect = frame.hasGifFrameRect ? frame.gifFrameRect : frame.rect;
    const RECT logicalRect = destinationRect;

    const LONGLONG destLeft64 = static_cast<LONGLONG>(destinationRect.left);
    const LONGLONG destTop64 = static_cast<LONGLONG>(destinationRect.top);
    const LONGLONG destRight64 = destLeft64 + static_cast<LONGLONG>(sourceWidth);
    const LONGLONG destBottom64 = destTop64 + static_cast<LONGLONG>(sourceHeight);

    const LONGLONG canvasWidth64 = static_cast<LONGLONG>(canvasWidth);
    const LONGLONG canvasHeight64 = static_cast<LONGLONG>(canvasHeight);

    const LONGLONG startX64 = std::max<LONGLONG>(0, destLeft64);
    const LONGLONG startY64 = std::max<LONGLONG>(0, destTop64);
    const LONGLONG endX64 = std::min<LONGLONG>(canvasWidth64, destRight64);
    const LONGLONG endY64 = std::min<LONGLONG>(canvasHeight64, destBottom64);

    RECT compositedRect{};
    compositedRect.left = static_cast<LONG>(std::clamp(destLeft64, 0ll, canvasWidth64));
    compositedRect.top = static_cast<LONG>(std::clamp(destTop64, 0ll, canvasHeight64));
    compositedRect.right = static_cast<LONG>(std::clamp(destRight64, 0ll, canvasWidth64));
    compositedRect.bottom = static_cast<LONG>(std::clamp(destBottom64, 0ll, canvasHeight64));

    if (sourceWidth > 0 && sourceHeight > 0 && startX64 < endX64 && startY64 < endY64)
    {
        const LONG startX = static_cast<LONG>(startX64);
        const LONG startY = static_cast<LONG>(startY64);
        const LONG endX = static_cast<LONG>(endX64);
        const LONG endY = static_cast<LONG>(endY64);

        compositedRect.left = startX;
        compositedRect.top = startY;
        compositedRect.right = endX;
        compositedRect.bottom = endY;

        for (LONG y = startY; y < endY; ++y)
        {
            const size_t destYOffset = static_cast<size_t>(y) * canvasStride;
            const size_t srcY = static_cast<size_t>(static_cast<LONGLONG>(y) - destTop64);
            const BYTE* srcRow = raw.data() + srcY * sourceStride;
            BYTE* destRow = handle.gifComposeCanvas.data() + destYOffset;

            for (LONG x = startX; x < endX; ++x)
            {
                const size_t srcX = static_cast<size_t>(static_cast<LONGLONG>(x) - destLeft64);
                const BYTE* srcPixel = srcRow + srcX * kBytesPerPixel;
                if (srcPixel[3] == 0)
                {
                    continue;
                }

                BYTE* destPixel = destRow + static_cast<size_t>(x) * kBytesPerPixel;
                BlendPremultipliedPixel(destPixel, srcPixel);
            }
        }
    }

    if (compositedRect.right < compositedRect.left)
    {
        compositedRect.right = compositedRect.left;
    }
    if (compositedRect.bottom < compositedRect.top)
    {
        compositedRect.bottom = compositedRect.top;
    }

    frame.rect = compositedRect;
    if (!frame.hasGifFrameRect)
    {
        frame.gifFrameRect = logicalRect;
        frame.hasGifFrameRect = true;
    }

    frame.width = canvasWidth;
    frame.height = canvasHeight;
    frame.stride = static_cast<UINT>(canvasStride);

    std::vector<BYTE> compositedPixels;
    try
    {
        compositedPixels = handle.gifComposeCanvas;
    }
    catch (const std::bad_alloc&)
    {
        compositedPixels.clear();
        return E_OUTOFMEMORY;
    }

    std::vector<BYTE> displayPixels;
    try
    {
        displayPixels = compositedPixels;
    }
    catch (const std::bad_alloc&)
    {
        compositedPixels.clear();
        displayPixels.clear();
        return E_OUTOFMEMORY;
    }

    UnpremultiplyBuffer(displayPixels, canvasWidth, canvasHeight, static_cast<UINT>(canvasStride));

    const bool fillTransparentWithBackground = multiFrameAnimation && handle.gifHasBackgroundColor;
    if (fillTransparentWithBackground)
    {
        FillTransparentPixelsWithColor(displayPixels, canvasWidth, canvasHeight, static_cast<UINT>(canvasStride),
                                       backgroundR, backgroundG, backgroundB, backgroundA);
    }
    else
    {
        ZeroTransparentPixels(displayPixels);
    }

    frame.pixels.swap(displayPixels);
    frame.compositedPixels.swap(compositedPixels);
    if (multiFrameAnimation)
    {
        frame.useIndexedPixels = false;
        frame.allowIndexedDisplay = false;
        frame.realizePalette = false;
        frame.indexedPixels.clear();
        frame.indexedStride = 0;
        frame.indexedBmi = BITMAPINFOHEADER{};
        frame.displayBmi = BITMAPINFOHEADER{};
        frame.displayStride = 0;

        if (frame.paletteHandle)
        {
            DeleteObject(frame.paletteHandle);
            frame.paletteHandle = nullptr;
        }
    }
    return S_OK;
}

HRESULT RestoreGifCanvasState(ImageHandle& handle, size_t index)
{
    if (index >= handle.frames.size())
    {
        return E_INVALIDARG;
    }

    FrameData& frame = handle.frames[index];
    if (frame.compositedPixels.empty())
    {
        handle.gifComposeCanvas.clear();
        handle.gifSavedCanvas.clear();
        handle.gifCanvasInitialized = false;
        return S_FALSE;
    }

    try
    {
        handle.gifComposeCanvas = frame.compositedPixels;
    }
    catch (const std::bad_alloc&)
    {
        handle.gifComposeCanvas.clear();
        handle.gifSavedCanvas.clear();
        handle.gifCanvasInitialized = false;
        return E_OUTOFMEMORY;
    }

    handle.canvasWidth = static_cast<LONG>(frame.width);
    handle.canvasHeight = static_cast<LONG>(frame.height);
    handle.gifCanvasInitialized = true;

    if (frame.disposal == PVDM_PREVIOUS && !frame.disposalBuffer.empty())
    {
        try
        {
            handle.gifSavedCanvas = frame.disposalBuffer;
        }
        catch (const std::bad_alloc&)
        {
            handle.gifSavedCanvas.clear();
            return E_OUTOFMEMORY;
        }
    }
    else
    {
        handle.gifSavedCanvas.clear();
    }

    return S_OK;
}

HRESULT EnsureTransparencyMask(FrameData& frame)
{
    if (frame.transparencyMask)
    {
        DeleteObject(frame.transparencyMask);
        frame.transparencyMask = nullptr;
    }
    frame.hasTransparency = false;

    if (frame.pixels.empty() || frame.width == 0 || frame.height == 0)
    {
        return S_OK;
    }

    bool anyOpaqueAlpha = false;
    for (UINT y = 0; y < frame.height && !anyOpaqueAlpha; ++y)
    {
        const BYTE* row = frame.pixels.data() + static_cast<size_t>(y) * frame.stride;
        for (UINT x = 0; x < frame.width; ++x)
        {
            if (row[static_cast<size_t>(x) * 4 + 3] == 255)
            {
                anyOpaqueAlpha = true;
                break;
            }
        }
    }
    if (!anyOpaqueAlpha)
    {
        for (UINT y = 0; y < frame.height; ++y)
        {
            BYTE* row = frame.pixels.data() + static_cast<size_t>(y) * frame.stride;
            for (UINT x = 0; x < frame.width; ++x)
            {
                row[static_cast<size_t>(x) * 4 + 3] = 255;
            }
        }
        return S_OK;
    }

    bool hasTransparentPixel = false;
    for (UINT y = 0; y < frame.height && !hasTransparentPixel; ++y)
    {
        const BYTE* row = frame.pixels.data() + static_cast<size_t>(y) * frame.stride;
        for (UINT x = 0; x < frame.width; ++x)
        {
            const BYTE alpha = row[static_cast<size_t>(x) * 4 + 3];
            if (alpha < 128)
            {
                hasTransparentPixel = true;
                break;
            }
        }
    }

    if (!hasTransparentPixel)
    {
        return S_OK;
    }

    const ULONGLONG unalignedStride = (static_cast<ULONGLONG>(frame.width) + 7ull) / 8ull;
    const ULONGLONG alignedStride = (unalignedStride + 3ull) & ~3ull;
    if (alignedStride > std::numeric_limits<UINT>::max())
    {
        return E_OUTOFMEMORY;
    }
    const UINT maskStride = static_cast<UINT>(alignedStride);
    const ULONGLONG maskSize64 = alignedStride * static_cast<ULONGLONG>(frame.height);
    if (frame.height != 0 && maskSize64 / frame.height != alignedStride)
    {
        return E_OUTOFMEMORY;
    }
    if (maskSize64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()))
    {
        return E_OUTOFMEMORY;
    }

    std::vector<BYTE> maskBuffer;
    HRESULT hr = AllocateBuffer(maskBuffer, static_cast<size_t>(maskSize64));
    if (FAILED(hr))
    {
        return hr;
    }

    std::fill(maskBuffer.begin(), maskBuffer.end(), 0);

    for (UINT y = 0; y < frame.height; ++y)
    {
        const BYTE* srcRow = frame.pixels.data() + static_cast<size_t>(y) * frame.stride;
        BYTE* dstRow = maskBuffer.data() + static_cast<size_t>(y) * maskStride;
        for (UINT x = 0; x < frame.width; ++x)
        {
            const BYTE alpha = srcRow[static_cast<size_t>(x) * 4 + 3];
            if (alpha < 128)
            {
                dstRow[x / 8] |= static_cast<BYTE>(0x80u >> (x % 8));
            }
        }
    }

    BITMAPINFO maskInfo{};
    maskInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    maskInfo.bmiHeader.biWidth = static_cast<LONG>(frame.width);
    maskInfo.bmiHeader.biHeight = -static_cast<LONG>(frame.height);
    maskInfo.bmiHeader.biPlanes = 1;
    maskInfo.bmiHeader.biBitCount = 1;
    maskInfo.bmiHeader.biCompression = BI_RGB;
    maskInfo.bmiHeader.biSizeImage = maskSize64 > std::numeric_limits<DWORD>::max()
                                         ? 0
                                         : static_cast<DWORD>(maskSize64);
    maskInfo.bmiHeader.biXPelsPerMeter = 0;
    maskInfo.bmiHeader.biYPelsPerMeter = 0;
    maskInfo.bmiHeader.biClrUsed = 2;
    maskInfo.bmiHeader.biClrImportant = 2;
    maskInfo.bmiColors[0].rgbBlue = 0;
    maskInfo.bmiColors[0].rgbGreen = 0;
    maskInfo.bmiColors[0].rgbRed = 0;
    maskInfo.bmiColors[0].rgbReserved = 0;
    maskInfo.bmiColors[1].rgbBlue = 255;
    maskInfo.bmiColors[1].rgbGreen = 255;
    maskInfo.bmiColors[1].rgbRed = 255;
    maskInfo.bmiColors[1].rgbReserved = 0;

    void* bits = nullptr;
    HBITMAP mask = CreateDIBSection(nullptr, &maskInfo, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!mask || !bits)
    {
        if (mask)
        {
            DeleteObject(mask);
        }
        return E_OUTOFMEMORY;
    }

    memcpy(bits, maskBuffer.data(), maskBuffer.size());

    frame.transparencyMask = mask;
    frame.hasTransparency = true;
    return S_OK;
}

void FillBufferWithColor(std::vector<BYTE>& buffer, UINT width, UINT height, BYTE r, BYTE g, BYTE b, BYTE a)
{
    if (buffer.empty() || width == 0 || height == 0)
    {
        return;
    }
    const unsigned int alpha = a;
    const BYTE fillR = static_cast<BYTE>((static_cast<unsigned int>(r) * alpha + 127u) / 255u);
    const BYTE fillG = static_cast<BYTE>((static_cast<unsigned int>(g) * alpha + 127u) / 255u);
    const BYTE fillB = static_cast<BYTE>((static_cast<unsigned int>(b) * alpha + 127u) / 255u);
    const size_t stride = static_cast<size_t>(width) * kBytesPerPixel;
    for (UINT y = 0; y < height; ++y)
    {
        BYTE* row = buffer.data() + static_cast<size_t>(y) * stride;
        for (UINT x = 0; x < width; ++x)
        {
            BYTE* pixel = row + static_cast<size_t>(x) * 4;
            pixel[0] = fillB;
            pixel[1] = fillG;
            pixel[2] = fillR;
            pixel[3] = a;
        }
    }
}

void ClearBufferRect(std::vector<BYTE>& buffer, UINT width, UINT height, const RECT& rect, BYTE r, BYTE g, BYTE b,
                     BYTE a)
{
    if (buffer.empty() || width == 0 || height == 0)
    {
        return;
    }

    const LONG maxX = static_cast<LONG>(width);
    const LONG maxY = static_cast<LONG>(height);
    const LONG left = std::clamp(rect.left, 0L, maxX);
    const LONG top = std::clamp(rect.top, 0L, maxY);
    const LONG right = std::clamp(rect.right, left, maxX);
    const LONG bottom = std::clamp(rect.bottom, top, maxY);
    if (right <= left || bottom <= top)
    {
        return;
    }

    const unsigned int alpha = a;
    const BYTE fillR = static_cast<BYTE>((static_cast<unsigned int>(r) * alpha + 127u) / 255u);
    const BYTE fillG = static_cast<BYTE>((static_cast<unsigned int>(g) * alpha + 127u) / 255u);
    const BYTE fillB = static_cast<BYTE>((static_cast<unsigned int>(b) * alpha + 127u) / 255u);
    const size_t stride = static_cast<size_t>(width) * kBytesPerPixel;
    for (LONG y = top; y < bottom; ++y)
    {
        BYTE* row = buffer.data() + static_cast<size_t>(y) * stride + static_cast<size_t>(left) * 4;
        for (LONG x = left; x < right; ++x)
        {
            row[0] = fillB;
            row[1] = fillG;
            row[2] = fillR;
            row[3] = a;
            row += 4;
        }
    }
}

void ZeroTransparentPixels(std::vector<BYTE>& buffer)
{
    if (buffer.empty())
    {
        return;
    }

    const size_t totalPixels = buffer.size() / kBytesPerPixel;
    BYTE* data = buffer.data();
    for (size_t i = 0; i < totalPixels; ++i)
    {
        BYTE* pixel = data + i * kBytesPerPixel;
        if (pixel[3] == 0)
        {
            pixel[0] = 0;
            pixel[1] = 0;
            pixel[2] = 0;
        }
    }
}

void FillTransparentPixelsWithColor(std::vector<BYTE>& buffer, UINT width, UINT height, UINT stride, BYTE r, BYTE g,
                                    BYTE b, BYTE a)
{
    if (buffer.empty() || width == 0 || height == 0)
    {
        return;
    }

    (void)a;

    const size_t rowStride = static_cast<size_t>(stride);
    const size_t expectedStride = static_cast<size_t>(width) * kBytesPerPixel;
    if (rowStride < expectedStride)
    {
        return;
    }

    for (UINT y = 0; y < height; ++y)
    {
        BYTE* row = buffer.data() + rowStride * static_cast<size_t>(y);
        for (UINT x = 0; x < width; ++x)
        {
            BYTE* pixel = row + static_cast<size_t>(x) * kBytesPerPixel;
            if (pixel[3] == 0)
            {
                pixel[0] = b;
                pixel[1] = g;
                pixel[2] = r;
                pixel[3] = 0;
            }
        }
    }
}

void BlendPremultipliedPixel(BYTE* dest, const BYTE* src)
{
    const unsigned int srcAlpha = src[3];
    if (srcAlpha == 0)
    {
        return;
    }

    if (srcAlpha == 255)
    {
        dest[0] = src[0];
        dest[1] = src[1];
        dest[2] = src[2];
        dest[3] = 255;
        return;
    }

    const unsigned int destAlpha = dest[3];
    const unsigned int invSrcAlpha = 255u - srcAlpha;

    unsigned int outAlpha = srcAlpha + (destAlpha * invSrcAlpha + 127u) / 255u;
    if (outAlpha > 255u)
    {
        outAlpha = 255u;
    }

    const unsigned int destBlueScaled = (static_cast<unsigned int>(dest[0]) * invSrcAlpha + 127u) / 255u;
    const unsigned int destGreenScaled = (static_cast<unsigned int>(dest[1]) * invSrcAlpha + 127u) / 255u;
    const unsigned int destRedScaled = (static_cast<unsigned int>(dest[2]) * invSrcAlpha + 127u) / 255u;

    unsigned int outBlue = static_cast<unsigned int>(src[0]) + destBlueScaled;
    unsigned int outGreen = static_cast<unsigned int>(src[1]) + destGreenScaled;
    unsigned int outRed = static_cast<unsigned int>(src[2]) + destRedScaled;

    if (outBlue > outAlpha)
    {
        outBlue = outAlpha;
    }
    if (outGreen > outAlpha)
    {
        outGreen = outAlpha;
    }
    if (outRed > outAlpha)
    {
        outRed = outAlpha;
    }

    dest[0] = static_cast<BYTE>(outBlue);
    dest[1] = static_cast<BYTE>(outGreen);
    dest[2] = static_cast<BYTE>(outRed);
    dest[3] = static_cast<BYTE>(outAlpha);
}

bool IsPaletteUnavailable(HRESULT hr)
{
#if defined(WINCODEC_ERR_PALETTEUNAVAILABLE)
    if (hr == WINCODEC_ERR_PALETTEUNAVAILABLE)
    {
        return true;
    }
#endif
#if defined(WINCODEC_ERR_NOTINITIALIZED)
    if (hr == WINCODEC_ERR_NOTINITIALIZED)
    {
        return true;
    }
#endif
#if defined(WINCODEC_ERR_PROPERTYNOTFOUND)
    if (hr == WINCODEC_ERR_PROPERTYNOTFOUND)
    {
        return true;
    }
#endif
#if defined(WINCODEC_ERR_UNSUPPORTEDOPERATION)
    if (hr == WINCODEC_ERR_UNSUPPORTEDOPERATION)
    {
        return true;
    }
#endif
    return false;
}

HPALETTE CreateGdiPalette(const std::vector<RGBQUAD>& entries)
{
    if (entries.empty())
    {
        return nullptr;
    }
    if (entries.size() > 256)
    {
        return nullptr;
    }

    const size_t paletteSize = sizeof(LOGPALETTE) + (entries.size() - 1) * sizeof(PALETTEENTRY);
    std::vector<BYTE> buffer;
    try
    {
        buffer.resize(paletteSize);
    }
    catch (const std::bad_alloc&)
    {
        return nullptr;
    }

    auto* logPalette = reinterpret_cast<LOGPALETTE*>(buffer.data());
    logPalette->palVersion = 0x300;
    logPalette->palNumEntries = static_cast<WORD>(entries.size());
    for (size_t i = 0; i < entries.size(); ++i)
    {
        const RGBQUAD& quad = entries[i];
        logPalette->palPalEntry[i].peRed = quad.rgbRed;
        logPalette->palPalEntry[i].peGreen = quad.rgbGreen;
        logPalette->palPalEntry[i].peBlue = quad.rgbBlue;
        logPalette->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
    }

    return CreatePalette(logPalette);
}

class PaletteSelector
{
public:
    PaletteSelector(HDC dc, HPALETTE palette, bool enable)
        : m_dc(dc)
        , m_previous(nullptr)
        , m_active(false)
    {
        if (!enable || !m_dc || !palette)
        {
            return;
        }

        if ((GetDeviceCaps(m_dc, RASTERCAPS) & RC_PALETTE) == 0)
        {
            return;
        }

        m_previous = SelectPalette(m_dc, palette, FALSE);
        RealizePalette(m_dc);
        m_active = true;
    }

    PaletteSelector(const PaletteSelector&) = delete;
    PaletteSelector& operator=(const PaletteSelector&) = delete;

    ~PaletteSelector()
    {
        if (!m_active || !m_dc)
        {
            return;
        }

        HPALETTE restore = m_previous ? m_previous : static_cast<HPALETTE>(GetStockObject(DEFAULT_PALETTE));
        if (restore)
        {
            SelectPalette(m_dc, restore, TRUE);
            RealizePalette(m_dc);
        }
    }

private:
    HDC m_dc;
    HPALETTE m_previous;
    bool m_active;
};

HRESULT PopulateFramePalette(IWICImagingFactory* factory, FrameData& frame)
{
    if (frame.paletteHandle)
    {
        DeleteObject(frame.paletteHandle);
        frame.paletteHandle = nullptr;
    }
    frame.palette.clear();

    frame.useIndexedPixels = false;
    frame.indexedPixels.clear();
    frame.indexedStride = 0;
    frame.indexedBmi = BITMAPINFOHEADER{};
    frame.displayBmi = BITMAPINFOHEADER{};
    frame.displayStride = 0;

    const bool needPalette = frame.allowIndexedDisplay || frame.realizePalette;
    if (!needPalette)
    {
        frame.paletteColorCount = 0;
        return S_OK;
    }

    if (!factory || !frame.frame)
    {
        frame.paletteColorCount = 0;
        frame.realizePalette = false;
        return S_OK;
    }

    if (frame.paletteColorCount == 0 && frame.bitsPerPixel > 8)
    {
        frame.realizePalette = false;
        return S_OK;
    }

    Microsoft::WRL::ComPtr<IWICPalette> palette;
    HRESULT hr = factory->CreatePalette(&palette);
    if (FAILED(hr))
    {
        return hr;
    }

    hr = frame.frame->CopyPalette(palette.Get());
    if (FAILED(hr))
    {
        if (IsPaletteUnavailable(hr))
        {
            frame.paletteColorCount = 0;
            frame.realizePalette = false;
            return S_OK;
        }
        return hr;
    }

    UINT colorCount = 0;
    hr = palette->GetColorCount(&colorCount);
    if (FAILED(hr))
    {
        return hr;
    }
    if (colorCount == 0)
    {
        frame.paletteColorCount = 0;
        frame.realizePalette = false;
        return S_OK;
    }

    std::vector<WICColor> colors(colorCount);
    UINT actual = colorCount;
    hr = palette->GetColors(colorCount, colors.data(), &actual);
    if (FAILED(hr))
    {
        return hr;
    }
    colors.resize(actual);

    if (frame.gifHasTransparentColor)
    {
        const size_t transparent = static_cast<size_t>(frame.gifTransparentIndex);
        if (transparent < colors.size())
        {
            colors[transparent] = 0u;
        }
    }

    try
    {
        frame.palette.resize(colors.size());
    }
    catch (const std::bad_alloc&)
    {
        frame.palette.clear();
        return E_OUTOFMEMORY;
    }

    for (size_t i = 0; i < colors.size(); ++i)
    {
        const WICColor color = colors[i];
        RGBQUAD quad{};
        quad.rgbRed = static_cast<BYTE>((color >> 16) & 0xFF);
        quad.rgbGreen = static_cast<BYTE>((color >> 8) & 0xFF);
        quad.rgbBlue = static_cast<BYTE>(color & 0xFF);
        quad.rgbReserved = static_cast<BYTE>((color >> 24) & 0xFF);
        frame.palette[i] = quad;
    }

    frame.paletteColorCount = static_cast<UINT>(colors.size());
    if (!frame.palette.empty())
    {
        HPALETTE paletteHandle = CreateGdiPalette(frame.palette);
        if (paletteHandle)
        {
            frame.paletteHandle = paletteHandle;
        }
        else if (frame.palette.size() <= 256)
        {
            const DWORD error = GetLastError();
            return HRESULT_FROM_WIN32(error != 0 ? error : ERROR_NOT_ENOUGH_MEMORY);
        }
    }

    if (frame.bitsPerPixel > 0)
    {
        frame.reportedColors =
            DetermineColorCount(frame.sourcePixelFormat, frame.bitsPerPixel, frame.paletteColorCount, frame.colorModel);
    }

    frame.realizePalette = frame.realizePalette && frame.paletteColorCount > 0;
    return S_OK;
}

HRESULT BuildIndexedPixelBuffer(FrameData& frame)
{
    frame.useIndexedPixels = false;
    frame.indexedPixels.clear();
    frame.indexedStride = 0;
    frame.indexedBmi = BITMAPINFOHEADER{};

    if (!frame.allowIndexedDisplay)
    {
        return S_FALSE;
    }

    if (frame.hasTransparency)
    {
        return S_FALSE;
    }

    if (frame.bitsPerPixel > 8)
    {
        return S_FALSE;
    }
    if (frame.width == 0 || frame.height == 0)
    {
        return S_FALSE;
    }

    if (frame.paletteColorCount == 0)
    {
        return S_FALSE;
    }

    const size_t alignedStride = (static_cast<size_t>(frame.width) + 3u) & ~static_cast<size_t>(3u);
    if (alignedStride > static_cast<size_t>(std::numeric_limits<UINT>::max()))
    {
        return E_OUTOFMEMORY;
    }
    const size_t totalSize = alignedStride * static_cast<size_t>(frame.height);
    try
    {
        frame.indexedPixels.resize(totalSize);
    }
    catch (const std::bad_alloc&)
    {
        frame.indexedPixels.clear();
        return E_OUTOFMEMORY;
    }

    std::unordered_map<DWORD, BYTE> colorToIndex;
    colorToIndex.reserve(std::min<size_t>(frame.paletteColorCount != 0 ? frame.paletteColorCount : 256u, 256u));
    std::vector<RGBQUAD> paletteFromPixels;
    paletteFromPixels.reserve(256);

    const BYTE* srcBase = frame.pixels.data();
    for (UINT y = 0; y < frame.height; ++y)
    {
        const BYTE* srcRow = srcBase + static_cast<size_t>(y) * frame.stride;
        BYTE* dstRow = frame.indexedPixels.data() + static_cast<size_t>(y) * alignedStride;
        for (UINT x = 0; x < frame.width; ++x)
        {
            const BYTE* srcPixel = srcRow + static_cast<size_t>(x) * kBytesPerPixel;
            const BYTE alpha = srcPixel[3];
            const DWORD key = (static_cast<DWORD>(alpha) << 24) | (static_cast<DWORD>(srcPixel[2]) << 16) |
                              (static_cast<DWORD>(srcPixel[1]) << 8) | static_cast<DWORD>(srcPixel[0]);

            BYTE paletteIndex = 0;
            auto it = colorToIndex.find(key);
            if (it == colorToIndex.end())
            {
                if (colorToIndex.size() >= 256)
                {
                    frame.indexedPixels.clear();
                    frame.indexedStride = 0;
                    return S_FALSE;
                }

                paletteIndex = static_cast<BYTE>(colorToIndex.size());
                colorToIndex.emplace(key, paletteIndex);

                RGBQUAD quad{};
                quad.rgbBlue = srcPixel[0];
                quad.rgbGreen = srcPixel[1];
                quad.rgbRed = srcPixel[2];
                quad.rgbReserved = alpha;
                paletteFromPixels.push_back(quad);
            }
            else
            {
                paletteIndex = it->second;
            }

            dstRow[x] = paletteIndex;
        }

        if (alignedStride > static_cast<size_t>(frame.width))
        {
            memset(dstRow + frame.width, 0, alignedStride - static_cast<size_t>(frame.width));
        }
    }

    if (!paletteFromPixels.empty())
    {
        if (frame.paletteHandle)
        {
            DeleteObject(frame.paletteHandle);
            frame.paletteHandle = nullptr;
        }

        frame.palette = paletteFromPixels;
        frame.paletteColorCount = static_cast<UINT>(frame.palette.size());

        HPALETTE newPaletteHandle = CreateGdiPalette(frame.palette);
        if (!frame.palette.empty() && !newPaletteHandle)
        {
            const DWORD error = GetLastError();
            return HRESULT_FROM_WIN32(error != 0 ? error : ERROR_NOT_ENOUGH_MEMORY);
        }
        frame.paletteHandle = newPaletteHandle;
    }
    else
    {
        frame.palette.clear();
        frame.paletteColorCount = 0;
        if (frame.paletteHandle)
        {
            DeleteObject(frame.paletteHandle);
            frame.paletteHandle = nullptr;
        }
    }

    if (frame.bitsPerPixel > 0)
    {
        frame.reportedColors =
            DetermineColorCount(frame.sourcePixelFormat, frame.bitsPerPixel, frame.paletteColorCount, frame.colorModel);
    }

    frame.useIndexedPixels = true;
    frame.indexedStride = static_cast<UINT>(alignedStride);
    frame.indexedBmi.biSize = sizeof(BITMAPINFOHEADER);
    frame.indexedBmi.biWidth = static_cast<LONG>(frame.width);
    frame.indexedBmi.biHeight = -static_cast<LONG>(frame.height);
    frame.indexedBmi.biPlanes = 1;
    frame.indexedBmi.biBitCount = 8;
    frame.indexedBmi.biCompression = BI_RGB;
    frame.indexedBmi.biSizeImage = totalSize > std::numeric_limits<DWORD>::max()
                                       ? 0
                                       : static_cast<DWORD>(totalSize);
    frame.indexedBmi.biXPelsPerMeter = frame.bmi.biXPelsPerMeter;
    frame.indexedBmi.biYPelsPerMeter = frame.bmi.biYPelsPerMeter;
    const UINT paletteUsed = std::min<UINT>(frame.paletteColorCount, 256u);
    frame.indexedBmi.biClrUsed = paletteUsed;
    frame.indexedBmi.biClrImportant = paletteUsed;
    return S_OK;
}


HRESULT CreateSequenceBitmaps(const FrameData& frame, const RECT& rect, HBITMAP& colorBitmap, HBITMAP& maskBitmap)
{
    colorBitmap = nullptr;
    maskBitmap = nullptr;

    if (frame.pixels.empty() || frame.stride == 0 || frame.width == 0 || frame.height == 0)
    {
        return E_INVALIDARG;
    }

    const LONG maxWidth = static_cast<LONG>(frame.width);
    const LONG maxHeight = static_cast<LONG>(frame.height);

    const LONG left = std::clamp(rect.left, 0L, maxWidth);
    const LONG top = std::clamp(rect.top, 0L, maxHeight);
    const LONG right = std::clamp(rect.right, left, maxWidth);
    const LONG bottom = std::clamp(rect.bottom, top, maxHeight);

    const LONG visibleWidth = right - left;
    const LONG visibleHeight = bottom - top;
    const LONG bitmapWidth = std::max<LONG>(visibleWidth, 1);
    const LONG bitmapHeight = std::max<LONG>(visibleHeight, 1);

    const size_t dstStride = static_cast<size_t>(bitmapWidth) * kBytesPerPixel;
    const size_t bitmapSize = dstStride * static_cast<size_t>(bitmapHeight);

    BITMAPINFO colorInfo{};
    colorInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    colorInfo.bmiHeader.biWidth = bitmapWidth;
    colorInfo.bmiHeader.biHeight = -bitmapHeight;
    colorInfo.bmiHeader.biPlanes = 1;
    colorInfo.bmiHeader.biBitCount = 32;
    colorInfo.bmiHeader.biCompression = BI_RGB;
    colorInfo.bmiHeader.biSizeImage = bitmapSize > std::numeric_limits<DWORD>::max() ? 0
                                                                               : static_cast<DWORD>(bitmapSize);

    void* colorBits = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &colorInfo, DIB_RGB_COLORS, &colorBits, nullptr, 0);
    if (!color || !colorBits)
    {
        if (color)
        {
            DeleteObject(color);
        }
        return E_OUTOFMEMORY;
    }

    BYTE* dstBase = reinterpret_cast<BYTE*>(colorBits);
    memset(dstBase, 0, bitmapSize);

    if (visibleWidth > 0 && visibleHeight > 0)
    {
        for (LONG y = 0; y < visibleHeight; ++y)
        {
            const BYTE* srcRow = frame.pixels.data() +
                                 (static_cast<size_t>(top + y) * frame.stride) +
                                 static_cast<size_t>(left) * kBytesPerPixel;
            BYTE* dstRow = dstBase + static_cast<size_t>(y) * dstStride;
            memcpy(dstRow, srcRow, static_cast<size_t>(visibleWidth) * kBytesPerPixel);
        }
    }

    const ULONGLONG maskStride64 = ((static_cast<ULONGLONG>(bitmapWidth) + 7ull) / 8ull + 3ull) & ~3ull;
    if (maskStride64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
    {
        DeleteObject(color);
        return E_OUTOFMEMORY;
    }
    const UINT maskStride = static_cast<UINT>(maskStride64);
    const ULONGLONG maskSize64 = maskStride64 * static_cast<ULONGLONG>(bitmapHeight);
    if (bitmapHeight != 0 && maskSize64 / bitmapHeight != maskStride64)
    {
        DeleteObject(color);
        return E_OUTOFMEMORY;
    }
    if (maskSize64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()))
    {
        DeleteObject(color);
        return E_OUTOFMEMORY;
    }

    std::vector<BYTE> maskBuffer;
    HRESULT hr = AllocateBuffer(maskBuffer, static_cast<size_t>(maskSize64));
    if (FAILED(hr))
    {
        DeleteObject(color);
        return hr;
    }
    memset(maskBuffer.data(), 0, maskBuffer.size());

    bool hasTransparency = false;
    if (visibleWidth > 0 && visibleHeight > 0)
    {
        for (LONG y = 0; y < visibleHeight; ++y)
        {
            const BYTE* srcRow = frame.pixels.data() +
                                 (static_cast<size_t>(top + y) * frame.stride) +
                                 static_cast<size_t>(left) * kBytesPerPixel;
            BYTE* maskRow = maskBuffer.data() + static_cast<size_t>(y) * maskStride;
            for (LONG x = 0; x < visibleWidth; ++x)
            {
                if (srcRow[static_cast<size_t>(x) * 4 + 3] == 0)
                {
                    maskRow[x / 8] |= static_cast<BYTE>(0x80u >> (x % 8));
                    hasTransparency = true;
                }
            }
        }
    }
    else
    {
        if (bitmapWidth > 0 && bitmapHeight > 0)
        {
            for (LONG y = 0; y < bitmapHeight; ++y)
            {
                BYTE* maskRow = maskBuffer.data() + static_cast<size_t>(y) * maskStride;
                maskRow[0] = 0xFF;
            }
            hasTransparency = true;
        }
    }

    HBITMAP mask = nullptr;
    if (hasTransparency)
    {
        BITMAPINFO maskInfo{};
        maskInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        maskInfo.bmiHeader.biWidth = bitmapWidth;
        maskInfo.bmiHeader.biHeight = -bitmapHeight;
        maskInfo.bmiHeader.biPlanes = 1;
        maskInfo.bmiHeader.biBitCount = 1;
        maskInfo.bmiHeader.biCompression = BI_RGB;
        maskInfo.bmiHeader.biSizeImage = maskSize64 > std::numeric_limits<DWORD>::max()
                                             ? 0
                                             : static_cast<DWORD>(maskSize64);
        maskInfo.bmiColors[0].rgbBlue = 0;
        maskInfo.bmiColors[0].rgbGreen = 0;
        maskInfo.bmiColors[0].rgbRed = 0;
        maskInfo.bmiColors[0].rgbReserved = 0;
        maskInfo.bmiColors[1].rgbBlue = 255;
        maskInfo.bmiColors[1].rgbGreen = 255;
        maskInfo.bmiColors[1].rgbRed = 255;
        maskInfo.bmiColors[1].rgbReserved = 0;

        void* maskBits = nullptr;
        mask = CreateDIBSection(nullptr, &maskInfo, DIB_RGB_COLORS, &maskBits, nullptr, 0);
        if (!mask || !maskBits)
        {
            if (mask)
            {
                DeleteObject(mask);
            }
            DeleteObject(color);
            return E_OUTOFMEMORY;
        }
        memcpy(maskBits, maskBuffer.data(), maskBuffer.size());
    }

    colorBitmap = color;
    maskBitmap = mask;
    return S_OK;
}

HRESULT EnsureScaledBitmap(ImageHandle& handle, FrameData& frame, UINT width, UINT height)
{
    if (width == 0 || height == 0)
    {
        return E_INVALIDARG;
    }

    if (frame.scaledBitmap && frame.scaledWidth == width && frame.scaledHeight == height)
    {
        return S_OK;
    }

    PictView::Perf::Scope performanceScope(PictView::Perf::Phase::Scale);
    PictView::Perf::Count(PictView::Perf::Counter::Scale);

    if (frame.scaledBitmap)
    {
        DeleteObject(frame.scaledBitmap);
        frame.scaledBitmap = nullptr;
    }
    frame.scaledPixels.clear();
    frame.scaledStride = 0;
    frame.scaledWidth = 0;
    frame.scaledHeight = 0;

    IWICImagingFactory* factory = handle.backend ? handle.backend->Factory() : nullptr;
    if (!factory)
    {
        return E_FAIL;
    }

    if (frame.width > std::numeric_limits<UINT>::max() || frame.height > std::numeric_limits<UINT>::max())
    {
        return E_OUTOFMEMORY;
    }
    const bool usePremultipliedSource = frame.hasTransparency && !frame.compositedPixels.empty();
    const std::vector<BYTE>& sourceBuffer = usePremultipliedSource ? frame.compositedPixels : frame.pixels;
    if (sourceBuffer.empty() || frame.width == 0 || frame.height == 0)
    {
        return E_FAIL;
    }
    const size_t pixelBytes = sourceBuffer.size();
    if (pixelBytes > static_cast<size_t>(std::numeric_limits<UINT>::max()))
    {
        return E_OUTOFMEMORY;
    }

    std::vector<BYTE> premultipliedBuffer;
    GUID bitmapPixelFormat = usePremultipliedSource ? GUID_WICPixelFormat32bppPBGRA : GUID_WICPixelFormat32bppBGRA;
    BYTE* bitmapMemory = const_cast<BYTE*>(sourceBuffer.data());
    if (!usePremultipliedSource && frame.hasTransparency)
    {
        try
        {
            premultipliedBuffer.assign(sourceBuffer.begin(), sourceBuffer.end());
        }
        catch (const std::bad_alloc&)
        {
            return E_OUTOFMEMORY;
        }

        const size_t pixelCount = premultipliedBuffer.size() / kBytesPerPixel;
        for (size_t i = 0; i < pixelCount; ++i)
        {
            BYTE* pixel = premultipliedBuffer.data() + i * kBytesPerPixel;
            const BYTE alpha = pixel[3];
            if (alpha == 0)
            {
                pixel[0] = 0;
                pixel[1] = 0;
                pixel[2] = 0;
                continue;
            }
            if (alpha == 255)
            {
                continue;
            }

            const unsigned int a = alpha;
            pixel[0] = static_cast<BYTE>((static_cast<unsigned int>(pixel[0]) * a + 127u) / 255u);
            pixel[1] = static_cast<BYTE>((static_cast<unsigned int>(pixel[1]) * a + 127u) / 255u);
            pixel[2] = static_cast<BYTE>((static_cast<unsigned int>(pixel[2]) * a + 127u) / 255u);
        }

        bitmapPixelFormat = GUID_WICPixelFormat32bppPBGRA;
        bitmapMemory = premultipliedBuffer.data();
    }

    Microsoft::WRL::ComPtr<IWICBitmap> memoryBitmap;
    HRESULT hr = factory->CreateBitmapFromMemory(frame.width, frame.height, bitmapPixelFormat, frame.stride,
                                                 static_cast<UINT>(pixelBytes), bitmapMemory, &memoryBitmap);
    if (FAILED(hr))
    {
        return hr;
    }

    Microsoft::WRL::ComPtr<IWICBitmapScaler> scaler;
    hr = factory->CreateBitmapScaler(&scaler);
    if (FAILED(hr))
    {
        return hr;
    }

    hr = scaler->Initialize(memoryBitmap.Get(), width, height, WICBitmapInterpolationModeHighQualityCubic);
    if (FAILED(hr))
    {
        return hr;
    }

    const ULONGLONG stride64 = static_cast<ULONGLONG>(width) * kBytesPerPixel;
    if (stride64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
    {
        return E_OUTOFMEMORY;
    }
    const UINT stride = static_cast<UINT>(stride64);
    const ULONGLONG bufferSize64 = stride64 * static_cast<ULONGLONG>(height);
    if (height != 0 && bufferSize64 / height != stride64)
    {
        return E_OUTOFMEMORY;
    }
    if (bufferSize64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()))
    {
        return E_OUTOFMEMORY;
    }

    try
    {
        frame.scaledPixels.resize(static_cast<size_t>(bufferSize64));
    }
    catch (const std::bad_alloc&)
    {
        frame.scaledPixels.clear();
        return E_OUTOFMEMORY;
    }

    hr = scaler->CopyPixels(nullptr, stride, static_cast<UINT>(frame.scaledPixels.size()), frame.scaledPixels.data());
    if (FAILED(hr))
    {
        frame.scaledPixels.clear();
        return hr;
    }

    BITMAPINFO scaledInfo{};
    scaledInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    scaledInfo.bmiHeader.biWidth = static_cast<LONG>(width);
    scaledInfo.bmiHeader.biHeight = -static_cast<LONG>(height);
    scaledInfo.bmiHeader.biPlanes = 1;
    scaledInfo.bmiHeader.biBitCount = 32;
    scaledInfo.bmiHeader.biCompression = BI_RGB;
    scaledInfo.bmiHeader.biSizeImage = frame.scaledPixels.size() > std::numeric_limits<DWORD>::max()
                                           ? 0
                                           : static_cast<DWORD>(frame.scaledPixels.size());
    scaledInfo.bmiHeader.biXPelsPerMeter = frame.bmi.biXPelsPerMeter;
    scaledInfo.bmiHeader.biYPelsPerMeter = frame.bmi.biYPelsPerMeter;

    void* bits = nullptr;
    HBITMAP scaledBitmap = CreateDIBSection(nullptr, &scaledInfo, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!scaledBitmap || !bits)
    {
        if (scaledBitmap)
        {
            DeleteObject(scaledBitmap);
        }
        frame.scaledPixels.clear();
        return E_OUTOFMEMORY;
    }

    memcpy(bits, frame.scaledPixels.data(), frame.scaledPixels.size());
    if (frame.hasTransparency)
    {
        BYTE* target = static_cast<BYTE*>(bits);
        const size_t pixelCount = frame.scaledPixels.size() / kBytesPerPixel;
        for (size_t i = 0; i < pixelCount; ++i)
        {
            BYTE* pixel = target + i * kBytesPerPixel;
            if (pixel[3] == 0)
            {
                pixel[0] = 0;
                pixel[1] = 0;
                pixel[2] = 0;
            }
        }

        UnpremultiplyBuffer(frame.scaledPixels, width, height, stride);
        ZeroTransparentPixels(frame.scaledPixels);
    }

    frame.scaledBitmap = scaledBitmap;
    frame.scaledStride = stride;
    frame.scaledWidth = width;
    frame.scaledHeight = height;
    return S_OK;
}

DWORD DetermineColorModelFromPixelFormat(const GUID& pixelFormat)
{
    if (IsEqualGUID(pixelFormat, GUID_WICPixelFormatBlackWhite) ||
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat2bppGray) ||
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat4bppGray) ||
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat8bppGray) ||
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat16bppGray) ||
#ifdef GUID_WICPixelFormat16bppGrayFixedPoint
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat16bppGrayFixedPoint) ||
#endif
#ifdef GUID_WICPixelFormat16bppGrayHalf
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat16bppGrayHalf) ||
#endif
#ifdef GUID_WICPixelFormat32bppGrayFloat
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat32bppGrayFloat) ||
#endif
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat8bppY))
    {
        return PVCM_GRAYS;
    }

    if (IsEqualGUID(pixelFormat, GUID_WICPixelFormat32bppCMYK) ||
        IsEqualGUID(pixelFormat, GUID_WICPixelFormat40bppCMYKAlpha)
#ifdef GUID_WICPixelFormat64bppCMYK
        || IsEqualGUID(pixelFormat, GUID_WICPixelFormat64bppCMYK)
#endif
#ifdef GUID_WICPixelFormat80bppCMYKAlpha
        || IsEqualGUID(pixelFormat, GUID_WICPixelFormat80bppCMYKAlpha)
#endif
#ifdef GUID_WICPixelFormat64bppCMYKFixedPoint
        || IsEqualGUID(pixelFormat, GUID_WICPixelFormat64bppCMYKFixedPoint)
#endif
#ifdef GUID_WICPixelFormat128bppCMYKFixedPoint
        || IsEqualGUID(pixelFormat, GUID_WICPixelFormat128bppCMYKFixedPoint)
#endif
    )
    {
        return PVCM_CMYK;
    }

    return PVCM_RGB;
}

DWORD DetermineColorCount(const GUID& pixelFormat, UINT bitsPerPixel, UINT paletteColors, DWORD colorModel)
{
    if (paletteColors > 0)
    {
        return paletteColors;
    }

    if (bitsPerPixel == 0)
    {
        return PV_COLOR_TC32;
    }

    if (bitsPerPixel <= 8)
    {
        const UINT rawColors = 1u << bitsPerPixel;
        return std::max<UINT>(2u, rawColors);
    }

    if (bitsPerPixel == 15)
    {
        return PV_COLOR_HC15;
    }

    if (bitsPerPixel == 16)
    {
        if (IsEqualGUID(pixelFormat, GUID_WICPixelFormat16bppBGR555)
#ifdef GUID_WICPixelFormat16bppBGRA5551
            || IsEqualGUID(pixelFormat, GUID_WICPixelFormat16bppBGRA5551)
#endif
        )
        {
            return PV_COLOR_HC15;
        }
        return PV_COLOR_HC16;
    }

    if (bitsPerPixel == 24)
    {
        return PV_COLOR_TC24;
    }

    if (bitsPerPixel == 32)
    {
        return PV_COLOR_TC32;
    }

    if (colorModel == PVCM_GRAYS && bitsPerPixel <= 16)
    {
        if (bitsPerPixel >= 31)
        {
            return PV_COLOR_TC32;
        }
        const UINT rawColors = 1u << bitsPerPixel;
        return std::max<UINT>(2u, rawColors);
    }

    if (bitsPerPixel > 32)
    {
        return PV_COLOR_TC32;
    }

    return PV_COLOR_TC32;
}

HRESULT ConvertBgraSourceToCmyk(IWICImagingFactory* factory, IWICBitmapSource* source,
                                IWICBitmapSource** convertedSource)
{
    if (!factory || !source || !convertedSource)
    {
        return E_INVALIDARG;
    }

    *convertedSource = nullptr;

    UINT width = 0;
    UINT height = 0;
    HRESULT hr = source->GetSize(&width, &height);
    if (FAILED(hr))
    {
        return hr;
    }
    if (width == 0 || height == 0)
    {
        return WINCODEC_ERR_INVALIDPARAMETER;
    }

    const ULONGLONG stride64 = static_cast<ULONGLONG>(width) * 4ull;
    if (stride64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
    {
        return E_OUTOFMEMORY;
    }
    const UINT stride = static_cast<UINT>(stride64);
    const ULONGLONG buffer64 = stride64 * static_cast<ULONGLONG>(height);
    if (height != 0 && buffer64 / height != stride64)
    {
        return E_OUTOFMEMORY;
    }
    if (buffer64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()))
    {
        return E_OUTOFMEMORY;
    }

    std::vector<BYTE> bgra(static_cast<size_t>(buffer64));
    WICRect rect{0, 0, static_cast<INT>(width), static_cast<INT>(height)};
    hr = source->CopyPixels(&rect, stride, static_cast<UINT>(bgra.size()), bgra.data());
    if (FAILED(hr))
    {
        return hr;
    }

    std::vector<BYTE> cmyk(bgra.size());
    for (UINT y = 0; y < height; ++y)
    {
        const BYTE* srcRow = bgra.data() + static_cast<size_t>(y) * stride;
        BYTE* dstRow = cmyk.data() + static_cast<size_t>(y) * stride;
        for (UINT x = 0; x < width; ++x)
        {
            const BYTE* pixel = srcRow + static_cast<size_t>(x) * 4;
            BYTE* out = dstRow + static_cast<size_t>(x) * 4;

            const BYTE alpha = pixel[3];
            BYTE r = pixel[2];
            BYTE g = pixel[1];
            BYTE b = pixel[0];
            if (alpha < 255)
            {
                const unsigned int invAlpha = 255u - static_cast<unsigned int>(alpha);
                r = static_cast<BYTE>((static_cast<unsigned int>(r) * alpha + 255u * invAlpha + 127u) / 255u);
                g = static_cast<BYTE>((static_cast<unsigned int>(g) * alpha + 255u * invAlpha + 127u) / 255u);
                b = static_cast<BYTE>((static_cast<unsigned int>(b) * alpha + 255u * invAlpha + 127u) / 255u);
            }

            const double rf = static_cast<double>(r) / 255.0;
            const double gf = static_cast<double>(g) / 255.0;
            const double bf = static_cast<double>(b) / 255.0;
            const double maxRgb = std::max({rf, gf, bf});
            const double k = 1.0 - maxRgb;

            double c = 0.0;
            double m = 0.0;
            double yVal = 0.0;
            if (k < 0.999999)
            {
                const double inv = 1.0 - k;
                c = (1.0 - rf - k) / inv;
                m = (1.0 - gf - k) / inv;
                yVal = (1.0 - bf - k) / inv;
            }

            const auto clampByte = [](double value) -> BYTE {
                if (value <= 0.0)
                {
                    return 0;
                }
                if (value >= 1.0)
                {
                    return 255;
                }
                return static_cast<BYTE>(std::floor(value * 255.0 + 0.5));
            };

            out[0] = clampByte(c);
            out[1] = clampByte(m);
            out[2] = clampByte(yVal);
            out[3] = clampByte(k);
        }
    }

    Microsoft::WRL::ComPtr<IWICBitmap> bitmap;
    hr = factory->CreateBitmapFromMemory(width, height, GUID_WICPixelFormat32bppCMYK, stride,
                                         static_cast<UINT>(cmyk.size()), cmyk.data(), &bitmap);
    if (FAILED(hr))
    {
        return hr;
    }

    return bitmap.CopyTo(convertedSource);
}

HRESULT EnsureFullSizeBitmap(FrameData& frame)
{
    if (frame.hbitmap)
        return S_OK;
    void* bits = nullptr;
    BITMAPINFO bmi{};
    bmi.bmiHeader = frame.bmi;
    frame.hbitmap = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!frame.hbitmap)
    {
        return E_OUTOFMEMORY;
    }
    if (bits && !frame.pixels.empty())
    {
        memcpy(bits, frame.pixels.data(), frame.pixels.size());
        if (frame.hasTransparency)
        {
            BYTE* target = static_cast<BYTE*>(bits);
            const size_t pixelCount = frame.pixels.size() / kBytesPerPixel;
            for (size_t i = 0; i < pixelCount; ++i)
            {
                BYTE* pixel = target + i * kBytesPerPixel;
                const BYTE alpha = pixel[3];
                if (alpha == 0)
                {
                    pixel[0] = 0;
                    pixel[1] = 0;
                    pixel[2] = 0;
                    continue;
                }
                if (alpha == 255)
                {
                    continue;
                }
                const unsigned int a = alpha;
                pixel[0] = static_cast<BYTE>((static_cast<unsigned int>(pixel[0]) * a + 127u) / 255u);
                pixel[1] = static_cast<BYTE>((static_cast<unsigned int>(pixel[1]) * a + 127u) / 255u);
                pixel[2] = static_cast<BYTE>((static_cast<unsigned int>(pixel[2]) * a + 127u) / 255u);
            }
        }
    }

    return S_OK;
}

HRESULT FinalizeDecodedFrame(Backend* backend, FrameData& frame)
{
    const size_t lineCount = static_cast<size_t>(frame.height);
    if (lineCount > frame.linePointers.max_size())
    {
        return E_OUTOFMEMORY;
    }
    IWICImagingFactory* factory = backend ? backend->Factory() : nullptr;
    HRESULT paletteHr = PopulateFramePalette(factory, frame);
    if (FAILED(paletteHr))
    {
        return paletteHr;
    }
    HRESULT maskHr = EnsureTransparencyMask(frame);
    if (FAILED(maskHr))
    {
        return maskHr;
    }
    HRESULT indexedHr = BuildIndexedPixelBuffer(frame);
    if (FAILED(indexedHr) && indexedHr != S_FALSE)
    {
        return indexedHr;
    }
    try
    {
        frame.linePointers.resize(lineCount);
    }
    catch (const std::bad_alloc&)
    {
        frame.linePointers.clear();
        return E_OUTOFMEMORY;
    }

    const bool useIndexed = frame.useIndexedPixels && !frame.indexedPixels.empty();
    const size_t lineStride = useIndexed ? static_cast<size_t>(frame.indexedStride) : frame.stride;
    BYTE* baseLine = useIndexed ? frame.indexedPixels.data() : frame.pixels.data();
    for (UINT y = 0; y < frame.height; ++y)
    {
        frame.linePointers[y] = baseLine + static_cast<size_t>(y) * lineStride;
    }

    frame.bmi.biSize = sizeof(BITMAPINFOHEADER);
    frame.bmi.biWidth = static_cast<LONG>(frame.width);
    frame.bmi.biHeight = -static_cast<LONG>(frame.height);
    frame.bmi.biPlanes = 1;
    frame.bmi.biBitCount = 32;
    frame.bmi.biCompression = BI_RGB;
    const size_t pixelBytes = frame.pixels.size();
    frame.bmi.biSizeImage = pixelBytes > std::numeric_limits<DWORD>::max() ? 0
                                                                         : static_cast<DWORD>(pixelBytes);
    frame.bmi.biXPelsPerMeter = 0;
    frame.bmi.biYPelsPerMeter = 0;
    if (useIndexed)
    {
        frame.displayStride = frame.indexedStride;
        frame.displayBmi = frame.indexedBmi;
    }
    else
    {
        frame.displayStride = frame.stride;
        frame.displayBmi = frame.bmi;
    }

    if (frame.hbitmap)
    {
        DeleteObject(frame.hbitmap);
        frame.hbitmap = nullptr;
    }
    if (frame.scaledBitmap)
    {
        DeleteObject(frame.scaledBitmap);
        frame.scaledBitmap = nullptr;
    }
    frame.scaledPixels.clear();
    frame.scaledStride = 0;
    frame.scaledWidth = 0;
    frame.scaledHeight = 0;

    const HRESULT bitmapHr = EnsureFullSizeBitmap(frame);
    if (FAILED(bitmapHr))
        return bitmapHr;
    frame.decoded = true;
    return S_OK;
}

HRESULT NativeStatusToHr(PictView::Native::Status status)
{
    switch (status)
    {
    case PictView::Native::Status::Ok:
        return S_OK;
    case PictView::Native::Status::OutOfMemory:
        return E_OUTOFMEMORY;
    case PictView::Native::Status::CannotOpen:
        return HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
    case PictView::Native::Status::Invalid:
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    default:
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
}

bool PathPrefersNativeDecoder(const std::wstring& path)
{
    const size_t slash = path.find_last_of(L"\\/");
    const size_t name = slash == std::wstring::npos ? 0 : slash + 1;
    const size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos || dot < name)
    {
        return false;
    }
    std::wstring ext = path.substr(dot + 1);
    for (wchar_t& ch : ext)
    {
        if (ch >= L'A' && ch <= L'Z')
        {
            ch = static_cast<wchar_t>(ch - L'A' + L'a');
        }
    }
    static const wchar_t* const kExts[] = {
        L"tga", L"pcx", L"pbm", L"pgm", L"ppm", L"pnm", L"ras", L"sun", L"sgi", L"bw", L"rgb",
        L"wbmp", L"iff", L"lbm", L"ani", L"cur", L"dcx", L"psd", L"fli", L"flc", L"dds", L"dtx",
        L"dwg", L"wmf", L"emf", L"ai", L"eps", L"ept", L"svg", L"xcf", L"pdn", L"skp", L"blend",
        L"3dm", L"3mf", L"mov", L"hpi", L"cdr", L"cdt", L"cmx", L"xar", L"web", L"zbr", L"zmf", L"zno"};
    for (const wchar_t* known : kExts)
    {
        if (ext == known)
        {
            return true;
        }
    }
    return false;
}

std::string AsciiExtensionFromPath(const std::wstring& path)
{
    const size_t slash = path.find_last_of(L"\\/");
    const size_t name = slash == std::wstring::npos ? 0 : slash + 1;
    const size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos || dot < name)
    {
        return std::string();
    }
    std::string ext;
    ext.reserve(path.size() - dot);
    for (size_t i = dot + 1; i < path.size(); ++i)
    {
        wchar_t ch = path[i];
        if (ch >= L'A' && ch <= L'Z')
        {
            ch = static_cast<wchar_t>(ch - L'A' + L'a');
        }
        if (ch < 32 || ch > 127)
        {
            return std::string();
        }
        ext.push_back(static_cast<char>(ch));
    }
    return ext;
}

bool IsDeniedShellExtension(const std::string& extension);

HRESULT AdoptNativeImage(Backend& backend, ImageHandle& handle, PictView::Native::DecodedImage&& decoded)
{
    if (decoded.frames.empty())
    {
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    handle.baseInfo.Format = decoded.format;
    handle.baseInfo.Flags = decoded.frames.size() > 1 ? PVFF_IMAGESEQUENCE : 0;
    handle.hasFormatSpecificInfo = false;
    handle.formatInfo = {};
    handle.formatInfo.cbSize = sizeof(PVFormatSpecificInfo);
    handle.baseInfo.FSI = nullptr;
    try
    {
        handle.frames.resize(decoded.frames.size());
    }
    catch (const std::bad_alloc&)
    {
        return E_OUTOFMEMORY;
    }

    for (size_t i = 0; i < decoded.frames.size(); ++i)
    {
        PictView::Native::Frame& source = decoded.frames[i];
        FrameData& frame = handle.frames[i];
        HRESULT hr = AllocatePixelStorage(frame, source.width, source.height);
        if (FAILED(hr))
        {
            return hr;
        }
        if (frame.pixels.size() != source.bgra.size())
        {
            return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
        }
        memcpy(frame.pixels.data(), source.bgra.data(), source.bgra.size());
        frame.sourcePixelFormat = GUID_WICPixelFormat32bppBGRA;
        frame.bitsPerPixel = source.bitDepth;
        frame.reportedBitDepth = source.bitDepth;
        frame.reportedColors = source.colors;
        frame.colorModel = PVCM_RGB;
        frame.paletteColorCount = 0;
        frame.realizePalette = false;
        frame.allowIndexedDisplay = false;
        frame.pixelsArePremultiplied = false;
        frame.hasTransparency = source.hasTransparency;
        frame.delayMs = source.delayMs;
        frame.rect.left = 0;
        frame.rect.top = 0;
        frame.rect.right = ClampUnsignedToLong(source.width);
        frame.rect.bottom = ClampUnsignedToLong(source.height);
        frame.gifFrameRect = frame.rect;
        hr = FinalizeDecodedFrame(&backend, frame);
        if (FAILED(hr))
        {
            return hr;
        }
    }
    handle.baseInfo.NumOfImages = static_cast<DWORD>(handle.frames.size());
    return S_OK;
}

HRESULT TryOpenNative(Backend& backend, ImageHandle& handle)
{
    PictView::Native::DecodedImage decoded;
    const PictView::Native::Status status = PictView::Native::DecodeFile(handle.fileName.c_str(), decoded);
    if (status != PictView::Native::Status::Ok)
    {
        return NativeStatusToHr(status);
    }
    return AdoptNativeImage(backend, handle, std::move(decoded));
}

HRESULT TryOpenEmbeddedPreview(Backend& backend, ImageHandle& handle, IWICBitmapDecoder** decoder)
{
    HANDLE file = CreateFileW(handle.fileName.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE)
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart > 256ll * 1024 * 1024)
    {
        CloseHandle(file);
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    std::vector<BYTE> bytes;
    try
    {
        bytes.resize(static_cast<size_t>(size.QuadPart));
    }
    catch (const std::bad_alloc&)
    {
        CloseHandle(file);
        return E_OUTOFMEMORY;
    }
    DWORD read = 0;
    size_t offset = 0;
    while (offset < bytes.size())
    {
        const DWORD chunk = static_cast<DWORD>(std::min(bytes.size() - offset, static_cast<size_t>(1024 * 1024)));
        if (!ReadFile(file, bytes.data() + offset, chunk, &read, nullptr) || read == 0)
        {
            CloseHandle(file);
            return HRESULT_FROM_WIN32(ERROR_READ_FAULT);
        }
        offset += read;
    }
    CloseHandle(file);

    auto adoptSlice = [&](const BYTE* slice, size_t sliceSize, DWORD format) -> HRESULT {
        HRESULT hr = CreateDecoderFromMemory(backend, slice, sliceSize, decoder);
        if (SUCCEEDED(hr) && decoder && *decoder)
        {
            if (format != 0)
            {
                handle.baseInfo.Format = format;
            }
            return hr;
        }
        PictView::Native::DecodedImage decoded;
        const PictView::Native::Status status = PictView::Native::DecodeMemory(slice, sliceSize, decoded);
        if (status == PictView::Native::Status::Ok)
        {
            if (decoder)
            {
                *decoder = nullptr;
            }
            return AdoptNativeImage(backend, handle, std::move(decoded));
        }
        return FAILED(hr) ? hr : NativeStatusToHr(status);
    };

    if (bytes.size() >= 4 && bytes[0] == 'P' && bytes[1] == 'K')
    {
        std::vector<BYTE> zipPreview;
        DWORD zipFormat = 0;
        const char* zipLabel = nullptr;
        if (PictView::Native::ExtractZipEmbeddedPreview(bytes.data(), bytes.size(), zipPreview, zipFormat, zipLabel) &&
            zipPreview.size() >= 8)
        {
            const HRESULT hr = adoptSlice(zipPreview.data(), zipPreview.size(), zipFormat);
            if (SUCCEEDED(hr))
            {
                return hr;
            }
        }
    }

    PictView::Native::EmbeddedPreview preview;
    if (!PictView::Native::FindEmbeddedPreview(bytes.data(), bytes.size(), preview) ||
        preview.offset + preview.size > bytes.size())
    {
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    return adoptSlice(bytes.data() + preview.offset, preview.size, preview.format);
}

void ReleaseImageFrames(ImageHandle& handle)
{
    for (auto& frame : handle.frames)
    {
        frame.converter.Reset();
        frame.colorConvertedSource.Reset();
        frame.frame.Reset();
        if (frame.hbitmap)
        {
            DeleteObject(frame.hbitmap);
            frame.hbitmap = nullptr;
        }
        if (frame.scaledBitmap)
        {
            DeleteObject(frame.scaledBitmap);
            frame.scaledBitmap = nullptr;
        }
        if (frame.transparencyMask)
        {
            DeleteObject(frame.transparencyMask);
            frame.transparencyMask = nullptr;
        }
        if (frame.paletteHandle)
        {
            DeleteObject(frame.paletteHandle);
            frame.paletteHandle = nullptr;
        }
    }
    handle.frames.clear();
}

HRESULT AdoptShellBitmap(Backend& backend, ImageHandle& handle, HBITMAP bitmap)
{
    if (bitmap == nullptr)
    {
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    FrameData frame;
    HRESULT hr = PopulateFrameFromBitmapHandle(backend, frame, bitmap);
    DeleteObject(bitmap);
    if (FAILED(hr))
    {
        return hr;
    }
    try
    {
        handle.frames.push_back(std::move(frame));
    }
    catch (const std::bad_alloc&)
    {
        return E_OUTOFMEMORY;
    }
    if (handle.baseInfo.Format == 0)
    {
        handle.baseInfo.Format = PVF_BMP;
    }
    handle.baseInfo.NumOfImages = 1;
    return S_OK;
}

// Raw COM path without C++ objects that require unwinding, so SEH can wrap it.
HRESULT TryGetShellThumbnailBitmapBody(const wchar_t* fileName, HBITMAP* outBitmap)
{
    *outBitmap = nullptr;
    IShellItem* item = nullptr;
    HRESULT hr = SHCreateItemFromParsingName(fileName, nullptr, IID_IShellItem, reinterpret_cast<void**>(&item));
    if (FAILED(hr) || item == nullptr)
    {
        return hr;
    }

    IThumbnailProvider* provider = nullptr;
    const HRESULT bindHr = item->BindToHandler(nullptr, BHID_ThumbnailHandler, IID_IThumbnailProvider,
                                               reinterpret_cast<void**>(&provider));
    if (SUCCEEDED(bindHr) && provider != nullptr)
    {
        WTS_ALPHATYPE alpha = WTSAT_UNKNOWN;
        hr = provider->GetThumbnail(2048, outBitmap, &alpha);
        provider->Release();
        if (SUCCEEDED(hr) && *outBitmap != nullptr)
        {
            item->Release();
            return S_OK;
        }
        if (*outBitmap != nullptr)
        {
            DeleteObject(*outBitmap);
            *outBitmap = nullptr;
        }
    }

    IShellItemImageFactory* factory = nullptr;
    hr = item->QueryInterface(IID_IShellItemImageFactory, reinterpret_cast<void**>(&factory));
    item->Release();
    if (FAILED(hr) || factory == nullptr)
    {
        return hr;
    }
    const SIZE size{2048, 2048};
    hr = factory->GetImage(size, SIIGBF_THUMBNAILONLY | SIIGBF_BIGGERSIZEOK | SIIGBF_RESIZETOFIT, outBitmap);
    factory->Release();
    if (FAILED(hr) || *outBitmap == nullptr)
    {
        return FAILED(hr) ? hr : WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    return S_OK;
}

HRESULT TryGetShellThumbnailBitmap(const wchar_t* fileName, HBITMAP* outBitmap)
{
    // volatile: referenced from __except after a third-party shell-extension AV
    volatile HBITMAP bitmap = nullptr;
    HRESULT hr = E_UNEXPECTED;
    __try
    {
        HBITMAP localBitmap = nullptr;
        hr = TryGetShellThumbnailBitmapBody(fileName, &localBitmap);
        bitmap = localBitmap;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        // Faulty third-party IThumbnailProvider / IShellItemImageFactory (#773).
        if (bitmap != nullptr)
        {
            DeleteObject(bitmap);
            bitmap = nullptr;
        }
        *outBitmap = nullptr;
        return E_UNEXPECTED;
    }
    *outBitmap = bitmap;
    return hr;
}

HRESULT TryOpenShellThumbnail(Backend& backend, ImageHandle& handle)
{
    if (handle.fileName.empty())
    {
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    // The icon reader holds ICSleepSection across LoadThumbnail. Explorer
    // IThumbnailProvider / IShellItemImageFactory / 3D Viewer can block there
    // forever, so directory changes and "Unloading plugins" freeze.
    if ((handle.openFlags & PVFF_FAST) != 0 || (handle.openFlags & PVOF_THUMBNAIL) != 0)
    {
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    const std::string extension = AsciiExtensionFromPath(handle.fileName);
    if (extension == "stl" || IsDeniedShellExtension(extension))
    {
        return WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    HBITMAP bitmap = nullptr;
    const HRESULT hr = TryGetShellThumbnailBitmap(handle.fileName.c_str(), &bitmap);
    if (FAILED(hr) || bitmap == nullptr)
    {
        return FAILED(hr) ? hr : WINCODEC_ERR_UNKNOWNIMAGEFORMAT;
    }
    return AdoptShellBitmap(backend, handle, bitmap);
}

bool IsDeniedShellExtension(const std::string& extension)
{
    static const char* const kDenied[] = {
        "pdf", "ai", "eps", "ept", "doc", "docx", "docm", "dot", "dotx", "xls", "xlsx", "xlsm", "ppt", "pptx", "pptm",
        "odt", "ods", "odp", "rtf", "txt", "csv", "pages", "numbers", "key",
        "html", "htm", "xhtml", "xml", "mhtml", "url", "msg", "eml",
        "zip", "rar", "7z", "tar", "gz", "bz2", "xz", "cab", "iso", "img",
        "exe", "dll", "sys", "com", "bat", "cmd", "ps1", "msi", "scr", "js", "vbs", "py", "cs",
        "cpp", "h", "hpp", "c", "java", "json",
        "mp3", "mp4", "wav", "avi", "mkv", "wmv", "flac", "aac", "wma", "webm", "m4a", "m4v",
        "mpg", "mpeg", "ogg", "opus",
        "lnk", "ttf", "otf", "ttc", "fon", "woff", "woff2"};
    for (const char* denied : kDenied)
    {
        if (extension == denied)
        {
            return true;
        }
    }
    return false;
}

bool RegistryKeyHasThumbnailHandler(HKEY key)
{
    static const char* const kGuids[] = {
        "shellex\\{e357fccd-a995-4576-b01f-234630154e96}",
        "shellex\\{BB2E617C-0920-11d1-9A0B-00C04FC2D6C2}"};
    for (const char* path : kGuids)
    {
        HKEY nested = nullptr;
        if (RegOpenKeyExA(key, path, 0, KEY_READ, &nested) == ERROR_SUCCESS)
        {
            RegCloseKey(nested);
            return true;
        }
    }
    return false;
}

bool OpenHkcrKey(const std::string& path, HKEY* result)
{
    return RegOpenKeyExA(HKEY_CLASSES_ROOT, path.c_str(), 0, KEY_READ, result) == ERROR_SUCCESS;
}

void MaybeAddShellMask(std::vector<std::string>& masks, const std::string& extension)
{
    if (extension.empty() || IsDeniedShellExtension(extension))
    {
        return;
    }
    for (char c : extension)
    {
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-'))
        {
            return;
        }
    }
    HKEY extKey = nullptr;
    const std::string extPath = "." + extension;
    bool hasHandler = false;
    if (OpenHkcrKey(extPath, &extKey))
    {
        hasHandler = RegistryKeyHasThumbnailHandler(extKey);
        if (!hasHandler)
        {
            char progId[256]{};
            DWORD type = 0;
            DWORD size = sizeof(progId);
            if (RegQueryValueExA(extKey, nullptr, nullptr, &type, reinterpret_cast<LPBYTE>(progId), &size) == ERROR_SUCCESS &&
                type == REG_SZ && progId[0] != 0)
            {
                HKEY progKey = nullptr;
                if (OpenHkcrKey(progId, &progKey))
                {
                    hasHandler = RegistryKeyHasThumbnailHandler(progKey);
                    RegCloseKey(progKey);
                }
            }
        }
        RegCloseKey(extKey);
    }
    if (!hasHandler)
    {
        HKEY assoc = nullptr;
        if (OpenHkcrKey("SystemFileAssociations\\" + extPath, &assoc))
        {
            hasHandler = RegistryKeyHasThumbnailHandler(assoc);
            RegCloseKey(assoc);
        }
    }
    if (hasHandler)
    {
        masks.emplace_back("*." + extension);
    }
}

void EnumerateShellThumbnailMasks(std::vector<std::string>& masks)
{
    HKEY classes = nullptr;
    if (RegOpenKeyExA(HKEY_CLASSES_ROOT, nullptr, 0, KEY_READ, &classes) != ERROR_SUCCESS)
    {
        return;
    }
    DWORD index = 0;
    char name[256];
    for (;;)
    {
        DWORD nameSize = static_cast<DWORD>(sizeof(name));
        const LSTATUS status = RegEnumKeyExA(classes, index++, name, &nameSize, nullptr, nullptr, nullptr, nullptr);
        if (status == ERROR_NO_MORE_ITEMS)
        {
            break;
        }
        if (status != ERROR_SUCCESS)
        {
            continue;
        }
        if (name[0] != '.' || name[1] == 0)
        {
            continue;
        }
        std::string extension;
        for (DWORD i = 1; i < nameSize && name[i]; ++i)
        {
            char c = name[i];
            if (c >= 'A' && c <= 'Z')
            {
                c = static_cast<char>(c - 'A' + 'a');
            }
            extension.push_back(c);
        }
        MaybeAddShellMask(masks, extension);
    }
    RegCloseKey(classes);
}

inline BYTE CombineCmykChannel(BYTE component, BYTE black)
{
    const int c = 255 - component;
    const int k = 255 - black;
    const int value = c * k + 127;
    return static_cast<BYTE>(value / 255);
}

inline BYTE ToByteFromWord(UINT16 value)
{
    return static_cast<BYTE>((static_cast<unsigned int>(value) + 128u) / 257u);
}

HRESULT DecodeUnsupportedPixelFormat(FrameData& frame)
{
    GUID pixelFormat{};
    HRESULT hr = frame.frame->GetPixelFormat(&pixelFormat);
    if (FAILED(hr))
    {
        return hr;
    }

    if (pixelFormat == GUID_WICPixelFormat32bppCMYK)
    {
        UINT width = 0;
        UINT height = 0;
        hr = frame.frame->GetSize(&width, &height);
        if (FAILED(hr))
        {
            return hr;
        }

        const ULONGLONG sourceStride64 = static_cast<ULONGLONG>(width) * 4ull;
        if (sourceStride64 > std::numeric_limits<UINT>::max())
        {
            return E_OUTOFMEMORY;
        }
        const UINT sourceStride = static_cast<UINT>(sourceStride64);
        const ULONGLONG sourceSize64 = sourceStride64 * static_cast<ULONGLONG>(height);
        if (height != 0 && sourceSize64 / height != sourceStride64)
        {
            return E_OUTOFMEMORY;
        }
        if (sourceSize64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()) ||
            sourceSize64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
        {
            return E_OUTOFMEMORY;
        }

        std::vector<BYTE> cmyk;
        hr = AllocateBuffer(cmyk, static_cast<size_t>(sourceSize64));
        if (FAILED(hr))
        {
            return hr;
        }

        WICRect rect{0, 0, static_cast<INT>(width), static_cast<INT>(height)};
        hr = frame.frame->CopyPixels(&rect, sourceStride, static_cast<UINT>(cmyk.size()), cmyk.data());
        if (FAILED(hr))
        {
            return hr;
        }

        hr = AllocatePixelStorage(frame, width, height);
        if (FAILED(hr))
        {
            return hr;
        }

        for (UINT y = 0; y < frame.height; ++y)
        {
            const BYTE* src = cmyk.data() + static_cast<size_t>(y) * sourceStride;
            BYTE* dst = frame.pixels.data() + static_cast<size_t>(y) * frame.stride;
            for (UINT x = 0; x < frame.width; ++x)
            {
                const BYTE c = src[x * 4 + 0];
                const BYTE m = src[x * 4 + 1];
                const BYTE yComp = src[x * 4 + 2];
                const BYTE k = src[x * 4 + 3];
                dst[x * 4 + 0] = CombineCmykChannel(yComp, k);
                dst[x * 4 + 1] = CombineCmykChannel(m, k);
                dst[x * 4 + 2] = CombineCmykChannel(c, k);
                dst[x * 4 + 3] = 255;
            }
        }
        return S_OK;
    }

    if (pixelFormat == GUID_WICPixelFormat64bppCMYK)
    {
        UINT width = 0;
        UINT height = 0;
        hr = frame.frame->GetSize(&width, &height);
        if (FAILED(hr))
        {
            return hr;
        }

        const ULONGLONG sourceStride64 = static_cast<ULONGLONG>(width) * 8ull;
        if (sourceStride64 > std::numeric_limits<UINT>::max())
        {
            return E_OUTOFMEMORY;
        }
        const UINT sourceStride = static_cast<UINT>(sourceStride64);
        const ULONGLONG sourceSize64 = sourceStride64 * static_cast<ULONGLONG>(height);
        if (height != 0 && sourceSize64 / height != sourceStride64)
        {
            return E_OUTOFMEMORY;
        }
        if (sourceSize64 > static_cast<ULONGLONG>(std::numeric_limits<size_t>::max()) ||
            sourceSize64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
        {
            return E_OUTOFMEMORY;
        }

        std::vector<BYTE> cmyk;
        hr = AllocateBuffer(cmyk, static_cast<size_t>(sourceSize64));
        if (FAILED(hr))
        {
            return hr;
        }

        WICRect rect{0, 0, static_cast<INT>(width), static_cast<INT>(height)};
        hr = frame.frame->CopyPixels(&rect, sourceStride, static_cast<UINT>(cmyk.size()), cmyk.data());
        if (FAILED(hr))
        {
            return hr;
        }

        hr = AllocatePixelStorage(frame, width, height);
        if (FAILED(hr))
        {
            return hr;
        }

        for (UINT y = 0; y < frame.height; ++y)
        {
            const UINT16* src = reinterpret_cast<const UINT16*>(cmyk.data() + static_cast<size_t>(y) * sourceStride);
            BYTE* dst = frame.pixels.data() + static_cast<size_t>(y) * frame.stride;
            for (UINT x = 0; x < frame.width; ++x)
            {
                const BYTE c = ToByteFromWord(src[x * 4 + 0]);
                const BYTE m = ToByteFromWord(src[x * 4 + 1]);
                const BYTE yComp = ToByteFromWord(src[x * 4 + 2]);
                const BYTE k = ToByteFromWord(src[x * 4 + 3]);
                dst[x * 4 + 0] = CombineCmykChannel(yComp, k);
                dst[x * 4 + 1] = CombineCmykChannel(m, k);
                dst[x * 4 + 2] = CombineCmykChannel(c, k);
                dst[x * 4 + 3] = 255;
            }
        }
        return S_OK;
    }

    return WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT;
}

bool IsConverterFormatFailure(HRESULT hr)
{
    if (hr == WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT)
    {
        return true;
    }
#if defined(WINCODEC_ERR_INVALIDPARAMETER)
    if (hr == WINCODEC_ERR_INVALIDPARAMETER)
    {
        return true;
    }
#endif
#if defined(WINCODEC_ERR_UNSUPPORTEDOPERATION)
    if (hr == WINCODEC_ERR_UNSUPPORTEDOPERATION)
    {
        return true;
    }
#endif
    return false;
}

HRESULT EnsureConverter(ImageHandle& handle, size_t index)
{
    if (index >= handle.frames.size())
    {
        return E_INVALIDARG;
    }
    FrameData& frame = handle.frames[index];
    if (frame.converter)
    {
        return S_OK;
    }
    IWICImagingFactory* factory = handle.backend->Factory();
    if (!factory)
    {
        return E_FAIL;
    }

    Microsoft::WRL::ComPtr<IWICFormatConverter> converter;
    HRESULT hr = factory->CreateFormatConverter(&converter);
    if (FAILED(hr))
    {
        return hr;
    }
    const bool isGif = handle.baseInfo.Format == PVF_GIF;
    const GUID targetFormat = isGif ? GUID_WICPixelFormat32bppBGRA : GUID_WICPixelFormat32bppPBGRA;
    frame.pixelsArePremultiplied = !isGif;
    hr = converter->Initialize(frame.frame.Get(), targetFormat, WICBitmapDitherTypeNone, nullptr, 0.0,
                               WICBitmapPaletteTypeCustom);
    if (FAILED(hr) && IsConverterFormatFailure(hr))
    {
        HRESULT profileHr = ApplyEmbeddedColorProfile(handle, frame);
        if (SUCCEEDED(profileHr) && frame.colorConvertedSource)
        {
            hr = converter->Initialize(frame.colorConvertedSource.Get(), targetFormat, WICBitmapDitherTypeNone, nullptr,
                                       0.0, WICBitmapPaletteTypeCustom);
        }
        else if (FAILED(profileHr) && !IsIgnorableColorProfileError(profileHr))
        {
            return profileHr;
        }
    }
    if (FAILED(hr))
    {
        return hr;
    }

    frame.converter = converter;
    return S_OK;
}

HRESULT DecodeFrame(ImageHandle& handle, size_t index)
{
    if (index >= handle.frames.size())
    {
        return E_INVALIDARG;
    }
    FrameData& frame = handle.frames[index];
    if (frame.decoded)
    {
        if (handle.baseInfo.Format == PVF_GIF)
        {
            HRESULT restoreHr = RestoreGifCanvasState(handle, index);
            if (FAILED(restoreHr) && restoreHr != S_FALSE)
            {
                return restoreHr;
            }
        }
        return S_OK;
    }

    PictView::Perf::Scope performanceScope(PictView::Perf::Phase::Decode);
    PictView::Perf::Count(PictView::Perf::Counter::Decode);

    if (handle.baseInfo.Format == PVF_GIF && index > 0)
    {
        HRESULT previousHr = DecodeFrame(handle, index - 1);
        if (FAILED(previousHr))
        {
            return previousHr;
        }
    }

    HRESULT hr = EnsureConverter(handle, index);
    if (FAILED(hr))
    {
        if (IsConverterFormatFailure(hr))
        {
            hr = DecodeUnsupportedPixelFormat(frame);
            if (FAILED(hr))
            {
                return hr;
            }
            hr = FinalizeDecodedFrame(handle.backend, frame);
            return hr;
        }
        return hr;
    }

    hr = CopyBgraFromSource(frame, frame.converter.Get());
    if (FAILED(hr))
    {
        return hr;
    }

    if (handle.baseInfo.Format == PVF_GIF)
    {
        hr = CompositeGifFrame(handle, index);
        if (FAILED(hr))
        {
            return hr;
        }
    }

    return FinalizeDecodedFrame(handle.backend, frame);
}

PVCODE HResultToPvCode(HRESULT hr)
{
    if (SUCCEEDED(hr))
    {
        return PVC_OK;
    }
    if (hr == E_OUTOFMEMORY
#if defined(WINCODEC_ERR_OUTOFMEMORY)
        || hr == WINCODEC_ERR_OUTOFMEMORY
#endif
#if defined(WINCODEC_ERR_INSUFFICIENTBUFFER)
        || hr == WINCODEC_ERR_INSUFFICIENTBUFFER
#endif
    )
    {
        return PVC_OUT_OF_MEMORY;
    }
    if (hr == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND) || hr == HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND) ||
        hr == HRESULT_FROM_WIN32(ERROR_ACCESS_DENIED) || hr == STG_E_FILENOTFOUND ||
        hr == STG_E_ACCESSDENIED)
    {
        return PVC_CANNOT_OPEN_FILE;
    }
    if (hr == E_INVALIDARG
#if defined(WINCODEC_ERR_INVALIDPARAMETER)
        || hr == WINCODEC_ERR_INVALIDPARAMETER
#endif
#if defined(WINCODEC_ERR_VALUEOUTOFRANGE)
        || hr == WINCODEC_ERR_VALUEOUTOFRANGE
#endif
    )
    {
        return PVC_INVALID_DIMENSIONS;
    }
    if (
#if defined(WINCODEC_ERR_BADHEADER)
        hr == WINCODEC_ERR_BADHEADER ||
#endif
#if defined(WINCODEC_ERR_BADIMAGE)
        hr == WINCODEC_ERR_BADIMAGE ||
#endif
#if defined(WINCODEC_ERR_BADMETADATAHEADER)
        hr == WINCODEC_ERR_BADMETADATAHEADER ||
#endif
#if defined(WINCODEC_ERR_BADSTREAMDATA)
        hr == WINCODEC_ERR_BADSTREAMDATA ||
#endif
#if defined(WINCODEC_ERR_STREAMREAD)
        hr == WINCODEC_ERR_STREAMREAD ||
#endif
#if defined(WINCODEC_ERR_STREAMWRITE)
        hr == WINCODEC_ERR_STREAMWRITE ||
#endif
#if defined(WINCODEC_ERR_STREAMNOTAVAILABLE)
        hr == WINCODEC_ERR_STREAMNOTAVAILABLE ||
#endif
#if defined(WINCODEC_ERR_UNEXPECTEDMETADATAFORM)
        hr == WINCODEC_ERR_UNEXPECTEDMETADATAFORM ||
#endif
#if defined(WINCODEC_ERR_INTERNALERROR)
        hr == WINCODEC_ERR_INTERNALERROR ||
#endif
#if defined(WINCODEC_ERR_INVALIDPROGRESSIVELEVEL)
        hr == WINCODEC_ERR_INVALIDPROGRESSIVELEVEL ||
#endif
#if defined(WINCODEC_ERR_UNSUPPORTEDVERSION)
        hr == WINCODEC_ERR_UNSUPPORTEDVERSION ||
#endif
        hr == HRESULT_FROM_WIN32(ERROR_HANDLE_EOF) || hr == HRESULT_FROM_WIN32(ERROR_CRC) || hr == E_FAIL)
    {
        return (hr == HRESULT_FROM_WIN32(ERROR_HANDLE_EOF)) ? PVC_UNEXPECTED_EOF : PVC_READING_ERROR;
    }
    if (hr == WINCODEC_ERR_UNSUPPORTEDPIXELFORMAT
#if defined(WINCODEC_ERR_COMPONENTNOTFOUND)
        || hr == WINCODEC_ERR_COMPONENTNOTFOUND
#endif
#if defined(WINCODEC_ERR_UNSUPPORTEDOPERATION)
        || hr == WINCODEC_ERR_UNSUPPORTEDOPERATION
#endif
#if defined(WINCODEC_ERR_CODECNOTFOUND)
        || hr == WINCODEC_ERR_CODECNOTFOUND
#endif
#if defined(WINCODEC_ERR_DECODERNOTFOUND)
        || hr == WINCODEC_ERR_DECODERNOTFOUND
#endif
#if defined(WINCODEC_ERR_UNKNOWNIMAGEFORMAT)
        || hr == WINCODEC_ERR_UNKNOWNIMAGEFORMAT
#endif
#if defined(WINCODEC_ERR_PROPERTYNOTSUPPORTED)
        || hr == WINCODEC_ERR_PROPERTYNOTSUPPORTED
#endif
    )
    {
        return PVC_UNSUP_FILE_TYPE;
    }
    if (hr == E_NOTIMPL || hr == HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED) ||
        hr == HRESULT_FROM_WIN32(ERROR_INVALID_DATA) || hr == HRESULT_FROM_WIN32(ERROR_BAD_FORMAT))
    {
        return PVC_UNSUP_FILE_TYPE;
    }
    const DWORD code = static_cast<DWORD>(hr);
    if ((code & 0xFFFF0000u) == 0x88980000u)
    {
        return PVC_UNSUP_FILE_TYPE;
    }
    if (code >= 0x8004B000u && code <= 0x8004B2FFu)
    {
        return PVC_UNSUP_FILE_TYPE;
    }
    return PVC_UNSUP_FILE_TYPE;
}

std::wstring Utf8ToWide(const char* path)
{
    if (!path)
    {
        return std::wstring();
    }
    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, nullptr, 0);
    if (len <= 0)
    {
        len = MultiByteToWideChar(CP_ACP, 0, path, -1, nullptr, 0);
        if (len <= 0)
        {
            return std::wstring();
        }
        std::wstring wide(static_cast<size_t>(len), L'\0');
        MultiByteToWideChar(CP_ACP, 0, path, -1, wide.data(), len);
        if (!wide.empty() && wide.back() == L'\0')
        {
            wide.pop_back();
        }
        return wide;
    }
    std::wstring wide(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, wide.data(), len);
    if (!wide.empty() && wide.back() == L'\0')
    {
        wide.pop_back();
    }
    return wide;
}

PVCODE PopulateImageInfo(ImageHandle& handle, LPPVImageInfo info, DWORD bufferSize, bool hasPreviousImage,
                         DWORD previousImageIndex, int currentImage)
{
    if (!info)
    {
        return PVC_INVALID_HANDLE;
    }
    if (bufferSize < sizeof(PVImageInfo))
    {
        return PVC_INVALID_HANDLE;
    }

    const DWORD bytesToClear = std::min<DWORD>(bufferSize, static_cast<DWORD>(sizeof(PVImageInfo)));
    ZeroMemory(info, bytesToClear);
    info->cbSize = sizeof(PVImageInfo);
    info->FileSize = handle.baseInfo.FileSize;
    info->Colors = PV_COLOR_TC32;
    info->Format = handle.baseInfo.Format;
    info->Flags = handle.baseInfo.Flags;
    info->ColorModel = PVCM_RGB;
    info->NumOfImages = static_cast<DWORD>(handle.frames.size());
    info->StretchMode = handle.stretchMode;
    info->TotalBitDepth = 32;
    info->FSI = handle.hasFormatSpecificInfo ? &handle.formatInfo : nullptr;

    if (!handle.frames.empty())
    {
        info->Colors = handle.frames[0].reportedColors;
        info->ColorModel = handle.frames[0].colorModel;
        info->TotalBitDepth = handle.frames[0].reportedBitDepth;
    }

    struct FormatLabel
    {
        DWORD format;
        const char* label;
    };

    static constexpr FormatLabel kFormatLabels[] = {
        {PVF_BMP, "BMP"},
        {PVF_RAW, "RAW"},
        {PVF_PNG, "PNG"},
        {PVF_JPG, "JPEG"},
        {PVF_TIFF, "TIFF"},
        {PVF_GIF, "GIF"},
        {PVF_ICO, "ICO"},
        {PVF_TGA, "TGA"},
        {PVF_PCX, "PCX"},
        {PVF_PNM, "PNM"},
        {PVF_RAS, "RAS"},
        {PVF_SGI, "SGI"},
        {PVF_WBMP, "WBMP"},
        {PVF_SVG, "SVG"},
        {PVF_LBM, "IFF"},
        {PVF_ANI, "ANI"},
        {PVF_CUR, "CUR"},
        {PVF_DCX, "DCX"},
        {PVF_PSD, "PSD"},
        {PVF_FLI, "FLI"},
        {PVF_DDS, "DDS"},
        {PVF_DTX, "DTX"},
        {PVF_EPS, "EPS"},
        {PVF_HPI, "HPI"},
        {PVF_CDR, "CDR"},
        {PVF_PSP, "PSP"},
        {PVF_XAR, "XAR"},
        {PVF_ZBR, "ZBR"},
        {PVF_ZMF, "ZMF"},
        {PVF_ZNO, "ZNO"},
        {PVF_XCF, "XCF"},
        {PVF_PDN, "PDN"},
        {PVF_3DM, "3DM"},
        {PVF_DWG, "DWG"},
        {PVF_SKP, "SKP"},
        {PVF_BLEND, "BLEND"},
        {PVF_WMF, "WMF"},
        {PVF_EMF, "EMF"},
        {PVF_STL, "STL"},
        {PVF_3MF, "3MF"},
    };

    const char* info1 = "WIC";
    for (const auto& entry : kFormatLabels)
    {
        if (entry.format == info->Format)
        {
            info1 = entry.label;
            break;
        }
    }
    StringCchCopyA(info->Info1, PV_MAX_INFO_LEN, info1);

    if (handle.frames.empty())
    {
        info->CurrentImage = 0;
        info->Width = 0;
        info->Height = 0;
        info->BytesPerLine = 0;
        info->StretchedWidth = 0;
        info->StretchedHeight = 0;
        return PVC_OK;
    }

    size_t fallbackIndex = 0;
    if (!handle.frames.empty() && hasPreviousImage)
    {
        fallbackIndex = std::min(static_cast<size_t>(previousImageIndex), handle.frames.size() - 1);
    }

    const size_t normalized = NormalizeFrameIndex(handle, currentImage, fallbackIndex);
    const FrameData& frame = handle.frames[normalized];

    info->CurrentImage = static_cast<DWORD>(normalized);
    info->Colors = frame.reportedColors;
    info->ColorModel = frame.colorModel;
    info->TotalBitDepth = frame.reportedBitDepth;
    if (HandleHasInteractivePreview(handle))
    {
        // 1x1 dummy frame is only a COM host placeholder; size the first-open
        // viewer like a typical Explorer preview pane, not a single pixel.
        info->Width = 800;
        info->Height = 600;
    }
    else
    {
        info->Width = frame.width;
        info->Height = frame.height;
    }
    info->BytesPerLine = frame.displayStride != 0 ? frame.displayStride : frame.stride;

    double dpiX = frame.detachedDpiX;
    double dpiY = frame.detachedDpiY;
    if (!frame.frame || SUCCEEDED(frame.frame->GetResolution(&dpiX, &dpiY)))
    {
        auto clampDpi = [](double value) -> DWORD {
            if (!std::isfinite(value) || value <= 0.0)
            {
                return 0;
            }
            const double rounded = std::floor(value + 0.5);
            if (rounded <= 0.0)
            {
                return 0;
            }
            if (rounded > static_cast<double>(std::numeric_limits<DWORD>::max()))
            {
                return std::numeric_limits<DWORD>::max();
            }
            return static_cast<DWORD>(rounded);
        };

        info->HorDPI = clampDpi(dpiX);
        info->VerDPI = clampDpi(dpiY);
    }

    const LONGLONG stretchWidthSigned = handle.stretchWidth ? static_cast<LONGLONG>(handle.stretchWidth)
                                                            : static_cast<LONGLONG>(info->Width);
    const LONGLONG stretchHeightSigned = handle.stretchHeight ? static_cast<LONGLONG>(handle.stretchHeight)
                                                              : static_cast<LONGLONG>(info->Height);
    const ULONGLONG stretchWidthAbs = AbsoluteDimension(stretchWidthSigned);
    const ULONGLONG stretchHeightAbs = AbsoluteDimension(stretchHeightSigned);
    info->StretchedWidth = stretchWidthAbs > std::numeric_limits<DWORD>::max()
                               ? std::numeric_limits<DWORD>::max()
                               : static_cast<DWORD>(stretchWidthAbs);
    info->StretchedHeight = stretchHeightAbs > std::numeric_limits<DWORD>::max()
                                 ? std::numeric_limits<DWORD>::max()
                                 : static_cast<DWORD>(stretchHeightAbs);
    return PVC_OK;
}

DWORD MapFormatToPvFormat(const GUID& container)
{
    if (container == GUID_ContainerFormatRaw || container == GUID_ContainerFormatAdng)
        return PVF_RAW;
    if (container == GUID_ContainerFormatBmp)
        return PVF_BMP;
    if (container == GUID_ContainerFormatPng)
        return PVF_PNG;
    if (container == GUID_ContainerFormatJpeg)
        return PVF_JPG;
    if (container == GUID_ContainerFormatGif)
        return PVF_GIF;
    if (container == GUID_ContainerFormatTiff)
        return PVF_TIFF;
    if (container == GUID_ContainerFormatIco)
        return PVF_ICO;
    return PVF_BMP;
}

bool IsPrefetchFormat(DWORD format)
{
    return format == PVF_JPG || format == PVF_PNG || format == PVF_TIFF || format == PVF_RAW;
}

HRESULT CollectFrames(Backend& backend, IWICBitmapDecoder* decoder, ImageHandle& handle)
{
    UINT frameCount = 0;
    handle.baseInfo.Flags = 0;

    HRESULT hr = decoder->GetFrameCount(&frameCount);
    if (FAILED(hr))
    {
        return hr;
    }
    handle.frames.resize(frameCount);
    handle.hasFormatSpecificInfo = false;
    handle.formatInfo = {};
    handle.formatInfo.cbSize = sizeof(PVFormatSpecificInfo);
    handle.formatInfo.GIF.DisposalMethod = PVDM_UNDEFINED;
    handle.baseInfo.FSI = nullptr;
    handle.canvasWidth = 0;
    handle.canvasHeight = 0;
    handle.gifComposeCanvas.clear();
    handle.gifSavedCanvas.clear();
    handle.gifCanvasInitialized = false;

    GUID container = {};
    if (FAILED(decoder->GetContainerFormat(&container)))
    {
        container = GUID_ContainerFormatBmp;
    }
    const DWORD mappedFormat = MapFormatToPvFormat(container);
    handle.baseInfo.Format = mappedFormat;
    const bool isGifContainer = mappedFormat == PVF_GIF;

    ComPtr<IWICMetadataQueryReader> decoderQuery;
    if (FAILED(decoder->GetMetadataQueryReader(&decoderQuery)))
    {
        decoderQuery = nullptr;
    }

    const bool isRaw = mappedFormat == PVF_RAW;
    // RAW codecs can supply an IFD for an image with no shooting information.
    // A real camera tag avoids reopening the file in the common case.
    bool hasExif = isRaw ? RawReaderHasCameraModel(decoderQuery.Get()) : SourceContainsExif(decoder);
    if (!isRaw && !hasExif && decoderQuery)
    {
        hasExif = QueryReaderContainsExif(decoderQuery.Get());
    }

    UINT logicalScreenWidth = 0;
    UINT logicalScreenHeight = 0;
    bool hasLogicalScreenWidth = false;
    bool hasLogicalScreenHeight = false;
    UINT backgroundIndex = 0;
    bool hasBackgroundIndex = false;
    if (decoderQuery)
    {
        UINT value = 0;
        if (TryReadUnsignedMetadata(decoderQuery.Get(), L"/logscrdesc/Width", value))
        {
            logicalScreenWidth = value;
            hasLogicalScreenWidth = true;
        }
        if (TryReadUnsignedMetadata(decoderQuery.Get(), L"/logscrdesc/Height", value))
        {
            logicalScreenHeight = value;
            hasLogicalScreenHeight = true;
        }
        if (TryReadUnsignedMetadata(decoderQuery.Get(), L"/logscrdesc/BackgroundColorIndex", value))
        {
            backgroundIndex = value;
            hasBackgroundIndex = true;
        }
    }

    COLORREF backgroundColor = RGB(0, 0, 0);
    handle.gifHasBackgroundColor = false;
    handle.gifBackgroundAlpha = 0;
    handle.gifHasBackgroundIndex = false;
    handle.gifBackgroundIndex = 0;
    if (hasBackgroundIndex)
    {
        handle.gifHasBackgroundIndex = true;
        handle.gifBackgroundIndex = static_cast<BYTE>(backgroundIndex & 0xFFu);
        ComPtr<IWICPalette> palette;
        if (SUCCEEDED(backend.Factory()->CreatePalette(&palette)) && palette)
        {
            if (SUCCEEDED(decoder->CopyPalette(palette.Get())))
            {
                UINT paletteCount = 0;
                if (SUCCEEDED(palette->GetColorCount(&paletteCount)) && paletteCount > backgroundIndex)
                {
                    std::vector<WICColor> colors(paletteCount);
                    UINT actualCount = paletteCount;
                    if (SUCCEEDED(palette->GetColors(paletteCount, colors.data(), &actualCount)) &&
                        actualCount > backgroundIndex)
                    {
                        const WICColor color = colors[backgroundIndex];
                        const BYTE a = static_cast<BYTE>((color >> 24) & 0xFF);
                        const BYTE r = static_cast<BYTE>((color >> 16) & 0xFF);
                        const BYTE g = static_cast<BYTE>((color >> 8) & 0xFF);
                        const BYTE b = static_cast<BYTE>(color & 0xFF);
                        backgroundColor = RGB(r, g, b);
                        handle.gifHasBackgroundColor = true;
                        handle.gifBackgroundAlpha = a;
                    }
                }
            }
        }
    }

    if (hasLogicalScreenWidth)
    {
        handle.canvasWidth = ClampUnsignedToLong(logicalScreenWidth);
    }
    if (hasLogicalScreenHeight)
    {
        handle.canvasHeight = ClampUnsignedToLong(logicalScreenHeight);
    }

    const auto clampEdge = [](LONG origin, LONG extent, LONG limit) -> LONG {
        if (extent <= 0)
        {
            return origin;
        }
        LONGLONG sum = static_cast<LONGLONG>(origin) + static_cast<LONGLONG>(extent);
        if (limit > 0)
        {
            if (origin >= limit)
            {
                return limit;
            }
            if (sum > limit)
            {
                sum = limit;
            }
        }
        if (sum > static_cast<LONGLONG>(std::numeric_limits<LONG>::max()))
        {
            sum = std::numeric_limits<LONG>::max();
        }
        return static_cast<LONG>(sum);
    };
    for (UINT i = 0; i < frameCount; ++i)
    {
        FrameData data;
        hr = decoder->GetFrame(i, &data.frame);
        if (FAILED(hr))
        {
            return hr;
        }
        UINT width = 0;
        UINT height = 0;
        hr = data.frame->GetSize(&width, &height);
        if (FAILED(hr))
        {
            return hr;
        }
        if (width == 0 || height == 0)
        {
            return WINCODEC_ERR_INVALIDPARAMETER;
        }
        data.width = width;
        data.height = height;
        data.rawWidth = width;
        data.rawHeight = height;
        data.rawStride = 0;

        data.sourcePixelFormat = GUID_WICPixelFormat32bppBGRA;
        data.bitsPerPixel = 0;
        data.paletteColorCount = 0;
        data.colorModel = PVCM_RGB;
        data.reportedBitDepth = 32;

        GUID pixelFormat{};
        if (SUCCEEDED(data.frame->GetPixelFormat(&pixelFormat)))
        {
            data.sourcePixelFormat = pixelFormat;
            IWICImagingFactory* factory = backend.Factory();
            if (factory)
            {
                Microsoft::WRL::ComPtr<IWICComponentInfo> componentInfo;
                if (SUCCEEDED(factory->CreateComponentInfo(pixelFormat, &componentInfo)))
                {
                    Microsoft::WRL::ComPtr<IWICPixelFormatInfo> pixelInfo;
                    if (SUCCEEDED(componentInfo.As(&pixelInfo)))
                    {
                        UINT bitsPerPixel = 0;
                        if (SUCCEEDED(pixelInfo->GetBitsPerPixel(&bitsPerPixel)))
                        {
                            data.bitsPerPixel = bitsPerPixel;
                            data.reportedBitDepth = bitsPerPixel;
                        }
                    }
                }

                Microsoft::WRL::ComPtr<IWICPalette> framePalette;
                if (SUCCEEDED(factory->CreatePalette(&framePalette)) && framePalette)
                {
                    if (SUCCEEDED(data.frame->CopyPalette(framePalette.Get())))
                    {
                        UINT paletteCount = 0;
                        if (SUCCEEDED(framePalette->GetColorCount(&paletteCount)))
                        {
                            data.paletteColorCount = paletteCount;
                        }
                    }
                }
            }

            data.colorModel = DetermineColorModelFromPixelFormat(pixelFormat);
        }

        if (data.bitsPerPixel == 0)
        {
            data.bitsPerPixel = 32;
        }
        if (data.reportedBitDepth == 0)
        {
            data.reportedBitDepth = data.bitsPerPixel;
        }
        data.reportedColors = DetermineColorCount(data.sourcePixelFormat, data.bitsPerPixel, data.paletteColorCount,
                                                 data.colorModel);
        const bool palettedSource = (data.bitsPerPixel > 0 && data.bitsPerPixel <= 8 && data.paletteColorCount > 0);
        data.allowIndexedDisplay = palettedSource;
        data.realizePalette = palettedSource;

        data.delayMs = GetFrameDelayMilliseconds(data.frame.Get());
        if (frameCount > 1 && data.delayMs == 0)
        {
            data.delayMs = 100;
        }
        data.rect.left = 0;
        data.rect.top = 0;
        data.rect.right = ClampUnsignedToLong(static_cast<ULONGLONG>(width));
        data.rect.bottom = ClampUnsignedToLong(static_cast<ULONGLONG>(height));
        data.disposal = PVDM_UNDEFINED;

        ULONGLONG left64 = 0;
        ULONGLONG top64 = 0;
        bool leftSpecified = false;
        bool topSpecified = false;
        ULONGLONG rectWidth64 = static_cast<ULONGLONG>(width);
        ULONGLONG rectHeight64 = static_cast<ULONGLONG>(height);
        data.gifHasTransparentColor = false;
        data.gifTransparentIndex = 0;
        ComPtr<IWICMetadataQueryReader> frameQuery;
        if (SUCCEEDED(data.frame->GetMetadataQueryReader(&frameQuery)) && frameQuery)
        {
            UINT value = 0;
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/imgdesc/Left", value))
            {
                left64 = value;
                leftSpecified = true;
            }
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/imgdesc/Top", value))
            {
                top64 = value;
                topSpecified = true;
            }
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/imgdesc/Width", value) && value > 0)
            {
                rectWidth64 = value;
            }
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/imgdesc/Height", value) && value > 0)
            {
                rectHeight64 = value;
            }
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/grctlext/Disposal", value))
            {
                data.disposal = MapGifDisposalToPv(value);
            }
            bool transparencySpecified = false;
            bool transparencyFlag = false;
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/grctlext/TransparentColorFlag", value) ||
                TryReadUnsignedMetadata(frameQuery.Get(), L"/grctlext/TransparencyFlag", value))
            {
                transparencySpecified = true;
                transparencyFlag = (value != 0);
            }
            UINT transparentIndex = 0;
            bool hasTransparentIndex = false;
            if (TryReadUnsignedMetadata(frameQuery.Get(), L"/grctlext/TransparentColorIndex", value))
            {
                transparentIndex = value;
                hasTransparentIndex = true;
            }
            if (hasTransparentIndex && (!transparencySpecified || transparencyFlag))
            {
                data.gifHasTransparentColor = true;
                data.gifTransparentIndex = static_cast<BYTE>(transparentIndex & 0xFFu);
                if (handle.gifHasBackgroundColor && handle.gifBackgroundAlpha != 0 &&
                    handle.gifHasBackgroundIndex &&
                    data.gifTransparentIndex == handle.gifBackgroundIndex)
                {
                    handle.gifBackgroundAlpha = 0;
                }
            }
        }
        LONG rectLeft = ClampUnsignedToLong(leftSpecified ? left64 : 0ull);
        LONG rectTop = ClampUnsignedToLong(topSpecified ? top64 : 0ull);
        if (handle.canvasWidth > 0)
        {
            if (rectLeft < 0)
            {
                rectLeft = 0;
            }
            else if (rectLeft > handle.canvasWidth)
            {
                rectLeft = handle.canvasWidth;
            }
        }
        if (handle.canvasHeight > 0)
        {
            if (rectTop < 0)
            {
                rectTop = 0;
            }
            else if (rectTop > handle.canvasHeight)
            {
                rectTop = handle.canvasHeight;
            }
        }
        data.rect.left = rectLeft;
        data.rect.top = rectTop;
        const LONG rectWidthLong = ClampUnsignedToLong(rectWidth64);
        const LONG rectHeightLong = ClampUnsignedToLong(rectHeight64);
        if (rectWidthLong > 0)
        {
            data.rawWidth = static_cast<UINT>(std::min<LONG>(rectWidthLong, static_cast<LONG>(width)));
        }
        if (rectHeightLong > 0)
        {
            data.rawHeight = static_cast<UINT>(std::min<LONG>(rectHeightLong, static_cast<LONG>(height)));
        }
        data.rect.right = clampEdge(rectLeft, rectWidthLong, handle.canvasWidth);
        data.rect.bottom = clampEdge(rectTop, rectHeightLong, handle.canvasHeight);
        if (isGifContainer)
        {
            data.gifFrameRect = data.rect;
            data.hasGifFrameRect = true;
        }
        if (!hasExif)
        {
            hasExif = isRaw ? RawReaderHasCameraModel(frameQuery.Get()) : FrameContainsExif(data.frame.Get());
        }
        handle.frames[i] = std::move(data);
    }
    if (handle.canvasWidth <= 0 && !handle.frames.empty())
    {
        handle.canvasWidth = ClampUnsignedToLong(static_cast<ULONGLONG>(handle.frames[0].width));
    }
    if (handle.canvasHeight <= 0 && !handle.frames.empty())
    {
        handle.canvasHeight = ClampUnsignedToLong(static_cast<ULONGLONG>(handle.frames[0].height));
    }
    handle.baseInfo.NumOfImages = frameCount;
    handle.baseInfo.FileSize = QueryFileSize(handle.fileName);

    if (isGifContainer)
    {
        handle.hasFormatSpecificInfo = true;
        const LONG screenWidth = std::max<LONG>(0, handle.canvasWidth);
        const LONG screenHeight = std::max<LONG>(0, handle.canvasHeight);
        handle.formatInfo.GIF.ScreenWidth = static_cast<unsigned>(screenWidth);
        handle.formatInfo.GIF.ScreenHeight = static_cast<unsigned>(screenHeight);
        handle.formatInfo.GIF.XPosition = 0;
        handle.formatInfo.GIF.YPosition = 0;
        handle.formatInfo.GIF.Delay = 0;
        handle.formatInfo.GIF.TranspIndex = 0;
        handle.formatInfo.GIF.BgColor = backgroundColor;
        handle.baseInfo.FSI = &handle.formatInfo;
    }
    else
    {
        handle.hasFormatSpecificInfo = false;
        handle.baseInfo.FSI = nullptr;
    }

    if (!hasExif && handle.baseInfo.Format == PVF_JPG)
    {
        CExifFileBuffer buffer;
        bool loaded = false;
#ifdef _UNICODE
        loaded = buffer.LoadFromFile(handle.fileName.c_str());
#else
        loaded = buffer.LoadFromWideFile(handle.fileName.c_str());
#endif
        if (loaded)
        {
            hasExif = buffer.HasExifData();
        }
    }
    if (hasExif)
    {
        handle.baseInfo.Flags |= PVFF_EXIF;
    }
    if (frameCount > 1 && handle.baseInfo.Format == PVF_GIF)
    {
        handle.baseInfo.Flags |= PVFF_IMAGESEQUENCE;
    }
    return S_OK;
}

HRESULT OpenFirstWicFrame(Backend& backend, IWICBitmapDecoder* decoder, ImageHandle& handle)
{
    ReleaseImageFrames(handle);
    const HRESULT hr = CollectFrames(backend, decoder, handle);
    if (FAILED(hr))
        return hr;
    return handle.frames.empty() ? WINCODEC_ERR_FRAMEMISSING : DecodeFrame(handle, 0);
}

void EnsureRawExifFlag(ImageHandle& handle)
{
    if (handle.baseInfo.Format != PVF_RAW || (handle.baseInfo.Flags & PVFF_EXIF) ||
        (handle.openFlags & (PVOF_THUMBNAIL | PVFF_FAST)) || !InitEXIF(nullptr, TRUE))
        return;

    const auto hasMetadata =
        reinterpret_cast<EXIFHASRAWMETADATAW>(GetProcAddress(EXIFLibrary, "EXIFHasRawMetadataW"));
    if (hasMetadata && hasMetadata(handle.fileName.c_str()))
        handle.baseInfo.Flags |= PVFF_EXIF;
}

PVCODE DrawFrame(ImageHandle& handle, FrameData& frame, HDC dc, int x, int y, LPRECT rect)
{
    if (!dc)
    {
        return PVC_OK;
    }

    PictView::Perf::Scope performanceScope(PictView::Perf::Phase::Paint);

    const LONGLONG stretchWidthSigned = handle.stretchWidth ? static_cast<LONGLONG>(handle.stretchWidth)
                                                            : static_cast<LONGLONG>(frame.width);
    const LONGLONG stretchHeightSigned = handle.stretchHeight ? static_cast<LONGLONG>(handle.stretchHeight)
                                                              : static_cast<LONGLONG>(frame.height);
    const ULONGLONG stretchWidthAbs = AbsoluteDimension(stretchWidthSigned);
    const ULONGLONG stretchHeightAbs = AbsoluteDimension(stretchHeightSigned);
    if (stretchWidthAbs == 0 || stretchHeightAbs == 0)
    {
        return PVC_OK;
    }

    if (stretchWidthAbs > static_cast<ULONGLONG>(std::numeric_limits<int>::max()) ||
        stretchHeightAbs > static_cast<ULONGLONG>(std::numeric_limits<int>::max()))
    {
        return PVC_INVALID_DIMENSIONS;
    }
    if (frame.width > static_cast<UINT>(std::numeric_limits<int>::max()) ||
        frame.height > static_cast<UINT>(std::numeric_limits<int>::max()))
    {
        return PVC_INVALID_DIMENSIONS;
    }

    RECT imageRect;
    imageRect.left = x;
    imageRect.top = y;
    const LONGLONG imageRight = static_cast<LONGLONG>(x) + static_cast<LONGLONG>(stretchWidthAbs);
    const LONGLONG imageBottom = static_cast<LONGLONG>(y) + static_cast<LONGLONG>(stretchHeightAbs);
    if (imageRight > std::numeric_limits<LONG>::max() || imageRight < std::numeric_limits<LONG>::min() ||
        imageBottom > std::numeric_limits<LONG>::max() || imageBottom < std::numeric_limits<LONG>::min())
    {
        return PVC_INVALID_DIMENSIONS;
    }
    imageRect.right = static_cast<LONG>(imageRight);
    imageRect.bottom = static_cast<LONG>(imageBottom);

    RECT clipRect = imageRect;
    if (rect)
    {
        if (!IntersectRect(&clipRect, &imageRect, rect))
        {
            return PVC_OK;
        }
    }

    int savedState = 0;
    bool resetClip = false;
    if (rect)
    {
        savedState = SaveDC(dc);
        if (savedState == 0)
        {
            resetClip = true;
        }
        const int clipResult = IntersectClipRect(dc, clipRect.left, clipRect.top, clipRect.right, clipRect.bottom);
        if (clipResult == ERROR)
        {
            if (savedState > 0)
            {
                RestoreDC(dc, savedState);
            }
            else if (resetClip)
            {
                SelectClipRgn(dc, nullptr);
            }
            return PVC_GDI_ERROR;
        }
        if (clipResult == NULLREGION)
        {
            if (savedState > 0)
            {
                RestoreDC(dc, savedState);
            }
            else if (resetClip)
            {
                SelectClipRgn(dc, nullptr);
            }
            return PVC_OK;
        }
    }

    PictView::Perf::Count(PictView::Perf::Counter::Draw);
    PictView::Perf::SetImageSize(frame.width, frame.height);
    PictView::Perf::SetDisplaySize(static_cast<UINT>(stretchWidthAbs), static_cast<UINT>(stretchHeightAbs));

    if (frame.hasTransparency)
    {
        RECT fillRect = clipRect;
        HBRUSH brush = CreateSolidBrush(handle.background);
        if (brush)
        {
            FillRect(dc, &fillRect, brush);
            DeleteObject(brush);
        }
    }

    int previousMode = SetStretchBltMode(dc, handle.stretchMode ? static_cast<int>(handle.stretchMode) : COLORONCOLOR);
    std::vector<BYTE> bmiBuffer;
    BITMAPINFO bmi{};
    BITMAPINFO* bmiPtr = nullptr;
    const bool useIndexed = frame.useIndexedPixels && !frame.indexedPixels.empty();
    if (useIndexed)
    {
        const size_t paletteCount = std::min<size_t>(frame.palette.size(), std::min<size_t>(frame.paletteColorCount, 256));
        const size_t bmiSize = sizeof(BITMAPINFOHEADER) + paletteCount * sizeof(RGBQUAD);
        try
        {
            bmiBuffer.resize(bmiSize);
        }
        catch (const std::bad_alloc&)
        {
            return PVC_EXCEPTION;
        }
        bmiPtr = reinterpret_cast<BITMAPINFO*>(bmiBuffer.data());
        bmiPtr->bmiHeader = frame.displayBmi;
        bmiPtr->bmiHeader.biClrUsed = static_cast<DWORD>(paletteCount);
        bmiPtr->bmiHeader.biClrImportant = static_cast<DWORD>(paletteCount);
        for (size_t i = 0; i < paletteCount; ++i)
        {
            RGBQUAD entry = frame.palette[i];
            entry.rgbReserved = 0;
            bmiPtr->bmiColors[i] = entry;
        }
    }
    else
    {
        bmi.bmiHeader = frame.bmi;
        bmiPtr = &bmi;
    }

    const bool realizePalette = useIndexed && frame.paletteHandle;
    PaletteSelector paletteScope(dc, frame.paletteHandle, realizePalette);

    const int destX = stretchWidthSigned >= 0 ? imageRect.left : imageRect.right - 1;
    const int destY = stretchHeightSigned >= 0 ? imageRect.top : imageRect.bottom - 1;
    const int destWidth = stretchWidthSigned >= 0 ? static_cast<int>(stretchWidthAbs)
                                                  : -static_cast<int>(stretchWidthAbs);
    const int destHeight = stretchHeightSigned >= 0 ? static_cast<int>(stretchHeightAbs)
                                                    : -static_cast<int>(stretchHeightAbs);

    const UINT targetWidth = static_cast<UINT>(stretchWidthAbs);
    const UINT targetHeight = static_cast<UINT>(stretchHeightAbs);
    const bool requiresScaling = (!useIndexed && (frame.width != targetWidth || frame.height != targetHeight));

    BITMAPINFO scaledBmi{};
    const BYTE* stretchSource = useIndexed ? frame.indexedPixels.data() : frame.pixels.data();
    UINT sourceWidthForStretch = frame.width;
    UINT sourceHeightForStretch = frame.height;

    HBITMAP blendBitmap = frame.hbitmap;
    UINT sourceWidthForBlend = frame.width;
    UINT sourceHeightForBlend = frame.height;

    if (!useIndexed && requiresScaling)
    {
        if (SUCCEEDED(EnsureScaledBitmap(handle, frame, targetWidth, targetHeight)))
        {
            if (frame.scaledBitmap)
            {
                blendBitmap = frame.scaledBitmap;
                sourceWidthForBlend = frame.scaledWidth;
                sourceHeightForBlend = frame.scaledHeight;
            }
            if (!frame.scaledPixels.empty())
            {
                stretchSource = frame.scaledPixels.data();
                scaledBmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                scaledBmi.bmiHeader.biWidth = static_cast<LONG>(frame.scaledWidth);
                scaledBmi.bmiHeader.biHeight = -static_cast<LONG>(frame.scaledHeight);
                scaledBmi.bmiHeader.biPlanes = 1;
                scaledBmi.bmiHeader.biBitCount = 32;
                scaledBmi.bmiHeader.biCompression = BI_RGB;
                scaledBmi.bmiHeader.biSizeImage = frame.scaledPixels.size() > std::numeric_limits<DWORD>::max()
                                                       ? 0
                                                       : static_cast<DWORD>(frame.scaledPixels.size());
                scaledBmi.bmiHeader.biXPelsPerMeter = frame.bmi.biXPelsPerMeter;
                scaledBmi.bmiHeader.biYPelsPerMeter = frame.bmi.biYPelsPerMeter;
                bmiPtr = &scaledBmi;
                sourceWidthForStretch = frame.scaledWidth;
                sourceHeightForStretch = frame.scaledHeight;
            }
        }
    }

    int result = GDI_ERROR;
    const bool canAlphaBlend = frame.hasTransparency && blendBitmap && !useIndexed && destWidth >= 0 && destHeight >= 0;
    if (canAlphaBlend)
    {
        HDC sourceDc = CreateCompatibleDC(dc);
        if (!sourceDc)
        {
            result = GDI_ERROR;
        }
        else
        {
            HGDIOBJ oldBitmap = SelectObject(sourceDc, blendBitmap);
            BLENDFUNCTION blend{};
            blend.BlendOp = AC_SRC_OVER;
            blend.BlendFlags = 0;
            blend.SourceConstantAlpha = 255;
            blend.AlphaFormat = AC_SRC_ALPHA;
            const BOOL blendResult = GdiAlphaBlend(dc, destX, destY, destWidth, destHeight, sourceDc, 0, 0,
                                                   static_cast<int>(sourceWidthForBlend),
                                                   static_cast<int>(sourceHeightForBlend), blend);
            SelectObject(sourceDc, oldBitmap);
            DeleteDC(sourceDc);
            result = blendResult ? 0 : GDI_ERROR;
        }
    }

    if (!canAlphaBlend || result == GDI_ERROR)
    {
        if (!stretchSource)
        {
            return PVC_INVALID_HANDLE;
        }

        result = StretchDIBits(dc, destX, destY, destWidth, destHeight, 0, 0, sourceWidthForStretch,
                               sourceHeightForStretch, stretchSource, bmiPtr, DIB_RGB_COLORS, SRCCOPY);
    }

    if (previousMode > 0)
    {
        SetStretchBltMode(dc, previousMode);
    }
    if (savedState > 0)
    {
        RestoreDC(dc, savedState);
    }
    else if (resetClip)
    {
        SelectClipRgn(dc, nullptr);
    }
    if (result == GDI_ERROR)
    {
        return PVC_GDI_ERROR;
    }
    return PVC_OK;
}

PVCODE CreateSequenceNodes(ImageHandle& handle, LPPVImageSequence* seq)
{
    if (!seq)
    {
        return PVC_INVALID_HANDLE;
    }
    *seq = nullptr;
    LPPVImageSequence head = nullptr;
    LPPVImageSequence* tail = seq;
    for (size_t i = 0; i < handle.frames.size(); ++i)
    {
        FrameData& frame = handle.frames[i];
        HRESULT hr = DecodeFrame(handle, i);
        if (FAILED(hr))
        {
            return HResultToPvCode(hr);
        }
        auto node = std::make_unique<PVImageSequence>();
        node->pNext = nullptr;
        node->Rect = frame.rect;
        node->Delay = frame.delayMs;
        node->DisposalMethod = frame.disposal;
        node->ImgHandle = nullptr;
        node->TransparentHandle = nullptr;
        HBITMAP subFrame = nullptr;
        HBITMAP subMask = nullptr;
        hr = CreateSequenceBitmaps(frame, frame.rect, subFrame, subMask);
        if (FAILED(hr))
        {
            if (subFrame)
            {
                DeleteObject(subFrame);
            }
            if (subMask)
            {
                DeleteObject(subMask);
            }
            return HResultToPvCode(hr);
        }
        node->ImgHandle = subFrame;
        node->TransparentHandle = subMask;
        *tail = node.release();
        tail = &((*tail)->pNext);
    }
    *tail = nullptr;
    return PVC_OK;
}

PVCODE SaveFrame(ImageHandle& handle, int imageIndex, const wchar_t* path, const GuidMapping& mapping,
                 LPPVSaveImageInfo info, IStream* output = nullptr)
{
    if (handle.frames.empty())
    {
        return PVC_INVALID_HANDLE;
    }

    ClearCustomErrorText(PVC_READING_ERROR);
    ClearCustomErrorText(PVC_WRITING_ERROR);
    ClearCustomErrorText(PVC_EXCEPTION);

    const size_t normalizedIndex = NormalizeFrameIndex(handle, imageIndex, 0);
    FrameData& frame = handle.frames[normalizedIndex];

    auto recordFailure = [&](HRESULT failureHr, const char* stage) -> PVCODE {
        const PVCODE code = HResultToPvCode(failureHr);
        RecordDetailedError(code, failureHr, stage);
        return code;
    };

    HRESULT hr = DecodeFrame(handle, normalizedIndex);
    if (FAILED(hr))
    {
        return recordFailure(hr, "DecodeFrame");
    }

    Microsoft::WRL::ComPtr<IWICBitmapEncoder> encoder;
    hr = handle.backend->Factory()->CreateEncoder(mapping.container, nullptr, &encoder);
    if (FAILED(hr))
    {
        return recordFailure(hr, "CreateEncoder");
    }

    Microsoft::WRL::ComPtr<IStream> stream = output;
    if (!stream)
    {
        Microsoft::WRL::ComPtr<IWICStream> fileStream;
        hr = handle.backend->Factory()->CreateStream(&fileStream);
        if (FAILED(hr))
            return recordFailure(hr, "CreateStream");
        hr = fileStream->InitializeFromFilename(path, GENERIC_WRITE);
        if (FAILED(hr))
            return recordFailure(hr, "InitializeFromFilename");
        stream = fileStream;
    }

    hr = encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache);
    if (FAILED(hr))
    {
        return recordFailure(hr, "Encoder::Initialize");
    }

    UINT processedWidth = frame.width;
    UINT processedHeight = frame.height;
    UINT processedStride = frame.stride;
    const BYTE* pixelData = frame.pixels.data();
    std::vector<BYTE> workingPixels;

    const DWORD flags = info ? info->Flags : 0;

    if (info && info->CropWidth != 0 && info->CropHeight != 0)
    {
        if (info->CropLeft >= processedWidth || info->CropTop >= processedHeight)
        {
            return PVC_UNSUP_OUT_PARAMS;
        }

        const UINT maxCropWidth = processedWidth - info->CropLeft;
        const UINT maxCropHeight = processedHeight - info->CropTop;
        const UINT cropWidth = std::min<UINT>(static_cast<UINT>(info->CropWidth), maxCropWidth);
        const UINT cropHeight = std::min<UINT>(static_cast<UINT>(info->CropHeight), maxCropHeight);
        if (cropWidth == 0 || cropHeight == 0)
        {
            return PVC_UNSUP_OUT_PARAMS;
        }

        std::vector<BYTE> cropped;
        const size_t rowBytes = static_cast<size_t>(cropWidth) * kBytesPerPixel;
        const size_t totalBytes = rowBytes * cropHeight;
        try
        {
            cropped.resize(totalBytes);
        }
        catch (const std::bad_alloc&)
        {
            return PVC_OUT_OF_MEMORY;
        }

        for (UINT y = 0; y < cropHeight; ++y)
        {
            const BYTE* src = pixelData + (static_cast<size_t>(info->CropTop + y) * processedStride) +
                              static_cast<size_t>(info->CropLeft) * kBytesPerPixel;
            BYTE* dst = cropped.data() + static_cast<size_t>(y) * rowBytes;
            memcpy(dst, src, rowBytes);
        }

        workingPixels.swap(cropped);
        pixelData = workingPixels.data();
        processedWidth = cropWidth;
        processedHeight = cropHeight;
        processedStride = cropWidth * kBytesPerPixel;
    }

    auto ensureMutablePixels = [&]() -> BYTE* {
        if (workingPixels.empty())
        {
            const size_t totalBytes = static_cast<size_t>(processedStride) * processedHeight;
            try
            {
                workingPixels.assign(pixelData, pixelData + totalBytes);
            }
            catch (const std::bad_alloc&)
            {
                return nullptr;
            }
            pixelData = workingPixels.data();
        }
        return workingPixels.data();
    };

    if (flags & PVSF_ROTATE90)
    {
        const UINT newWidth = processedHeight;
        const UINT newHeight = processedWidth;
        std::vector<BYTE> rotated;
        const size_t totalBytes = static_cast<size_t>(newWidth) * newHeight * kBytesPerPixel;
        try
        {
            rotated.resize(totalBytes);
        }
        catch (const std::bad_alloc&)
        {
            return PVC_OUT_OF_MEMORY;
        }

        for (UINT y = 0; y < processedHeight; ++y)
        {
            for (UINT x = 0; x < processedWidth; ++x)
            {
                const BYTE* src = pixelData + static_cast<size_t>(y) * processedStride +
                                  static_cast<size_t>(x) * kBytesPerPixel;
                const UINT dstX = newWidth - 1 - y;
                const UINT dstY = x;
                BYTE* dst = rotated.data() +
                            (static_cast<size_t>(dstY) * newWidth + dstX) * kBytesPerPixel;
                memcpy(dst, src, kBytesPerPixel);
            }
        }

        workingPixels.swap(rotated);
        pixelData = workingPixels.data();
        processedWidth = newWidth;
        processedHeight = newHeight;
        processedStride = newWidth * kBytesPerPixel;
    }

    if (flags & PVSF_FLIP_VERT)
    {
        BYTE* mutablePixels = ensureMutablePixels();
        if (!mutablePixels)
        {
            return PVC_OUT_OF_MEMORY;
        }

        const size_t rowBytes = static_cast<size_t>(processedWidth) * kBytesPerPixel;
        for (UINT y = 0; y < processedHeight / 2; ++y)
        {
            BYTE* top = mutablePixels + static_cast<size_t>(y) * processedStride;
            BYTE* bottom = mutablePixels + static_cast<size_t>(processedHeight - 1 - y) * processedStride;
            for (size_t i = 0; i < rowBytes; ++i)
            {
                std::swap(top[i], bottom[i]);
            }
        }
    }

    if (flags & PVSF_FLIP_HOR)
    {
        BYTE* mutablePixels = ensureMutablePixels();
        if (!mutablePixels)
        {
            return PVC_OUT_OF_MEMORY;
        }

        for (UINT y = 0; y < processedHeight; ++y)
        {
            BYTE* row = mutablePixels + static_cast<size_t>(y) * processedStride;
            for (UINT x = 0; x < processedWidth / 2; ++x)
            {
                BYTE* left = row + static_cast<size_t>(x) * kBytesPerPixel;
                BYTE* right = row + static_cast<size_t>(processedWidth - 1 - x) * kBytesPerPixel;
                for (UINT c = 0; c < kBytesPerPixel; ++c)
                {
                    std::swap(left[c], right[c]);
                }
            }
        }
    }

    if (flags & PVSF_INVERT)
    {
        BYTE* mutablePixels = ensureMutablePixels();
        if (!mutablePixels)
        {
            return PVC_OUT_OF_MEMORY;
        }

        const size_t pixelCount = static_cast<size_t>(processedWidth) * processedHeight;
        for (size_t i = 0; i < pixelCount; ++i)
        {
            BYTE* pixel = mutablePixels + i * kBytesPerPixel;
            pixel[0] = static_cast<BYTE>(0xFFu - pixel[0]);
            pixel[1] = static_cast<BYTE>(0xFFu - pixel[1]);
            pixel[2] = static_cast<BYTE>(0xFFu - pixel[2]);
        }
    }

    UINT targetWidth = processedWidth;
    UINT targetHeight = processedHeight;
    if (info && info->Width != 0 && info->Height != 0)
    {
        targetWidth = info->Width;
        targetHeight = info->Height;
    }

    const auto selectionOpt = DeterminePixelFormat(mapping, info);
    if (!selectionOpt)
    {
        return PVC_UNSUP_OUT_PARAMS;
    }
    const PixelFormatSelection& selection = *selectionOpt;
    const std::wstring comment = ExtractComment(info);
    const bool useUniformPalette = info && (info->Flags & PVSF_UNIFORM_PALETTE) != 0;

    std::vector<WICColor> paletteColors;
    Microsoft::WRL::ComPtr<IWICPalette> palette;
    Microsoft::WRL::ComPtr<IWICBitmapSource> quantizedPaletteSource;
    std::optional<BYTE> gifTransparencyIndex;
    bool gifTransparencyEnabled = false;
    const WICBitmapDitherType paletteDither =
        useUniformPalette ? WICBitmapDitherTypeNone : WICBitmapDitherTypeErrorDiffusion;

    PropertyBagWriter bagWriter;
    bool hasGifInterlaceFlag = false;
    bool gifInterlaceFlag = false;
    if (info)
    {
        if (mapping.container == GUID_ContainerFormatJpeg)
        {
            const float quality = ClampQualityToFactor(info->Misc.JPEG.Quality);
            if (quality > 0.0f)
            {
                bagWriter.AddFloat(L"ImageQuality", quality);
            }
            if (const auto subsampling = MapSubsamplingToWic(info->Misc.JPEG.SubSampling))
            {
                bagWriter.AddUInt8(L"JpegYCrCbSubsampling", *subsampling);
            }
        }
        else if (mapping.container == GUID_ContainerFormatGif)
        {
            hasGifInterlaceFlag = true;
            gifInterlaceFlag = (info->Flags & PVSF_INTERLACE) != 0;
        }
        else if (mapping.container == GUID_ContainerFormatTiff)
        {
            if (info->Compression == PVCS_JPEG_HUFFMAN)
            {
                const float quality = ClampQualityToFactor(info->Misc.TIFF.JPEGQuality);
                if (quality > 0.0f)
                {
                    bagWriter.AddFloat(L"ImageQuality", quality);
                }
                if (const auto subsampling = MapSubsamplingToWic(info->Misc.TIFF.JPEGSubSampling))
                {
                    bagWriter.AddUInt8(L"JpegYCrCbSubsampling", *subsampling);
                }
            }

            const std::optional<BYTE> compressionOption = MapTiffCompression(info->Compression);
            if (!compressionOption.has_value() && info->Compression != PVCS_DEFAULT)
            {
                return PVC_UNSUP_OUT_PARAMS;
            }
            if (compressionOption.has_value())
            {
                bagWriter.AddUInt8(L"TiffCompressionMethod", compressionOption.value());
            }
        }

    }

    const size_t processedBufferSize = static_cast<size_t>(processedStride) * processedHeight;
    if (processedBufferSize > std::numeric_limits<UINT>::max())
    {
        return PVC_OUT_OF_MEMORY;
    }

    Microsoft::WRL::ComPtr<IWICBitmap> bitmap;
    hr = handle.backend->Factory()->CreateBitmapFromMemory(
        processedWidth, processedHeight, GUID_WICPixelFormat32bppBGRA, processedStride,
        static_cast<UINT>(processedBufferSize), const_cast<BYTE*>(pixelData), &bitmap);
    if (FAILED(hr))
    {
        return recordFailure(hr, "CreateBitmapFromMemory");
    }

    Microsoft::WRL::ComPtr<IWICBitmapSource> source;
    hr = bitmap.As(&source);
    if (FAILED(hr))
    {
        return recordFailure(hr, "Bitmap::AsBitmapSource");
    }

    if ((targetWidth != processedWidth || targetHeight != processedHeight) && source)
    {
        Microsoft::WRL::ComPtr<IWICBitmapScaler> scaler;
        hr = handle.backend->Factory()->CreateBitmapScaler(&scaler);
        if (FAILED(hr))
        {
            return recordFailure(hr, "CreateBitmapScaler");
        }

        hr = scaler->Initialize(source.Get(), targetWidth, targetHeight, WICBitmapInterpolationModeFant);
        if (FAILED(hr))
        {
            return recordFailure(hr, "Scaler::Initialize");
        }

        Microsoft::WRL::ComPtr<IWICBitmapSource> scaledSource;
        hr = scaler.As(&scaledSource);
        if (FAILED(hr))
        {
            return recordFailure(hr, "Scaler::AsBitmapSource");
        }
        source = scaledSource;
    }

    if (selection.isIndexed)
    {
        hr = handle.backend->Factory()->CreatePalette(&palette);
        if (FAILED(hr))
        {
            return recordFailure(hr, "CreatePalette");
        }

        UINT desiredEntries = selection.paletteEntries > 0 ? selection.paletteEntries : 256;
        const char* paletteStage = nullptr;
        if (useUniformPalette)
        {
            hr = palette->InitializePredefined(WICBitmapPaletteTypeFixedWebPalette, FALSE);
            paletteStage = "Palette::InitializePredefined";
        }
        else
        {
            hr = palette->InitializeFromBitmap(source.Get(), desiredEntries, FALSE);
            paletteStage = "Palette::InitializeFromBitmap";
        }
        if (FAILED(hr))
        {
            return recordFailure(hr, paletteStage ? paletteStage : "Palette::Initialize");
        }

        UINT paletteCount = 0;
        hr = palette->GetColorCount(&paletteCount);
        if (FAILED(hr))
        {
            return recordFailure(hr, "Palette::GetColorCount");
        }

        std::vector<WICColor> colors(paletteCount);
        if (paletteCount > 0)
        {
            UINT actual = paletteCount;
            hr = palette->GetColors(paletteCount, colors.data(), &actual);
            if (FAILED(hr))
            {
                return recordFailure(hr, "Palette::GetColors");
            }
            colors.resize(actual);
        }

        const UINT requiredEntries = selection.paletteEntries > 0 ? selection.paletteEntries : static_cast<UINT>(colors.size());
        if (requiredEntries > 0)
        {
            if (colors.empty())
            {
                colors.resize(requiredEntries, 0);
            }
            if (colors.size() < requiredEntries)
            {
                const WICColor fill = colors.empty() ? 0 : colors.back();
                colors.resize(requiredEntries, fill);
            }
            else if (colors.size() > requiredEntries)
            {
                colors.resize(requiredEntries);
            }
        }

        if (mapping.container == GUID_ContainerFormatGif)
        {
            gifTransparencyIndex = DetermineGifTransparency(info, colors, source.Get());
            gifTransparencyEnabled = gifTransparencyIndex.has_value();
            for (size_t i = 0; i < colors.size(); ++i)
            {
                const bool isTransparent = gifTransparencyEnabled && i == gifTransparencyIndex.value();
                const WICColor rgb = colors[i] & 0x00FFFFFFu;
                colors[i] = rgb | (isTransparent ? 0x00000000u : 0xFF000000u);
            }
        }
        else if (selection.isGray && requiredEntries == 2 && colors.size() >= 2)
        {
            colors[0] = 0xFF000000u;
            colors[1] = 0xFFFFFFFFu;
        }

        if (!colors.empty())
        {
            hr = palette->InitializeCustom(colors.data(), static_cast<UINT>(colors.size()));
            if (FAILED(hr))
            {
                return recordFailure(hr, "Palette::InitializeCustom");
            }
        }
        paletteColors = std::move(colors);

        Microsoft::WRL::ComPtr<IWICFormatConverter> paletteQuantizer;
        hr = handle.backend->Factory()->CreateFormatConverter(&paletteQuantizer);
        if (FAILED(hr))
        {
            return recordFailure(hr, "CreateFormatConverter (palette quantize)");
        }

        const WICBitmapPaletteType quantizePaletteType =
            useUniformPalette ? WICBitmapPaletteTypeFixedWebPalette : WICBitmapPaletteTypeCustom;
        hr = paletteQuantizer->Initialize(source.Get(), selection.pixelFormat, paletteDither, palette.Get(), 0.0,
                                          quantizePaletteType);
        if (FAILED(hr))
        {
            return recordFailure(hr, "FormatConverter::Initialize (palette quantize)");
        }

        hr = paletteQuantizer.As(&quantizedPaletteSource);
        if (FAILED(hr))
        {
            return recordFailure(hr, "FormatConverter::As (palette quantize)");
        }
    }

    Microsoft::WRL::ComPtr<IWICMetadataQueryWriter> encoderMetadataWriter;
    if (mapping.container == GUID_ContainerFormatGif)
    {
        if (FAILED(encoder->GetMetadataQueryWriter(&encoderMetadataWriter)))
        {
            encoderMetadataWriter.Reset();
        }
    }

    if (mapping.container == GUID_ContainerFormatGif && palette)
    {
        // The GIF encoder expects its global palette to be registered before any frames are
        // negotiated so that the encoder advertises an indexed pixel format compatible with the
        // chosen palette. Register it now, before creating the frame, to keep subsequent
        // WritePixels calls from failing with WRONGSTATE.
        hr = encoder->SetPalette(palette.Get());
        if (FAILED(hr))
        {
            return recordFailure(hr, "Encoder::SetPalette");
        }
    }

    Microsoft::WRL::ComPtr<IWICBitmapFrameEncode> frameEncode;
    Microsoft::WRL::ComPtr<IPropertyBag2> bag;
    hr = encoder->CreateNewFrame(&frameEncode, &bag);
    if (FAILED(hr))
    {
        return recordFailure(hr, "Encoder::CreateNewFrame");
    }

    hr = bagWriter.Write(bag.Get());
    if (FAILED(hr))
    {
        return recordFailure(hr, "PropertyBagWriter::Write");
    }

    hr = frameEncode->Initialize(bag.Get());
    if (FAILED(hr))
    {
        return recordFailure(hr, "FrameEncode::Initialize");
    }

    hr = frameEncode->SetSize(targetWidth, targetHeight);
    if (FAILED(hr))
    {
        return recordFailure(hr, "FrameEncode::SetSize");
    }

    GUID pixelFormat = selection.pixelFormat;
    hr = frameEncode->SetPixelFormat(&pixelFormat);
    if (FAILED(hr))
    {
        return recordFailure(hr, "FrameEncode::SetPixelFormat");
    }
    const bool encoderIsIndexed = MapPixelFormatToColors(pixelFormat) > 0;

    UINT bitsPerPixel = 0;
    {
        Microsoft::WRL::ComPtr<IWICComponentInfo> componentInfo;
        hr = handle.backend->Factory()->CreateComponentInfo(pixelFormat, &componentInfo);
        if (FAILED(hr))
        {
            return recordFailure(hr, "CreateComponentInfo");
        }
        Microsoft::WRL::ComPtr<IWICPixelFormatInfo> pixelInfo;
        hr = componentInfo.As(&pixelInfo);
        if (FAILED(hr))
        {
            return recordFailure(hr, "ComponentInfo::AsPixelFormatInfo");
        }
        hr = pixelInfo->GetBitsPerPixel(&bitsPerPixel);
        if (FAILED(hr))
        {
            return recordFailure(hr, "PixelFormatInfo::GetBitsPerPixel");
        }
    }

    if (bitsPerPixel == 0)
    {
        return PVC_UNSUP_OUT_PARAMS;
    }
    const ULONGLONG bitsPerRow = static_cast<ULONGLONG>(targetWidth) * bitsPerPixel;
    const ULONGLONG stride64 = (bitsPerRow + 7ull) / 8ull;
    if (stride64 > static_cast<ULONGLONG>(std::numeric_limits<UINT>::max()))
    {
        return PVC_OUT_OF_MEMORY;
    }
    const UINT encodedStride = static_cast<UINT>(stride64);

    Microsoft::WRL::ComPtr<IWICBitmapSource> baseSource =
        (selection.isIndexed && quantizedPaletteSource) ? quantizedPaletteSource : source;
    Microsoft::WRL::ComPtr<IWICBitmapSource> frameSource = baseSource;
    Microsoft::WRL::ComPtr<IWICPalette> framePalette = palette;

    if (encoderIsIndexed)
    {
        UINT encoderPaletteEntries = MapPixelFormatToColors(pixelFormat);
        if (!framePalette)
        {
            hr = handle.backend->Factory()->CreatePalette(&framePalette);
            if (FAILED(hr))
            {
                return recordFailure(hr, "CreatePaletteForFrame");
            }
        }

        if (encoderPaletteEntries > 0)
        {
            if (paletteColors.empty())
            {
                UINT paletteCount = 0;
                hr = framePalette->GetColorCount(&paletteCount);
                if (FAILED(hr))
                {
                    return recordFailure(hr, "FramePalette::GetColorCount");
                }
                if (paletteCount > 0)
                {
                    paletteColors.resize(paletteCount);
                    UINT actual = paletteCount;
                    hr = framePalette->GetColors(paletteCount, paletteColors.data(), &actual);
                    if (FAILED(hr))
                    {
                        return recordFailure(hr, "FramePalette::GetColors");
                    }
                    paletteColors.resize(actual);
                }
            }

            if (paletteColors.empty())
            {
                paletteColors.resize(encoderPaletteEntries, 0);
            }
            if (paletteColors.size() < encoderPaletteEntries)
            {
                const WICColor fill = paletteColors.empty() ? 0 : paletteColors.back();
                paletteColors.resize(encoderPaletteEntries, fill);
            }
            else if (paletteColors.size() > encoderPaletteEntries)
            {
                paletteColors.resize(encoderPaletteEntries);
            }

            if (gifTransparencyIndex.has_value())
            {
                if (paletteColors.empty())
                {
                    gifTransparencyIndex.reset();
                }
                else if (gifTransparencyIndex.value() >= paletteColors.size())
                {
                    const BYTE newIndex = static_cast<BYTE>(paletteColors.size() - 1);
                    gifTransparencyIndex = newIndex;
                    paletteColors[newIndex] &= 0x00FFFFFFu;
                }
            }

            if (!paletteColors.empty())
            {
                hr = framePalette->InitializeCustom(paletteColors.data(), static_cast<UINT>(paletteColors.size()));
                if (FAILED(hr))
                {
                    return recordFailure(hr, "FramePalette::InitializeCustom");
                }
            }
        }

        if (framePalette && mapping.container == GUID_ContainerFormatGif)
        {
            // The GIF encoder caches the palette when SetPalette is called. Re-register the palette
            // after aligning it with the negotiated pixel format so the encoder sees the final colors.
            hr = encoder->SetPalette(framePalette.Get());
            if (FAILED(hr))
            {
                return recordFailure(hr, "Encoder::SetFramePalette");
            }
        }

        Microsoft::WRL::ComPtr<IWICFormatConverter> converter;
        hr = handle.backend->Factory()->CreateFormatConverter(&converter);
        if (FAILED(hr))
        {
            return recordFailure(hr, "CreateFormatConverter (indexed)");
        }

        const WICBitmapPaletteType paletteType =
            useUniformPalette ? WICBitmapPaletteTypeFixedWebPalette : WICBitmapPaletteTypeCustom;
        hr = converter->Initialize(baseSource.Get(), pixelFormat, paletteDither, framePalette.Get(), 0.0, paletteType);
        if (FAILED(hr))
        {
            return recordFailure(hr, "FormatConverter::Initialize (indexed)");
        }

        hr = converter.As(&frameSource);
        if (FAILED(hr))
        {
            return recordFailure(hr, "FormatConverter::As (indexed)");
        }
    }
    else
    {
        framePalette.Reset();

        WICPixelFormatGUID baseFormat{};
        hr = baseSource->GetPixelFormat(&baseFormat);
        if (FAILED(hr))
        {
            return recordFailure(hr, "BaseSource::GetPixelFormat");
        }

        if (IsEqualGUID(baseFormat, pixelFormat))
        {
            frameSource = baseSource;
        }
        else
        {
            Microsoft::WRL::ComPtr<IWICFormatConverter> converter;
            hr = handle.backend->Factory()->CreateFormatConverter(&converter);
            if (FAILED(hr))
            {
                return recordFailure(hr, "CreateFormatConverter (non-indexed)");
            }

            const bool encoderIsGray = (pixelFormat == GUID_WICPixelFormat8bppGray);
            const WICBitmapPaletteType paletteType =
                encoderIsGray ? WICBitmapPaletteTypeFixedGray256 : WICBitmapPaletteTypeCustom;
            IWICPalette* conversionPalette = nullptr;
            if (selection.isIndexed && palette)
            {
                conversionPalette = palette.Get();
            }
            if (IsEqualGUID(pixelFormat, GUID_WICPixelFormat32bppCMYK))
            {
                frameSource.Reset();
                hr = ConvertBgraSourceToCmyk(handle.backend->Factory(), baseSource.Get(),
                                             frameSource.ReleaseAndGetAddressOf());
                if (FAILED(hr))
                {
                    return recordFailure(hr, "ConvertBgraSourceToCmyk");
                }
            }
            else
            {
                hr = converter->Initialize(baseSource.Get(), pixelFormat, WICBitmapDitherTypeNone, conversionPalette, 0.0,
                                          paletteType);
                if (FAILED(hr))
                {
                    return recordFailure(hr, "FormatConverter::Initialize (non-indexed)");
                }

                hr = converter.As(&frameSource);
                if (FAILED(hr))
                {
                    return recordFailure(hr, "FormatConverter::As (non-indexed)");
                }
            }
        }
    }

    gifTransparencyEnabled = gifTransparencyIndex.has_value();

    if (encoderIsIndexed && framePalette)
    {
        hr = frameEncode->SetPalette(framePalette.Get());
        if (FAILED(hr))
        {
            return recordFailure(hr, "FrameEncode::SetPalette");
        }
    }

    double sourceDpiX = frame.detachedDpiX;
    double sourceDpiY = frame.detachedDpiY;
    if (frame.frame)
    {
        frame.frame->GetResolution(&sourceDpiX, &sourceDpiY);
    }

    const DWORD requestedDpiX = info ? info->HorDPI : 0;
    const DWORD requestedDpiY = info ? info->VerDPI : 0;
    const double dpiX = ResolveDpiValue(requestedDpiX, sourceDpiX, 96.0);
    const double dpiY = ResolveDpiValue(requestedDpiY, sourceDpiY, 96.0);

    hr = frameEncode->SetResolution(dpiX, dpiY);
    if (FAILED(hr))
    {
#if defined(WINCODEC_ERR_UNSUPPORTEDOPERATION)
        if (hr != WINCODEC_ERR_UNSUPPORTEDOPERATION)
        {
            return recordFailure(hr, "FrameEncode::SetResolution");
        }
        // Some encoders (e.g., GIF, ICO) do not support DPI metadata. In that
        // case, leave the encoder's default resolution untouched.
#else
        return recordFailure(hr, "FrameEncode::SetResolution");
#endif
    }

    Microsoft::WRL::ComPtr<IWICMetadataQueryWriter> metadataWriter;
    if (FAILED(frameEncode->GetMetadataQueryWriter(&metadataWriter)))
    {
        metadataWriter.Reset();
    }
    if (metadataWriter)
    {
        HRESULT metaHr = ApplyCommentMetadata(mapping.container, metadataWriter.Get(), comment);
        if (FAILED(metaHr))
        {
            return recordFailure(metaHr, "ApplyCommentMetadata");
        }

        if (mapping.container == GUID_ContainerFormatGif)
        {
            Microsoft::WRL::ComPtr<IWICMetadataQueryWriter> gifMetadataWriter = encoderMetadataWriter;
            if (!gifMetadataWriter)
            {
                gifMetadataWriter = metadataWriter;
            }

            if (info)
            {
                if (gifMetadataWriter)
                {
                    if (gifMetadataWriter.Get() == encoderMetadataWriter.Get())
                    {
                        const UINT gifMaxDimension = static_cast<UINT>(std::numeric_limits<USHORT>::max());
                        if (targetWidth > gifMaxDimension || targetHeight > gifMaxDimension)
                        {
                            return recordFailure(WINCODEC_ERR_INVALIDPARAMETER, "GIF Logical Screen too large");
                        }

                        PROPVARIANT prop;
                        PropVariantInit(&prop);
                        prop.vt = VT_UI2;
                        prop.uiVal = static_cast<USHORT>(targetWidth);
                        metaHr = gifMetadataWriter->SetMetadataByName(L"/logscrdesc/Width", &prop);
                        PropVariantClear(&prop);
                        if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED &&
                            metaHr != WINCODEC_ERR_PROPERTYNOTFOUND)
                        {
                            return recordFailure(metaHr, "Set GIF LogicalScreenWidth");
                        }

                        PropVariantInit(&prop);
                        prop.vt = VT_UI2;
                        prop.uiVal = static_cast<USHORT>(targetHeight);
                        metaHr = gifMetadataWriter->SetMetadataByName(L"/logscrdesc/Height", &prop);
                        PropVariantClear(&prop);
                        if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED &&
                            metaHr != WINCODEC_ERR_PROPERTYNOTFOUND)
                        {
                            return recordFailure(metaHr, "Set GIF LogicalScreenHeight");
                        }
                    }

                    PROPVARIANT prop;
                    PropVariantInit(&prop);
                    prop.vt = VT_UI1 | VT_VECTOR;
                    prop.caub.cElems = 3;
                    prop.caub.pElems =
                        static_cast<BYTE*>(CoTaskMemAlloc(prop.caub.cElems * sizeof(BYTE)));
                    if (prop.caub.pElems)
                    {
                        const char* version = (info->Flags & PVSF_GIF89) != 0 ? "89a" : "87a";
                        memcpy(prop.caub.pElems, version, prop.caub.cElems);
                        metaHr = gifMetadataWriter->SetMetadataByName(L"/logscrdesc/Version", &prop);
                    }
                    else
                    {
                        metaHr = E_OUTOFMEMORY;
                    }
                    PropVariantClear(&prop);
                    if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED &&
                        metaHr != WINCODEC_ERR_PROPERTYNOTFOUND && metaHr != E_INVALIDARG &&
                        metaHr != HRESULT_FROM_WIN32(ERROR_INVALID_PARAMETER))
                    {
                        return recordFailure(metaHr, "Set GIF Version");
                    }
                }
            }

            if (hasGifInterlaceFlag)
            {
                PROPVARIANT prop;
                PropVariantInit(&prop);
                prop.vt = VT_BOOL;
                prop.boolVal = gifInterlaceFlag ? VARIANT_TRUE : VARIANT_FALSE;
                metaHr = metadataWriter->SetMetadataByName(L"/imgdesc/InterlaceFlag", &prop);
                PropVariantClear(&prop);
                if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED &&
                    metaHr != WINCODEC_ERR_PROPERTYNOTFOUND)
                {
                    return recordFailure(metaHr, "Set GIF InterlaceFlag");
                }
            }

            PROPVARIANT prop;
            PropVariantInit(&prop);
            prop.vt = VT_BOOL;
            prop.boolVal = gifTransparencyEnabled ? VARIANT_TRUE : VARIANT_FALSE;
            metaHr = metadataWriter->SetMetadataByName(L"/grctlext/TransparencyFlag", &prop);
            PropVariantClear(&prop);
            if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED && metaHr != WINCODEC_ERR_PROPERTYNOTFOUND)
            {
                return recordFailure(metaHr, "Set GIF TransparencyFlag");
            }

            if (gifTransparencyIndex.has_value())
            {
                PropVariantInit(&prop);
                prop.vt = VT_UI1;
                prop.bVal = static_cast<BYTE>(gifTransparencyIndex.value());
                metaHr = metadataWriter->SetMetadataByName(L"/grctlext/TransparentColorIndex", &prop);
                PropVariantClear(&prop);
                if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED && metaHr != WINCODEC_ERR_PROPERTYNOTFOUND)
                {
                    return recordFailure(metaHr, "Set GIF TransparentColorIndex");
                }
            }
        }

        if (mapping.container == GUID_ContainerFormatTiff && info)
        {
            UINT rowsPerStrip = 0;
            if ((info->Flags & PVSF_DO_NOT_STRIP) != 0)
            {
                rowsPerStrip = targetHeight;
            }
            else if (info->Misc.TIFF.StripSize != 0 && encodedStride != 0)
            {
                const ULONGLONG stripBytes = static_cast<ULONGLONG>(info->Misc.TIFF.StripSize) * 1024ull;
                if (stripBytes > 0)
                {
                    ULONGLONG rows = stripBytes / encodedStride;
                    if (rows == 0)
                    {
                        rows = 1;
                    }
                    if (rows > targetHeight)
                    {
                        rows = targetHeight;
                    }
                    rowsPerStrip = static_cast<UINT>(rows);
                }
            }
            if (rowsPerStrip > 0)
            {
                PROPVARIANT prop;
                PropVariantInit(&prop);
                prop.vt = VT_UI4;
                prop.ulVal = rowsPerStrip;
                metaHr = metadataWriter->SetMetadataByName(L"/ifd/{ushort=278}", &prop);
                PropVariantClear(&prop);
                if (FAILED(metaHr) && metaHr != WINCODEC_ERR_PROPERTYNOTSUPPORTED && metaHr != WINCODEC_ERR_PROPERTYNOTFOUND)
                {
                    return recordFailure(metaHr, "Set TIFF RowsPerStrip");
                }
            }
        }
    }

    hr = frameEncode->WriteSource(frameSource.Get(), nullptr);
    if (FAILED(hr))
    {
        return recordFailure(hr, "FrameEncode::WriteSource");
    }

    hr = frameEncode->Commit();
    if (FAILED(hr))
    {
        return recordFailure(hr, "FrameEncode::Commit");
    }
    hr = encoder->Commit();
    if (FAILED(hr))
    {
        return recordFailure(hr, "Encoder::Commit");
    }
    return PVC_OK;
}

// Keep the existing WIC encoder/resize path for legacy memory-output callers.
// Encoding completes in a seekable stream before callbacks receive any bytes.
static PVCODE SaveFrameToCallback(ImageHandle& handle, int imageIndex, const GuidMapping& mapping,
                                  LPPVSaveImageInfo info, TProgressProc progress, void* context)
{
    if (info == nullptr || info->WriteFunc == nullptr || info->SeekFunc == nullptr)
        return PVC_UNSUP_OUT_PARAMS;
    if (progress != nullptr && progress(0, context))
        return PVC_CANCELED;
    Microsoft::WRL::ComPtr<IStream> stream;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)))
        return PVC_OUT_OF_MEMORY;
    const PVCODE encoded = SaveFrame(handle, imageIndex, nullptr, mapping, info, stream.Get());
    if (encoded != PVC_OK)
        return encoded;
    STATSTG stat = {};
    if (FAILED(stream->Stat(&stat, STATFLAG_NONAME)) || stat.cbSize.QuadPart == 0 ||
        stat.cbSize.QuadPart > std::numeric_limits<DWORD>::max())
        return PVC_WRITING_ERROR;
    LARGE_INTEGER start = {};
    if (FAILED(stream->Seek(start, STREAM_SEEK_SET, nullptr)) || info->SeekFunc(context, 0, FILE_BEGIN) != 0)
        return PVC_WRITING_ERROR;
    try
    {
        std::vector<BYTE> buffer(64 * 1024);
        ULONGLONG written = 0;
        while (written < stat.cbSize.QuadPart)
        {
            if (progress != nullptr && progress(static_cast<int>(written * 100 / stat.cbSize.QuadPart), context))
                return PVC_CANCELED;
            const ULONG count = static_cast<ULONG>(std::min<ULONGLONG>(buffer.size(), stat.cbSize.QuadPart - written));
            ULONG read = 0;
            if (FAILED(stream->Read(buffer.data(), count, &read)) || read != count ||
                info->WriteFunc(context, buffer.data(), read) != read)
                return PVC_WRITING_ERROR;
            written += read;
        }
    }
    catch (const std::bad_alloc&)
    {
        return PVC_OUT_OF_MEMORY;
    }
    return progress != nullptr && progress(100, context) ? PVC_CANCELED : PVC_OK;
}

DWORD MapPixelFormatToColors(const GUID& guid)
{
    if (guid == GUID_WICPixelFormat1bppIndexed)
        return 2;
    if (guid == GUID_WICPixelFormat4bppIndexed)
        return 16;
    if (guid == GUID_WICPixelFormat8bppIndexed)
        return 256;
    return 0;
}

} // namespace

ScopedCoInit::ScopedCoInit()
    : m_hr(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))
    , m_needUninit(false)
{
    if (m_hr == RPC_E_CHANGED_MODE)
    {
        m_hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    }
    if (m_hr == S_OK || m_hr == S_FALSE)
    {
        m_needUninit = true;
    }
}

ScopedCoInit::~ScopedCoInit()
{
    if (m_needUninit)
    {
        CoUninitialize();
    }
}

Backend::Backend()
{
    if (!m_comScope.Succeeded())
    {
        return;
    }
    auto hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&m_factory));
    if (FAILED(hr))
    {
        m_factory.Reset();
    }
}

Backend& Backend::Instance()
{
    static Backend instance;
    return instance;
}

bool Backend::GetWicDecoderMasks(std::vector<std::string>& masks) const
{
    masks.clear();

    if (m_factory)
    {
        ComPtr<IEnumUnknown> enumerator;
        HRESULT hr = m_factory->CreateComponentEnumerator(WICDecoder, WICComponentEnumerateDefault,
                                                           enumerator.GetAddressOf());
        if (SUCCEEDED(hr) && enumerator)
        {
            for (;;)
            {
                ComPtr<IUnknown> component;
                ULONG fetched = 0;
                hr = enumerator->Next(1, component.GetAddressOf(), &fetched);
                if (hr != S_OK || fetched != 1)
                {
                    break;
                }

                ComPtr<IWICBitmapDecoderInfo> decoder;
                if (FAILED(component.As(&decoder)) || !decoder)
                {
                    continue;
                }

                UINT characters = 0;
                if (FAILED(decoder->GetFileExtensions(0, nullptr, &characters)) || characters == 0)
                {
                    continue;
                }

                std::vector<WCHAR> extensions(characters);
                if (FAILED(decoder->GetFileExtensions(characters, extensions.data(), &characters)))
                {
                    continue;
                }

                const std::wstring list(extensions.data());
                size_t begin = 0;
                while (begin < list.size())
                {
                    size_t end = list.find_first_of(L";,", begin);
                    if (end == std::wstring::npos)
                    {
                        end = list.size();
                    }

                    size_t first = begin;
                    while (first < end && (list[first] == L' ' || list[first] == L'\t'))
                    {
                        ++first;
                    }
                    size_t last = end;
                    while (last > first && (list[last - 1] == L' ' || list[last - 1] == L'\t'))
                    {
                        --last;
                    }

                    const size_t dot = list.find(L'.', first);
                    if (dot != std::wstring::npos && dot + 1 < last)
                    {
                        std::string extension;
                        bool valid = true;
                        for (size_t i = dot + 1; i < last; ++i)
                        {
                            const WCHAR character = list[i];
                            if ((character >= L'a' && character <= L'z') ||
                                (character >= L'A' && character <= L'Z') ||
                                (character >= L'0' && character <= L'9') ||
                                character == L'.' || character == L'_' || character == L'-')
                            {
                                extension.push_back(static_cast<char>(character >= L'A' && character <= L'Z'
                                                                          ? character - L'A' + L'a'
                                                                          : character));
                            }
                            else
                            {
                                valid = false;
                                break;
                            }
                        }
                        if (valid && !extension.empty())
                        {
                            masks.emplace_back("*." + extension);
                        }
                    }

                    begin = end + 1;
                }
            }
        }
    }

    std::sort(masks.begin(), masks.end());
    masks.erase(std::unique(masks.begin(), masks.end()), masks.end());
    return !masks.empty();
}

bool Backend::GetDecoderMasks(std::vector<std::string>& masks) const
{
    masks.clear();
    PictView::Native::GetDecoderMasks(masks);
    std::vector<std::string> wicMasks;
    GetWicDecoderMasks(wicMasks);
    masks.insert(masks.end(), wicMasks.begin(), wicMasks.end());
    EnumerateShellThumbnailMasks(masks);
    std::sort(masks.begin(), masks.end());
    masks.erase(std::unique(masks.begin(), masks.end()), masks.end());
    return !masks.empty();
}

bool HasExtensionMask(const std::wstring& path, const std::vector<std::string>& masks)
{
    const size_t slash = path.find_last_of(L"\\/");
    const size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos || (slash != std::wstring::npos && dot < slash))
        return false;
    std::string ext;
    for (size_t i = dot + 1; i < path.size(); ++i)
    {
        wchar_t ch = path[i];
        if (ch >= L'A' && ch <= L'Z') ch = static_cast<wchar_t>(ch - L'A' + L'a');
        if (ch > 127) return false;
        ext.push_back(static_cast<char>(ch));
    }

    // Native decoder masks use the same extension wildcard syntax as viewer
    // masks (for example *.psp*). Match the extension portion instead of
    // requiring an exact literal, otherwise registered native formats can
    // incorrectly fall through to WIC.
    const auto matches = [&ext](const std::string& mask) {
        if (mask.size() < 2 || mask[0] != '*' || mask[1] != '.')
            return false;
        const std::string pattern = mask.substr(2);
        size_t value = 0;
        size_t patternPos = 0;
        size_t starPos = std::string::npos;
        size_t starValue = 0;
        while (value < ext.size())
        {
            if (patternPos < pattern.size() &&
                (pattern[patternPos] == '?' ||
                 static_cast<char>(tolower(static_cast<unsigned char>(pattern[patternPos]))) == ext[value]))
            {
                ++patternPos;
                ++value;
            }
            else if (patternPos < pattern.size() && pattern[patternPos] == '*')
            {
                starPos = patternPos++;
                starValue = value;
            }
            else if (starPos != std::string::npos)
            {
                patternPos = starPos + 1;
                value = ++starValue;
            }
            else
            {
                return false;
            }
        }
        while (patternPos < pattern.size() && pattern[patternPos] == '*')
            ++patternPos;
        return patternPos == pattern.size();
    };
    return std::any_of(masks.begin(), masks.end(), matches);
}

bool Backend::Populate(CPVW32DLL& table)
{
    if (!m_factory)
    {
        return false;
    }

    table.PVOpenImageEx = &Backend::sPVOpenImageEx;
    table.PVCloseImage = &Backend::sPVCloseImage;
    table.PVReadImage2 = &Backend::sPVReadImage2;
    table.PVDrawImage = &Backend::sPVDrawImage;
    table.PVGetErrorText = &Backend::sPVGetErrorText;
    table.PVSetBkHandle = &Backend::sPVSetBkHandle;
    table.PVGetDLLVersion = &Backend::sPVGetDLLVersion;
    table.PVSetStretchParameters = &Backend::sPVSetStretchParameters;
    table.PVLoadFromClipboard = &Backend::sPVLoadFromClipboard;
    table.PVGetImageInfo = &Backend::sPVGetImageInfo;
    table.PVSetParam = &Backend::sPVSetParam;
    table.PVGetHandles2 = &Backend::sPVGetHandles2;
    table.PVSaveImage = &Backend::sPVSaveImage;
    table.PVChangeImage = &Backend::sPVChangeImage;
    table.PVIsOutCombSupported = &Backend::sPVIsOutCombSupported;
    table.PVReadImageSequence = &Backend::sPVReadImageSequence;
    table.PVCropImage = &Backend::sPVCropImage;
    table.GetRGBAtCursor = &Backend::sGetRGBAtCursor;
    table.CalculateHistogram = &Backend::sCalculateHistogram;
    table.CreateThumbnail = &Backend::sCreateThumbnail;
    table.SimplifyImageSequence = &Backend::sSimplifyImageSequence;
    table.HasInteractivePreview = &Backend::sHasInteractivePreview;
    table.ShowInteractivePreview = &Backend::sShowInteractivePreview;
    table.ResizeInteractivePreview = &Backend::sResizeInteractivePreview;
    table.Handle = nullptr;
    StringCchCopyA(table.Version, SizeOf(table.Version), "WIC 1.0");
    return true;
}

ImageHandle* Backend::FromHandle(LPPVHandle handle)
{
    return reinterpret_cast<ImageHandle*>(handle);
}

PVCODE WINAPI Backend::sPVOpenImageEx(LPPVHandle* Img, LPPVOpenImageExInfo pOpenExInfo, LPPVImageInfo pImgInfo, int size)
{
    if (!Img || !pOpenExInfo)
    {
        return PVC_INVALID_HANDLE;
    }
    *Img = nullptr;
    if (!(pOpenExInfo->Flags & PVOF_ATTACH_TO_HANDLE) && !pOpenExInfo->FileName)
    {
        return PVC_UNSUP_FILE_TYPE;
    }

    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }

    auto& backend = Backend::Instance();
    auto image = std::make_unique<ImageHandle>();
    image->backend = &backend;
    image->openFlags = pOpenExInfo->Flags;

    if (pOpenExInfo->Flags & PVOF_ATTACH_TO_HANDLE)
    {
        HBITMAP bitmap = reinterpret_cast<HBITMAP>(pOpenExInfo->Handle);
        if (!bitmap)
        {
            return PVC_INVALID_HANDLE;
        }

        FrameData frame;
        HRESULT hr = PopulateFrameFromBitmapHandle(backend, frame, bitmap);
        if (FAILED(hr))
        {
            return HResultToPvCode(hr);
        }

        image->frames.push_back(std::move(frame));
        image->baseInfo.Format = PVF_BMP;
        image->baseInfo.Flags = 0;
        image->baseInfo.NumOfImages = 1;
        image->baseInfo.FileSize = 0;
    }
    else
    {
        image->fileName = AddExtendedPrefixIfNeeded(Utf8ToWide(pOpenExInfo->FileName));
        if (image->fileName.empty())
        {
            return PVC_CANNOT_OPEN_FILE;
        }
        image->baseInfo.FileSize = QueryFileSize(image->fileName);

        Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;
        HRESULT hr = E_FAIL;
        bool opened = false;
        bool triedNative = false;
        std::vector<std::string> wicMasks;
        const bool haveWicMasks = backend.GetWicDecoderMasks(wicMasks);
        const bool wicCodecAvailable = haveWicMasks && HasExtensionMask(image->fileName, wicMasks);
        std::vector<std::string> nativeMasks;
        PictView::Native::GetDecoderMasks(nativeMasks);
        const bool nativeDecoderRegistered = HasExtensionMask(image->fileName, nativeMasks);
        const bool isStl = IsStlExtension(image->fileName);
        if (isStl)
        {
            // STL interactive preview belongs exclusively to the Explorer
            // IPreviewHandler. Never continue into native/WIC decoding: a
            // failed handler must report its own error, not a misleading WIC
            // unsupported-format result.
            hr = TryOpenInteractivePreview(*image);
            opened = SUCCEEDED(hr) && HandleHasInteractivePreview(*image);
            if (!opened)
            {
                const HRESULT failureHr = FAILED(hr) ? hr : E_FAIL;
                const PVCODE failureCode = HResultToPvCode(failureHr);
                RecordDetailedError(failureCode, failureHr, "STL IPreviewHandler");
                return failureCode;
            }
        }
        if (!opened && nativeDecoderRegistered)
        {
            hr = TryOpenNative(backend, *image);
            opened = SUCCEEDED(hr) && !image->frames.empty();
            triedNative = true;
            if (!opened)
            {
                const HRESULT failureHr = FAILED(hr) ? hr : E_FAIL;
                const PVCODE failureCode = HResultToPvCode(failureHr);
                RecordDetailedError(failureCode, failureHr, "Native decoder");
                // This extension is explicitly owned by a native PictView
                // implementation. Do not continue through embedded/WIC/shell
                // fallbacks, which would hide the real failure and report it
                // as a misleading WIC unsupported-format error.
                return failureCode;
            }
        }
        if (!opened && wicCodecAvailable && !nativeDecoderRegistered)
        {
            hr = CreateDecoder(backend, image->fileName, &decoder);
            if (SUCCEEDED(hr) && decoder)
            {
                ComPtr<IWICBitmapDecoder> fallback;
                if (!(image->openFlags & (PVOF_THUMBNAIL | PVFF_FAST)))
                    ChooseDngViewerDecoders(backend.Factory(), image->fileName, decoder, fallback);
                hr = OpenFirstWicFrame(backend, decoder.Get(), *image);
                if (FAILED(hr) && fallback)
                    hr = OpenFirstWicFrame(backend, fallback.Get(), *image);
                opened = SUCCEEDED(hr);
            }
        }
        if (!opened && !triedNative)
        {
            ReleaseImageFrames(*image);
            hr = TryOpenNative(backend, *image);
            opened = SUCCEEDED(hr) && !image->frames.empty();
        }
        if (!opened)
        {
            ReleaseImageFrames(*image);
            decoder.Reset();
            hr = TryOpenEmbeddedPreview(backend, *image, &decoder);
            if (!image->frames.empty())
            {
                opened = true;
            }
            else if (SUCCEEDED(hr) && decoder)
            {
                hr = OpenFirstWicFrame(backend, decoder.Get(), *image);
                opened = SUCCEEDED(hr);
            }
        }
        if (!opened && !isStl)
        {
            ReleaseImageFrames(*image);
            hr = TryOpenInteractivePreview(*image);
            opened = SUCCEEDED(hr) && HandleHasInteractivePreview(*image);
        }
        if (!opened)
        {
            ReleaseImageFrames(*image);
            hr = TryOpenShellThumbnail(backend, *image);
            opened = SUCCEEDED(hr) && !image->frames.empty();
        }
        if (!opened)
        {
            return HResultToPvCode(FAILED(hr) ? hr : WINCODEC_ERR_UNKNOWNIMAGEFORMAT);
        }
    }

    if (image->frames.empty())
    {
        return PVC_UNSUP_FILE_TYPE;
    }

    image->baseInfo.NumOfImages = static_cast<DWORD>(image->frames.size());

    HRESULT hr = S_OK;
    if (!HandleHasInteractivePreview(*image))
    {
        hr = DecodeFrame(*image, 0);
        if (FAILED(hr))
        {
            return HResultToPvCode(hr);
        }
    }

    EnsureRawExifFlag(*image);

    if (pImgInfo)
    {
        const DWORD bufferSize = size > 0 ? static_cast<DWORD>(size) : 0;
        PopulateImageInfo(*image, pImgInfo, bufferSize, false, 0, 0);
    }

    *Img = reinterpret_cast<LPPVHandle>(image.release());
    return PVC_OK;
}

Backend::PreparedImage Backend::DecodeForPrefetch(const std::wstring& path, PVImageInfo& info,
                                                  ULONGLONG budgetBytes, UINT viewportWidth, UINT viewportHeight,
                                                  DWORD fileBytes, PrefetchReservation reserve, void* reservation)
{
    PreparedImage image(nullptr, [](void* handle) { sPVCloseImage(handle); });
    if (!Factory())
        return image;

    std::vector<std::string> masks;
    PictView::Native::GetDecoderMasks(masks);
    if (HasExtensionMask(path, masks) || !GetWicDecoderMasks(masks) || !HasExtensionMask(path, masks))
        return image;

    auto widePath = AddExtendedPrefixIfNeeded(path);
    ComPtr<IWICBitmapDecoder> decoder;
    if (FAILED(CreateDecoder(*this, widePath, &decoder)) || !decoder)
        return image;

    {
        // Use the same preferred image as the foreground, including when
        // the DNG decoder exposes a reduced preview. Leave fallbacks to open.
        ComPtr<IWICBitmapDecoder> fallback;
        ChooseDngViewerDecoders(Factory(), widePath, decoder, fallback);
    }

    GUID container{};
    UINT count = 0, width = 0, height = 0;
    ComPtr<IWICBitmapFrameDecode> first;
    if (FAILED(decoder->GetContainerFormat(&container)))
        return image;
    const DWORD format = MapFormatToPvFormat(container);
    if (!IsPrefetchFormat(format) || FAILED(decoder->GetFrameCount(&count)) || count != 1 ||
        FAILED(decoder->GetFrame(0, &first)) || !first || FAILED(first->GetSize(&width, &height)) ||
        !width || !height)
        return image;

    // RAW keeps the orientation produced by its WIC codec in both open paths.
    // It does not need the extra full-size buffer for PictView's EXIF rotation.
    const bool mayRotate = format != PVF_RAW;
    using namespace PictView::PrefetchBudget;
    const auto pixels = static_cast<ULONGLONG>(width) * height;
    if (pixels > budgetBytes / WorkingBytesPerPixel(mayRotate))
        return image;
    UINT normalWidth, normalHeight, rotatedWidth, rotatedHeight;
    FitToViewport(width, height, viewportWidth, viewportHeight, normalWidth, normalHeight);
    FitToViewport(height, width, viewportWidth, viewportHeight, rotatedWidth, rotatedHeight);
    const auto displayPixels = std::max(static_cast<ULONGLONG>(normalWidth) * normalHeight,
                                        static_cast<ULONGLONG>(rotatedWidth) * rotatedHeight);
    if (!reserve(reservation, WorkingBytes(pixels, displayPixels, fileBytes, mayRotate)))
        return image;

    auto owned = std::make_unique<ImageHandle>();
    auto& handle = *owned;
    image.reset(owned.release());
    handle.backend = this;
    handle.fileName = std::move(widePath);
    if (FAILED(OpenFirstWicFrame(*this, decoder.Get(), handle)))
    {
        image.reset();
        return image;
    }
    EnsureRawExifFlag(handle);
    if (!CanParkPrefetch(image.get()) || PopulateImageInfo(handle, &info, sizeof(info), false, 0, 0) != PVC_OK ||
        (info.HorDPI && info.VerDPI && info.HorDPI != info.VerDPI))
        image.reset();
    return image;
}

static void DetachDecodedFrame(FrameData& frame)
{
    // Retain the DPI needed for info and save operations. Release decoder
    // interfaces and their file streams on the thread that used them.
    if (frame.frame)
        frame.frame->GetResolution(&frame.detachedDpiX, &frame.detachedDpiY);
    frame.converter.Reset();
    frame.colorConvertedSource.Reset();
    frame.frame.Reset();
}

void Backend::ReleaseDecodedFile(LPPVHandle image)
{
    auto* handle = FromHandle(image);
    if (!handle || !std::all_of(handle->frames.begin(), handle->frames.end(),
                                [](const FrameData& frame) { return frame.decoded; }))
        return;

    for (auto& frame : handle->frames)
        DetachDecodedFrame(frame);
}

PVCODE Backend::PrepareFileForDeletion(LPPVHandle image)
{
    auto* handle = FromHandle(image);
    if (!handle)
        return PVC_INVALID_HANDLE;

    // Keep every page available if deletion succeeds, including WIC pages that
    // are normally decoded on demand. Native and prefetched rasters are already decoded.
    try
    {
        for (size_t index = 0; index < handle->frames.size(); ++index)
        {
            if (handle->frames[index].decoded)
                continue;
            const HRESULT result = DecodeFrame(*handle, index);
            if (FAILED(result))
                return HResultToPvCode(result);
        }
    }
    catch (const std::bad_alloc&)
    {
        return PVC_OUT_OF_MEMORY;
    }

    ReleaseDecodedFile(image);
    return PVC_OK;
}

void Backend::SetRenamedPath(LPPVHandle image, std::wstring path)
{
    if (auto* handle = FromHandle(image))
        handle->fileName = std::move(path);
}

static void DetachPreparedImage(ImageHandle& handle)
{
    auto& frame = handle.frames[0];
    DetachDecodedFrame(frame);
    handle.backend = nullptr;
    // Opaque frames draw from the pixel buffer, never from this full-size
    // duplicate. Legacy handle consumers can recreate it on demand.
    if (!frame.hasTransparency && frame.hbitmap && DeleteObject(frame.hbitmap))
    {
        frame.hbitmap = nullptr;
        handle.handles = {};
    }
}

bool Backend::PrepareForTransfer(void* image, DWORD rotate, UINT viewportWidth, UINT viewportHeight)
{
    auto& handle = *FromHandle(image);
    if (rotate && sPVChangeImage(image, rotate) != PVC_OK)
        return false;

    auto& frame = handle.frames[0];
    UINT width, height;
    FitToViewport(frame.width, frame.height, viewportWidth, viewportHeight, width, height);
    const bool useIndexed = frame.useIndexedPixels && !frame.indexedPixels.empty();
    if (!useIndexed && (width != frame.width || height != frame.height) &&
        FAILED(EnsureScaledBitmap(handle, frame, width, height)))
        return false;

    DetachPreparedImage(handle);
    return true;
}

bool Backend::CanParkPrefetch(LPPVHandle image)
{
    const auto* handle = FromHandle(image);
    return handle && !handle->fileName.empty() && !HandleHasInteractivePreview(*handle) &&
           handle->frames.size() == 1 && handle->frames[0].decoded &&
           !(handle->baseInfo.Flags & PVFF_IMAGESEQUENCE) &&
           IsPrefetchFormat(handle->baseInfo.Format);
}

Backend::PreparedImage Backend::ParkPrefetch(LPPVHandle image)
{
    DetachPreparedImage(*FromHandle(image));
    return PreparedImage(image, [](void* handle) { sPVCloseImage(handle); });
}

ULONGLONG Backend::PreparedBytes(void* image)
{
    const auto& handle = *FromHandle(image);
    const auto& frame = handle.frames[0];
    ULONGLONG bytes = sizeof(handle) + handle.frames.capacity() * sizeof(FrameData) +
                     handle.fileName.capacity() * sizeof(wchar_t) +
                     static_cast<ULONGLONG>(frame.pixels.capacity()) + frame.compositedPixels.capacity() +
                     frame.indexedPixels.capacity() + frame.disposalBuffer.capacity() + frame.scaledPixels.capacity() +
                     frame.linePointers.capacity() * sizeof(BYTE*) + frame.palette.capacity() * sizeof(RGBQUAD);
    for (auto bitmap : {frame.hbitmap, frame.scaledBitmap, frame.transparencyMask})
    {
        BITMAP info{};
        if (bitmap && GetObject(bitmap, sizeof(info), &info) == sizeof(info))
            bytes += static_cast<ULONGLONG>(info.bmWidthBytes) * info.bmHeight;
    }
    return bytes;
}

LPPVHandle Backend::AdoptPrefetch(PreparedImage& image, PVImageInfo& info)
{
    auto& handle = *FromHandle(image.get());
    handle.backend = &Instance();
    PopulateImageInfo(handle, &info, sizeof(info), false, 0, 0);
    return image.release();
}

PVCODE WINAPI Backend::sPVCloseImage(LPPVHandle Img)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ReleaseInteractivePreview(*handle);
    for (auto& frame : handle->frames)
    {
        frame.converter.Reset();
        frame.colorConvertedSource.Reset();
        if (frame.hbitmap)
        {
            DeleteObject(frame.hbitmap);
            frame.hbitmap = nullptr;
        }
        if (frame.scaledBitmap)
        {
            DeleteObject(frame.scaledBitmap);
            frame.scaledBitmap = nullptr;
        }
        if (frame.transparencyMask)
        {
            DeleteObject(frame.transparencyMask);
            frame.transparencyMask = nullptr;
        }
        if (frame.paletteHandle)
        {
            DeleteObject(frame.paletteHandle);
            frame.paletteHandle = nullptr;
        }
    }
    delete handle;
    return PVC_OK;
}

PVCODE WINAPI Backend::sPVReadImage2(LPPVHandle Img, HDC paintDC, RECT* dRect, TProgressProc /*progress*/, void* /*appSpecific*/,
                                     int imageIndex)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    if (HandleHasInteractivePreview(*handle))
    {
        return PVC_OK;
    }
    if (handle->frames.empty())
    {
        return PVC_INVALID_HANDLE;
    }
    const size_t normalizedIndex = NormalizeFrameIndex(*handle, imageIndex, 0);
    HRESULT hr = DecodeFrame(*handle, normalizedIndex);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    return DrawFrame(*handle, handle->frames[normalizedIndex], paintDC, dRect ? dRect->left : 0,
                     dRect ? dRect->top : 0, dRect);
}

PVCODE WINAPI Backend::sPVDrawImage(LPPVHandle Img, HDC paintDC, int x, int y, LPRECT rect)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    if (HandleHasInteractivePreview(*handle))
    {
        return PVC_OK;
    }
    HRESULT hr = DecodeFrame(*handle, 0);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    return DrawFrame(*handle, handle->frames[0], paintDC, x, y, rect);
}

const char* WINAPI Backend::sPVGetErrorText(DWORD errorCode)
{
    return LookupError(errorCode);
}

PVCODE WINAPI Backend::sPVSetBkHandle(LPPVHandle Img, COLORREF bkColor)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    handle->background = bkColor;
    return PVC_OK;
}

DWORD WINAPI Backend::sPVGetDLLVersion()
{
    return kBackendVersion;
}

PVCODE WINAPI Backend::sPVSetStretchParameters(LPPVHandle Img, DWORD width, DWORD height, DWORD mode)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    const auto convert = [](DWORD value) -> LONG {
        if (value == 0 || value == 0x80000000u)
        {
            return 0;
        }
        const LONG signedValue = static_cast<LONG>(value);
        if ((value & 0x80000000u) != 0u)
        {
            return signedValue;
        }
        if (value > static_cast<DWORD>(std::numeric_limits<LONG>::max()))
        {
            return std::numeric_limits<LONG>::max();
        }
        return signedValue;
    };

    handle->stretchWidth = convert(width);
    handle->stretchHeight = convert(height);
    handle->stretchMode = mode;
    return PVC_OK;
}

bool Backend::sHasInteractivePreview(LPPVHandle Img)
{
    auto handle = FromHandle(Img);
    return handle != nullptr && HandleHasInteractivePreview(*handle);
}

PVCODE Backend::sShowInteractivePreview(LPPVHandle Img, HWND hwnd, const RECT* rect, COLORREF background)
{
    auto handle = FromHandle(Img);
    if (!handle || hwnd == nullptr || rect == nullptr)
    {
        return PVC_INVALID_HANDLE;
    }
    const HRESULT hr = ShowInteractivePreview(*handle, hwnd, *rect, background);
    return SUCCEEDED(hr) ? PVC_OK : HResultToPvCode(hr);
}

PVCODE Backend::sResizeInteractivePreview(LPPVHandle Img, const RECT* rect)
{
    auto handle = FromHandle(Img);
    if (!handle || rect == nullptr)
    {
        return PVC_INVALID_HANDLE;
    }
    const HRESULT hr = ResizeInteractivePreview(*handle, *rect);
    return SUCCEEDED(hr) ? PVC_OK : HResultToPvCode(hr);
}

PVCODE WINAPI Backend::sPVLoadFromClipboard(LPPVHandle* /*Img*/, LPPVImageInfo /*pImgInfo*/, int /*size*/)
{
    return PVC_UNSUP_FILE_TYPE;
}

PVCODE WINAPI Backend::sPVGetImageInfo(LPPVHandle Img, LPPVImageInfo pImgInfo, int size, int imageIndex)
{
    auto handle = FromHandle(Img);
    if (!handle || !pImgInfo)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    const DWORD bufferSize = size > 0 ? static_cast<DWORD>(size) : 0;
    DWORD previousIndex = 0;
    bool hasPreviousIndex = false;
    if (bufferSize >= sizeof(PVImageInfo) && pImgInfo->cbSize == sizeof(PVImageInfo))
    {
        previousIndex = pImgInfo->CurrentImage;
        hasPreviousIndex = true;
    }
    size_t fallbackIndex = 0;
    if (!handle->frames.empty())
    {
        const size_t lastIndex = handle->frames.size() - 1;
        fallbackIndex = std::min(static_cast<size_t>(previousIndex), lastIndex);
    }
    else
    {
        return PVC_INVALID_HANDLE;
    }
    const size_t normalizedIndex = NormalizeFrameIndex(*handle, imageIndex, fallbackIndex);
    HRESULT hr = DecodeFrame(*handle, normalizedIndex);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    return PopulateImageInfo(*handle, pImgInfo, bufferSize, hasPreviousIndex, previousIndex, imageIndex);
}

PVCODE WINAPI Backend::sPVSetParam(LPPVHandle /*Img*/)
{
    return PVC_OK;
}

PVCODE WINAPI Backend::sPVGetHandles2(LPPVHandle Img, LPPVImageHandles* pHandles)
{
    auto handle = FromHandle(Img);
    if (!handle || !pHandles)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    HRESULT hr = DecodeFrame(*handle, 0);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    auto& frame = handle->frames[0];
    PVImageHandles& handles = handle->handles;
    hr = EnsureFullSizeBitmap(frame);
    if (FAILED(hr))
        return HResultToPvCode(hr);
    ZeroMemory(&handles, sizeof(PVImageHandles));
    const bool hasIndexedPixels = frame.useIndexedPixels && !frame.indexedPixels.empty();
    const bool providePaletteHandle = hasIndexedPixels || (frame.realizePalette && frame.paletteHandle);

    handles.TransparentHandle = frame.hasTransparency ? frame.transparencyMask : nullptr;
    handles.TransparentBackgroundHandle = frame.hbitmap;
    handles.StretchedHandle = frame.hbitmap;
    handles.StretchedTransparentHandle = frame.hbitmap;
    handles.HPal = providePaletteHandle ? frame.paletteHandle : nullptr;
    handles.Palette = frame.palette.empty() ? nullptr : frame.palette.data();
    handles.pLines = frame.linePointers.empty() ? nullptr : frame.linePointers.data();
    *pHandles = &handles;
    return PVC_OK;
}

PVCODE WINAPI Backend::sPVSaveImage(LPPVHandle Img, const char* outFileName, LPPVSaveImageInfo pSii, TProgressProc progress,
                                    void* appSpecific, int imageIndex)
{
    auto handle = FromHandle(Img);
    if (!handle || !pSii)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    if ((pSii->Flags & PVSF_USERDEFINED_OUTPUT) == 0 && (!outFileName || !*outFileName))
    {
        return PVC_UNSUP_OUT_PARAMS;
    }
    const auto fileName = AddExtendedPrefixIfNeeded(Utf8ToWide(outFileName));
    const GuidMapping* mapping = nullptr;
    for (const auto& item : kEncoderMappings)
    {
        if (item.format == pSii->Format)
        {
            mapping = &item;
            break;
        }
    }
    if (!mapping)
    {
        return PVC_UNSUP_OUT_PARAMS;
    }
    if ((pSii->Flags & PVSF_USERDEFINED_OUTPUT) != 0)
        return SaveFrameToCallback(*handle, imageIndex, *mapping, pSii, progress, appSpecific);
    return SaveFrame(*handle, imageIndex, fileName.c_str(), *mapping, pSii);
}

PVCODE WINAPI Backend::sPVChangeImage(LPPVHandle Img, DWORD flags)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    if (handle->frames.empty())
    {
        return PVC_INVALID_HANDLE;
    }
    FrameData& frame = handle->frames[0];
    HRESULT hr = DecodeFrame(*handle, 0);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    frame.converter.Reset();
    frame.colorConvertedSource.Reset();
    if (!(flags & (PVCF_ROTATE90CW | PVCF_ROTATE90CCW)))
    {
        return PVC_OK;
    }

    PictView::Perf::Scope performanceScope(PictView::Perf::Phase::Transform);
    PictView::Perf::Count(PictView::Perf::Counter::Transform);

    const UINT newWidth = frame.height;
    const UINT newHeight = frame.width;
    std::vector<BYTE> rotated(frame.pixels.size());
    for (UINT y = 0; y < frame.height; ++y)
    {
        for (UINT x = 0; x < frame.width; ++x)
        {
            BYTE* src = frame.pixels.data() + y * frame.stride + x * 4;
            UINT dstX = flags & PVCF_ROTATE90CW ? (frame.height - 1 - y) : y;
            UINT dstY = flags & PVCF_ROTATE90CW ? x : (frame.width - 1 - x);
            BYTE* dst = rotated.data() + dstY * newWidth * 4 + dstX * 4;
            memcpy(dst, src, 4);
        }
    }
    frame.width = newWidth;
    frame.height = newHeight;
    frame.stride = frame.width * 4;
    frame.pixels.swap(rotated);
    frame.disposalBuffer.clear();
    frame.compositedPixels.clear();
    handle->gifComposeCanvas.clear();
    handle->gifSavedCanvas.clear();
    handle->gifCanvasInitialized = false;
    HRESULT finalizeHr = FinalizeDecodedFrame(handle->backend, frame);
    if (FAILED(finalizeHr))
    {
        return HResultToPvCode(finalizeHr);
    }
    frame.rect.left = 0;
    frame.rect.top = 0;
    frame.rect.right = ClampUnsignedToLong(static_cast<ULONGLONG>(frame.width));
    frame.rect.bottom = ClampUnsignedToLong(static_cast<ULONGLONG>(frame.height));
    frame.disposal = PVDM_UNDEFINED;
    return PVC_OK;
}

DWORD WINAPI Backend::sPVIsOutCombSupported(int format, int /*compression*/, int /*colors*/, int /*colorModel*/)
{
    for (const auto& item : kEncoderMappings)
    {
        if (item.format == static_cast<DWORD>(format))
        {
            return 0;
        }
    }
    return static_cast<DWORD>(-1);
}

PVCODE WINAPI Backend::sPVReadImageSequence(LPPVHandle Img, LPPVImageSequence* seq)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    return CreateSequenceNodes(*handle, seq);
}

PVCODE WINAPI Backend::sPVCropImage(LPPVHandle Img, int left, int top, int width, int height)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    FrameData& frame = handle->frames[0];
    HRESULT hr = DecodeFrame(*handle, 0);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    frame.converter.Reset();
    frame.colorConvertedSource.Reset();
    if (left < 0 || top < 0 || width <= 0 || height <= 0 || left + width > static_cast<int>(frame.width) ||
        top + height > static_cast<int>(frame.height))
    {
        return PVC_INVALID_DIMENSIONS;
    }
    std::vector<BYTE> cropped(static_cast<size_t>(width) * static_cast<size_t>(height) * 4);
    const UINT newStride = width * 4;
    for (int y = 0; y < height; ++y)
    {
        const BYTE* src = frame.pixels.data() + (top + y) * frame.stride + left * 4;
        BYTE* dst = cropped.data() + y * newStride;
        memcpy(dst, src, newStride);
    }
    frame.width = static_cast<UINT>(width);
    frame.height = static_cast<UINT>(height);
    frame.stride = newStride;
    frame.pixels.swap(cropped);
    frame.disposalBuffer.clear();
    frame.compositedPixels.clear();
    handle->gifComposeCanvas.clear();
    handle->gifSavedCanvas.clear();
    handle->gifCanvasInitialized = false;
    HRESULT finalizeHr = FinalizeDecodedFrame(handle->backend, frame);
    if (FAILED(finalizeHr))
    {
        return HResultToPvCode(finalizeHr);
    }
    frame.rect.left = 0;
    frame.rect.top = 0;
    frame.rect.right = ClampUnsignedToLong(static_cast<ULONGLONG>(frame.width));
    frame.rect.bottom = ClampUnsignedToLong(static_cast<ULONGLONG>(frame.height));
    frame.disposal = PVDM_UNDEFINED;
    return PVC_OK;
}

bool Backend::sGetRGBAtCursor(LPPVHandle Img, DWORD /*colors*/, int x, int y, RGBQUAD* rgb, int* /*index*/)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return false;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return false;
    }
    FrameData& frame = handle->frames[0];
    if (!frame.decoded)
    {
        if (FAILED(DecodeFrame(*handle, 0)))
        {
            return false;
        }
    }
    if (x < 0 || y < 0 || x >= static_cast<int>(frame.width) || y >= static_cast<int>(frame.height))
    {
        return false;
    }
    const BYTE* src = frame.pixels.data() + y * frame.stride + x * 4;
    if (rgb)
    {
        rgb->rgbBlue = src[0];
        rgb->rgbGreen = src[1];
        rgb->rgbRed = src[2];
        rgb->rgbReserved = src[3];
    }
    return true;
}

PVCODE Backend::sCalculateHistogram(LPPVHandle Img, const LPPVImageInfo /*info*/, LPDWORD luminosity, LPDWORD red, LPDWORD green,
                                    LPDWORD blue, LPDWORD rgb)
{
    auto handle = FromHandle(Img);
    if (!handle)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    FrameData& frame = handle->frames[0];
    if (!frame.decoded)
    {
        if (FAILED(DecodeFrame(*handle, 0)))
        {
            return PVC_EXCEPTION;
        }
    }
    std::fill(luminosity, luminosity + 256, 0);
    std::fill(red, red + 256, 0);
    std::fill(green, green + 256, 0);
    std::fill(blue, blue + 256, 0);
    std::fill(rgb, rgb + 256, 0);

    for (UINT y = 0; y < frame.height; ++y)
    {
        const BYTE* src = frame.pixels.data() + y * frame.stride;
        for (UINT x = 0; x < frame.width; ++x)
        {
            BYTE b = src[x * 4 + 0];
            BYTE g = src[x * 4 + 1];
            BYTE r = src[x * 4 + 2];
            BYTE l = static_cast<BYTE>((static_cast<int>(r) * 30 + static_cast<int>(g) * 59 + static_cast<int>(b) * 11) / 100);
            luminosity[l]++;
            red[r]++;
            green[g]++;
            blue[b]++;
            rgb[(r + g + b) / 3]++;
        }
    }
    return PVC_OK;
}

PVCODE Backend::sCreateThumbnail(LPPVHandle Img, LPPVSaveImageInfo /*sii*/, int imageIndex, DWORD imgWidth, DWORD imgHeight,
                                  int thumbWidth, int thumbHeight, CSalamanderThumbnailMakerAbstract* thumbMaker,
                                  DWORD thumbFlags, TProgressProc progressProc, void* progressProcArg)
{
    auto handle = FromHandle(Img);
    if (!handle || !thumbMaker)
    {
        return PVC_INVALID_HANDLE;
    }
    ScopedCoInit init;
    if (!init.Succeeded())
    {
        return PVC_EXCEPTION;
    }
    if (handle->frames.empty())
    {
        return PVC_INVALID_HANDLE;
    }
    if (HandleHasInteractivePreview(*handle))
    {
        return PVC_UNSUP_FILE_TYPE;
    }
    const size_t normalizedIndex = NormalizeFrameIndex(*handle, imageIndex, 0);
    HRESULT hr = DecodeFrame(*handle, normalizedIndex);
    if (FAILED(hr))
    {
        return HResultToPvCode(hr);
    }
    FrameData& frame = handle->frames[normalizedIndex];

    int targetWidth = thumbWidth > 0 ? thumbWidth : static_cast<int>(frame.width);
    int targetHeight = thumbHeight > 0 ? thumbHeight : static_cast<int>(frame.height);
    if (targetWidth <= 0)
    {
        targetWidth = static_cast<int>(frame.width);
    }
    if (targetHeight <= 0)
    {
        targetHeight = static_cast<int>(frame.height);
    }

    const auto calculateThumbnailSize = [](int originalWidth, int originalHeight, int maxWidth, int maxHeight,
                                          int& thumbWidth, int& thumbHeight) {
        if (originalWidth <= maxWidth && originalHeight <= maxHeight)
        {
            thumbWidth = originalWidth;
            thumbHeight = originalHeight;
            return false;
        }

        const double aspect = static_cast<double>(originalWidth) / static_cast<double>(originalHeight);
        const double bounds = static_cast<double>(maxWidth) / static_cast<double>(maxHeight);
        if (bounds < aspect)
        {
            thumbWidth = maxWidth;
            thumbHeight = static_cast<int>(static_cast<double>(maxWidth) / aspect);
        }
        else
        {
            thumbHeight = maxHeight;
            thumbWidth = static_cast<int>(static_cast<double>(maxHeight) * aspect);
        }

        if (thumbWidth < 1)
        {
            thumbWidth = 1;
        }
        if (thumbHeight < 1)
        {
            thumbHeight = 1;
        }
        return true;
    };

    calculateThumbnailSize(static_cast<int>(imgWidth), static_cast<int>(imgHeight), targetWidth, targetHeight, targetWidth,
                           targetHeight);

    if (!thumbMaker->SetParameters(targetWidth, targetHeight, thumbFlags))
    {
        return PVC_OUT_OF_MEMORY;
    }

    const UINT desiredWidth = static_cast<UINT>(targetWidth);
    const UINT desiredHeight = static_cast<UINT>(targetHeight);

    const BYTE* source = frame.pixels.data();
    std::vector<BYTE> scaled;
    if (desiredWidth != frame.width || desiredHeight != frame.height)
    {
        Microsoft::WRL::ComPtr<IWICBitmapSource> scaleSource;
        if (frame.converter)
        {
            scaleSource = frame.converter;
        }
        else
        {
            Microsoft::WRL::ComPtr<IWICBitmap> bitmap;
            hr = handle->backend->Factory()->CreateBitmapFromMemory(frame.width, frame.height, GUID_WICPixelFormat32bppBGRA,
                                                                    frame.stride, static_cast<UINT>(frame.pixels.size()),
                                                                    frame.pixels.data(), &bitmap);
            if (FAILED(hr))
            {
                return HResultToPvCode(hr);
            }
            scaleSource = bitmap;
        }

        Microsoft::WRL::ComPtr<IWICBitmapScaler> scaler;
        hr = handle->backend->Factory()->CreateBitmapScaler(&scaler);
        if (FAILED(hr))
        {
            return HResultToPvCode(hr);
        }
        hr = scaler->Initialize(scaleSource.Get(), desiredWidth, desiredHeight, WICBitmapInterpolationModeFant);
        if (FAILED(hr))
        {
            return HResultToPvCode(hr);
        }

        scaled.resize(static_cast<size_t>(desiredWidth) * static_cast<size_t>(desiredHeight) * 4);
        WICRect rect{0, 0, static_cast<INT>(desiredWidth), static_cast<INT>(desiredHeight)};
        hr = scaler->CopyPixels(&rect, desiredWidth * 4, static_cast<UINT>(scaled.size()), scaled.data());
        if (FAILED(hr))
        {
            return HResultToPvCode(hr);
        }

        source = scaled.data();
    }

    // PictView progress callbacks return TRUE to request cancellation.
    if (progressProc && progressProc(100, progressProcArg))
    {
        return PVC_CANCELED;
    }

    // The thumbnail maker expects rows in top-down order; feed them in manageable batches
    // so it can honour cancellation requests.
    const size_t rowBytes = static_cast<size_t>(desiredWidth) * 4;
    int processedRows = 0;
    while (processedRows < targetHeight)
    {
        if (thumbMaker->GetCancelProcessing())
        {
            return PVC_CANCELED;
        }

        const int batch = std::min<int>(32, targetHeight - processedRows);
        BYTE* chunk = const_cast<BYTE*>(source + static_cast<size_t>(processedRows) * rowBytes);
        thumbMaker->ProcessBuffer(chunk, batch);
        processedRows += batch;
    }
    return PVC_OK;
}

PVCODE Backend::sSimplifyImageSequence(LPPVHandle /*Img*/, HDC /*dc*/, int /*screenWidth*/, int /*screenHeight*/,
                                       LPPVImageSequence& /*seq*/, const COLORREF& /*bgColor*/)
{
    return PVC_OK;
}

} // namespace PictView::Wic
