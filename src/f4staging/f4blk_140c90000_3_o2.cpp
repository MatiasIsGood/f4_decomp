// src/f4staging/f4blk_140c90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"

// @f4 0x140c93210
namespace f4m_140c93210 {
struct ScatterTableEntry140c93210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c93210* next;
};

struct ScatterTable140c93210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c93210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c93210(ScatterTable140c93210* table, ScatterTableEntry140c93210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c93210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c93210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c93210* next = entry->next;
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
}   // namespace f4m_140c93210

// @f4 0x140c932e0
namespace f4m_140c932e0 {
struct ScatterTableEntry140c932e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c932e0* next;
};

struct ScatterTable140c932e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c932e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c932e0(ScatterTable140c932e0* table, ScatterTableEntry140c932e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c932e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c932e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c932e0* next = entry->next;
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
}   // namespace f4m_140c932e0

// @f4 0x140c933b0
namespace f4m_140c933b0 {
struct ScatterTableEntry140c933b0
{
    uint32_t key;
    ScatterTableEntry140c933b0* next;
};

struct ScatterTable140c933b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c933b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c933b0(ScatterTable140c933b0* table, ScatterTableEntry140c933b0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c933b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c933b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c933b0* next = entry->next;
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
}   // namespace f4m_140c933b0

// @f4 0x140c93470
namespace f4m_140c93470 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_140c99a70(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_140c93470(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_140c99a70(entry, 0);
                    } else {
                        FUN_140c99a70(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93470

// @f4 0x140c93560
namespace f4m_140c93560 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_140c98790(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_140c93560(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_140c98790(entry);
                    } else {
                        FUN_140c98790(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93560

// @f4 0x140c93650
namespace f4m_140c93650 {
struct ScatterTableEntry140c93650
{
    uint32_t key;
    ScatterTableEntry140c93650* next;
};

struct ScatterTable140c93650
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c93650* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c93650(ScatterTable140c93650* table, ScatterTableEntry140c93650* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c93650* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c93650* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c93650* next = entry->next;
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
}   // namespace f4m_140c93650

// @f4 0x140c93710
namespace f4m_140c93710 {
class TESObjectREFR;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 0x140c98f90
namespace TESAudio
{
namespace
{
class RepeaterData
{
public:
    long refCount; // src: reasoned from the intrusive reference increment
};
}
}

template <>
class BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    BSTSmartPointer(TESAudio::RepeaterData* repeater) : pPtr(repeater)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    TESAudio::RepeaterData* Get() const { return pPtr; }

    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    TESAudio::RepeaterData* pPtr; // src: shared smart pointer layout
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RepeaterHandle;
typedef BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount> RepeaterPtr;

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 0x140c98790
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry();

    Key GetKey() const { return key; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

typedef BSTScatterTableEntry<RepeaterHandle, RepeaterPtr, BSTScatterTableDefaultKVStorage> RepeaterEntry;

// src: reasoned from the callback's loop continuation test
enum ConditionalRemoveResult
{
    kStop = 0,
    kContinue = 1
};

struct RepeaterPredicate // src: reasoned name for the removal predicate
{
    ConditionalRemoveResult FUN_140c929c0(const RepeaterHandle& handle,
        RepeaterPtr repeater, bool& shouldDelete) const;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned from the iterator's current position and table boundary
struct RepeaterIterator
{
    RepeaterEntry* entry;
    const RepeaterEntry* const end;

    // Q14: Share the occupancy test between the initial scan and the scan after removal.
    static bool IsUnoccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        return entry < end && !entry->next;
    }

    static RepeaterEntry* FindOccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        while (IsUnoccupied(entry, end))
            ++entry;
        return entry;
    }

    void SkipEmpty()
    {
        entry = FindOccupied(entry, end);
    }

    void Advance()
    {
        do
            ++entry;
        while (entry < end && !entry->next);
    }

    RepeaterEntry& operator*() const { return *entry; }
};

// src: PC_PDB_2019 0x140c93710, with field names reasoned from their uses
class RepeaterTable
{
public:
    void FUN_140c93710(const RepeaterPredicate& aFunctor);

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchPosition;
    RepeaterEntry* sentinel;
    size_t allocatorData;
    RepeaterEntry* pTable;
};

// src: PC_PDB_2019 0x140c93710
void RepeaterTable::FUN_140c93710(const RepeaterPredicate& aFunctor)
{
    RepeaterEntry* first = 0;
    RepeaterEntry* tableEnd = 0;
    if (pTable)
    {
        first = pTable;
        tableEnd = pTable + capacity;
        first = RepeaterIterator::FindOccupied(first, tableEnd);
    }
    RepeaterIterator curr = { first, tableEnd };

    RepeaterEntry* end = pTable ? pTable + capacity : 0;
    ConditionalRemoveResult result = kContinue;
    while (curr.entry != end && result == kContinue)
    {
        TESAudio::RepeaterData* repeater = curr.entry->value.Get();
        RepeaterPtr& currentValue = curr.entry->value;
        bool bshouldDelete = false;
        result = aFunctor.FUN_140c929c0(curr.entry->GetKey(), repeater, bshouldDelete);
        if (bshouldDelete)
        {
            RepeaterEntry*& entry = curr.entry;
            RepeaterEntry* next = entry->next;
            if (next)
            {
                if (next == sentinel)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, entry->key.iBits, 0);
                    RepeaterEntry* head = pTable + (hash & (capacity - 1));
                    if (head != entry)
                    {
                        while (head->next != entry)
                            head = head->next;
                        head->next = sentinel;
                    }
                    next = entry;
                    ++entry;
                }
                else
                {
                    entry->key = next->key;
                    currentValue = next->value;
                    entry->next = next->next;
                    if (next < entry)
                        ++entry;
                }
                next->~BSTScatterTableEntry();
                ++freeCount;
            }
            curr.SkipEmpty();
        }
        else
        {
            curr.Advance();
        }
    }
}
}   // namespace f4m_140c93710

// @f4 0x140c93a00
namespace f4m_140c93a00 {
struct Node
{
    uint8_t unknown000[0x14];
    uint32_t value;
};

struct Entry
{
    Node* node;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int FUN_140c93a00(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->node->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140c93a00

// @f4 0x140c93a60
namespace f4m_140c93a60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c93a60(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c93a60

// @f4 0x140c93ab0
namespace f4m_140c93ab0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c93ab0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c93ab0

// @f4 0x140c93b00
namespace f4m_140c93b00 {
uint32_t FUN_140c93b00(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140c93b00

// @f4 0x140c93b70
namespace f4m_140c93b70 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short DAT_145a6b440;
extern unsigned short DAT_145a6b4a8;
extern unsigned short DAT_145a6b510;
extern unsigned short DAT_145a6b578;
extern unsigned short DAT_145a6b5e0;
extern unsigned short DAT_145a6b648;
extern unsigned short DAT_145a6b6b0;
extern unsigned short DAT_145a6b718;
extern unsigned short DAT_145a6b780;
extern unsigned short DAT_145a6b7e8;
extern unsigned short DAT_145a6b850;
extern unsigned short DAT_145a6b8b8;
extern unsigned short DAT_145a6b920;
extern unsigned short DAT_145a6b988;
extern unsigned short DAT_145a6b9f0;
extern unsigned short DAT_145a6ba58;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult FUN_140c92410(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, DAT_145a6b440);
        RaiseTo(apClosure->pCountB, DAT_145a6b4a8);
        RaiseTo(apClosure->pCountC, DAT_145a6b510);
        RaiseTo(apClosure->pCountD, DAT_145a6b578);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, DAT_145a6b5e0);
        RaiseTo(apClosure->pCountB, DAT_145a6b648);
        RaiseTo(apClosure->pCountC, DAT_145a6b6b0);
        RaiseTo(apClosure->pCountD, DAT_145a6b718);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, DAT_145a6b920);
        RaiseTo(apClosure->pCountB, DAT_145a6b988);
        RaiseTo(apClosure->pCountC, DAT_145a6b9f0);
        RaiseTo(apClosure->pCountD, DAT_145a6ba58);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, DAT_145a6b780);
        RaiseTo(apClosure->pCountB, DAT_145a6b7e8);
        RaiseTo(apClosure->pCountC, DAT_145a6b850);
        RaiseTo(apClosure->pCountD, DAT_145a6b8b8);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return FUN_140c92410(this, aeType);
}

// BSTSetBase<...CategoryDuckingType...>::ForEach<lambda>: calls the lambda on every ducking type in the set (the
// lambda's type name cannot be spelled, so the function keeps its placeholder name).
// src: PC_PDB_2019 0x140c93b70
void FUN_140c93b70(const DuckingTypeSet* apSet, const RaiseToMinimums& arFunctor)
{
    apSet->kTable.ForEach(arFunctor);
}
}   // namespace f4m_140c93b70

// @f4 0x140c93c00
namespace f4m_140c93c00 {
void FUN_140c94340(void* self, void** value);

void FUN_140c93c00(void* self, void* value)
{
    void* saved = value;
    FUN_140c94340((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140c93c00

// @f4 0x140c93c30
namespace f4m_140c93c30 {
void FUN_140c94430(void* self, void** value);

void FUN_140c93c30(void* self, void* value)
{
    void* saved = value;
    FUN_140c94430((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140c93c30

// @f4 0x140c93ce0
namespace f4m_140c93ce0 {
extern "C" void FUN_140d09aa0(void*, void*, int);
extern "C" void* FUN_140d0a110(void*, int);

struct SaveBufferLayout_140c93ce0 {
    void* pVTable;
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout_140c93ce0 {
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            FUN_140d0a110(this, uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }
};

struct SnapshotEntry_140c93ce0 {
    void* pForm;
    float fValue;
};

struct SaveFormFunctor_140c93ce0 {
    BGSSaveGameBuffer** ppBuffer;
};

struct SnapshotEntryArray_140c93ce0 : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator_140c93ce0 {
        SnapshotEntry_140c93ce0* p;
        iterator_140c93ce0(SnapshotEntry_140c93ce0* apEntry) : p(apEntry) {}
        bool operator!=(const iterator_140c93ce0& arOther) const { return p != arOther.p; }
        void operator++() { ++p; }
        SnapshotEntry_140c93ce0* operator->() const { return p; }
    };
    iterator_140c93ce0 begin() { return iterator_140c93ce0(size == 0 ? 0 : static_cast<SnapshotEntry_140c93ce0*>(data)); }
    iterator_140c93ce0 end() { return iterator_140c93ce0(size == 0 ? 0 : static_cast<SnapshotEntry_140c93ce0*>(data) + size); }

    int FUN_140c93ce0(SaveFormFunctor_140c93ce0& arFunctor);
};

int SnapshotEntryArray_140c93ce0::FUN_140c93ce0(SaveFormFunctor_140c93ce0& arFunctor)
{
    for (iterator_140c93ce0 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter) {
        FUN_140d09aa0(arFunctor.ppBuffer[0], iter->pForm, 0);
        arFunctor.ppBuffer[0]->Put(iter->fValue, sizeof(float));
    }
    return 1;
}
}   // namespace f4m_140c93ce0

// @f4 0x140c93db0
namespace f4m_140c93db0 {
void FUN_140c94510(void* self, void** value);

void FUN_140c93db0(void* self, void* value)
{
    void* saved = value;
    FUN_140c94510((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140c93db0

// @f4 0x140c93dd0
namespace f4m_140c93dd0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c915e0(void* context, void* item);

void FUN_140c93dd0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c915e0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c93dd0

// @f4 0x140c93e40
namespace f4m_140c93e40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c93e40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A form.  src: RTTI (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

// The part of the form that is collected.
class Unknown140c93e40Part {
public:
    virtual ~Unknown140c93e40Part();

    void* unk08;
    void* unk10;
    void* unk18;
};

// A form of the type walked here.
class Unknown140c93e40Form : public TESForm {
public:
    Unknown140c93e40Part part;
    uint32_t flags;

    bool IsMarked() const { return (flags >> 4) & 1; }
};

// A position in a BSTArray.
template <class T>
class Unknown140c93e40Iterator {
public:
    explicit Unknown140c93e40Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140c93e40Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c93e40Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.
template <class T>
class Unknown140c93e40Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c93e40Iterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown140c93e40Iterator<T>(first);
    }
    Unknown140c93e40Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown140c93e40Iterator<T>(last);
    }
};

// The parts collected from the forms.
extern Unknown140c93e40Array<Unknown140c93e40Part*> DAT_145a6b118;

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource layout)
class Unknown140c93e40EventSource {
public:
    BSSpinLock lock;
    Unknown140c93e40Array<void*> sinks;
    Unknown140c93e40Array<void*> pendingRegisters;
    Unknown140c93e40Array<void*> pendingUnregisters;
    int8_t notifying;
};

// src: PC_PDB_2019 (BSTSingletonSDM)
class Unknown140c93e40Singleton {
};

class TESObjectList;

// The function object passed in: it has no state.
struct Unknown140c93e40Lambda {
};

// The game's form tables.  src: PC_PDB_2019 0x140c93e40 (TESDataHandler layout)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<lambda>  src: PC_PDB_2019 0x140c93e40
    void FUN_140c93e40(int aeType, const Unknown140c93e40Lambda& arFunc);

    Unknown140c93e40EventSource hotloadEvents;
    Unknown140c93e40Singleton singleton;
    TESObjectList* pObjectList;
    Unknown140c93e40Array<TESForm*> pFormArrayA[159];
};

// Collects the part of every form of the type whose flags mark it, skipping deleted forms.
void TESDataHandler::FUN_140c93e40(int aeType, const Unknown140c93e40Lambda& arFunc)
{
    (void)arFunc;
    for (auto& entry : pFormArrayA[aeType]) {
        Unknown140c93e40Form* form = static_cast<Unknown140c93e40Form*>(entry);
        if (form && !form->IsDeleted() && form->IsMarked()) {
            Unknown140c93e40Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &DAT_145a6b118;
            uint32_t index = DAT_145a6b118.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), DAT_145a6b118.capacity, sizeof(Unknown140c93e40Part*));
            functor.vtable = DAT_142c496c8;
            if (index != (uint32_t)-1) {
                Unknown140c93e40Part** slot = static_cast<Unknown140c93e40Part**>(DAT_145a6b118.data) + index;
                if (slot) {
                    *slot = &form->part;
                }
            }
        }
    }
}
}   // namespace f4m_140c93e40

// @f4 0x140c93f30
namespace f4m_140c93f30 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c8fd80(void* context, void* item);

void FUN_140c93f30(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c8fd80(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c93f30

// @f4 0x140c93fa0
namespace f4m_140c93fa0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c905d0(void* context, void* item);

void FUN_140c93fa0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c905d0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c93fa0
