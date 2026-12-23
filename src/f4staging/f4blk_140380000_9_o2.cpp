// src/f4staging/f4blk_140380000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140389030
namespace f4m_140389030 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140389030(BSTEventSinkLocationLinked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocationLinked_EventPtrArray::FUN_140389030(BSTEventSinkLocationLinked_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocationLinked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocationLinked_Event**>(data)[index]) BSTEventSinkLocationLinked_Event*(item);
    }
    return index;
}
}   // namespace f4m_140389030

// @f4 0x140389090
namespace f4m_140389090 {
// Element type of the array; only its pointer is ever stored.
struct ArrayItem;

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    ArrayItem** buffer;
    uint32_t capacity;
};

// A BSTArray of ArrayItem pointers on the scrap allocator.
struct PointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends the pointer, growing the block when needed; returns its index.
uint32_t FUN_140389090(PointerArray* array, ArrayItem* const& entry)
{
    uint32_t available = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(entry));
    new (array->allocator.buffer + index) ArrayItem*(entry);
    return index;
}
}   // namespace f4m_140389090

// @f4 0x1403890f0
namespace f4m_1403890f0 {
// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::Add(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace f4m_1403890f0

// @f4 0x140389160
namespace f4m_140389160 {
// BSTTuple<BGSLocationRefType*,uint>
struct BSTTupleBGSLocationRefTypeUint {
    BSTTupleBGSLocationRefTypeUint(const BSTTupleBGSLocationRefTypeUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSLocationRefTypeUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSLocationRefTypeUintArray::Add(const BSTTupleBGSLocationRefTypeUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSLocationRefTypeUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSLocationRefTypeUint*>(data)[index]) BSTTupleBGSLocationRefTypeUint(item);
    }
    return index;
}
}   // namespace f4m_140389160

// @f4 0x1403891c0
namespace f4m_1403891c0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1403891c0(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1403891c0

// @f4 0x140389230
namespace f4m_140389230 {
// SpecialRefData
struct SpecialRefData {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SpecialRefData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SpecialRefDataArray::Add(const SpecialRefData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SpecialRefData));
    if (index != (uint32_t)-1) {
        new (&static_cast<SpecialRefData*>(data)[index]) SpecialRefData(item);
    }
    return index;
}
}   // namespace f4m_140389230

// @f4 0x1403892b0
namespace f4m_1403892b0 {
// UniqueNPCData
struct UniqueNPCData {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UniqueNPCData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UniqueNPCDataArray::Add(const UniqueNPCData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UniqueNPCData));
    if (index != (uint32_t)-1) {
        new (&static_cast<UniqueNPCData*>(data)[index]) UniqueNPCData(item);
    }
    return index;
}
}   // namespace f4m_1403892b0

// @f4 0x140389340
namespace f4m_140389340 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationCleared_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationCleared_Event*));
}
}   // namespace f4m_140389340

// @f4 0x140389380
namespace f4m_140389380 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationLinked_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationLinked_Event*));
}
}   // namespace f4m_140389380

// @f4 0x1403893c0
namespace f4m_1403893c0 {
struct BGSLocation;  // BGSLocation
class ScrapHeap;

// BSTArray<BGSLocation*, BSScrapArrayAllocator>
struct BGSLocationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocation*));
}
}   // namespace f4m_1403893c0

// @f4 0x140389400
namespace f4m_140389400 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace f4m_140389400

// @f4 0x140389440
namespace f4m_140389440 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSLocationRefTypeUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
}
}   // namespace f4m_140389440

// @f4 0x140389480
namespace f4m_140389480 {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocation_KEYWORD_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSLocation::KEYWORD_DATA) */);
}
}   // namespace f4m_140389480

// @f4 0x1403894c0
namespace f4m_1403894c0 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SpecialRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(SpecialRefData) */);
}
}   // namespace f4m_1403894c0

// @f4 0x140389500
namespace f4m_140389500 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UniqueNPCDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(UniqueNPCData) */);
}
}   // namespace f4m_140389500

