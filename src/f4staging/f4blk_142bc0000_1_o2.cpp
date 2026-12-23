// src/f4staging/f4blk_142bc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bc1000
namespace f4m_142bc1000 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57c10;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1000() {
    if (DAT_145a57c10.allocator.data) {
        uint32_t size = DAT_145a57c10.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57c10.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57c10.allocator.Deallocate();
        DAT_145a57c10.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57c10.base);
    FUN_141b11250(&DAT_145a57c10.allocator);
}
}   // namespace f4m_142bc1000

// @f4 0x142bc10c0
namespace f4m_142bc10c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57d08;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc10c0() {
    if (DAT_145a57d08.allocator.data) {
        uint32_t size = DAT_145a57d08.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57d08.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57d08.allocator.Deallocate();
        DAT_145a57d08.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57d08.base);
    FUN_141b11250(&DAT_145a57d08.allocator);
}
}   // namespace f4m_142bc10c0

// @f4 0x142bc1180
namespace f4m_142bc1180 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57ca8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1180() {
    if (DAT_145a57ca8.allocator.data) {
        uint32_t size = DAT_145a57ca8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57ca8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57ca8.allocator.Deallocate();
        DAT_145a57ca8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57ca8.base);
    FUN_141b11250(&DAT_145a57ca8.allocator);
}
}   // namespace f4m_142bc1180

// @f4 0x142bc1240
namespace f4m_142bc1240 {
struct MemoryManager;
struct CacheEntry
{
    void* key;
    void* data;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern CacheStorage DAT_145a57d38;
extern uint32_t DAT_145a57d48;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b111f0(CacheStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(CacheStorage* storage);

inline void FreeCacheData(void* data)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, data, false);
}

void FUN_142bc1240()
{
    CacheEntry* entry = DAT_145a57d38.entries;
    if (entry)
    {
        const uint32_t count = DAT_145a57d48;
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* data = entry->data;
                if (data)
                {
                    FreeCacheData(data);
                    entry->data = 0;
                }
                ++entry;
            }
            while (--remaining);
        }
        FUN_141b111f0(&DAT_145a57d38);
        DAT_145a57d48 = 0;
    }

    FUN_141b10fc0(&DAT_145a57d48);
    return FUN_141b11250(&DAT_145a57d38);
}
}   // namespace f4m_142bc1240

// @f4 0x142bc1300
namespace f4m_142bc1300 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57ec8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1300() {
    if (DAT_145a57ec8.allocator.data) {
        uint32_t size = DAT_145a57ec8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57ec8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57ec8.allocator.Deallocate();
        DAT_145a57ec8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57ec8.base);
    FUN_141b11250(&DAT_145a57ec8.allocator);
}
}   // namespace f4m_142bc1300

// @f4 0x142bc13c0
namespace f4m_142bc13c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct BufferEntry
{
    size_t size;
    void* allocation;
    size_t capacity;
};

extern BufferEntry* DAT_145a57db8;
extern uint32_t DAT_145a57dc8;

void FUN_141b111f0(BufferEntry** storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(BufferEntry** storage);

inline void ReleaseEntry(BufferEntry& entry)
{
    void* allocation = entry.allocation;
    if (allocation)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
        entry.allocation = 0;
    }
}

void FUN_142bc13c0()
{
    BufferEntry* entry = DAT_145a57db8;
    if (entry)
    {
        const uint32_t count = DAT_145a57dc8;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ReleaseEntry(*entry++);
            } while (--remaining);
        }
        FUN_141b111f0(&DAT_145a57db8);
        DAT_145a57dc8 = 0;
    }
    FUN_141b10fc0(&DAT_145a57dc8);
    FUN_141b11250(&DAT_145a57db8);
}
}   // namespace f4m_142bc13c0

// @f4 0x142bc1480
namespace f4m_142bc1480 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57e80;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1480() {
    if (DAT_145a57e80.allocator.data) {
        uint32_t size = DAT_145a57e80.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57e80.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57e80.allocator.Deallocate();
        DAT_145a57e80.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57e80.base);
    FUN_141b11250(&DAT_145a57e80.allocator);
}
}   // namespace f4m_142bc1480

// @f4 0x142bc1540
namespace f4m_142bc1540 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57cd8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1540() {
    if (DAT_145a57cd8.allocator.data) {
        uint32_t size = DAT_145a57cd8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57cd8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57cd8.allocator.Deallocate();
        DAT_145a57cd8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57cd8.base);
    FUN_141b11250(&DAT_145a57cd8.allocator);
}
}   // namespace f4m_142bc1540

// @f4 0x142bc1600
namespace f4m_142bc1600 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57e68;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1600() {
    if (DAT_145a57e68.allocator.data) {
        uint32_t size = DAT_145a57e68.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57e68.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57e68.allocator.Deallocate();
        DAT_145a57e68.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57e68.base);
    FUN_141b11250(&DAT_145a57e68.allocator);
}
}   // namespace f4m_142bc1600

// @f4 0x142bc16c0
namespace f4m_142bc16c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57da0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc16c0() {
    if (DAT_145a57da0.allocator.data) {
        uint32_t size = DAT_145a57da0.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57da0.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57da0.allocator.Deallocate();
        DAT_145a57da0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57da0.base);
    FUN_141b11250(&DAT_145a57da0.allocator);
}
}   // namespace f4m_142bc16c0

