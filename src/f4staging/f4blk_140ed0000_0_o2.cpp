// src/f4staging/f4blk_140ed0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkMultiMap.h"
#include <intrin.h>

// @f4 0x140ed0030
namespace f4m_140ed0030 {
struct VatsEffectTarget;

template <class T>
struct BSTSmartPointer
{
    T* pObject;
};

struct AlwaysMatchFunctor
{
};

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    BSTSmartPointer<VatsEffectTarget> value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* pTable;

    struct const_iterator
    {
        ScatterEntry* pEntry;
        ScatterEntry* pEnd;

        void operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && pEntry->pNext == 0);
        }

        bool operator!=(const const_iterator& arOther) const
        {
            return pEntry != arOther.pEntry;
        }
    };

    const_iterator begin() const
    {
        const_iterator it;
        it.pEntry = 0;
        it.pEnd = 0;
        if (pTable)
        {
            it.pEntry = pTable;
            it.pEnd = pTable + uiSize;
            bool bSearching = true;
            while (bSearching && it.pEntry < it.pEnd)
            {
                if (it.pEntry->pNext != 0)
                {
                    bSearching = false;
                }
                else
                {
                    ++it.pEntry;
                }
            }
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pTable ? pTable + uiSize : 0;
        it.pEnd = it.pEntry;
        return it;
    }

    void FUN_140ed0030(const void* apFunctor) const;
};

extern ScatterTable DAT_143796270;

void FUN_141b107a0(uint32_t& aruiOutCRC, uint32_t auiKey, uint32_t auiSeed);
bool FUN_140ecae00(ScatterTable* apMap, ScatterEntry* apTable, uint32_t auiHash, const uint32_t& aruiKey, const AlwaysMatchFunctor& arMatch);
void FUN_1401e85a0(const BSTSmartPointer<VatsEffectTarget>& arTarget);

void ScatterTable::FUN_140ed0030(const void* apFunctor) const
{
    (void)apFunctor;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd)
    {
        uint32_t uiKey = it.pEntry->key;
        uint32_t uiHash;
        FUN_141b107a0(uiHash, uiKey, 0);
        AlwaysMatchFunctor match;
        FUN_140ecae00(&DAT_143796270, DAT_143796270.pTable, uiHash, uiKey, match);
        FUN_1401e85a0(it.pEntry->value);
        ++it;
    }
}
}   // namespace f4m_140ed0030

// @f4 0x140ed00e0
namespace f4m_140ed00e0 {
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

// When a say-once topic was last said.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct SayOnceTimeStampStruct {
    uint32_t data[3];
};

// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4ea82291a2181d5a203713a4308bb5a7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ed00e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4ea82291a2181d5a203713a4308bb5a7_: the work done on each entry (its type has no name in C++).
struct Work4ea82291 {
    // _lambda_4ea82291a2181d5a203713a4308bb5a7_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140ec65c0(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return FUN_140ec65c0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::FUN_140ed00e0<Work4ea82291>(Work4ea82291& functor)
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
}   // namespace f4m_140ed00e0

// @f4 0x140ed0180
namespace f4m_140ed0180 {
struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const void* form, unsigned int flags);
extern "C" void FUN_140d0a110(BGSSaveGameBuffer* buffer, unsigned int minSize);

struct SaveFunctor_140ed0180 {
    BGSSaveGameBuffer** bufferSlot;
};

struct ScatterEntry_140ed0180 {
    const void* key;
    uint16_t values[4];
    uint64_t occupied;
};

struct ScatterTable_140ed0180 {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry_140ed0180* entries;
};

static bool IsEmpty_140ed0180(const ScatterEntry_140ed0180* cur, const ScatterEntry_140ed0180* end) { return cur < end && cur->occupied == 0; }

