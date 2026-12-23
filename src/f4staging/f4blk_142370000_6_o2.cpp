// src/f4staging/f4blk_142370000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142376090
namespace f4m_142376090 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize20(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376090

// @f4 0x142376130
namespace f4m_142376130 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize40(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x40);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376130

// @f4 0x1423761d0
namespace f4m_1423761d0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x8;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x40));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423761d0

// @f4 0x142376270
namespace f4m_142376270 {
// A pointer table with a capacity that doubles when a slot beyond the end is requested.
struct PointerTable {
    void* allocator;      // +0x00
    uint64_t unk08;       // +0x08
    uint64_t count;       // +0x10
    uint64_t capacity;    // +0x18
    void** entries;       // +0x20
};

extern "C" void* FUN_14207ffe0(void* allocator, size_t bytes);

void FUN_142376270(PointerTable* self, uint64_t index) {
    if (index >= self->capacity) {
        if (self->entries) {
            void* grown = FUN_14207ffe0(self->allocator, self->capacity * 16);
            memcpy(grown, self->entries, self->count * 8);
            self->entries = (void**)grown;
            self->capacity = self->capacity * 2;
        } else {
            self->capacity = 2;
            self->entries = (void**)FUN_14207ffe0(self->allocator, 16);
        }
    }
    void* element = FUN_14207ffe0(self->allocator, 128);
    self->entries[index] = element;
    ++self->count;
}
}   // namespace f4m_142376270

// @f4 0x142376310
namespace f4m_142376310 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_142376310(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x8;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x40));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376310

// @f4 0x1423763b0
namespace f4m_1423763b0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize1C0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x1c0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423763b0