// @f4 0x142bc1780
namespace f4m_142bc1780 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57c90;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1780() {
    if (DAT_145a57c90.allocator.data) {
        uint32_t size = DAT_145a57c90.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57c90.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57c90.allocator.Deallocate();
        DAT_145a57c90.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57c90.base);
    FUN_141b11250(&DAT_145a57c90.allocator);
}
}   // namespace f4m_142bc1780

// @f4 0x142bc1840
namespace f4m_142bc1840 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57f00;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1840() {
    if (DAT_145a57f00.allocator.data) {
        uint32_t size = DAT_145a57f00.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57f00.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57f00.allocator.Deallocate();
        DAT_145a57f00.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57f00.base);
    FUN_141b11250(&DAT_145a57f00.allocator);
}
}   // namespace f4m_142bc1840

// @f4 0x142bc1900
namespace f4m_142bc1900 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57d88;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1900() {
    if (DAT_145a57d88.allocator.data) {
        uint32_t size = DAT_145a57d88.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57d88.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57d88.allocator.Deallocate();
        DAT_145a57d88.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57d88.base);
    FUN_141b11250(&DAT_145a57d88.allocator);
}
}   // namespace f4m_142bc1900

// @f4 0x142bc19c0
namespace f4m_142bc19c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57d20;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc19c0() {
    if (DAT_145a57d20.allocator.data) {
        uint32_t size = DAT_145a57d20.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57d20.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57d20.allocator.Deallocate();
        DAT_145a57d20.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57d20.base);
    FUN_141b11250(&DAT_145a57d20.allocator);
}
}   // namespace f4m_142bc19c0

// @f4 0x142bc1a80
namespace f4m_142bc1a80 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57c58;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1a80() {
    if (DAT_145a57c58.allocator.data) {
        uint32_t size = DAT_145a57c58.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57c58.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57c58.allocator.Deallocate();
        DAT_145a57c58.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57c58.base);
    FUN_141b11250(&DAT_145a57c58.allocator);
}
}   // namespace f4m_142bc1a80

// @f4 0x142bc1b40
namespace f4m_142bc1b40 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57be0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1b40() {
    if (DAT_145a57be0.allocator.data) {
        uint32_t size = DAT_145a57be0.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57be0.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57be0.allocator.Deallocate();
        DAT_145a57be0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57be0.base);
    FUN_141b11250(&DAT_145a57be0.allocator);
}
}   // namespace f4m_142bc1b40

// @f4 0x142bc1c00
namespace f4m_142bc1c00 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57dd0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1c00() {
    if (DAT_145a57dd0.allocator.data) {
        uint32_t size = DAT_145a57dd0.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57dd0.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57dd0.allocator.Deallocate();
        DAT_145a57dd0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57dd0.base);
    FUN_141b11250(&DAT_145a57dd0.allocator);
}
}   // namespace f4m_142bc1c00

// @f4 0x142bc1cc0
namespace f4m_142bc1cc0 {
struct Entry_142bc1cc0 { void* unk00; void* unk08; void* unk10; };
extern Entry_142bc1cc0* DAT_145a57e98;
extern uint32_t DAT_145a57ea8;
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f2e0(char* heap, void* block, uint8_t aligned);
void FUN_141b0f450(char* heap, uint32_t* lock);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b111f0(Entry_142bc1cc0** array);
void FUN_141b11250(Entry_142bc1cc0** array);
void FUN_142bc1cc0()
{
    Entry_142bc1cc0* e = DAT_145a57e98;
    if (e) {
        uint32_t n = DAT_145a57ea8;
        for (uint32_t i = 0; i < n; ++i) {
            void* block = e[i].unk08;
            if (block) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, block, 0);
                e[i].unk08 = 0;
            }
        }
        FUN_141b111f0(&DAT_145a57e98);
        DAT_145a57ea8 = 0;
    }
    FUN_141b10fc0(&DAT_145a57ea8);
    FUN_141b11250(&DAT_145a57e98);
}
}   // namespace f4m_142bc1cc0

// @f4 0x142bc1d80
namespace f4m_142bc1d80 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57e00;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc1d80() {
    if (DAT_145a57e00.allocator.data) {
        uint32_t size = DAT_145a57e00.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57e00.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57e00.allocator.Deallocate();
        DAT_145a57e00.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57e00.base);
    FUN_141b11250(&DAT_145a57e00.allocator);
}
}   // namespace f4m_142bc1d80

// @f4 0x142bc1e40
namespace f4m_142bc1e40 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bc1e40()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc1e40

// @f4 0x142bc1ec0
namespace f4m_142bc1ec0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc1ec0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc1ec0

// @f4 0x142bc1f20
namespace f4m_142bc1f20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc1f20()
{
}
}   // namespace f4m_142bc1f20

// @f4 0x142bc1f30
namespace f4m_142bc1f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc1f30()
{
}
}   // namespace f4m_142bc1f30

// @f4 0x142bc1f40
namespace f4m_142bc1f40 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bc1f40()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc1f40

// @f4 0x142bc1fa0
namespace f4m_142bc1fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc1fa0()
{
}
}   // namespace f4m_142bc1fa0

// @f4 0x142bc1fb0
namespace f4m_142bc1fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc1fb0()
{
}
}   // namespace f4m_142bc1fb0

// @f4 0x142bc1fc0
namespace f4m_142bc1fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc1fc0()
{
}
}   // namespace f4m_142bc1fc0