// src: PC_PDB_2019 0x140ed0180
void FUN_140ed0180(const ScatterTable_140ed0180* table, const SaveFunctor_140ed0180* functor)
{
    ScatterEntry_140ed0180* it = 0;
    ScatterEntry_140ed0180* scanEnd = 0;
    ScatterEntry_140ed0180* end = 0;

    ScatterEntry_140ed0180* first = table->entries;
    if (first != 0)
    {
        uint64_t n1 = table->count;
        it = first;
        scanEnd = first + n1;

        while (IsEmpty_140ed0180(it, scanEnd))
            ++it;
    }

    end = 0;
    if (first != 0)
    {
        uint64_t n2 = table->count;
        end = first + n2;
    }

    if (it == end)
        return;

    do
    {
        BGSSaveGameBuffer* buffer = *functor->bufferSlot;
        uint16_t* value = it->values;
        FUN_140d09aa0(buffer, it->key, 0);

        uint64_t count = 4;
        do
        {
            BGSSaveGameBuffer* current = *functor->bufferSlot;
            uint16_t v = *value;
            uint32_t newSize = current->size + 2;
            if (newSize > current->capacity)
                FUN_140d0a110(current, newSize);
            uint32_t offset = current->size;
            uint8_t* data = current->data;
            ++value;
            *(uint16_t*)(data + offset) = v;
            current->size = newSize;
        } while (--count != 0);

        for (;;)
        {
            ++it;
            if (it >= scanEnd)
                break;
            if (it->occupied == 0)
                continue;
            break;
        }
    } while (it != end);
}
}   // namespace f4m_140ed0180

// @f4 0x140ed02a0
namespace f4m_140ed02a0 {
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

// A faction.  src: RTTI
class TESFaction;

// The crime gold owed to a faction.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct CrimeGoldStruct {
    uint32_t data[4];
};

