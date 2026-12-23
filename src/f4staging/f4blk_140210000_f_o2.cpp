// src/f4staging/f4blk_140210000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14021f030
namespace f4m_14021f030 {
struct ChunkedQueue14024b590
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;

    unsigned int* AddEntry();
};

int FUN_140221570(ChunkedQueue14024b590* queue, const uint32_t* value, uint32_t* outValue);

uint32_t FUN_14021f030(ChunkedQueue14024b590* queue, const uint32_t* value)
{
    uint32_t outValue;
    uint32_t index = FUN_140221570(queue, value, &outValue);
    if (index == -1)
    {
        index = queue->unknown038;
        unsigned int* entry = queue->AddEntry();
        if (entry != NULL)
            *entry = *value;
    }
    return index;
}
}   // namespace f4m_14021f030

// @f4 0x14021f080
namespace f4m_14021f080 {
class TESObjectREFR;

template <unsigned int BITS, unsigned int MASK>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
    bool operator==(const BSUntypedPointerHandle& rhs) const { return m_handle == rhs.m_handle; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }

    uint32_t Find(const T& val) const {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == val) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& val) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            new (&(*this)[idx]) T(val);
        }
        return idx;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x14021f080
template <>
unsigned int AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>(
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& arArray,
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arValue) {
    uint32_t found = arArray.Find(arValue);
    if (found == 0xFFFFFFFFu) {
        found = arArray.Add(arValue);
    }
    return found;
}
}   // namespace f4m_14021f080

// @f4 0x14021f130
namespace f4m_14021f130 {
struct Entry {
    void* item;
    uint32_t count;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }

    void FUN_14021f130(void* item, uint32_t count);
};

void ScrapArray::FUN_14021f130(void* item, uint32_t count)
{
    if (!item || !count) {
        return;
    }

    for (Entry& e : *this) {
        if (e.item == item) {
            e.count += count;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != 0xffffffff) {
        Entry* slot = (Entry*)((uint8_t*)data + (uint64_t)index * sizeof(Entry));
        if (slot) {
            slot->item = item;
            slot->count = count;
        }
    }
}
}   // namespace f4m_14021f130

// @f4 0x14021f1f0
namespace f4m_14021f1f0 {
// addr: 0x14021f1f0
// src: reasoned from PC_PDB_2019 0x14021f1f0
// Workshop::AggregateItemAndCount<TESForm>(arArray, apItem, aCount)

class TESForm;
class BSScrapArrayAllocator;

struct Tuple_14021f1f0
{
    TESForm* first;     // 0x00
    uint32_t second;    // 0x08
};

struct ScrapArray_14021f1f0
{
    void* allocator;            // 0x00
    Tuple_14021f1f0* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

void FUN_14021f1f0(ScrapArray_14021f1f0& arArray, TESForm* apItem, uint32_t aCount)
{
    if (!apItem || !aCount)
        return;

    Tuple_14021f1f0* pIter = arArray.base.size == 0 ? 0 : arArray.data;
    Tuple_14021f1f0* pEnd = arArray.base.size == 0 ? 0 : arArray.data + arArray.base.size;
    for (; pIter != pEnd; ++pIter)
    {
        if (pIter->first == apItem)
        {
            pIter->second += aCount;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&arArray));
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.capacity, sizeof(Tuple_14021f1f0));
    if (index != 0xffffffff)
    {
        Tuple_14021f1f0* pEntry = &arArray.data[index];
        if (pEntry)
        {
            pEntry->first = apItem;
            pEntry->second = aCount;
        }
    }
}
}   // namespace f4m_14021f1f0

// @f4 0x14021f480
namespace f4m_14021f480 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14021f480: hash a 64-bit value with the supplied seed.
uint32_t FUN_14021f480(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14021f480

// @f4 0x14021f4a0
namespace f4m_14021f4a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_14021f4a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_14021f4a0

// @f4 0x14021f4c0
namespace f4m_14021f4c0 {
// FUN_14021f4c0: gives every item of an array of heap blocks back to the heap, then empties the array (its buffer goes
// back too when asked). The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BlockArray
{
    void FUN_14021f4c0(bool release);

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    void clear(bool release)
    {
        if (allocator.data)
        {
            if (release)
                allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BlockArray::FUN_14021f4c0(bool release)
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    clear(release);
}
}   // namespace f4m_14021f4c0

// @f4 0x14021f580
namespace f4m_14021f580 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_14023a900(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_14021f580(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_14023a900(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_14021f580

// @f4 0x14021f650
namespace f4m_14021f650 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct OwnedEntry {
    unsigned char pad[0x10];
    unsigned char member[8];
};
void FUN_1401f8940(OwnedEntry*) throw();
void FUN_1402385f0(void*) throw();

struct OwnedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

void FUN_14021f650(OwnedEntryArray* self, bool freeBlock)
{
    OwnedEntry** it = self->entries.size == 0 ? 0 : (OwnedEntry**)self->allocator.data;
    OwnedEntry** last = self->entries.size == 0 ? 0 : (OwnedEntry**)self->allocator.data + self->entries.size;
    for (; it != last; ++it) {
        OwnedEntry* entry = *it;
        if (entry) {
            FUN_1401f8940(entry);
            FUN_1402385f0(entry->member);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(entry, false);
        }
    }
    if (self->allocator.data) {
        if (freeBlock)
            self->allocator.Deallocate();
        self->entries.size = 0;
    }
}
}   // namespace f4m_14021f650

// @f4 0x14021f8e0
namespace f4m_14021f8e0 {
struct ScatterTableEntry14021f8e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry14021f8e0* next;
};

struct ScatterTable14021f8e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14021f8e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14021f8e0(ScatterTable14021f8e0* table, ScatterTableEntry14021f8e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14021f8e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14021f8e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14021f8e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14021f8e0

// @f4 0x14021f9b0
namespace f4m_14021f9b0 {
// Two-part key: equal when both halves are equal.  src: reasoned (compare from use)
struct ScatterTableKey14021f9b0
{
    uint32_t first;
    uint32_t second;
    bool operator==(const ScatterTableKey14021f9b0& other) const { return first == other.first && second == other.second; }
};

struct ScatterTableEntry14021f9b0
{
    ScatterTableKey14021f9b0 key;
    ScatterTableEntry14021f9b0* next;
};

struct ScatterTable14021f9b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14021f9b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14021f9b0(ScatterTable14021f9b0* table, ScatterTableEntry14021f9b0* entries, uint32_t hash, const ScatterTableKey14021f9b0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14021f9b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14021f9b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14021f9b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14021f9b0
