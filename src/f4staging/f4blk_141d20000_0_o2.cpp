// src/f4staging/f4blk_141d20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <dxgiformat.h>

// @f4 0x141d200f0
namespace f4m_141d200f0 {
uint32_t FUN_141d200f0(uint32_t* object, uint32_t count)
{
    uint32_t mask = 1u << count;
    return mask & *object;
}
}   // namespace f4m_141d200f0

// @f4 0x141d201b0
namespace f4m_141d201b0 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d201b0 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d201b0(LockFreePointerRing141d201b0* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d201b0

// @f4 0x141d20260
namespace f4m_141d20260 {
// Lock-free ring of 32 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d20260 {
    void* slots[32];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d20260(LockFreePointerRing141d20260* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x1f];
    ring->slots[reserved & 0x1f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x1f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d20260

// @f4 0x141d20310
namespace f4m_141d20310 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d20310 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d20310(LockFreePointerRing141d20310* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d20310

// @f4 0x141d203c0
namespace f4m_141d203c0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_141d203c0 {
    void* slots[512];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_141d203c0(RingQueue_141d203c0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1ff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1ff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_141d203c0

// @f4 0x141d20480
namespace f4m_141d20480 {
// Does nothing (an empty override or callback).
void FUN_141d20480()
{
}
}   // namespace f4m_141d20480

// @f4 0x141d20490
namespace f4m_141d20490 {
void* FUN_141d20490(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141d20490

// @f4 0x141d204a0
namespace f4m_141d204a0 {
void* FUN_141d204a0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141d204a0

// @f4 0x141d204b0
namespace f4m_141d204b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_141d1e0a0(void*);

void FUN_141d204b0(Object* apArg1)
{
    FUN_141d1e0a0(&apArg1->m80);
}
}   // namespace f4m_141d204b0

// @f4 0x141d204c0
namespace f4m_141d204c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_141d1e160(void*);

void FUN_141d204c0(Object* apArg1)
{
    FUN_141d1e160(&apArg1->m200);
}
}   // namespace f4m_141d204c0

// @f4 0x141d204d0
namespace f4m_141d204d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_141d1e210(void*);

void FUN_141d204d0(Object* apArg1)
{
    FUN_141d1e210(&apArg1->m80);
}
}   // namespace f4m_141d204d0

// @f4 0x141d204e0
namespace f4m_141d204e0 {
struct C {
    long long unk00;
    char unk08;
};

void* FUN_141d204e0(C* self)
{
    return &self->unk08;
}
}   // namespace f4m_141d204e0

// @f4 0x141d204f0
namespace f4m_141d204f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_141d204f0(Obj* self) { return (Obj*)((char*)self + 0x190); }
}   // namespace f4m_141d204f0

// @f4 0x141d20500
namespace f4m_141d20500 {
struct Obj {
    char m_pad[0x170];
    int m_value;
};

int FUN_141d20500(Obj* self) { return self->m_value; }
}   // namespace f4m_141d20500

// @f4 0x141d20510
namespace f4m_141d20510 {
struct Obj { char m_pad[1]; };
Obj* FUN_141d20510(Obj* self) { return (Obj*)((char*)self + 0x1a0); }
}   // namespace f4m_141d20510

// @f4 0x141d20520
namespace f4m_141d20520 {
// FUN_141d20520: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object_141d20520 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool FUN_141d20520();
};

bool Object_141d20520::FUN_141d20520()
{
    return value == 0;
}
}   // namespace f4m_141d20520

// @f4 0x141d20530
namespace f4m_141d20530 {
void* FUN_141d20530(void* value)
{
    return value;
}
}   // namespace f4m_141d20530

// @f4 0x141d20540
namespace f4m_141d20540 {
void* FUN_141d20540(void* value)
{
    return value;
}
}   // namespace f4m_141d20540

// @f4 0x141d20550
namespace f4m_141d20550 {
struct Obj {
    char m_pad_0x0[0x178];
    void* m_value;
};

void* FUN_141d20550(Obj* self) { return self->m_value; }
}   // namespace f4m_141d20550

// @f4 0x141d20560
namespace f4m_141d20560 {
extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;

uint64_t FUN_141d20560()
{
    const uint64_t value241 = DAT_146a8cb20;
    if (value241 != 0) {
        return (value241 + 0x2230);
    } else {
        const uint64_t value331 = DAT_1461ddc68;
        return (value331 + 0x2230);
    }
}
}   // namespace f4m_141d20560

// @f4 0x141d20810
namespace f4m_141d20810 {
// The raster-state block sits 0x1b70 bytes past the renderer's current-state
// base.  A per-thread base is used when present, otherwise the module-wide one.
// src: PC_PDB_2019 0x141d20810
namespace BSGraphics {

enum class RasterStateCullMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xb8];   // +0x04
    uint32_t cullMode;    // +0xbc
};

extern "C" __declspec(thread) char* DAT_146a8cb20;
extern "C" char* DAT_1461ddc68;

class Renderer {
public:
    void RasterStateSetCullMode(RasterStateCullMode mode);
};

void Renderer::RasterStateSetCullMode(RasterStateCullMode mode)
{
    RasterStateBlock* state;
    if (DAT_146a8cb20)
        state = reinterpret_cast<RasterStateBlock*>(DAT_146a8cb20 + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(DAT_1461ddc68 + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->cullMode != value) {
        state->flags |= 8u;
        state->cullMode = value;
    }
}

} // namespace BSGraphics
}   // namespace f4m_141d20810

// @f4 0x141d20860
namespace f4m_141d20860 {
namespace BSGraphics {

enum class RasterStateFillMode : uint32_t {
    kSolid = 0,
    kWireframe = 1,
    kPoint = 2
};

struct Renderer {
    struct State {
        uint32_t flags;
        uint8_t gap[0xb4];
        RasterStateFillMode fillMode;
    };

    void RasterStateSetFillMode(RasterStateFillMode mode);
};

} // namespace BSGraphics

extern __declspec(thread) void* DAT_146a8cb20;
extern void* DAT_1461ddc68;

// src: shared symbol map (PDB)
void BSGraphics::Renderer::RasterStateSetFillMode(RasterStateFillMode mode)
{
    void* state;
    if (DAT_146a8cb20) {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(DAT_146a8cb20) + 0x1b70);
    } else {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(DAT_1461ddc68) + 0x1b70);
    }

    BSGraphics::Renderer::State* data = reinterpret_cast<BSGraphics::Renderer::State*>(state);
    if (data->fillMode != mode) {
        data->flags |= 8;
        data->fillMode = mode;
    }
}
}   // namespace f4m_141d20860

// @f4 0x141d208b0
namespace f4m_141d208b0 {
namespace BSGraphics {

enum class RasterStateScissorMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xc0];   // +0x04
    uint32_t scissorMode; // +0xc4
};

extern "C" __declspec(thread) char* DAT_146a8cb20;
extern "C" char* DAT_1461ddc68;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void RasterStateSetScissorMode(RasterStateScissorMode mode);
};

