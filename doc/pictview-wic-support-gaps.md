<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-03 | Record camera RAW rendering and metadata checks. | Make the cross-camera results reproducible with public originals. | | GPT-6 |
-->

# PictView WIC support and backfill list

## Current behaviour

PictView enumerates supported extensions from three sources on every plug-in
connection:

1. The local Windows Imaging Component inventory through
   `IWICBitmapDecoderInfo::GetFileExtensions`.
2. The native PictView decoder registry (`PictView::Native::GetDecoderMasks`).
3. Explorer `IThumbnailProvider` / `IExtractImage` handlers, minus a denylist
   of documents, archives, executables, and media.

A mask is advertised only when one of those sources actually provides a
decoder.  Opening a file tries WIC by filename, then WIC by stream sniff
(needed for JPEG aliases such as `.jff` / `.thm`), then the native registry,
then an embedded preview slice (JPEG/PNG/TIFF/BMP/WMF inside EPS, PDF/AI,
MOV, HPI, Corel, Paint Shop Pro, or Zoner containers, including a ZIP-stored
thumbnail in 3MF/SKP/CDR), then Explorer
`IPreviewHandler` hosting for `.stl` (Microsoft 3D Viewer, skipped on the
thumbnail/`PVFF_FAST` path). Panel `.stl` thumbnails are an isometric native
raster (mesh colored from `SALCOL_ITEM_FG_NORMAL`) instead of that handler.
Interactive viewer opens may then ask Explorer
for a still (`IThumbnailProvider` or `IShellItemImageFactory` with
`SIIGBF_THUMBNAILONLY`). The thumbnail/icon thread never hosts
`IPreviewHandler`, never extracts `IThumbnailCache`, and never binds a shell
thumbnail handler: those block the icon reader and freeze directory changes
and plugin unload. Panel thumbnails therefore come from native or WIC
decode only. Viewer and thumbnail masks share the inventory; thumbnail
registration packs native PictView formats first so `SetThumbnailLoader`
cannot truncate them at `MAX_GROUPMASK`.

If WIC creates a decoder but cannot actually decode the first frame (typical
for DXGI/DX10 DDS), PictView continues with native, embedded, and shell
fallbacks instead of failing immediately.

## Guaranteed native formats

The following masks are always registered, independent of optional Store
codecs: TGA, PCX, DCX, PBM/PGM/PPM/PNM, RAS/SUN, SGI/BW/RGB, WBMP, SVG,
IFF/LBM, ANI, CUR, PSD (flattened 8-bit composite), FLI/FLC, DTX, JPEG
aliases JFF/JIF/THM/THUMB, EPS/EPT/AI (preview), MOV (preview), HPI
(preview), CDR/CDT/CMX/WEB/XAR (preview), PSP* (preview), ZBR/ZMF/ZNO
(preview), DDS (uncompressed, DXT1/3/5, ATI1/ATI2, DX10 BC1/BC2/BC3/BC4/BC5 and common 32-bit
UNORM; cubemaps and BC7 are not native), XCF (8-bit RGB/gray flatten),
PDN (PDN3 PNG thumbnail), 3DM (embedded preview), DWG (embedded BMP/PNG/WMF/EMF preview),
SKP (ZIP thumbnail), 3MF (ZIP `Metadata/thumbnail.png`), BLEND (embedded JPEG/PNG/BMP), WMF/EMF (GDI rasterization),
STL (isometric panel thumbnail; Explorer `IPreviewHandler` / Microsoft 3D Viewer in the viewer).

## Optional Microsoft WIC codecs

Do not advertise these as a PictView guarantee.  When the codec is
installed, WIC enumeration adds the masks automatically.

- **WebP:** [WebP Image Extension](https://apps.microsoft.com/detail/9pg2dk419drg).
- **Camera RAW / DNG:** [Raw Image Extension](https://apps.microsoft.com/detail/9nctdw2w1bh8).
- **HEIF/HEIC / AVIF:** HEIF Image Extensions / AV1 Video Extension.

`libwebp`, LibRaw, and libheif are not bundled.

## Camera RAW samples

The following checks used Release x64 and Microsoft Raw Image Extension
2.5.42.0. Each original was opened through PictView's viewer backend and
returned a Windows bitmap of the dimensions shown. The metadata check used
the file-based EXIF reader called by **File → Show EXIF** (`E`).
Sensor margins and the crop applied by a codec can change the dimensions.

The EXIF command was enabled for all 16 files. ExifTool 13.64 provided
133 reference values for make, model, date taken, exposure time, aperture,
ISO, focal length, lens model and orientation. PictView matched 125 values
exactly and eight at the precision shown in its dialog. For the other 11
camera/field combinations the reference had no value. For example, the
EOS D60 CRW had neither aperture nor focal length available.

| Camera | File | PictView bitmap | raw.pixls.us ID |
| --- | --- | ---: | ---: |
| Apple iPhone 12 Pro | DNG | 4032 × 3024 | 4264 |
| Canon EOS 5D Mark IV | CR2 | 6744 × 4502 | 983 |
| Canon EOS D60 | CRW | 3088 × 2056 | 2010 |
| Canon EOS R | CR3 | 6742 × 4498 | 4611 |
| DJI Mavic 3 Pro (FC4382) | DNG | 4032 × 3024 | 7823 |
| Fujifilm X-T4 | RAF | 6246 × 4170 | 3918 |
| Nikon COOLPIX P1000 | NRW | 4624 × 3470 | 3381 |
| Nikon Z 6 | NEF | 6064 × 4040 | 3581 |
| Olympus E-M5 | ORF | 4640 × 3472 | 1084 |
| OM System OM-1 | ORF | 5220 × 3912 | 5283 |
| Panasonic Lumix DC-G9 | RW2 | 5208 × 3904 | 3219 |
| Pentax K-5 | PEF | 4950 × 3284 | 1480 |
| Ricoh GR III | DNG | 6000 × 4000 | 3115 |
| Sony α7 III (ILCE-7M3) | ARW | 6024 × 4024 | 2414 |
| Sony DSC-F828 | SRF | 3287 × 2460 | 1351 |
| Sony DSC-R1 | SR2 | 3925 × 2608 | 3221 |

These originals are licensed under CC0. The archive's JSON catalog contains
the original download URLs, licenses and SHA-256 checksums. Fourteen files
are also available by camera name from the RevelRaw release. The other two
are Olympus E-M5 (1084) and Pentax K-5 (1480).
[raw.pixls.us catalog](https://raw.pixls.us/json/getrepository.php) ·
[RevelRaw sample release](https://github.com/tellodaniel/revelraw-sample-raw-files/releases/tag/v1)

For the DJI sample the default Windows DNG decoder returned a single 960 × 720
frame. The camera RAW codec supplied a 4032 × 3024 frame. PictView prefers the
larger rendering for the viewer and can still use the default decoder when the
alternative cannot open or render the image. Apple and Ricoh DNG retained the
default codec's rendering in this test.

## Formats still without a native decoder

The historical registration listed many more suffixes (TI calculator images,
AWD, BLP, PhotoCD, PICT, WPG, GEM IMG, MacPaint, CALS, and others).  Those
masks are not advertised until a tested decoder exists.

## Save As

Save As is still WIC-only: BMP, GIF, JPEG, PNG, and TIFF.  Native formats are
decode/view/thumbnail only until a matching encoder is added.

## Maintenance rule

Do not add a new PictView suffix by hand merely because an old table listed
it.  Either let WIC enumerate it from an installed decoder, or add a tested
native implementation and document its exact feature limits.
