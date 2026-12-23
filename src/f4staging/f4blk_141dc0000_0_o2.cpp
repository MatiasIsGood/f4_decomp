// src/f4staging/f4blk_141dc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141dc0120
namespace f4m_141dc0120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Per-thread scrap heap cursor; only the fields the fast path reads are named.
struct ScrapHeapCursor {
    uint8_t reserved[0x10];
    int32_t limit;
    uint8_t* cursor;
    uint8_t* end;
};

// Array header written by this function: data pointer, element count, owner flag and capacity.
struct ScrapArrayHeader {
    void* data;
    uint32_t size;
    int32_t flags;
    void* block;
    int32_t capacity;
};

extern unsigned long DAT_145b02960;
void* FUN_141506f20(ScrapHeapCursor* heap, int32_t bytes);

ScrapArrayHeader* FUN_141dc0120(ScrapArrayHeader* self, int32_t capacity)
{
    uint8_t* block = nullptr;
    self->flags = 0x80000000;
    self->capacity = capacity;
    self->data = block;
    self->size = 0;

    if (capacity != 0) {
        ScrapHeapCursor* heap = static_cast<ScrapHeapCursor*>(TlsGetValue(DAT_145b02960));
        int32_t bytes = (capacity * 8 + 0x7f) & -0x80;
        uint8_t* cursor = heap->cursor;
        uint8_t* next = cursor + bytes;
        if (bytes > heap->limit || next > heap->end) {
            block = static_cast<uint8_t*>(FUN_141506f20(heap, bytes));
        } else {
            heap->cursor = next;
            block = cursor;
        }
    }

    self->data = block;
    self->block = block;
    self->flags = capacity | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace f4m_141dc0120

// @f4 0x141dc01b0
namespace f4m_141dc01b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpClosestPointsQuery {
    uint8_t data[0x38];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpClosestPointsQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpClosestPointsQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc01b0

// @f4 0x141dc0230
namespace f4m_141dc0230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpRayCastQuery {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpRayCastQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpRayCastQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc0230

// @f4 0x141dc02b0
namespace f4m_141dc02b0 {
// hkLocalArray<hknpShapeCastQuery>::hkLocalArray(int capacity)  // src: PC_PDB_2019 0x141dc02b0

extern "C" unsigned DAT_145b02960;  // hkMemoryRouter TLS slot index  // src: PDB 1.10.155
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad0[0x10];
    int m_slabSize;    // 0x10  // src: PDB 1.10.155
    char pad14[4];
    void* m_cur;       // 0x18  // src: PDB 1.10.155
    void* m_end;       // 0x20  // src: PDB 1.10.155
    void* FUN_141506f20(int numBytes);  // allocateFromNewSlab  // src: PDB 1.10.155
};

static void* allocateStack(int capacity)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int numBytes = (capacity * 128 + 127) & 0xFFFFFF80;
    void* cur = allocator->m_cur;
    void* next = (char*)cur + numBytes;
    if (numBytes > allocator->m_slabSize || next > allocator->m_end)
        return allocator->FUN_141506f20(numBytes);
    allocator->m_cur = next;
    return cur;
}

struct hkLocalArrayShapeCastQuery
{
    void* m_data;            // 0x0
    int m_size;              // 0x8
    int m_capacityAndFlags;  // 0xc
    void* m_localMemory;     // 0x10
    int m_initialCapacity;   // 0x18
};

hkLocalArrayShapeCastQuery* FUN_141dc02b0(hkLocalArrayShapeCastQuery* self, int capacity)
{
    self->m_capacityAndFlags = 0x80000000;
    self->m_initialCapacity = capacity;
    self->m_data = nullptr;
    self->m_size = 0;

    void* data = capacity ? allocateStack(capacity) : nullptr;
    self->m_data = data;
    self->m_localMemory = data;
    self->m_capacityAndFlags = capacity | 0x80000000;
    return self;
}
}   // namespace f4m_141dc02b0

// @f4 0x141dc0330
namespace f4m_141dc0330 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkRotationf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkRotationf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkRotationf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc0330

// @f4 0x141dc03b0
namespace f4m_141dc03b0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    uint64_t backingState[2];
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* FUN_141506f20(ScratchArena* arena, int32_t bytes);

inline char* AllocateScratch(ScratchArena* arena, int32_t bytes)
{
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return FUN_141506f20(arena, bytes);
    }
    arena->cursor = next;
    return current;
}

struct ScratchArray
{
    char* data;
    int32_t size;
    int32_t capacityAndFlags;
    char* initialStorage;
    int32_t initialCapacity;
};

ScratchArray* FUN_141dc03b0(ScratchArray* array, int32_t capacity)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = INT_MIN;
    array->initialCapacity = capacity;

    char* storage = 0;
    if (capacity)
    {
        ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(DAT_145b02960));
        storage = AllocateScratch(arena, (capacity * 64 + 127) & -128);
    }
    array->data = storage;
    array->initialStorage = storage;
    array->capacityAndFlags = capacity | INT_MIN;
    return array;
}
}   // namespace f4m_141dc03b0

// @f4 0x141dc0430
namespace f4m_141dc0430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBSCustomCollisionFilter>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBSCustomCollisionFilter>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc0430