void Renderer::RasterStateSetScissorMode(RasterStateScissorMode mode)
{
    RasterStateBlock* state;
    if (DAT_146a8cb20)
        state = reinterpret_cast<RasterStateBlock*>(DAT_146a8cb20 + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(DAT_1461ddc68 + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->scissorMode != value) {
        state->flags |= 8u;
        state->scissorMode = value;
    }
}

} // namespace BSGraphics
}   // namespace f4m_141d208b0

// @f4 0x141d20900
namespace f4m_141d20900 {
typedef void (*FUN_141d20900_Callback)();

struct FUN_141d20900_Owner
{
    void FUN_141d32d80();
    void FUN_141d20900();

    uint8_t                unk000[0xfb8];
    FUN_141d20900_Callback callback; // 0xfb8
};

// Reasoned: does the base update, then runs the optional callback.
void FUN_141d20900_Owner::FUN_141d20900()
{
    FUN_141d32d80();
    if (callback)
        callback();
}
}   // namespace f4m_141d20900

// @f4 0x141d20930
namespace f4m_141d20930 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141d20c10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141d20930(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141d20c10(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141d20930

// @f4 0x141d20a40
namespace f4m_141d20a40 {
uint64_t FUN_141b137e0(uint64_t, uint64_t);

uint64_t FUN_141d20a40(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x400);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t callResult631 = FUN_141b137e0(arg1, value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult631;
    } else {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x400) = value821;
        const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value931;
        result = value931;
    }
    return result;
}
}   // namespace f4m_141d20a40

