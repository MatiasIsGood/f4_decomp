// src/f4staging/f4blk_141960000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1419602b0
namespace f4m_1419602b0 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArraySlotPair_1419602b0;
};

struct SlotPair_1419602b0 { float a, b, c, d; };

struct hkLocalArraySlotPair_1419602b0
{
    hkLocalArraySlotPair_1419602b0(int capacity);

    SlotPair_1419602b0* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    SlotPair_1419602b0* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1419602b0
hkLocalArraySlotPair_1419602b0::hkLocalArraySlotPair_1419602b0(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = (capacity * (int)sizeof(SlotPair_1419602b0) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (SlotPair_1419602b0*)memory;
    m_localMemory = (SlotPair_1419602b0*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_1419602b0

// @f4 0x141960400
namespace f4m_141960400 {
// src: PC_PDB_2019 0x141960400 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142dd1ef0;
extern __m128 DAT_142de1340;
extern uint8_t DAT_142de0ff0[];
extern uint8_t DAT_142de1020[];
void FUN_141976ae0(uint8_t*, uint8_t*, uint8_t*, float, bool);

uint64_t FUN_141960400(uint8_t* a0)
{
    __m128 l28;
    __m128 l18;
    __m128 t0;
    __m128 t1;
    t0 = DAT_142de1340;
    t1 = DAT_142dd1ef0;
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142de1020;
    ((uint32_t*)(a0 + 0x18))[0] = 0xffff0001u;
    l18 = t0;
    l28 = t1;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142de0ff0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x30) = 0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint64_t*)(a0 + 0x50))[0] = (uint64_t)(a0 + 0x60);
    ((uint32_t*)(a0 + 0x5c))[0] = 0x80000040u;
    *(uint64_t*)(a0 + 0x460) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x468) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc74) = (uint8_t)0x0;
    FUN_141976ae0(a0, (uint8_t*)&l18, (uint8_t*)&l28, 0.0f, true);
    return (uint64_t)a0;
}
}   // namespace f4m_141960400

// @f4 0x141960bc0
namespace f4m_141960bc0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141960bc0)

struct hkMemoryAllocator_141960bc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141960bc0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141960bc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141960bc0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141960bc0<Elem_141960bc0>;
}   // namespace f4m_141960bc0

// @f4 0x141960c20
namespace f4m_141960c20 {
// src: placeholder name for hkLocalArray destructor FUN_141960c20 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141960c20 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141960c20();
};
hkLocalArrayStub_141960c20::~hkLocalArrayStub_141960c20()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141960c20

// @f4 0x141960ce0
namespace f4m_141960ce0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141960ce0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141960ce0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141960ce0 {
    ItemList_141960ce0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141960ce0* Allocator_141960ce0()
{
    return reinterpret_cast<MemoryAllocator_141960ce0*>(DAT_14382a4d0);
}

void FUN_141960ce0(ListArray_141960ce0* array)
{
    ItemList_141960ce0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141960ce0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141960ce0()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141960ce0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141960ce0

// @f4 0x141960da0
namespace f4m_141960da0 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x141960da0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141960da0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141960da0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_141960da0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141960da0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 40);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141960da0 {
    InnerArr_141960da0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141960da0();
};

hkArray_141960da0::~hkArray_141960da0() {
    InnerArr_141960da0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141960da0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141960da0*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141960da0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141960da0

// @f4 0x141960e60
namespace f4m_141960e60 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141960e60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141960e60 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141960e60 {
    ItemList_141960e60* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141960e60* Allocator_141960e60()
{
    return reinterpret_cast<MemoryAllocator_141960e60*>(DAT_14382a4d0);
}

void FUN_141960e60(ListArray_141960e60* array)
{
    ItemList_141960e60* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141960e60& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141960e60()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141960e60()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141960e60

// @f4 0x141960f20
namespace f4m_141960f20 {
void FUN_141961010(void*);
void FUN_141975720(void*);

void FUN_141960f20(void* apArg1)
{
    FUN_141975720(apArg1);
    FUN_141961010(apArg1);
}
}   // namespace f4m_141960f20

// @f4 0x141960f40
namespace f4m_141960f40 {
void FUN_141961080(void*);
void FUN_1419757b0(void*);

void FUN_141960f40(void* apArg1)
{
    FUN_1419757b0(apArg1);
    FUN_141961080(apArg1);
}
}   // namespace f4m_141960f40

// @f4 0x141960f60
namespace f4m_141960f60 {
void FUN_1419610f0(void*);
void FUN_141975840(void*);

void FUN_141960f60(void* apArg1)
{
    FUN_141975840(apArg1);
    FUN_1419610f0(apArg1);
}
}   // namespace f4m_141960f60

// @f4 0x141960f80
namespace f4m_141960f80 {
void FUN_141961160(void*);
void FUN_1419758d0(void*);

void FUN_141960f80(void* apArg1)
{
    FUN_1419758d0(apArg1);
    FUN_141961160(apArg1);
}
}   // namespace f4m_141960f80

// @f4 0x141960fa0
namespace f4m_141960fa0 {
// src: PC_PDB_2019 0x141960fa0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool_141960fa0
{
public:
	PoolBlock* m_pFreeList;

	~Pool_141960fa0();
};

// src: PC_PDB_2019 0x141960fa0
Pool_141960fa0::~Pool_141960fa0()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_141960fa0
