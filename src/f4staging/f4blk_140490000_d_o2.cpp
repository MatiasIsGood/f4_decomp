// src/f4staging/f4blk_140490000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14049d010
namespace f4m_14049d010 {
// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* FUN_14049d010(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryKernel::FUN_14049d010(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14049d010

// @f4 0x14049d070
namespace f4m_14049d070 {
// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSLocation*: the counts of a hash table.
struct UintBGSLocationEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSLocationEntry* FUN_14049d070(UintBGSLocationEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSLocationEntry* UintBGSLocationEntryKernel::FUN_14049d070(UintBGSLocationEntry* entries)
{
    UintBGSLocationEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14049d070

// @f4 0x14049d0d0
namespace f4m_14049d0d0 {
// A hash map with chained buckets.  src: modding community (NiTMapBase shape; key and value are 8 bytes here)
class NiTMapBase {
public:
    // One key and value in a bucket's chain.
    struct Item {
        Item* next;
        void* key;
        void* value;
    };

    virtual void Unknown0();
    virtual uint32_t KeyToHashIndex(void* key) const;

    void FUN_14049d0d0(Item*& position, void*& key, void*& value) const;

    uint32_t hashSize;
    Item** hashTable;
};

// Returns the key and value at the position and moves the position on to the next item: the next in the same
// bucket, else the first of the next bucket that has any, else null.
void NiTMapBase::FUN_14049d0d0(Item*& position, void*& key, void*& value) const
{
    Item* item = position;
    key = item->key;
    value = item->value;
    if (item->next) {
        position = item->next;
        return;
    }

    uint32_t index = KeyToHashIndex(item->key);
    for (++index; index < hashSize; ++index) {
        item = hashTable[index];
        if (item) {
            position = item;
            return;
        }
    }
    position = 0;
}
}   // namespace f4m_14049d0d0

// @f4 0x14049d340
namespace f4m_14049d340 {
struct DispatchView14049d340 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14049d340* view, uint32_t index, uint32_t width);

void FUN_14049d340(void* self, uint32_t index)
{
    DispatchView14049d340 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14049d340

// @f4 0x14049d380
namespace f4m_14049d380 {
extern unsigned char DAT_142c49db8[];
bool FUN_141b10d50(void*, void*, int, int);

class BSScrapArrayAllocator {
public:
    void* unk0;
    void* data;
    uint32_t capacity;
};

struct WorldSkyCellSaveData {
    void* m0;
    int m8;
};

class BSTArray {
public:
    BSScrapArrayAllocator allocator;
    uint32_t size;
};

struct Functor {
    void* vtbl;
    void* allocator;
};

bool FUN_14049d380(BSTArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    unsigned int maxSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    Functor functor;
    functor.vtbl = &DAT_142c49db8;
    functor.allocator = self;
    bool result = FUN_141b10d50(&self->size, &functor, maxSize, 16);
    if (result && aiInitialSize != 0)
    {
        WorldSkyCellSaveData* p = (WorldSkyCellSaveData*)self->allocator.data;
        uint64_t count = aiInitialSize;
        do
        {
            if (p != nullptr)
            {
                p->m0 = nullptr;
                p->m8 = 0;
            }
            p = (WorldSkyCellSaveData*)((uint8_t*)p + 16);
        } while (--count != 0);
        self->size = aiInitialSize;
    }
    return result;
}
}   // namespace f4m_14049d380

// @f4 0x14049d490
namespace f4m_14049d490 {
bool FUN_14049d490(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_14049d490

// @f4 0x14049d5e0
namespace f4m_14049d5e0 {
unsigned int FUN_14049d5e0(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_14049d5e0

// @f4 0x14049d5f0
namespace f4m_14049d5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14049d5f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14049d5f0

// @f4 0x14049d630
namespace f4m_14049d630 {
// Does nothing (an empty override or callback).
void FUN_14049d630()
{
}
}   // namespace f4m_14049d630

// @f4 0x14049d640
namespace f4m_14049d640 {
// Does nothing (an empty override or callback).
void FUN_14049d640()
{
}
}   // namespace f4m_14049d640

// @f4 0x14049d650
namespace f4m_14049d650 {
// Does nothing (an empty override or callback).
void FUN_14049d650()
{
}
}   // namespace f4m_14049d650

// @f4 0x14049d660
namespace f4m_14049d660 {
void FUN_14049d660()
{
}
}   // namespace f4m_14049d660

// @f4 0x14049d670
namespace f4m_14049d670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_14049d670(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14049d670

// @f4 0x14049d680
namespace f4m_14049d680 {
// src: reasoned name - the owner of the float this accessor returns.
class FieldHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
};

float FUN_14049d680(FieldHolder* object)
{
    return object->unk18;
}
}   // namespace f4m_14049d680

// @f4 0x14049d690
namespace f4m_14049d690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14049d690(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14049d690

// @f4 0x14049d6a0
namespace f4m_14049d6a0 {
// src: reasoned name - the owner of the float this accessor returns.
class TimedValueHolder
{
public:
    uint64_t unk00;
    float unk08;
    float unk0C;
};

float FUN_14049d6a0(TimedValueHolder* object)
{
    return object->unk0C;
}
}   // namespace f4m_14049d6a0

// @f4 0x14049d6b0
namespace f4m_14049d6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14049d6b0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14049d6b0

// @f4 0x14049d6c0
namespace f4m_14049d6c0 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool FUN_14049d6c0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14049d6c0

// @f4 0x14049d6d0
namespace f4m_14049d6d0 {
// Returns the pointer it is given, unchanged.
void* FUN_14049d6d0(void* object)
{
    return object;
}
}   // namespace f4m_14049d6d0

// @f4 0x14049d6e0
namespace f4m_14049d6e0 {
// Returns the object itself.
void* FUN_14049d6e0(void* self) { return self; }
}   // namespace f4m_14049d6e0

// @f4 0x14049d6f0
namespace f4m_14049d6f0 {
// Returns the object itself.
void* FUN_14049d6f0(void* self) { return self; }
}   // namespace f4m_14049d6f0

// @f4 0x14049d700
namespace f4m_14049d700 {
// Returns the object itself.
void* FUN_14049d700(void* self) { return self; }
}   // namespace f4m_14049d700

// @f4 0x14049d710
namespace f4m_14049d710 {
// Returns the object itself.
void* FUN_14049d710(void* self) { return self; }
}   // namespace f4m_14049d710

// @f4 0x14049d720
namespace f4m_14049d720 {
// Returns the object itself.
void* FUN_14049d720(void* self) { return self; }
}   // namespace f4m_14049d720

// @f4 0x14049d730
namespace f4m_14049d730 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_14049d730(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14049d730

// @f4 0x14049d740
namespace f4m_14049d740 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_14049d740(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14049d740

// @f4 0x14049d750
namespace f4m_14049d750 {
struct Record_14049d750
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_14049d750(const Record_14049d750* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14049d750

// @f4 0x14049d760
namespace f4m_14049d760 {
struct Record_14049d760
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_14049d760(const Record_14049d760* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14049d760

// @f4 0x14049d770
namespace f4m_14049d770 {
// src: reasoned name

extern unsigned char DAT_1436eb460[];

void* FUN_14049d770()
{
    return DAT_1436eb460;
}
}   // namespace f4m_14049d770

// @f4 0x14049d780
namespace f4m_14049d780 {
// src: reasoned name

extern unsigned char DAT_1436eb468[];

void* FUN_14049d780()
{
    return DAT_1436eb468;
}
}   // namespace f4m_14049d780

// @f4 0x14049d790
namespace f4m_14049d790 {
// src: reasoned name

extern unsigned char DAT_1436eb464[];

void* FUN_14049d790()
{
    return DAT_1436eb464;
}
}   // namespace f4m_14049d790

// @f4 0x14049d7a0
namespace f4m_14049d7a0 {
// src: reasoned name

extern unsigned char DAT_1436eb46c[];

void* FUN_14049d7a0()
{
    return DAT_1436eb46c;
}
}   // namespace f4m_14049d7a0

// @f4 0x14049d7b0
namespace f4m_14049d7b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14049d7b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7b0

// @f4 0x14049d7c0
namespace f4m_14049d7c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14049d7c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7c0

// @f4 0x14049d7d0
namespace f4m_14049d7d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14049d7d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7d0

// @f4 0x14049d7e0
namespace f4m_14049d7e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14049d7e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7e0

// @f4 0x14049d7f0
namespace f4m_14049d7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14049d7f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7f0

// @f4 0x14049d800
namespace f4m_14049d800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14049d800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d800

// @f4 0x14049d810
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049d810 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14049dee0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14049d810(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14049dee0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049d810
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049d920
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049d920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14049e030(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14049d920(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14049e030(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049d920
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049da30
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049da30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14049e180(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14049da30(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14049e180(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049da30
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049db40
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049db40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14049e2d0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14049db40(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14049e2d0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049db40
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049dc50
namespace f4m_14049dc50 {
struct UnkMap_14049dc50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14049dc50
{
    uint64_t unk00;
    UnkMap_14049dc50 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140498ba0(UnkMap_14049dc50* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14049dc50(UnkOwner_14049dc50* a_this, const uint32_t* a_key)
{
    UnkMap_14049dc50* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140498ba0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14049dc50

// @f4 0x14049dca0
namespace f4m_14049dca0 {
struct UnkMap_14049dca0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14049dca0
{
    uint64_t unk00;
    UnkMap_14049dca0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140498c70(UnkMap_14049dca0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14049dca0(UnkOwner_14049dca0* a_this, const uint32_t* a_key)
{
    UnkMap_14049dca0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140498c70(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14049dca0

// @f4 0x14049dcf0
namespace f4m_14049dcf0 {
uintptr_t FUN_140498ba0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14049dcf0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140498ba0(self, a, b, c, scratch);
}
}   // namespace f4m_14049dcf0

// @f4 0x14049dd10
namespace f4m_14049dd10 {
uintptr_t FUN_140498c70(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14049dd10(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140498c70(self, a, b, c, scratch);
}
}   // namespace f4m_14049dd10

// @f4 0x14049dd30
namespace f4m_14049dd30 {
struct MapItem_14049dd30
{
    MapItem_14049dd30* next; // 0x00
};

// src: modding community (NiTMapBase)
struct NiTMapBase_14049dd30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearValue(MapItem_14049dd30* item); // slot 4
    virtual void unk05();
    virtual void FreeItem(MapItem_14049dd30* item);   // slot 6

    void FUN_14049dd30();

    uint32_t            hashSize; // 0x08
    MapItem_14049dd30** buckets;  // 0x10
    uint32_t            count;    // 0x18
};

// Removes and frees every item.
void NiTMapBase_14049dd30::FUN_14049dd30()
{
    for (uint32_t i = 0; i < hashSize; ++i)
    {
        while (buckets[i])
        {
            MapItem_14049dd30* item = buckets[i];
            buckets[i] = item->next;
            ClearValue(item);
            FreeItem(item);
        }
    }
    count = 0;
}
}   // namespace f4m_14049dd30

// @f4 0x14049dde0
namespace f4m_14049dde0 {
struct UnkMap_14049dde0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140498ba0(UnkMap_14049dde0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14049dde0(UnkMap_14049dde0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140498ba0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14049dde0

// @f4 0x14049de30
namespace f4m_14049de30 {
struct UnkMap_14049de30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140498c70(UnkMap_14049de30* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14049de30(UnkMap_14049de30* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140498c70(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14049de30

// @f4 0x14049dee0
namespace f4m_14049dee0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_14049cf50(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14049dee0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14049cf50(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14049dee0
