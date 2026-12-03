// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-04 | Include cacheable RAW opens when watching for slow prefetch. | Detect contention while browsing WIC RAW images. | | gpt-6.2-sol |
// | 2026-11-21 | Offer to disable prefetch after a faster quiet open. | Detect contention during navigation on slower local drives. | | gpt-6.2-sol |
// | 2026-11-21 | Look past unreadable candidates in each prefetch direction. | Keep damaged files from using up the configured lookahead. | | gpt-6.2-sol |
// | 2026-11-21 | Charge parked images after dropping redundant bitmaps. | Fit more background preparation beside the last displayed frame. | | gpt-6.2-sol |
// | 2026-11-21 | Retain the just-viewed image for immediate reversal. | Reuse its finished raster within the shared memory limit. | | gpt-6.2-sol |
// | 2026-11-21 | Prepare nearby images on both sides within a shared budget. | Keep useful neighbors ready after changing direction. | | gpt-6.2-sol |
// | 2026-11-21 | Prepare the next predicted still image in a viewer worker. | Reuse decoded, oriented and scaled pixels during navigation. | | gpt-6.2-sol |
// | 2026-11-21 | Initialize EXIF before automatic orientation lookup. | Make first-session autorotation independent of the EXIF dialog. | | GPT-6 (Codex) |
// | 2026-11-21 | Measure navigation through the completed image paint. | Separate decode, EXIF, transform, scaling and drawing costs before prefetch. | | GPT-6 (Codex) |
// | 2026-11-09 | Prevent duplicate navigation from X buttons and browser keys. | Windows reports these inputs through WM_APPCOMMAND after their native input messages. | https://github.com/KRtkovo-eu-AI/salamander/issues/747 | GPT-6 (Codex) |
// | 2026-11-09 | Apply the independent wheel setting and handle browser navigation buttons. | Support configurable wheel actions and mouse back/forward controls in PictView. | https://github.com/KRtkovo-eu-AI/salamander/issues/747 | GPT-6 (Codex) |

#include "precomp.h"
#include <vector>
#include <zmouse.h>
#include <shlobj.h>

#include "lib/pvw32dll.h"
#include "renderer.h"
#include "dialogs.h"
#include "histwnd.h"
#include "pictview.h"
#include "pictview.rh"
#include "pictview.rh2"
#include "lang/lang.rh"
#ifdef ENABLE_WIA
#include "wiawrap.h"
#endif // ENABLE_WIA
#ifdef ENABLE_TWAIN32
#include "twain/twain.h"
#include "pvtwain.h"
#endif // ENABLE_TWAIN32
#include "exif/exif.h"
#include "PixelAccess.h"
#include "performance.h"
#include "wic/WicBackend.h"
#include "prefetchbudget.h"

static int GetImageAutoOrientation(LPCTSTR name, const PVImageInfo& image, HMODULE library)
{
    if (!library || !name || !(image.Flags & PVFF_EXIF) ||
        (image.Format != PVF_JPG && image.Format != PVF_TIFF))
        return 1;

    EXIFGETORIENTATIONINFO getInfo = (EXIFGETORIENTATIONINFO)GetProcAddress(library, "EXIFGetOrientationInfo");
#ifdef _UNICODE
    EXIFGETORIENTATIONINFOW getInfoW = (EXIFGETORIENTATIONINFOW)GetProcAddress(library, "EXIFGetOrientationInfoW");
#endif
    EXIFGETORIENTATIONINFOFROMDATA getInfoFromData =
        (EXIFGETORIENTATIONINFOFROMDATA)GetProcAddress(library, "EXIFGetOrientationInfoFromData");

    CExifFileBuffer exifBuffer;
    bool bufferLoaded = false;

    SThumbExifInfo info;
    ZeroMemory(&info, sizeof(info));
    BOOL gotInfo = FALSE;

    if (getInfoFromData)
    {
        bufferLoaded = exifBuffer.LoadFromFile(name);
        if (bufferLoaded)
        {
            gotInfo = getInfoFromData(exifBuffer.GetExifData(), exifBuffer.GetExifSize(), &info);
            if (!gotInfo || !(info.flags & TEI_ORIENT))
            {
                gotInfo = FALSE;
                ZeroMemory(&info, sizeof(info));
            }
        }
    }

#ifdef _UNICODE
    if (!gotInfo && getInfoW)
    {
        gotInfo = getInfoW(name, &info);
        if (gotInfo && !(info.flags & TEI_ORIENT))
        {
            gotInfo = FALSE;
            ZeroMemory(&info, sizeof(info));
        }
    }
#endif
    if (!gotInfo && getInfo)
    {
#ifdef _UNICODE
        CExifAnsiPath ansiPath;
        if (ansiPath.PrepareFromFile(name))
        {
            gotInfo = getInfo(ansiPath.GetPath(), &info);
        }
#else
        gotInfo = getInfo(name, &info);
#endif
        if (gotInfo && !(info.flags & TEI_ORIENT))
        {
            gotInfo = FALSE;
            ZeroMemory(&info, sizeof(info));
        }
    }

    if (!gotInfo && getInfoFromData && !bufferLoaded)
    {
        bufferLoaded = exifBuffer.LoadFromFile(name);
        if (bufferLoaded)
        {
            gotInfo = getInfoFromData(exifBuffer.GetExifData(), exifBuffer.GetExifSize(), &info);
            if (!gotInfo || !(info.flags & TEI_ORIENT))
            {
                gotInfo = FALSE;
                ZeroMemory(&info, sizeof(info));
            }
        }
    }

    if (!gotInfo)
        return 1;
    if ((info.flags & (TEI_WIDTH | TEI_HEIGHT)) == (TEI_WIDTH | TEI_HEIGHT))
    {
        if (((DWORD)info.Width != image.Width) || ((DWORD)info.Height != image.Height) || (info.Width < info.Height))
        {
            // the file has been modified (most likely rotated in something buggy
            // like UfonView or cropped)
            // Normal situation is info.Width > info.Height. Some cameras (namely Konica Minolta DiMAGE Z3
            // seem to store image data with normal orientatation but (Orient != 1) && (info.Width < info.Height)
            info.Orient = 1;
        }
    }
    else if ((image.Format == PVF_TIFF) || !strcmp(image.Info1, "TIFF"))
    {
        switch (image.Flags & (PVFF_BOTTOMTOTOP | PVFF_FLIP_HOR | PVFF_ROTATE90))
        {
        case PVFF_BOTTOMTOTOP | PVFF_FLIP_HOR | PVFF_ROTATE90:
            info.Orient = 8;
            break; // CMD_ROTATE_LEFT
        case PVFF_BOTTOMTOTOP | PVFF_FLIP_HOR:
            info.Orient = 3;
            break; // CMD_ROTATE180
        case PVFF_ROTATE90:
            info.Orient = 6;
            break; // CMD_ROTATE_RIGHT
        }
    }
    return info.Orient;
}


namespace
{
using PictView::Wic::Backend;

bool ReadPrefetchStamp(const std::wstring& path, BY_HANDLE_FILE_INFORMATION& stamp)
{
    HANDLE file = CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                              OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    const bool ok = GetFileInformationByHandle(file, &stamp) != FALSE;
    CloseHandle(file);
    return ok && !(stamp.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT |
                                             FILE_ATTRIBUTE_OFFLINE)) &&
           stamp.nFileSizeHigh == 0 && stamp.nFileSizeLow <= 128u * 1024 * 1024;
}

bool SamePrefetchStamp(const BY_HANDLE_FILE_INFORMATION& a, const BY_HANDLE_FILE_INFORMATION& b)
{
    return a.dwVolumeSerialNumber == b.dwVolumeSerialNumber &&
           a.nFileIndexHigh == b.nFileIndexHigh && a.nFileIndexLow == b.nFileIndexLow &&
           a.nFileSizeHigh == b.nFileSizeHigh && a.nFileSizeLow == b.nFileSizeLow &&
           CompareFileTime(&a.ftLastWriteTime, &b.ftLastWriteTime) == 0;
}

std::atomic_flag PrefetchWorkerBusy = ATOMIC_FLAG_INIT;
std::atomic<ULONGLONG> PrefetchBytes{0};
// The low byte is the drive in use. The upper bits change at every start
// and finish so a quiet open can rule out work that started and ended during it.
std::atomic<ULONGLONG> PrefetchActivity{0};
constexpr ULONGLONG PrefetchDriveMask = 0xff;
std::atomic<ULONGLONG> NextPrefetchWarning{0};
constexpr ULONGLONG PrefetchWarningCooldownMs = 10 * 60 * 1000;
constexpr WORD AutoOrientationCommand = 0x5056;
constexpr unsigned PrefetchExtraCandidates = 8; // bound speculative enumeration per direction

bool WatchPrefetch()
{
    return PictViewPrefetchWarnings.load() && GetTickCount64() >= NextPrefetchWarning.load();
}

class PrefetchActivityScope
{
    ULONGLONG Epoch;

public:
    explicit PrefetchActivityScope(unsigned drive)
        : Epoch((PrefetchActivity.load() & ~PrefetchDriveMask) + PrefetchDriveMask + 1)
    {
        PrefetchActivity.store(Epoch | drive);
    }

    ~PrefetchActivityScope() { PrefetchActivity.store(Epoch + PrefetchDriveMask + 1); }
};

ULONGLONG PrefetchBudgetBytes()
{
    return PictView::PrefetchBudget::At(PictViewPrefetchLevel.load()).Bytes();
}

ULONGLONG AvailablePrefetchBytes()
{
    const auto budget = PrefetchBudgetBytes();
    const auto inUse = PrefetchBytes.load();
    return inUse < budget ? budget - inUse : 0;
}

bool TryChargePrefetchBytes(ULONGLONG bytes)
{
    auto inUse = PrefetchBytes.load();
    while (PictViewPrefetchEnabled.load())
    {
        const auto budget = PrefetchBudgetBytes();
        if (inUse > budget || bytes > budget - inUse)
            return false;
        if (PrefetchBytes.compare_exchange_weak(inUse, inUse + bytes))
            return true;
    }
    return false;
}
}

struct PictViewPrefetch
{
    std::basic_string<TCHAR> name;
    std::wstring widePath;
    unsigned drive = 0;
    UINT width = 0, height = 0;
    bool autoRotate = false;
    HMODULE exif = nullptr;
    std::atomic<bool> canceled{false};
    std::atomic<bool> ready{false};
    std::atomic<bool> occupiesSlot{false};

    // Owned by the worker until ready is published. No pointer to a window.
    BY_HANDLE_FILE_INFORMATION stamp{};
    Backend::PreparedImage image{nullptr, [](void*) {}};
    BOOL mirrorHor = FALSE, mirrorVert = FALSE;
    ULONGLONG chargedBytes = 0;
    ULONGLONG requiredBytes = 0; // reservation that did not fit, published with ready
    // Written only by the viewer. The worker never reads these fields.
    LPPVHandle displayedHandle = nullptr;
    bool presented = false;
    bool recentlyDisplayed = false;

    ULONGLONG Bytes(void* prepared) const
    {
        return Backend::PreparedBytes(prepared) + sizeof(*this) +
               name.capacity() * sizeof(TCHAR) + widePath.capacity() * sizeof(wchar_t);
    }

    ~PictViewPrefetch()
    {
        ReleaseImage();
    }

    void ReleaseImage()
    {
        image.reset();
        occupiesSlot.store(false);
        PrefetchBytes.fetch_sub(chargedBytes);
        chargedBytes = 0;
    }
};

namespace
{
std::shared_ptr<PictViewPrefetch> MakePrefetchJob(LPCTSTR name)
{
#ifdef _UNICODE
    std::wstring path = name;
#else
    std::wstring path = PluginMultiByteToWidePath(name, CP_UTF8);
#endif
    const size_t drive = path.rfind(L"\\\\?\\", 0) == 0 ? 4 : 0;
    if (path.size() <= drive + 3 || path[drive + 1] != L':' || path[drive + 2] != L'\\' ||
        GetDriveTypeW(path.substr(drive, 3).c_str()) != DRIVE_FIXED)
        return {};

    auto job = std::make_shared<PictViewPrefetch>();
    job->name = name;
    job->drive = static_cast<unsigned>(towupper(path[drive]));
    job->widePath = path.size() >= MAX_PATH ? PluginPathAddExtendedPrefixW(path.c_str()) : std::move(path);
    job->autoRotate = G.AutoRotate != FALSE;
    return job;
}

struct PrefetchWorkReservation
{
    ULONGLONG bytes = 0;
    ULONGLONG deniedBytes = 0;

    ~PrefetchWorkReservation() { PrefetchBytes.fetch_sub(bytes); }

    static bool Reserve(void* context, ULONGLONG bytes)
    {
        auto& reservation = *static_cast<PrefetchWorkReservation*>(context);
        if (!TryChargePrefetchBytes(bytes))
        {
            reservation.deniedBytes = bytes;
            return false;
        }
        reservation.bytes = bytes;
        return true;
    }

    // Convert the worker's reservation to the size measured on completion.
    bool TransferTo(PictViewPrefetch& job, ULONGLONG actual)
    {
        if (actual > bytes && !TryChargePrefetchBytes(actual - bytes))
            return false;
        if (actual < bytes)
            PrefetchBytes.fetch_sub(bytes - actual);
        job.chargedBytes = actual;
        bytes = 0;
        return true;
    }
};

struct PrefetchCandidate
{
    std::shared_ptr<PictViewPrefetch> job;
    unsigned side;
    bool existing;
    bool keepForReturn;
};

class PrefetchThread : public CThread
{
    std::vector<PrefetchCandidate> Candidates;
    unsigned PerDirection;

    static void Prepare(Backend& backend, PictViewPrefetch& job)
    {
        if (job.canceled.load())
            return;
        const PrefetchActivityScope activity(job.drive);
        if (!ReadPrefetchStamp(job.widePath, job.stamp))
            return;

        PVImageInfo info{};
        PrefetchWorkReservation reservation;
        auto image = backend.DecodeForPrefetch(job.widePath, info, PrefetchBudgetBytes(),
                                               job.width, job.height, job.stamp.nFileSizeLow,
                                               PrefetchWorkReservation::Reserve, &reservation);
        if (!image)
        {
            job.requiredBytes = reservation.deniedBytes;
            return;
        }
        if (job.canceled.load())
            return;

        const int orientation = GetImageAutoOrientation(job.name.c_str(), info, job.exif);
        DWORD rotation = 0;
        if (orientation >= 5 && orientation <= 7)
            rotation = PVCF_ROTATE90CW;
        else if (orientation == 8)
            rotation = PVCF_ROTATE90CCW;
        job.mirrorHor = orientation == 2 || orientation == 3 || orientation == 5;
        job.mirrorVert = orientation == 3 || orientation == 4 || orientation == 7;

        BY_HANDLE_FILE_INFORMATION after{};
        if (job.canceled.load() ||
            !Backend::PrepareForTransfer(image.get(), rotation, job.width, job.height) ||
            !ReadPrefetchStamp(job.widePath, after) || !SamePrefetchStamp(job.stamp, after))
            return;

        if (!job.canceled.load() && PictViewPrefetchEnabled.load() &&
            reservation.TransferTo(job, job.Bytes(image.get())))
            job.image = std::move(image);
    }

public:
    PrefetchThread(const std::vector<PrefetchCandidate>& candidates, unsigned perDirection)
        : CThread("PictView Prefetch"), Candidates(candidates), PerDirection(perDirection) {}

    unsigned Body() override
    {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
        Backend backend;
        unsigned remaining[] = {PerDirection, PerDirection};
        for (auto& candidate : Candidates)
        {
            auto job = std::move(candidate.job);
            auto& slots = remaining[candidate.side];
            if (candidate.existing)
            {
                if (!job->canceled.load() && job->occupiesSlot.load())
                {
                    if (slots)
                        --slots;
                    else if (!candidate.keepForReturn)
                        job->canceled.store(true);
                }
                continue;
            }
            if (slots && !job->canceled.load())
            {
                try
                {
                    Prepare(backend, *job);
                }
                catch (...)
                {
                    // A speculative open must never interrupt normal navigation.
                }
                // A recognized candidate that needs a memory retry still
                // takes a slot. Unreadable or unsupported candidates do not.
                if (!job->canceled.load() && (job->image || job->requiredBytes))
                {
                    job->occupiesSlot.store(true);
                    --slots;
                }
            }
            job->ready.store(true, std::memory_order_release);
        }
        PrefetchWorkerBusy.clear();
        return 0;
    }
};

// The caller holds the worker slot. Ownership of that slot passes to Body
// on success and is returned here on failure.
bool LaunchPrefetchWorker(const std::vector<PrefetchCandidate>& candidates, unsigned perDirection)
{
    PrefetchThread* thread = nullptr;
    try
    {
        thread = std::make_unique<PrefetchThread>(candidates, perDirection).release();
        if (thread->Create(ThreadQueue))
            return true;
    }
    catch (...)
    {
    }
    delete thread;
    PrefetchWorkerBusy.clear();
    return false;
}
}

void CRendererWindow::ResetPrefetch()
{
    if (HWindow)
        KillTimer(HWindow, PREFETCH_TIMER_ID);
    for (const auto& job : Prefetch)
        job->canceled.store(true);
    PriorityPrefetch.clear();
    Prefetch.clear();
}

void CRendererWindow::SchedulePrefetch()
{
    if (PictViewPrefetchEnabled.load() && PVHandle && FileName && *FileName != '<' &&
        (!PrefetchMonitor.NeedsQuietOpen() || !WatchPrefetch()) &&
        EnumFilesSourceUID >= 0 && !PVSequence && !HasInteractivePreview() &&
        (G.ZoomType == eShrinkToFit || G.ZoomType == eZoomFullScreen))
        SetTimer(HWindow, PREFETCH_TIMER_ID, 120, nullptr);
}

void CRendererWindow::StartPrefetch()
{
    if (!PictViewPrefetchEnabled.load() || !ImageLoaded || Loading || PVSequence ||
        (PrefetchMonitor.NeedsQuietOpen() && WatchPrefetch()) ||
        !PVHandle || !FileName || *FileName == '<' || EnumFilesSourceUID < 0 || HasInteractivePreview() ||
        (G.ZoomType != eShrinkToFit && G.ZoomType != eZoomFullScreen) ||
        IsIconic(Viewer->HWindow) || GetCapture())
        return;

    if (!PriorityPrefetch.empty())
    {
        RetryPriorityPrefetch();
        return;
    }

    try
    {
        RECT viewport{};
        GetClientRect(HWindow, &viewport);
        if (viewport.right <= 0 || viewport.bottom <= 0)
            return;

        using Name = std::basic_string<TCHAR>;
        struct Cursor
        {
            int index;
            Name name;
            bool more = true;
        };
        Cursor cursors[] = {{EnumFilesCurrentIndex, FileName}, {EnumFilesCurrentIndex, FileName}};
        struct Neighbor
        {
            Name name;
            unsigned side;
        };
        std::vector<Neighbor> neighbors;
        const auto limit = PictView::PrefetchBudget::At(PictViewPrefetchLevel.load());
        for (unsigned distance = 0; distance < limit.PerDirection + PrefetchExtraCandidates; ++distance)
        {
            for (unsigned side = 0; side < 2; ++side)
            {
                const bool previous = PrefetchPrevious != (side != 0);
                auto& cursor = cursors[previous];
                if (!cursor.more)
                    continue;
                auto enumerate = previous ? PictViewGetPreviousFileName : PictViewGetNextFileName;
                BOOL exhausted = FALSE, busy = FALSE;
                Name target;
                cursor.more = enumerate(EnumFilesSourceUID, &cursor.index, cursor.name.c_str(), TRUE, TRUE,
                                        target, &exhausted, &busy) && target != cursor.name && target != FileName;
                if (busy)
                {
                    SchedulePrefetch();
                    return;
                }
                if (cursor.more)
                {
                    cursor.name = target;
                    if (std::none_of(neighbors.begin(), neighbors.end(), [&](const auto& entry) { return entry.name == target; }))
                        neighbors.push_back({std::move(target), side});
                }
            }
            if (!cursors[0].more && !cursors[1].more)
                break;
        }

        const bool autoRotate = G.AutoRotate != FALSE;
        Prefetch.erase(std::remove_if(Prefetch.begin(), Prefetch.end(), [&](const auto& job) {
            if (!job->canceled.load() && job->autoRotate == autoRotate && (job->recentlyDisplayed ||
                std::any_of(neighbors.begin(), neighbors.end(), [&](const auto& entry) { return entry.name == job->name; })))
                return false;
            job->canceled.store(true);
            return true;
        }), Prefetch.end());

        std::vector<std::shared_ptr<PictViewPrefetch>> jobs;
        std::vector<PrefetchCandidate> candidates;
        std::vector<std::shared_ptr<PictViewPrefetch>> priority;
        for (const auto& neighbor : neighbors)
        {
            const auto existing = std::find_if(Prefetch.begin(), Prefetch.end(),
                                               [&](const auto& job) { return job->name == neighbor.name; });
            if (existing != Prefetch.end())
            {
                candidates.push_back({*existing, neighbor.side, true, (*existing)->recentlyDisplayed});
                if (neighbor.side == neighbors.front().side)
                    priority.push_back(*existing);
                continue;
            }
            auto job = MakePrefetchJob(neighbor.name.c_str());
            if (!job)
                continue;
            job->width = static_cast<UINT>(viewport.right);
            job->height = static_cast<UINT>(viewport.bottom);
            job->autoRotate = autoRotate;
            candidates.push_back({job, neighbor.side, false, false});
            if (neighbor.side == neighbors.front().side)
                priority.push_back(job);
            jobs.push_back(std::move(job));
        }
        if (jobs.empty() || !AvailablePrefetchBytes())
            return;
        if (autoRotate)
        {
            if (!InitEXIF(HWindow, TRUE))
                return;
            for (auto& job : jobs)
                job->exif = EXIFLibrary;
        }

        Prefetch.reserve(Prefetch.size() + jobs.size());
        if (PrefetchWorkerBusy.test_and_set())
        {
            SchedulePrefetch();
            return;
        }
        if (!LaunchPrefetchWorker(candidates, limit.PerDirection))
            return;
        Prefetch.insert(Prefetch.end(), jobs.begin(), jobs.end());
        if (!priority.empty())
        {
            PriorityPrefetch = std::move(priority);
            SchedulePrefetch();
        }
    }
    catch (...)
    {
        // Continue to use the ordinary open path after allocation failure.
    }
}

void CRendererWindow::RetryPriorityPrefetch()
{
    std::shared_ptr<PictViewPrefetch> priority;
    for (const auto& candidate : PriorityPrefetch)
    {
        if (candidate->canceled.load())
            continue;
        if (!candidate->ready.load(std::memory_order_acquire))
        {
            SchedulePrefetch();
            return;
        }
        if (candidate->occupiesSlot.load())
        {
            priority = candidate;
            break;
        }
    }
    if (!priority || !priority->requiredBytes)
    {
        PriorityPrefetch.clear();
        return;
    }

    // Wait for the first pass to release its work reservation. The closest
    // candidate gets one retry when a ready, less useful entry can fund it.
    if (PrefetchWorkerBusy.test_and_set())
    {
        SchedulePrefetch();
        return;
    }
    const auto canEvict = [](const auto& entry) {
        return !entry->recentlyDisplayed && entry->ready.load(std::memory_order_acquire) && entry->image;
    };
    const auto required = priority->requiredBytes;
    auto recoverable = AvailablePrefetchBytes();
    for (const auto& entry : Prefetch)
        if (canEvict(entry))
            recoverable += entry->chargedBytes;
    if (recoverable < required)
    {
        PriorityPrefetch.clear();
        PrefetchWorkerBusy.clear();
        return;
    }

    while (AvailablePrefetchBytes() < required)
    {
        const auto victim = std::find_if(Prefetch.rbegin(), Prefetch.rend(), canEvict);
        if (victim == Prefetch.rend())
            break;
        (*victim)->ReleaseImage();
        Prefetch.erase(std::prev(victim.base()));
    }
    std::vector<PrefetchCandidate> candidates;
    try
    {
        candidates.push_back({priority, 0, false, false});
    }
    catch (...)
    {
        PriorityPrefetch.clear();
        PrefetchWorkerBusy.clear();
        return;
    }
    priority->requiredBytes = 0;
    priority->ready.store(false, std::memory_order_relaxed);
    priority->occupiesSlot.store(false);
    if (!LaunchPrefetchWorker(candidates, 1))
        priority->ready.store(true, std::memory_order_release);
    PriorityPrefetch.clear();
}