// A hash table: factions to crime gold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CrimeGoldTable {
public:
    struct Entry {
        TESFaction* key;
        CrimeGoldStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6b9492dc7005263e9b5b90d83ef81fbc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ed02a0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6b9492dc7005263e9b5b90d83ef81fbc_: the work done on each faction (its type has no name in C++).
struct Work6b9492dc {
    // _lambda_6b9492dc7005263e9b5b90d83ef81fbc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140ec6260(TESFaction*& key, CrimeGoldStruct& value);

    BSContainer::ForEachResult operator()(TESFaction*& key, CrimeGoldStruct& value) { return FUN_140ec6260(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void CrimeGoldTable::FUN_140ed02a0<Work6b9492dc>(Work6b9492dc& functor)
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
}   // namespace f4m_140ed02a0

// @f4 0x140ed0340
namespace f4m_140ed0340 {
// FUN_140ed0340: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (FUN_140ec5230), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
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
    uint32_t FUN_140ec5230(uint32_t key, ReferenceHandle value) const;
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

    void FUN_140ed0340(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::FUN_140ed0340(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.FUN_140ec5230(it.entry->key, it.entry->value);
}
}   // namespace f4m_140ed0340

// @f4 0x140ed04e0
namespace f4m_140ed04e0 {
int FUN_140ec6380(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_140ed04e0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_140ec6380(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_140ed04e0

// @f4 0x140ed0580
namespace f4m_140ed0580 {
// Opaque smart pointer to a Vats effect target; eight bytes of storage.  src: PDB 1.10.155
struct VatsEffectTargetSmartPtr
{
    void* ptr;
};

// One slot in the VatsEffectTarget scatter table.  src: PDB 1.10.155
struct EffectTargetEntry
{
    unsigned __int64 key;                 // 0x00 - BSPointerHandle<TESObjectREFR>
    VatsEffectTargetSmartPtr value;       // 0x08 - BSTSmartPointer<VatsEffectTarget>
    EffectTargetEntry* pNext;             // 0x10
};

// BSTScatterTableBase for VatsEffectTarget values.  src: PDB 1.10.155
struct EffectTargetMap
{
    char pad0[4];
    unsigned int uiSize;                  // 0x04
    char pad8[0x18];
    EffectTargetEntry* pTable;            // 0x20
};

extern "C" void FUN_1401e83e0(VatsEffectTargetSmartPtr* apTarget); // VatsEffectControl::AddTarget  // src: PDB 1.10.155

void FUN_140ed0580(EffectTargetMap* apTable) // src: PC_PDB_2019 0x140ed0580
{
    EffectTargetEntry* end = nullptr;
    EffectTargetEntry* entries = apTable->pTable;
    EffectTargetEntry* current = nullptr;
    EffectTargetEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[apTable->uiSize];
        while (current < scanEnd ? current->pNext == end : false)
            ++current;
    }
    if (apTable->pTable != nullptr)
    {
        end = &apTable->pTable[apTable->uiSize];
    }

    while (current != end)
    {
        FUN_1401e83e0(&current->value);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_140ed0580

// @f4 0x140ed0730
namespace f4m_140ed0730 {
class TESQuest : public TESForm {};
class TESObjectREFR;
class TESQuestTarget
{
public:
    void UpdateTargetRef(TESObjectREFR*);
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject; // inferred from the constructor
    void InitFromForm(const TESForm*);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

private:
    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

class QuestTargetArray : public BSTArray<TESQuestTarget*, BSTArrayHeapAllocator> {};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The member names are inferred from their uses.
namespace
{
struct CheckForQuestTargetsUpdateFunctor
{
    TESObjectREFR* pRef;
    BSContainer::ForEachResult result;
    ConditionCheckParams params;

    BSContainer::ForEachResult operator()(TESQuest* const& quest, QuestTargetArray* targets)
    {
        params.InitFromForm(quest);
        for (TESQuestTarget* target : *targets)
        {
            if (target)
                target->UpdateTargetRef(pRef);
        }
        return result;
    }
};

}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const Entry* end) : current(end), limit(end) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    Iterator begin() const { return Iterator(*this); }
    Iterator end() const { return Iterator(pTable ? pTable + this->uiSize : 0); }

protected:
    // src: PC_PDB_2019 0x140ed0730
    template <class F> void ForEachImpl(F& aFunctor) const
    {
        Iterator it = begin();
        Iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it != last && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage> QuestEntry;
typedef BSTScatterTableTraits<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESQuest*>, BSTScatterTableHeapAllocator<QuestEntry>, 8> QuestTraits;
template void BSTScatterTableBase<QuestTraits>::ForEachImpl(CheckForQuestTargetsUpdateFunctor&) const;
}   // namespace f4m_140ed0730

// @f4 0x140ed0a20
namespace f4m_140ed0a20 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

struct CellForm
{
    uint8_t pad0[0x44];
    uint8_t formType;
};

struct GridCell
{
    CellForm* pCell;
};

class GridCellArray
{
public:
    uint8_t pad0[0x10];
    unsigned int iDimension;
    GridCell* Get(unsigned int aiX, unsigned int aiY) const;
};

class TES
{
public:
    uint8_t pad0[0x18];
    GridCellArray* pGridCellA;
    uint8_t pad20[0x38];
    void* pInteriorCell;
public:
    BSContainer::ForEachResult FUN_140ed0a20(const void* arFunctor, const NiPoint3& arLocation, float afDistance) const;
};

struct LocationCoord
{
    int x;
    int y;
};

struct Context
{
    LocationCoord* locationCoord;
    const NiPoint3* arLocation;
    const float* afDistance;
    const void* arFunctor;
};

extern "C" float DAT_142c48d60;

BSContainer::ForEachResult FUN_140ec6ff0(const void*, void*);
BSContainer::ForEachResult FUN_140ec9100(const Context*, CellForm*);

// src: PC_PDB_2019 0x140ed0a20
BSContainer::ForEachResult TES::FUN_140ed0a20(const void* arFunctor, const NiPoint3& arLocation, float afDistance) const
{
    const TES* a_this = this;
    const void* savedFunctor = arFunctor;
    void* interiorCell = a_this->pInteriorCell;
    if (interiorCell != 0)
        return FUN_140ec6ff0(savedFunctor, interiorCell);

    float y = arLocation.y;
    float* roundingAddress = &DAT_142c48d60;
    float rounding = *roundingAddress;
    float fy = static_cast<float>(static_cast<int>(y));
    if (0.0f <= y - fy)
    {
    }
    else
    {
        fy -= rounding;
    }

    float x = arLocation.x;
    float fx = static_cast<float>(static_cast<int>(x));
    if (0.0f <= x - fx)
    {
    }
    else
    {
        fx -= DAT_142c48d60;
    }

    GridCellArray* __restrict cells = a_this->pGridCellA;
    int xCoord = static_cast<int>(fx) >> 12;
    int yCoord = static_cast<int>(fy) >> 12;

    LocationCoord locationCoord;
    locationCoord.x = xCoord;
    locationCoord.y = yCoord;

    Context context;
    context.locationCoord = &locationCoord;
    context.arLocation = &arLocation;
    context.afDistance = &afDistance;
    context.arFunctor = savedFunctor;

    BSContainer::ForEachResult result =
        static_cast<BSContainer::ForEachResult>(1);
    int row = 0;
    unsigned int dimension = cells->iDimension;

    if (dimension)
    {
        do
        {
            if (result != static_cast<BSContainer::ForEachResult>(1))
                break;

            unsigned int column = 0;
            if (dimension != 0)
            {
                do
                {
                    if (result != static_cast<BSContainer::ForEachResult>(1))
                        break;

                    CellForm* cell = cells->Get(static_cast<unsigned int>(row), column)->pCell;
                    if (cell != 0)
                        if (cell->formType == 8)
                            result = FUN_140ec9100(&context, cell);
                    ++column;
                } while (column < cells->iDimension);
            }

            dimension = cells->iDimension;
            ++row;
        } while (static_cast<unsigned int>(row) < dimension);
    }

    return result;
}
}   // namespace f4m_140ed0a20

// @f4 0x140ed0b50
namespace f4m_140ed0b50 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class LambdaB3adb1ec;
typedef LambdaB3adb1ec LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_140ecee30();
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void FUN_1403b5b00(bool abArg);
    void FUN_1403c2f70();
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell)
{
    apCell->FUN_1403b5b00(false);
    apCell->FUN_1403c2f70();
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140ed0b50
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = DAT_145aa4288->pInteriorCell) {
        result = VisitCell(interior);
    } else {
        ForEachResult r = pGridCellA->FUN_140ecee30();
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed0b50

// @f4 0x140ed0bf0
namespace f4m_140ed0bf0 {
extern "C" void FUN_140c539f0(void* obj, void* arg);

extern "C" void FUN_140ed0bf0(void* self, void* arg)
{
    void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3c8);
    for (uint32_t i = 0; i < 4; ++i) {
        void* obj = slot[i];
        if (obj != nullptr) {
            FUN_140c539f0(obj, arg);
        }
    }
}
}   // namespace f4m_140ed0bf0

// @f4 0x140ed0c40
namespace f4m_140ed0c40 {
extern "C" void FUN_140c53d50(void* ptr);

extern "C" void FUN_140ed0c40(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    for (int i = 0; i < 4; ++i) {
        void* ptr = *reinterpret_cast<void**>(p);
        if (ptr != nullptr) {
            FUN_140c53d50(ptr);
        }
        p += 8;
    }
}
}   // namespace f4m_140ed0c40

// @f4 0x140ed0d70
namespace f4m_140ed0d70 {
// Receives a value together with its one-character kind tag.  src: reasoned name
extern "C" void FUN_140ecf980(void* pReceiver, char cTag, void*** ppValue);

// The object a value is forwarded for.  src: reasoned name
struct ValueReceiver
{
    uint8_t m_uiUnk000[0x10];
};

// Forwards a value to the receiver tagged '+'.  src: reasoned name
void ForwardValue(ValueReceiver* pReceiver, void* pValue)
{
    void* pLocal = pValue;
    void** ppLocal = &pLocal;
    FUN_140ecf980(pReceiver, '+', &ppLocal);
}
}   // namespace f4m_140ed0d70

// @f4 0x140ed0da0
namespace f4m_140ed0da0 {
void FUN_140ecf7d0(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. FUN_140ecf7d0 with kind 0x2B and the address of a pointer to the second argument.
void FUN_140ed0da0(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    FUN_140ecf7d0(owner, 0x2b, &pointer);
}
}   // namespace f4m_140ed0da0

// @f4 0x140ed0e80
namespace f4m_140ed0e80 {
class LockedKeyCollection;
class KeyTable140ed0e80;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_140ed03f0(KeyTable140ed0e80* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140ed0e80(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable140ed0e80* table = reinterpret_cast<KeyTable140ed0e80*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_140ed03f0(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_140ed0e80

// @f4 0x140ed0ec0
namespace f4m_140ed0ec0 {
class LockedKeyCollection;
class KeyTable140ed0ec0;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_140ed0610(KeyTable140ed0ec0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140ed0ec0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable140ed0ec0* table = reinterpret_cast<KeyTable140ed0ec0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_140ed0610(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_140ed0ec0

// @f4 0x140ed0f00
namespace f4m_140ed0f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSHandleRefObject_140ed0f00
{
public:
    virtual ~BSHandleRefObject_140ed0f00();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class Projectile
{
public:
    char pad00[0x20];
    BSHandleRefObject_140ed0f00 handleRef;  // 0x20
    char pad30[0x224 - 0x30];
    float fAge;                             // 0x224
};

struct SmartPtr_140359c50
{
    Projectile* p;
};

bool ResolveHandle_140359c50(const uint32_t* handle, SmartPtr_140359c50& out);

class FindReplacementSlotFunctor
{
public:
    BSContainer::ForEachResult operator()(const uint32_t& arhRune, uint32_t auiArrayIndex)
    {
        SmartPtr_140359c50 sprune;
        sprune.p = 0;
        ResolveHandle_140359c50(&arhRune, sprune);
        if (!sprune.p)
        {
            uiReplacementIndex = auiArrayIndex;
            return BSContainer::kStop;
        }
        if (!(fMaxAge >= sprune.p->fAge))
        {
            uiReplacementIndex = auiArrayIndex;
            fMaxAge = sprune.p->fAge;
        }
        BSHandleRefObject_140ed0f00* ref = &sprune.p->handleRef;
        if ((AtomicDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
        return BSContainer::kContinue;
    }

    uint32_t uiReplacementIndex;    // 0
    float fMaxAge;                  // 4
};

class PlayerCharacter
{
public:
    template <class F> void ForEachRune(F& aFunctor) const;

    char pad00[0x768];
    uint32_t* runesData;    // 0x768
    uint32_t runesCap;      // 0x770
    uint32_t padCap;
    uint32_t runesSize;     // 0x778
};

// src: PC_PDB_2019 0x140ed0f00
template <class F>
void PlayerCharacter::ForEachRune(F& aFunctor) const
{
    for (uint32_t i = 0; i < runesSize; ++i)
    {
        if (aFunctor(runesData[i], i) != BSContainer::kContinue)
            return;
    }
}

template void PlayerCharacter::ForEachRune<FindReplacementSlotFunctor>(FindReplacementSlotFunctor&) const;
}   // namespace f4m_140ed0f00

// @f4 0x140ed0fb0
namespace f4m_140ed0fb0 {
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

bool FUN_140ed0fb0(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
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
}   // namespace f4m_140ed0fb0
