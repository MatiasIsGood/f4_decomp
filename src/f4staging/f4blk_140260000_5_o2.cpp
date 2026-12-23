// src/f4staging/f4blk_140260000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140265000
namespace f4m_140265000 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
	unsigned __int64 u10;
};


Object* FUN_140265000(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140265000

// @f4 0x140265070
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140265070 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140265070(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140265070
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402650e0
namespace f4m_1402650e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c67588[]; // ??_7DebrisInstanceManager@NVFlex@@6B@
extern void* DAT_142c4cc38[];           // ??_7NiRefObject@@6B@
extern volatile long DAT_145c08e70;              // NiRefObject::ms_uiObjects
extern void*         DAT_1458e1160;              // the manager instance

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1402650e0
{
    virtual ~NiRefObject_1402650e0();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

void FUN_141b98df0(NiRefObject_1402650e0* solver); // detaches from the solver
void FUN_140264d30(void* member);                  // destroys the instance list

namespace NVFlex
{
// src: RTTI
class DebrisInstanceManager
{
public:
    DebrisInstanceManager* FUN_1402650e0(uint32_t flags);

    void**                 vtable;     // 0x00
    volatile long          refCount;   // 0x08
    uint64_t               unk10;
    NiRefObject_1402650e0* solver;     // 0x18
    uint64_t               unk20;
    uint8_t                instances[0x20]; // 0x28
};
}

// Virtual slot 0, the scalar deleting destructor: detaches, destroys the members and the NiRefObject part, clears
// the instance pointer and frees the block when asked.
NVFlex::DebrisInstanceManager* NVFlex::DebrisInstanceManager::FUN_1402650e0(uint32_t flags)
{
    vtable = DAT_142c67588;
    FUN_141b98df0(solver);
    FUN_140264d30(instances);
    NiRefObject_1402650e0* s = solver;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        s->DeleteThis();
    }
    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    DAT_1458e1160 = NULL;
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1402650e0

// @f4 0x1402651b0
namespace f4m_1402651b0 {
uint64_t FUN_141b10d80(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t FUN_1402651b0(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10d80((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    return callResult1;
}
}   // namespace f4m_1402651b0

// @f4 0x1402651f0
namespace f4m_1402651f0 {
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

// BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>: one slot of the hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry {
    uint64_t key;
    void* value;
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>>
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402651f0(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryAllocator::FUN_1402651f0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry), 0, false);
}
}   // namespace f4m_1402651f0

// @f4 0x140265240
namespace f4m_140265240 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(void*);

void FUN_140265240(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            FUN_141b114b0(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140265240

// @f4 0x140265320
namespace f4m_140265320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140265320(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140265320

// @f4 0x140265380
namespace f4m_140265380 {
class RefCounted_140265380 { public: virtual ~RefCounted_140265380(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_140265380 { void* owner; RefCounted_140265380** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_140265380::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_140265380** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_140265380* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_140265380

// @f4 0x1402653d0
namespace f4m_1402653d0 {
struct MappedValue;

struct MapEntry
{
    uint64_t key;
    MappedValue* value;
    MapEntry* next;
};

struct PointerMap
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFreeIndex;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;
};

struct MapOwner
{
    void* vtable;
    PointerMap map;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_140264450(PointerMap* map, MapEntry* entries, uint32_t hash,
                   const uint64_t* key, MappedValue** value);

bool FUN_1402653d0(MapOwner* owner, const uint64_t* key, MappedValue** value)
{
    PointerMap* map = &owner->map;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_140264450(map, map->entries, hash, key, value);
}
}   // namespace f4m_1402653d0

// @f4 0x140265430
namespace f4m_140265430 {
// Chain entry of a 64-bit keyed scatter table: key, mapped value and the next entry in the bucket chain.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Table header: bucket count is a power of two, and the chain walk stops at the sentinel entry.
struct ScatterTable64 {
    uint32_t reserved0;
    uint32_t hashSize;
    uint64_t reserved8;
    ScatterTableEntry64* sentinel;
};

// Returns the entry holding the key in the bucket selected by the hash, or null when it is absent.
ScatterTableEntry64* FUN_140265430(ScatterTable64* table, ScatterTableEntry64* buckets, uint32_t hash,
                                   const uint64_t* keyPtr)
{
    ScatterTableEntry64* found = nullptr;
    if (buckets != nullptr) {
        ScatterTableEntry64* entry = &buckets[hash & (table->hashSize - 1)];
        if (entry != nullptr && entry->next != nullptr) {
            const uint64_t key = *keyPtr;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_140265430

// @f4 0x140265490
namespace f4m_140265490 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);
bool FUN_140264450(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

bool FUN_140265490(HashTable* table, void* const& key, void*& value)
{
    uint32_t hash;
    FUN_141b10830(hash, key, 0);
    return FUN_140264450(table, table->entries, hash, key, value);
}
}   // namespace f4m_140265490

// @f4 0x1402654f0
namespace f4m_1402654f0 {
// BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>: one slot of the hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry {
    uint64_t key;
    void* value;
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<NVFlex::DebrisInstanceGroup>: the counts of a hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* FUN_1402654f0(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryKernel::FUN_1402654f0(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entries)
{
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entry = nullptr;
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
}   // namespace f4m_1402654f0

// @f4 0x1402655c0
namespace f4m_1402655c0 {
void FUN_1402655c0()
{
}
}   // namespace f4m_1402655c0

// @f4 0x1402655d0
namespace f4m_1402655d0 {
// FUN_1402655d0: whether the 32-bit value at +0x1A0 is zero.
// src: reasoned (name unknown)
struct Object_1402655d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint32_t value;  // 1A0

    bool FUN_1402655d0();
};

bool Object_1402655d0::FUN_1402655d0()
{
    return value == 0;
}
}   // namespace f4m_1402655d0

// @f4 0x1402655e0
namespace f4m_1402655e0 {
// src: reasoned name

extern unsigned char DAT_1458e1160[];

void* FUN_1402655e0()
{
    return DAT_1458e1160;
}
}   // namespace f4m_1402655e0

// @f4 0x1402655f0
namespace f4m_1402655f0 {
void* FUN_1402655f0(void* value)
{
    return value;
}
}   // namespace f4m_1402655f0

// @f4 0x140265600
namespace f4m_140265600 {
void* FUN_140265600(void* value)
{
    return value;
}
}   // namespace f4m_140265600

// @f4 0x140265610
namespace f4m_140265610 {
struct Obj {
    char m_pad_0x0[0x140];
    void* m_value;
};

void* FUN_140265610(Obj* self) { return self->m_value; }
}   // namespace f4m_140265610

// @f4 0x140265620
namespace f4m_140265620 {
// src: reasoned name

extern unsigned char DAT_1436de024[];

void* FUN_140265620()
{
    return DAT_1436de024;
}
}   // namespace f4m_140265620

// @f4 0x140265630
namespace f4m_140265630 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140265630(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140265630

// @f4 0x140265640
namespace f4m_140265640 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140265640(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140265640

// @f4 0x140265650
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140265650 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140265890(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_140265650(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_140265890(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140265650
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402657c0
namespace f4m_1402657c0 {
struct UnkTable_1402657c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1402657c0
{
    uint64_t unk00;
    UnkTable_1402657c0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140264300(UnkTable_1402657c0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1402657c0(UnkOwner_1402657c0* owner, uint64_t* key)
{
    UnkTable_1402657c0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140264300(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1402657c0

// @f4 0x140265810
namespace f4m_140265810 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_140264300(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_140265810(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_140265810(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_140264300(table, hash, key, removed);
}
}   // namespace f4m_140265810

// @f4 0x140265830
namespace f4m_140265830 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_140264300(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140265830(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_140264300(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140265830

// @f4 0x140265890
namespace f4m_140265890 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1402654f0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140265890(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402654f0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140265890

// @f4 0x1402659e0
namespace f4m_1402659e0 {
struct HashMap_1402659e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402645c0(HashMap_1402659e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140265650(HashMap_1402659e0* map);

void FUN_1402659e0(HashMap_1402659e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402645c0(map, map->entries, keyHash, key, value, &result))
        FUN_140265650(map);
}
}   // namespace f4m_1402659e0

// @f4 0x140265b30
namespace f4m_140265b30 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140265bd0(unsigned __int64);
void FUN_141cd4700(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_140265b30(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x150, 0x10, true);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = FUN_140265bd0(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	FUN_141cd4700(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_140265b30

// @f4 0x140265c40
namespace f4m_140265c40 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct RefCounted_265c40
{
    void* vtable;
    volatile int32_t refCount;
};

extern RefCounted_265c40* DAT_1458e1160;

// Stand-in for the node base class; constructor is FUN_141cd4740.
class NodeBase_FUN_141cd4740
{
public:
    NodeBase_FUN_141cd4740(void* unused, bool flag) throw();
    virtual ~NodeBase_FUN_141cd4740();
    void FUN_141b97820(const BSFixedString& name) throw();

    char pad08[0x140 - 0x8];
    RefCounted_265c40* shared;      // 0x140
};

namespace NVFlex
{
    class DebrisNode : public NodeBase_FUN_141cd4740
    {
    public:
        DebrisNode(void* arg);
        virtual ~DebrisNode();
    };

    DebrisNode::DebrisNode(void* arg) : NodeBase_FUN_141cd4740(arg, true)
    {
        shared = DAT_1458e1160;
        if (shared)
            _InterlockedIncrement((long*)&shared->refCount);
        FUN_141b97820(BSFixedString("FLEX"));
    }
}
}   // namespace f4m_140265c40

// @f4 0x140265d30
namespace f4m_140265d30 {
class NiAVObject;

class NiNode
{
public:
    uint64_t m_nodeFields[40];
};

class TaskQueueInterface
{
public:
    void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abAttachToRoot, bool abKeepWorldTransform);
};

extern TaskQueueInterface* DAT_145ac64f0;

struct GeometryVisitor
{
};

void FUN_140265f70(NiAVObject* apObject, const GeometryVisitor& arVisitor);

namespace NVFlex
{
    class DebrisInstanceManager
    {
    public:
        void AddDebrisInstance(NiAVObject* node);
    };

    class DebrisNode : public NiNode
    {
    public:
        DebrisInstanceManager* m_instanceManager;

        void AttachRigidBody(NiAVObject* node);
    };

    // src: PC_PDB_2019 0x140265d30
    void DebrisNode::AttachRigidBody(NiAVObject* node)
    {
        if (node)
        {
            DAT_145ac64f0->QueueNodeAttach(node, this, true, false);
            FUN_140265f70(node, GeometryVisitor());
            m_instanceManager->AddDebrisInstance(node);
        }
    }
}
}   // namespace f4m_140265d30

// @f4 0x140265d90
namespace f4m_140265d90 {
uint64_t FUN_140264050(uint64_t);
uint64_t FUN_140d58ae0(uint64_t, uint64_t);

extern uint64_t DAT_145ac64f0;

void FUN_140265d90(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x140);
        FUN_140264050(value101);
        const uint64_t value251 = DAT_145ac64f0;
        FUN_140d58ae0(value251, arg2);
    }
}
}   // namespace f4m_140265d90

// @f4 0x140265de0
namespace f4m_140265de0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void FUN_140264050(unsigned __int64);

unsigned int FUN_140265de0(Object* apThis)
{
	FUN_140264050(apThis->p0->u140);
	return 1;
}
}   // namespace f4m_140265de0

// @f4 0x140265e10
namespace f4m_140265e10 {
// The RTTI descriptor the object's kind must match.  src: RTTI
extern "C" char DAT_146721908;

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x10 / 8];
    void* (*kind)(Object*);  // 0x10
};

// The object reached through the argument: its table and the flags at 0xe2.
// src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x000
    uint8_t pad008[0xda];
    uint16_t flags;        // 0x0e2
};

// The argument holding the object reference.  src: reasoned name
struct Holder {
    uint8_t pad000[0x138];
    Object* object;  // 0x138
};

// Marks the referenced object when it is of the expected kind.  src: reasoned name
int FUN_140265e10(void* self, Holder* holder)
{
    Object* object = holder->object;
    if (object != NULL) {
        if (object->vtable->kind(object) == &DAT_146721908)
            object->flags = 1;
    }

    return 0;
}
}   // namespace f4m_140265e10

// @f4 0x140265e60
namespace f4m_140265e60 {
class DispatchInterface140265e60_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_146721908[];

uint32_t FUN_140265e60(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140265e60_18*>(value1)->Invoke();
    if (callResult1 != reinterpret_cast<uintptr_t>(DAT_146721908)) {
        return 0;
    }
    *reinterpret_cast<uint16_t*>(value1 + 0xe2) = static_cast<uint16_t>(1);
    return 0;
}
}   // namespace f4m_140265e60

// @f4 0x140265f00
namespace f4m_140265f00 {
void FUN_140264050(__int64, __int64);

static inline bool HasMoreChildren(uint32_t index, uint16_t count)
{
    return index < count && index <= count;
}

int FUN_140265f00(__int64 a0, __int64 a1)
{
    uint64_t functor = (uint64_t)a1;
    uint64_t node = (uint64_t)a0;
    uint32_t index = 0;
    while (HasMoreChildren(index, *(uint16_t*)((uint8_t*)node + 0x132)))
    {
        uint64_t* children = (uint64_t*)(*(uint64_t*)((uint8_t*)node + 0x128));
        uint64_t child = children[index];
        if (child != 0)
        {
            uint64_t holder = *(uint64_t*)functor;
            uint64_t target = *(uint64_t*)((uint8_t*)holder + 0x140);
            FUN_140264050((__int64)target, (__int64)child);
        }
        ++index;
    }
    return 1;
}
}   // namespace f4m_140265f00

// @f4 0x140265f70
namespace f4m_140265f70 {
class NiRTTI;
extern const NiRTTI DAT_146721908;
class NiNode;
class BSGeometry;
class NiAVObject;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class NiGeometry* IsNiGeometry();
    virtual BSGeometry* IsGeometry();
};

template<class T> struct NiPointer { T* m_pObject; };

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};
class NiProperty : public NiObjectNET {};
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    struct RenderPassArray { class BSRenderPass* pPassList; };
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList, kDebugRenderPassList;
    class BSFadeNode* pFadeNode;
    class BSEffectShaderData* pEffectData;
    class BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};
struct NiColorA { float r, g, b, a; };
class BSLightingShaderProperty : public BSShaderProperty {
public:
    NiColorA kProjectedUVParams, kProjectedUVColor;
    RenderPassArray kDepthMapRenderPassListA[3];
    class BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    class NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale, fForcedDarkness, fSpecularLODFade, fEnvmapLODFade;
    unsigned int uiBaseTechniqueID, ClearCommandBufferCount;
    unsigned short usDebugTintIndex, uiStencilRef;
};

namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}

namespace BSVisit {
struct DebrisGeometryVisitor {
    BSVisitControl operator()(BSGeometry* geometry) const {
        NiProperty* property = geometry->spProperties[1].m_pObject;
        if (property && property->GetRTTI() == &DAT_146721908)
            static_cast<BSLightingShaderProperty*>(property)->uiStencilRef = 1;
        return Continue;
    }
};

// src: PC_PDB_2019 0x140265f70
template<class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (apAVObject) {
        if (BSGeometry* geometry = apAVObject->IsGeometry()) {
            result = visitor(geometry);
        } else if (NiNode* node = apAVObject->IsNode()) {
            const unsigned int count = node->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < count && result != BSVisit::Stop; ++i) {
                NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DebrisGeometryVisitor>(NiAVObject*, const DebrisGeometryVisitor&);
}

}   // namespace f4m_140265f70