LPPVHandle CRendererWindow::TakePrefetch(LPCTSTR name)
{
    auto entry = std::find_if(Prefetch.begin(), Prefetch.end(), [&](const auto& job) { return job->name == name; });
    if (entry == Prefetch.end())
        return nullptr;

    auto job = std::move(*entry);
    Prefetch.erase(entry);
    if (job->canceled.exchange(true) || !PictViewPrefetchEnabled.load() || !job->ready.load(std::memory_order_acquire) ||
        !job->image || job->autoRotate != (G.AutoRotate != FALSE))
        return nullptr;

    BY_HANDLE_FILE_INFORMATION current{};
    if (!ReadPrefetchStamp(job->widePath, current) || !SamePrefetchStamp(job->stamp, current))
        return nullptr;

    fMirrorHor = job->mirrorHor;
    fMirrorVert = job->mirrorVert;
    auto handle = Backend::AdoptPrefetch(job->image, pvii);
    job->ReleaseImage();
    // The old entry may still be in a worker's lookahead plan. The active
    // image needs a fresh entry so that plan cannot cancel it after parking.
    try
    {
        auto displayed = std::make_shared<PictViewPrefetch>();
        displayed->name = job->name;
        displayed->widePath = job->widePath;
        displayed->autoRotate = job->autoRotate;
        displayed->stamp = job->stamp;
        displayed->displayedHandle = handle;
        DisplayedPrefetch = std::move(displayed);
    }
    catch (...)
    {
        // Displaying the prepared image does not depend on retaining it again.
    }
    return handle;
}

void CRendererWindow::ParkDisplayedImage(const std::shared_ptr<PictViewPrefetch>& job, LPPVHandle& image,
                                         BOOL mirrorHor, BOOL mirrorVert)
{
    if (!job || !job->presented || job->displayedHandle != image || !FileName || job->name != FileName ||
        !PictViewPrefetchEnabled.load() || job->autoRotate != (G.AutoRotate != FALSE) ||
        (G.ZoomType != eShrinkToFit && G.ZoomType != eZoomFullScreen) || !Backend::CanParkPrefetch(image))
        return;

    auto prepared = Backend::ParkPrefetch(image);
    image = nullptr;
    const auto bytes = job->Bytes(prepared.get());
    if (bytes > PrefetchBudgetBytes())
        return;

    try
    {
        Prefetch.reserve(Prefetch.size() + 1);
    }
    catch (...)
    {
        return;
    }

    // The image we just left is more useful than a speculative neighbor.
    // Ready entries can release their bytes immediately after publication.
    while (!TryChargePrefetchBytes(bytes))
    {
        const auto victim = std::find_if(Prefetch.rbegin(), Prefetch.rend(), [](const auto& entry) {
            return entry->ready.load(std::memory_order_acquire) && entry->image;
        });
        if (victim == Prefetch.rend() || !PictViewPrefetchEnabled.load())
            return;
        (*victim)->ReleaseImage();
        Prefetch.erase(std::prev(victim.base()));
    }

    for (auto& entry : Prefetch)
        entry->recentlyDisplayed = false;
    job->chargedBytes = bytes;
    job->mirrorHor = mirrorHor;
    job->mirrorVert = mirrorVert;
    job->image = std::move(prepared);
    job->recentlyDisplayed = true;
    job->occupiesSlot.store(true);
    job->ready.store(true, std::memory_order_release);
    Prefetch.insert(Prefetch.begin(), job);
}

inline int sgn(int x)
{
    if (x < 0)
        return -1;
    if (x > 0)
        return 1;
    return 0;
}

void NormalizeRect(RECT* r)
{
    if (r->left > r->right)
    {
        int tmp = r->left;
        r->left = r->right;
        r->right = tmp;
    }
    if (r->top > r->bottom)
    {
        int tmp = r->top;
        r->top = r->bottom;
        r->bottom = tmp;
    }
}

// Path to focus, used by menu File/Focus
TCHAR Focus_Path[MAX_PATH];

// Used by SaveAs dlg to get the current path in the source(=active) panel
HWND ghSaveAsWindow = NULL;

//****************************************************************************
//
// CRendererWindow
//

CRendererWindow::CRendererWindow(int enumFilesSourceUID, int enumFilesCurrentIndex)
    : CWindow(ooStatic)
{
    Viewer = NULL;
    PVHandle = NULL;
    PVSequence = NULL;
    ImageLoaded = DoNotAttempToLoad = Loading = FALSE;
    fMirrorHor = fMirrorVert = FALSE;
    pvii.Width = pvii.Height = (DWORD)CW_USEDEFAULT;
    Comment = NULL;
    XStart = YStart = 0;
    XStretchedRange = YStretchedRange = XRange = YRange = 0;
    ZoomFactor = 0;
    ZoomIndex = 0;
    FileName = NULL;
    PipWindow = NULL;
    CurrTool = RT_HAND;
    HiddenCursor = FALSE;
    CanHideCursor = TRUE;
    Capturing = FALSE;
    HAreaBrush = NULL;
    EnumFilesSourceUID = enumFilesSourceUID;
    EnumFilesCurrentIndex = enumFilesCurrentIndex;
    PageWidth = PageHeight = 0;
    ZeroMemory(&ClientRect, sizeof(ClientRect));
    InvalidateCage(&SelectRect);
    bDrawCageRect = TRUE;
    inWMSizeCnt = 0;
    pPrintDlg = NULL;

    SavedZoomParams = FALSE;
    SavedZoomType = eZoomGeneral;
    SavedZoomFactor = 0;
    SavedXScrollPos = 0;
    SavedYScrollPos = 0;

    BrushOrg = 0;
    BeginDragDrop = FALSE;
    ShiftKeyDown = FALSE;
    ScrollTimerIsRunning = FALSE;
    bEatSBTextOnce = FALSE;

    InvalidateCage(&TmpCageRect);
}

CRendererWindow::~CRendererWindow()
{
    ResetPrefetch();
    PictView::Perf::Finish(this, "closed");
    if (pPrintDlg != NULL)
        delete pPrintDlg;
    if (FileName != NULL)
        SalamanderGeneral->Free(FileName);
    if (HAreaBrush != NULL)
        DeleteObject(HAreaBrush);
    FreeComment();
}

static std::wstring PictViewTitleText(LPCTSTR text, BOOL filePath = FALSE)
{
#ifdef _UNICODE
    return text != NULL ? text : L"";
#else
    return PluginMultiByteToWidePath(text, filePath ? CP_UTF8 : CP_ACP);
#endif
}

template<typename... Args>
static std::wstring PictViewFormatTitle(LPCTSTR format, Args... args)
{
    std::wstring wideFormat = PictViewTitleText(format);
    int count = _scwprintf(wideFormat.c_str(), args...);
    if (count < 0) return std::wstring();
    std::wstring text(static_cast<size_t>(count) + 1, L'\0');
    swprintf_s(&text[0], text.size(), wideFormat.c_str(), args...);
    text.resize(count);
    return text;
}

static void SetPictViewTitle(HWND window, const std::wstring& title)
{
    SetWindowTextW(window, title.c_str());
}

void CRendererWindow::SetTitle()
{
    std::wstring buff;
    std::wstring pluginName = PictViewTitleText(LoadStr(IDS_PLUGINNAME));

    if (PVHandle != NULL && HasInteractivePreview())
    {
        LPTSTR fname = FileName;
        if (!G.bShowPathInTitle && _tcsrchr(FileName, '\\'))
        {
            fname = (LPTSTR)_tcsrchr(FileName, '\\') + 1;
        }
        buff = PictViewFormatTitle(LoadStr(IDS_TITLE_3D), PictViewTitleText(fname, TRUE).c_str(), pluginName.c_str());
        SetPictViewTitle(Viewer->HWindow, buff);
        return;
    }

    if (PVHandle != NULL)
    {
        TCHAR colors[30];
        LPTSTR fname = FileName;
        int width, height, id, nColors;
        ;

        if ((pvii.cbSize >= sizeof(pvii)) && (pvii.Format == PVF_GIF) && pvii.FSI)
        {
            width = pvii.FSI->GIF.ScreenWidth;
            height = pvii.FSI->GIF.ScreenHeight;
        }
        else
        {
            width = pvii.Width;
            height = pvii.Height;
        }

        if (!G.bShowPathInTitle && _tcsrchr(FileName, '\\'))
        {
            fname = (LPTSTR)_tcsrchr(FileName, '\\') + 1;
        }
        id = IDS_NCOLORS;
        nColors = pvii.Colors; // the defaults
        switch (pvii.Colors)
        {
        case PV_COLOR_HC15:
            nColors = 32768;
            break;
        case PV_COLOR_HC16:
            nColors = 65536;
            break;
        case PV_COLOR_TC24:
        case PV_COLOR_TC32:
            if (pvii.ColorModel == PVCM_CMYK)
                id = IDS_NCOLORS_CMYK;
            else if (pvii.ColorModel == PVCM_CIELAB)
                id = IDS_NCOLORS_LAB;
            else
                nColors = 16777216;
            break;
        }
        if (IDS_NCOLORS == id)
        {
            TCHAR fmt[32];
            CQuadWord clrs(nColors, 0);
            SalamanderGeneral->ExpandPluralString(fmt, sizeof(fmt), LoadStr(id), 1, &clrs);
            _stprintf(colors, fmt, nColors);
        }
        else
        {
            _stprintf(colors, LoadStr(id), nColors);
        }
        if (pvii.NumOfImages == 1)
            buff = PictViewFormatTitle(LoadStr(IDS_TITLE), PictViewTitleText(fname, TRUE).c_str(), width, height,
                         PictViewTitleText(colors).c_str(), (int)(ZoomFactor / (ZOOM_SCALE_FACTOR / 100)), pluginName.c_str());
        else
            buff = PictViewFormatTitle(LoadStr(IDS_TITLE_MULTI), PictViewTitleText(fname, TRUE).c_str(), width, height,
                         PictViewTitleText(colors).c_str(), pvii.CurrentImage + 1, pvii.NumOfImages, (int)(ZoomFactor / (ZOOM_SCALE_FACTOR / 100)), pluginName.c_str());
    }
    else
        buff = pluginName;
    SetPictViewTitle(Viewer->HWindow, buff);
}

BOOL CRendererWindow::HasInteractivePreview() const
{
    return PVHandle != NULL && PVW32DLL.HasInteractivePreview != nullptr &&
           PVW32DLL.HasInteractivePreview(PVHandle);
}

BOOL CRendererWindow::OnFileOpen(LPCTSTR defaultDirectory)
{
    TCHAR file[MAX_PATH] = _T("");
    OPENFILENAME ofn;
    memset(&ofn, 0, sizeof(OPENFILENAME));
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = HWindow;
    // I tried stuffing all extensions into the filter, but the filter stopped working.
    // MSDN mentions no limit. IrfanView handles it like this.
    TCHAR filterStr[1000];
    lstrcpyn(filterStr, LoadStr(IDS_OPENFILTER), SizeOf(filterStr));
    LPTSTR s = filterStr;
    ofn.lpstrFilter = s;
    while (*s != 0) // create a double-null-terminated list
    {
        if (*s == '|')
            *s = 0;
        s++;
    }
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.nFilterIndex = 1;
    ofn.lpstrInitialDir = defaultDirectory;
    ofn.Flags = OFN_HIDEREADONLY | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    if (SalamanderGeneral->SafeGetOpenFileName(&ofn))
    {
        EnumFilesSourceUID = -1;
        OpenFile(file, -1, NULL);
    }
    return TRUE;
} /* CRendererWindow::OnFileOpen */

BOOL CRendererWindow::OpenFile(LPCTSTR name, int showCmd, HBITMAP hBmp, bool navigation)
{
    CALL_STACK_MESSAGE2(_T("CViewerWindow::OpenFile(%s)"), name);
    PictView::Perf::BeginOpen(this);
    PictView::Perf::Scope performanceOpen(PictView::Perf::Phase::Open);

    PVCODE code;
    LPPVHandle OldPVHandle = PVHandle;
    const auto oldDisplayedPrefetch = std::move(DisplayedPrefetch);
    PriorityPrefetch.clear();
    const BOOL oldMirrorHor = fMirrorHor, oldMirrorVert = fMirrorVert;
    ++ImageGeneration;
    SlowPrefetchOfferPending = false;
    PendingAutoCommands = 0;
    AutoTimingCookie = 0;
    PVOpenImageExInfo oiei;
#ifdef _UNICODE
    std::string nameA;
#endif

    if (showCmd != -1)
    {
        ZoomType = G.ZoomType;
    }
    else
    {
        // Opening image in an already open window
        // Don't switch to full screen if currently not in full screen although it's the default
        ZoomType = (G.ZoomType == eZoomFullScreen)
                       ? ((ZoomType == eZoomFullScreen) ? eZoomFullScreen : eShrinkToFit)
                       : G.ZoomType;
    }
    fMirrorHor = fMirrorVert = FALSE;
    InvalidateCage(&SelectRect);

    memset(&oiei, 0, sizeof(oiei));
    oiei.cbSize = sizeof(oiei);
    if (hBmp)
    {
        oiei.Flags = PVOF_ATTACH_TO_HANDLE;
        oiei.Handle = hBmp;
    }
    else
    {
#ifdef _UNICODE
        nameA = PluginWideToMultiBytePath(name, CP_UTF8);
        oiei.FileName = nameA.c_str();
#else
        oiei.FileName = name;
#endif
    }
    FreeComment();
    PVHandle = navigation && !hBmp ? TakePrefetch(name) : nullptr;
    AutoOrientationPrepared = PVHandle != nullptr;
    if (!navigation || !PictViewPrefetchEnabled.load())
    {
        ResetPrefetch();
        PrefetchPrevious = false;
    }
    else
    {
        Prefetch.erase(std::remove_if(Prefetch.begin(), Prefetch.end(), [](const auto& job) {
            return job->ready.load(std::memory_order_acquire) && !job->image;
        }), Prefetch.end());
    }
    if (!AutoOrientationPrepared && !hBmp && EnumFilesSourceUID >= 0 && PictViewPrefetchEnabled.load() &&
        (G.ZoomType == eShrinkToFit || G.ZoomType == eZoomFullScreen))
    {
        try
        {
            auto proposed = MakePrefetchJob(name);
            if (proposed && ReadPrefetchStamp(proposed->widePath, proposed->stamp))
                DisplayedPrefetch = std::move(proposed);
        }
        catch (...)
        {
            // Ordinary opening still works if cache bookkeeping fails.
        }
    }
    const bool measurePrefetch = navigation && !AutoOrientationPrepared && DisplayedPrefetch && WatchPrefetch();
    const ULONGLONG openStart = measurePrefetch ? GetTickCount64() : 0;
    const ULONGLONG activityAtOpen = measurePrefetch ? PrefetchActivity.load() : 0;
    code = AutoOrientationPrepared ? PVC_OK : PVW32DLL.PVOpenImageEx(&PVHandle, &oiei, &pvii, sizeof(pvii));
    if (measurePrefetch && code == PVC_OK && Backend::CanParkPrefetch(PVHandle))
    {
        using namespace PictView::PrefetchHealth;
        const auto drive = DisplayedPrefetch->drive;
        const auto activeDrive = activityAtOpen & PrefetchDriveMask;
        const auto activity = activeDrive == drive ? Activity::SameDrive :
                              activeDrive == 0 && activityAtOpen == PrefetchActivity.load() ? Activity::Quiet :
                              Activity::Unclear;
        const bool wasProbing = PrefetchMonitor.NeedsQuietOpen();
        SlowPrefetchOfferPending = PrefetchMonitor.Observe({
            drive, static_cast<unsigned>(pvii.Format), static_cast<ULONGLONG>(pvii.Width) * pvii.Height,
            pvii.FileSize, GetTickCount64() - openStart, activity});
        if (PrefetchMonitor.NeedsQuietOpen() && !wasProbing)
        {
            // Let the current read finish, then leave the drive quiet for
            // the next uncached open. Already prepared images stay usable.
            KillTimer(HWindow, PREFETCH_TIMER_ID);
            for (const auto& job : Prefetch)
                if (!job->ready.load(std::memory_order_acquire))
                    job->canceled.store(true);
        }
    }
    else if (!AutoOrientationPrepared && (!measurePrefetch || code == PVC_OK))
        PrefetchMonitor = {};

    if (code == PVC_OK)
    {
        if (DisplayedPrefetch)
        {
            if (pvii.HorDPI && pvii.VerDPI && pvii.HorDPI != pvii.VerDPI)
                DisplayedPrefetch.reset();
            else
                DisplayedPrefetch->displayedHandle = PVHandle;
        }
        PictView::Perf::SetImageSize(pvii.Width, pvii.Height);
        PictView::Perf::SetFileBytes(pvii.FileSize);
        if (hBmp || (pvii.Flags & PVFF_IMAGESEQUENCE) || pvii.NumOfImages != 1 || HasInteractivePreview())
            PictView::Perf::Finish(this, "unsupported_kind");
        DuplicateComment();
        if (hBmp)
        {
            // we must be able to delete the bitmap, therefore we read it right here
            CALL_STACK_MESSAGE1("PVW32DLL.PVReadImage");
            code = PVW32DLL.PVReadImage2(PVHandle, 0, NULL, NULL, 0, 0);
            DeleteObject(hBmp);
            if (PVSequence)
            {
                KillTimer(HWindow, IMGSEQ_TIMER_ID);
            }
            PVCurImgInSeq = PVSequence = NULL;
        }

        if ((pvii.Flags & PVFF_IMAGESEQUENCE) && (pvii.Format == PVF_GIF))
        {
            // Patch: Width/Height describe the first frame, but we need total image-screen size
            // to be able init XStretchedRange, XStart, ZoomFactor etc.
            pvii.Width = pvii.FSI->GIF.ScreenWidth;
            pvii.Height = pvii.FSI->GIF.ScreenHeight;
        }
    }
    else
    {
        if (hBmp)
            DeleteObject(hBmp);
    }
    if (showCmd != -1)
    {
        // just opening the window -> must show
        DWORD tmp = pvii.Width;
        LPPVHandle tmp2 = PVHandle;

        pvii.Width = CW_USEDEFAULT; // to prevent WM_SIZE from modifying scrollbars
        PVHandle = NULL;            // to prevent WM_PAINT handler from calling PVReaDImage
        if (code == PVC_OK)
        {
            if (G.WindowPos != WINDOW_POS_SAME)
            {
                RECT r;
                int winWidth, winHeight;

                winWidth = tmp + G.TotalNCWidth;
                winHeight = pvii.Height + G.TotalNCHeight;
                // Rebar always includes the menu and may also include the toolbar (if visible)
                GetWindowRect(Viewer->HRebar, &r);
                winHeight += r.bottom - r.top;

                if (G.StatusbarVisible && Viewer->StatusBar)
                {
                    GetWindowRect(Viewer->StatusBar->HWindow, &r);
                    winHeight += r.bottom - r.top;
                }

                GetWindowRect(Viewer->HWindow, &r); // initially same as Salamander's window

                if (G.WindowPos == WINDOW_POS_LARGER)
                {
                    // do not make window smaller than Salamander's window
                    winWidth = max(winWidth, r.right - r.left);
                    winHeight = max(winHeight, r.bottom - r.top);
                }
                // center image against the Salamander's window
                r.left -= (winWidth - (int)(r.right - r.left)) / 2;
                r.top -= (winHeight - (int)(r.bottom - r.top)) / 2;

                r.right = r.left + winWidth;
                r.bottom = r.top + winHeight;

                SalamanderGeneral->MultiMonEnsureRectVisible(&r, FALSE);

                SetWindowPos(Viewer->HWindow, 0, r.left, r.top, r.right - r.left, r.bottom - r.top,
                             SWP_NOZORDER | SWP_NOREDRAW);
            }
        }
        ShowWindow(Viewer->HWindow, showCmd);
        SetForegroundWindow(Viewer->HWindow);
        UpdateWindow(Viewer->HWindow);
        pvii.Width = tmp;
        PVHandle = tmp2;
    }

    if (code != PVC_OK)
    {
        DisplayedPrefetch.reset();
        PictView::Perf::Finish(this, "open_failed");
        TCHAR errText[SAL_MAX_PATH + 100];
        _sntprintf_s(errText, SizeOf(errText), _TRUNCATE, LoadStr(IDS_ERROR_OPENING), name, PVW32DLL.PVGetErrorText(code));
        SalamanderGeneral->SalMessageBox(HWindow, errText, LoadStr(IDS_ERRORTITLE), MB_ICONEXCLAMATION);
        // In case the new file is not recognized, we keep the old one
        if (PVHandle != NULL)
            PVW32DLL.PVCloseImage(PVHandle);
        PVHandle = OldPVHandle;
        //XRange = YRange = 0;
    }
    else
    {
        if (navigation)
            ParkDisplayedImage(oldDisplayedPrefetch, OldPVHandle, oldMirrorHor, oldMirrorVert);
        if (name != FileName)
        {
            if (FileName != NULL)
            {
                SalamanderGeneral->Free(FileName);
            }
            FileName = SalamanderGeneral->DupStr(name);
        }
        if (PVSequence)
        {
            KillTimer(HWindow, IMGSEQ_TIMER_ID);
        }
        PVCurImgInSeq = PVSequence = NULL;
        CALL_STACK_MESSAGE1("PVW32DLL.PVCloseImage");
        PVW32DLL.PVCloseImage(OldPVHandle);
        SetScrollPos(HWindow, SB_VERT, 0, FALSE);
        SetScrollPos(HWindow, SB_HORZ, 0, FALSE);
        Canceled = DoNotAttempToLoad = Loading = FALSE;
        if (hBmp)
        {
            TryEnterHandToolMode();
            ImageLoaded = TRUE;
        }
        else
        {
            ImageLoaded = FALSE;
        }
        XStart = YStart = 0;
        XStretchedRange = XRange = max(1, pvii.Width);
        if (pvii.HorDPI && pvii.VerDPI)
        {
            YRange = pvii.Height * pvii.HorDPI / pvii.VerDPI;
        }
        else
        {
            YRange = pvii.Height;
        }
        YStretchedRange = YRange;
        ZoomFactor = ZOOM_SCALE_FACTOR;
    }
    SetTitle();

    if ((code == PVC_OK) && (hBmp == NULL))
    {
        std::vector<TCHAR> historyPath(name, name + _tcslen(name) + 1);
        LPTSTR path = &historyPath[0];
        // we must not pass 'name' directly to AddToHistory, because it may already come from history
        // and that would lead to a conflict when moving entries
        AddToHistory(TRUE, path);
        LPTSTR s = _tcsrchr(path, '\\');
        if (s != NULL)
        {
            if (s == path + 2) // drives C:\, D:\, ... keep the slash and terminate just after it
                s++;
            *s = 0;
            if (path[0] != 0)
            {
                AddToHistory(FALSE, path);
            }
        }
    }

    if (PVHandle)
    {
        CALL_STACK_MESSAGE1("PVW32DLL.PVSetBkHandle");
        PVW32DLL.PVSetBkHandle(PVHandle, PictViewGetRendererTransparentColor(Viewer->IsFullScreen()));
    }
    WMSize();
    if (code == PVC_OK && HasInteractivePreview())
    {
        ImageLoaded = TRUE;
        const LONG style = GetWindowLong(HWindow, GWL_STYLE);
        if ((style & WS_CLIPCHILDREN) == 0)
        {
            SetWindowLong(HWindow, GWL_STYLE, style | WS_CLIPCHILDREN);
        }
        RECT previewRect{};
        GetClientRect(HWindow, &previewRect);
        if (PVW32DLL.ShowInteractivePreview != nullptr)
        {
            if (GetCapture() == HWindow)
            {
                ReleaseCapture();
            }
            PVW32DLL.ShowInteractivePreview(PVHandle, HWindow, &previewRect,
                                            PictViewGetRendererBackgroundColor(Viewer->IsFullScreen()));
        }
    }
    else if (HWindow != NULL)
    {
        const LONG style = GetWindowLong(HWindow, GWL_STYLE);
        if ((style & WS_CLIPCHILDREN) != 0)
        {
            SetWindowLong(HWindow, GWL_STYLE, style & ~WS_CLIPCHILDREN);
        }
    }
    UpdateInfos();
    if (code == PVC_OK)
    {
        PictView::Perf::ArmPaint(this, PVHandle);
        SchedulePrefetch();
    }
    InvalidateRect(HWindow, NULL, FALSE);

    return (code == PVC_OK);
} /* CRendererWindow::OpenFile */

BOOL IsCageValid(const RECT* r)
{
    return r->left != 0x80000000;
}

void InvalidateCage(RECT* r)
{
    r->left = 0x80000000;
}

void CRendererWindow::DrawCageRect(HDC hDC, const RECT* cageRect)
{
    if (!IsCageValid(cageRect))
        return;

    RECT r = *cageRect;
    PictureToClient((POINT*)&r.left);
    PictureToClient((POINT*)&r.right);

    NormalizeRect(&r); // normalize the rectangle to avoid GDI-specific rectangle drawing quirks

    // expand the lower-right corner so we stay on the boundary of the point from its inside
    if ((DWORD)XStretchedRange > pvii.Width) // only for zoom > 100%
    {
        r.right += (LONG)((double)XStretchedRange / (double)pvii.Width - 1.0);
        r.bottom += (LONG)((double)YStretchedRange / (double)pvii.Height - 1.0);
    }

    WORD bits[8] = {0x000F, 0x001E, 0x003C, 0x0078, // 45-degree hatching
                    0x00F0, 0x00E1, 0x00C3, 0x0087};
    HBITMAP hBrushBitmap = CreateBitmap(8, 8, 1, 1, &bits);
    HBRUSH hBrush = CreatePatternBrush(hBrushBitmap);
    HDC hDC2 = (hDC != NULL) ? hDC : GetDC(HWindow);
    SetBrushOrgEx(hDC2, 0, BrushOrg, NULL); // BrushOrg changes every 100 ms
    DeleteObject(hBrushBitmap);
    HRGN hRgn = CreateRectRgn(r.left, r.top, r.right + 1, r.bottom + 1);
    int oldROP2 = SetROP2(hDC2, R2_XORPEN);
    FrameRgn(hDC2, hRgn, hBrush, 1, 1);
    SetROP2(hDC2, oldROP2);
    DeleteObject(hRgn);
    DeleteObject(hBrush);
    if (!hDC)
        ReleaseDC(HWindow, hDC2);
}