// @f4 0x142376450
namespace f4m_142376450 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_142376450(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376450

// @f4 0x1423764f0
namespace f4m_1423764f0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423764f0

// @f4 0x142376590
namespace f4m_142376590 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376590

// @f4 0x142376630
namespace f4m_142376630 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize2C0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x2c0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376630

// @f4 0x1423766d0
namespace f4m_1423766d0 {
// FUN_1423766d0: adds page a_page (256 bytes from the arena) to the page table, doubling the
// table (starting at 16 entries) when the page index is beyond its capacity.

struct Arena;

void* FUN_14207ffe0(Arena* a_arena, unsigned long long a_bytes);

struct PageTable
{
    void FUN_1423766d0(unsigned long long a_page);

    Arena* arena;
    void* unk08;
    unsigned long long pageCount;
    unsigned long long capacity;
    void** pages;
};

void PageTable::FUN_1423766d0(unsigned long long a_page)
{
    if (a_page >= capacity) {
        if (pages) {
            void** grown = static_cast<void**>(FUN_14207ffe0(arena, capacity * 16));
            memcpy(grown, pages, pageCount * 8);
            pages = grown;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            pages = static_cast<void**>(FUN_14207ffe0(arena, 0x80));
        }
    }
    pages[a_page] = FUN_14207ffe0(arena, 0x100);
    ++pageCount;
}
}   // namespace f4m_1423766d0

// @f4 0x142376770
namespace f4m_142376770 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize200(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x200);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376770

// @f4 0x142376810
namespace f4m_142376810 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_142376810(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376810

// @f4 0x1423768b0
namespace f4m_1423768b0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_1423768b0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423768b0

// @f4 0x142376950
namespace f4m_142376950 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_142376950(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376950

// @f4 0x1423769f0
namespace f4m_1423769f0 {
struct BlockPool;

void* FUN_14207ffe0(BlockPool* pool, size_t size);

struct BlockMap
{
    BlockPool* pool;
    uint64_t unk08;
    size_t blockCount;
    size_t capacity;
    void** blocks;

    void FUN_1423769f0(size_t index);
};

// Stores a newly allocated block at the index, growing the block table first when it is full.
void BlockMap::FUN_1423769f0(size_t index)
{
    if (index >= capacity)
    {
        if (blocks)
        {
            void** grown = static_cast<void**>(FUN_14207ffe0(pool, capacity * 16));
            memcpy(grown, blocks, blockCount * sizeof(void*));
            blocks = grown;
            capacity *= 2;
        }
        else
        {
            capacity = 8;
            blocks = static_cast<void**>(FUN_14207ffe0(pool, 0x40));
        }
    }
    blocks[index] = FUN_14207ffe0(pool, 0x180);
    ++blockCount;
}
}   // namespace f4m_1423769f0

// @f4 0x142376a90
namespace f4m_142376a90 {
// Allocates a new 0x80-byte block for slot a_index from the arena, first growing the block table (to 16 entries, then
// doubling, copying the existing pointers) when the index is past its capacity.

struct Arena;

void* FUN_14207ffe0(Arena* a_arena, uint64_t a_size);

struct BlockTable
{
	void FUN_142376a90(uint64_t a_index);

	Arena* arena;       // 00
	uint64_t unk08;     // 08
	uint64_t count;     // 10
	uint64_t capacity;  // 18
	void** blocks;      // 20
};

void BlockTable::FUN_142376a90(uint64_t a_index)
{
	if (a_index >= capacity) {
		if (blocks) {
			void** grown = static_cast<void**>(FUN_14207ffe0(arena, capacity * 2 * sizeof(void*)));
			memcpy(grown, blocks, count * sizeof(void*));
			blocks = grown;
			capacity *= 2;
		} else {
			capacity = 16;
			blocks = static_cast<void**>(FUN_14207ffe0(arena, 16 * sizeof(void*)));
		}
	}
	blocks[a_index] = FUN_14207ffe0(arena, 0x80);
	++count;
}
}   // namespace f4m_142376a90

// @f4 0x142376b30
namespace f4m_142376b30 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_142376b30(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376b30

// @f4 0x142376bd0
namespace f4m_142376bd0 {
void* FUN_14207ffe0(void* allocator, uint64_t size);

struct BlockArray_142376bd0 {
    void* allocator;
    uint64_t pad08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;

    void FUN_142376bd0(uint64_t index);
};

void BlockArray_142376bd0::FUN_142376bd0(uint64_t index)
{
    if (index >= capacity) {
        if (blocks) {
            void** newBlocks = (void**)FUN_14207ffe0(allocator, capacity * 16);
            memcpy(newBlocks, blocks, count * 8);
            blocks = newBlocks;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            blocks = (void**)FUN_14207ffe0(allocator, 0x80);
        }
    }
    blocks[index] = FUN_14207ffe0(allocator, 0x80);
    ++count;
}
}   // namespace f4m_142376bd0

// @f4 0x142376c70
namespace f4m_142376c70 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize1C0_142376c70(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x1c0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376c70

// @f4 0x142376d10
namespace f4m_142376d10 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize140(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x140);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376d10

// @f4 0x142376db0
namespace f4m_142376db0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0_142376db0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376db0

// @f4 0x142376e50
namespace f4m_142376e50 {
// src: PC_PDB_2019 0x142376e50
// Scaleform::Render::Tessellator::buildEdgeList(unsigned, unsigned, int,
// unsigned, unsigned), from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;  // Edge lower point (global index)
        CoordType slope;  // Change in X for a unit Y increase
    };

    struct MonoChainType
    {
        unsigned    edge;       // Current edge index during monotonization
        unsigned    end;        // Ending edge in chain
        CoordType   ySort;      // Y coordinate to sort
        CoordType   xb;         // Scanbean bottom X during monotonization
        CoordType   xt;         // Scanbeam top X during monotonization

        SInt16      dir;        // Edge direction, +1=up, -1=down
        UInt16      flags;

        UInt16      leftStyle;  // Original left style
        UInt16      rightStyle; // Original right style
        UInt16      leftBelow;  // Left style below scan line
        UInt16      leftAbove;  // Left style above scan line
        UInt16      rightBelow; // Right style below scan line
        UInt16      rightAbove; // Right style above scan line

        unsigned    posIntr;    // Position in the ActiveChains table at
                                // the bottom of the slab, before perceiving
                                // the intersections
        unsigned    posScan;    // Position in the scan-beam
    };

    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;
    struct MonoVertexType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;
    struct TessVertex;

    void buildEdgeList(unsigned start, unsigned numEdges, int step,
                       unsigned leftStyle, unsigned rightStyle);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayPaged<TriangleType, 4, 16>             MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

void Tessellator::buildEdgeList(unsigned start, unsigned numEdges, int step,
                                unsigned leftStyle, unsigned rightStyle)
{
    EdgeType e;
    unsigned i;
    unsigned startEdgeIdx = (unsigned)Edges.GetSize();
    for(i = 0; i < numEdges; ++i)
    {
        e.lower = start;
        start  += step;
        const SrcVertexType& v1 = SrcVertices[e.lower];
        const SrcVertexType& v2 = SrcVertices[e.lower+step];
        e.slope = (v2.x - v1.x) / (v2.y - v1.y);
        Edges.PushBack(e);
    }
    MonoChainType mc;
    const SrcVertexType& v = SrcVertices[Edges[startEdgeIdx].lower];
    mc.edge        = startEdgeIdx;
    mc.end         = (unsigned)Edges.GetSize() - 1;
    mc.ySort       = v.y;
    mc.xb          = v.x;
    mc.xt          = Edges[startEdgeIdx].slope; // For initial sorting
    mc.dir         = (SInt16)step;
    mc.leftStyle   = (UInt16)leftStyle;
    mc.rightStyle  = (UInt16)rightStyle;
    mc.leftBelow   = 0;
    mc.leftAbove   = 0;
    mc.rightBelow  = 0;
    mc.rightAbove  = 0;
    mc.flags       = 0;
    mc.posScan     = 0;
    mc.posIntr     = ~0U;
    MonoChains.PushBack(mc);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142376e50
