// src/f4staging/f4blk_1416a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1416ab000
namespace f4m_1416ab000 {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingIterator
{
    BindingEntry* entry;

    BindingIterator(BindingEntry* position) : entry(position) {}
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    BindingIterator FUN_1416ab000(const BindingIterator& position);
};

void FUN_1416aaeb0(BindingArray* array, uint32_t index, uint32_t count);

BindingIterator BindingArray::FUN_1416ab000(const BindingIterator& position)
{
    const ptrdiff_t index = position.entry - entries;
    FUN_1416aaeb0(this, static_cast<uint32_t>(index), 1);

    if (count == 0)
        return BindingIterator(0);

    return BindingIterator(entries + static_cast<uint32_t>(index));
}
}   // namespace f4m_1416ab000

// @f4 0x1416ab090
namespace f4m_1416ab090 {
extern void FUN_1416ab120(void* self, uint32_t index, uint32_t count);

uint8_t** FUN_1416ab090(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    FUN_1416ab120(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_1416ab090

// @f4 0x1416ab120
namespace f4m_1416ab120 {
// The element destructor, called for each element that is removed.
void FUN_1416aa090(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void FUN_1416ab120(ArrayObject* self, uint32_t index, uint32_t count)
{
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;

    Element* item = static_cast<Element*>(self->alloc.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        FUN_1416aa090(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, index, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_1416ab120

// @f4 0x1416ab1d0
namespace f4m_1416ab1d0 {
// An element of 40 bytes.
struct Entry28
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
	uint64_t m_value18;
	uint64_t m_value20;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry28* a_entry) : m_entry(a_entry) {}

	Entry28* m_entry;
};

// A BSTArray of 40-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void FUN_1416ab260(uint32_t a_index, uint32_t a_count);
	EntryIterator FUN_1416ab1d0(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::FUN_1416ab1d0(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry28*)data);
	FUN_1416ab260(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry28*)data + index);
}
}   // namespace f4m_1416ab1d0

// @f4 0x1416ab260
namespace f4m_1416ab260 {
// The element destructor, called for each element that is removed.
void FUN_1416aa1b0(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void FUN_1416ab260(ArrayObject* self, uint32_t index, uint32_t count)
{
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;

    Element* item = static_cast<Element*>(self->alloc.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        FUN_1416aa1b0(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, index, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_1416ab260

// @f4 0x1416ab310
namespace f4m_1416ab310 {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool FUN_1416ab310(const void* const& source, const void* const& target);
};

void FUN_1416aaeb0(BindingArray* array, uint32_t index, uint32_t count);

bool BindingArray::FUN_1416ab310(const void* const& source, const void* const& target)
{
    bool removed = false;
    for (uint32_t index = 0; !removed && index < count; ++index)
    {
        BindingEntry& entry = entries[index];
        if (entry.target == target && entry.source == source)
        {
            FUN_1416aaeb0(this, index, 1);
            removed = true;
        }
    }
    return removed;
}
}   // namespace f4m_1416ab310

// @f4 0x1416ab390
namespace f4m_1416ab390 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1416ab390(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1416ab390(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1416ab390

// @f4 0x1416ab4c0
namespace f4m_1416ab4c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1416ab4c0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416ab4c0

// @f4 0x1416ab540
namespace f4m_1416ab540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* FUN_1416ac220(SingletonSource* source);

// Creates the global object on first use.
void FUN_1416ab540()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = FUN_1416ac220(&DAT_145b030c0);
}
}   // namespace f4m_1416ab540

// @f4 0x1416ab570
namespace f4m_1416ab570 {
extern char* DAT_145b02fb8;
extern char DAT_1416ad4e0;

void FUN_1416abad0(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global. Name unknown.
void FUN_1416ab570()
{
    if (DAT_145b02fb8) {
        FUN_1416abad0(DAT_145b02fb8 + 0x10, &DAT_1416ad4e0, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ab570

// @f4 0x1416ab5b0
namespace f4m_1416ab5b0 {
extern char DAT_145b02fb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416ab5b0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416ab5b0() const
{
    return &DAT_145b02fb0;
}
}   // namespace f4m_1416ab5b0

// @f4 0x1416ab5c0
namespace f4m_1416ab5c0 {
// Returns the string "Meshes\\AnimTextData\\AnimationStanceData".  src: STRING "Meshes\\AnimTextData\\AnimationStanceData"
const char* GetMeshesAnimTextDataAnimationStanceDataPath()
{
    return "Meshes\\AnimTextData\\AnimationStanceData";
}
}   // namespace f4m_1416ab5c0

// @f4 0x1416ab5d0
namespace f4m_1416ab5d0 {
struct Manager;

extern Manager* DAT_145b02fb8;

void FUN_1416ad0d0(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void FUN_1416ab5d0(void* first, void* second)
{
    FUN_1416ad0d0(DAT_145b02fb8, first, second);
}
}   // namespace f4m_1416ab5d0

// @f4 0x1416ab5f0
namespace f4m_1416ab5f0 {
struct FixedStringBuffer260_1416ab5f0 {
    char m_o00[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint32_t m_o114;
};

extern char DAT_142c4bb83;
extern uint8_t DAT_145b02fb0;
extern int FUN_140046b70(FixedStringBuffer260_1416ab5f0*, const char*, ...);
extern void FUN_141b456b0(const char*, const char*, FixedStringBuffer260_1416ab5f0*);
extern void* FUN_1414a73b0(void*, const char*, uint32_t, void*);

void* FUN_1416ab5f0(uint64_t* a1, void* a2) {
    FixedStringBuffer260_1416ab5f0 buf1;
    buf1.m_o108 = nullptr;
    buf1.m_o110 = 0;

    FixedStringBuffer260_1416ab5f0 buf2;
    buf2.m_o108 = nullptr;
    buf2.m_o110 = 0;

    FUN_140046b70(&buf1, "%llu.txt", *a1);
    const char* s1 = buf1.m_o108 ? buf1.m_o108 : &DAT_142c4bb83;
    FUN_141b456b0("Meshes\\AnimTextData\\AnimationStanceData", s1, &buf2);
    const char* s2 = buf2.m_o108 ? buf2.m_o108 : &DAT_142c4bb83;
    return FUN_1414a73b0(a2, s2, 0, &DAT_145b02fb0);
}
}   // namespace f4m_1416ab5f0

// @f4 0x1416ab6b0
namespace f4m_1416ab6b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1416ab6b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416ab6b0

// @f4 0x1416ab740
namespace f4m_1416ab740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416ab740(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416ab740

// @f4 0x1416ab790
namespace f4m_1416ab790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416ab790(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416ab790

// @f4 0x1416ab7f0
namespace f4m_1416ab7f0 {
struct RefObj_1416ab7f0 {
    virtual ~RefObj_1416ab7f0();
    volatile long refCount;
};

struct SmartPtr_1416ab7f0 {
    RefObj_1416ab7f0* ptr;

    __forceinline ~SmartPtr_1416ab7f0() {
        RefObj_1416ab7f0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }

    __forceinline SmartPtr_1416ab7f0& operator=(const SmartPtr_1416ab7f0& o) {
        RefObj_1416ab7f0* np = o.ptr;
        RefObj_1416ab7f0* old = ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct ScatterEntry_1416ab7f0 {
    uint64_t key;
    SmartPtr_1416ab7f0 value;
    ScatterEntry_1416ab7f0* next;

    __forceinline ~ScatterEntry_1416ab7f0() {
        next = 0;
    }
};

struct ExtractFunctor_1416ab7f0 {
    SmartPtr_1416ab7f0* outValue;
};

struct ScatterTable_1416ab7f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416ab7f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1416ab7f0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1416ab7f0* pred);
};

// src: PC_PDB_2019 0x1416ab7f0
bool ScatterTable_1416ab7f0::ConditionalRemoveAt(ScatterEntry_1416ab7f0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1416ab7f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1416ab7f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1416ab7f0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1416ab7f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1416ab7f0();
                    } else {
                        cur->~ScatterEntry_1416ab7f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1416ab7f0), next, sizeof(ScatterEntry_1416ab7f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1416ab7f0

// @f4 0x1416ab950
namespace f4m_1416ab950 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_1416ab950(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1416ab950

// @f4 0x1416ab9c0
namespace f4m_1416ab9c0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1416ab9c0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1416ab9c0(HashTableHeader_1416ab9c0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1416ab9c0

// @f4 0x1416aba30
namespace f4m_1416aba30 {
// FUN_1416aba30: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool FUN_1416aba30(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::FUN_1416aba30(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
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
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416aba30

// @f4 0x1416abad0
namespace f4m_1416abad0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_1416abad0
{
    RefCountedObject* object;
};

// One slot of a hash table with a plain key and a reference-counted value.
struct HashEntry
{
    uint64_t key;         // 00
    RefCountedPtr_1416abad0 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_1416abad0* value);

// Hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void FUN_1416abad0(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_1416abad0

// @f4 0x1416abbc0
namespace f4m_1416abbc0 {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void FUN_141b41e60(SlotEntry* entry);

void FUN_1416abbc0(SlotTable* table, SlotCallback callback, bool release)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    callback(entry, entry->field_8);
                    entry->payload = 0;
                    FUN_141b41e60(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (release) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace f4m_1416abbc0

// @f4 0x1416abc60
namespace f4m_1416abc60 {
struct RefObj_1416abc60 {
    virtual ~RefObj_1416abc60();
    volatile long refCount;
};

struct Ptr_1416abc60 {
    RefObj_1416abc60* ptr;

    __forceinline Ptr_1416abc60& operator=(const Ptr_1416abc60& other) {
        RefObj_1416abc60* old = ptr;
        RefObj_1416abc60* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_1416abc60(const Ptr_1416abc60& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1416abc60 {
    uint64_t key;
    Ptr_1416abc60 value;
    ScatterEntry_1416abc60* next;
    ScatterEntry_1416abc60(const uint64_t& newKey, const Ptr_1416abc60& newValue, ScatterEntry_1416abc60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1416abc60;
extern ScatterEntry_1416abc60* FUN_1416ad070(ScatterTable_1416abc60* table, ScatterEntry_1416abc60* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1416abc60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416abc60* sentinel;
    bool SetAt(ScatterEntry_1416abc60* entries, uint32_t hash, const uint64_t* key, const Ptr_1416abc60* value);
};

// src: PC_PDB_2019 0x1416abc60
bool ScatterTable_1416abc60::SetAt(ScatterEntry_1416abc60* entries, uint32_t hash, const uint64_t* key, const Ptr_1416abc60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1416abc60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1416abc60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1416abc60* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1416abc60* freeEntry = FUN_1416ad070(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1416abc60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1416abc60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1416abc60), entry, sizeof(ScatterEntry_1416abc60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1416abc60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1416abc60

// @f4 0x1416abe30
namespace f4m_1416abe30 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1416ad7e0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1416abc60(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1416abe30(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416abc60(table, table->entries, keyHash, key, value, extra)) {
        FUN_1416ad7e0(table);
    }
}
}   // namespace f4m_1416abe30

// @f4 0x1416abec0
namespace f4m_1416abec0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142dc0900[];
extern const void* const DAT_142dc0920[];

struct FixedString1416abec0 {
    const char* data;
};

struct FactoryManager1416abec0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1416abec0* FUN_1414ad010();
// Register a creator under a name.
void FUN_1414ae400(void* factories, const FixedString1416abec0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1416abec0 {
    const void* const* vftable;

    AutoRegisterCreator1416abec0* FUN_1416abec0(const FixedString1416abec0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1416abec0* AutoRegisterCreator1416abec0::FUN_1416abec0(const FixedString1416abec0& name)
{
    vftable = DAT_142dc0900;
    void* self = this;
    FUN_1414ae400(FUN_1414ad010()->factories, name, self);
    vftable = DAT_142dc0920;
    return this;
}
}   // namespace f4m_1416abec0

// @f4 0x1416abf10
namespace f4m_1416abf10 {
class AnimationStanceDataSingletonDBData;
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1414ae400(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1414ad010();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    FUN_1414ad010()->creators.FUN_1414ae400(key, creator);
}
}   // namespace f4m_1416abf10