int CRendererWindow::VScroll(int ScrollRequest, int ThumbPos)
{
    if (PageHeight > YStretchedRange) // scrollbar is not shown at all, nothing to do here
        return 0;

    int oldYPos, YPos = GetScrollPos(HWindow, SB_VERT);
    oldYPos = YPos;

    switch (ScrollRequest)
    {
    case SB_LINEDOWN:
        YPos += YLine;
        break;
    case SB_LINEUP:
        YPos -= YLine;
        break;
    case SB_PAGEDOWN:
        YPos += PageHeight;
        break;
    case SB_PAGEUP:
        YPos -= PageHeight;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        YPos = ThumbPos;
        break;
    }
    // clamp the range
    if (YPos < 0)
        YPos = 0;
    if (YPos > YStretchedRange - PageHeight)
        YPos = YStretchedRange - PageHeight;

    if (YPos != oldYPos)
    {
        DrawCageRect(NULL, &SelectRect);
        DrawCageRect(NULL, &TmpCageRect);
        SetScrollPos(HWindow, SB_VERT, YPos, TRUE);                                        // set the scrollbar position
                                                                                           //    ScrollWindow(HWindow, 0, oldYPos-YPos, NULL, NULL);//some people prefer ScrollWindowEx
        ScrollWindowEx(HWindow, 0, oldYPos - YPos, NULL, NULL, NULL, NULL, SW_INVALIDATE); // scroll the window content
        bDrawCageRect = FALSE;
        UpdateWindow(HWindow);
        bDrawCageRect = TRUE;
        DrawCageRect(NULL, &TmpCageRect);
        DrawCageRect(NULL, &SelectRect);
        Sleep(1);
    }
    return oldYPos - YPos; // return the delta
}

int CRendererWindow::HScroll(int ScrollRequest, int ThumbPos)
{
    if (PageWidth > XStretchedRange) // scrollbar is not shown at all, nothing to do here
        return 0;

    int oldXPos, XPos = GetScrollPos(HWindow, SB_HORZ);
    oldXPos = XPos;

    switch (ScrollRequest)
    {
    case SB_LINERIGHT:
        XPos += XLine;
        break;
    case SB_LINELEFT:
        XPos -= XLine;
        break;
    case SB_PAGERIGHT:
        XPos += PageWidth;
        break;
    case SB_PAGELEFT:
        XPos -= PageWidth;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        XPos = ThumbPos;
        break;
    }
    // clamp the range
    if (XPos < 0)
        XPos = 0;
    if (XPos > XStretchedRange - PageWidth)
        XPos = XStretchedRange - PageWidth;

    if (XPos != oldXPos)
    {
        DrawCageRect(NULL, &SelectRect);
        DrawCageRect(NULL, &TmpCageRect);
        SetScrollPos(HWindow, SB_HORZ, XPos, TRUE);                                        // set the scrollbar position
                                                                                           //    ScrollWindow(HWindow, oldXPos-XPos, 0, NULL, NULL);//some people prefer ScrollWindowEx
        ScrollWindowEx(HWindow, oldXPos - XPos, 0, NULL, NULL, NULL, NULL, SW_INVALIDATE); // scroll the window content
        bDrawCageRect = FALSE;
        UpdateWindow(HWindow);
        bDrawCageRect = TRUE;
        Sleep(1);
        DrawCageRect(NULL, &TmpCageRect);
        DrawCageRect(NULL, &SelectRect);
    }
    return oldXPos - XPos; // return the delta
}

void CRendererWindow::WMSize(void)
{
    RECT rect;
    UINT32 pw, oldPW = PageWidth, oldPH = PageHeight;
    int oldRX = XStretchedRange, oldRY = YStretchedRange;
    SCROLLINFO sc;

    GetClientRect(HWindow, &rect);

    CALL_STACK_MESSAGE7(_T("CRendererWindow::WMSize: pg %dx%d, str %dx%d, cl %dx%d"),
                        PageWidth, PageHeight, XStretchedRange, YStretchedRange, rect.right, rect.bottom);

    if (pvii.Width == (DWORD)CW_USEDEFAULT)
        return; // the image has not been scanned yet

    if (IsIconic(Viewer->HWindow) || !rect.right || !rect.bottom)
        return; //we are minimized -> no point of changing size; crash otherwise

    if (HasInteractivePreview())
    {
        PageWidth = rect.right;
        PageHeight = rect.bottom;
        ShowScrollBar(HWindow, SB_BOTH, FALSE);
        if (PVW32DLL.ResizeInteractivePreview != nullptr)
        {
            PVW32DLL.ResizeInteractivePreview(PVHandle, &rect);
        }
        return;
    }

    pw = PageWidth = rect.right;
    PageHeight = rect.bottom;

    inWMSizeCnt++;

    switch (ZoomType)
    {
    case eZoomOriginal:
        ZoomFactor = ZOOM_SCALE_FACTOR;
        XStretchedRange = XRange;
        YStretchedRange = YRange;
        DetermineZoomIndex();
        break;

    case eShrinkToFit:
    {
        UINT width, height;
        PictView::Wic::FitToViewport(XRange, YRange, PageWidth, PageHeight, width, height);
        XStretchedRange = static_cast<int>(width);
        YStretchedRange = static_cast<int>(height);
        ZoomFactor = (ZOOM_SCALE_FACTOR * XStretchedRange) / XRange;
        DetermineZoomIndex();
        break;
    }

    case eShrinkToWidth:
        if (!Loading)
        {
            int tmp1, tmp2;

            if (inWMSizeCnt > 5)
            {
                // Looks like we have entered infinite loop
                sc.cbSize = sizeof(sc);
                sc.fMask = SIF_RANGE | SIF_PAGE;
                GetScrollInfo(HWindow, SB_VERT, &sc);
                if (sc.nMax < (int)sc.nPage)
                { // no scroll bar visible
                    GetScrollInfo(HWindow, SB_HORZ, &sc);
                    if (sc.nMax < (int)sc.nPage)
                    { // no scroll bar visible
                        // keep the current settings - prevent stack overflow
                        inWMSizeCnt--;
                        return;
                    }
                }
            }
            XStart = 0;
            YStart = 0;
            if (XRange > PageWidth)
                XStretchedRange = PageWidth;
            else
                XStretchedRange = XRange;
            ZoomFactor = (ZOOM_SCALE_FACTOR * XStretchedRange) / XRange;
            YStretchedRange = (int)(YRange * ZoomFactor) / ZOOM_SCALE_FACTOR;
            DetermineZoomIndex();

            sc.cbSize = sizeof(sc);
            sc.fMask = SIF_RANGE | SIF_PAGE;
            GetScrollRange(HWindow, SB_VERT, &tmp1, &tmp2);
            if (tmp2 > tmp1)
            { // max > min
                // obsolete GetScrollRange returns meaningful values unlike GetScrollInfo
                GetScrollInfo(HWindow, SB_VERT, &sc);
                if (sc.nMax >= (int)sc.nPage)
                    pw += GetSystemMetrics(SM_CXVSCROLL);
            }

            tmp1 = YRange * pw / XRange;
            if ((tmp1 <= PageHeight) && (pw <= (UINT32)XRange))
            {
                PageWidth = pw;
                XStretchedRange = pw;
                YStretchedRange = tmp1;
            }
            else
            {
                tmp1 = pw - GetSystemMetrics(SM_CXVSCROLL);
                if ((YRange * tmp1 / XRange <= PageHeight) && (YRange >= PageHeight))
                {
                    PageWidth = pw;
                    YStretchedRange = PageHeight;
                    XStretchedRange = XRange * PageHeight / YRange;
                }
            }
        }
        break;
    case eZoomFullScreen:
        ZoomType = eShrinkToFit;
        if (!Viewer->IsFullScreen())
        {
            Viewer->ToggleFullScreen();
        }
        WMSize();
        inWMSizeCnt--;
        return;

    case eZoomGeneral:
    default:
        XStretchedRange = (int)((ZoomFactor * (__int64)XRange) / ZOOM_SCALE_FACTOR);
        YStretchedRange = (int)((ZoomFactor * (__int64)YRange) / ZOOM_SCALE_FACTOR);
        if (!XStretchedRange)
            XStretchedRange = 1;
        if (!YStretchedRange)
            YStretchedRange = 1;
        break;
    }
    if (!Loading)
    {
        if (CFGCenterImage)
        {
            if (XStretchedRange < PageWidth)
                XStart = (PageWidth - XStretchedRange) / 2;
            else
                XStart = 0;
            if (YStretchedRange < PageHeight)
                YStart = (PageHeight - YStretchedRange) / 2;
            else
                YStart = 0;
        }
    }

    sc.cbSize = sizeof(sc);
    sc.fMask = SIF_RANGE | SIF_PAGE;
    sc.nMin = 0;
    sc.nMax = XStretchedRange - 1;
    // I do not understand these ones - when nMin==nMax, Windows still show the scrollbar
    // and to make it worse with a one-pixel smaller thumb - beats me
    sc.nPage = PageWidth;
    if ((XStretchedRange > PageWidth) && (oldRX != XStretchedRange) && oldRX)
    { // i.e. we had a scrollbar and the window width changes
        sc.fMask |= SIF_POS;
        if (oldPW > (UINT32)oldRX)
        {
            // no scrollbar previously
            sc.nPos = (sc.nMax - PageWidth) / 2;
        }
        else
        {
            sc.nPos = (int)(((__int64)GetScrollPos(HWindow, SB_HORZ) + oldPW / 2) * XStretchedRange / oldRX - PageWidth / 2);
        }
    }
    SetScrollInfo(HWindow, SB_HORZ, &sc, TRUE /*redraw*/);
    sc.nMin = 0;
    sc.nMax = YStretchedRange - 1;
    sc.nPage = PageHeight;
    if ((YStretchedRange > PageHeight) && (oldRY != YStretchedRange) && oldRY && oldPH)
    { // i.e. we had a scrollbar and the window height changes
        sc.fMask |= SIF_POS;
        if (oldPH > (UINT32)oldRY)
        {
            // no scrollbar previously
            sc.nPos = (sc.nMax - PageHeight) / 2;
        }
        else
        {
            sc.nPos = (int)(((__int64)GetScrollPos(HWindow, SB_VERT) + oldPH / 2) * YStretchedRange / oldRY - PageHeight / 2);
        }
    }
    SetScrollInfo(HWindow, SB_VERT, &sc, TRUE /*redraw*/);
    PVW32DLL.PVSetStretchParameters(PVHandle, XStretchedRange * (1 - 2 * fMirrorHor),
                                    YStretchedRange * (1 - 2 * fMirrorVert), /*pvii.Colors == 2 ? BLACKONWHITE : */ COLORONCOLOR);
    SetTitle();
    Viewer->SetupStatusBarItems();
    Viewer->UpdateToolBar();
    inWMSizeCnt--;
}

void CRendererWindow::DetermineZoomIndex(void)
{
    __int64 zf = ZoomFactor;

    ZoomIndex = 0;

    if (zf > ZOOM_SCALE_FACTOR)
    {
        for (; zf >= 2 * ZOOM_SCALE_FACTOR; zf /= 2)
        {
            ZoomIndex += 2 * 3;
        }
        while (zf > (ZOOM_SCALE_FACTOR * ZOOM_STEP_FACT) / 1000)
        {
            ZoomIndex += 2;
            zf = (zf * 1000) / ZOOM_STEP_FACT;
        }
        if (zf > ZOOM_SCALE_FACTOR)
        {
            ZoomIndex++;
        }
    }
    else if (zf < ZOOM_SCALE_FACTOR)
    {
        //     ZoomIndex = -1;
        for (; zf <= ZOOM_SCALE_FACTOR / 2; zf *= 2)
        {
            ZoomIndex -= 2 * 3;
        }
        while (zf <= (ZOOM_SCALE_FACTOR * 1000) / ZOOM_STEP_FACT)
        {
            ZoomIndex -= 2;
            zf = (zf * ZOOM_STEP_FACT) / 1000;
        }
        if (zf < ZOOM_SCALE_FACTOR)
        {
            ZoomIndex--;
        }
    }
    /*
   if (zf != ZOOM_SCALE_FACTOR)
   if (zf > ZOOM_SCALE_FACTOR)
   {
     ZoomIndex = 1;
     for ( ; zf >= 2*ZOOM_SCALE_FACTOR; zf /= 2)
       ZoomIndex += 2*3;
     while (zf > (ZOOM_SCALE_FACTOR * ZOOM_STEP_FACT) / 1000)
     {
       ZoomIndex += 2;
       zf = (zf * 1000) / ZOOM_STEP_FACT;
     }
   }
   else
   {
     ZoomIndex = -1;
     for ( ; zf <= ZOOM_SCALE_FACTOR/2; zf *= 2)
       ZoomIndex -= 2*3;
     while (zf < (ZOOM_SCALE_FACTOR * 1000) / ZOOM_STEP_FACT)
     {
       ZoomIndex -= 2;
       zf = (zf * ZOOM_STEP_FACT) / 1000;
     }
   }
 */
}

void CRendererWindow::AdjustZoomFactor(void)
{
    int i = ZoomIndex / 2;

    ZoomFactor = ZOOM_SCALE_FACTOR;

    if (i > 0)
    {
        for (; i > 2; i -= 3)
            ZoomFactor *= 2;
        while (i-- > 0)
            ZoomFactor = (ZoomFactor * ZOOM_STEP_FACT) / 1000; /*Root[2, 3]*/
    }
    else
    {
        for (; i < -2; i += 3)
            ZoomFactor /= 2;
        while (i++ < 0)
            ZoomFactor = (ZoomFactor * 1000) / ZOOM_STEP_FACT; /*Root[2, 3]*/
    }
    if (ZoomFactor > ZOOM_MAX * ZOOM_SCALE_FACTOR)
        ZoomFactor = ZOOM_MAX * ZOOM_SCALE_FACTOR; //max factor 1000%
    if (ZoomFactor < 50)
    {
        ZoomFactor = 50;
        DetermineZoomIndex();
    }
}

void CRendererWindow::ZoomIn(void)
{
    if (!Loading && (ZoomFactor < ZOOM_MAX * ZOOM_SCALE_FACTOR))
    {
        __int64 OldZoomFactor = ZoomFactor;

        ZoomType = eZoomGeneral;
        if (ZoomIndex & 1)
            ZoomIndex++;
        else
            ZoomIndex += 2;
        AdjustZoomFactor();
        if ((ZoomFactor >= (__int64)(0.25 * ZOOM_SCALE_FACTOR)) &&
            (ZoomFactor / (ZOOM_SCALE_FACTOR / 100) == OldZoomFactor / (ZOOM_SCALE_FACTOR / 100)))
        {
            // Users don't like if the initial zoom factor is e.g. 79.375% and when they
            // hit Zoom In, a standard 79.428% zoom is obtained. From their perspective,
            // the window title still says 79% and due to the small difference the image
            // is enlarged by a single line/column or not at all.
            ZoomIndex += 2;
            AdjustZoomFactor();
        }
        WMSize();
        InvalidateRect(HWindow, NULL, FALSE);
    }
}

void CRendererWindow::ZoomOut(void)
{
    if (!Loading)
    {
        __int64 OldZoomFactor = ZoomFactor;

        ZoomType = eZoomGeneral;
        if (ZoomIndex & 1)
            ZoomIndex--;
        else
            ZoomIndex -= 2;
        AdjustZoomFactor();
        if ((ZoomFactor >= (__int64)(0.25 * ZOOM_SCALE_FACTOR)) &&
            (ZoomFactor / (ZOOM_SCALE_FACTOR / 100) == OldZoomFactor / (ZOOM_SCALE_FACTOR / 100)))
        {
            // Users don't like if the initial zoom factor is e.g. 79.499% and when they
            // hit Zoom Out, a standard 79.428% zoom is obtained. From their perspective,
            // the window title still says 79% and due to the small difference the image
            // is shrunk by a single line/column or not at all.
            ZoomIndex -= 2;
            AdjustZoomFactor();
        }
        WMSize();
        InvalidateRect(HWindow, NULL, FALSE);
    }
}

void CRendererWindow::ZoomTo(int zoomPercent)
{
    if (!Loading)
    {
        __int64 OldZoomFactor = ZoomFactor;

        if (zoomPercent < 0)
        { // we should ask via a dialog
            // CZoomDialog works with percentage values scaled with (ZOOM_SCALE_FACTOR / 100)
            // This is to allow 2 decimal digits precision
            zoomPercent = (int)ZoomFactor; //(int)((double)ZoomFactor) / (ZOOM_SCALE_FACTOR / 100);
            CZoomDialog dlg(HWindow, &zoomPercent);
            if (dlg.Execute() != IDOK)
                return;
            ZoomFactor = zoomPercent;
        }
        else
        {
            ZoomFactor = (__int64)(((double)zoomPercent / 100.0) * (ZOOM_SCALE_FACTOR / 100));
        }
        ZoomType = eZoomGeneral;
        if (ZoomFactor > ZOOM_MAX * ZOOM_SCALE_FACTOR)
        {
            ZoomFactor = ZOOM_MAX * ZOOM_SCALE_FACTOR; //max factor 1600%
        }
        if (!ZoomFactor)
        {
            ZoomFactor = 1;
        }
        DetermineZoomIndex();
        WMSize();
        InvalidateRect(HWindow, NULL, FALSE);
    }
}

void CRendererWindow::OnContextMenu(const POINT* p)
{
    CGUIMenuPopupAbstract* popup = SalamanderGUI->CreateMenuPopup();
    if (popup != NULL)
    {
        popup->LoadFromTemplate(HLanguage, PopupMenuTemplate, Viewer->Enablers,
                                Viewer->HGrayToolBarImageList, Viewer->HHotToolBarImageList);
        popup->UpdateItemsState();
        popup->Track(MENU_TRACK_RIGHTBUTTON, p->x, p->y, HWindow, NULL);
        SalamanderGUI->DestroyMenuPopup(popup);
    }
}

BOOL WINAPI ProgressProcedure(int done, void* data)
{
    //   if (GetInputState()) //any mouse/keyboard events in the queue?
    {
        MSG msg;

        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (!TranslateAccelerator(((CRendererWindow*)data)->HWindow, G.HAccel, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }

            // John, Petr: returning early before draining all messages caused
            // PictView to close under W2K and Salamander would not become active afterwards
            // Patera 2002.08.11: must be conditionally enabled to allow e.g. fast
            // browsing between pages, before the current one is fully loaded
            if (((CRendererWindow*)data)->IsCanceled())
            {
                if (msg.message == WM_COMMAND)
                {
                    WORD cmd = LOWORD(msg.wParam);
                    if (cmd == CMD_PREVPAGE ||
                        cmd == CMD_NEXTPAGE ||
                        cmd == CMD_LASTPAGE ||
                        cmd == CMD_FIRSTPAGE ||
                        cmd == CMD_PAGE_INTERNAL ||
                        cmd == CMD_FILE_FIRST ||
                        cmd == CMD_FILE_PREV ||
                        cmd == CMD_FILE_NEXT ||
                        cmd == CMD_FILE_PREVSELFILE ||
                        cmd == CMD_FILE_NEXTSELFILE ||
                        cmd == CMD_FILE_LAST ||
                        cmd == CMD_RELOAD)
                    {
                        return TRUE;
                    }
                }
            }
        }

        if (((CRendererWindow*)data)->IsCanceled())
            return TRUE;
    }
    return FALSE;
}

BOOL WINAPI ProgressProcedure2(int done, void* data)
{
    ((CRendererWindow*)data)->Viewer->SetProgress(done);
    return ProgressProcedure(done, data);
}

BOOL CRendererWindow::PageAvailable(BOOL next)
{
    if (next)
        return pvii.CurrentImage + 1 < pvii.NumOfImages;
    else
        return pvii.CurrentImage > 0;
}

BOOL CRendererWindow::OnSetCursor(DWORD lParam)
{
    if (HiddenCursor)
    {
        SetCursor(NULL);
        return TRUE;
    }

    if (!Loading && !ImageLoaded)
    {
        SetCursor(LoadCursor(NULL, IDC_ARROW));
        return TRUE;
    }

    if (HasInteractivePreview())
    {
        SetCursor(LoadCursor(NULL, IDC_ARROW));
        return FALSE;
    }

    WORD nHittest = LOWORD(lParam);
    if (nHittest == HTCLIENT)
    {
        BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        BOOL altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
        BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

        switch (CurrTool)
        {
        case RT_HAND:
        {
            if (controlPressed && !altPressed && !shiftPressed)
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_ZOOMIN)));
            else if (!controlPressed && !altPressed && shiftPressed)
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_ZOOMOUT)));
            else
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_HAND1)));
            return TRUE;
        }

        case RT_ZOOM:
        {
            // background condition: during cage dragging, SHIFT cannot trigger ZOOMOUT
            if (!controlPressed && !altPressed && shiftPressed && (GetCapture() == NULL || BeginDragDrop))
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_ZOOMOUT)));
            else
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_ZOOMIN)));
            return TRUE;
        }

        case RT_PIPETTE:
        {
            if (controlPressed && !altPressed && !shiftPressed)
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_ZOOMIN)));
            else if (!controlPressed && !altPressed && shiftPressed)
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_ZOOMOUT)));
            else
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_PIPETA)));
            return TRUE;
        }

        case RT_SELECT:
        {
            // the selection cursor is not visible over the gray area surrounding the image
            // so we will show the standard cursor there instead
            POINT p;
            GetCursorPos(&p);
            ScreenToClient(HWindow, &p);
            if (p.x >= XStart && p.x < XStart + XStretchedRange &&
                p.y >= YStart && p.y < YStart + YStretchedRange)
                SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_SELECT)));
            else
                SetCursor(LoadCursor(NULL, IDC_ARROW));
            return TRUE;
        }

        default:
        {
            if (Loading)
            {
                if (!HiddenCursor)
                    SetCursor(LoadCursor(NULL, IDC_WAIT));
                return TRUE;
            }
        }
        }
        /*#ifndef ENABLE_TOOL_TIP
    if (PipWindow)
    {
      SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_PIPETA)));
      return TRUE;
    }
#endif
    if (ImageLoaded)
    {
      if (XStretchedRange > PageWidth || YStretchedRange > PageHeight)
      {
        SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_HAND1)));
        return TRUE;
      }
    }
    if (Loading)
    {
      SetCursor(LoadCursor(NULL, IDC_WAIT));
      return TRUE;
    }*/
    }
    //#ifndef ENABLE_TOOL_TIP
    //  else
    //   if (PipWindow)
    //    ShowWindow(PipWindow, SW_HIDE);
    //#endif
    return FALSE;
}