// @f4 0x140389540
namespace f4m_140389540 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>*>>
struct UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140389540(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntryAllocator::FUN_140389540(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBSTArrayBSTTupleUintUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140389540

// @f4 0x140389590
namespace f4m_140389590 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_140389590(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_140389590

// @f4 0x1403895e0
namespace f4m_1403895e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_1403895e0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_1403895e0

// @f4 0x140389630
namespace f4m_140389630 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140389630(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140389630

// @f4 0x140389740
namespace f4m_140389740 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationCleared_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389740

// @f4 0x140389770
namespace f4m_140389770 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationLinked_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389770

// @f4 0x1403897a0
namespace f4m_1403897a0 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403897a0

// @f4 0x1403897d0
namespace f4m_1403897d0 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSLocationRefTypeUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403897d0

// @f4 0x140389800
namespace f4m_140389800 {
struct BGSLocation_KEYWORD_DATA;  // BGSLocation::KEYWORD_DATA

// BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>
struct BGSLocation_KEYWORD_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLocation_KEYWORD_DATAArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389800

// @f4 0x140389830
namespace f4m_140389830 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SpecialRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389830

// @f4 0x140389860
namespace f4m_140389860 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UniqueNPCDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140389860

// @f4 0x140389910
namespace f4m_140389910 {
struct FUN_140389910_Struct {
    uint64_t unk00;
};

struct FUN_140389910_Element {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void FUN_140389910(FUN_140389910_Struct* self, uint32_t index, uint32_t count)
{
    FUN_140389910_Element* elem = reinterpret_cast<FUN_140389910_Element*>(
        reinterpret_cast<uint8_t*>(self->unk00) + static_cast<uint64_t>(index) * 0xC);
    if (count != 0) {
        uint64_t n = count;
        uint64_t zero = 0;
        do {
            if (elem != nullptr) {
                elem->unk00 = zero;
                elem->unk08 = 0x7FFF7FFF;
            }
            elem = reinterpret_cast<FUN_140389910_Element*>(reinterpret_cast<uint8_t*>(elem) + 0xC);
        } while (--n);
    }
}
}   // namespace f4m_140389910

// @f4 0x140389950
namespace f4m_140389950 {
void FUN_140389950(void *destination, void *value, const uint32_t *first,
                   const void *const *second) {
  if (destination) {
    char *bytes = static_cast<char *>(destination);
    *reinterpret_cast<uint32_t *>(destination) = *first;
    const void *secondValue = *second;
    *reinterpret_cast<void **>(bytes + 0x10) = value;
    *reinterpret_cast<const void **>(bytes + 8) = secondValue;
  }
}
}   // namespace f4m_140389950

// @f4 0x140389970
namespace f4m_140389970 {
// The second part of the record: a word and a flag.
struct FUN_140389970_Info
{
    FUN_140389970_Info(const FUN_140389970_Info& o) : value(o.value), flag(o.flag) {}
    uint32_t value;
    bool     flag;
};

// Reasoned: a record built in place (the storage may be NULL).
struct FUN_140389970_Record
{
    FUN_140389970_Record(void* owner, const uint32_t& id, const FUN_140389970_Info& info) throw()
        : id(id), info(info), owner(owner)
    {
    }

    uint32_t           id;     // 0x00
    FUN_140389970_Info info;   // 0x04
    void*              owner;  // 0x10
};

// Constructs the record in place (the allocator's construct: the storage may be NULL).
void FUN_140389970(FUN_140389970_Record* record, void* owner, const uint32_t& id, const FUN_140389970_Info& info)
{
    new (record) FUN_140389970_Record(owner, id, info);
}
}   // namespace f4m_140389970

// @f4 0x140389990
namespace f4m_140389990 {
struct Value
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Target
{
    uint32_t unknown000;
    Value unknown004;
    uint8_t unknown00c[0x4];
    uint64_t unknown010;
};

void FUN_140389990(Target* object, uint64_t value, const uint32_t* source, const Value* data)
{
    if (object == nullptr)
        return;
    object->unknown000 = *source;
    Value copy = *data;
    object->unknown010 = value;
    object->unknown004 = copy;
}
}   // namespace f4m_140389990

// @f4 0x1403899b0
namespace f4m_1403899b0 {
struct PairEntry_1403899b0
{
    uint32_t first;
    uint32_t second;
    uint64_t data;
};

void FUN_1403899b0(PairEntry_1403899b0* dest, uint64_t data, uint32_t* srcFirst, uint32_t* srcSecond)
{
    if (dest == 0)
        return;
    dest->first = *srcFirst;
    dest->second = *srcSecond;
    dest->data = data;
}
}   // namespace f4m_1403899b0

// @f4 0x1403899d0
namespace f4m_1403899d0 {
class BGSLocation;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSLocation* FUN_14037d750(void* storage);

BGSLocation* FUN_1403899d0()
{
    const size_t locationSize = 0x140;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, locationSize, 0, false);
    return storage ? FUN_14037d750(storage) : 0;
}
}   // namespace f4m_1403899d0

// @f4 0x140389a20
namespace f4m_140389a20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140389a20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389a20

// @f4 0x140389a60
namespace f4m_140389a60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140389a60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389a60

// @f4 0x140389aa0
namespace f4m_140389aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140389aa0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389aa0

// @f4 0x140389ae0
namespace f4m_140389ae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140389ae0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140389ae0

// @f4 0x140389b60
namespace f4m_140389b60 {
// Does nothing (an empty override or callback).
void FUN_140389b60()
{
}
}   // namespace f4m_140389b60

// @f4 0x140389b70
namespace f4m_140389b70 {
// Does nothing (an empty override or callback).
void FUN_140389b70()
{
}
}   // namespace f4m_140389b70

// @f4 0x140389b80
namespace f4m_140389b80 {
void FUN_140389b80()
{
}
}   // namespace f4m_140389b80

// @f4 0x140389b90
namespace f4m_140389b90 {
// Does nothing (an empty override or callback).
void FUN_140389b90()
{
}
}   // namespace f4m_140389b90

// @f4 0x140389ba0
namespace f4m_140389ba0 {
// Does nothing (an empty override or callback).
void FUN_140389ba0()
{
}
}   // namespace f4m_140389ba0

// @f4 0x140389bb0
namespace f4m_140389bb0 {
// Does nothing (an empty override or callback).
void FUN_140389bb0()
{
}
}   // namespace f4m_140389bb0

// @f4 0x140389bc0
namespace f4m_140389bc0 {
// Does nothing (an empty override or callback).
void FUN_140389bc0()
{
}
}   // namespace f4m_140389bc0

// @f4 0x140389bd0
namespace f4m_140389bd0 {
void** FUN_140389bd0(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_140389bd0

// @f4 0x140389c00
namespace f4m_140389c00 {
// A 24-byte table entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// A table with a current index at +0x04 and its entries at +0x20.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t index;
    char unknown008[0x18];
    Entry* entries;
};

// A pair of entry pointers.  src: reasoned name
struct Range {
    Entry* first;
    Entry* last;
};

// The current entry as a range, or an empty range when there are no entries.
Range* FUN_140389c00(const Table* table, Range* out)
{
    if (table->entries) {
        Entry* entry = &table->entries[table->index];
        out->first = entry;
        out->last = entry;
    } else {
        out->first = 0;
        out->last = 0;
    }
    return out;
}
}   // namespace f4m_140389c00

// @f4 0x140389c30
namespace f4m_140389c30 {
// A 24-byte table entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// A table with a current index at +0x04 and its entries at +0x20.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t index;
    char unknown008[0x18];
    Entry* entries;
};

// A pair of entry pointers.  src: reasoned name
struct Range {
    Entry* first;
    Entry* last;
};

// The current entry as a range, or an empty range when there are no entries.
Range* FUN_140389c30(const Table* table, Range* out)
{
    if (table->entries) {
        Entry* entry = &table->entries[table->index];
        out->first = entry;
        out->last = entry;
    } else {
        out->first = 0;
        out->last = 0;
    }
    return out;
}
}   // namespace f4m_140389c30

// @f4 0x140389c60
namespace f4m_140389c60 {
struct Object;

struct Object
{
	char pad00[0x78];
	unsigned __int64 u78;
};

void FUN_14018b7b0();
void FUN_14037fb30(unsigned __int64);

void FUN_140389c60(Object* apThis)
{
	FUN_14018b7b0();
	FUN_14037fb30(apThis->u78);
}
}   // namespace f4m_140389c60

// @f4 0x140389cf0
namespace f4m_140389cf0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140389cf0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140389cf0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140389cf0

// @f4 0x140389d50
namespace f4m_140389d50 {
struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};

struct LookupTable
{
    uint32_t size;
    uint32_t capacity;
    uintptr_t unknown08;
    TableEntry* chainEnd;

    TableEntry* FUN_140389d50(TableEntry* buckets, uint32_t hash, const uint32_t& key);
};

TableEntry* LookupTable::FUN_140389d50(TableEntry* buckets, uint32_t hash, const uint32_t& key)
{
    TableEntry* result = 0;
    if (buckets)
    {
        TableEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_140389d50

// @f4 0x140389db0
namespace f4m_140389db0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140389db0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140389db0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140389db0

// @f4 0x140389e80
namespace f4m_140389e80 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140389e80(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140389e80

// @f4 0x140389f10
namespace f4m_140389f10 {
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation::EnableParentData, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct ParentHandle {
  uint32_t iBits;
};

struct EnableParentData {
  ParentHandle hParent;
  bool bInverse;
};

struct ScatterEntry {
  uint32_t Key;              // 0x00
  EnableParentData Value;    // 0x04
  ScatterEntry* pNext;       // 0x10
};

struct ScatterTable {
  char gap0;                 // 0x00
  uint32_t uiSize;           // 0x04
  uint32_t uiFree;           // 0x08
  uint32_t uiLastFree;       // 0x0c
  ScatterEntry* pTerminator; // 0x10
  char gap18;                // 0x18
  ScatterEntry* pTable;      // 0x20
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

bool FUN_140389f10(ScatterTable* table, const uint32_t* aKey, EnableParentData* aValue)
{
  uint32_t hash;
  FUN_141b107a0(&hash, *aKey, 0);

  ScatterEntry* pTable = table->pTable;
  const ScatterEntry* found = nullptr;
  if (pTable != nullptr)
  {
    const ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:
  const bool result = found != nullptr;
  if (result)
  {
    aValue->hParent.iBits = found->Value.hParent.iBits;
    aValue->bInverse = found->Value.bInverse;
  }
  return result;
}
}   // namespace f4m_140389f10

// @f4 0x140389fb0
namespace f4m_140389fb0 {
extern void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupNode {
    uint32_t id;
    uint32_t value1;
    uint32_t value2;
    uint32_t pad0c;
    LookupNode* next;
};

struct LookupKey {
    uint32_t id;
};

struct LookupResult {
    uint32_t value1;
    uint32_t value2;
};

struct LookupTable {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    LookupNode* end;
    uint64_t unk18;
    LookupNode* nodes;
};

bool FUN_140389fb0(LookupTable* table, const LookupKey* key, LookupResult* result) {
    uint32_t hash;
    FUN_141b107a0(&hash, key->id, 0);

    LookupNode* found = nullptr;
    LookupNode* nodes = table->nodes;
    if (nodes != nullptr) {
        uint32_t index = (table->count - 1) & hash;
        LookupNode* node = &nodes[index];
        if (node != nullptr && node->next != nullptr) {
            for (;;) {
                if (node->id == key->id) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
                if (node != table->end) {
                    continue;
                }
                break;
            }
        }
    }

    bool bFound = (found != nullptr);
    if (bFound) {
        result->value1 = found->value1;
        result->value2 = found->value2;
    }
    return bFound;
}
}   // namespace f4m_140389fb0
