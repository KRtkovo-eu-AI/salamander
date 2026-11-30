// | Date | Summary | Reason | Ticket | Model |
// | 2026-11-29 | Add the optional FS viewer source service. | Supply ordered real paths to configured viewers. | | gpt-6.2-sol |
#pragma once

class CSalamanderForViewFileOnFSAbstract;

#define SALAMANDER_SERVICE_FS_VIEWER_SOURCE "Salamander.FSViewerSource"
#define SALAMANDER_FS_VIEWER_SOURCE_VERSION_1_0 0x00010000

struct CSalamanderFSViewerItem
{
    const wchar_t* FullPath;
    BOOL Selected;
};

class CSalamanderFSViewerSourceAbstract
{
public:
    // Main UI thread only. Items are real absolute paths in panel order.
    // The host copies the borrowed array and strings before opening the viewer.
    // Initialize sourceUID to -1. The host reuses an identical snapshot or replaces
    // it after a successful open. The caller must release its source on FS close.
    // A FALSE result leaves sourceUID unchanged. It does not open a second viewer.
    // Use the helper from the current ViewFile callback to preserve View With.
    // Selection changes in the viewer affect the snapshot only.
    virtual BOOL WINAPI OpenViewer(CSalamanderForViewFileOnFSAbstract* viewer,
        HWND parent, const CSalamanderFSViewerItem* items, int count,
        int currentIndex, int* sourceUID) = 0;
    virtual void WINAPI ReleaseSource(int sourceUID) = 0;
};
