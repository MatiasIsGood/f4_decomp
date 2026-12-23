// src/f4staging/f4blk_1401c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1401cb110
namespace f4m_1401cb110 {
struct RefObj_1401cb110 {
    volatile long refCount;
};

struct SmartPtr_1401cb110;
extern "C" {
void FUN_1401cc0a0(RefObj_1401cb110* obj);
}

struct SmartPtr_1401cb110 {
    RefObj_1401cb110* ptr;
    __forceinline SmartPtr_1401cb110& operator=(const SmartPtr_1401cb110& other) {
        RefObj_1401cb110* p = other.ptr;
        RefObj_1401cb110* old = ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            FUN_1401cc0a0(old);
        }
        return *this;
    }
    SmartPtr_1401cb110(const SmartPtr_1401cb110& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1401cb110 {
    uint64_t key;
    SmartPtr_1401cb110 value;
    ScatterEntry_1401cb110* next;
    ScatterEntry_1401cb110(const uint64_t& newKey, const SmartPtr_1401cb110& newValue, ScatterEntry_1401cb110* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1401cb110;
extern ScatterEntry_1401cb110* FUN_1401cbd90(ScatterTable_1401cb110* table, ScatterEntry_1401cb110* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1401cb110 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401cb110* sentinel;
    bool SetAt(ScatterEntry_1401cb110* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1401cb110* value);
};

// src: PC_PDB_2019 0x1401cb110
bool ScatterTable_1401cb110::SetAt(ScatterEntry_1401cb110* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1401cb110* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401cb110* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401cb110(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401cb110* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401cb110* freeEntry = FUN_1401cbd90(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1401cb110* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1401cb110(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401cb110), entry, sizeof(ScatterEntry_1401cb110));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1401cb110(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cb110

// @f4 0x1401cb2d0
namespace f4m_1401cb2d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1401cbf90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1401cb110(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1401cb2d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401cb110(table, table->entries, keyHash, key, value, extra)) {
        FUN_1401cbf90(table);
    }
}
}   // namespace f4m_1401cb2d0

// @f4 0x1401cb360
namespace f4m_1401cb360 {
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
PointerEntryArray* FUN_1401cb360(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401cb360

// @f4 0x1401cb3c0
namespace f4m_1401cb3c0 {
void FUN_1401cb440(void* apThis);

void* FUN_1401cb3c0(void* apThis)
{
	FUN_1401cb440(apThis);
	return apThis;
}
}   // namespace f4m_1401cb3c0

// @f4 0x1401cb3e0
namespace f4m_1401cb3e0 {
void FUN_1401cb440(void*);

void* FUN_1401cb3e0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1401cb440(ptr);
    return apArg1;
}
}   // namespace f4m_1401cb3e0

// @f4 0x1401cb400
namespace f4m_1401cb400 {
void FUN_1401cb440(void*);

void* FUN_1401cb400(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1401cb440(ptr);
    return apArg1;
}
}   // namespace f4m_1401cb400

// @f4 0x1401cb420
namespace f4m_1401cb420 {
void FUN_1401cb440(void* apThis);

void* FUN_1401cb420(void* apThis)
{
	FUN_1401cb440(apThis);
	return apThis;
}
}   // namespace f4m_1401cb420

// @f4 0x1401cb440
namespace f4m_1401cb440 {
extern char DAT_1436d99cc;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_1401cb440(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d99cc;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1401cb440

// @f4 0x1401cb620
namespace f4m_1401cb620 {
// FUN_1401cb620: constructs an object owning two 8-byte-element BSTArrays and
// a strong reference to a ref-counted provider (src: the allocator functor
// vtable and the inlined lock-add on the provider's +8 refcount).
extern "C" long _InterlockedIncrement(volatile long* addend);

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

// One array: heap block plus element count (src: shared BSTArray layout).
struct OwnedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad;
};

// Ref-counted provider: vtable at +0, refcount at +8 (src: lock inc [reg+8]).
struct RefProvider {
    void* vftable;
    volatile long refCount;
};

struct TwoArrayOwner {
    uint32_t initialized;               // +0x00
    OwnedArray array1;                   // +0x08
    OwnedArray array2;                   // +0x20
    RefProvider* provider;               // +0x38
    uint32_t count;                      // +0x40
};

extern "C" TwoArrayOwner* FUN_1401cb620(TwoArrayOwner* self, RefProvider* provider, uint32_t count)
{
    self->initialized = 0;

    OwnedArray* a1 = &self->array1;
    FUN_141b10fd0(&a1->allocator);
    FUN_141b10d00(&a1->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor1(&a1->allocator);
    FUN_141b10d50(&a1->base, &functor1, count, sizeof(void*));

    OwnedArray* a2 = &self->array2;
    FUN_141b10fd0(&a2->allocator);
    FUN_141b10d00(&a2->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor2(&a2->allocator);
    FUN_141b10d50(&a2->base, &functor2, count, sizeof(void*));

    self->provider = provider;
    if (provider)
        _InterlockedIncrement(&provider->refCount);
    self->count = count;
    return self;
}
}   // namespace f4m_1401cb620

// @f4 0x1401cb800
namespace f4m_1401cb800 {
extern "C" void FUN_140173900(void* self);

struct FUN_1401cb800_Ref {
    void* vtable;
    volatile long refCount;
};

struct FUN_1401cb800_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    FUN_1401cb800_Ref* unk38;
};

extern "C" void FUN_1401cb800(FUN_1401cb800_Struct* self)
{
    FUN_1401cb800_Ref* ref = self->unk38;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFunc)(FUN_1401cb800_Ref*);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(reinterpret_cast<uint8_t*>(ref->vtable) + 8);
            func(ref);
        }
    }
    FUN_140173900(reinterpret_cast<uint8_t*>(self) + 0x20);
    FUN_140173900(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1401cb800

// @f4 0x1401cb850
namespace f4m_1401cb850 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_1401cc0a0(RefObject* object);

RefPtr* FUN_1401cb850(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        FUN_1401cc0a0(oldObject);
    }
    return self;
}
}   // namespace f4m_1401cb850

// @f4 0x1401cb880
namespace f4m_1401cb880 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_1401cc0a0(RefObject* object);

RefPtr* FUN_1401cb880(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        FUN_1401cc0a0(previous);
    }
    return self;
}
}   // namespace f4m_1401cb880

// @f4 0x1401cb960
namespace f4m_1401cb960 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

// The object being destroyed: a link at +8 that is released, and a field at +0x10 that is cleared first.
struct ReleasedObject_1401cb960
{
    void* unk00;
    void* link;
    uint64_t unk10;
};

void FUN_1401cc0a0(void* link);

// Clears the field, releases the link and frees the object through the default
// allocator when the low flag bit is set.
ReleasedObject_1401cb960* FUN_1401cb960(ReleasedObject_1401cb960* object, int flags)
{
    object->unk10 = 0;
    FUN_1401cc0a0(object->link);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1401cb960

// @f4 0x1401cba80
namespace f4m_1401cba80 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-ins (Q5 flagged until include/ has the classes).
class Rel1401cba80 {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

class Cls1401cba80 {
public:
    void* unk00;        // +0x00
    uint64_t f08;       // +0x08
    uint64_t u10;       // +0x10
    uint64_t u18;       // +0x18
    uint64_t f20;       // +0x20
    uint64_t u28;       // +0x28
    uint64_t u30;       // +0x30
    void* f38;          // +0x38

    Cls1401cba80* FUN_1401cba80(int flags);
};

extern void FUN_140173900(void*);

Cls1401cba80* Cls1401cba80::FUN_1401cba80(int flags)
{
    void* p = f38;
    if (p != 0) {
        if (_InterlockedDecrement(&((Rel1401cba80*)p)->refc) == 0) {
            ((Rel1401cba80*)p)->Slot1();
        }
    }
    FUN_140173900(&f20);
    FUN_140173900(&f08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401cba80

// @f4 0x1401cbb10
namespace f4m_1401cbb10 {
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

// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>>
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401cbb10(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_1401cbb10(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_1401cbb10

// @f4 0x1401cbbd0
namespace f4m_1401cbbd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401cbbd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401cbbd0

// @f4 0x1401cbc60
namespace f4m_1401cbc60 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1401caf50(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1401caf50(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1401cbc60(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1401cbc60

// @f4 0x1401cbcc0
namespace f4m_1401cbcc0 {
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

    TableEntry* FUN_1401cbcc0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1401cbcc0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1401cbcc0

// @f4 0x1401cbd20
namespace f4m_1401cbd20 {
struct MapEntry;
struct MapValue;

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

// CRC of a pointer key.
inline uint32_t HashKey(void* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    bool FUN_1401cbd20(void* const* key, MapValue** value);
};

bool FUN_1401caf50(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue** value);

// Looks the key up, storing its value when found; returns whether it was.
bool PointerMap::FUN_1401cbd20(void* const* key, MapValue** value)
{
    return FUN_1401caf50(this, entries, HashKey(*key), key, value);
}
}   // namespace f4m_1401cbd20

// @f4 0x1401cbd90
namespace f4m_1401cbd90 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* FUN_1401cbd90(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_1401cbd90(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1401cbd90

// @f4 0x1401cbe60
namespace f4m_1401cbe60 {
struct DispatchView1401cbe60 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1401cbe60* view, uint32_t index, uint32_t width);

void FUN_1401cbe60(void* self, uint32_t index)
{
    DispatchView1401cbe60 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1401cbe60

// @f4 0x1401cbec0
namespace f4m_1401cbec0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_1401cbec0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1401cbec0

// @f4 0x1401cbef0
namespace f4m_1401cbef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1401cbef0()
{
}
}   // namespace f4m_1401cbef0

// @f4 0x1401cbf90
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401cbf90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1401cc2e0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1401cbf90(unsigned char* table)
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
                FUN_1401cc2e0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401cbf90
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
