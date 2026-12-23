// src/f4staging/f4blk_141040000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x141049040
namespace f4m_141049040 {
struct ObjInst_141049040 { void* obj; void* data; };
extern "C" void FUN_1402f7bf0(ObjInst_141049040* dst, const ObjInst_141049040* src);
struct ScatterEntry_141049040;
struct ScatterTable_141049040;

extern "C" {
void FUN_14104b3e0(ScatterEntry_141049040* dst, ScatterEntry_141049040* next, const ObjInst_141049040* key, const uint32_t* value);
}
extern ScatterEntry_141049040* FUN_14104bbe0(ScatterTable_141049040* table, ScatterEntry_141049040* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_141049040 {
    ObjInst_141049040 key;
    uint32_t value;
    ScatterEntry_141049040* next;

    __forceinline ScatterEntry_141049040(ScatterEntry_141049040* nextEntry, const ObjInst_141049040& newKey, const uint32_t& newValue) {
        FUN_1402f7bf0(&key, &newKey); value = newValue; next = nextEntry;
    }
};

struct ScatterTable_141049040 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141049040* sentinel;

    bool SetAt(ScatterEntry_141049040* entries, uint32_t hash, const ObjInst_141049040* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141049040
bool ScatterTable_141049040::SetAt(ScatterEntry_141049040* entries, uint32_t hash, const ObjInst_141049040* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141049040* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141049040(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141049040* cur = entry;
            do {
                if (key->obj == cur->key.obj && key->data == cur->key.data) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141049040* freeEntry = FUN_14104bbe0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10740(&existingHash, &entry->key, 16, 0);
                    ScatterEntry_141049040* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14104b3e0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141049040), entry, sizeof(ScatterEntry_141049040));
                        home->next = freeEntry;
                        FUN_14104b3e0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141049040

// @f4 0x1410491b0
namespace f4m_1410491b0 {
struct ObjInst_1410491b0 { void* obj; void* data; };
struct ScatterEntry_1410491b0;
struct ScatterTable_1410491b0;

extern "C" {
void FUN_1402f7bf0(ObjInst_1410491b0* dst, const ObjInst_1410491b0* src);
}
extern ScatterEntry_1410491b0* FUN_14104bc30(ScatterTable_1410491b0* table, ScatterEntry_1410491b0* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_1410491b0 {
    ObjInst_1410491b0 key;
    ScatterEntry_1410491b0* next;

    __forceinline ScatterEntry_1410491b0(ScatterEntry_1410491b0* nextEntry, const ObjInst_1410491b0& newKey) {
        FUN_1402f7bf0(&key, &newKey); next = nextEntry;
    }
};

struct ScatterTable_1410491b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1410491b0* sentinel;

    bool SetAt(ScatterEntry_1410491b0* entries, uint32_t hash, const ObjInst_1410491b0* key, const ObjInst_1410491b0* unusedVal);
};

// src: PC_PDB_2019 0x1410491b0
bool ScatterTable_1410491b0::SetAt(ScatterEntry_1410491b0* entries, uint32_t hash, const ObjInst_1410491b0* key, const ObjInst_1410491b0* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1410491b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1410491b0(sentinel, *key);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1410491b0* cur = entry;
            do {
                if (key->obj == cur->key.obj && key->data == cur->key.data) {
                    
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1410491b0* freeEntry = FUN_14104bc30(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10740(&existingHash, &entry->key, 16, 0);
                    ScatterEntry_1410491b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1410491b0(entry->next, *key);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1410491b0), entry, sizeof(ScatterEntry_1410491b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1410491b0(sentinel, *key);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1410491b0

// @f4 0x141049310
namespace f4m_141049310 {
struct PairKey
{
    uint64_t first;
    uint64_t second;
};

struct PairEntry
{
    PairKey key;
    uint32_t value;
    PairEntry* next;
};

struct PairTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    PairEntry* sentinel;
    void* allocator;
    PairEntry* entries;

    void FUN_141049310(const PairKey& key, const uint32_t& value, bool* inserted);
};

void FUN_141b10740(uint32_t* hash, const void* data, uint32_t bytes, uint32_t seed);
bool FUN_141049040(PairTable* table, PairEntry* entries, uint32_t hash,
                   const PairKey& key, const uint32_t& value, bool* inserted);
void FUN_14104c630(PairTable* table);

void PairTable::FUN_141049310(const PairKey& key, const uint32_t& value, bool* inserted)
{
    uint32_t computedHash;
    FUN_141b10740(&computedHash, &key, sizeof(key), 0);
    const uint32_t hash = computedHash;
    while (!FUN_141049040(this, entries, hash, key, value, inserted))
        FUN_14104c630(this);
}
}   // namespace f4m_141049310

// @f4 0x1410493a0
namespace f4m_1410493a0 {
struct Table_1410493a0
{
    uint8_t pad[0x20];
    void* entries;
};

void FUN_141b10740(uint32_t* out, void* key, uint32_t seed, uint32_t flags);
bool FUN_1410491b0(Table_1410493a0* self, void* entries, uint32_t hash, void* key, void* a, void* b);
void FUN_14104c750(Table_1410493a0* self);

void FUN_1410493a0(Table_1410493a0* self, void* key, void* a, void* b)
{
    uint32_t tmp;
    FUN_141b10740(&tmp, key, 0x10, 0);
    uint32_t hash = tmp;
    bool done = FUN_1410491b0(self, self->entries, hash, key, a, b);
    while (!done) {
        FUN_14104c750(self);
        done = FUN_1410491b0(self, self->entries, hash, key, a, b);
    }
}
}   // namespace f4m_1410493a0

// @f4 0x141049430
namespace f4m_141049430 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class CombatInventoryItem;

class CombatInventory
{
public:
    float CalculateCurrentEquipmentScore(CombatInventoryItem* apItem) const;
};

struct CalculateCurrentEquipmentScoreFunctor
{
    CombatInventory* pInventory;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data_() const { return static_cast<T*>(this->data); }
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

class CombatSortedInventoryItemArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void InsertItem(CombatInventoryItem* apItem, uint32_t aIndex, float afScore);
    uint32_t pad1c;
};

bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);

template <class F>
void SortEquipmentItems(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const F& arFunctor);

// src: PC_PDB_2019 0x141049430
template <>
void SortEquipmentItems<CalculateCurrentEquipmentScoreFunctor>(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const CalculateCurrentEquipmentScoreFunctor& arFunctor)
{
    if (arItemArray.size == 0)
        return;
    if (arSortedArray.BSScrapArrayAllocator::data)
        arSortedArray.BSTArrayBase::size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arSortedArray);
    FUN_141b10f40(&arSortedArray, allocator, arSortedArray.capacity, arItemArray.size, 16);
    for (uint32_t i = 0; i < arItemArray.size; ++i)
    {
        NiPointer<CombatInventoryItem>* items = arItemArray.data_();
        float score = arFunctor.pInventory->CalculateCurrentEquipmentScore(items[i]);
        if (score > 0.0f)
            arSortedArray.InsertItem(items[i], i, score);
    }
}
}   // namespace f4m_141049430

// @f4 0x141049500
namespace f4m_141049500 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class CombatInventoryItem;

class CombatInventory
{
public:
    float CalculateDesiredEquipmentScore(CombatInventoryItem* apItem) const;
};

struct CalculateDesiredEquipmentScoreFunctor
{
    CombatInventory* pInventory;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data_() const { return static_cast<T*>(this->data); }
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

class CombatSortedInventoryItemArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void InsertItem(CombatInventoryItem* apItem, uint32_t aIndex, float afScore);
    uint32_t pad1c;
};

bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);

template <class F>
void SortEquipmentItems(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const F& arFunctor);

// src: PC_PDB_2019 0x141049500
template <>
void SortEquipmentItems<CalculateDesiredEquipmentScoreFunctor>(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const CalculateDesiredEquipmentScoreFunctor& arFunctor)
{
    if (arItemArray.size == 0)
        return;
    if (arSortedArray.BSScrapArrayAllocator::data)
        arSortedArray.BSTArrayBase::size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arSortedArray);
    FUN_141b10f40(&arSortedArray, allocator, arSortedArray.capacity, arItemArray.size, 16);
    for (uint32_t i = 0; i < arItemArray.size; ++i)
    {
        NiPointer<CombatInventoryItem>* items = arItemArray.data_();
        float score = arFunctor.pInventory->CalculateDesiredEquipmentScore(items[i]);
        if (score > 0.0f)
            arSortedArray.InsertItem(items[i], i, score);
    }
}
}   // namespace f4m_141049500

// @f4 0x1410495d0
namespace f4m_1410495d0 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FUN_1410476d0(const SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare);
extern void FUN_14104bf30(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_1410495d0(SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare)
{
    const int32_t index = FUN_1410476d0(entries, entry, compare);
    if (index != -1)
        FUN_14104bf30(entries, index, entry);
    return index;
}
}   // namespace f4m_1410495d0

// @f4 0x141049610
namespace f4m_141049610 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_141047810(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_14104be80(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_141049610(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_141047810(entries, entry);
    if (index != -1)
        FUN_14104be80(entries, index, entry);
    return index;
}
}   // namespace f4m_141049610

// @f4 0x141049650
namespace f4m_141049650 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FUN_141047940(const SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare);
extern void FUN_14104bfb0(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_141049650(SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare)
{
    const int32_t index = FUN_141047940(entries, entry, compare);
    if (index != -1)
        FUN_14104bfb0(entries, index, entry);
    return index;
}
}   // namespace f4m_141049650

// @f4 0x141049690
namespace f4m_141049690 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_141049690(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_141049690

// @f4 0x141049700
namespace f4m_141049700 {
struct InitializedOwner141049700 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141049700* FUN_141049700(InitializedOwner141049700* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141049700

// @f4 0x141049730
namespace f4m_141049730 {
struct InitializedOwner141049730 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141049730* FUN_141049730(InitializedOwner141049730* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141049730

// @f4 0x141049760
namespace f4m_141049760 {
class CombatInventoryItem;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<CombatInventoryItem*, BSScrapArrayAllocator>
class CombatInventoryItemPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    CombatInventoryItemPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
CombatInventoryItemPtrScrapBSTArray* CombatInventoryItemPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(CombatInventoryItem*));
    return this;
}
}   // namespace f4m_141049760

// @f4 0x1410497d0
namespace f4m_1410497d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x808.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x804];
    Member member;

    Holder* FUN_1410497d0();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_1410497d0()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_1410497d0

// @f4 0x141049800
namespace f4m_141049800 {
struct InitializedOwner141049800 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141049800* FUN_141049800(InitializedOwner141049800* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141049800

// @f4 0x141049830
namespace f4m_141049830 {
struct InitializedOwner141049830 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141049830* FUN_141049830(InitializedOwner141049830* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141049830

// @f4 0x141049860
namespace f4m_141049860 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_141049860(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141049860

// @f4 0x1410498c0
namespace f4m_1410498c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1410498c0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1410498c0

// @f4 0x1410498e0
namespace f4m_1410498e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410498e0: construct the array allocator and base, then return it.
void* FUN_1410498e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410498e0

// @f4 0x141049980
namespace f4m_141049980 {
void FUN_141049ae0(void* apThis);

void* FUN_141049980(void* apThis)
{
	FUN_141049ae0(apThis);
	return apThis;
}
}   // namespace f4m_141049980

// @f4 0x1410499c0
namespace f4m_1410499c0 {
// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct EntryTable
{
    uint32_t pad;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
};

// Object holding one scatter table after its vtable.
struct TableOwner
{
    void* vtable;
    EntryTable table;  // 0x08
};

// Visitor that adds every entry it is shown to target.
struct CopyInto
{
    TableOwner* target;
};

void FUN_141049ae0(EntryTable* table, uint32_t count);
void FUN_141048080(const EntryTable* table, CopyInto* visitor);

// Copy assignment: makes room for other's entries, then inserts each of them.
TableOwner* FUN_1410499c0(TableOwner* owner, const TableOwner* other)
{
    const EntryTable* source = &other->table;
    FUN_141049ae0(&owner->table, source->capacity - source->freeCount);
    CopyInto visitor = { owner };
    FUN_141048080(source, &visitor);
    return owner;
}
}   // namespace f4m_1410499c0

// @f4 0x141049a20
namespace f4m_141049a20 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void FUN_141049ae0(void* detail, int32_t amount);
void FUN_141048080(void* detail, Context* context);

Object* FUN_141049a20(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    FUN_141049ae0(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    FUN_141048080(detail, &context);
    return object;
}
}   // namespace f4m_141049a20

// @f4 0x141049a80
namespace f4m_141049a80 {
void FUN_141049ae0(void* apThis);

void* FUN_141049a80(void* apThis)
{
	FUN_141049ae0(apThis);
	return apThis;
}
}   // namespace f4m_141049a80

// @f4 0x141049ae0
namespace f4m_141049ae0 {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t DAT_1437b88ac;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(char* apBuffer, uint32_t* apInitFence);
extern void* FUN_141b0efd0(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&DAT_1437b88ac);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

typedef BSTScatterTableTraits<
    BGSObjectInstance,
    unsigned int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8>
    ObjectInstanceTableTraits;

// src: PC_PDB_2019 0x141049ae0
template <>
BSTScatterTableBase<ObjectInstanceTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ObjectInstanceTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace f4m_141049ae0

// @f4 0x141049c10
namespace f4m_141049c10 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_1402f7bf0();

Object* FUN_141049c10(Object* apThis, void*, Arg2* apArg2)
{
	FUN_1402f7bf0();
	apThis->u10 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_141049c10

// @f4 0x141049c40
namespace f4m_141049c40 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

void FUN_1402f7bf0(Object*, unsigned __int64);

Object* FUN_141049c40(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	FUN_1402f7bf0(apThis, auiArg2);
	apThis->u10 = apArg3->u0;
	apThis->u18 = auiArg1;
	return apThis;
}
}   // namespace f4m_141049c40

// @f4 0x141049c80
namespace f4m_141049c80 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_1402f7bf0(Object*, unsigned __int64);

Object* FUN_141049c80(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1402f7bf0(apThis, auiArg2);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_141049c80

// @f4 0x141049da0
namespace f4m_141049da0 {
void FUN_1402f7bf0(void* apThis);

void* FUN_141049da0(void* apThis)
{
	FUN_1402f7bf0(apThis);
	return apThis;
}
}   // namespace f4m_141049da0

// @f4 0x141049dc0
namespace f4m_141049dc0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x808.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x804];
    Member member;

    Holder* FUN_141049dc0();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_141049dc0()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_141049dc0

// @f4 0x141049f50
namespace f4m_141049f50 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void FUN_141049ae0(void* detail, int32_t amount);
void FUN_141048080(void* detail, Context* context);

Object* FUN_141049f50(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    FUN_141049ae0(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    FUN_141048080(detail, &context);
    return object;
}
}   // namespace f4m_141049f50

// @f4 0x141049fe0
namespace f4m_141049fe0 {
struct InitializedOwner141049fe0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141049fe0* FUN_141049fe0(InitializedOwner141049fe0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141049fe0
