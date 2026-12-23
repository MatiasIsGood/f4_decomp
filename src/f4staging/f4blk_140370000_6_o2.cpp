// src/f4staging/f4blk_140370000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140376060
namespace f4m_140376060 {
struct RefObj_140376060 {
    virtual ~RefObj_140376060();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_140376060 {
    RefObj_140376060* ptr;

    __forceinline ~NiPtr_140376060() {
        RefObj_140376060* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_140376060 {
    uint32_t key;
    NiPtr_140376060 value;
    ScatterEntry_140376060* next;

    __forceinline ~ScatterEntry_140376060() {
        next = 0;
    }
};

struct AlwaysMatch_140376060 {};

struct ScatterTable_140376060 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140376060* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140376060* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140376060* pred);
};

// src: PC_PDB_2019 0x140376060
bool ScatterTable_140376060::ConditionalRemoveAt(ScatterEntry_140376060* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140376060* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140376060* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140376060* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140376060* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140376060();
                    } else {
                        cur->~ScatterEntry_140376060();
                        memcpy_s(cur, sizeof(ScatterEntry_140376060), next, sizeof(ScatterEntry_140376060));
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
}   // namespace f4m_140376060

// @f4 0x1403761b0
namespace f4m_1403761b0 {
// addr: 0x1403761b0
// src: public symbol name, PC_PDB_2019 0x1403761b0
// BSTArray<TESForm_1403761b0*>::ForEach with the functor that looks for a loaded owner cell
// holding the reference as a combined object

class TESObjectREFR_1403761b0;

class TESForm_1403761b0
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;                                   // 0x1a
};

class TESObjectCELL_1403761b0 : public TESForm_1403761b0
{
public:
    // IsCombinedObjectRef
    bool FUN_1403b34c0(const TESObjectREFR_1403761b0& arRef) const;
};

class TES_1403761b0
{
public:
    // IsCellLoaded
    bool FUN_1400f73a0(TESObjectCELL_1403761b0* apCell, bool abIgnoreBuffered);
    // IsCellInLoadedArea
    bool FUN_1400f72b0(TESObjectCELL_1403761b0* apCell, bool abCheckAttached);
};

extern TES_1403761b0* DAT_145aa4288;

enum ForEachResult_1403761b0
{
    kStop_1403761b0 = 0,
    kContinue_1403761b0 = 1
};

struct OwnerCellChecker_1403761b0
{
    const TESObjectREFR_1403761b0* pRef;                                  // 0x00
    bool bLoadedOwnerMissing;                                   // 0x08

    ForEachResult_1403761b0 operator()(TESForm_1403761b0* apForm)
    {
        bool bFound = false;
        if (apForm && apForm->ucFormType == 0x3f)
        {
            TESObjectCELL_1403761b0* pCell = static_cast<TESObjectCELL_1403761b0*>(apForm);
            if (DAT_145aa4288->FUN_1400f73a0(pCell, true) || DAT_145aa4288->FUN_1400f72b0(pCell, false))
            {
                bLoadedOwnerMissing = true;
                if (pCell->FUN_1403b34c0(*pRef))
                {
                    bFound = true;
                    bLoadedOwnerMissing = false;
                }
            }
        }
        return bFound ? kStop_1403761b0 : kContinue_1403761b0;
    }
};

struct FormArray_1403761b0
{
    TESForm_1403761b0** data;                                             // 0x00
    uint32_t capacity;                                          // 0x08
    uint32_t pad0c;
    uint32_t size;                                              // 0x10

    struct iterator_1403761b0
    {
        TESForm_1403761b0** p;
        TESForm_1403761b0*& operator*() const { return *p; }
        iterator_1403761b0& operator++() { ++p; return *this; }
        bool operator!=(TESForm_1403761b0** o) const { return p != o; }
    };
    iterator_1403761b0 begin() { iterator_1403761b0 r; r.p = size == 0 ? 0 : data; return r; }
    TESForm_1403761b0** end() { return size == 0 ? 0 : data + size; }

