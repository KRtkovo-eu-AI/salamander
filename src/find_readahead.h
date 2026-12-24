// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-23 | List directories ahead of the Find traversal. | Searching names on SSDs and network shares waited for one directory at a time. | | Claude Opus 5.6 |

#pragma once

#include <windows.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

// Lists directories on several threads ahead of the one thread that walks the tree in
// SearchDirectory(). That thread still tests every item and reports results, errors and denied
// directories, in the same order as without this class; it only finds most listings ready.
//
// A node is one directory. Its key is the position of each directory on the way from the root,
// so the order of keys is the order in which the walk visits them. The threads always take the
// first waiting node, i.e. the one the walk needs soonest. The idea of listing in parallel comes
// from the search in rustyfiles, see doc/third_party.md; no code is shared.
class CFindReadAhead
{
public:
    typedef HANDLE (*COpenDirectory)(const wchar_t* pattern, WIN32_FIND_DATAW* data);

    // Items of one directory exactly as Windows returned them, including "." and ".."
    class CListing
    {
    public:
        // stores the next item to 'data' and returns true, or returns false behind the last one
        bool Next(WIN32_FIND_DATAW& data)
        {
            if (Position >= Items.size())
                return false;
            const CItem& item = Items[Position++];
            memcpy(&data, &item.Head, sizeof(item.Head));
            const wchar_t* name = Names.c_str() + item.Name;
            memcpy(data.cFileName, name, (wcslen(name) + 1) * sizeof(wchar_t));
            data.cAlternateFileName[0] = 0;
            return true;
        }
        DWORD OpenError = ERROR_SUCCESS; // when there are no items: why the directory was not opened
        DWORD EndError = ERROR_SUCCESS;  // error behind the last item, normally ERROR_NO_MORE_FILES

    private:
        friend class CFindReadAhead;
        // the part of WIN32_FIND_DATAW in front of cFileName
        struct CHead
        {
            BYTE Data[offsetof(WIN32_FIND_DATAW, cFileName)];
        };
        struct CItem
        {
            CHead Head;
            size_t Name; // offset in Names
        };
        void Add(const WIN32_FIND_DATAW& data)
        {
            CItem item;
            memcpy(&item.Head, &data, sizeof(item.Head));
            item.Name = Names.size();
            Names.append(data.cFileName);
            Names.push_back(L'\0');
            Items.push_back(item);
        }
        std::vector<CItem> Items;
        std::wstring Names;
        size_t Position = 0;
    };

    // Shared by all directories below; it does not refer to nodes, so nodes never form a cycle.
    struct CPathPart
    {
        std::shared_ptr<const CPathPart> Parent;
        std::wstring Name; // the root has the full path
    };

    class CNode
    {
        friend class CFindReadAhead;
        enum class EState
        {
            Waiting, // in Queue
            Listing, // a thread is working on it
            Ready,   // Listing is valid
            Walk     // the walk lists the directory itself (or has already taken it)
        };
        std::shared_ptr<const CPathPart> Path;
        std::vector<unsigned> Key;
        EState State = EState::Waiting;
        std::unique_ptr<CListing> Listing;
        std::vector<std::shared_ptr<CNode>> Children; // only for directories listed by a thread
    };
    typedef std::shared_ptr<CNode> CNodePtr;

    // 'skip' says whether to leave out a directory (the ignore list); it is called from several threads at once
    CFindReadAhead(const std::wstring& root, int threads, std::function<bool(const std::wstring&)> skip,
                   COpenDirectory open = OpenDirectory)
        : Skip(std::move(skip)), Open(open), ThreadCount(threads)
    {
        RootNode = std::make_shared<CNode>();
        RootNode->Path = std::make_shared<const CPathPart>(CPathPart{nullptr, root});
        RootNode->State = CNode::EState::Walk; // the walk starts with it right away
        try
        {
            for (int i = 0; i < threads; i++)
                Threads.emplace_back([this]
                                     { Work(); });
        }
        catch (const std::exception&)
        {
            // fewer threads (or none) only make the search slower
        }
    }

    ~CFindReadAhead()
    {
        {
            std::lock_guard<std::mutex> lock(Lock);
            Cancel = true;
            WorkReady.notify_all();
        }
        for (auto& thread : Threads)
            thread.join();
    }

    CFindReadAhead(const CFindReadAhead&) = delete;
    CFindReadAhead& operator=(const CFindReadAhead&) = delete;

    const CNodePtr& Root() const { return RootNode; }

    // The walk is about to list 'node'. Returns its listing, or NULL when the walk has to list
    // the directory itself. Waits only for a listing which is already in progress.
    std::unique_ptr<CListing> Take(const CNodePtr& node, const std::function<bool()>& stopped)
    {
        std::unique_lock<std::mutex> lock(Lock);
        while (node->State == CNode::EState::Listing && !stopped())
            ListingReady.wait_for(lock, std::chrono::milliseconds(50));
        std::unique_ptr<CListing> listing;
        if (node->State == CNode::EState::Waiting)
            Queue.erase(node->Key);
        else if (node->State == CNode::EState::Ready)
        {
            listing = std::move(node->Listing);
            if (Buffered >= MaxBuffered)
                WorkReady.notify_all(); // there may be room for more now
            Buffered -= listing->Items.size();
        }
        if (node->State != CNode::EState::Listing)
            node->State = CNode::EState::Walk;
        return listing;
    }

