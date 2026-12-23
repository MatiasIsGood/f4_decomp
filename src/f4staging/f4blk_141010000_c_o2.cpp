// src/f4staging/f4blk_141010000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x14101c270
namespace f4m_14101c270 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14101c270(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14101c270

// @f4 0x14101c2d0
namespace f4m_14101c2d0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14101c2d0(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14101c2d0

// @f4 0x14101c330
namespace f4m_14101c330 {
struct BSTTupleUcharFloat;  // BSTTuple<uchar,float>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<uchar,float>, BSTSmallArrayHeapAllocator<512>>
struct BSTTupleUcharFloatArraySmall512 : BSTSmallArrayHeapAllocator<512>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUcharFloatArraySmall512::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uchar,float>) */);
}
}   // namespace f4m_14101c330

// @f4 0x14101c370
namespace f4m_14101c370 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBhkCollisionQueryResultHandleFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
}
}   // namespace f4m_14101c370

// @f4 0x14101c3b0
namespace f4m_14101c3b0 {
// Small-block heap allocator used by the array at offset 0x108.  src: RTTI (vtable of BSTArrayAllocatorFunctor)
template <int Capacity>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t unk00;
};

// Stand-in fields for the object's leading data, with the array at its real offset.
class GapToArray {
public:
    uint64_t unk04, unk0C, unk14, unk1C, unk24, unk2C, unk34, unk3C;
    uint64_t unk44, unk4C, unk54, unk5C, unk64, unk6C, unk74, unk7C;
    uint64_t unk84, unk8C, unk94, unk9C, unkA4, unkAC, unkB4, unkBC;
    uint64_t unkC4, unkCC, unkD4, unkDC, unkE4, unkEC, unkF4, unkFC;
};

class Owner {
public:
    uint32_t count;
    GapToArray gap;
    BSTArrayBase array;
};

uint32_t FUN_14101c3b0(Owner* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<256>*>(self));
    return self->array.AddUninitialized(functor, self->count & 0x7FFFFFFFu, 0x10);
}
}   // namespace f4m_14101c3b0

// @f4 0x14101c3f0
namespace f4m_14101c3f0 {
struct CombatCoverEdge;  // CombatCoverEdge

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(CombatCoverEdge) */);
}
}   // namespace f4m_14101c3f0

// @f4 0x14101c430
namespace f4m_14101c430 {
struct CombatCoverEdgeLocation;  // CombatCoverEdgeLocation

// BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
struct CombatCoverEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(CombatCoverEdgeLocation) */);
}
}   // namespace f4m_14101c430

// @f4 0x14101c470
namespace f4m_14101c470 {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>
struct CombatCoverEdgeSegmentArraySmall384 : BSTSmallArrayHeapAllocator<384>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeSegmentArraySmall384::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatCoverEdgeSegment) */);
}
}   // namespace f4m_14101c470

// @f4 0x14101c4b0
namespace f4m_14101c4b0 {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverEdgeSegmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatCoverEdgeSegment) */);
}
}   // namespace f4m_14101c4b0

// @f4 0x14101c4f0
namespace f4m_14101c4f0 {
struct Anonymous_namespace_CoverSegment;  // `anonymous_namespace'::CoverSegment

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<`anonymous_namespace'::CoverSegment, BSTSmallArrayHeapAllocator<384>>
struct Anonymous_namespace_CoverSegmentArraySmall384 : BSTSmallArrayHeapAllocator<384>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_CoverSegmentArraySmall384::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(`anonymous_namespace'::CoverSegment) */);
}
}   // namespace f4m_14101c4f0

// @f4 0x14101c7b0
namespace f4m_14101c7b0 {
// src: reasoned name

void* FUN_14101c540(void*, void*);

void* FUN_14101c7b0(char* rcx)
{
    return FUN_14101c540(rcx + 208, rcx);
}
}   // namespace f4m_14101c7b0