PVCODE SimplifyImageSequence(LPPVHandle hPVImage, HDC dc, int ScreenWidth, int ScreenHeight, LPPVImageSequence& pSequence, const COLORREF& bgColor)
{
    HDC hMemDC, hMemDC2;
    HBITMAP hMemBmp, hOldBmp, hTargetBmp;
    DWORD PutType;
    RECT rct, rctFull;
    HBRUSH hBr;
    int dispMethod = PVDM_UNDEFINED;
    LPPVImageSequence pSeq = pSequence;

    hMemBmp = CreateCompatibleBitmap(dc, ScreenWidth, ScreenHeight);
    hMemDC = CreateCompatibleDC(dc);
    SelectObject(hMemDC, hMemBmp);

    rct.left = rct.top = 0;
    rct.right = ScreenWidth;
    rct.bottom = ScreenHeight;
    rctFull = rct;

    //   hBr = CreateSolidBrush(pvii.FSI->GIF.BgColor);
    hBr = CreateSolidBrush(bgColor);
    FillRect(hMemDC, &rct, hBr); // image area

    hMemDC2 = CreateCompatibleDC(hMemDC);
    while (pSeq)
    {
        // The GIF89a spec doesn't say anything
        // GIF Construction Set help say dispMethod should be applied AFTER
        // MSIE, NN, Irfan do apply it AFTER
        // XnView (and PictView until 2004.05.24) applies it BEFORE
        // 2009.12.08: odrazka.gif: fill only the area of the subimage
        if ((dispMethod == PVDM_BACKGROUND) || (dispMethod == PVDM_PREVIOUS) /*|| (dispMethod == PVDM_UNDEFINED)*/)
        {
            FillRect(hMemDC, &rct, hBr);
        }
        dispMethod = pSeq->DisposalMethod;
        rct = pSeq->Rect;
        rct.right -= rct.left;
        rct.bottom -= rct.top;
        if (pSeq->TransparentHandle)
        {
            hOldBmp = (HBITMAP)SelectObject(hMemDC2, pSeq->TransparentHandle);
            BitBlt(hMemDC, rct.left, rct.top, rct.right, rct.bottom,
                   hMemDC2, 0, 0, SRCAND);
            SelectObject(hMemDC2, hOldBmp);
            PutType = SRCINVERT;
            DeleteObject(pSeq->TransparentHandle);
            pSeq->TransparentHandle = NULL;
        }
        else
        {
            PutType = SRCCOPY;
        }
        hOldBmp = (HBITMAP)SelectObject(hMemDC2, pSeq->ImgHandle);
        BitBlt(hMemDC, rct.left, rct.top, rct.right, rct.bottom,
               hMemDC2, 0, 0, PutType);

        hTargetBmp = CreateCompatibleBitmap(dc, ScreenWidth, ScreenHeight);
        SelectObject(hMemDC2, hTargetBmp);
        BitBlt(hMemDC2, 0, 0, ScreenWidth, ScreenHeight, hMemDC, 0, 0, SRCCOPY);
        rct = pSeq->Rect;
        pSeq->Rect.left = pSeq->Rect.top = 0;
        pSeq->Rect.right = ScreenWidth;
        pSeq->Rect.bottom = ScreenHeight;
        /*      hTargetBmp = CreateCompatibleBitmap(dc, rct.right, rct.bottom);
      SelectObject(hMemDC2, hTargetBmp);
      BitBlt(hMemDC2, 0, 0, rct.right, rct.bottom, hMemDC, rct.left, rct.top, SRCCOPY);*/
        SelectObject(hMemDC2, hOldBmp);
        DeleteObject(pSeq->ImgHandle);
        pSeq->ImgHandle = hTargetBmp;

        pSeq = pSeq->pNext;
    }
    DeleteDC(hMemDC2);
    DeleteObject(hBr);
    DeleteDC(hMemDC);
    DeleteObject(hMemBmp);
    return PVC_OK;
} /* SimplifyImageSequence */

void CRendererWindow::SimplifyImageSequence(HDC dc)
{
    int ScreenWidth, ScreenHeight;
    COLORREF bgColor(PictViewGetRendererBackgroundColor(Viewer->IsFullScreen()));

    if (pvii.Format == PVF_GIF)
    {
        ScreenWidth = pvii.FSI->GIF.ScreenWidth;
        ScreenHeight = pvii.FSI->GIF.ScreenHeight;
    }
    else
    {
        ScreenWidth = pvii.Width;
        ScreenHeight = pvii.Height;
    }
    PVW32DLL.SimplifyImageSequence(PVHandle, dc, ScreenWidth, ScreenHeight, PVSequence, bgColor);
    if (PVSequence && PVSequence->pNext)
    {
        // At least 2 images
        SetTimer(HWindow, IMGSEQ_TIMER_ID, PVSequence->Delay /*milliseconds*/, NULL);
    }
}

void CRendererWindow::PaintImageSequence(PAINTSTRUCT* ps, HDC dc, BOOL bTopLeft)
{
    HDC hMemDC;
    HBITMAP hOldBmp;
    int ScreenWidth, ScreenHeight, x, y, w, h;

    DrawCageRect(dc, &SelectRect);
    DrawCageRect(dc, &TmpCageRect);

    if (pvii.Format == PVF_GIF)
    {
        ScreenWidth = pvii.FSI->GIF.ScreenWidth;
        ScreenHeight = pvii.FSI->GIF.ScreenHeight;
    }
    else
    {
        ScreenWidth = pvii.Width;
        ScreenHeight = pvii.Height;
    }
    if (fMirrorHor)
        ScreenWidth = -ScreenWidth;
    if (fMirrorVert)
        ScreenHeight = -ScreenHeight;

    if (!PVCurImgInSeq)
    {
        return;
    }
    hMemDC = CreateCompatibleDC(dc);

    hOldBmp = (HBITMAP)SelectObject(hMemDC, PVCurImgInSeq->ImgHandle);

    if (bTopLeft)
    {
        x = y = 0;
        w = ScreenWidth;
        h = ScreenHeight;
    }
    else
    {
        x = XStart - GetScrollPos(HWindow, SB_HORZ) +
            PVCurImgInSeq->Rect.left * XStretchedRange / ScreenWidth;
        y = YStart - GetScrollPos(HWindow, SB_VERT) +
            PVCurImgInSeq->Rect.top * YStretchedRange / ScreenHeight;
        w = (PVCurImgInSeq->Rect.right - PVCurImgInSeq->Rect.left) * XStretchedRange / ScreenWidth;
        h = (PVCurImgInSeq->Rect.bottom - PVCurImgInSeq->Rect.top) * YStretchedRange / ScreenHeight;
    }
    if (fMirrorHor)
        x += XStretchedRange;
    if (fMirrorVert)
        y += YStretchedRange;

    StretchBlt(dc, x, y, w, h,
               hMemDC, 0, 0, PVCurImgInSeq->Rect.right - PVCurImgInSeq->Rect.left,
               PVCurImgInSeq->Rect.bottom - PVCurImgInSeq->Rect.top, SRCCOPY);

    if (!bTopLeft)
    {
        DrawCageRect(dc, &TmpCageRect);
        DrawCageRect(dc, &SelectRect);
    }

    SelectObject(hMemDC, hOldBmp);

    DeleteDC(hMemDC);
} /* CRendererWindow::PaintImageSequence */

bool CRendererWindow::GetRGBAtCursor(int x, int y, RGBQUAD* pRGB, int* pIndex)
{
    return PVW32DLL.GetRGBAtCursor(PVHandle, pvii.Colors, x, y, pRGB, pIndex);
}

void CRendererWindow::UpdatePipetteTooltip()
{
    HDC dc;
    SIZE size;
    RGBQUAD rgb;
    POINT pos, pos2, posInImg;
    COLORREF rgbRef;

    if (!PipWindow)
    {
        return;
    }
    dc = GetDC(HWindow);
    SelectObject(dc, GetStockObject(ANSI_VAR_FONT));
    GetCursorPos(&pos);
    ScreenToClient(HWindow, &pos);
    rgbRef = GetPixel(dc, pos.x, pos.y);
    rgb = *(RGBQUAD*)&rgbRef;
    pos2.x = pos.x - XStart + GetScrollPos(HWindow, SB_HORZ);
    pos2.y = pos.y - YStart + GetScrollPos(HWindow, SB_VERT);
    ClientToScreen(HWindow, &pos);
    if ((pos2.x >= 0) && (pos2.x < XStretchedRange) &&
        (pos2.y >= 0) && (pos2.y < YStretchedRange))
    {
        int ind;

        posInImg.x = pos2.x * pvii.Width / XStretchedRange;
        posInImg.y = pos2.y * pvii.Height / YStretchedRange;

        if (GetRGBAtCursor(posInImg.x, posInImg.y, &rgb, &ind))
        {
            _stprintf(toolTipText, LoadStr(G.PipetteInHex ? IDS_RGBXY_HEX : IDS_RGBXY),
                      posInImg.x, posInImg.y, rgb.rgbRed, rgb.rgbGreen, rgb.rgbBlue);

            _ASSERTE(_tcslen(toolTipText) < SizeOf(toolTipText));
            if (pvii.Colors <= 256)
            {
                _stprintf(toolTipText + _tcslen(toolTipText), LoadStr(IDS_INDEX), ind);
                _ASSERTE(_tcslen(toolTipText) < SizeOf(toolTipText));
            }
        }
    }
    else
    {
        _stprintf(toolTipText, LoadStr(G.PipetteInHex ? IDS_RGB_HEX : IDS_RGB),
                  rgb.rgbBlue, rgb.rgbGreen, rgb.rgbRed);
    }

    // request WM_MOUSELEAVE when the cursor leaves the window
    // this variant also covers quick mouse exits, where
    // the tooltip remained visible with the old handling
    if (!IsWindowVisible(PipWindow))
    {
        TRACKMOUSEEVENT tme;
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = HWindow;
        _TrackMouseEvent(&tme);
    }

    GetTextExtentPoint32(dc, toolTipText, (int)_tcslen(toolTipText), &size);
    MoveWindow(PipWindow, pos.x + 2, pos.y + 2, size.cx + 7, size.cy + 3, TRUE);
    ShowWindow(PipWindow, SW_SHOW);
    InvalidateRect(PipWindow, NULL, FALSE);
    ReleaseDC(HWindow, dc);
} /* CRendererWindow::UpdatePipetteTooltip */

void CRendererWindow::UpdateInfos()
{
    if (PipWindow)
    {
        UpdatePipetteTooltip();
    }
    Viewer->SetStatusBarTexts();
} /* void CRendererWindow::UpdateInfos */

void CRendererWindow::ClientToPicture(POINT* p)
{
    // j.r. FIXME: Honza, is this OK?
    // please take a look at the rest of the code where these conversions are scattered and convert them to call this one
    if (XStretchedRange == 0 || YStretchedRange == 0)
    {
        p->x = 0;
        p->y = 0;
        return;
    }
    p->x = (p->x - XStart + GetScrollPos(HWindow, SB_HORZ)) * (int)pvii.Width / XStretchedRange;
    p->y = (p->y - YStart + GetScrollPos(HWindow, SB_VERT)) * (int)pvii.Height / YStretchedRange;
}

void CRendererWindow::PictureToClient(POINT* p)
{
    // j.r. FIXME: Honza, is this OK?
    // please take a look at the rest of the code where these conversions are scattered and convert them to call this one
    p->x = (int)(p->x * ((double)XStretchedRange / (double)pvii.Width)) + XStart - GetScrollPos(HWindow, SB_HORZ);
    p->y = (int)(p->y * ((double)YStretchedRange / (double)pvii.Height)) + YStart - GetScrollPos(HWindow, SB_VERT);
}

// clip rectangle 'r' with the rectangle defined by left/top/right/bottom
void ClipRect(RECT* r, int left, int top, int right, int bottom)
{
    if (r->left < left)
        r->left = left;
    if (r->right < left)
        r->right = left;
    if (r->top < top)
        r->top = top;
    if (r->bottom < top)
        r->bottom = top;

    if (r->left >= right)
        r->left = right - 1;
    if (r->right >= right)
        r->right = right - 1;
    if (r->top >= bottom)
        r->top = bottom - 1;
    if (r->bottom >= bottom)
        r->bottom = bottom - 1;
}

LRESULT CRendererWindow::OnPaint()
{
    const ULONG_PTR performanceSerial = PictView::Perf::Serial(this);
    const LPPVHandle performanceHandle = PVHandle;
    const unsigned performanceDraws = PictView::Perf::Current().attempts[static_cast<int>(PictView::Perf::Counter::Draw)];
    PictView::Perf::Scope performancePaint(PictView::Perf::Phase::Paint);
    bool performanceDrew = false;
    bool performanceDrawFailed = false;
    if (performanceSerial) ++PictView::Perf::Current().paintCalls;
    PAINTSTRUCT ps;
    HDC dc;
    HRGN hRgn = NULL;
    struct
    {
        RGNDATAHEADER rdh;
        RECT rects[4];
    } rgnData;

    if ((ImageLoaded || Loading) && !PVSequence /*&& (fMirrorHor || fMirrorVert || (XStretchedRange > 4000) || (YStretchedRange > 4000))*/)
    {
        // Optimize only if having loaded mirrored or huge still image
        hRgn = CreateRectRgn(0, 0, 1, 1);
        if (hRgn)
        {
            int size;

            // GetRegionData must be called before BeginPaint
            GetUpdateRgn(HWindow, hRgn, FALSE);
            size = GetRegionData(hRgn, 0, NULL);
            if (size <= sizeof(rgnData))
            {
                GetRegionData(hRgn, sizeof(rgnData), (LPRGNDATA)&rgnData);
#if defined(DEBUG) || defined(_DEBUG)
                char s[256];
                sprintf(s, "UpdateRgn: #: %u, bnd: (%d,%d)-(%d,%d), 1st: (%d,%d)-(%d,%d), 2nd: (%d,%d)-(%d,%d)\n",
                        rgnData.rdh.nCount, rgnData.rdh.rcBound.left, rgnData.rdh.rcBound.top, rgnData.rdh.rcBound.right, rgnData.rdh.rcBound.bottom,
                        rgnData.rects[0].left, rgnData.rects[0].top, rgnData.rects[0].right, rgnData.rects[0].bottom,
                        rgnData.rects[1].left, rgnData.rects[1].top, rgnData.rects[1].right, rgnData.rects[1].bottom);
                OutputDebugStringA(s);
#endif
            }
            else
            {
                DeleteObject(hRgn);
                hRgn = NULL;
            }
        }
    }

    if (hRgn)
    {
        GetUpdateRect(HWindow, &rgnData.rdh.rcBound, FALSE);
    }
    dc = BeginPaint(HWindow, &ps);
    if (hRgn)
    {
        // NT4: ps.rcPaint seems to be empty if GetUpdateRgn or GetUpdateRect was called!!!
        ps.rcPaint = rgnData.rdh.rcBound;
    }
    //   TRACE_I("paint left="<<ps.rcPaint.left<<" top="<<ps.rcPaint.top<<" right="<<ps.rcPaint.right<<" bottom="<<ps.rcPaint.bottom);

    if (HAreaBrush == NULL)
    {
        HAreaBrush = CreateSolidBrush(PictViewGetRendererBackgroundColor(Viewer->IsFullScreen()));
    }

    if (HasInteractivePreview())
    {
        FillRect(dc, &ps.rcPaint, HAreaBrush);
        if (hRgn)
        {
            DeleteObject(hRgn);
        }
        EndPaint(HWindow, &ps);
        return 0;
    }

    if (ImageLoaded || Loading)
    {
        if (PVSequence)
        {
            FillRect(dc, &ps.rcPaint, HAreaBrush); // entire window

            PaintImageSequence(&ps, dc, FALSE);
        }
        else
        {
            if (CFGCenterImage)
            {
                RECT r;
                r.left = r.top = 0;
                r.right = ps.rcPaint.right;
                r.bottom = YStart;
                FillRect(dc, &r, HAreaBrush);
                r.top = YStart;
                r.right = XStart;
                r.bottom = ps.rcPaint.bottom;
                FillRect(dc, &r, HAreaBrush);
                r.left = XStart + XStretchedRange;
                r.right = ps.rcPaint.right;
                FillRect(dc, &r, HAreaBrush);
                r.top = YStart + YStretchedRange;
                r.right = r.left;
                r.left = XStart;
                FillRect(dc, &r, HAreaBrush);
            }

            if (!hRgn)
            {
                rgnData.rdh.nCount = 1;
                rgnData.rects[0] = ps.rcPaint;
            }
            DWORD i;
            for (i = 0; i < rgnData.rdh.nCount; i++)
            {
                int X = XStart - GetScrollPos(HWindow, SB_HORZ);
                int Y = YStart - GetScrollPos(HWindow, SB_VERT);
                // Help optimize drawing, needed only when using the PVEXEWrapper
                if (X + XStretchedRange < rgnData.rects[i].right)
                {
                    rgnData.rects[i].right = X + XStretchedRange;
                }
                if (Y + YStretchedRange < rgnData.rects[i].bottom)
                {
                    rgnData.rects[i].bottom = Y + YStretchedRange;
                }
                if (X > rgnData.rects[i].left)
                {
                    rgnData.rects[i].left = X;
                }
                if (Y > rgnData.rects[i].top)
                {
                    rgnData.rects[i].top = Y;
                }
                const PVCODE drawCode = PVW32DLL.PVDrawImage(PVHandle, dc, X, Y, &rgnData.rects[i]);
                if (!IsRectEmpty(&rgnData.rects[i]))
                {
                    performanceDrew = performanceDrew || drawCode == PVC_OK;
                    performanceDrawFailed = performanceDrawFailed || drawCode != PVC_OK;
                }
            }
        }
        if (bDrawCageRect)
        {
            // Selection rectangle is not painted now if we're just scrolling
            DrawCageRect(dc, &SelectRect);
            DrawCageRect(dc, &TmpCageRect);
        }
    }
    else
    {
        FillRect(dc, &ps.rcPaint, HAreaBrush);

        if ((PVHandle != NULL) && !DoNotAttempToLoad)
        {
            PVCODE code;
            HCURSOR oldCursor = NULL;
            if (!HiddenCursor)
            {
                oldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
            }

            DoNotAttempToLoad = TRUE;
            Canceled = FALSE;
            Loading = TRUE;
            Viewer->UpdateEnablers(); // after setting the Loading variable the Fullscreen enabler changes
            Viewer->UpdateToolBar();
            LoadingDC = dc;
            XStartLoading = XStart;
            YStartLoading = YStart;
            if ((pvii.Flags & PVFF_IMAGESEQUENCE) && pvii.Format == PVF_GIF)
            {
                code = PVW32DLL.PVReadImageSequence(PVHandle, &PVSequence);
                if (code == PVC_OK)
                {
                    SimplifyImageSequence(dc);
                    PVCurImgInSeq = PVSequence;
                    PaintImageSequence(&ps, dc, FALSE);
                }
            }
            else
            {
                BOOL bAlreadyLoaded = FALSE;
                RECT drect;

                GetClientRect(HWindow, &drect);
                drect.left = XStart;
                drect.top = YStart;
                drect.right = min(drect.right, XStart + XStretchedRange);
                drect.bottom = min(drect.bottom, YStart + YStretchedRange);

                // Note: Some raw formats have PVF_JPG but "TIFF" in Info2, some have PVF_TIFF
                if (!AutoOrientationPrepared && FileName != NULL && ((pvii.Format == PVF_JPG) || (pvii.Format == PVF_TIFF)) &&
                    (pvii.Flags & PVFF_EXIF) && G.AutoRotate)
                {
                    PictView::Perf::Scope performanceExif(PictView::Perf::Phase::Exif);
                    const int orientation = InitEXIF(HWindow, TRUE)
                        ? GetImageAutoOrientation(FileName, pvii, EXIFLibrary) : 1;
                    if (orientation != 1)
                    {
                        int cmd, cmd2;
                        cmd = 0;
                        cmd2 = 0;
                        // EXIF orientation 1 is identity.
                        // Do not use PVFF_* bitflags as case labels: PVFF_BOTTOMTOTOP is 1,
                        // which would treat a normal JPEG as a horizontal flip.
                        switch (orientation)
                        {
                        case 2:
                            cmd = CMD_MIRROR_HOR;
                            break;
                        case 3:
                            cmd = CMD_ROTATE180;
                            break;
                        case 4:
                            cmd = CMD_MIRROR_VERT;
                            break;
                        case 5:
                            // Transpose: rotate 90 CW first (mirrors still off), then flip horizontally.
                            cmd = CMD_ROTATE_RIGHT;
                            cmd2 = CMD_MIRROR_HOR;
                            break;
                        case 6:
                            cmd = CMD_ROTATE_RIGHT;
                            break;
                        case 7:
                            // Flip horizontally then rotate 90 CW == rotate 90 CW then flip vertically.
                            cmd = CMD_ROTATE_RIGHT;
                            cmd2 = CMD_MIRROR_VERT;
                            break;
                        case 8:
                            cmd = CMD_ROTATE_LEFT;
                            break;
                        }
                        if (cmd)
                        {
                            Viewer->InitProgressBar();
                            code = PVW32DLL.PVReadImage2(PVHandle, NULL, NULL, ProgressProcedure2 /*NULL*/, this, pvii.CurrentImage);
                            Viewer->KillProgressBar();
                            Viewer->SetStatusBarTexts(IDS_SB_AUTOROTATING);
                            bAlreadyLoaded = TRUE;
                            if (PVC_OK == code)
                            {
                                AutoTimingCookie = PictView::Perf::PendingTransforms(this, cmd2 ? 2u : 1u);
                                for (const int command : {cmd, cmd2})
                                {
                                    if (!command)
                                        continue;
                                    if (PostMessage(HWindow, WM_COMMAND, MAKEWPARAM(command, AutoOrientationCommand),
                                                    static_cast<LPARAM>(ImageGeneration)))
                                        ++PendingAutoCommands;
                                    else
                                    {
                                        DisplayedPrefetch.reset();
                                        PictView::Perf::Finish(this, "post_failed");
                                    }
                                }
                            }
                        }
                    }
                }
                if (!bAlreadyLoaded)
                {
                    code = PVW32DLL.PVReadImage2(PVHandle, dc, &drect, ProgressProcedure /*NULL*/, this, pvii.CurrentImage);
                    performanceDrew = code == PVC_OK && !IsRectEmpty(&drect);
                    performanceDrawFailed = code != PVC_OK;
                }
            }

            // we received a crash when accessing the uninitialized variable oldCursor, so HiddenCursor had to change while reading the image
            // better to initialize and verify oldCursor now
            if (!HiddenCursor && oldCursor != NULL)
            {
                SetCursor(oldCursor);
            }

            // PictView STRESS TEST (after one image loads, start loading the next one)
            // PostMessage(HWindow, WM_COMMAND, CMD_FILE_NEXT, 0);

            Loading = FALSE; // signal that loading finished so Esc will close the window
            if (code != PVC_OK && PictView::Perf::Serial(this) == performanceSerial)
                PictView::Perf::Finish(this, code == PVC_CANCELED ? "canceled" : "read_failed");
            if ((code != PVC_OK) && (code != PVC_CANCELED))
            {
                SalamanderGeneral->SalMessageBox(HWindow, PVW32DLL.PVGetErrorText(code),
                                                 LoadStr(IDS_ERROR_CALLING_PVW32_DLL), MB_ICONEXCLAMATION);
                if (code == PVC_OUT_OF_MEMORY)
                { /* Image decompressed partially, let's display it */
                    ImageLoaded = TRUE;
                    TryEnterHandToolMode();
                    // enable toolbar buttons
                    PostMessage(GetParent(HWindow), WM_USER_INITMENUPOPUP, 0, 0);
                }
                else
                {
                    if (PipWindow)
                    { // quit the pipette tool, active from previous page
                        ShutdownTool();
                        SelectTool(RT_HAND);
                    }
                }
            }
            else
            {
                ImageLoaded = TRUE; // if this fails, is it worth trying again????
                TryEnterHandToolMode();
                // enable toolbar buttons
                PostMessage(GetParent(HWindow), WM_USER_INITMENUPOPUP, 0, 0);
            }
            // The file stays open the entire time, nobody can change it on us....
        }
    }
    EndPaint(HWindow, &ps);
    if (hRgn)
    {
        DeleteObject(hRgn);
    }
    if (DisplayedPrefetch && PVHandle == performanceHandle && DisplayedPrefetch->displayedHandle == PVHandle &&
        !Loading && !PendingAutoCommands && performanceDrew && !performanceDrawFailed)
        DisplayedPrefetch->presented = true;
    if (performanceDrawFailed && PictView::Perf::Serial(this) == performanceSerial)
        PictView::Perf::Finish(this, "paint_failed");
    else if (PVHandle == performanceHandle && !Loading)
        PictView::Perf::Painted(this, performanceSerial, PVHandle, performanceDrew &&
            PictView::Perf::Current().attempts[static_cast<int>(PictView::Perf::Counter::Draw)] > performanceDraws);
    if (SlowPrefetchOfferPending && PVHandle == performanceHandle && !Loading &&
        !PendingAutoCommands && performanceDrew && !performanceDrawFailed)
    {
        SlowPrefetchOfferPending = false;
        PostMessage(HWindow, WM_USER_PREFETCH_SLOW, ImageGeneration, 0);
    }
    return 0;
} /* CRendererWindow::OnPaint */

#define WM_MOUSEHWHEEL 0x020E

LRESULT CRendererWindow::WindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE4("CViewerWindow::WindowProc(0x%X, 0x%IX, 0x%IX)", uMsg, wParam, lParam);

    if (uMsg == WM_APPCOMMAND)
    {
        const int command = GET_APPCOMMAND_LPARAM(lParam);
        if (command == APPCOMMAND_BROWSER_BACKWARD || command == APPCOMMAND_BROWSER_FORWARD)
        {
            PostMessage(Viewer->HWindow, WM_COMMAND,
                        MAKEWPARAM(command == APPCOMMAND_BROWSER_BACKWARD ? CMD_FILE_PREV : CMD_FILE_NEXT, 0), 0);
            return TRUE;
        }
    }

#ifdef ENABLE_TWAIN32
    if (Viewer->Twain != NULL && Viewer->Twain->GetModalUI())
    {
        // if the scanner UI is active, suppress our functionality
        if (uMsg != WM_SIZE && uMsg != WM_PAINT)
            return CWindow::WindowProc(uMsg, wParam, lParam);
    }