// @f4 0x141d20ac0
namespace f4m_141d20ac0 {
struct Pool_141d20ac0;

extern "C" void* FUN_141b13790(Pool_141d20ac0* pool, unsigned int size);

struct Block_141d20ac0
{
    unsigned char data[0x400];
    Block_141d20ac0* next;
};

struct Pool_141d20ac0
{
    unsigned char pad_0[0x8];
    Block_141d20ac0** tail;
    Block_141d20ac0* current;
    Block_141d20ac0* recycled;
    unsigned char* cursor;
    Block_141d20ac0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_141d20ac0(Pool_141d20ac0* pool)
{
    Block_141d20ac0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x400)
    {
        Block_141d20ac0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_141d20ac0*)FUN_141b13790(pool, 0x408);
        }
        if (fresh != 0)
        {
            Block_141d20ac0** link = &fresh->next;
            *link = 0;
            Block_141d20ac0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace f4m_141d20ac0

// @f4 0x141d20b50
namespace f4m_141d20b50 {
namespace DirectX {
enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};
struct Image {
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};
HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, LPCWSTR szFile);
// src: PC_PDB_2019 0x141d20b50
HRESULT SaveToDDSFile(const Image& image, DWORD flags, LPCWSTR szFile)
{
    TexMetadata mdata;
    memset( &mdata, 0, sizeof(mdata) );
    mdata.width = image.width;
    mdata.height = image.height;
    mdata.depth = 1;
    mdata.arraySize = 1;
    mdata.mipLevels = 1;
    mdata.format = image.format;
    mdata.dimension = TEX_DIMENSION_TEXTURE2D;

    return SaveToDDSFile( &image, 1, mdata, flags, szFile );
}
}
}   // namespace f4m_141d20b50

// @f4 0x141d20c10
namespace f4m_141d20c10 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141d1fb70(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141d20c10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141d1fb70(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141d20c10

// @f4 0x141d20d60
namespace f4m_141d20d60 {
struct HashMap_141d20d60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141d1c580(HashMap_141d20d60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141d20930(HashMap_141d20d60* map);

void FUN_141d20d60(HashMap_141d20d60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141d1c580(map, map->entries, keyHash, key, value, &result))
        FUN_141d20930(map);
}
}   // namespace f4m_141d20d60

// @f4 0x141d20e30
namespace f4m_141d20e30 {
struct StateBlock {
    char pad0[0x18];
    uint32_t dirtyMask;
    char pad1[0x360 - 0x1c];
    uint32_t valueA[16];
    uint32_t valueB[16];
};

struct RenderGlobals {
    char pad[0x1b70];
    StateBlock state;
};

extern __declspec(thread) RenderGlobals* DAT_146a8cb20;
extern RenderGlobals* DAT_1461ddc68;

void FUN_141d20e30(int, uint32_t slot, uint32_t a, uint32_t b)
{
    RenderGlobals* g = DAT_146a8cb20;
    StateBlock* s;
    if (g)
        s = &g->state;
    else
        s = &DAT_1461ddc68->state;
    if (s->valueA[slot] != a) {
        s->valueA[slot] = a;
        s->dirtyMask |= 1u << slot;
    }
    if (s->valueB[slot] != b) {
        s->valueB[slot] = b;
        s->dirtyMask |= 1u << slot;
    }
}
}   // namespace f4m_141d20e30

// @f4 0x141d20f30
namespace f4m_141d20f30 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d20f30(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d20f30

// @f4 0x141d20f60
namespace f4m_141d20f60 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d20f60(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d20f60

// @f4 0x141d20f90
namespace f4m_141d20f90 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d20f90(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d20f90

// @f4 0x141d20fc0
namespace f4m_141d20fc0 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d20fc0(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d20fc0

// @f4 0x141d20ff0
namespace f4m_141d20ff0 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void FUN_141d20ff0(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d20ff0
