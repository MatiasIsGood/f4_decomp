// src/f4staging/f4blk_140140000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>

// @f4 0x14014b040
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14014b040 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14014b040(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 88);
    return storage;
}
}   // namespace f4m_14014b040
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b0b0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14014b0b0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14014b0b0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 88);
    return storage;
}
}   // namespace f4m_14014b0b0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b140
namespace f4m_14014b140 {
void FUN_14014b180(void* apThis);

void* FUN_14014b140(void* apThis)
{
	FUN_14014b180(apThis);
	return apThis;
}
}   // namespace f4m_14014b140

// @f4 0x14014b160
namespace f4m_14014b160 {
void FUN_14014b180(void*);

void* FUN_14014b160(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14014b180(ptr);
    return apArg1;
}
}   // namespace f4m_14014b160

// @f4 0x14014b180
namespace f4m_14014b180 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1436d64f4;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_14014b180 {
    uint64_t payload[2];
    ScrapEntry_14014b180* next;
};

struct ScrapStorage_14014b180 {
    ScrapHeap* heap;
    ScrapEntry_14014b180* entries;

    ScrapStorage_14014b180() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_14014b180 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_14014b180 storage;

    void ClearEntries() {
        ScrapEntry_14014b180* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_14014b180(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_14014b180(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_14014b180::ScrapTable_14014b180(uint32_t initialSize)
    : capacity(CalcPow2Cap_14014b180(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1436d64f4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_14014b180*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_14014b180), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_14014b180

// @f4 0x14014b310
namespace f4m_14014b310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_14014b310(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_14014b310

// @f4 0x14014b350
namespace f4m_14014b350 {
void FUN_14014b180(void*);

void* FUN_14014b350(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14014b180(ptr);
    return apArg1;
}
}   // namespace f4m_14014b350

// @f4 0x14014b370
namespace f4m_14014b370 {
class TESForm;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }
    virtual ~NiTMapBase();

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESForm@@_N@@6B@)
template <>
NiTMap<TESForm*, bool>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESForm*, bool> >, TESForm*, bool>(hashSize)
{
}
}   // namespace f4m_14014b370

// @f4 0x14014b3d0
namespace f4m_14014b3d0 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142c58b08;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_14014b3d0(unsigned int buckets_);
};

MapStub *MapStub::FUN_14014b3d0(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c58b08;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_14014b3d0

// @f4 0x14014b430
namespace f4m_14014b430 {
// Heap storage of an array: the element buffer and its capacity.
struct ArrayStorage
{
    void* reserved00;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;

    void FUN_141b114b0();
};

// Element count of an array.
struct ArrayCount
{
    uint32_t size;
    uint32_t reserved04;

    void FUN_141b10fc0();
};

// Array owned by each element; released when the element is destroyed.
struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount count;

    void Release()
    {
        if (storage.data)
        {
            storage.FUN_141b114b0();
            count.size = 0;
        }
        count.FUN_141b10fc0();
    }
};

// Named part of an element, released through its own routine.
struct ElementName
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;

    void FUN_14007e940();
};

struct ArrayElement
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    ElementName name;
    OwnedArray children;

    void Release()
    {
        children.Release();
        name.FUN_14007e940();
    }
};

struct ElementArray
{
    ArrayStorage storage;
    ArrayCount count;

    void FUN_14014b430();
};

void ElementArray::FUN_14014b430()
{
    ArrayElement* element = static_cast<ArrayElement*>(storage.data);
    if (element)
    {
        const uint32_t size = count.size;
        if (size)
        {
            size_t remaining = size;
            do
            {
                element->Release();
                ++element;
            } while (--remaining);
        }
        storage.FUN_141b114b0();
        count.size = 0;
    }
    count.FUN_141b10fc0();
}
}   // namespace f4m_14014b430

// @f4 0x14014b4f0
namespace f4m_14014b4f0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_14014c140(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_14014b4f0(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_14014c140(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_14014b4f0

// @f4 0x14014b5e0
namespace f4m_14014b5e0 {
// NiTMap<TESForm*, bool> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESForm_bool {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c58b48[];
extern const void* const DAT_142c58b08[];
// RemoveAll of this map type
void FUN_14014c350(NiTMap_TESForm_bool* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<TESForm*, bool> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESForm_bool(NiTMap_TESForm_bool* map)
{
    map->vtable = DAT_142c58b48;
    FUN_14014c350(map);
    map->vtable = DAT_142c58b08;
    FUN_14014c350(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_14014b5e0

// @f4 0x14014b620
namespace f4m_14014b620 {
uint64_t FUN_14014c350();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142c58b08[];

uint64_t FUN_14014b620(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c58b08);
    FUN_14014c350();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_14014b620

// @f4 0x14014b650
namespace f4m_14014b650 {
void FUN_141b10fc0(BSTArrayBase* base);

struct ScrapAllocator {
    void FUN_141b114b0();

    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : ScrapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        if (data) {
            FUN_141b114b0();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct Member18 {
    void FUN_14007e940();
    uint8_t unk00[0x20];
};

struct Owner {
    void FUN_14014b650();

    uint8_t unk00[0x18];
    Member18 member;
    ScrapArray<void*> items;
};

// Destroys the scrap array and the member at +0x18.
void Owner::FUN_14014b650() {
    items.Destroy();
    member.FUN_14007e940();
}
}   // namespace f4m_14014b650

// @f4 0x14014b6e0
namespace f4m_14014b6e0 {
class TESGlobal : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and TESGlobal; looks up a form and checks the requested type.
TESGlobal* LookupGlobalForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESGlobal*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14014b6e0

// @f4 0x14014b710
namespace f4m_14014b710 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14014b710(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14014b710

// @f4 0x14014b760
namespace f4m_14014b760 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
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

// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* FUN_14014b760(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntry::FUN_14014b760(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14014b760

// @f4 0x14014b7b0
namespace f4m_14014b7b0 {
void FUN_14014c350(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c58b48[];
extern const void* const DAT_142c58b08[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFormBool; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFormBool(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c58b48;
    FUN_14014c350(object);
    *static_cast<const void* const**>(object) = DAT_142c58b08;
    FUN_14014c350(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14014b7b0

// @f4 0x14014b830
namespace f4m_14014b830 {
struct MemoryManager;
struct FormMapEntry;

struct FormMap
{
    const void* const* vtable;
    uint32_t bucketCount;
    FormMapEntry** buckets;
    uint32_t entryCount;
};

extern const void* const DAT_142c58b08[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14014c350(FormMap* map);
void FUN_141b3d920(void* memory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMap(FormMap* map)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, map, false);
}

FormMap* FUN_14014b830(FormMap* map, uint32_t deletionFlags)
{
    map->vtable = DAT_142c58b08;
    FUN_14014c350(map);
    FUN_141b3d920(map->buckets);
    if (deletionFlags & 1)
        FreeMap(map);
    return map;
}
}   // namespace f4m_14014b830

// @f4 0x14014b930
namespace f4m_14014b930 {
extern const unsigned char DAT_142c4bf38[];
extern const unsigned char DAT_142c58988[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_140148210(void* component);
void FUN_141b0f2e0(void* manager, void* memory, bool noFree);
void FUN_141b0f450(void* buffer, unsigned* fence);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PDB 1.10.155
struct TESActorBaseData {
    void* vftable;
    unsigned char unk_08[0x48];
    BSTArrayHeapAllocator FactionsA;
    BSTArrayBase FactionsABase;
};

// TESActorBaseData::`scalar deleting destructor'  src: PDB 1.10.155
TESActorBaseData* FUN_14014b930(TESActorBaseData* self, int flag) {
    self->vftable = (void*)DAT_142c58988;
    FUN_140148210(self);
    if (self->FactionsA.data != nullptr) {
        self->FactionsA.Deallocate();
        self->FactionsABase.size = 0;
    }
    FUN_141b10fc0(&self->FactionsABase);
    FUN_141b11250(&self->FactionsA);
    self->vftable = (void*)DAT_142c4bf38;
    if ((flag & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14014b930

// @f4 0x14014b9d0
namespace f4m_14014b9d0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<1024> SmallPointerStorage_14014b9d0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_14014b9d0> SmallPointerAllocator_14014b9d0;

// An array of up to 128 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_14014b9d0 : public SmallPointerStorage_14014b9d0
{
public:
    BSTArrayBase base;  // 0x408
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14014b9d0(SmallPointerArray_14014b9d0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_14014b9d0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_14014b9d0

// @f4 0x14014ba50
namespace f4m_14014ba50 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t FUN_14014ba50();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14014ba50()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14014ba50

// @f4 0x14014ba90
namespace f4m_14014ba90 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_14014ba90(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 1024); }
}   // namespace f4m_14014ba90

// @f4 0x14014baa0
namespace f4m_14014baa0 {
extern "C" {
    void FUN_141b13f70(void* rcx, uint64_t rdx, uint32_t r8);
}

struct TargetObject {
    void* ptr;
};

void FUN_14014baa0(TargetObject* rcx, uint32_t edx) {
    void* rcx_val = rcx->ptr;
    uint64_t rdx = (uint64_t)edx;
    rdx = (rdx + rdx * 2) << 3;
    uint32_t r8 = 0x10;

    FUN_141b13f70(rcx_val, rdx, r8);
}
}   // namespace f4m_14014baa0

// @f4 0x14014bac0
namespace f4m_14014bac0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_14014bac0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x400);
}
}   // namespace f4m_14014bac0

// @f4 0x14014bad0
namespace f4m_14014bad0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14014bad0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14014bad0

// @f4 0x14014bb10
namespace f4m_14014bb10 {
// Heap storage of an array: the element buffer and its capacity.
struct ArrayStorage
{
    void* reserved00;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;

    void FUN_141b114b0();
};

// Element count of an array.
struct ArrayCount
{
    uint32_t size;
    uint32_t reserved04;

    void FUN_141b10fc0();
};

// Array owned by each element; released when the element is destroyed.
struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount count;

    void Release()
    {
        if (storage.data)
        {
            storage.FUN_141b114b0();
            count.size = 0;
        }
        count.FUN_141b10fc0();
    }
};

// Named part of an element, released through its own routine.
struct ElementName
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;

    void FUN_14007e940();
};

struct ArrayElement
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    ElementName name;
    OwnedArray children;

    void Release()
    {
        children.Release();
        name.FUN_14007e940();
    }
};

struct ElementArray
{
    ArrayStorage storage;
    ArrayCount count;

    void FUN_14014bb10(bool freeStorage);
};

// Releases every element and empties the array; freeStorage also returns the element buffer.
void ElementArray::FUN_14014bb10(bool freeStorage)
{
    ArrayElement* elements = static_cast<ArrayElement*>(storage.data);
    if (elements)
    {
        uint32_t size = count.size;
        for (uint32_t index = 0; index < size; ++index)
        {
            elements[index].Release();
        }
        if (freeStorage)
        {
            storage.FUN_141b114b0();
        }
        count.size = 0;
    }
}
}   // namespace f4m_14014bb10

// @f4 0x14014bba0
namespace f4m_14014bba0 {
// Does nothing (an empty override or callback).
void FUN_14014bba0()
{
}
}   // namespace f4m_14014bba0

// @f4 0x14014bbb0
namespace f4m_14014bbb0 {
void FUN_14014bbb0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14014bbb0

// @f4 0x14014bbd0
namespace f4m_14014bbd0 {
// Does nothing (an empty override or callback).
void FUN_14014bbd0()
{
}
}   // namespace f4m_14014bbd0

// @f4 0x14014bbe0
namespace f4m_14014bbe0 {
struct Self14014bbe0 {
    long long unk00;
    void* ptr;
};

extern "C" void FUN_141b11be0(void* p);

// src: reasoned — tail-call FUN_141b11be0 with the pointer field at offset 8
void FUN_14014bbe0(Self14014bbe0* self)
{
    FUN_141b11be0(self->ptr);
}
}   // namespace f4m_14014bbe0

// @f4 0x14014bbf0
namespace f4m_14014bbf0 {
void FUN_141b14580(void*);

void FUN_14014bbf0(void* apArg1)
{
    FUN_141b14580(*(void**)apArg1);
}
}   // namespace f4m_14014bbf0

// @f4 0x14014bc10
namespace f4m_14014bc10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_14014bc10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14014bc10

// @f4 0x14014bc50
namespace f4m_14014bc50 {
class TESForm;
class MemoryManager;

template<class Key, class Value>
struct NiTMapItem {
    NiTMapItem* next;
    Key key;
    Value value;
};

template<class Key, class Value> class NiTMap;

template<>
class NiTMap<TESForm*, bool> {
public:
    void FUN_14014bc50(NiTMapItem<TESForm*, bool>* item);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// RTTI: NiTMap<TESForm*, bool>, slot 6 (free_value).
void NiTMap<TESForm*, bool>::FUN_14014bc50(NiTMapItem<TESForm*, bool>* item)
{
    item->value = false;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, item, false);
}
}   // namespace f4m_14014bc50

// @f4 0x14014bcb0
namespace f4m_14014bcb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

extern void FUN_141b114b0(BSScrapArrayAllocator*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void FUN_14007e940(ContainerItemExtra*) throw();

class ContainerItemExtra {
public:
    ~ContainerItemExtra() { FUN_14007e940(this); }
    TESForm* ownerForm;
    union {
        TESGlobal* ownerGlobal;
        int ownerRank;
    } conditional;
    float healthMult;
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

template<>
// src: PC_PDB_2019 0x14014bcb0
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CALCED_OBJECT();
}
}   // namespace f4m_14014bcb0

// @f4 0x14014bd30
namespace f4m_14014bd30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14014bd30(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14014bd30(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_14014bd30

// @f4 0x14014bd90
namespace f4m_14014bd90 {
struct Cls_14014bd90 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool FUN_14014bd90(Cls_14014bd90* self, void* key, uint8_t* out)
{
    uint32_t hash = reinterpret_cast<uint32_t(*)(Cls_14014bd90*)>(self->vtable[1])(self);
    void* node = self->buckets[hash];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls_14014bd90*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *out = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_14014bd90

// @f4 0x14014be10
namespace f4m_14014be10 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_14014be10(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14014be10

// @f4 0x14014bf00
namespace f4m_14014bf00 {
// Reasoned: the top bit of the word at 0x08.
struct FUN_14014bf00_Object
{
    bool FUN_14014bf00() const;

    uint64_t unk00;
    int32_t  flags; // 0x08
};

bool FUN_14014bf00_Object::FUN_14014bf00() const
{
    return (flags & (int32_t)0x80000000) != 0;
}
}   // namespace f4m_14014bf00

// @f4 0x14014bf10
namespace f4m_14014bf10 {
// Tells whether the actor base is a ghost: actor base flag bit 29.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
struct ACTOR_BASE_DATA
{
    uint32_t actorBaseFlags;
};

// src: RTTI (TESActorBaseData); the target is its GetIsGhost (src: CommonLibF4 FormComponents.h, slot 08).
class TESActorBaseData
{
public:
    virtual ~TESActorBaseData();

    bool FUN_14014bf10() const;

    ACTOR_BASE_DATA actorData;
};

bool TESActorBaseData::FUN_14014bf10() const
{
    return ((actorData.actorBaseFlags >> 29) & 1) ? true : false;
}
}   // namespace f4m_14014bf10

// @f4 0x14014bf20
namespace f4m_14014bf20 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
};

unsigned int FUN_14014bf20(UnkObject* self) {
    return self->unk0E;
}
}   // namespace f4m_14014bf20

// @f4 0x14014bf30
namespace f4m_14014bf30 {
// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESLevCharacter* and values TESForm*: the counts of a hash table.
struct TESLevCharacterTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* FUN_14014bf30(TESLevCharacterTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntryKernel::FUN_14014bf30(TESLevCharacterTESFormEntry* entries)
{
    TESLevCharacterTESFormEntry* entry = nullptr;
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
}   // namespace f4m_14014bf30

// @f4 0x14014bfc0
namespace f4m_14014bfc0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14014bfc0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14014bfc0