    ForEachResult_1403761b0 FUN_1403761b0(OwnerCellChecker_1403761b0& arFunctor);
};

ForEachResult_1403761b0 FormArray_1403761b0::FUN_1403761b0(OwnerCellChecker_1403761b0& arFunctor)
{
    iterator_1403761b0 it = begin();
    TESForm_1403761b0** itEnd = end();
    ForEachResult_1403761b0 eResult = kContinue_1403761b0;
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1403761b0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1403761b0

// @f4 0x1403762b0
namespace f4m_1403762b0 {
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

namespace BGSLargeRefData {
// The large-reference data of one cell.  src: modding community (Buffout 4 PDB, name)
struct REF_CELL_DATA;
}

// Removes overlapping large-reference data.  src: modding community (Buffout 4 PDB, name)
struct OverlapRefDataRemoverFunc {
    // OverlapRefDataRemoverFunc::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140377540(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* data);

    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* data)
    {
        return FUN_140377540(data);
    }
};

namespace BSContainer {
// Calls a functor with the key of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachKeyFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(key); }

    F& functor;
};

// Calls a functor with the value of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachValueFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(value); }

    F& functor;
};
}

// A hash table: cell ids to large reference data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class LargeRefTable {
public:
    struct Entry {
        uint32_t key;
        BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachValueFunctor<uint,BSTArray<BGSLargeRefData::REF_CELL_DATA,  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1403762b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void LargeRefTable::FUN_1403762b0<BSContainer::ForEachValueFunctor<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, OverlapRefDataRemoverFunc>>(BSContainer::ForEachValueFunctor<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, OverlapRefDataRemoverFunc>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403762b0

// @f4 0x140376350
namespace f4m_140376350 {
extern BSSpinLock DAT_1458d06f8;

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct GlobalLock_140376350
{
    GlobalLock_140376350() throw() { FUN_1400244d0(&DAT_1458d06f8, 0); }
    ~GlobalLock_140376350() throw()
    {
        uint32_t expected = DAT_1458d06f8.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            DAT_1458d06f8.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_1458d06f8.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_1458d06f8.lockCount);
        }
    }
};

struct Inner_140376350
{
    void FUN_1403761b0(void* arg) throw();
};

struct Owner_140376350
{
    char pad00[0x18];
    Inner_140376350 inner;      // 0x18

    void FUN_140376350(void* arg);
};

void Owner_140376350::FUN_140376350(void* arg)
{
    GlobalLock_140376350 guard;
    inner.FUN_1403761b0(arg);
}
}   // namespace f4m_140376350

// @f4 0x1403763c0
namespace f4m_1403763c0 {
// Calls a functor on every value of a hash map until it asks to stop.

template <class T, class Allocator>
class BSTArray;

class BGSLargeRefData {
public:
    struct REF_CELL_DATA;
};

namespace BSContainer {
// What a visitor returns: keep walking or stop.  src: reasoned name
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Removes the overlapping large-reference data held in one array.  src: modding community
class OverlapRefDataRemoverFunc {
public:
    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* cells);
};

// The scatter table policy of BSTHashMap.  src: modding community
struct BSTDefaultScatterTable;

// A hash map stored as a scatter table; a slot is free while its `next` is null.  src: modding community
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    // Walks the used slots of the table.
    struct Iterator {
        Iterator(Entry* first, uint32_t count) : current(0), end(0)
        {
            if (first) {
                current = first;
                end = first + count;
                SkipFree();
            }
        }

        bool OnFreeSlot() const { return current < end && !current->next; }
        void SkipFree()
        {
            while (OnFreeSlot()) {
                ++current;
            }
        }
        Iterator& operator++()
        {
            do {
                ++current;
            } while (OnFreeSlot());
            return *this;
        }

        Entry* current;
        Entry* end;
    };

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const { return entries ? entries + capacity : 0; }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    uint64_t sentinel;
    uint64_t allocator;
    Entry* entries;
};

namespace BSContainer {
// src: PC_PDB_2019 0x1403763c0
template <class Key, class Value, class Table, class Func>
void ForEachValue(const BSTHashMap<Key, Value, Table>& map, Func& func)
{
    typename BSTHashMap<Key, Value, Table>::Iterator it = map.begin();
    typename BSTHashMap<Key, Value, Table>::Entry* last = map.end();
    ForEachResult result = kContinue;
    for (; it.current != last && result == kContinue; ++it) {
        result = func(it.current->value);
    }
}

template void ForEachValue<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable, OverlapRefDataRemoverFunc>(
    const BSTHashMap<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable>& map,
    OverlapRefDataRemoverFunc& func);
}
}   // namespace f4m_1403763c0

// @f4 0x140376460
namespace f4m_140376460 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140376460(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140376460

// @f4 0x1403764d0
namespace f4m_1403764d0 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool FUN_1403764d0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_1403764d0

// @f4 0x140376570
namespace f4m_140376570 {
struct Node {
    uint8_t unknown0[8];
    void* f8;
    void* f10;
};

struct Cont {
    uint8_t unknown0[4];
    int count;
    int f8;
    int fC;
    uint8_t unknown10[0x10];
    Node* list;
};

struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);

// Invokes the callback on each active node, optionally returns the list to the cache, and syncs the counts.
void FUN_140376570(Cont* cont, void (*cb)(Node*, void*), bool releaseFlag)
{
    Node* node = cont->list;
    if (node) {
        int i = cont->count;
        if (i != 0) {
            do {
                --i;
                if (node->f10) {
                    cb(node, &node->f8);
                    node->f10 = 0;
                }
                ++node;
            } while (i != 0);
        }
        if (releaseFlag) {
            Node* head = cont->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, head, 0);
            cont->count = 0;
            cont->list = 0;
        }
    } else {
        cont->count = 0;
    }
    int c = cont->count;
    cont->f8 = c;
    cont->fC = c;
}
}   // namespace f4m_140376570

// @f4 0x140376630
namespace f4m_140376630 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class RefTarget_140376630
{
public:
	virtual ~RefTarget_140376630() throw();
	char pad08[0x30 - 8];
	volatile long refCount;        // 0x30
};