// @f4 0x141dc0570
namespace f4m_141dc0570 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dc0570(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dc0570

// @f4 0x141dc05d0
namespace f4m_141dc05d0 {
struct _141dc05d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141dc05d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dc05d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dc05d0_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0x38);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dc05d0

// @f4 0x141dc0630
namespace f4m_141dc0630 {
struct SolverBlock
{
    float coefficients[24];
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern HeapAllocator DAT_14382a4d0;

struct SolverArray
{
    SolverBlock* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_141dc0630();
};

void SolverArray::FUN_141dc0630()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &DAT_14382a4d0;
        heap->BufferFree(entries, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dc0630

// @f4 0x141dc0690
namespace f4m_141dc0690 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dc0690(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dc0690

// @f4 0x141dc06f0
namespace f4m_141dc06f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dc06f0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dc06f0

// @f4 0x141dc0750
namespace f4m_141dc0750 {
// src: PC_PDB_2019 0x141dc0750
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct Elem_141dc0750
{
	virtual ~Elem_141dc0750();

	char m_pad[32];
};

template <typename T, typename A>
class hkArray_141dc0750
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141dc0750();
};

// src: PC_PDB_2019 0x141dc0750
template <typename T, typename A>
hkArray_141dc0750<T, A>::~hkArray_141dc0750()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_141dc0750<Elem_141dc0750, hkContainerHeapAllocator>::~hkArray_141dc0750();
}   // namespace f4m_141dc0750

// @f4 0x141dc0850
namespace f4m_141dc0850 {
struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long DAT_145b02960;
extern HeapAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void FUN_141507190(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct ScratchArray
{
    uint64_t* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    uint64_t* scratchBlocks;
    int32_t scratchCount;

    void FUN_141dc0850();
};

void ScratchArray::FUN_141dc0850()
{
    uint64_t* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(uint64_t)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        FUN_141507190(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &DAT_14382a4d0;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dc0850

// @f4 0x141dc0cd0
namespace f4m_141dc0cd0 {
struct hknpBSCustomCollisionFilter
{
    virtual ~hknpBSCustomCollisionFilter();
    unsigned char m_payload[32];
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray(); // src: PC_PDB_2019 0x141dc0cd0

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
extern "C" void* (*DAT_142c175d0)(unsigned int index);
extern "C" void FUN_141507190(hkLifoAllocator* lifo, void* block, int size);

struct LifoAccessor : hkLifoAllocator
{
    int slabSize() const { return m_slabSize; }
    void* cur() const { return m_cur; }
    void* firstNonLifoEnd() const { return m_firstNonLifoEnd; }
    void setCur(void* block) { m_cur = block; }
};

template <>
hkLocalArray<hknpBSCustomCollisionFilter>::~hkLocalArray()
{
    hknpBSCustomCollisionFilter* data = m_data;
    if (m_localMemory == data)
    {
        for (int i = m_size - 1; i >= 0; --i)
            data[i].~hknpBSCustomCollisionFilter();
        m_size = 0;
    }

    int initial = m_initialCapacity;
    char* local = (char*)m_localMemory;
    initial = initial + initial * 4;
    int bytes = initial * 8 + 127;
    bytes &= 0xffffff80;
    hkLifoAllocator* lifo = (hkLifoAllocator*)DAT_142c175d0(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    LifoAccessor* stack = static_cast<LifoAccessor*>(lifo);
    if (bytes > stack->slabSize() || local + aligned != stack->cur() || stack->firstNonLifoEnd() == local)
        FUN_141507190(lifo, local, aligned);
    else
        stack->setCur(local);

    data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpBSCustomCollisionFilter();

    int capacity = m_capacityAndFlags;
    m_size = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = (hkMemoryAllocator*)&DAT_14382a4d0;
        heap->bufFree(m_data, 40 * (capacity & 0x3fffffff));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dc0cd0

// @f4 0x141dc0e00
namespace f4m_141dc0e00 {
class Allocator_141dc0e00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141dc0e00 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct EntryBuffer_141dc0e00 {
    uint8_t unk00[32];
};

struct BufferEntry_141dc0e00 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryBuffer_141dc0e00* entries;
    uint32_t unk28;
    int32_t count;
};

void FUN_141dc0e00(BufferEntry_141dc0e00* object)
{
    object->unk28 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 96;
        Allocator_141dc0e00* allocator = &DAT_14382a4d0;
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141dc0e00

// @f4 0x141dc0e60
namespace f4m_141dc0e60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141dc0e60(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace f4m_141dc0e60

// @f4 0x141dc0ea0
namespace f4m_141dc0ea0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_141dc0ea0;
struct Object2_141dc0ea0;

struct Object_141dc0ea0
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};

struct Object2_141dc0ea0
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// bhkCollisionQueryRequest::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): bhkCollisionQueryRequest::operator=)
void* FUN_141dc0ea0(Object2_141dc0ea0* apArg1, Object_141dc0ea0* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    if (apArg2->m38 != 0)
    {
        HkAddReference(apArg2->m38);
    }
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m44 = apArg2->m44;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace f4m_141dc0ea0
