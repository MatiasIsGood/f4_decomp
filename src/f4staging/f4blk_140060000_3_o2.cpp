// src/f4staging/f4blk_140060000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x140063010
namespace f4m_140063010 {
// src: PC_PDB_2019 0x140063010
// Shared/Havok/HeightFieldCaster.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef BSTScatterTableDefaultHashPolicy<Key> hash_policy;
};

template <class Key, class Table>
class BSTSet : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
               public BSTScatterTableBase<BSTSetTraits<Key> >
{
};

class TESObjectCELL;

template <>
struct BSTScatterTableDefaultHashPolicy<TESObjectCELL*>
{
    unsigned int operator()(TESObjectCELL* const& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

// the cells the height-field caster works on
extern BSTSet<TESObjectCELL*, BSTDefaultScatterTable> DAT_1436ceb38;


namespace
{
    bool IsSetMember(TESObjectCELL& arCell)
    {
        TESObjectCELL* pCell = &arCell;
        return DAT_1436ceb38.QContainsKey(pCell);
    }
}
}   // namespace f4m_140063010

// @f4 0x1400630a0
namespace f4m_1400630a0 {
struct TESObjectCELL;
struct TESObjectLAND;
namespace BSContainer { enum ForEachResult { kContinue = 1, kStop = 0 }; }

extern "C" {
extern unsigned char DAT_1436ceb40[];
extern unsigned __int64 DAT_1436ceb60;
extern short DAT_1458cf1a0;
extern short DAT_1458cf1a2;
extern short DAT_1458cf1a4;
extern short DAT_1458cf1a6;

TESObjectLAND* FUN_1403b1530(TESObjectCELL* cell);
bool FUN_1403a6d30(TESObjectLAND* land);
void FUN_141b10830(unsigned int* crc, unsigned __int64 value, int start);
bool FUN_140063eb0(void* table, void* pTable, unsigned int hash,
                   TESObjectCELL* const* key, TESObjectCELL* const* value,
                   void* previousValueHandler);
void FUN_1400670b0(void* table);
void FUN_1403b1080(TESObjectCELL* cell, int* x, int* y);
}

namespace {

// Adds a cell with high-resolution land to the tracked set and expands the
// cell bounds to include it. // src: PC_PDB_2019 0x1400630a0
BSContainer::ForEachResult CollectCellsMarkedHiRes(TESObjectCELL* apCell)
{
    TESObjectCELL* cell = apCell;
    if (apCell != nullptr)
    {
        TESObjectLAND* land = FUN_1403b1530(cell);
        if (land != nullptr && FUN_1403a6d30(land))
        {
            unsigned int crc;
            FUN_141b10830(&crc, (unsigned __int64)cell, 0);
            unsigned int hash = crc;

            char previousValueHandler;
            while (!FUN_140063eb0(DAT_1436ceb40, (void*)DAT_1436ceb60, hash,
                                  &apCell, &apCell, &previousValueHandler))
                FUN_1400670b0(DAT_1436ceb40);

            int x;
            int y;
            FUN_1403b1080(cell, &x, &y);

            if (DAT_1458cf1a2 >= y)
                DAT_1458cf1a2 = (short)y;
            if (DAT_1458cf1a0 >= x)
                DAT_1458cf1a0 = (short)x;
            if (DAT_1458cf1a6 <= y)
                DAT_1458cf1a6 = (short)y;
            if (DAT_1458cf1a4 <= x)
                DAT_1458cf1a4 = (short)x;
        }
    }
    return BSContainer::kContinue;
}

} // namespace
}   // namespace f4m_1400630a0

// @f4 0x140063200
namespace f4m_140063200 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140063200(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140063200

// @f4 0x140063280
namespace f4m_140063280 {
// src: PC_PDB_2019 0x140063280 -- <lambda_f505e3606b021daa746af9ca727f2abb>::operator()
// (Shared/Havok/HeightFieldCaster.cpp): reschedules the stream entry a handle still holds.

// Streamer entry reschedule: takes the streamer, the entry and the id to move it to.
extern "C" void FUN_140006840(void* aStreamer, void* aEntry, unsigned int aId);
extern "C" void* DAT_1438ccfd8;

// A stream handle: its first member is the entry it currently holds.
struct HFC_Handle
{
    void* entry;
};

// The lambda's capture: the id the entry is rescheduled to.
struct HFC_Reschedule
{
    unsigned int m_id;

    bool FUN_140063280(HFC_Handle& aHandle) const;
};

bool HFC_Reschedule::FUN_140063280(HFC_Handle& aHandle) const
{
    if (aHandle.entry)
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, aHandle.entry, m_id);
    return false;
}
}   // namespace f4m_140063280

// @f4 0x140063350
namespace f4m_140063350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140063350(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140063350

// @f4 0x1400633a0
namespace f4m_1400633a0 {
// src: PC_PDB_2019 0x1400633a0

// One entry in the Havok animation database's entry table. The state word is
// published by the database thread, so it is read back after a load request.
struct Entry
{
    int unk00;                      // +0x00
    int unk04;                      // +0x04
    int unk08;                      // +0x08
    volatile unsigned int m_flags;  // +0x0C
};

extern "C" void FUN_1400041b0(void *self, Entry *entry);

// Pointer to the database singleton; its entry-table base object sits at +0x100.
extern "C" char *DAT_1438ccfd0;

bool FUN_1400633a0(Entry **aHandle)
{
    char *db = DAT_1438ccfd0;
    Entry *entry = *aHandle;
    unsigned int state = entry->m_flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(db + 0x100, entry);
        (void)entry->m_flags;
    }
    return true;
}
}   // namespace f4m_1400633a0

// @f4 0x140063420
namespace f4m_140063420 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140063420(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140063420

// @f4 0x140063440
namespace f4m_140063440 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_140063440(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140063440

// @f4 0x140063470
namespace f4m_140063470 {
namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x140063470
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue);

}
}   // namespace f4m_140063470

// @f4 0x140063490
namespace f4m_140063490 {
template <unsigned int N>
struct BSIntToType
{
    enum
    {
        value = N
    };
};

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>);

// src: PC_PDB_2019 0x140063490
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue, BSIntToType<4>);

}
}   // namespace f4m_140063490