// @f4 0x14101c7c0
namespace f4m_14101c7c0 {
// src: reasoned name

void* FUN_14101c540(void*, void*);

void* FUN_14101c7c0(char* rcx)
{
    return FUN_14101c540(rcx + 152, rcx);
}
}   // namespace f4m_14101c7c0

// @f4 0x14101c7d0
namespace f4m_14101c7d0 {
// src: reasoned name

void* FUN_14101c540(void*, void*);

void* FUN_14101c7d0(char* rcx)
{
    return FUN_14101c540(rcx + 120, rcx);
}
}   // namespace f4m_14101c7d0

// @f4 0x14101c7e0
namespace f4m_14101c7e0 {
// src: reasoned name

void* FUN_14101c540(void*, void*);

void* FUN_14101c7e0(char* rcx)
{
    return FUN_14101c540(rcx + 64, rcx);
}
}   // namespace f4m_14101c7e0

// @f4 0x14101c830
namespace f4m_14101c830 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14101c830 { uint32_t key; Entry_14101c830* next; };

struct Table_14101c830 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14101c830* sentinel;
    uint8_t pad18[0x8];
    Entry_14101c830* entries;

    __forceinline Entry_14101c830* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_14101c830* result = 0;
        if (entries) {
            Entry_14101c830* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14101c830 {
    uint8_t pad0[0xd8];
    Table_14101c830 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_14101c830(Owner_14101c830* table, uint32_t key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_14101c830

// @f4 0x14101c8c0
namespace f4m_14101c8c0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_14101c8c0 { uint64_t key; Entry_14101c8c0* next; };

struct Table_14101c8c0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14101c8c0* sentinel;
    uint8_t pad18[0x8];
    Entry_14101c8c0* entries;

    __forceinline Entry_14101c8c0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_14101c8c0* result = 0;
        if (entries) {
            Entry_14101c8c0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14101c8c0 {
    uint8_t pad0[0x108];
    Table_14101c8c0 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_14101c8c0(Owner_14101c8c0* table, uint64_t key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_14101c8c0

// @f4 0x14101c950
namespace f4m_14101c950 {
// src: PC_PDB_2019 0x14101c950 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_145a5cfb0;
uint64_t FUN_141015b60(uint8_t*, uint8_t*);

bool FUN_14101c950(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t h8;
    float t0;
    float t1;
    float t2;
    uint64_t r3;
    t0 = *(float*)(a1);
    t1 = *(float*)(a1 + 0x4);
    *(uint8_t*)((uint8_t*)l18 + 0x2) = (uint8_t)DAT_145a5cfb0;
    *(float*)((uint8_t*)l18 + 0x4) = t0;
    t2 = *(float*)(a1 + 0x8);
    *(float*)((uint8_t*)l18 + 0x8) = t1;
    h8 = (uint64_t)((uint8_t*)l18);
    *(float*)((uint8_t*)l18 + 0xc) = t2;
    *(uint16_t*)((uint8_t*)l18) = (uint16_t)0x0;
    *(uint8_t*)((uint8_t*)l18 + 0x3) = (uint8_t)0x0;
    r3 = FUN_141015b60((self + 0x10), (uint8_t*)&h8);
    return ((uint32_t)r3 == 1);
}
}   // namespace f4m_14101c950

// @f4 0x14101c9b0
namespace f4m_14101c9b0 {
// FUN_14101c9b0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14101c9b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

struct SmallArray_14101c9b0 {
    void FUN_14101c9b0(bool a_freeMemory);

    SmallArrayAllocator_14101c9b0 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_14101c9b0::FUN_14101c9b0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14101c9b0

// @f4 0x14101c9f0
namespace f4m_14101c9f0 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBhkCollisionQueryResultHandleFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14101c9f0

// @f4 0x14101ca20
namespace f4m_14101ca20 {
struct CombatCoverSearchDebugData_EdgeData;  // CombatCoverSearchDebugData::EdgeData

// BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>
struct CombatCoverSearchDebugData_EdgeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverSearchDebugData_EdgeDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14101ca20

// @f4 0x14101ca50
namespace f4m_14101ca50 {
// FUN_14101ca50: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14101ca50 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

struct SmallArray_14101ca50 {
    void FUN_14101ca50(bool a_freeMemory);

    SmallArrayAllocator_14101ca50 allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray_14101ca50::FUN_14101ca50(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14101ca50

// @f4 0x14101ca90
namespace f4m_14101ca90 {
// FUN_14101ca90: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14101ca90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

struct SmallArray_14101ca90 {
    void FUN_14101ca90(bool a_freeMemory);

    SmallArrayAllocator_14101ca90 allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray_14101ca90::FUN_14101ca90(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14101ca90

// @f4 0x14101cb00
namespace f4m_14101cb00 {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned alignment, bool aligned);
    static MemoryManager& Instance();

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

// src: PC_PDB_2019 (cbuffer and uiinitFence)
extern "C" char DAT_1438cc980;
extern "C" unsigned DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
}

// src: RTTI (type), PC_PDB_2019 (virtual members)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned GetType() const;
    virtual void CopyTo(BSPathingRequest* destination) const;
    virtual bool UpdateRequest();

    long refCount; // src: reasoned from intrusive reference updates
};

// src: PC_PDB_2019 0x1411ed6e0
class CombatPathingRequest : public BSPathingRequest {
public:
    CombatPathingRequest() throw();
    ~CombatPathingRequest();
    void CopyTo(BSPathingRequest* destination) const;
    bool UpdateRequest();

private:
    // src: reasoned from the extent of the base constructor's state
    std::aligned_storage<0x158, 8>::type requestState;
};

// src: RTTI (policy and request class names)
class CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyFindCover() throw() :
        goalData(nullptr), goalContext(nullptr), coverData(nullptr), coverContext(nullptr)
    {
    }

private:
    // src: reasoned names for the cover goal's initial state
    void* goalData;
    void* goalContext;
    void* coverData;
    void* coverContext;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() throw() : searchFlags(0x10000), searchComplete(false) {}

private:
    // src: reasoned names for the search policy's initial state
    unsigned searchFlags;
    bool searchComplete;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    CombatPathingRequestGeneric() throw() {}

    static void* operator new(size_t bytes) throw()
    {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    static void operator delete(void* memory);

    unsigned GetType() const;
    void CopyTo(BSPathingRequest* destination) const;

private:
    GoalPolicy goalPolicy;
    SearchPolicy searchPolicy;
};

// src: PC_PDB_2019 (smart pointer and ownership policy), reasoned assignment from intrusive reference updates
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    void reset(T* replacement)
    {
        T* previous = ptr;
        if (replacement != previous) {
            if (replacement)
                _InterlockedIncrement(&replacement->refCount);
            ptr = replacement;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 0x14101cb00
template <class Request>
class CombatPathRequest {
public:
    Request* CloneRequest();

private:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> FindCoverRequest;

// src: PC_PDB_2019 0x14101cb00
template <>
FindCoverRequest* CombatPathRequest<FindCoverRequest>::CloneRequest()
{
    FindCoverRequest* clone = new FindCoverRequest;
    spRequest.get()->CopyTo(clone);
    spRequest.reset(clone);
    return static_cast<FindCoverRequest*>(spRequest.get());
}
}   // namespace f4m_14101cb00

// @f4 0x14101cc00
namespace f4m_14101cc00 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14101cb00(void*);

void FUN_14101cc00(Object* apArg1)
{
    FUN_14101cb00(&apArg1->md0);
}
}   // namespace f4m_14101cc00

// @f4 0x14101cc10
namespace f4m_14101cc10 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14101cb00(void*);

void FUN_14101cc10(Object* apArg1)
{
    FUN_14101cb00(&apArg1->m98);
}
}   // namespace f4m_14101cc10

// @f4 0x14101cc20
namespace f4m_14101cc20 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14101cb00(void*);

void FUN_14101cc20(Object* apArg1)
{
    FUN_14101cb00(&apArg1->m78);
}
}   // namespace f4m_14101cc20

// @f4 0x14101cc30
namespace f4m_14101cc30 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14101cb00(void*);

void FUN_14101cc30(Object* apArg1)
{
    FUN_14101cb00(&apArg1->m40);
}
}   // namespace f4m_14101cc30

// @f4 0x14101cc40
namespace f4m_14101cc40 {
// Does nothing (an empty override or callback).
void FUN_14101cc40()
{
}
}   // namespace f4m_14101cc40

// @f4 0x14101cc50
namespace f4m_14101cc50 {
// src: PDB 1.10.155

class BSPathingRequest;
extern "C" void FUN_1411edc80(const void* self, BSPathingRequest* dst);

struct RefObj_14101cc50 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct SmartPtr_14101cc50 {
    RefObj_14101cc50* ptr;
    SmartPtr_14101cc50& operator=(const SmartPtr_14101cc50& rhs) {
        RefObj_14101cc50* oldObj = ptr;
        RefObj_14101cc50* newObj = rhs.ptr;
        if (oldObj != newObj) {
            if (newObj) {
                _InterlockedIncrement(&newObj->refCount);
            }
            ptr = newObj;
            if (oldObj) { long cnt = _InterlockedDecrement(&oldObj->refCount); if (cnt == 0) {
                oldObj->DeleteThis();
            } }
        }
        return *this;
    }
};

struct GoalPol_14101cc50 {
    uint64_t f00;
    SmartPtr_14101cc50 pObj;
    uint64_t f10;
};

struct SearchPol_14101cc50 {
    uint64_t f00;
    uint64_t f08;
};

struct ReqCopy_14101cc50 {
    uint8_t unk00[0x160];
    GoalPol_14101cc50 goal;
    SearchPol_14101cc50 searchPol;

    virtual void CopyTo_14101cc50(BSPathingRequest* dst) const;
};

void ReqCopy_14101cc50::CopyTo_14101cc50(BSPathingRequest* dst) const {
    FUN_1411edc80(this, dst);
    ReqCopy_14101cc50* d = reinterpret_cast<ReqCopy_14101cc50*>(dst);
    d->goal = goal;
    d->searchPol = searchPol;
}
}   // namespace f4m_14101cc50

// @f4 0x14101cd80
namespace f4m_14101cd80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class CombatObjectBase
{
};

class CombatPath
{
};

template <class Path>
class CombatSharedPathT
{
};

class CombatPathingGoalPolicyFindCover
{
};

class CombatPathingSearchPolicyStandard
{
};

// Path request: two 16-bit settings and a flag (0x10000 = {0, 1}).
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() throw() : mode(0), searchType(1), done(0) {}

    uint16_t mode;
    uint16_t searchType;
    uint8_t done;
};

class CombatPathDestinationNone
{
};

// u16 pair+byte in req v1

class CombatPathBase_FUN_1408603e0
{
public:
    CombatPathBase_FUN_1408603e0() throw();
    virtual void Dummy0();
    char pad08[0x98 - 8];
};

class __declspec(novtable) SharedPath : public CombatPathBase_FUN_1408603e0
{
public:
    SharedPath() throw() : f98(0), fa0(0), fa8(0), fb0(0), fb8(0) {}
    void* f98; void* fa0; void* fa8; void* fb0; void* fb8;
};

template <class Path, class Request, class Destination>
class CombatPathT : public SharedPath, public Request
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    virtual void Dummy();

};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath_14101cd80;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_14101cd80();
};

template <>
CombatObjectBase* BSTDerivedCreator<FindCoverPath_14101cd80, CombatObjectBase>::FUN_14101cd80()
{
    return (CombatObjectBase*)new FindCoverPath_14101cd80();
}
}   // namespace f4m_14101cd80

// @f4 0x14101ce20
namespace f4m_14101ce20 {
// The heap instance and its one-time initialisation guard.  src: reasoned names
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Prepares the heap before its first use.  src: traced callee
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Runs the base constructor.  src: traced callee
extern "C" void FUN_1408ab420(void* self);

// The created path's vtable.  src: reasoned name
extern "C" void* DAT_142d5af78[];

// The allocated object.  src: reasoned name
struct CreatedPath {
    void* vtable;         // 0x00
    uint8_t pad08[0x70];  // 0x08
    void* field78;        // 0x78
    void* field80;        // 0x80
    void* field88;        // 0x88
    void* field90;        // 0x90
    void* field98;        // 0x98
    volatile uint32_t fielda0; // 0xa0
    uint8_t fielda4;      // 0xa4
};

// Allocates and initialises the covered combat path.
// src: reasoned name
void* FUN_14101ce20()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CreatedPath* object =
        (CreatedPath*)((MemoryManager*)DAT_1438cc980)->Allocate(0xa8, 0, false);
    if (object != NULL) {
        FUN_1408ab420(object);

        object->field78 = NULL;
        object->field80 = NULL;
        object->field88 = NULL;
        object->field90 = NULL;
        object->field98 = NULL;
        object->fielda4 = 0;
        object->fielda0 = 0x10000;
        object->vtable = DAT_142d5af78;
        return object;
    }
    return NULL;
}
}   // namespace f4m_14101ce20

// @f4 0x14101cec0
namespace f4m_14101cec0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern long DAT_145c08e70;      // NiRefObject live object count

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

class CombatObjectBase
{
};

class CombatPath
{
};

class CombatPathingGoalPolicyFindCover
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
};

class CombatPathDestinationNone
{
};

class CombatPathData : public NiRefObject
{
public:
    CombatPathData() throw()
    {
        field10 = 0;
        field30 = 0;
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        field38 = 0;
        field40 = 0;
        field48 = 0;
        field50 = 0;
        field58 = 0;
        field60 = 0;
        field6c = 0;
    }

    uint32_t field10;
    uint32_t pad14[3];
    float bounds[4];
    void* field30;
    uint32_t field38;
    uint32_t pad3c;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    uint32_t flags;
    uint8_t field6c;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() { flags = 0x10000; }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath_14101cec0;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_14101cec0();
};

template <>
CombatObjectBase* BSTDerivedCreator<FindCoverPath_14101cec0, CombatObjectBase>::FUN_14101cec0()
{
    return (CombatObjectBase*)new FindCoverPath_14101cec0();
}
}   // namespace f4m_14101cec0

// @f4 0x14101cf70
namespace f4m_14101cf70 {
struct CoverCandidate;
struct SearchContext;
struct CoverPathingRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequestState;
    CoverCandidate* firstCandidate;
    CoverCandidate* lastCandidate;
    CoverCandidate* selectedCandidate;
    SearchContext* searchContext;
    uint32_t searchSettings;
    bool destinationReady;
};

extern const void* const DAT_142d5add8[];
void FUN_1411ed6e0(CoverPathingRequest* request);

inline CoverPathingRequest* InitializeCoverRequest(CoverPathingRequest* request)
{
    FUN_1411ed6e0(request);
    request->dispatch = DAT_142d5add8;
    request->firstCandidate = 0;
    request->lastCandidate = 0;
    request->selectedCandidate = 0;
    request->searchContext = 0;
    bool& ready = request->destinationReady;
    ready = false;
    request->searchSettings = 0x10000;
    return request;
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

CoverPathingRequest* FUN_14101cf70()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CoverPathingRequest* request = static_cast<CoverPathingRequest*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(CoverPathingRequest), 0, false));
    return request ? InitializeCoverRequest(request) : 0;
}
}   // namespace f4m_14101cf70