struct Entry_140376630
{
	void* key;                     // 0x00
	RefTarget_140376630* value;    // 0x08
	void* next;                    // 0x10: null when the slot is empty
};

struct Table_140376630
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry_140376630* entries;      // 0x20

	void FUN_140376630(void (*destroyKey)(Entry_140376630*, RefTarget_140376630**), bool freeStorage);
};

void Table_140376630::FUN_140376630(void (*destroyKey)(Entry_140376630*, RefTarget_140376630**), bool freeStorage)
{
	Entry_140376630* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					destroyKey(entry, &entry->value);
					RefTarget_140376630* v = entry->value;
					entry->next = 0;
					if (v && AtomicDecrement(&v->refCount) == 0)
						delete v;
				}
				++entry;
			} while (n);
		}
		if (freeStorage)
		{
			Entry_140376630* storage = entries;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			((MemoryManager*)&DAT_1438cc980)->Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace f4m_140376630

// @f4 0x140376710
namespace f4m_140376710 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void FUN_140376710(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        FUN_141b10fc0(&holder->base);
                        FUN_141b11250(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140376710

// @f4 0x140376830
namespace f4m_140376830 {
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
};

extern HashEntry* FUN_140377e20(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140376830(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140377e20(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140376830

// @f4 0x1403769a0
namespace f4m_1403769a0 {
struct RefObj_1403769a0 {
    virtual ~RefObj_1403769a0();
    uint64_t unk08[5];
    volatile long refCount;
};

struct Ptr_1403769a0 {
    RefObj_1403769a0* ptr;

    __forceinline Ptr_1403769a0& operator=(const Ptr_1403769a0& other) {
        RefObj_1403769a0* old = ptr;
        RefObj_1403769a0* p = other.ptr;
        if (old != p) {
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

    Ptr_1403769a0(const Ptr_1403769a0& other) : ptr(other.ptr) {
        RefObj_1403769a0* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_1403769a0 {
    uint32_t key;
    Ptr_1403769a0 value;
    ScatterEntry_1403769a0* next;
    ScatterEntry_1403769a0(const uint32_t& newKey, const Ptr_1403769a0& newValue, ScatterEntry_1403769a0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403769a0;
extern ScatterEntry_1403769a0* FUN_140377e80(ScatterTable_1403769a0* table, ScatterEntry_1403769a0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403769a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403769a0* sentinel;
    bool SetAt(ScatterEntry_1403769a0* entries, uint32_t hash, const uint32_t* key, const Ptr_1403769a0* value);
};

// src: PC_PDB_2019 0x1403769a0
bool ScatterTable_1403769a0::SetAt(ScatterEntry_1403769a0* entries, uint32_t hash, const uint32_t* key, const Ptr_1403769a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403769a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403769a0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403769a0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403769a0* freeEntry = FUN_140377e80(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1403769a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403769a0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403769a0), entry, sizeof(ScatterEntry_1403769a0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403769a0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403769a0

// @f4 0x140376b70
namespace f4m_140376b70 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140376830(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1403782a0(Object* object);

// Retries an operation until it succeeds.
void FUN_140376b70(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140376830(object, object->field_20, value, id, arg, extra))
        FUN_1403782a0(object);
}
}   // namespace f4m_140376b70

// @f4 0x140376c00
namespace f4m_140376c00 {
struct Entry;
struct FormReference;

struct FormTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1403769a0(FormTable* table, Entry* entries, uint32_t hash, const uint32_t& key,
                   const FormReference& value, void* insertionResult);
void FUN_1403783b0(FormTable* table);

inline uint32_t HashFormKey(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140376c00(FormTable* table, const uint32_t& key,
                   const FormReference& value, void* insertionResult)
{
    const uint32_t hash = HashFormKey(key);
    while (!FUN_1403769a0(table, table->entries, hash, key, value, insertionResult))
        FUN_1403783b0(table);
}
}   // namespace f4m_140376c00

// @f4 0x140376c90
namespace f4m_140376c90 {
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
PointerEntryArray* FUN_140376c90(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140376c90

// @f4 0x140376cf0
namespace f4m_140376cf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140376cf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140376cf0

// @f4 0x140376d10
namespace f4m_140376d10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140376d10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140376d10

// @f4 0x140376fe0
namespace f4m_140376fe0 {
class TESObjectCELL;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_NORMAL = 2
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY priority, bool flag);
    virtual void Run();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct PromoteArray
{
    PromoteArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad14;
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESObjectCELL* apOwner)
        : IOTask(IO_TASK_PRIORITY_NORMAL, true)
        , references()
        , largeReferences()
        , owner(apOwner)
    {
    }

    virtual void Run();

    PromoteArray references;
    PromoteArray largeReferences;
    TESObjectCELL* owner;
};

class QueuedPromoteLargeReferencesTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteLargeReferencesTask(TESObjectCELL* apOwner);
    virtual void Run();
};

// src: PC_PDB_2019 0x140376fe0
QueuedPromoteLargeReferencesTask::QueuedPromoteLargeReferencesTask(TESObjectCELL* apOwner)
    : QueuedPromoteReferencesTask(apOwner)
{
}
}   // namespace f4m_140376fe0
