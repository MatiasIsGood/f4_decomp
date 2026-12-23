// src/f4staging/f4blk_140370000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14037b050
namespace f4m_14037b050 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14037b050(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14037b050

// @f4 0x14037b070
namespace f4m_14037b070 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14037b070(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14037b070

// @f4 0x14037b250
namespace f4m_14037b250 {
// src: PC_PDB_2019 0x14037b250

struct BGSObjectInstance {
	void* pObject;
	void* spInstanceData;
};

namespace FindObjectIterator {
	struct ObjectData {
		unsigned int hRef;
		unsigned int unk04;
		BGSObjectInstance Object;
		float fDistanceSquared;
		unsigned int unk1c;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};


namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct ObjectDistanceFunctor {
	int operator()(const FindObjectIterator::ObjectData& arLeft, const FindObjectIterator::ObjectData& arRight) const
	{
		if (arLeft.fDistanceSquared > arRight.fDistanceSquared)
			return 1;
		return arLeft.fDistanceSquared < arRight.fDistanceSquared ? -1 : 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<FindObjectIterator::ObjectData, ObjectDistanceFunctor, BSScrapArrayAllocator>(BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>&, const ObjectDistanceFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14037b250

// @f4 0x14037b430
namespace f4m_14037b430 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_14037b250(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_14037b430(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_14037b250(sorter, data, low, high);
            if (pivot != 0)
                FUN_14037b430(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14037b430

// @f4 0x14037b4c0
namespace f4m_14037b4c0 {
struct ScatterTableEntry14037b4c0
{
    uint32_t key;
    ScatterTableEntry14037b4c0* next;
};

struct ScatterTable14037b4c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14037b4c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14037b4c0(ScatterTable14037b4c0* table, ScatterTableEntry14037b4c0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14037b4c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14037b4c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14037b4c0* next = entry->next;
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
}   // namespace f4m_14037b4c0

// @f4 0x14037b630
namespace f4m_14037b630 {
void FUN_141b10930(void*);
void FUN_14037b900(void*, void*);
void FUN_141b10bf0(void*);

void FUN_14037b630(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_14037b900((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_14037b630

// @f4 0x14037b680
namespace f4m_14037b680 {
void FUN_141b10930(void*);
void FUN_14037b9b0(void*, void*);
void FUN_141b10bf0(void*);

void FUN_14037b680(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_14037b9b0((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_14037b680

// @f4 0x14037b6d0
namespace f4m_14037b6d0 {
void FUN_141b10930(void*);
void FUN_14037ba60(void*, void*);
void FUN_141b10bf0(void*);

void FUN_14037b6d0(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_14037ba60((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_14037b6d0

// @f4 0x14037b710
namespace f4m_14037b710 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

struct FindObjectIterator;
struct FindObjectStackVisitor;

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::CanBePickedUp  // src: modding community (Buffout 4 PDB)
    bool FUN_1401a63e0();
    // BGSInventoryItem::ForEachStack<lambda>  // src: modding community (Buffout 4 PDB)
    void FUN_14037bba0(FindObjectStackVisitor& visitor);

    TESBoundObject* object;
    void* stacks;
};

// The lambda that FindObjectIterator gives to ForEachStack.  src: reasoned (its captures)
struct FindObjectStackVisitor {
    bool& found;
    FindObjectIterator& iterator;
    BGSInventoryItem& item;
};

// Finds items that are one object, or one form type.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindObjectIterator {
    bool Matches(TESBoundObject* itemObject) const
    {
        return object ? itemObject == object : itemObject->formType == formType;
    }

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (item.FUN_1401a63e0() && Matches(item.object)) {
            {
                bool found = false;
                FindObjectStackVisitor visitor = { found, *this, item };
                item.FUN_14037bba0(visitor);
            }
        }
        return BSContainer::kContinue;
    }

    uint32_t formType;
    TESBoundObject* object;  // src: reasoned (+0x8)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindObjectIterator>(FindObjectIterator& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14037b710

// @f4 0x14037b7c0
namespace f4m_14037b7c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14037b7c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14037b7c0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14037b7c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14037b7c0 {
    explicit ReadLockGuard14037b7c0(ReadWriteLock14037b7c0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14037b7c0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14037b7c0* lock;
};

struct Collection14037b7c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14037b7c0 lock;  // 78

    void FUN_14037b7c0(void* argument);
};
// Work on the items with `argument`.
void FUN_14037b710(void* items, void* argument) throw();

// Run FUN_14037b710 on the items under the read lock.
void Collection14037b7c0::FUN_14037b7c0(void* argument)
{
    ReadLockGuard14037b7c0 guard(&lock);
    FUN_14037b710(items, argument);
}
}   // namespace f4m_14037b7c0

// @f4 0x14037b810
namespace f4m_14037b810 {
extern "C" bool FUN_1401a63e0(void*);
extern "C" void FUN_14037bba0(void*, void*);

struct Item
{
    int value;
    void* ptr;
};

struct ItemList
{
    char pad00[0x08];
    Item** items;
    unsigned int count;
};

struct Out
{
    void** slot;
    void* other;
};

struct CallArg
{
    void* p0;
    void* other;
    void* item;
};

extern "C" unsigned int FUN_14037b810(ItemList* list, Out* out)
{
    unsigned int i = 0;
    ItemList* p = list;
    unsigned int next = i + 1;
    if (p->count > i)
    {
    do
    {
        Item* item = p->items[i];
        if (!item)
            continue;
        int value = item->value;
        void** slot = out->slot;
        *slot = item->ptr;
        void* second = slot[1];
        if (second)
        {
            unsigned int v = (unsigned int)value;
            if (v < next)
                v = next;
            *(unsigned int*)((char*)second + 0x20) = v;
        }
        void* inv = (void*)out->slot;
        void* other = out->other;
        if (!FUN_1401a63e0(inv))
            continue;
        void* cmp = *(void**)((char*)other + 8);
        void* key = *(void**)inv;
        if (!((signed char)(cmp ? key == cmp : *(unsigned char*)((char*)key + 0x1a) == *(unsigned int*)other)))
            continue;
        char flag = 0;
        CallArg arg = { &flag, other, inv };
        FUN_14037bba0(inv, &arg);
    } while (++i < p->count);
    return next;
    }
    return 1;
}
}   // namespace f4m_14037b810

// @f4 0x14037b900
namespace f4m_14037b900 {
struct HandleVisitor;
int FUN_14037c5c0(HandleVisitor* visitor, uint32_t key, const uint32_t& value);

// One slot of a hash table: key, value and the chain link (null when the slot is empty).
struct HandleEntry
{
    uint32_t key;
    uint32_t value;
    HandleEntry* next;
};

// A hash table whose slots live in one heap block.
struct HandleTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HandleEntry* sentinel;
    uint64_t unk18;
    HandleEntry* entries;

    void FUN_14037b900(HandleVisitor* visitor);
};

// Passes every used slot to the visitor until it returns something other than 1 (continue).
void HandleTable::FUN_14037b900(HandleVisitor* visitor)
{
    HandleEntry* entry = 0;
    HandleEntry* last = 0;
    if (entries)
    {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last)
        {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    HandleEntry* end = 0;
    if (entries)
        end = entries + capacity;

    int result = 1;
    while (entry != end && result == 1)
    {
        uint32_t value = entry->value;
        result = FUN_14037c5c0(visitor, entry->key, value);
        do
            ++entry;
        while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14037b900

// @f4 0x14037b9b0
namespace f4m_14037b9b0 {
struct Entry { uint32_t key; uint32_t value; void* link; };
struct Holder { uint32_t unk00; uint32_t count; uint32_t unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; uint32_t unk1C; Entry* entries; };
int FUN_14037c720(void* context, uint32_t key, uint32_t* value);

static inline bool notValid(Entry* p, Entry* end) {
    return p < end && p->link == nullptr;
}

void FUN_14037b9b0(Holder* holder, void* context) {
    Entry* table = holder->entries;
    Entry* it = nullptr;
    Entry* limit = nullptr;
    if (table != nullptr) {
        limit = table + holder->count;
        it = table;
        while (notValid(it, limit))
            ++it;
    }
    Entry* finish = nullptr;
    if (table != nullptr)
        finish = table + holder->count;

    int result = 1;
    while (it != finish) {
        if (result != 1) break;
        uint32_t value = it->value;
        uint32_t key = it->key;
        result = FUN_14037c720(context, key, &value);
        do { ++it; } while (it < limit && it->link == nullptr);
    }
}
}   // namespace f4m_14037b9b0

// @f4 0x14037ba60
namespace f4m_14037ba60 {
// FUN_14037ba60: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (FUN_14037abb0), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t FUN_14037abb0(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void FUN_14037ba60(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::FUN_14037ba60(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.FUN_14037abb0(it.entry->key, it.entry->value);
}
}   // namespace f4m_14037ba60

// @f4 0x14037bba0
namespace f4m_14037bba0 {
struct Holder_14037bba0 {
    void* a;
    void* b;
};

struct Param_14037bba0 {
    uint32_t value;
};

struct Item_14037bba0 {
    char pad[0x18];
    void* field18;
};

struct Node_14037bba0 {
    Item_14037bba0* item;   // 0x00 (unused here)
    Node_14037bba0* next;
};

void* FUN_14008a430(void* field) throw();
Holder_14037bba0* FUN_1402f7b50(Holder_14037bba0* out, void* target, void* arg) throw();
void FUN_14037b140(void* self, const Param_14037bba0& p, Holder_14037bba0* h, float f) throw();

struct Source_14037bba0 {
    char pad[0x14];
    uint32_t value14;
    float value18;
    char pad2[0x20 - 0x1c];
    char sub20[1];
};

struct Context_14037bba0 {
    char* flag;
    Source_14037bba0* source;
    void** target;
};

struct List_14037bba0 {
    char pad[8];
    struct Entry {
        char pad[0x10];
        Entry* next;
        void* field18;
    }* head;
};


int FUN_14037bba0(List_14037bba0* list, Context_14037bba0* ctx) {
    List_14037bba0::Entry* e = list->head;
    bool done = false;
    while (!done) {
        if (!e) {
            done = true;
        } else {
            void* found = FUN_14008a430(e->field18);
            if (found || !*ctx->flag) {
                Source_14037bba0* src = ctx->source;
                void* tv = *ctx->target;
                Holder_14037bba0 holder;
                Param_14037bba0 p;
                p.value = src->value14;
                Holder_14037bba0* h = FUN_1402f7b50(&holder, tv, found);
                FUN_14037b140(ctx->source->sub20, p, h, src->value18);
            }
            char* flag = ctx->flag;
            *flag = (!*flag && found) ? 0 : 1;
            e = e->next;
        }
    }
    return 1;
}
}   // namespace f4m_14037bba0

// @f4 0x14037bc60
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14037bc60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14037bc60(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14037bc60
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14037bd20
namespace f4m_14037bd20 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_14037b250(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_14037b430(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_14037bd20(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_14037b250(list, context, 0, last);
            if (pivot != 0)
                FUN_14037b430(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_14037b430(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14037bd20

// @f4 0x14037bf10
namespace f4m_14037bf10 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14037bda0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14037ceb0(Object* object);

// Retries an operation until it succeeds.
void FUN_14037bf10(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14037bda0(object, object->field_20, value, id, arg, extra))
        FUN_14037ceb0(object);
}
}   // namespace f4m_14037bf10

// @f4 0x14037bfb0
namespace f4m_14037bfb0 {
class LoadedReferenceMap;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<LoadedReferenceMap*>: a BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>.
class LoadedReferenceMapPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    LoadedReferenceMapPtrScrapArray* FUN_14037bfb0(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
LoadedReferenceMapPtrScrapArray* LoadedReferenceMapPtrScrapArray::FUN_14037bfb0(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(LoadedReferenceMap*));
    return this;
}
}   // namespace f4m_14037bfb0
