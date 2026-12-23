// src/f4staging/f4blk_1403c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1403cf4e0
namespace f4m_1403cf4e0 {
uint32_t FUN_1403d6de0(void* context, void* entry);

struct EntryContainer_1403cf4e0
{
    uint8_t unk000[0x128];
    void** entries;
    uint8_t unk130[0x2];
    uint16_t entryCount;
};

uint32_t FUN_1403cf4e0(EntryContainer_1403cf4e0* container, void* context)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= container->entryCount)
            break;
        void* entry = container->entries[index];
        if (entry != 0)
            result = FUN_1403d6de0(context, entry);
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1403cf4e0

// @f4 0x1403cf750
namespace f4m_1403cf750 {
struct VisitEntry {
    int value;
    uint32_t unk04;
    void* payload;
    void* target;
};

struct VisitList {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    VisitEntry* data;
};

int FUN_1403c8c20(void* context, int* value, void* payload);

static int VisitOne(void* context, int value, void* payload) {
    return FUN_1403c8c20(context, &value, payload);
}

static bool IsEmpty(const VisitEntry* current, const VisitEntry* end) {
    return current < end && current->target == 0;
}

int FUN_1403cf750(VisitList* self, void* context) {
    VisitEntry* limit = 0;
    VisitEntry* it = 0;
    VisitEntry* end = 0;
    if (self->data) {
        it = self->data;
        end = self->data + self->count;
        while (IsEmpty(it, end))
            ++it;
    }
    if (self->data)
        limit = self->data + self->count;
    int result = 1;
    while (it != limit && result == 1) {
        result = VisitOne(context, it->value, &it->payload);
        do {
            ++it;
        } while (it < end && it->target == 0);
    }
    return result;
}
}   // namespace f4m_1403cf750

// @f4 0x1403cf810
namespace f4m_1403cf810 {
struct NiNode;
class CollectedObjectData;

namespace BSContainer
{
enum ForEachResult : int
{
    kStop = 0,
    kContinue = 1
};
}

// The set of form IDs already handed on (BSTScrapSet<unsigned int>, a B-tree policy).
struct BSTObjectArenaScrapAlloc;

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int PAGE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& aKey, const Value& aValue);
};

typedef BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0> FormIDSet;

// Where a successful map lookup writes the value it found.
struct ObjectDataOut
{
    CollectedObjectData** ppData;
};

// The collected geometry map: a B-tree from form ID to collected object data.
struct CollectedGeomEntry
{
    unsigned int uiKey;
    CollectedObjectData* pValue;
};

struct CollectedGeomNode
{
    CollectedGeomEntry Entries[10];
    CollectedGeomNode* pChildren[11];
    unsigned int uiUsedEntries;
};

struct CollectedGeomMap
{
    void* pAllocator;        // roles of the first two fields are not known
    unsigned __int64 uiSize;
    CollectedGeomNode* pRoot;

    bool GetAt(unsigned int aKey, ObjectDataOut aOut) const
    {
        CollectedGeomNode* pNode = pRoot;
        while (pNode) {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiUsed;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (aKey <= pNode->Entries[uiMid].uiKey)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiUsed && pNode->Entries[uiHigh].uiKey == aKey) {
                *aOut.ppData = pNode->Entries[uiHigh].pValue;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
};

// The array-processing lambda the cell passes in; its body is its own function.
struct lambda_d9f67374fabd858d6f53c7d65ae3d1a3;
BSContainer::ForEachResult FUN_1403cae20(const lambda_d9f67374fabd858d6f53c7d65ae3d1a3* aClosure, unsigned int aFormID, CollectedObjectData* apData, NiNode* apNode);

// The node-to-reference lambda: its captures, all by reference.
struct lambda_dd194855c58ab7dd252817ac9369bf16
{
    const CollectedGeomMap& collectedgeommap;
    CollectedObjectData*& pobjdata;
    FormIDSet& addedset;
    const lambda_d9f67374fabd858d6f53c7d65ae3d1a3& processarrayfunc;

    BSContainer::ForEachResult operator()(NiNode* apNode, TESObjectREFR* apRef) const;
};

inline BSContainer::ForEachResult lambda_dd194855c58ab7dd252817ac9369bf16::operator()(NiNode* apNode, TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int uiFormID = apRef->GetFormID();
    ObjectDataOut out = { &pobjdata };
    if (collectedgeommap.GetAt(uiFormID, out)) {
        unsigned int uiAdded = apRef->GetFormID();
        addedset.SetAtImpl(uiAdded, uiAdded);
        eResult = FUN_1403cae20(&processarrayfunc, apRef->GetFormID(), pobjdata, apNode);
    }
    return eResult;
}

// The cell's scatter table from 3D node to reference.
struct BSTScatterTableEntry
{
    NiNode* pKey;
    TESObjectREFR* pValue;
    BSTScatterTableEntry* pNext;   // null for an empty slot
};

struct BSTScatterTableIterator
{
    BSTScatterTableEntry* pEntry;
    BSTScatterTableEntry* pEnd;

    bool AtEmptySlot() const { return pEntry < pEnd && pEntry->pNext == nullptr; }
};

class BSTScatterTableBase
{
public:
    void ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BSTScatterTableEntry* pSentinel;
    void* pAllocator;
    BSTScatterTableEntry* pTable;
};

// src: PC_PDB_2019 0x1403cf810
void BSTScatterTableBase::ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const
{
    BSTScatterTableEntry* pIter = nullptr;
    BSTScatterTableEntry* pIterEnd = nullptr;
    if (pTable) {
        BSTScatterTableIterator begin;
        begin.pEntry = pTable;
        begin.pEnd = begin.pEntry + uiCapacity;
        while (begin.AtEmptySlot())
            ++begin.pEntry;
        pIter = begin.pEntry;
        pIterEnd = begin.pEnd;
    }

    BSTScatterTableEntry* pStop;
    if (pTable)
        pStop = pTable + uiCapacity;
    else
        pStop = nullptr;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pIter != pStop) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(pIter->pKey, pIter->pValue);
        do {
            ++pIter;
        } while (pIter < pIterEnd && pIter->pNext == nullptr);
    }
}
}   // namespace f4m_1403cf810

