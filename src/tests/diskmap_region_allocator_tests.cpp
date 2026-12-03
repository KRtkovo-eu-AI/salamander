// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Exercise DiskMap allocations past the old 256-block ceiling. | The release allocator grows its block vector and throws std::bad_alloc for an oversized request. | | Grok 4.7 |

#include <windows.h>
#include <cstdio>
#include <cstring>
#include <new>
#include "../plugins/diskmap/DiskMap/Utils.CRegionAllocator.h"

static int failures = 0;

static void Expect(bool condition, const char* message)
{
    if (condition)
    {
        std::printf("PASS: %s\n", message);
        return;
    }
    std::printf("FAIL: %s\n", message);
    ++failures;
}

int main()
{
    const size_t blockSize = 64;
    const int count = 300;
    void* blocks[300];
    CRegionAllocator allocator(blockSize);

    for (int i = 0; i < count; ++i)
    {
        void* block = allocator.Allocate(blockSize);
        blocks[i] = block;
        if (block == NULL)
        {
            std::printf("FAIL: allocation %d returned NULL\n", i);
            return 1;
        }
        std::memset(block, static_cast<unsigned char>(i & 0xFF), blockSize);
    }
    Expect(true, "300 one-block allocations succeed past the old 256 ceiling");

    bool intact = true;
    bool distinct = true;
    for (int i = 0; i < count; ++i)
    {
        const unsigned char* bytes = static_cast<const unsigned char*>(blocks[i]);
        for (size_t offset = 0; offset < blockSize; ++offset)
        {
            if (bytes[offset] != static_cast<unsigned char>(i & 0xFF))
                intact = false;
        }
        for (int other = i + 1; other < count; ++other)
        {
            if (blocks[i] == blocks[other])
                distinct = false;
        }
    }
    Expect(intact, "bytes written into each block stay intact");
    Expect(distinct, "each full-block allocation receives its own block");

    allocator.FreeAll(FALSE);
    void* reused = allocator.Allocate(blockSize);
    Expect(reused == blocks[0], "FreeAll(FALSE) reuses the first block");
    bool rejected = false;
    try
    {
        allocator.Allocate(blockSize + 1);
    }
    catch (const std::bad_alloc&)
    {
        rejected = true;
    }
    Expect(rejected, "a request larger than one block fails");
    void* nextReused = allocator.Allocate(blockSize);
    Expect(nextReused == blocks[1], "a rejected request leaves the next block available");

    CRegionAllocator packed(32);
    unsigned char* first = static_cast<unsigned char*>(packed.Allocate(8));
    bool packedRejected = false;
    try
    {
        packed.Allocate(33);
    }
    catch (const std::bad_alloc&)
    {
        packedRejected = true;
    }
    unsigned char* second = static_cast<unsigned char*>(packed.Allocate(8));
    Expect(first != NULL && packedRejected && second == first + 8,
           "a rejected request does not consume space in the current block");

    allocator.FreeAll(TRUE);
    void* fresh = allocator.Allocate(16);
    Expect(fresh != NULL, "allocation works again after the blocks are released");

    std::printf("DiskMap region allocator: %d failures\n", failures);
    return failures == 0 ? 0 : 1;
}