// @f4 0x1400634b0
namespace f4m_1400634b0 {
class TESObjectREFR;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634b0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectREFR*>(TESObjectREFR* const& aData, unsigned int aInitialValue);

}
}   // namespace f4m_1400634b0

// @f4 0x1400634d0
namespace f4m_1400634d0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_1400634d0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1400634d0

// @f4 0x1400634f0
namespace f4m_1400634f0 {
class TESObjectCELL;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634f0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectCELL const*>(TESObjectCELL const* const& aData, unsigned int aInitialValue);

}
}   // namespace f4m_1400634f0

// @f4 0x140063510
namespace f4m_140063510 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_140063510(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140063510

// @f4 0x140063530
namespace f4m_140063530 {
// addr: 0x140063530
// src: public symbol PC_PDB_2019 0x140063530
// BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<NoOpFunctor>

struct Node140063530 {
    char pad[0x30];
    Node140063530* next;
};

struct Policy140063530 {
    void* arena;
    unsigned int size;
    unsigned int pad0C;
    Node140063530* root;
    Node140063530* nodes;
};

// ClearNode<NoOpFunctor>(apNode, arFunctor, abFreeMemory)
extern "C" void FUN_140063590(Policy140063530* self, Node140063530** node, void* functor, bool freeMemory);
// BSTObjectArenaScrapAlloc::Deallocate
extern "C" void FUN_141b138c0(Policy140063530* self, void* p);

void FUN_140063530(Policy140063530* self, void* functor, bool freeMemory)
{
    FUN_140063590(self, &self->root, functor, freeMemory);
    if (freeMemory) {
        Node140063530* node = self->nodes;
        while (node) {
            Node140063530* current = node;
            node = node->next;
            FUN_141b138c0(self, current);
        }
    }
    self->size = 0;
}
}   // namespace f4m_140063530

// @f4 0x140063590
namespace f4m_140063590 {
class TESObjectREFR;

struct BSTObjectArenaScrapAlloc
{
    uint32_t uiPageSize;
    uint32_t uiElementSize;
    uint32_t uiNumPages;
    uint32_t uiAllocatedCount;
    void* pFirstPage;
    void* pFreeList;
};

extern void FUN_141b138c0(const BSTObjectArenaScrapAlloc* allocator, void* memory);

struct BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        TESObjectREFR* entries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    struct NoOpFunctor
    {
    };

    void FUN_140063590(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140063590
void BSTBTreePolicy::FUN_140063590(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount)
        {
            Node** ppChild = pNode->pChildren;
            do
            {
                FUN_140063590(ppChild, arFunctor, abFreeMemory);
                ++ppChild;
                --uiCount;
            } while (uiCount);
            FUN_140063590(ppChild, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            FUN_141b138c0(this, pNode);
            uiAllocatedCount -= 6;
        }
        else
        {
            pNode->pChildren[0] = static_cast<Node*>(pFreeList);
            pNode->uiEntryCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}
}   // namespace f4m_140063590

// @f4 0x140063670
namespace f4m_140063670 {
class TESObjectCELL;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;                              // 0x00
    V value;                            // 0x08
    BSTScatterTableEntry* pNext;        // 0x10
};

struct ScatterKernelBase
{
    uint32_t pad00;
    uint32_t uiCapacity;                // 0x04
    uint32_t uiFreeCount;               // 0x08
    uint32_t pad0c;
    void* pSentinel;                    // 0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*> CellEntry;

// src: PC_PDB_2019 0x140063670
bool FUN_140063670(const ScatterKernelBase* table, const CellEntry* apTable, uint32_t auiHashValue, const int& aKey, TESObjectCELL*& aValue)
{
    const CellEntry* result = 0;
    if (apTable)
    {
        const CellEntry* entry = &apTable[auiHashValue & (table->uiCapacity - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pSentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140063670

// @f4 0x140063740
namespace f4m_140063740 {
struct BTreeNode_140063740 {
    void* entries[6];
    BTreeNode_140063740* children[7];
    uint32_t count;
};

struct EntryAccum_140063740 {
    void* entry;
    BTreeNode_140063740* rightChild;
};

struct PrevValDetect_140063740 {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree_140063740 {
    bool InsertEntry(BTreeNode_140063740* node, uint32_t& splitFlag, EntryAccum_140063740& outAccum,
                     void* const& key, void* const& val,
                     PrevValDetect_140063740& prevVal, bool failIfPresent);
};

extern "C" {
void FUN_140067850(BTreeNode_140063740* node, uint32_t idx, uint32_t count);
BTreeNode_140063740* FUN_140066d70(BTree_140063740* self);
void FUN_140066410(EntryAccum_140063740* accum, BTreeNode_140063740* node, uint32_t idx);
void FUN_140066cf0(BTreeNode_140063740* dst, uint32_t dstIdx, BTreeNode_140063740* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140063740
bool BTree_140063740::InsertEntry(BTreeNode_140063740* node, uint32_t& splitFlag, EntryAccum_140063740& outAccum,
                                  void* const& key, void* const& val,
                                  PrevValDetect_140063740& prevVal, bool failIfPresent) {
    uint32_t count = node->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        void* k = key;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= node->entries[mid]) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && node->entries[hi] == k) {
            if (!failIfPresent) {
                prevVal.notFound = 0;
                return true;
            }
            prevVal.notFound = 0;
            return false;
        }
    }

    EntryAccum_140063740 childAccum;
    childAccum.rightChild = 0;
    BTreeNode_140063740* child = node->children[hi];
    if (child) {
        bool ret = InsertEntry(child, splitFlag, childAccum, key, val, prevVal, failIfPresent);
        if (splitFlag == 0) {
            return ret;
        }
    } else {
        childAccum.entry = key;
        splitFlag = 1;
    }

    if (count < 6) {
        FUN_140067850(node, hi, count);
        new (&node->entries[hi]) void*(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        node->count = count + 1;
        splitFlag = 0;
        return true;
    }

    BTreeNode_140063740* newNode = FUN_140066d70(this);
    if (hi < 3) {
        FUN_140066410(&outAccum, node, 2);
        uint32_t moveCount = 2 - hi;
        if (moveCount != 0) {
            void** ep = &node->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(void*),
                      ep, moveCount * sizeof(void*));
            memmove_s((node->children + 2) + hi, moveCount * sizeof(BTreeNode_140063740*),
                      (node->children + 1) + hi, moveCount * sizeof(BTreeNode_140063740*));
        }
        new (&node->entries[hi]) void*(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        memcpy_s(&newNode->entries[0], 3 * sizeof(void*),
                 &node->entries[3], 3 * sizeof(void*));
        memcpy_s(&newNode->children[1], 3 * sizeof(BTreeNode_140063740*),
                 &node->children[4], 3 * sizeof(BTreeNode_140063740*));
    } else {
        uint32_t rIdx = hi - 3;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            FUN_140066410(&outAccum, node, 3);
            uint32_t insIdx = rIdx - 1;
            FUN_140066cf0(newNode, 0, node, 4, insIdx);
            new (&newNode->entries[insIdx]) void*(childAccum.entry);
            newNode->children[insIdx + 1] = childAccum.rightChild;
            copyStart = rIdx;
        } else {
            outAccum.entry = childAccum.entry;
            outAccum.rightChild = childAccum.rightChild;
        }
        if (copyStart < 3) {
            FUN_140066cf0(newNode, copyStart, node, copyStart + 3, 3 - copyStart);
        }
    }
    node->count = 3;
    newNode->count = 3;
    newNode->children[0] = outAccum.rightChild;
    outAccum.rightChild = newNode;
    return true;
}
}   // namespace f4m_140063740

// @f4 0x140063a20
namespace f4m_140063a20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x8];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x28];
    int m68; // +0x68
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct StackObj70
{
    int m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

unsigned char FUN_140063740(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);

int FUN_140063a20(Object2* arpNode, Object* arKey, void* arValue, void* arPreviousValue, void* abRequireUnique, unsigned char apArg6)
{
    StackObj40 tmp;
    StackObj70 tmp2;
    StackObj50 tmp3;
    void* value = arKey->m0;
    tmp.m8 = 0;
    tmp2.m0 = 0;
    tmp3.m0 = abRequireUnique;
    tmp3.m8 = 1;
    unsigned char result = FUN_140063740(arpNode, value, &tmp2, &tmp, arValue, arPreviousValue, &tmp3, apArg6);
    if (tmp2.m0 != 0)
    {
        Object4* value5;
        if (arpNode->m18 != 0)
        {
            void* value3 = arpNode->m18;
            arpNode->m18 = (Object3*)arpNode->m18->m30;
            value5 = (Object4*)value3;
        }
        else
        {
            void* result2 = FUN_141b138a0(arpNode, 0x80);
            arpNode->mc += 6;
            value5 = (Object4*)result2;
        }
        value5->m68 = 1;
        value5->m30 = value;
        value5->m0 = tmp.m0;
        value5->m38 = tmp.m8;
        arKey->m0 = value5;
    }
    arpNode->m8 += tmp3.m8;
    return result;
}
}   // namespace f4m_140063a20

// @f4 0x140063b00
namespace f4m_140063b00 {
class TESObjectREFR;

template <class T>
class BSTScrapSet {
public:
	struct Entry {
		T Key;
	};
};

struct BSTObjectArenaScrapAlloc {
	void* Allocate(unsigned int auiSize) const;
	void* pArena;
};

template <class Key, class Value, class EntryT, class Alloc, int Size, int Unk>
class BSTBTreePolicy : public Alloc {
public:
	struct Node {
		EntryT Entries[6];
		Node* pNodes[7];
		unsigned int uiUsedEntries;
	};

	struct NoOpFunctor {};

private:
	template <class F>
	bool InsertEntry(Node*& arpNode, const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

	template <class F>
	bool InsertEntryAtRoot(const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

public:
	unsigned int uiActiveEntry;
	unsigned int uiAllocatedSize;
	Node* pRoot;
	Node* pAvailNodes;
};

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;

// src: PC_PDB_2019 0x140063b00
template <>
template <>
bool ScrapSetPolicy::InsertEntryAtRoot<ScrapSetPolicy::NoOpFunctor>(TESObjectREFR* const& arKey, TESObjectREFR* const& arValue, NoOpFunctor& arPreviousValue, bool abRequireUnique)
{
	if (!pRoot) {
		Node* pNode;
		if (pAvailNodes) {
			pNode = pAvailNodes;
			pAvailNodes = pNode->pNodes[0];
		} else {
			pNode = (Node*)Allocate(128);
			uiAllocatedSize += 6;
		}
		pNode->uiUsedEntries = 0;
		pRoot = pNode;
		pNode->pNodes[0] = 0;
	}
	return InsertEntry(pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace f4m_140063b00

// @f4 0x140063ba0
namespace f4m_140063ba0 {
// src: PC_PDB_2019 0x140063ba0
// Shared/Havok/HeightFieldCaster.cpp

class TESObjectCELL;

struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                            // +0x00
    BSTScatterTableEntry* next;         // +0x08
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

extern "C"
{
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void FUN_141b0f2e0(char* cbuffer, void* ptr, bool unk);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Fun>
    void KillTable(Fun& aFunctor, bool abFreeMemory)
    {
        typedef typename Traits::EntryType Entry;

        Entry* pEntry = m_pTable;
        if (pEntry)
        {
            unsigned int i = m_uiCapacity;
            while (i-- != 0)
            {
                if (pEntry->next)
                {
                    aFunctor(pEntry->key, pEntry->key);
                    pEntry->next = 0;
                }
                ++pEntry;
            }

            if (abFreeMemory)
            {
                Entry* pTable = m_pTable;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, pTable, false);
                m_uiCapacity = 0;
                m_pTable = 0;
            }
        }
        else
        {
            m_uiCapacity = 0;
        }

        m_uiFreeCount = m_uiCapacity;
        m_uiFreeTail = m_uiCapacity;
    }

    unsigned int m_uiUnk00;            // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_uiFreeCount;        // +0x08
    unsigned int m_uiFreeTail;         // +0x0C
    typename Traits::EntryType* m_pSentinel; // +0x10
    unsigned long long m_unk18;        // +0x18
    typename Traits::EntryType* m_pTable;    // +0x20
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >,
                              8>
    CellTraits;

typedef BSTScatterTableBase<CellTraits> CellTable;

typedef void CellFunctor(const TESObjectCELL* const&, const TESObjectCELL* const&);

template void CellTable::KillTable<CellFunctor>(CellFunctor& aFunctor, bool abFreeMemory);
}   // namespace f4m_140063ba0

// @f4 0x140063c60
namespace f4m_140063c60 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool FUN_140063c60(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_140063c60

// @f4 0x140063ce0
namespace f4m_140063ce0 {
struct BaseForm_140063ce0 {
    virtual ~BaseForm_140063ce0();
    uint64_t unk08[3];
};

struct BSHandleRefObj_140063ce0 {
    virtual ~BSHandleRefObj_140063ce0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct TESRefr_140063ce0 : public BaseForm_140063ce0, public BSHandleRefObj_140063ce0 {};

struct NiPtr_140063ce0 {
    TESRefr_140063ce0* ptr;

    __forceinline NiPtr_140063ce0& operator=(const NiPtr_140063ce0& other) {
        TESRefr_140063ce0* old = ptr;
        TESRefr_140063ce0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                BSHandleRefObj_140063ce0* refObj = static_cast<BSHandleRefObj_140063ce0*>(old);
                if (((_InterlockedExchangeAdd(&refObj->refCount, -1) - 1) & 0x3FF) == 0) {
                    refObj->DeleteThis();
                }
            }
        }
        return *this;
    }

    NiPtr_140063ce0(const NiPtr_140063ce0& other) : ptr(other.ptr) {
        TESRefr_140063ce0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140063ce0 {
    uint64_t key;
    NiPtr_140063ce0 value;
    ScatterEntry_140063ce0* next;

    ScatterEntry_140063ce0(const uint64_t& newKey, const NiPtr_140063ce0& newValue, ScatterEntry_140063ce0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140063ce0;
extern ScatterEntry_140063ce0* FUN_140066ae0(ScatterTable_140063ce0* table, ScatterEntry_140063ce0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140063ce0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140063ce0* sentinel;

    bool SetAt(ScatterEntry_140063ce0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140063ce0* value);
};

// src: PC_PDB_2019 0x140063ce0
bool ScatterTable_140063ce0::SetAt(ScatterEntry_140063ce0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140063ce0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140063ce0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140063ce0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140063ce0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140063ce0* freeEntry = FUN_140066ae0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140063ce0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140063ce0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140063ce0), entry, sizeof(ScatterEntry_140063ce0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140063ce0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140063ce0

// @f4 0x140063eb0
namespace f4m_140063eb0 {
struct ScatterEntry_140063eb0 {
    uint64_t key;
    ScatterEntry_140063eb0* next;

    ScatterEntry_140063eb0(const uint64_t& newKey, ScatterEntry_140063eb0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140063eb0;
extern ScatterEntry_140063eb0* FUN_140066b40(ScatterTable_140063eb0* table, ScatterEntry_140063eb0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140063eb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140063eb0* sentinel;

    bool SetAt(ScatterEntry_140063eb0* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x140063eb0
bool ScatterTable_140063eb0::SetAt(ScatterEntry_140063eb0* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140063eb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140063eb0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140063eb0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140063eb0* freeEntry = FUN_140066b40(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140063eb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140063eb0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140063eb0), entry, sizeof(ScatterEntry_140063eb0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140063eb0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140063eb0

// @f4 0x140063fe0
namespace f4m_140063fe0 {
class BSObjectRef;

bool FUN_140063b00(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor, bool abValue);

// src: PC_PDB_2019 0x140063fe0
bool FUN_140063fe0(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor)
{
    return FUN_140063b00(apThis, arKey, arValue, apFunctor, false);
}
}   // namespace f4m_140063fe0