// @f4 0x1403cf990
namespace f4m_1403cf990 {
// addr: 0x1403cf990
// src: reasoned from PC_PDB_2019 0x1403cf990
// BSTScatterTableBase::ForEachImpl over a set of water update objects:
// visits every used slot and applies the functor, which sets the disabled
// state on each update.

struct BGSWaterUpdateI_1403cf990;

void FUN_1407d7a00(BGSWaterUpdateI_1403cf990* apUpdate, bool abDisabled);

struct WaterUpdateEntry_1403cf990
{
    static bool IsSlotUnused(const WaterUpdateEntry_1403cf990* apEntry, const WaterUpdateEntry_1403cf990* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    BGSWaterUpdateI_1403cf990* Value; // +0x00
    WaterUpdateEntry_1403cf990* pNext;                          // +0x08
};

struct WaterUpdateFunctor_1403cf990
{
    const bool* pDisabled;
};

struct WaterUpdateTable_1403cf990
{
    unsigned int uiPad00;           // +0x00
    unsigned int uiSize;            // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiGood;            // +0x0C
    void* pEOL;                     // +0x10
    void* pAllocPad;                // +0x18
    const WaterUpdateEntry_1403cf990* pTable; // +0x20

    void FUN_1403cf990(WaterUpdateFunctor_1403cf990& aFunctor) const;
};

void WaterUpdateTable_1403cf990::FUN_1403cf990(WaterUpdateFunctor_1403cf990& aFunctor) const
{
    const WaterUpdateEntry_1403cf990* pEntry = nullptr;
    const WaterUpdateEntry_1403cf990* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (WaterUpdateEntry_1403cf990::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const WaterUpdateEntry_1403cf990* pLast = nullptr;
    if (pTable)
        pLast = pTable + uiSize;
    while (pEntry != pLast)
    {
        FUN_1407d7a00(pEntry->Value, *aFunctor.pDisabled);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_1403cf990

// @f4 0x1403cfa30
namespace f4m_1403cfa30 {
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

// A reference.  src: RTTI
class TESObjectREFR;

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::RemoveReference  // src: modding community (Buffout 4 PDB)
    void FUN_1401b9080(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSingletonImplicit;

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* FUN_14012ad40();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1403cfa30(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_27a055d12f660b1e4fab961db4ce5fd2_>: takes each reference out of the visibility manager (the lambda's type has no name in C++).
struct Visibility27a055d1 {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::FUN_14012ad40()->FUN_1401b9080(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::FUN_1403cfa30<Visibility27a055d1>(Visibility27a055d1& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfa30

// @f4 0x1403cfad0
namespace f4m_1403cfad0 {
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

class TESObjectREFR;

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AddReference  // src: modding community (Buffout 4 PDB)
    void FUN_1403df920(TESObjectREFR* ref, bool loading);
};

// A reference.  src: RTTI; layout src: modding community (CommonLibF4 TESObjectREFR, parent cell at +0xb8)
class TESObjectREFR {
public:
    uint8_t pad000[0xb8];
    TESObjectCELL* parentCell;
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1403cfad0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_2f03e60bd840cd64ca8da24f58fb71d0_>: adds each reference to its cell again (the
// lambda's type has no name in C++).
struct AddToCells2f03e60b {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        if (ref && ref->parentCell) {
            ref->parentCell->FUN_1403df920(ref, false);
        }
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::FUN_1403cfad0<AddToCells2f03e60b>(AddToCells2f03e60b& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfad0

// @f4 0x1403cfb70
namespace f4m_1403cfb70 {
extern "C" {
    void* __fastcall FUN_141b138a0(void* arena, uint32_t size);
}

struct RefObj_1403cfb70 {
    uint8_t pad00[0x28];
    long refCount;
};

struct Chunk_1403cfb70 {
    RefObj_1403cfb70* items[64];
    Chunk_1403cfb70* next;
};

struct Arena_1403cfb70 {
    uint64_t pad00;
    uint64_t pad08;
    Chunk_1403cfb70** tailNext;
    Chunk_1403cfb70* curChunk;
    Chunk_1403cfb70* freeChunks;
    RefObj_1403cfb70** curPos;
    Chunk_1403cfb70* headChunk;
    uint32_t count;

    __forceinline void Push(RefObj_1403cfb70* obj) {
        if (!curChunk || curPos == &curChunk->items[64]) {
            Chunk_1403cfb70* c = freeChunks;
            if (c) {
                freeChunks = c->next;
            } else {
                c = (Chunk_1403cfb70*)FUN_141b138a0(this, sizeof(Chunk_1403cfb70));
            }
            if (c) {
                c->next = 0;
                *tailNext = c;
                tailNext = &c->next;
            } else {
                c = 0;
            }
            curChunk = c;
            curPos = c->items;
            if (!headChunk) {
                headChunk = c;
            }
        }
        RefObj_1403cfb70** slot = curPos;
        ++count;
        curPos = slot + 1;
        if (slot) {
            *slot = obj;
            if (obj) {
                _InterlockedIncrement(&obj->refCount);
            }
        }
    }
};

struct IterEntry_1403cfb70 {
    RefObj_1403cfb70* key;
    IterEntry_1403cfb70* next;
};

struct Iter_1403cfb70 {
    IterEntry_1403cfb70* cur;
    IterEntry_1403cfb70* end;

    __forceinline Iter_1403cfb70(IterEntry_1403cfb70* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Visitor_1403cfb70 {
    Arena_1403cfb70** arenaPtr;
};

struct Table_1403cfb70 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry_1403cfb70* entries;

    // Iterates occupied scatter table entries and pushes each reference-counted key into the visitor object arena.
    // src: PC_PDB_2019 0x1403cfb70
    void ForEach(Visitor_1403cfb70* vis);
};

void Table_1403cfb70::ForEach(Visitor_1403cfb70* vis) {
    Iter_1403cfb70 it(entries, capacity);
    IterEntry_1403cfb70* endPtr = entries ? entries + capacity : 0;
    while (it.cur != endPtr) {
        (*vis->arenaPtr)->Push(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1403cfb70

// @f4 0x1403cfcb0
namespace f4m_1403cfcb0 {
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

// A reference.  src: RTTI
class TESObjectREFR;

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::AddReference  // src: modding community (Buffout 4 PDB)
    void FUN_1401b8c10(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSingletonImplicit;

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* FUN_14012ad40();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1403cfcb0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_bb39035f80370dd9bc4a628a96084238_>: puts each reference in the visibility manager (the lambda's type has no name in C++).
struct Visibilitybb39035f {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::FUN_14012ad40()->FUN_1401b8c10(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::FUN_1403cfcb0<Visibilitybb39035f>(Visibilitybb39035f& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfcb0

// @f4 0x1403cfd50
namespace f4m_1403cfd50 {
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

// A form.  src: RTTI; layout src: reasoned (its flags at +0x10)
class TESForm {
public:
    // TESForm::InitItem  // src: modding community (Buffout 4 PDB)
    void FUN_140152bc0();

    bool IsFlag8() const { return (formFlags >> 3) & 1; }

    uint8_t pad00[0x10];
    uint32_t formFlags;
};

// A reference in the world.  src: RTTI
class TESObjectREFR : public TESForm {
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1403cfd50(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e690760692bbf7265b44fc24dfeec642_: sets up each reference that is not yet set up (its type has no name in C++).
struct InitReferences {
    void operator()(TESObjectREFR* key) const
    {
        TESObjectREFR* ref = key;
        if (!ref->IsFlag8()) {
            ref->FUN_140152bc0();
            ref->formFlags &= ~0x200000u;
        }
    }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::FUN_1403cfd50<SetForEachConstShimFunctor<InitReferences>>(SetForEachConstShimFunctor<InitReferences>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfd50

// @f4 0x1403cfe40
namespace f4m_1403cfe40 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 FUN_1403cedd0(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 FUN_1403c8550(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 FUN_1403cfe40(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* DAT_145aa4288;
TESObjectCELL_140cf5760* FUN_1400f5350(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::FUN_1403cfe40(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = FUN_1403c8550(arFunc, cell);
    else
    {
        result = FUN_1403cedd0(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350(this);
            if (cell && cell->IsAttached())
                result = FUN_1403c8550(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1403cfe40

// @f4 0x1403cff60
namespace f4m_1403cff60 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
int FUN_1403d6950(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int FUN_1403cff60(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    FUN_1400244d0(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = FUN_1403d6950(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1403cff60