    // Subdirectory number 'index' of 'node' (counted in the order of its listing)
    CNodePtr Child(const CNodePtr& node, size_t index, const wchar_t* name)
    {
        std::lock_guard<std::mutex> lock(Lock);
        if (index < node->Children.size())
            return std::move(node->Children[index]);
        CNodePtr child = NewChild(node, index, name);
        Queue.emplace(child->Key, child);
        WorkReady.notify_one();
        return child;
    }

    static HANDLE OpenDirectory(const wchar_t* pattern, WIN32_FIND_DATAW* data)
    {
        HANDLE find = FindFirstFileExW(pattern, FindExInfoBasic, data, FindExSearchNameMatch, NULL, FIND_FIRST_EX_LARGE_FETCH);
        if (find == INVALID_HANDLE_VALUE && GetLastError() == ERROR_INVALID_PARAMETER) // an old server
            find = FindFirstFileExW(pattern, FindExInfoStandard, data, FindExSearchNameMatch, NULL, 0);
        return find;
    }

private:
    static constexpr size_t MaxBuffered = 200000; // items listed and not walked yet (about 25 MB)
    static constexpr size_t MaxListing = 100000;  // a bigger directory is left to the walk, which reports results along the way
    static constexpr size_t MaxPath = 32767;

    static CNodePtr NewChild(const CNodePtr& node, size_t index, const wchar_t* name)
    {
        CNodePtr child = std::make_shared<CNode>();
        child->Path = std::make_shared<const CPathPart>(CPathPart{node->Path, name});
        child->Key.reserve(node->Key.size() + 1);
        child->Key = node->Key;
        child->Key.push_back(static_cast<unsigned>(index));
        return child;
    }

    static std::wstring FullPath(const CPathPart& part)
    {
        if (!part.Parent)
            return part.Name;
        std::wstring path = FullPath(*part.Parent);
        if (!path.empty() && path.back() != L'\\')
            path += L'\\';
        return path += part.Name;
    }

    // Returns NULL when the directory is left to the walk
    std::unique_ptr<CListing> List(const std::wstring& path, std::vector<std::wstring>& directories)
    {
        if (Skip && Skip(path))
            return nullptr;
        std::wstring pattern = path;
        if (pattern.compare(0, 4, L"\\\\?\\") != 0)
            pattern.insert(0, pattern.compare(0, 2, L"\\\\") == 0 ? L"\\\\?\\UNC" : L"\\\\?\\");
        if (pattern.compare(0, 9, L"\\\\?\\UNC\\\\") == 0)
            pattern.erase(8, 1);
        if (pattern.back() != L'\\')
            pattern += L'\\';
        pattern += L'*';
        if (pattern.size() > MaxPath)
            return nullptr;

        std::unique_ptr<CListing> listing(new CListing);
        WIN32_FIND_DATAW data;
        const HANDLE find = Open(pattern.c_str(), &data);
        if (find == INVALID_HANDLE_VALUE)
        {
            listing->OpenError = GetLastError();
            return listing;
        }
        const auto close = [](HANDLE handle)
        { FindClose(handle); };
        const std::unique_ptr<void, decltype(close)> owner(find, close);
        do
        {
            if (Cancel || listing->Items.size() >= MaxListing)
                return nullptr;
            listing->Add(data);
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
                wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0)
                directories.emplace_back(data.cFileName);
        } while (FindNextFileW(find, &data));
        listing->EndError = GetLastError();
        return listing;
    }

    void Work()
    {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
        std::unique_lock<std::mutex> lock(Lock);
        while (!Cancel)
        {
            if (Queue.empty() || Buffered >= MaxBuffered)
            {
                WorkReady.wait(lock);
                continue;
            }
            const CNodePtr node = Queue.begin()->second;
            Queue.erase(Queue.begin());
            node->State = CNode::EState::Listing;
            lock.unlock();

            std::unique_ptr<CListing> listing;
            std::vector<CNodePtr> children;
            try
            {
                std::vector<std::wstring> directories;
                listing = List(FullPath(*node->Path), directories);
                if (listing)
                {
                    children.reserve(directories.size());
                    for (size_t i = 0; i < directories.size(); i++)
                        children.push_back(NewChild(node, i, directories[i].c_str()));
                }
            }
            catch (const std::bad_alloc&)
            {
                listing.reset(); // the walk tries it and reports the failure
            }

            lock.lock();
            size_t queued = 0;
            if (listing && !Cancel)
            {
                try
                {
                    for (; queued < children.size(); queued++)
                        Queue.emplace(children[queued]->Key, children[queued]);
                }
                catch (const std::bad_alloc&)
                {
                    for (size_t i = 0; i < queued; i++)
                        Queue.erase(children[i]->Key);
                    queued = 0;
                    listing.reset();
                }
            }
            if (listing)
            {
                node->Children = std::move(children);
                Buffered += listing->Items.size();
                node->Listing = std::move(listing);
                node->State = CNode::EState::Ready;
            }
            else
                node->State = CNode::EState::Walk;
            ListingReady.notify_one();
            for (size_t i = 1; i < queued && i < static_cast<size_t>(ThreadCount); i++) // this thread takes one itself
                WorkReady.notify_one();
        }
    }

    const std::function<bool(const std::wstring&)> Skip;
    const COpenDirectory Open;
    const int ThreadCount;
    std::mutex Lock; // guards everything below and the contents of nodes
    std::condition_variable WorkReady;    // for the threads: something in Queue, or room for more items
    std::condition_variable ListingReady; // for the walk: a listing in progress has finished
    std::map<std::vector<unsigned>, CNodePtr> Queue; // waiting nodes in the order of the walk
    size_t Buffered = 0;                             // items in listings which are ready
    std::atomic_bool Cancel{false};
    CNodePtr RootNode;
    std::vector<std::thread> Threads;
};
