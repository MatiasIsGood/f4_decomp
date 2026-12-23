// src/f4staging/f4blk_140cf0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140cfa1a0
namespace f4m_140cfa1a0 {
// One entry of the hash map: key, value, chain link.
struct Entry140cfa1a0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140cfa1a0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140cfa1a0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140cfa1a0* sentinel;   // 10 (end of chain)

    Entry140cfa1a0* FUN_140cfa1a0(Entry140cfa1a0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140cfa1a0* ScatterTable140cfa1a0::FUN_140cfa1a0(Entry140cfa1a0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140cfa1a0* result = NULL;
    if (entries != NULL)
    {
        Entry140cfa1a0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cfa1a0

// @f4 0x140cfa200
namespace f4m_140cfa200 {
// One 24-byte slot of a scatter table: key, value, then the chain link.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;      // 0x08
    ScatterEntry* next;  // 0x10, null while the slot is free
};

// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;       // 0x04
    uint32_t freeCount;      // 0x08
    uint32_t freeIndex;      // 0x0c
    ScatterEntry* sentinel;  // 0x10, marks the end of a chain
};

// Walks the chain for hash looking for key; returns the entry or null.
ScatterEntry* FUN_140cfa200(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry* result = 0;
    if (entries)
    {
        ScatterEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cfa200

// @f4 0x140cfa260
namespace f4m_140cfa260 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141b41ed0(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_140cfa260(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141b41ed0(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_140cfa260

// @f4 0x140cfa300
namespace f4m_140cfa300 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b41ed0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_140cfa300(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141b41ed0(destination, &found->value);
    return result;
}
}   // namespace f4m_140cfa300

// @f4 0x140cfa400
namespace f4m_140cfa400 {
extern "C" void FUN_140cdad80(void* self);

struct FUN_140cfa400_Struct {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" void* FUN_140cfa400(FUN_140cfa400_Struct* self)
{
    if (self->unk18 == nullptr) {
        FUN_140cdad80(self);
    }
    return self->unk18;
}
}   // namespace f4m_140cfa400

// @f4 0x140cfa430
namespace f4m_140cfa430 {
// BSTScatterTableEntry<uint, BSFixedString>: one slot of the hash table.
struct UintBSFixedStringEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSFixedString: the counts of a hash table.
struct UintBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSFixedStringEntry* GetNewEntry(UintBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSFixedStringEntry* UintBSFixedStringEntryKernel::GetNewEntry(UintBSFixedStringEntry* entries)
{
    UintBSFixedStringEntry* entry = nullptr;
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
}   // namespace f4m_140cfa430

// @f4 0x140cfa490
namespace f4m_140cfa490 {
struct HashEntry_140cfa490
{
    uint64_t value;     // 00
    HashEntry_140cfa490* next;    // 08
};

struct HashTable_140cfa490
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cfa490* FUN_140cfa490(HashTable_140cfa490* table, HashEntry_140cfa490* entries)
{
    HashEntry_140cfa490* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cfa490* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cfa490

// @f4 0x140cfa4e0
namespace f4m_140cfa4e0 {
// BSTScatterTableEntry<unsigned___int64, BSFixedString>: one slot of the hash table.
struct UInt64BSFixedStringEntry {
    uint64_t key;
    void* value;
    UInt64BSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSFixedString: the counts of a hash table.
struct UInt64BSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSFixedStringEntry* GetNewEntry(UInt64BSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSFixedStringEntry* UInt64BSFixedStringEntryKernel::GetNewEntry(UInt64BSFixedStringEntry* entries)
{
    UInt64BSFixedStringEntry* entry = nullptr;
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
}   // namespace f4m_140cfa4e0

// @f4 0x140cfa560
namespace f4m_140cfa560 {
extern const char DAT_142d38020[];

struct PathHolder_140cfa560
{
    unsigned char unk00[0x120];
    char* cachedPath;          
};

void* FUN_140cf3350(uint64_t length);

void* FUN_140cfa560(PathHolder_140cfa560* holder)
{
    char* cached = holder->cachedPath;
    if (cached != 0)
        return cached;

    void* result = 0;
    if (holder->unk00[0] != 0)
    {
        char* separator = strpbrk((char*)holder->unk00, DAT_142d38020);
        if (separator != 0)
            result = FUN_140cf3350((uint64_t)(separator + 1));
    }
    return result;
}
}   // namespace f4m_140cfa560

// @f4 0x140cfa5b0
namespace f4m_140cfa5b0 {
void FUN_140cdad80(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cfa5b0(char* arg0, char* arg1, char* arg2)
{
    FUN_140cdad80(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x3C));
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x40));
    *reinterpret_cast<uint32_t*>(arg2) = value3;
}
}   // namespace f4m_140cfa5b0

// @f4 0x140cfa5f0
namespace f4m_140cfa5f0 {
// src: reasoned name
struct Object {
    char unknown000[0x10];
    void* result;

    void* FUN_140cfa5f0();
};

void FUN_140cdad80(Object* object);

// Updates the object, then returns its result.
void* Object::FUN_140cfa5f0()
{
    FUN_140cdad80(this);
    return result;
}
}   // namespace f4m_140cfa5f0

// @f4 0x140cfa620
namespace f4m_140cfa620 {
struct LazyIndex {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    int index;
};

void FUN_140cdad80(LazyIndex* self);

// FUN_140cfa620: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int FUN_140cfa620(LazyIndex* self)
{
    if (self->index == -1)
        FUN_140cdad80(self);
    return self->index;
}
}   // namespace f4m_140cfa620

// @f4 0x140cfa650
namespace f4m_140cfa650 {
struct SaveNameInfo_140cfa650
{
    char name[0x11c];          
    uint32_t cachedIndex;      
    uint8_t unk120[0x39];      
    uint8_t hasCachedIndex;    
};

int FUN_140cfa650(SaveNameInfo_140cfa650* info)
{
    if (info->hasCachedIndex)
        return info->cachedIndex;

    int index = 1;
    if (_strnicmp(info->name, "Autosave", 8) == 0)
        index = atoi(info->name + 8);
    else if (_strnicmp(info->name, "Save", 4) == 0)
        index = atoi(info->name + 4);

    return index;
}
}   // namespace f4m_140cfa650

// @f4 0x140cfa6e0
namespace f4m_140cfa6e0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140cfa6e0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140cfa6e0

// @f4 0x140cfa8b0
namespace f4m_140cfa8b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140cfa8b0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140cfa8b0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140cfa8b0

// @f4 0x140cfa950
namespace f4m_140cfa950 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140cfa950(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140cfa950

// @f4 0x140cfaa60
namespace f4m_140cfaa60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140cfaa60(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140cfaa60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140cfaa60

// @f4 0x140cfaaa0
namespace f4m_140cfaaa0 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cfaaa0(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_140cfaaa0

// @f4 0x140cfaae0
namespace f4m_140cfaae0 {
extern uint64_t DAT_145a73640;
extern __declspec(thread) uint64_t DAT_146a8c8e8;
void FUN_140cf7e00(uint64_t);

void FUN_140cfaae0(void)

{
  int64_t value1;
  value1 = DAT_145a73640;
  if (DAT_145a73640 != 0) {
    DAT_146a8c8e8 = 0
    ;
    FUN_140cf7e00((uint64_t)(value1 + 0x10));
    DAT_145a73640 = 0;
  }
  return;
}
}   // namespace f4m_140cfaae0

// @f4 0x140cfab30
namespace f4m_140cfab30 {
extern uint64_t DAT_145a73640;
extern __declspec(thread) uint64_t DAT_146a8c8e8;
void FUN_140cf7e00(uint64_t);

void FUN_140cfab30(void)

{
  int64_t value1;
  value1 = DAT_145a73640;
  if (DAT_145a73640 != 0) {
    DAT_146a8c8e8 = 0
    ;
    FUN_140cf7e00((uint64_t)(value1 + 0x10));
    DAT_145a73640 = 0;
  }
  return;
}
}   // namespace f4m_140cfab30

// @f4 0x140cfab80
namespace f4m_140cfab80 {
uint8_t FUN_140ced6f0(void* source, void* destination, uint32_t count, uint32_t mode, uint8_t primary, uint8_t secondary);

struct Object {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019;
    uint8_t unknown01a;
};

uint8_t FUN_140cfab80(Object* object)
{
    uint8_t result = FUN_140ced6f0(object->unknown000, object->unknown008, object->unknown010, object->unknown014, object->unknown018, object->unknown019);
    object->unknown01a = result;
    return result;
}
}   // namespace f4m_140cfab80

// @f4 0x140cfabc0
namespace f4m_140cfabc0 {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSaveLoadFileEntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSSaveLoadFileEntry*));
}
}   // namespace f4m_140cfabc0

// @f4 0x140cfabf0
namespace f4m_140cfabf0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140cfabf0 {
    void* slots[16];
    volatile long head;
    char pad1[0x7C];
    volatile long reclaim;
    char pad2[0x7C];
    volatile long tail;
};

void* RingQueuePop_140cfabf0(DshRing_140cfabf0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0xf);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0xf] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140cfabf0

// @f4 0x140cfaca0
namespace f4m_140cfaca0 {
// Does nothing (an empty override or callback).
void FUN_140cfaca0()
{
}
}   // namespace f4m_140cfaca0

// @f4 0x140cfacb0
namespace f4m_140cfacb0 {
// Does nothing (an empty override or callback).
void FUN_140cfacb0()
{
}
}   // namespace f4m_140cfacb0

// @f4 0x140cfacc0
namespace f4m_140cfacc0 {
// Does nothing (an empty override or callback).
void FUN_140cfacc0()
{
}
}   // namespace f4m_140cfacc0

// @f4 0x140cfacd0
namespace f4m_140cfacd0 {
// Does nothing (an empty override or callback).
void FUN_140cfacd0()
{
}
}   // namespace f4m_140cfacd0

// @f4 0x140cface0
namespace f4m_140cface0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cface0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140cface0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140cface0;
class Unknown140cface0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cface0 {
public:
    virtual ~UnknownSink140cface0();
    virtual int ProcessEvent(const UnknownEvent140cface0* event, Unknown140cface0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cface0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cface0*> sinks;
    BSTArray<UnknownSink140cface0*> pendingRegisters;
    BSTArray<UnknownSink140cface0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140cface0(const UnknownEvent140cface0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cface0::FUN_140cface0(const UnknownEvent140cface0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140cface0

// @f4 0x140cfafe0
namespace f4m_140cfafe0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cfafe0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140cfafe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140cfafe0;
class Unknown140cfafe0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cfafe0 {
public:
    virtual ~UnknownSink140cfafe0();
    virtual int ProcessEvent(const UnknownEvent140cfafe0* event, Unknown140cfafe0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cfafe0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cfafe0*> sinks;
    BSTArray<UnknownSink140cfafe0*> pendingRegisters;
    BSTArray<UnknownSink140cfafe0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140cfafe0(const UnknownEvent140cfafe0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cfafe0::FUN_140cfafe0(const UnknownEvent140cfafe0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140cfafe0