#endif // ENABLE_TWAIN32

    if (HasInteractivePreview())
    {
        if (uMsg == WM_MOVE && PVHandle != NULL && PVW32DLL.ResizeInteractivePreview != nullptr)
        {
            RECT previewRect{};
            GetClientRect(HWindow, &previewRect);
            PVW32DLL.ResizeInteractivePreview(PVHandle, &previewRect);
        }
        if (uMsg == WM_MOUSEWHEEL || uMsg == WM_MOUSEHWHEEL)
        {
            HWND child = GetWindow(HWindow, GW_CHILD);
            if (child != NULL)
            {
                return SendMessage(child, uMsg, wParam, lParam);
            }
            return 0;
        }
        if (uMsg == WM_SETFOCUS && PVHandle != NULL && PVW32DLL.ShowInteractivePreview != nullptr)
        {
            RECT previewRect{};
            GetClientRect(HWindow, &previewRect);
            PVW32DLL.ShowInteractivePreview(PVHandle, HWindow, &previewRect,
                                            PictViewGetRendererBackgroundColor(Viewer->IsFullScreen()));
        }
        if (uMsg == WM_LBUTTONDOWN || uMsg == WM_LBUTTONDBLCLK || uMsg == WM_LBUTTONUP ||
            uMsg == WM_MBUTTONDOWN)
        {
            return CWindow::WindowProc(uMsg, wParam, lParam);
        }
    }

    if (uMsg == WM_MOUSEWHEEL)
    {
        int cnt = (signed short int)HIWORD(wParam);
        DWORD scrollLines = (wParam & MK_SHIFT) ? SalamanderGeneral->GetMouseWheelScrollChars() : SalamanderGeneral->GetMouseWheelScrollLines(); // 'scrollLines' may be as large as WHEEL_PAGESCROLL(0xffffffff)
        scrollLines = (wParam & MK_SHIFT) ? min(scrollLines, (DWORD)(PageHeight / YLine)) : min(scrollLines, (DWORD)(PageWidth / XLine));
        cnt *= scrollLines;
        BOOL bUpdateSB = FALSE;
        if (cnt < 0)
        {
            if (wParam & MK_SHIFT)
            {
                while (cnt < 0)
                {
                    SendMessage(HWindow, WM_HSCROLL, SB_LINEDOWN, 0);
                    cnt += WHEEL_DELTA;
                }
                bUpdateSB = TRUE;
            }
            else if ((wParam & MK_CONTROL) || G.MouseWheelAction == PV_MOUSEWHEEL_ZOOM)
            {
                ZoomOut();
                bUpdateSB = TRUE;
            }
            else
            {
                if (G.MouseWheelAction == PV_MOUSEWHEEL_SCROLL)
                {
                    while (cnt < 0)
                    {
                        SendMessage(HWindow, WM_VSCROLL, SB_LINEDOWN, 0);
                        cnt += WHEEL_DELTA;
                    }
                    bUpdateSB = TRUE;
                }
                else
                {
                    SendMessage(HWindow, WM_COMMAND, CMD_FILE_NEXT, 0);
                }
            }
        }
        else
        {
            if (wParam & MK_SHIFT)
            {
                while (cnt > 0)
                {
                    SendMessage(HWindow, WM_HSCROLL, SB_LINEUP, 0);
                    cnt -= WHEEL_DELTA;
                }
                bUpdateSB = TRUE;
            }
            else if ((wParam & MK_CONTROL) || G.MouseWheelAction == PV_MOUSEWHEEL_ZOOM)
            {
                ZoomIn();
                bUpdateSB = TRUE;
            }
            else
            {
                if (G.MouseWheelAction == PV_MOUSEWHEEL_SCROLL)
                {
                    while (cnt > 0)
                    {
                        SendMessage(HWindow, WM_VSCROLL, SB_LINEUP, 0);
                        cnt -= WHEEL_DELTA;
                    }
                    bUpdateSB = TRUE;
                }
                else
                {
                    SendMessage(HWindow, WM_COMMAND, CMD_FILE_PREV, 0);
                }
            }
        }
        if (bUpdateSB)
        {
            PostMessage(HWindow, WM_MOUSEMOVE, 0, 0); // update SB
        }
        return 0;
    }

    if (uMsg == WM_MOUSEHWHEEL) // horizontall scroll, supported from Windows Vista
    {
        short zDelta = (short)HIWORD(wParam);
        DWORD scrollChars = SalamanderGeneral->GetMouseWheelScrollChars(); // can be also WHEEL_PAGESCROLL (0xffffffff) for page scroll
        if (scrollChars >= (DWORD)(PageWidth / XLine))
        {
            SendMessage(HWindow, WM_HSCROLL, zDelta < 0 ? SB_PAGEUP : SB_PAGEDOWN, 0);
        }
        else
        {
            DWORD i;
            for (i = 0; i < scrollChars; i++)
                SendMessage(HWindow, WM_HSCROLL, zDelta < 0 ? SB_LINEUP : SB_LINEDOWN, 0);
        }
        PostMessage(HWindow, WM_MOUSEMOVE, 0, 0); // update SB
        return 0;
    }

    if (uMsg == WM_MOUSEMOVE ||
        uMsg == WM_LBUTTONDOWN ||
        uMsg == WM_MBUTTONDOWN ||
        uMsg == WM_RBUTTONDOWN ||
        uMsg == WM_NCMOUSEMOVE ||
        uMsg == WM_NCLBUTTONDOWN ||
        uMsg == WM_NCMBUTTONDOWN ||
        uMsg == WM_NCRBUTTONDOWN)
    {
        if (HiddenCursor)
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }
        else if (Viewer->IsFullScreen())
            LastMoveTickCount = GetTickCount();
    }

    switch (uMsg)
    {
    case WM_ERASEBKGND:
    {
        return TRUE;
    }

    case WM_PAINT:
    {
        return OnPaint();
    }

    case WM_SYSCOLORCHANGE:
    {
        // color remapping should take place here
        //      TRACE_I("CViewerWindow::WindowProc - WM_SYSCOLORCHANGE");
        break;
    }

    case WM_USER_INITMENUPOPUP:
    {
        return SendMessage(Viewer->HWindow, uMsg, wParam, lParam);
    }

    case WM_USER_VIEWERCFGCHNG:
    {
        PrefetchMonitor = {};
        SlowPrefetchOfferPending = false;
        ResetPrefetch();
        SchedulePrefetch();
        // plugin configuration changes should take effect here
        //      TRACE_I("CViewerWindow::WindowProc - config has changed");
        //      SalamanderGeneral->SalMessageBox(HWindow, "Viewer cfg changed","What's going on??",0);
        if (HAreaBrush != NULL)
        {
            DeleteObject(HAreaBrush);
            HAreaBrush = NULL;
        }
        if (PVHandle)
        {
            PVW32DLL.PVSetBkHandle(PVHandle, PictViewGetRendererTransparentColor(Viewer->FullScreen));
            SetTitle(); // add/remove full path from title
        }
        InvalidateRect(HWindow, NULL, TRUE);
        return 0;
    }

    case WM_USER_PREFETCH_SLOW:
    {
        if (wParam != ImageGeneration || !PictViewPrefetchEnabled.load() ||
            !PictViewPrefetchWarnings.load() || GetForegroundWindow() != Viewer->HWindow || GetCapture())
            return 0;

        const auto now = GetTickCount64();
        auto next = NextPrefetchWarning.load();
        if (now < next || !NextPrefetchWarning.compare_exchange_strong(next, now + PrefetchWarningCooldownMs))
            return 0;

        BOOL dontOfferAgain = FALSE;
        const int result = ShowSlowPrefetchWarning(Viewer->HWindow, dontOfferAgain);
        if ((result == DIALOG_YES || result == DIALOG_NO) && dontOfferAgain)
            PictViewPrefetchWarnings.store(false);
        if (result == DIALOG_YES)
        {
            PictViewPrefetchEnabled.store(false);
            ViewerWindowQueue.BroadcastMessage(WM_USER_VIEWERCFGCHNG, 0, 0);
        }
        return 0;
    }

    case WM_USER_SAVEAS_INTERNAL:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        if (!Loading && ImageLoaded)
        {
            OnFileSaveAs((LPTSTR)lParam);
        }
        if (lParam)
            free((LPTSTR)lParam);
        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case WM_USER_ZOOM:
    {
        ZoomTo((int)wParam);
        return 0;
    }

    case WM_CREATE:
    {
        LastMoveTickCount = GetTickCount();
        SetTimer(HWindow, CURSOR_TIMER_ID, 200, NULL);
        SetTimer(HWindow, BRUSH_TIMER_ID, 100, NULL);
        DragAcceptFiles(HWindow, TRUE);
        break;
    }

    case WM_DESTROY:
    {
        ResetPrefetch();
        KillTimer(HWindow, BRUSH_TIMER_ID);
        KillTimer(HWindow, CURSOR_TIMER_ID);
        KillTimer(HWindow, SAVEAS_TIMER_ID);
        if (PVSequence)
        {
            KillTimer(HWindow, IMGSEQ_TIMER_ID);
        }
        DragAcceptFiles(HWindow, FALSE);
        if (Loading) //Ooops. Soneone is closing our window, but we are still decompresing!
        {
            Canceled = TRUE;
            break; // j.r. verify this path
        }
        if (PVHandle != NULL)
        {
            PVW32DLL.PVCloseImage(PVHandle);
            PVHandle = NULL;
            PVSequence = NULL;
        }
        break;
    }

    case WM_SIZE:
    {
        GetClientRect(HWindow, &ClientRect);
        if (Capturing) // a minimized window was clicked in capture mode
        {
            CancelCapture();
            PostMessage(HWindow, WM_COMMAND, CMD_CAPTURE_CANCELED, 0);
        }
        WMSize();
        if (Loading)
        {
            SetViewportOrgEx(LoadingDC, XStart - XStartLoading - GetScrollPos(HWindow, SB_HORZ),
                             YStart - YStartLoading - GetScrollPos(HWindow, SB_VERT), NULL);
            InvalidateRect(HWindow, NULL, TRUE);
        }
        else
            InvalidateRect(HWindow, NULL, FALSE);
        break;
    }

    case WM_VSCROLL:
    {
        if ((YStretchedRange > 65535) && ((LOWORD(wParam) == SB_THUMBPOSITION) || (LOWORD(wParam) == SB_THUMBTRACK)))
        {
            // We need 32-bit accurary
            SCROLLINFO si;

            si.fMask = SIF_TRACKPOS;
            si.cbSize = sizeof(SCROLLINFO);
            GetScrollInfo(HWindow, SB_VERT, &si);
            VScroll(LOWORD(wParam), si.nTrackPos /*intermediate position*/);
        }
        else
        {
            VScroll(LOWORD(wParam), HIWORD(wParam));
        }
        /*      if ((VScroll(LOWORD(wParam), HIWORD(wParam)) != 0) && Loading)
      {
        SetViewportOrgEx(LoadingDC, XStart-XStartLoading-GetScrollPos(HWindow, SB_HORZ),
         YStart-YStartLoading-GetScrollPos(HWindow, SB_VERT), NULL);
        InvalidateRect(HWindow, NULL, TRUE);
      }*/
        break;
    }

    case WM_HSCROLL:
    {
        if ((XStretchedRange > 65535) && ((LOWORD(wParam) == SB_THUMBPOSITION) || (LOWORD(wParam) == SB_THUMBTRACK)))
        {
            // We need 32-bit accurary
            SCROLLINFO si;

            si.fMask = SIF_TRACKPOS;
            si.cbSize = sizeof(SCROLLINFO);
            GetScrollInfo(HWindow, SB_HORZ, &si);
            HScroll(LOWORD(wParam), si.nTrackPos /*intermediate position*/);
        }
        else
        {
            HScroll(LOWORD(wParam), HIWORD(wParam));
        }
        /*      if ((HScroll(LOWORD(wParam), HIWORD(wParam)) !=0) && Loading)
      {
        SetViewportOrgEx(LoadingDC, XStart-XStartLoading-GetScrollPos(HWindow, SB_HORZ),
         YStart-YStartLoading-GetScrollPos(HWindow, SB_VERT), NULL);
        InvalidateRect(HWindow, NULL, TRUE);
      }*/
        break;
    }

    case WM_DROPFILES:
    {
        UINT drag;
        TCHAR path[MAX_PATH];

        drag = DragQueryFile((HDROP)wParam, 0xFFFFFFFF, NULL, 0); // how many files were dropped on us
        // this code opens all files - it comes from the text editor
        // that Petr and I wrote
        // for PictView we should probably pick the first file and open only that one
        // and ignore the rest
        if (drag > 0)
        {
            DragQueryFile((HDROP)wParam, 0, path, MAX_PATH);
            EnumFilesSourceUID = -1;
            // If the original image is still loading we are now called from ProgressProcedure
            // and therefore cannot start a new load
            // first we must cancel the existing one and postpone the new request
            if (Loading)
            {
                Canceled = TRUE;
                SalamanderGeneral->Free(FileName);
                FileName = SalamanderGeneral->DupStr(path);
                PostMessage(HWindow, WM_COMMAND, CMD_RELOAD, 0);
            }
            else
            {
                OpenFile(path, -1, NULL);
            }
        }
        DragFinish((HDROP)wParam);
        break;
    }

    case WM_COMMAND:
    {
        const bool autoOrientation = HIWORD(wParam) == AutoOrientationCommand;
        if (autoOrientation && (static_cast<ULONG_PTR>(lParam) != ImageGeneration || !PendingAutoCommands))
            return 0;
        if (GetCapture() != NULL) // if a drag operation is in progress, do not run commands
        {
            if (autoOrientation)
            {
                --PendingAutoCommands;
                DisplayedPrefetch.reset();
                PictView::Perf::Finish(this, "command_skipped");
            }
            return 0;
        }
        BOOL closingViewer = FALSE;
        LRESULT res = OnCommand(wParam, lParam, &closingViewer);
        if (autoOrientation && static_cast<ULONG_PTR>(lParam) == ImageGeneration && PendingAutoCommands)
            --PendingAutoCommands;
        if (!closingViewer && // if we are about to close the window (WM_CLOSE already posted), skip enabling
            HWindow != NULL)  // when closing from another thread (shutdown / Salamander main window) the window may no longer exist
        {
            Viewer->UpdateEnablers();
            Viewer->UpdateToolBar();
        }
        return res;
    }

    case WM_HOTKEY:
    {
        if (wParam == G.CaptureAtomID)
        {
            ScreenCapture();
        }
        return 0;
    }

    case WM_TIMER:
    {
        switch (wParam)
        {
        case PREFETCH_TIMER_ID:
            KillTimer(HWindow, PREFETCH_TIMER_ID);
            StartPrefetch();
            return 0;
        case CURSOR_TIMER_ID:
            if (Viewer->IsFullScreen() && CanHideCursor)
            {
                DWORD tickCount = GetTickCount();
                if (tickCount - LastMoveTickCount > 3000)
                {
                    // 3000 corresponds to three seconds after which we fade the cursor
                    HiddenCursor = TRUE;
                    SetCursor(NULL);
                }
            }
            break;
        case CAPTURE_TIMER_ID:
            ScreenCapture();
            break;
        case BRUSH_TIMER_ID:
            DrawCageRect(NULL, &TmpCageRect);
            DrawCageRect(NULL, &SelectRect);
            BrushOrg++;
            if (BrushOrg >= 8)
                BrushOrg = 0;
            DrawCageRect(NULL, &TmpCageRect);
            DrawCageRect(NULL, &SelectRect);
            break;
        case SCROLL_TIMER_ID:
        {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(HWindow, &pt);
            BOOL dirty = FALSE;
            if (pt.y < 0)
            {
                PostMessage(HWindow, WM_VSCROLL, SB_LINEUP, 0);
                dirty = TRUE;
            }
            if (pt.y > ClientRect.bottom)
            {
                PostMessage(HWindow, WM_VSCROLL, SB_LINEDOWN, 0);
                dirty = TRUE;
            }
            if (pt.x < 0)
            {
                PostMessage(HWindow, WM_HSCROLL, SB_LINEUP, 0);
                dirty = TRUE;
            }
            if (pt.x > ClientRect.right)
            {
                PostMessage(HWindow, WM_HSCROLL, SB_LINEDOWN, 0);
                dirty = TRUE;
            }
            if (dirty)
            {
                // update the cage
                POINT p;
                GetCursorPos(&p);
                ScreenToClient(HWindow, &p);
                PostMessage(HWindow, WM_MOUSEMOVE, 0, MAKELPARAM(p.x, p.y));
            }
            break;
        }
        case IMGSEQ_TIMER_ID:
        {
            KillTimer(HWindow, IMGSEQ_TIMER_ID);
            // redraw image sequence
            HDC hDC = GetDC(HWindow);

            PVCurImgInSeq = PVCurImgInSeq->pNext;
            if (!PVCurImgInSeq)
            {
                PVCurImgInSeq = PVSequence;
            }
            PaintImageSequence(NULL, hDC, FALSE);
            ReleaseDC(HWindow, hDC);
            SetTimer(HWindow, IMGSEQ_TIMER_ID, PVCurImgInSeq->Delay /*milliseconds*/, NULL);
            break;
        }
        case SAVEAS_TIMER_ID:
        {
            // Salamander is busy and doesn't tell us what the current directory is
            KillTimer(HWindow, SAVEAS_TIMER_ID);
            if (ghSaveAsWindow && (ghSaveAsWindow == HWindow))
            {
                TRACE_E("SAVEAS_TIMER_ID fired - Salamander busy?");
                // Still waiting in our window...
                PostMessage(HWindow, WM_USER_SAVEAS_INTERNAL, 0, 0);
            }
            ghSaveAsWindow = NULL;
            break;
        }
        break;
        }
        return 0;
    }

    case WM_SYSKEYDOWN:
    case WM_KEYDOWN:
    {
        BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        BOOL firstDown = (lParam & 0x40000000) == 0; // bit 30: Specifies the previous key state.
        // The value is 1 if the key is down before the message is sent, or it is zero if the key is up.
        if (shiftPressed && !ShiftKeyDown && (GetCapture() == HWindow) && (CurrTool == RT_SELECT))
        {
            // if SHIFT is pressed (or released on KEYUP), repaint the selection
            ShiftKeyDown = TRUE;
            POINT p;
            GetCursorPos(&p);
            ScreenToClient(HWindow, &p);
            PostMessage(HWindow, WM_MOUSEMOVE, 0, MAKELPARAM(p.x, p.y));
        }
        if ((wParam == VK_F10) && shiftPressed || (wParam == VK_APPS))
        {
            POINT p;
            p.x = 0;
            p.y = 0;
            ClientToScreen(HWindow, &p);
            OnContextMenu(&p);
            return 0;
        }

        if (wParam == VK_SPACE)
        {
            // if SPACE is still held from when we were dragging the cage, firstDown==FALSE
            // and switching to the next image will not happen
            // !IsCageValid(&TmpCageRect) needed fow fast-forward while the spacebar is kept down
            if (!GetCapture() && (firstDown || !IsCageValid(&TmpCageRect)))
            {
                int cmd = CMD_FILE_NEXT;
                if (controlPressed && !shiftPressed)
                    cmd = CMD_FILE_NEXTSELFILE;
                if (!controlPressed && shiftPressed)
                    cmd = CMD_FILE_LAST;
                PostMessage(Viewer->HWindow, WM_COMMAND, MAKEWPARAM(cmd, 0), 0);
            }
        }

        if (wParam == VK_ESCAPE)
        {
            if (GetCapture() == NULL)
            {
                PostMessage(Viewer->HWindow, WM_COMMAND, MAKEWPARAM(CMD_CLOSE, 0), 0);
            }
            else
            {
                ReleaseCapture();
                PostMessage(HWindow, WM_CANCELMODE, 0, 0);
            }
        }

        // if the cursor is over the window, update it
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(HWindow, &p);
        if (PtInRect(&ClientRect, p))
            OnSetCursor(HTCLIENT);
        break;
    }

    case WM_CONTEXTMENU:
    {
        if ((HWND)wParam == HWindow)
        {
            POINT p;
            if ((int)lParam == -1)
            {
                DWORD pos = GetMessagePos();
                p.x = GET_X_LPARAM(pos);
                p.y = GET_Y_LPARAM(pos);
            }
            else
            {
                p.x = GET_X_LPARAM(lParam);
                p.y = GET_Y_LPARAM(lParam);
            }
            OnContextMenu(&p);
            return 0;
        }
        break;
    }

    case WM_SYSKEYUP:
    case WM_KEYUP:
    {
        BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        if (!shiftPressed && ShiftKeyDown && GetCapture() == HWindow)
        {
            // if SHIFT is pressed (or released on KEYUP), repaint the selection
            ShiftKeyDown = FALSE;
            POINT p;
            GetCursorPos(&p);
            ScreenToClient(HWindow, &p);
            PostMessage(HWindow, WM_MOUSEMOVE, 0, MAKELPARAM(p.x, p.y));
        }
        // if the cursor is over the window, update it
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(HWindow, &p);
        if (PtInRect(&ClientRect, p))
            OnSetCursor(HTCLIENT);
        break;
    }

    case WM_LBUTTONDBLCLK:
        if (ImageLoaded && ((CurrTool == RT_HAND) || (CurrTool == RT_PIPETTE)) && !(wParam & (MK_CONTROL | MK_SHIFT)))
        {
            Viewer->ToggleFullScreen();
        }
        break;

    case WM_LBUTTONDOWN:
    {
        if (ImageLoaded)
        {
            BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            BOOL altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
            BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

            switch (CurrTool)
            {
            case RT_HAND:
            {
                if (!altPressed && (controlPressed ^ shiftPressed))
                {
                    ZoomOnTheSpot(lParam, controlPressed);
                    break;
                }
                if (((XStretchedRange > PageWidth) || (YStretchedRange > PageHeight)))
                {
                    OldMousePos = GetMessagePos();
                    SetCapture(HWindow);
                    HOldCursor = SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_HAND2)));
                }
                break;
            }

            case RT_PIPETTE:
                if (!altPressed && (controlPressed ^ shiftPressed))
                {
                    ZoomOnTheSpot(lParam, controlPressed);
                    break;
                }
                break;

            case RT_ZOOM:
            {
                if (controlPressed && !altPressed && !shiftPressed)
                {
                    ZoomIn();
                    break;
                }
                if (!controlPressed && !altPressed && shiftPressed)
                {
                    ZoomOut();
                    break;
                }
                // fall through to RT_SELECT to handle cage selection
            }
            case RT_SELECT:
            {
                if (CurrTool == RT_SELECT)
                {
                    // if a selection already existed, clear it
                    DrawCageRect(NULL, &SelectRect);
                    InvalidateCage(&SelectRect);
                }

                // start the selection only after exceeding the drag&drop threshold
                LButtonDown.x = LOWORD(lParam);
                LButtonDown.y = HIWORD(lParam);
                BeginDragDrop = TRUE;

                // store the anchor of the selection cage
                CageAnchor = LButtonDown;
                ClientToPicture(&CageAnchor);
                CageCursor = CageAnchor;

                // enable window scrolling when the cursor hits the window edges
                SetTimer(HWindow, SCROLL_TIMER_ID, 25, NULL);
                ScrollTimerIsRunning = TRUE;

                // we want to receive all messages
                SetCapture(HWindow);
                break;
            }
            } // switch (CurrTool)

            /*
        if (GetAsyncKeyState(VK_CONTROL) & 0x8000) ZoomIn();
        else
        if (GetAsyncKeyState(VK_MENU) & 0x8000) ZoomOut();
        else
        {
          if (CurrTool == RT_HAND &&
              ((XStretchedRange > PageWidth) || (YStretchedRange > PageHeight)))
          {
            OldMousePos = GetMessagePos();
            SetCapture(HWindow);
            HOldCursor = SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_HAND2)));
          }
        }
        */
        }
        break;
    }

    case WM_CANCELMODE:
    case WM_LBUTTONUP:
    {
        BOOL canceled = (uMsg != WM_LBUTTONUP);
        if (GetCapture() == HWindow)
            ReleaseCapture();
        if (ScrollTimerIsRunning)
        {
            KillTimer(HWindow, SCROLL_TIMER_ID);
            ScrollTimerIsRunning = FALSE;
        }
        if (CurrTool == RT_SELECT)
        {
            if (canceled)
                DrawCageRect(NULL, &TmpCageRect); // hide the working cage
            else
            {
                NormalizeRect(&TmpCageRect); // we want SelectRect properly oriented for further transforms (rotation, flipping)
                SelectRect = TmpCageRect;    // convert the working cage into the final selection
            }
            InvalidateCage(&TmpCageRect);
        }
        if ((CurrTool == RT_ZOOM) && ImageLoaded)
        {
            BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

            DrawCageRect(NULL, &TmpCageRect); // hide the working cage
            NormalizeRect(&TmpCageRect);

            // Ignore if SHIFT: already handled in WM_LBUTTONDOWN
            if (!canceled && !shiftPressed)
            {
                POINT pt;
                RECT r;

                if (BeginDragDrop || !IsCageValid(&TmpCageRect))
                {
                    // the cage was not stretched, perform a classic zoom
                    // 2 fast click at the same pt: BeginDragDrop is false & TmpCageRect is invalid
                    ZoomOnTheSpot(lParam, TRUE /*bZoomIn*/);
                }
                else
                {
                    double zoom, zoom2;

                    pt.x = (TmpCageRect.left + TmpCageRect.right) / 2;
                    pt.y = (TmpCageRect.top + TmpCageRect.bottom) / 2;
                    GetClientRect(HWindow, &r);
                    zoom = (double)r.right / (TmpCageRect.right - TmpCageRect.left + 1);
                    zoom2 = (double)r.bottom / (TmpCageRect.bottom - TmpCageRect.top + 1);
                    if (zoom2 < zoom)
                        zoom = zoom2;
                    LockWindowUpdate(HWindow);
                    // zoom times 100 percent times our precision (100 - 2 dec. digits)
                    ZoomTo((int)(zoom * 100 * 100));
                    PictureToClient(&pt);
                    // prevent still unscaled image from scrolling before being
                    // scaled & painted
                    HScroll(SB_THUMBPOSITION, GetScrollPos(HWindow, SB_HORZ) + pt.x - r.right / 2);
                    VScroll(SB_THUMBPOSITION, GetScrollPos(HWindow, SB_VERT) + pt.y - r.bottom / 2);
                    // NT4: Desktop icons may get repainted as a response to this
                    // LockWindowUpdate(NULL) if a zoomed image is cached by the backend
                    LockWindowUpdate(NULL);
                }
            }
            InvalidateCage(&TmpCageRect);
        }
        BeginDragDrop = FALSE;
        Viewer->UpdateEnablers();
        break;
    }

        // j.r. I had to remove this because the hand cursor flickered during zooming (if it had been used before)
        // what was it doing here???
        //    case WM_CAPTURECHANGED:
        //    {
        //      SetCursor(HOldCursor);
        //      break;
        //    }

    case WM_SETCURSOR:
    {
        if (OnSetCursor((DWORD)lParam))
            return TRUE;
        break;
    }

#ifndef ENABLE_TOOL_TIP
    case WM_MOUSELEAVE:
    {
        if (PipWindow)
            ShowWindow(PipWindow, SW_HIDE);
        break;
    }
#endif

    case WM_MOUSEMOVE:
    {
        if ((CurrTool == RT_HAND) && GetCapture() == HWindow)
        {
            DWORD newMousePos = GetMessagePos();
            int deltaX = GET_X_LPARAM(newMousePos) - GET_X_LPARAM(OldMousePos);
            int deltaY = GET_Y_LPARAM(newMousePos) - GET_Y_LPARAM(OldMousePos);
            OldMousePos = newMousePos;

            int scrollDeltaX = 0;
            int scrollDeltaY = 0;

            // if the corresponding scrollbar is visible, compute the scroll delta
            if (XStretchedRange > PageWidth)
            {
                int xPos, oldXPos;
                xPos = oldXPos = GetScrollPos(HWindow, SB_HORZ);
                xPos -= deltaX;
                if (xPos < 0)
                    xPos = 0;
                if (xPos > XStretchedRange - PageWidth)
                    xPos = XStretchedRange - PageWidth;
                if (xPos != oldXPos)
                {
                    DrawCageRect(NULL, &SelectRect);
                    SetScrollPos(HWindow, SB_HORZ, xPos, TRUE); // set the scrollbar position
                    scrollDeltaX = oldXPos - xPos;
                }
            }

            if (YStretchedRange > PageHeight)
            {
                int yPos, oldYPos;
                yPos = oldYPos = GetScrollPos(HWindow, SB_VERT);
                yPos -= deltaY;
                if (yPos < 0)
                    yPos = 0;
                if (yPos > YStretchedRange - PageHeight)
                    yPos = YStretchedRange - PageHeight;
                if (yPos != oldYPos)
                {
                    if (!scrollDeltaX)
                    {
                        // not yet called because there is no horizontal scroll needed
                        DrawCageRect(NULL, &SelectRect);
                    }
                    SetScrollPos(HWindow, SB_VERT, yPos, TRUE); // set the scrollbar position
                    scrollDeltaY = oldYPos - yPos;
                }
            }

            if (scrollDeltaX != 0 || scrollDeltaY != 0)
            {
                //          ScrollWindow(HWindow, scrollDeltaX, scrollDeltaY, NULL, NULL);//Some people prefer ScrollWindowEx
                ScrollWindowEx(HWindow, scrollDeltaX, scrollDeltaY, NULL, NULL, NULL, NULL, SW_INVALIDATE); // scroll the window content
                bDrawCageRect = FALSE;
                UpdateWindow(HWindow);
                bDrawCageRect = TRUE;
                DrawCageRect(NULL, &SelectRect);
                Sleep(1);
            }
            break;
        }
        UpdatePipetteTooltip();

        int statusBarID = 0;
        if (((CurrTool == RT_SELECT) || (CurrTool == RT_ZOOM)) && GetCapture() == HWindow)
        {
            BOOL shiftPressed = IsCageValid(&TmpCageRect) && (GetKeyState(VK_SHIFT) & 0x8000) != 0; // SHIFT = square selection
            BOOL spacePressed = IsCageValid(&TmpCageRect) && (GetKeyState(VK_SPACE) & 0x8000) != 0; // SPACE = move selection

            POINT pt;
            pt.x = (short)LOWORD(lParam);
            pt.y = (short)HIWORD(lParam);
            ClientToPicture(&pt); // convert pt into image coordinates

            if (BeginDragDrop /*&& (wParam & (MK_LBUTTON | MK_RBUTTON))*/) // "tearing" for drag&drop
            {
                int x = abs(LButtonDown.x - (short)LOWORD(lParam));
                int y = abs(LButtonDown.y - (short)HIWORD(lParam));
                if (x <= GetSystemMetrics(SM_CXDRAG) && y <= GetSystemMetrics(SM_CYDRAG)) // move
                    break;                                                                // the cursor did not move far enough from the drag start -- bail out
                BeginDragDrop = FALSE;
            }
            else
                DrawCageRect(NULL, &TmpCageRect); // hide the previous cage

            int selWidth;
            int selHeight;

            if (spacePressed)
            {
                // keep the selection size, move the origin
                selWidth = CageCursor.x - CageAnchor.x;
                selHeight = CageCursor.y - CageAnchor.y;
                // snap the position to the cursor so the selection corner aligns with the crosshair
                CageAnchor.x = pt.x - selWidth;
                CageAnchor.y = pt.y - selHeight;
            }
            else
            {
                // modify the selection size
                selWidth = pt.x - CageAnchor.x;
                selHeight = pt.y - CageAnchor.y;
            }

            TmpCageRect.left = CageAnchor.x;
            TmpCageRect.top = CageAnchor.y;
            TmpCageRect.right = TmpCageRect.left + selWidth;
            TmpCageRect.bottom = TmpCageRect.top + selHeight;

            // the cage must not extend beyond the image boundary
            ClipRect(&TmpCageRect, 0, 0, pvii.Width, pvii.Height);

            if (shiftPressed && (CurrTool == RT_SELECT))
            {
                // SHIFT modifier: draw an inscribed square
                selWidth = TmpCageRect.right - TmpCageRect.left;
                selHeight = TmpCageRect.bottom - TmpCageRect.top;
                int width = abs(selWidth), height = abs(selHeight);

                if (width * G.SelectRatioY / G.SelectRatioX < height)
                {
                    TmpCageRect.right = TmpCageRect.left + width * sgn(selWidth);
                    TmpCageRect.bottom = TmpCageRect.top + (int)((((width + 1) * G.SelectRatioY) / (int)G.SelectRatioX) - 1) * sgn(selHeight);
                }
                else
                {
                    TmpCageRect.right = TmpCageRect.left + (int)((((height + 1) * G.SelectRatioX) / (int)G.SelectRatioY) - 1) * sgn(selWidth);
                    TmpCageRect.bottom = TmpCageRect.top + height * sgn(selHeight);
                }
                if (G.SelectRatioY == G.SelectRatioX)
                {
                    statusBarID = IDS_SB_TIP_SELECT_SQUARE;
                }
            }

            DrawCageRect(NULL, &TmpCageRect); // draw the cage
            CageCursor = pt;
        }
        if (!bEatSBTextOnce)
        {
            Viewer->SetStatusBarTexts(statusBarID);
        }
        else
        {
            bEatSBTextOnce = FALSE;
        }
        break;
    }
    }
    return CWindow::WindowProc(uMsg, wParam, lParam);
} /* CRendererWindow::WindowProc */

LRESULT CALLBACK ToolTipWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CALL_STACK_MESSAGE5("ToolTipWindowProc(0x%p, 0x%X, 0x%IX, 0x%IX)", hwnd, uMsg, wParam, lParam);
    switch (uMsg)
    {
    case WM_CREATE:
    {
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)((LPCREATESTRUCT)lParam)->lpCreateParams);
        break;
    }
    case WM_PAINT: // first message - attach the object to the window
    {
        PAINTSTRUCT ps;
        RECT rc;
        HBRUSH brush, oldBrush;
        HPEN pen, oldPen;
        HDC dc = BeginPaint(hwnd, &ps);
        DWORD color = GetSysColor(COLOR_INFOBK),
              color2 = GetSysColor(COLOR_INFOTEXT);
        LPTSTR toolTipText = (LPTSTR)GetWindowLongPtr(hwnd, GWLP_USERDATA);

        SetBkColor(dc, color);
        SelectObject(dc, GetStockObject(ANSI_VAR_FONT));
        brush = CreateSolidBrush(color);
        pen = CreatePen(PS_SOLID, 1, color2);
        GetClientRect(hwnd, &rc);
        //      FillRect(dc, &rc, brush);
        oldBrush = (HBRUSH)SelectObject(dc, brush); //keep the old one
        oldPen = (HPEN)SelectObject(dc, pen);       //keep the old one
        Rectangle(dc, rc.left, rc.top, rc.right, rc.bottom);
        SelectObject(dc, oldPen);   //set the old one
        SelectObject(dc, oldBrush); //set the old one
        DeleteObject(pen);
        DeleteObject(brush);
        SetTextColor(dc, color2);
        if (toolTipText)
            TextOut(dc, /*ttr.left+1, ttr.top+*/ 3, 1, toolTipText, (int)_tcslen(toolTipText));

        EndPaint(hwnd, &ps);
        SetFocus(GetParent(hwnd));
        return 0;
    }
    case WM_MOUSEMOVE:
    {
        ShowWindow(hwnd, SW_HIDE);
        break;
    }
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void GetInfo(LPTSTR buffer, HANDLE file)
{
    FILETIME lastWrite;
    GetFileTime(file, NULL, NULL, &lastWrite);
    SYSTEMTIME st;
    FILETIME ft;
    FileTimeToLocalFileTime(&lastWrite, &ft);
    FileTimeToSystemTime(&ft, &st);

    TCHAR date[50], time[50];
    if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, &st, NULL, time, 50) == 0)
        _stprintf(time, _T("%u:%02u:%02u"), st.wHour, st.wMinute, st.wSecond);
    if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, NULL, date, 50) == 0)
        _stprintf(date, _T("%u.%u.%u"), st.wDay, st.wMonth, st.wYear);

    TCHAR number[50];
    CQuadWord size;
    DWORD err;
    if (SalamanderGeneral->SalGetFileSize(file, size, err))
        SalamanderGeneral->NumberToStr(number, size);
    else
        number[0] = 0; // error - size unknown

    _stprintf(buffer, _T("%s, %s, %s"), number, date, time);
}

void MakeValidFileName(TCHAR* path)
{
    // trim spaces at the beginning and spaces/dots at the end of the name; Explorer does it this way
    // and users pushed for the same behaviour, see https://forum.altap.cz/viewtopic.php?f=16&t=5891
    // and https://forum.altap.cz/viewtopic.php?f=2&t=4210
    TCHAR* n = path;
    while (*n != 0 && *n <= ' ')
        n++;
    if (n > path)
        memmove(path, n, (_tcslen(n) + 1) * sizeof(TCHAR));
    n = path + _tcslen(path);
    while (n > path && (*(n - 1) <= ' ' || *(n - 1) == '.'))
        n--;
    *n = 0;
}

BOOL CRendererWindow::RenameFileInternal(LPCTSTR oldPath, LPCTSTR oldName, TCHAR (&newName)[MAX_PATH], BOOL* tryAgain)
{
    BOOL renamed = FALSE;
    *tryAgain = TRUE;
    LPCTSTR s = newName;
    while (*s != 0 && *s != '\\' && *s != '/' && *s != ':' &&
           *s >= 32 && *s != '<' && *s != '>' && *s != '|' && *s != '"')
        s++;
    if (newName[0] != 0 && *s == 0)
    {
        TCHAR myOldName[MAX_PATH];
        _tcscpy(myOldName, oldName);
        TCHAR finalName[2 * MAX_PATH];
        SalamanderGeneral->MaskName(finalName, 2 * MAX_PATH, myOldName, newName);

        // strip unwanted characters from the beginning and end of the name
        MakeValidFileName(finalName);
        // trim to MAX_PATH before copying to newName; the code a few lines below reports the error
        if (_tcslen(finalName) >= MAX_PATH)
            finalName[MAX_PATH - 1] = 0;
        // update 'newName' with the new file name
        _tcscpy(newName, finalName);

        int l = (int)_tcslen(oldPath);
        TCHAR tgtPath[MAX_PATH];
        memcpy(tgtPath, oldPath, l * sizeof(TCHAR));
        if (oldPath[l - 1] != '\\')
            tgtPath[l++] = '\\';
        if (_tcslen(finalName) + l < MAX_PATH)
        {
            _tcscpy(tgtPath + l, finalName);
            TCHAR path[MAX_PATH];
            _tcscpy(path, oldPath);
            LPTSTR end = path + l;
            if (*(end - 1) != '\\')
                *--end = '\\';
            _tcscpy(path + l, oldName);

            BOOL ret = FALSE;

            // try renaming first using the long name and if that fails
            // fall back to the DOS name (handles files/directories reachable only via Unicode or DOS names)
            DWORD err = 0;
            BOOL moveRet = SalamanderGeneral->SalMoveFile(path, tgtPath, &err);
            if (!moveRet)
            {
                //err = GetLastError();
                /*
        if ((err == ERROR_FILE_NOT_FOUND || err == ERROR_INVALID_NAME) &&
            f->DosName != NULL)
        {
          strcpy(path + l, f->DosName);
          moveRet = SalMoveFile(path, tgtPath);
          if (!moveRet) err = GetLastError();
          strcpy(path + l, f->Name);
        }
        */
            }

            // report the change on the path (renamed file)
            TCHAR changedPath[MAX_PATH];
            lstrcpyn(changedPath, path, MAX_PATH);
            SalamanderGeneral->CutDirectory(changedPath);
            SalamanderGeneral->PostChangeOnPathNotification(changedPath, FALSE);

            if (moveRet)
            {
                renamed = TRUE;
                ret = TRUE;
            }
            else
            {
                if ((err == ERROR_ALREADY_EXISTS ||
                     err == ERROR_FILE_EXISTS) &&
                    SalamanderGeneral->StrICmp(path, tgtPath) != 0) // overwrite the file?
                {
                    DWORD inAttr = SalamanderGeneral->SalGetFileAttributes(path);
                    DWORD outAttr = SalamanderGeneral->SalGetFileAttributes(tgtPath);

                    if ((inAttr & FILE_ATTRIBUTE_DIRECTORY) == 0 &&
                        (outAttr & FILE_ATTRIBUTE_DIRECTORY) == 0)
                    { // only if both files are present
                        HANDLE in = CreateFile(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                                               NULL);
                        HANDLE out = CreateFile(tgtPath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                                OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                                                NULL);
                        if (in != INVALID_HANDLE_VALUE && out != INVALID_HANDLE_VALUE)
                        {
                            TCHAR iAttr[101], oAttr[101];
                            GetInfo(iAttr, in);
                            GetInfo(oAttr, out);
                            CloseHandle(in);
                            CloseHandle(out);

                            COverwriteDlg dlg(HWindow, tgtPath, oAttr, path, iAttr);
                            int res = (int)dlg.Execute();

                            switch (res)
                            {
                            case IDCANCEL:
                                ret = TRUE;
                            case IDNO:
                                err = ERROR_SUCCESS;
                                break;

                            case IDYES:
                            {
                                SalamanderGeneral->ClearReadOnlyAttr(tgtPath); // to allow it to be deleted ...
                                if (!DeleteFile(tgtPath) || !SalamanderGeneral->SalMoveFile(path, tgtPath, &err))
                                {
                                    //err = GetLastError();
                                }
                                else
                                {
                                    renamed = TRUE;
                                    err = ERROR_SUCCESS;
                                    ret = TRUE;
                                }
                                // report the change on the path (renamed file)
                                SalamanderGeneral->PostChangeOnPathNotification(changedPath, FALSE);
                                break;
                            }
                            }
                        }
                        else
                        {
                            if (in == INVALID_HANDLE_VALUE)
                                TRACE_E("Failed to open file " << path);
                            else
                                CloseHandle(in);
                            if (out == INVALID_HANDLE_VALUE)
                                TRACE_E("Failed to open file " << tgtPath);
                            else
                                CloseHandle(out);
                        }
                    }
                }

                if (err != ERROR_SUCCESS)
                    SalamanderGeneral->SalMessageBox(HWindow, SalamanderGeneral->GetErrorText(err),
                                                     LoadStr(IDS_ERRORRENAMINGFILE),
                                                     MB_OK | MB_ICONEXCLAMATION);
            }
            *tryAgain = !ret;
        }
        else
            SalamanderGeneral->SalMessageBox(HWindow, LoadStr(IDS_TOOLONGNAME),
                                             LoadStr(IDS_ERRORRENAMINGFILE),
                                             MB_OK | MB_ICONEXCLAMATION);
    }
    else
        SalamanderGeneral->SalMessageBox(HWindow, SalamanderGeneral->GetErrorText(ERROR_INVALID_NAME),
                                         LoadStr(IDS_ERRORRENAMINGFILE),
                                         MB_OK | MB_ICONEXCLAMATION);
    return renamed;
}

void CRendererWindow::OnCopyTo()
{
    CALL_STACK_MESSAGE1("CRendererWindow::OnCopyTo()");
    TCHAR dstName[MAX_PATH];
    CCopyToDlg dlg(HWindow, FileName, dstName);
    if (dlg.Execute() == IDOK)
    {
        // SHFileOperation works with multiple paths which must be NULL-separated
        // Thus extra terminating NULL is needed

        int srcListSize = (int)_tcslen(FileName) + 2;
        LPTSTR srcList = (LPTSTR)malloc(srcListSize * sizeof(TCHAR));
        if (srcList == NULL)
            return;
        memcpy(srcList, FileName, (srcListSize - 1) * sizeof(TCHAR));
        srcList[srcListSize - 1] = 0;

        int dstListSize = (int)_tcslen(dstName) + 2;
        LPTSTR dstList = (LPTSTR)malloc(dstListSize * sizeof(TCHAR));
        if (dstList == NULL)
        {
            free(srcList);
            return;
        }
        memcpy(dstList, dstName, (dstListSize - 1) * sizeof(TCHAR));
        dstList[dstListSize - 1] = 0;

        SHFILEOPSTRUCT fo;
        fo.hwnd = HWindow;
        fo.wFunc = FO_COPY;
        fo.pFrom = srcList;
        fo.pTo = dstList;
        fo.fFlags = 0;
        fo.fAnyOperationsAborted = FALSE;
        fo.hNameMappings = NULL;
        fo.lpszProgressTitle = _T("");
        // perform the actual deletion - wonderfully simple, unfortunately it occasionally crashes for them ;-)
        CALL_STACK_MESSAGE1("CRendererWindow::OnCopyTo::SHFileOperation");
        TCHAR changedPath[MAX_PATH];
        lstrcpyn(changedPath, FileName, MAX_PATH);
        if (SHFileOperation(&fo) == 0)
        {
            // report the change on the path (renamed file)
            SalamanderGeneral->CutDirectory(changedPath);
            SalamanderGeneral->PostChangeOnPathNotification(changedPath, FALSE);
        }

        free(srcList);
        free(dstList);
    }
}

void CRendererWindow::OnDelete(BOOL toRecycle)
{
    CALL_STACK_MESSAGE2("CRendererWindow::OnDelete(%d)", toRecycle);

    // SHFileOperation works with multiple paths which must be NULL-separated
    // Thus extra terminating NULL is needed

    int listSize = (int)_tcslen(FileName) + 2;
    LPTSTR list = (LPTSTR)malloc(listSize * sizeof(TCHAR));
    if (list == NULL)
        return;

    memcpy(list, FileName, (listSize - 1) * sizeof(TCHAR));
    list[listSize - 1] = 0;

    SHFILEOPSTRUCT fo;
    fo.hwnd = HWindow;
    fo.wFunc = FO_DELETE;
    fo.pFrom = list;
    fo.pTo = NULL;
    fo.fFlags = toRecycle ? FOF_ALLOWUNDO : 0;
    fo.fAnyOperationsAborted = FALSE;
    fo.hNameMappings = NULL;
    fo.lpszProgressTitle = _T("");
    // perform the actual deletion - wonderfully simple, unfortunately it occasionally crashes for them ;-)
    CALL_STACK_MESSAGE1("CRendererWindow::OnDelete::SHFileOperation");
    TCHAR changedPath[MAX_PATH];
    lstrcpyn(changedPath, FileName, MAX_PATH);
    if (SHFileOperation(&fo) == 0)
    {
        // from the return values we cannot tell whether the file was deleted or
        // the user merely pressed Cancel in the confirmation dialog
        if (!SalamanderGeneral->FileExists(FileName))
        {
            SalamanderGeneral->Free(FileName);
            FileName = SalamanderGeneral->DupStr(LoadStr(IDS_DELETED_TITLE));
            SetTitle();
        }
    }
    // report the change on the path (renamed file)
    SalamanderGeneral->CutDirectory(changedPath);
    SalamanderGeneral->PostChangeOnPathNotification(changedPath, FALSE);

    free(list);
}

LRESULT CRendererWindow::OnCommand(WPARAM wParam, LPARAM lParam, BOOL* closingViewer)
{
    CALL_STACK_MESSAGE3("CRendererWindow::OnCommand(0x%IX, 0x%IX,)", wParam, lParam);
    // files history
    if (LOWORD(wParam) >= CMD_RECENTFILES_FIRST && LOWORD(wParam) <= CMD_RECENTFILES_LAST)
    {
        int index = LOWORD(wParam) - CMD_RECENTFILES_FIRST;
        if (index < FILES_HISTORY_SIZE && G.FilesHistory[index] != NULL)
        {
            EnumFilesSourceUID = -1;
            if (!OpenFile(G.FilesHistory[index], -1, NULL))
                RemoveFromHistory(TRUE, index);
        }
        return 0;
    }
    // dirs history
    if (LOWORD(wParam) >= CMD_RECENRDIRS_FIRST && LOWORD(wParam) <= CMD_RECENTDIRS_LAST)
    {
        int index = LOWORD(wParam) - CMD_RECENRDIRS_FIRST;
        if (index < DIRS_HISTORY_SIZE && G.DirsHistory[index] != NULL)
            if (!OnFileOpen(G.DirsHistory[index]))
                RemoveFromHistory(FALSE, index);
        return 0;
    }

    switch (LOWORD(wParam))
    {
    case CMD_OPEN:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        if (!Loading)
        {
            TCHAR path[MAX_PATH];

            *path = 0;
            if (FileName && (*FileName != '<'))
            {
                // not clipboard, capture, scanned image
                LPTSTR s = _tcsrchr(FileName, '\\');
                if (s)
                {
                    if (s[-1] == ':')
                    {
                        s++; // root dir -> keep the backslash
                    }
                    lstrcpyn(path, FileName, (int)min(s - FileName + 1, SizeOf(path)));
                }
            }
            OnFileOpen(path);
        }
        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_SAVEAS:
    {
        if ((FileName[0] == '<') && !G.Save.RememberPath)
        {
            ghSaveAsWindow = HWindow;
            // Allow CMD_INTERNAL_SAVEAS 500 ms before we give up
            SetTimer(HWindow, SAVEAS_TIMER_ID, 500, NULL);
            SalamanderGeneral->PostMenuExtCommand(CMD_INTERNAL_SAVEAS, FALSE);
        }
        else
        {
            PostMessage(HWindow, WM_USER_SAVEAS_INTERNAL, 0, 0);
        }
        return 0;
    }

    case CMD_RELOAD:
    {
        if (!Viewer->Enablers[vweFileOpened2])
            return 0;

        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        if (Loading)
        {
            Canceled = TRUE; //postpone
            PostMessage(HWindow, WM_COMMAND, CMD_RELOAD, 0);
        }
        else
            OpenFile(FileName, -1, NULL);

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_FILE_FIRST:
    case CMD_FILE_PREV:
    case CMD_FILE_NEXT:
    case CMD_FILE_PREVSELFILE:
    case CMD_FILE_NEXTSELFILE:
    case CMD_FILE_LAST:
    {
        if (FileName == NULL || *FileName != '<' || _tcscmp(FileName, LoadStr(IDS_DELETED_TITLE)) == 0)
        {
            if (!Loading)
                PictView::Perf::Begin(this, "navigation");
            PictView::Perf::Scope performanceNavigation(PictView::Perf::Phase::Navigation);
            BOOL ok = FALSE;
            BOOL srcBusy = FALSE;
            BOOL noMoreFiles = FALSE;
            std::basic_string<TCHAR> fileName;
            LPCTSTR reallyOpenedFileName, openedFileName = FileName;
            BOOL deletedFile = FileName != NULL && _tcscmp(FileName, LoadStr(IDS_DELETED_TITLE)) == 0;
            if (deletedFile)
                openedFileName = NULL;
            int enumFilesCurrentIndex = EnumFilesCurrentIndex;
            int what = LOWORD(wParam);
            reallyOpenedFileName = openedFileName;
            do
            {
                if ((what == CMD_FILE_PREV) || (what == CMD_FILE_LAST) || (what == CMD_FILE_PREVSELFILE))
                {
                    if (what == CMD_FILE_LAST)
                        enumFilesCurrentIndex = -1;
                    ok = PictViewGetPreviousFileName(EnumFilesSourceUID,
                                                                         &enumFilesCurrentIndex,
                                                                         reallyOpenedFileName,
                                                                         what == CMD_FILE_PREVSELFILE,
                                                                         TRUE, fileName,
                                                                         &noMoreFiles, &srcBusy);
                    if (ok && (what == CMD_FILE_PREVSELFILE)) // process only selected files
                    {
                        BOOL isSrcFileSel = FALSE;
                        ok = PictViewIsFileSelected(EnumFilesSourceUID,
                                                                            enumFilesCurrentIndex,
                                                                            fileName.c_str(), &isSrcFileSel,
                                                                            &srcBusy);
                        if (ok && !isSrcFileSel)
                            ok = FALSE;
                    }
                }
                else
                {
                    if (what == CMD_FILE_FIRST)
                    {
                        enumFilesCurrentIndex = -1;
                    }
                    else
                    {
                        if (deletedFile && enumFilesCurrentIndex >= 0)
                            enumFilesCurrentIndex--; // ensure that after deleting a file with Space (next-file) we do not skip the next file due to panel shifts
                    }
                    ok = PictViewGetNextFileName(EnumFilesSourceUID,
                                                                     &enumFilesCurrentIndex,
                                                                     reallyOpenedFileName,
                                                                     what == CMD_FILE_NEXTSELFILE,
                                                                     TRUE, fileName,
                                                                     &noMoreFiles, &srcBusy);
                    if (ok && (what == CMD_FILE_NEXTSELFILE)) // process only selected files
                    {
                        BOOL isSrcFileSel = FALSE;
                        ok = PictViewIsFileSelected(EnumFilesSourceUID,
                                                                            enumFilesCurrentIndex,
                                                                            fileName.c_str(), &isSrcFileSel,
                                                                            &srcBusy);
                        if (ok && !isSrcFileSel)
                            ok = FALSE;
                    }
                }
                // repeat the search file if the found one is not supported by us
                reallyOpenedFileName = fileName.c_str();
            } while (ok && (!Loading && !InterfaceForViewer.CanViewFile(fileName.c_str())) && (what != CMD_FILE_FIRST) && (what != CMD_FILE_LAST));

            if (ok) // we have a new name
            {
                if (openedFileName == NULL || _tcscmp(fileName.c_str(), openedFileName) != 0)
                {
                    if (Loading)
                    {
                        // if loading is in progress, interrupt it and finish the operation afterwards
                        Canceled = TRUE;
                        PostMessage(HWindow, WM_COMMAND, wParam, lParam);
                        return 0;
                    }

                    if (Viewer->Lock != NULL)
                    {
                        SetEvent(Viewer->Lock);
                        Viewer->Lock = NULL; // from now on only the disk cache handles it
                    }
                    PrefetchPrevious = what == CMD_FILE_PREV || what == CMD_FILE_PREVSELFILE || what == CMD_FILE_LAST;
                    if (!OpenFile(fileName.c_str(), -1, NULL, true))
                    {
                        // the image is corrupted, close the current one
                        if (PVHandle != NULL)
                        {
                            if (PVSequence)
                            {
                                KillTimer(HWindow, IMGSEQ_TIMER_ID);
                            }
                            PVCurImgInSeq = PVSequence = NULL;
                            PVW32DLL.PVCloseImage(PVHandle);
                            PVHandle = NULL;
                        }
                        ImageLoaded = FALSE;
                        SetTitle();
                        // Viewer->UpdateEnablers();   // unnecessary, it runs right after this method finishes
                        if (FileName != NULL)
                        {
                            SalamanderGeneral->Free(FileName);
                            FileName = NULL;
                        }
                    }

                    // set the index even if we fail so the user can move to the next/previous image
                    EnumFilesCurrentIndex = enumFilesCurrentIndex;
                }
                else
                    PictView::Perf::Finish(this, "same_target");
            }
            else
            {
                PictView::Perf::Finish(this, srcBusy ? "source_busy" : "no_target");
                Viewer->SetStatusBarTexts(IDS_NO_MORE_IMAGES);
                bEatSBTextOnce = TRUE;
            }
        }
        return 0;
    }

    case CMD_IMG_FOCUS:
    {
        if (!Viewer->Enablers[vweFileOpened2])
            return 0;
        if (SalamanderGeneral->SalamanderIsNotBusy(NULL))
        {
            // we cannot stay in full screen, otherwise we could not bring up Salamander's main window
            if (Viewer->IsFullScreen())
                Viewer->ToggleFullScreen();

            lstrcpyn(Focus_Path, FileName, MAX_PATH);
            SalamanderGeneral->PostMenuExtCommand(CMD_INTERNAL_FOCUS, TRUE);
            Sleep(500);        // switching to another window occurs, so in theory this Sleep should not hurt anything
            Focus_Path[0] = 0; // after 0.5 seconds we no longer want the focus (handles hitting the beginning of Salamander's BUSY mode)
        }
        else
            SalamanderGeneral->SalMessageBox(HWindow, LoadStr(IDS_SAL_IS_BUSY), LoadStr(IDS_PLUGINNAME), MB_ICONINFORMATION);
        return 0;
    }

    case CMD_IMG_RENAME:
    {
        if (!Viewer->Enablers[vweFileOpened2])
            return 0;
        LPCTSTR s = _tcsrchr(FileName, '\\');
        if (s == NULL)
            return 0;

        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        TCHAR oldPath[MAX_PATH];
        TCHAR oldName[MAX_PATH];
        memcpy(oldPath, FileName, (s - FileName) * sizeof(TCHAR));
        oldPath[s - FileName] = 0;
        _tcscpy(oldName, s + 1);

        TCHAR newName[MAX_PATH];
        _tcscpy(newName, s + 1);
        CRenameDialog dlg(HWindow, newName, MAX_PATH);
        while (1)
        {
            if (dlg.Execute() == IDOK)
            {
                BOOL tryAgain;
                BOOL renamed = RenameFileInternal(oldPath, oldName, newName, &tryAgain);
                /*  // Petr: I commented out this heavy refresh because it is obsolete - refresh happens even in Salamander's inactive main window
          int sourcePanel;

          if (SalamanderGeneral->IsFileEnumSourcePanel(EnumFilesSourceUID, &sourcePanel))
            SalamanderGeneral->PostMenuExtCommand(sourcePanel == PANEL_LEFT ? CMD_INTERNAL_REFRESHLPANEL : CMD_INTERNAL_REFRESHRPANEL, TRUE);  // trigger a refresh even in the inactive panel to keep Next/Previous file navigation from the source working correctly
*/
                if (renamed)
                {
                    if (FileName != NULL)
                    {
                        SalamanderGeneral->Free(FileName);
                        FileName = NULL;
                    }

                    TCHAR newFileName[MAX_PATH];
                    int l = (int)_tcslen(oldPath);
                    memcpy(newFileName, oldPath, l * sizeof(TCHAR));
                    if (oldPath[l - 1] != '\\')
                        newFileName[l++] = '\\';
                    _tcscpy(newFileName + l, newName);
                    FileName = SalamanderGeneral->DupStr(newFileName);
                    SetTitle();
                    break;
                }
                else if (!tryAgain)
                    break;
            }
            else
                break;
        }
        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_IMG_COPYTO:
    {
        if (!Viewer->Enablers[vweFileOpened2])
            return 0;
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        OnCopyTo();

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_IMG_DELETE:
    {
        if (!Viewer->Enablers[vweFileOpened2])
            return 0;

        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        OnDelete((GetKeyState(VK_SHIFT) & 0x8000) == 0);
        /*  // Petr: I commented out this heavy refresh because it is obsolete - refresh happens even in Salamander's inactive main window
      int sourcePanel;

      if (SalamanderGeneral->IsFileEnumSourcePanel(EnumFilesSourceUID, &sourcePanel))
        SalamanderGeneral->PostMenuExtCommand(sourcePanel == PANEL_LEFT ? CMD_INTERNAL_REFRESHLPANEL : CMD_INTERNAL_REFRESHRPANEL, TRUE);  // trigger a refresh even in the inactive panel to keep Next/Previous file navigation from the source working correctly
*/
        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_PRINT:
    {
        if (!Viewer->Enablers[vweFileOpened])
            return 0;

        CPrintParams params;
        params.pPVII = &pvii;
        params.PVHandle = PVHandle;
        params.ImageCage = IsCageValid(&SelectRect) ? &SelectRect : NULL;
        params.bMirrorHor = fMirrorHor;
        params.bMirrorVert = fMirrorVert;

        CALL_STACK_MESSAGE1("CMD_PRINT 1");

        // the dialog carries printer, paper, etc. settings, so we allocate it
        // to preserve the settings for another print from this window
        if (pPrintDlg == NULL)
        {
            pPrintDlg = new CPrintDlg(HWindow, &params);
            if (!pPrintDlg->MyGetDefaultPrinter())
            {
                delete pPrintDlg;
                pPrintDlg = NULL;
            }
        }
        else
        {
            pPrintDlg->UpdateImageParams(&params);
        }

        if (pPrintDlg != NULL)
        {
            if (pPrintDlg->Execute() == IDOK)
            {
                DOCINFO docInfo;
                HDC HPrinterDC = pPrintDlg->HPrinterDC;
                int horDPI = GetDeviceCaps(HPrinterDC, LOGPIXELSX);
                int vertDPI = GetDeviceCaps(HPrinterDC, LOGPIXELSY);
                int h = GetDeviceCaps(HPrinterDC, HORZRES);
                int v = GetDeviceCaps(HPrinterDC, VERTRES);
                int prevWidth, prevHeight, prevLeft, prevTop;
                RECT r, *pR = NULL;
                double scaleX = (double)horDPI / 72;
                double scaleY = (double)vertDPI / 72;
                bool bSuccess;
                DWORD LastError;
                //           int      OldMapMode = -1;

                /*           if ((pvii.Width*2 < h) && (pvii.Height*2 < v) && (pvii.Colors > 256)) {
              // optimization to make print data smaller
              // better solution would be to use StretchBlt instead -> wait for next version
              // Doesn't work on HP LJ 5L on NT4  :-(
              SIZE     vwPort;

              OldMapMode = SetMapMode(HPrinterDC, MM_ANISOTROPIC);
              SetWindowExtEx(HPrinterDC, h, v, NULL);
              SetWindowOrgEx(HPrinterDC, 0, 0, NULL);
              SetViewportExtEx(HPrinterDC, 2*h, 2*v, NULL);
              SetViewportOrgEx(HPrinterDC, 0, 0, NULL);
              GetMapMode(HPrinterDC);
              GetViewportExtEx(HPrinterDC, &vwPort);
              if ((vwPort.cx == 2*h) && (vwPort.cy == 2*v)) {
                 // success
                 h /= 2; v /= 2;
              }
           }*/

                CALL_STACK_MESSAGE1("CMD_PRINT 2");

                // get the printed image size in pixels
                if (pPrintDlg->Params.bFit)
                {
                    prevWidth = h;
                    prevHeight = v;
                    if (pPrintDlg->Params.bKeepAspect)
                    {
                        double ratioX, ratioY;

                        ratioX = h / (pPrintDlg->origImgWidth * scaleX);
                        ratioY = v / (pPrintDlg->origImgHeight * scaleY);
                        ratioX /= ratioY;
                        if (ratioX > 1)
                        {
                            prevWidth = (int)(prevWidth / ratioX);
                        }
                        else
                        {
                            prevHeight = (int)(prevHeight * ratioX);
                        }
                    }
                }
                else
                {
                    // from points to pixels
                    prevWidth = abs((int)(pPrintDlg->Params.Width * scaleX));
                    prevHeight = abs((int)(pPrintDlg->Params.Height * scaleY));
                }
                prevLeft = prevTop = 0;
                // get top-left coordinates
                if (!pPrintDlg->Params.bFit || pPrintDlg->Params.bKeepAspect)
                {
                    if (pPrintDlg->Params.bCenter)
                    {
                        prevLeft = (h - prevWidth) / 2;
                        prevTop = (v - prevHeight) / 2;
                    }
                    else
                    {
                        prevLeft = (int)(pPrintDlg->Params.Left * scaleX);
                        prevTop = (int)(pPrintDlg->Params.Top * scaleY);
                    }
                }
                // printing selection -> update total size, specify printed region
                if (pPrintDlg->Params.ImageCage && pPrintDlg->Params.bSelection)
                {
                    int selWidth, selHeight;

                    // printed region (=clipping area)
                    pR = &r;
                    r.left = prevLeft;
                    r.top = prevTop;
                    r.right = prevLeft + prevWidth;
                    r.bottom = prevTop + prevHeight;
                    // get real image size for scaling
                    selWidth = params.ImageCage->right - params.ImageCage->left + 1;
                    selHeight = params.ImageCage->bottom - params.ImageCage->top + 1;
                    prevWidth = prevWidth * pvii.Width / selWidth;
                    prevHeight = prevHeight * pvii.Height / selHeight;
                    scaleX = (double)prevWidth / pvii.Width;
                    scaleY = (double)prevHeight / pvii.Height;
                    // get the top left corner of the full image
                    if (pPrintDlg->Params.Width < 0)
                    {
                        prevLeft -= (int)((pvii.Width - params.ImageCage->right - 1) * scaleX);
                    }
                    else
                    {
                        prevLeft -= (int)(params.ImageCage->left * scaleX);
                    }
                    if (pPrintDlg->Params.Height < 0)
                    {
                        prevTop -= (int)((pvii.Height - params.ImageCage->bottom - 1) * scaleY);
                    }
                    else
                    {
                        prevTop -= (int)(params.ImageCage->top * scaleY);
                    }
                }

                memset(&docInfo, 0, sizeof(docInfo));
                docInfo.cbSize = sizeof(docInfo);
                docInfo.lpszDocName = FileName;
                Viewer->SetStatusBarTexts(IDS_PRINTING);
                bSuccess = FALSE;
                LastError = 0;
                if (StartDoc(HPrinterDC, &docInfo) > 0)
                {
                    if (StartPage(HPrinterDC) > 0)
                    {
                        DWORD stretchedWidth = prevWidth * (1 - 2 * (pPrintDlg->Params.bMirrorHor ^ (pPrintDlg->Params.Width < 0)));
                        DWORD stretchedHeight = prevHeight * (1 - 2 * (pPrintDlg->Params.bMirrorVert ^ (pPrintDlg->Params.Height < 0)));

                        CALL_STACK_MESSAGE4("CMD_PRINT 3: %ux%u, %u", stretchedWidth, stretchedHeight, pvii.Colors);
                        PVW32DLL.PVSetStretchParameters(PVHandle, stretchedWidth, stretchedHeight, COLORONCOLOR);

                        if (!pR)
                        {
                            // don't print outside paper -> optimize scaling
                            r.left = max(0, prevLeft);
                            r.top = max(0, prevTop);
                            r.right = min(h, prevLeft + prevWidth);
                            r.bottom = min(v, prevTop + prevHeight);
                            pR = &r;
                        }
                        CALL_STACK_MESSAGE1("CMD_PRINT 4");
                        if (PVC_OK == PVW32DLL.PVDrawImage(PVHandle, HPrinterDC, prevLeft, prevTop, pR))
                        {
                            bSuccess = TRUE;
                        }
                        else
                        {
                            LastError = GetLastError();
                        }
                        CALL_STACK_MESSAGE1("CMD_PRINT 5");
                        // restore scaling for display
                        PVW32DLL.PVSetStretchParameters(PVHandle, XStretchedRange * (1 - 2 * fMirrorHor),
                                                        YStretchedRange * (1 - 2 * fMirrorVert), /*pvii.Colors == 2 ? BLACKONWHITE : */ COLORONCOLOR);
                        EndPage(HPrinterDC); // resets value returned by GetLastError()
                    }
                    else
                    {
                        LastError = GetLastError();
                    }
                    EndDoc(HPrinterDC); // resets value returned by GetLastError()
                }
                else
                {
                    LastError = GetLastError();
                }
                /*           if (OldMapMode >= 0) {
              // Restore previous: FinePrint driver for WNT 4.7x seems to remember all HDC changes
              SetViewportExtEx(HPrinterDC, GetDeviceCaps(HPrinterDC, HORZRES), 
                GetDeviceCaps(HPrinterDC, VERTRES), NULL);
              SetMapMode(HPrinterDC, OldMapMode);
           }*/
                // remove Printing... from Status bar
                Viewer->SetStatusBarTexts();
                if (!bSuccess)
                {
                    TCHAR errTmp[MAX_PATH + 20];
                    TCHAR errBuff[164];

                    if (LastError)
                    {
                        SalamanderGeneral->GetErrorText(LastError, errTmp, SizeOf(errTmp));
                    }
                    else
                    {
                        _tcscpy(errTmp, LoadStr(IDS_UNKNOWN_ERROR));
                        _tcscat(errTmp, LoadStr(IDS_CHECK_EVENTLOG));
                    }
                    _stprintf(errBuff, LoadStr(IDS_PRINTING_FAILED), errTmp);
                    SalamanderGeneral->SalMessageBox(HWindow, errBuff, LoadStr(IDS_ERRORTITLE), MB_ICONSTOP);
                }
            }
        }
        return 0;
    }

    case CMD_ABOUT:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        CAboutDialog dlg(HWindow);
        dlg.Execute();

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_HELP_CONTENTS:
    case CMD_HELP_INDEX:
    case CMD_HELP_SEARCH:
    {
        CHtmlHelpCommand command;
        DWORD_PTR dwData = 0;
        switch (LOWORD(wParam))
        {
        case CMD_HELP_CONTENTS:
        {
            SalamanderGeneral->OpenHtmlHelp(HWindow, HHCDisplayContext, IDH_INTRODUCTION, TRUE); // we do not want two message boxes in a row
            command = HHCDisplayTOC;
            break;
        }

        case CMD_HELP_INDEX:
        {
            command = HHCDisplayIndex;
            break;
        }

        case CMD_HELP_SEARCH:
        {
            command = HHCDisplaySearch;
            break;
        }
        }

        SalamanderGeneral->OpenHtmlHelp(HWindow, command, dwData, FALSE);
        break;
    }

    case CMD_IMG_PROP:
    {
        if (pvii.Width != CW_USEDEFAULT)
        {
            int nFrames = 0;
            LPPVImageSequence pSeq = PVSequence;

            while (pSeq)
            {
                nFrames++;
                pSeq = pSeq->pNext;
            }

            if (HiddenCursor) // to make the mouse cursor visible in the dialog
            {
                HiddenCursor = FALSE;
                POINT p;
                GetCursorPos(&p);
                SetCursorPos(p.x, p.y);
            }

            BOOL oldCanHideCursor = CanHideCursor;
            CanHideCursor = FALSE;

            CImgPropDialog dlg(HWindow, &pvii, Comment, nFrames);
            dlg.Execute();

            CanHideCursor = oldCanHideCursor;
        }
        return 0;
    }

    case CMD_IMG_EXIF:
    {
        if (ImageLoaded && (pvii.Flags & PVFF_EXIF) && InitEXIF(HWindow, FALSE))
        {
            if (HiddenCursor) // to make the mouse cursor visible in the dialog
            {
                HiddenCursor = FALSE;
                POINT p;
                GetCursorPos(&p);
                SetCursorPos(p.x, p.y);
            }

            BOOL oldCanHideCursor = CanHideCursor;
            CanHideCursor = FALSE;

            // Digital camera RAWs are multipage TIFFs but may be marked as JPEG
            CExifDialog dlg(HWindow, FileName, ((PVF_JPG == pvii.Format) && (1 < pvii.NumOfImages)) ? PVF_TIFF : pvii.Format);
            dlg.Execute();

            CanHideCursor = oldCanHideCursor;
        }
        return 0;
    }

    case CMD_IMG_HISTOGRAM:
    {
        if (ImageLoaded)
        {
            DWORD luminosity[256], red[256], green[256], blue[256], rgb[256];
            LPDWORD data[5];

            if (!HiddenCursor)
                SetCursor(LoadCursor(NULL, IDC_WAIT));

            GetHistogramData(luminosity, red, green, blue, rgb);
            data[CHistogramControl::Luminosity] = luminosity;
            data[CHistogramControl::Red] = red;
            data[CHistogramControl::Green] = green;
            data[CHistogramControl::Blue] = blue;
            data[CHistogramControl::RGBSum] = rgb;

            if (HiddenCursor) // to make the mouse cursor visible in the dialog
            {
                HiddenCursor = FALSE;
                POINT p;
                GetCursorPos(&p);
                SetCursorPos(p.x, p.y);
            }

            BOOL oldCanHideCursor = CanHideCursor;
            CanHideCursor = FALSE;

            SetCursor(LoadCursor(NULL, IDC_ARROW));

            CHistogramWindow(Viewer, data).Show();

            CanHideCursor = oldCanHideCursor;
        }
        return 0;
    }

    case CMD_CFG:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        OnConfiguration(HWindow);

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_COPY:
    {
        if (OpenClipboard(NULL))
        {
            if (EmptyClipboard())
            {
                RECT r; // 'r' is in image coordinates 1=1 px; origin [0,0]

                if (IsCageValid(&SelectRect))
                {
                    r = SelectRect;
                    NormalizeRect(&r);
                    r.right++;
                    r.bottom++;
                }
                else
                {
                    r.left = 0;
                    r.top = 0;
                    r.right = pvii.Width;
                    r.bottom = pvii.Height;
                }

                HDC hDC = GetDC(NULL);
                HDC hMemDC = CreateCompatibleDC(hDC);
                HBITMAP hBmp = CreateCompatibleBitmap(hDC, r.right - r.left, r.bottom - r.top);
                ReleaseDC(NULL, hDC);
                HBITMAP hOldBmp = (HBITMAP)SelectObject(hMemDC, hBmp);

                // j.r. FIXME: we now need to convince the engine to render the rectangle defined by 'r'
                // at coordinates 0,0 into the bitmap selected into hMemDC at a 1:1 scale
                // Would we need to temporarily change the parameters via PVSetStretchParameters and then restore them?
                // Would a set of PUSH/POP methods be useful for this?
                // How do I specify that only that rectangle should be painted?
                if (PVSequence)
                {
                    SetWindowOrgEx(hMemDC, r.left, r.top, NULL);
                    PaintImageSequence(NULL, hMemDC, TRUE);
                }
                else
                {
                    // Patera 2004.10.26: Rysavy wants 1:1 copy to clipboard; I have always preferred current zoom
                    RECT paintRect;

                    paintRect.left = paintRect.top = 0;
                    paintRect.right = pvii.Width;
                    paintRect.bottom = pvii.Height;
                    PVW32DLL.PVSetStretchParameters(PVHandle, pvii.Width * (1 - 2 * fMirrorHor),
                                                    pvii.Height * (1 - 2 * fMirrorVert), /*pvii.Colors == 2 ? BLACKONWHITE : */ COLORONCOLOR);
                    PVW32DLL.PVDrawImage(PVHandle, hMemDC, -r.left, -r.top, &paintRect);
                    PVW32DLL.PVSetStretchParameters(PVHandle, XStretchedRange * (1 - 2 * fMirrorHor),
                                                    YStretchedRange * (1 - 2 * fMirrorVert), /*pvii.Colors == 2 ? BLACKONWHITE : */ COLORONCOLOR);
                }

                SelectObject(hMemDC, hOldBmp);
                DeleteDC(hMemDC);

                SetClipboardData(CF_BITMAP, hBmp);
                // !attention! the clipboard took ownership of the bitmap, do not destroy it
            }
            CloseClipboard();
        }
        return 0;
    }

        /*
    case CMD_COPY:
          if (OpenClipboard(NULL))
          {
            if (EmptyClipboard())
            {
               HDC     dc1, dc2;
               HBITMAP bmp;
               RECT    r;//, r2;

//               r2.top = 0; r2.bottom = YStretchedRange; r2.left = 0; r2.right = XStretchedRange;
               if (ISSELECTION) {
                  r.left = (int)SelectRect.left;
                  r.top = (int)SelectRect.top;
                  r.right = (int)SelectRect.right;
                  r.bottom = (int)SelectRect.bottom;
                  if (r.left > r.right) {
                     register int tmp = r.left;
                     r.left = r.right;
                     r.right = tmp;
                  }
                  if (r.top > r.bottom) {
                     register int tmp = r.top;
                     r.top = r.bottom;
                     r.bottom = tmp;
                  }
//                  if ((r.left > 0) || (XStart > 0)) {
                  if (r.left != GetScrollPos(HWindow, SB_HORZ)) { // can be -1
                     r.left++;
                  }
//                  if ((r.top > 0)) {
                  if (r.top != GetScrollPos(HWindow, SB_VERT)) { // can be -1
                     r.top++;
                  }
//                  if ((r.right <= XStretchedRange) || (XStart > 0)) {
//                  if (r.right != XStretchedRange) {
                     r.right--;
//                  }
//                  if ((r.bottom <= YStretchedRange) || (YStart > 0)) {
//                  if (r.bottom != YStretchedRange) {
                     r.bottom--;
//                  }
               } else {
                  r.top = 0; r.bottom = YStretchedRange; r.left = 0; r.right = XStretchedRange;
//                  r = r2;
               }

               dc1 = GetWindowDC(HWindow);
               dc2 = CreateCompatibleDC(dc1);
               bmp = CreateCompatibleBitmap(dc1, r.right-r.left, r.bottom-r.top);//XStretchedRange, YStretchedRange);
               bmp = (HBITMAP) SelectObject(dc2, bmp);

               //FillRect(dc2, &r2, (HBRUSH)(COLOR_WINDOW+1));
               if (PVSequence) {
                  PaintImageSequence(NULL, dc2, TRUE);
               } else {
                  PVW32DLL.PVDrawImage(PVHandle, dc2, -r.left, -r.top, NULL);//&r);
               }
               bmp = (HBITMAP) SelectObject(dc2, bmp);
               SetClipboardData(CF_BITMAP, bmp);
               DeleteDC(dc2);
               ReleaseDC(HWindow, dc1);
            }
            CloseClipboard();
          }
          break;
*/
    case CMD_PASTE:
        LPPVHandle pvhnd;
        PVImageInfo pvii2;
        PVCODE result;

        result = PVW32DLL.PVLoadFromClipboard(&pvhnd, &pvii2, sizeof(pvii2));
        if (result == PVC_OK)
        {
            if (PVSequence)
            {
                KillTimer(HWindow, IMGSEQ_TIMER_ID);
            }
            PVCurImgInSeq = PVSequence = NULL;
            PVW32DLL.PVCloseImage(PVHandle);
            PVHandle = pvhnd;
            memcpy(&pvii, &pvii2, sizeof(pvii2));
            InvalidateRect(HWindow, NULL, FALSE);
            EnumFilesSourceUID = -1;
            SalamanderGeneral->Free(FileName);
            FileName = SalamanderGeneral->DupStr(LoadStr(IDS_CLIPBOARD_TITLE));
            fMirrorHor = fMirrorVert = FALSE;
            XStretchedRange = XRange = max(1, pvii.Width);
            YStretchedRange = YRange = pvii.Height;
            ZoomFactor = ZOOM_SCALE_FACTOR;
            ZoomIndex = 0;
            ZoomType = G.ZoomType;
            ImageLoaded = TRUE;
            InvalidateCage(&SelectRect);
            TryEnterHandToolMode();
            WMSize();
            PostMessage(HWindow, WM_MOUSEMOVE, 0, 0); // update SB
        }
        break;

    case CMD_PREVPAGE:
    case CMD_FIRSTPAGE:
    {
        if (Viewer->Enablers[vwePrevPage])
        {
            if (Loading)
            {
                Canceled = TRUE;
                PostMessage(HWindow, WM_COMMAND, wParam, lParam);
            }
            else
            {
                if (LOWORD(wParam) == CMD_PREVPAGE)
                    pvii.CurrentImage--;
                else
                    pvii.CurrentImage = 0;
                InitiatePageLoad();
            }
        }
        return 0;
    }

    case CMD_NEXTPAGE:
    case CMD_LASTPAGE:
    {
        if (Viewer->Enablers[vweNextPage])
        {
            if (Loading)
            {
                Canceled = TRUE;
                PostMessage(HWindow, WM_COMMAND, wParam, lParam);
            }
            else
            {
                if (LOWORD(wParam) == CMD_NEXTPAGE)
                    pvii.CurrentImage++;
                else
                    pvii.CurrentImage = pvii.NumOfImages - 1;
                InitiatePageLoad();
            }
        }
        return 0;
    }

    case CMD_PAGE_INTERNAL:
    {
        // numbering: 0 ... pvii.NumOfImages-1
        if ((DWORD)lParam < pvii.NumOfImages)
        {
            if (Loading)
            {
                Canceled = TRUE;
                PostMessage(HWindow, WM_COMMAND, wParam, lParam);
            }
            else
            {
                pvii.CurrentImage = (DWORD)lParam; // FIXME_X64 - temporary cast to DWORD, it is not a pointer?
                InitiatePageLoad();
            }
        }
        return 0;
    }

    case CMD_PAGE:
    {
        if (Viewer->Enablers[vweMorePages])
        {
            DWORD currImg = pvii.CurrentImage;
            CPageDialog dlg(HWindow, &pvii.CurrentImage, pvii.NumOfImages);
            if ((dlg.Execute() == IDOK) && (currImg != pvii.CurrentImage))
            {
                if (Loading)
                {
                    // must postpone because we are now called from ProgressProcedure
                    Canceled = TRUE;
                    PostMessage(HWindow, WM_COMMAND, CMD_PAGE_INTERNAL, pvii.CurrentImage);
                    pvii.CurrentImage = currImg;
                }
                else
                {
                    if (PVC_OK != InitiatePageLoad())
                    {
                        // unsupported page? Can happen in Digital Camera Raw TIFFs
                        pvii.CurrentImage = currImg;
                    }
                }
            }
        }
        return 0;
    }

    case CMD_ZOOM_TO:
        if (ImageLoaded)
        {
            if (HiddenCursor) // to make the mouse cursor visible in the dialog
            {
                HiddenCursor = FALSE;
                POINT p;
                GetCursorPos(&p);
                SetCursorPos(p.x, p.y);
            }

            BOOL oldCanHideCursor = CanHideCursor;
            CanHideCursor = FALSE;

            ZoomTo(-1);

            CanHideCursor = oldCanHideCursor;
        }
        return 0;

    case CMD_ZOOM_IN:
        if (ImageLoaded)
        {
            ZoomIn();
            UpdateInfos();
        }
        return 0;

    case CMD_ZOOM_INMAX:
        if (ImageLoaded)
        {
            // maximum zoom times 100 percent times our precision (100 - 2 dec. digits)
            ZoomTo(ZOOM_MAX * 100 * 100);
        }
        return 0;

    case CMD_ZOOM_OUT:
        if (ImageLoaded)
        {
            ZoomOut();
            UpdateInfos();
        }
        return 0;

    case CMD_ZOOMWIDTH:
        if (ImageLoaded)
        {
            ZoomType = eShrinkToWidth;
            WMSize();
            InvalidateRect(HWindow, NULL, FALSE);
        }
        return 0;

    case CMD_ZOOMWHOLE:
        if (ImageLoaded)
        {
            ZoomType = eShrinkToFit;
            WMSize();
            InvalidateRect(HWindow, NULL, FALSE);
        }
        return 0;

    case CMD_ZOOMACTUAL:
        if (ImageLoaded)
        {
            ZoomType = eZoomOriginal;
            WMSize();
            InvalidateRect(HWindow, NULL, FALSE);
        }
        return 0;

    case CMD_CAPTURE:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        CCaptureDialog dlg(HWindow);
        if (dlg.Execute() == IDOK)
            PostMessage(HWindow, WM_COMMAND, CMD_CAPTURE_INTERNAL, 0);

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_CAPTURE_INTERNAL:
    {
        if (G.CaptureTrigger == CAPTURE_TRIGGER_HOTKEY)
        {
            if (RegisterHotKey(HWindow, G.CaptureAtomID, HIBYTE(G.CaptureHotKey), LOBYTE(G.CaptureHotKey)) == 0)
                return 0;
        }
        else
        {
            if (SetTimer(HWindow, CAPTURE_TIMER_ID, 1000 * G.CaptureTimer, NULL) == 0)
                return 0;
        }

        ShowWindow(Viewer->HWindow, SW_MINIMIZE);
        SetWindowText(Viewer->HWindow, LoadStr(IDS_CAPTURING));
        Capturing = TRUE;

        return 0;
    }

    case CMD_CAPTURE_CANCELED:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        SalamanderGeneral->SalMessageBox(HWindow,
                                         LoadStr(IDS_CAPTURECANCELED), LoadStr(IDS_PLUGINNAME),
                                         MB_ICONINFORMATION | MB_OK);

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_WALLPAPER_CENTER:
    case CMD_WALLPAPER_TILE:
    case CMD_WALLPAPER_STRETCH:
    case CMD_WALLPAPER_RESTORE:
    case CMD_WALLPAPER_NONE:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        SetAsWallpaper(LOWORD(wParam));

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

    case CMD_EXIT:
    {
        SendMessage(Viewer->HWindow, WM_CLOSE, 0, 0);
        return 0;
    }

    case CMD_TOOLBAR:
    {
        Viewer->ToggleToolBar();
        return 0;
    }

    case CMD_STATUSBAR:
    {
        Viewer->ToggleStatusBar();
        Viewer->OnSize();
        return 0;
    }

    case CMD_FULLSCREEN:
    {
        if (ImageLoaded)
        {
            Viewer->ToggleFullScreen();
        }
        return 0;
    }

        /*
    case CMD_TOOLS_HAND:
    {
      ShutdownTool();
      CurrTool = RT_HAND;
      PostMessage(HWindow, WM_SETCURSOR, 0, HTCLIENT);
      Viewer->UpdateToolBar();
      return 0;
    }
    */

    case CMD_H_PAGEUP:
        SendMessage(HWindow, WM_HSCROLL, SB_PAGEUP, 0);
        return 0;

    case CMD_H_PAGEDOWN:
        SendMessage(HWindow, WM_HSCROLL, SB_PAGEDOWN, 0);
        return 0;

    case CMD_H_HOME:
        HScroll(SB_THUMBPOSITION, 0);
        return 0;

    case CMD_H_END:
        HScroll(SB_THUMBPOSITION, XStretchedRange - 1);
        return 0;

    case CMD_V_PAGEUP:
        if (G.PageDnUpScrolls)
        {
            SendMessage(HWindow, WM_VSCROLL, SB_PAGEUP, 0);
        }
        else
        {
            SendMessage(HWindow, WM_COMMAND, CMD_FILE_PREV, 0);
        }
        return 0;

    case CMD_V_PAGEDOWN:
        if (G.PageDnUpScrolls)
        {
            SendMessage(HWindow, WM_VSCROLL, SB_PAGEDOWN, 0);
        }
        else
        {
            SendMessage(HWindow, WM_COMMAND, CMD_FILE_NEXT, 0);
        }
        return 0;

    case CMD_V_HOME:
        VScroll(SB_THUMBPOSITION, 0);
        return 0;

    case CMD_V_END:
        VScroll(SB_THUMBPOSITION, YStretchedRange - 1);
        return 0;

    case CMD_UP:
        SendMessage(HWindow, WM_VSCROLL, SB_LINEUP, 0);
        return 0;

    case CMD_DOWN:
        SendMessage(HWindow, WM_VSCROLL, SB_LINEDOWN, 0);
        return 0;

    case CMD_LEFT:
        SendMessage(HWindow, WM_HSCROLL, SB_LINEUP, 0);
        return 0;

    case CMD_RIGHT:
        SendMessage(HWindow, WM_HSCROLL, SB_LINEDOWN, 0);
        return 0;

    case CMD_CLOSE:
    {
        if (PipWindow)
        {
            ShutdownTool();
            SelectTool(RT_HAND);
        }
        else if (Loading)
            Canceled = TRUE;
        else
            PostMessage(Viewer->HWindow, WM_CLOSE, 0, 0);
        return 0;
    }

    case CMD_TOOLS_HAND:
        ShutdownTool();
        SelectTool(RT_HAND);
        return 0;

    case CMD_TOOLS_ZOOM:
        ShutdownTool();
        SelectTool(RT_ZOOM);
        return 0;

    case CMD_TOOLS_SELECT:
        ShutdownTool();
        SelectTool(RT_SELECT);
        return 0;

    case CMD_TOOLS_PIPETTE:
    {
        if (PipWindow)
        {
            ShutdownTool();
            SelectTool(RT_HAND);
            return 0;
        }
        if (!ImageLoaded)
        {
            return 0;
        }
        ShutdownTool();
        SelectTool(RT_PIPETTE);
        SetCursor(LoadCursor(DLLInstance, MAKEINTRESOURCE(IDC_PIPETA)));

        //          HDC    dc = GetDC(HWindow);
        //          SIZE   size;
        //          int    rgb;
        POINT pos;
        //          RECT   rc;
        //          int    show;

        //          SelectObject(dc, GetStockObject(ANSI_VAR_FONT));
        GetCursorPos(&pos);
        //          ScreenToClient(HWindow, &pos);
        //          GetClientRect(HWindow, &rc);
        //          rgb = GetPixel(dc, pos.x, pos.y);
        //          _stprintf(toolTipText, LoadStr(G.PipetteInHex ? IDS_RGB_HEX : IDS_RGB),
        //           GetRValue(rgb), GetGValue(rgb), GetBValue(rgb));
        //          show = PtInRect(&rc, pos) ? SW_SHOW : SW_HIDE;
        //          ClientToScreen(HWindow, &pos);
        toolTipText[0] = 0;
        //          GetTextExtentPoint32(dc, toolTipText, _tcslen(toolTipText), &size);
        //          ReleaseDC(HWindow, dc);

        PipWindow = CreateWindow(TIP_WINDOW_CLASSNAME, _T(""), WS_POPUP,
                                 pos.x + 2, pos.y + 2, /*size.cx+*/ 7, /*size.cy+*/ 3,
                                 HWindow, NULL, DLLInstance, (LPVOID)toolTipText); //lParam
        ShowWindow(PipWindow, SW_SHOW /*show*/);
        SetFocus(HWindow);
        UpdateWindow(PipWindow);
        return 0;
    } // CMD_TOOLS_PIPETTE

    case CMD_MIRROR_HOR:
    case CMD_MIRROR_VERT:
    case CMD_ROTATE180:
    {
        const bool autoOrientation = HIWORD(wParam) == AutoOrientationCommand;
        PictView::Perf::AutoTransform performanceAutoTransform(this, autoOrientation ? AutoTimingCookie : 0);
        PictView::Perf::Scope performanceTransform(PictView::Perf::Phase::Transform);
        if (ImageLoaded)
        {
            if (!autoOrientation)
                DisplayedPrefetch.reset();
            HCURSOR hOldCursor;
            if (!HiddenCursor)
                hOldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
            if (LOWORD(wParam) == CMD_MIRROR_HOR || LOWORD(wParam) == CMD_ROTATE180)
            {
                fMirrorHor = !fMirrorHor;
                if (IsCageValid(&SelectRect))
                {
                    int tmp = SelectRect.left;
                    SelectRect.left = (pvii.Width - 1) - SelectRect.right;
                    SelectRect.right = (pvii.Width - 1) - tmp;
                }
            }
            if (LOWORD(wParam) == CMD_MIRROR_VERT || LOWORD(wParam) == CMD_ROTATE180)
            {
                fMirrorVert = !fMirrorVert;
                if (IsCageValid(&SelectRect))
                {
                    int tmp = SelectRect.top;
                    SelectRect.top = (pvii.Height - 1) - SelectRect.bottom;
                    SelectRect.bottom = (pvii.Height - 1) - tmp;
                }
            }
            WMSize();
            InvalidateRect(HWindow, NULL, FALSE);
            PostMessage(HWindow, WM_MOUSEMOVE, 0, 0); // update SB
            if (!HiddenCursor)
                SetCursor(hOldCursor);
        }
        return 0;
    }

    case CMD_DESELECT:
        if (IsCageValid(&SelectRect))
        {
            DrawCageRect(NULL, &SelectRect);
            InvalidateCage(&SelectRect);
            Viewer->SetStatusBarTexts();
        }
        break;

    case CMD_SELECTALL:
    {
        if (IsCageValid(&SelectRect))
            DrawCageRect(NULL, &SelectRect);
        SelectRect.left = 0;
        SelectRect.top = 0;
        SelectRect.right = pvii.Width - 1;
        SelectRect.bottom = pvii.Height - 1;
        DrawCageRect(NULL, &SelectRect);
        Viewer->SetStatusBarTexts();
        return 0;
    }

    case CMD_CROP:
    {
        if (ImageLoaded && !PVSequence)
        {
            if (IsCageValid(&SelectRect))
            {
                DisplayedPrefetch.reset();
                RECT r = SelectRect;
                NormalizeRect(&r);
                int width = r.right - r.left + 1;
                int height = r.bottom - r.top + 1;
                PVCODE code = PVW32DLL.PVCropImage(PVHandle,
                                                   fMirrorHor ? (pvii.Width - 1) - r.right : r.left,
                                                   fMirrorVert ? (pvii.Height - 1) - r.bottom : r.top, width, height);
                if (code != PVC_OK)
                {
                    SalamanderGeneral->SalMessageBox(HWindow, PVW32DLL.PVGetErrorText(code),
                                                     LoadStr(IDS_ERROR_CALLING_PVW32_DLL), MB_ICONEXCLAMATION);
                }
                InvalidateCage(&SelectRect);
                FreeComment();
                PVW32DLL.PVGetImageInfo(PVHandle, &pvii, sizeof(pvii), pvii.CurrentImage);
                DuplicateComment();
                XRange = XStretchedRange = pvii.Width;
                YRange = YStretchedRange = pvii.Height;
                WMSize();
                InvalidateRect(HWindow, NULL, FALSE);
                UpdateInfos();
            }
            else
            {
                SalamanderGeneral->SalMessageBox(HWindow, LoadStr(IDS_SELECT_REGION),
                                                 LoadStr(IDS_PLUGINNAME), MB_ICONSTOP);
            }
        }
        return 0;
    }

    case CMD_ROTATE_LEFT:
    case CMD_ROTATE_RIGHT:
    {
        const bool autoOrientation = HIWORD(wParam) == AutoOrientationCommand;
        PictView::Perf::AutoTransform performanceAutoTransform(this, autoOrientation ? AutoTimingCookie : 0);
        PictView::Perf::Scope performanceTransform(PictView::Perf::Phase::Transform);
        if (ImageLoaded && !PVSequence)
        {
            if (!autoOrientation)
                DisplayedPrefetch.reset();
            HCURSOR hOldCursor;
            if (!HiddenCursor)
                hOldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
            Viewer->SetStatusBarTexts(IDS_SB_AUTOROTATING);
            if (PVC_OK == PVW32DLL.PVChangeImage(PVHandle,
                                                 ((LOWORD(wParam) == CMD_ROTATE_RIGHT) ^ (fMirrorVert ^ fMirrorHor)) ? PVCF_ROTATE90CW : PVCF_ROTATE90CCW))
            {
                DWORD tmp;

                FreeComment();
                PVW32DLL.PVGetImageInfo(PVHandle, &pvii, sizeof(pvii), pvii.CurrentImage);
                DuplicateComment();
                // flip image extents that we keep internally
                tmp = XStretchedRange;
                XStretchedRange = YStretchedRange;
                YStretchedRange = tmp;
                tmp = XRange;
                XRange = YRange;
                YRange = tmp;
                if (IsCageValid(&SelectRect))
                {
                    if (LOWORD(wParam) == CMD_ROTATE_RIGHT)
                    {
                        int tmp2;

                        tmp2 = SelectRect.top;
                        SelectRect.top = SelectRect.left;
                        SelectRect.left = (pvii.Width - 1) - SelectRect.bottom;
                        SelectRect.bottom = SelectRect.right;
                        SelectRect.right = (pvii.Width - 1) - tmp2;
                    }
                    else
                    {
                        int tmp2;

                        tmp2 = SelectRect.left;
                        SelectRect.left = SelectRect.top;
                        SelectRect.top = (pvii.Height - 1) - SelectRect.right;
                        SelectRect.right = SelectRect.bottom;
                        SelectRect.bottom = (pvii.Height - 1) - tmp2;
                    }
                }

                WMSize();
                InvalidateRect(HWindow, NULL, FALSE);
                PostMessage(HWindow, WM_MOUSEMOVE, 0, 0); // update SB
            }
            else
            {
                DisplayedPrefetch.reset();
                PictView::Perf::Finish(this, "transform_failed");
            }
            if (!HiddenCursor)
                SetCursor(hOldCursor);
        }
        return 0;
    }

    case CMD_SCAN:
    {
        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

#if defined(ENABLE_TWAIN32) && defined(ENABLE_WIA)
        You_must_split_this_command_to_two_commands_one_for_TWAIN_and_second_for_WIA();
#endif // defined(ENABLE_TWAIN32) && defined(ENABLE_WIA)

        Viewer->ReleaseExtraScanImages(); // used for both WIA and TWAIN scanning

#ifdef ENABLE_WIA
        if (Viewer->InitWiaWrap())
        {
            BOOL closeParent = FALSE;
            HBITMAP bmp = Viewer->WiaWrap->AcquireImage(HWindow, &Viewer->ExtraScanImages, &closeParent);
            if (closeParent)
            {
                if (bmp != NULL)
                    DeleteObject(bmp);
                if (closingViewer != NULL)
                    *closingViewer = TRUE;
                PostMessage(Viewer->HWindow, WM_CLOSE, 0, 0);
            }
            else
            {
                if (bmp != NULL)
                    Viewer->OpenScannedImage(bmp);
                if (Viewer->ExtraScanImages != NULL)
                    PostMessage(Viewer->HWindow, WM_USER_SCAN_EXTRA_IMAGES, 0, 0);
            }
        }
#endif // ENABLE_WIA

#ifdef ENABLE_TWAIN32
        if (Viewer->InitTwain())
        {
            if (Viewer->Twain->Acquire())
            {
            }
        }
#endif // ENABLE_TWAIN32

        CanHideCursor = oldCanHideCursor;
        return 0;
    }

#ifdef ENABLE_TWAIN32
    case CMD_SCAN_SOURCE:
    {
#ifdef ENABLE_WIA
        This_command_may_seem_to_select_scanner_also_for_WIA__Add_TWAIN_to_command_name();
#endif // ENABLE_WIA

        if (HiddenCursor) // to make the mouse cursor visible in the dialog
        {
            HiddenCursor = FALSE;
            POINT p;
            GetCursorPos(&p);
            SetCursorPos(p.x, p.y);
        }

        BOOL oldCanHideCursor = CanHideCursor;
        CanHideCursor = FALSE;

        if (Viewer->InitTwain())
            Viewer->Twain->SelectSource(closingViewer);

        CanHideCursor = oldCanHideCursor;
        return 0;
    }
#endif // ENABLE_TWAIN32

    case CMD_FILE_TOGGLESELECT:
    {
        if (FileName != NULL && *FileName != '<')
        {
            BOOL isFileSelected, srcBusy;
            BOOL ok = SalamanderGeneral->IsFileNameForViewerSelected(EnumFilesSourceUID,
                                                                     EnumFilesCurrentIndex,
                                                                     FileName, &isFileSelected,
                                                                     &srcBusy);
            if (ok)
            {
                ok = PictViewSetFileSelection(EnumFilesSourceUID,
                                                                        EnumFilesCurrentIndex,
                                                                        FileName, !isFileSelected,
                                                                        &srcBusy);
                //          if (ok) TRACE_I("CMD_FILE_TOGGLESELECT: success: file is now " << (!isFileSelected ? "selected" : "unselected"));
                //          else TRACE_I("CMD_FILE_TOGGLESELECT: error: " << (srcBusy ? "panel or Find is busy" : "file not found or connection was broken"));
            }
            //        else TRACE_I("CMD_FILE_TOGGLESELECT: error: " << (srcBusy ? "panel or Find is busy" : "file not found or connection was broken"));
        }
        return 0;
    }
    }
    return CWindow::WindowProc(WM_COMMAND, wParam, lParam);
} /* CRendererWindow::OnCommand */

PVCODE CRendererWindow::GetHistogramData(LPDWORD luminosity, LPDWORD red, LPDWORD green, LPDWORD blue, LPDWORD rgb)
{
    return PVW32DLL.CalculateHistogram(PVHandle, &pvii, luminosity, red, green, blue, rgb);
} /* CRendererWindow::GetHistogramData */

void CRendererWindow::ZoomOnTheSpot(LPARAM dwMousePos, BOOL bZoomIn)
{
    POINT pt;
    RECT r;

    pt.x = LOWORD(dwMousePos);
    pt.y = HIWORD(dwMousePos);
    ClientToPicture(&pt);
    if (bZoomIn)
    {
        ZoomIn();
    }
    else
    {
        ZoomOut();
    }
    PictureToClient(&pt);
    GetClientRect(HWindow, &r);
    // prevent still unscaled image from scrolling before being
    // scaled & painted
    LockWindowUpdate(HWindow);
    HScroll(SB_THUMBPOSITION, GetScrollPos(HWindow, SB_HORZ) + pt.x - r.right / 2);
    VScroll(SB_THUMBPOSITION, GetScrollPos(HWindow, SB_VERT) + pt.y - r.bottom / 2);
    LockWindowUpdate(NULL);
} /* CRendererWindow::ZoomOnTheSpot */
