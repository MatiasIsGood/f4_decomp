// src/f4staging/f4blk_1410c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1410ca080
namespace f4m_1410ca080 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1410ca080 { uint64_t key; void* value; Entry_1410ca080* next; };

struct Table_1410ca080 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1410ca080* sentinel;
    uint8_t pad18[0x8];
    Entry_1410ca080* entries;

    __forceinline Entry_1410ca080* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1410ca080* result = 0;
        if (entries) {
            Entry_1410ca080* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1410ca080 {
    uint8_t pad0[0x8];
    Table_1410ca080 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1410ca080(Owner_1410ca080* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1410ca080* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1410ca080

// @f4 0x1410ca110
namespace f4m_1410ca110 {
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    BSFixedString Name;   // 0x08
};

class CombatBehaviorTree
{
public:
    virtual ~CombatBehaviorTree();

    BSFixedString Name;               // 0x08
    CombatBehaviorTreeNode* pRoot;    // 0x10
};

struct CombatBehaviorTreeEntry_1410ca110
{
    BSFixedString kKey;                        // 0x00
    CombatBehaviorTree* pValue;                // 0x08
    CombatBehaviorTreeEntry_1410ca110* pNext;  // 0x10
};

struct CombatBehaviorTreeIterator_1410ca110
{
    bool AtFreeSlot() const
    {
        return pEntry < pEnd && pEntry->pNext == 0;
    }

    CombatBehaviorTreeIterator_1410ca110& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }

    bool operator!=(const CombatBehaviorTreeIterator_1410ca110& arRHS) const
    {
        return pEntry != arRHS.pEntry;
    }

    CombatBehaviorTreeEntry_1410ca110* pEntry;
    CombatBehaviorTreeEntry_1410ca110* pEnd;
};

struct CombatBehaviorTreeMap_1410ca110
{
    CombatBehaviorTreeIterator_1410ca110 begin() const
    {
        CombatBehaviorTreeIterator_1410ca110 it = { 0, 0 };
        if (pEntries)
        {
            it.pEnd = pEntries + uiSize;
            it.pEntry = pEntries;
            while (it.AtFreeSlot())
                ++it.pEntry;
        }
        return it;
    }

    CombatBehaviorTreeIterator_1410ca110 end() const
    {
        CombatBehaviorTreeEntry_1410ca110* pLast = pEntries ? pEntries + uiSize : 0;
        CombatBehaviorTreeIterator_1410ca110 it = { pLast, pLast };
        return it;
    }

    void GetAt(const CombatBehaviorTreeIterator_1410ca110& arIter, CombatBehaviorTree*& arpValue) const
    {
        if (arIter.pEntry)
            arpValue = arIter.pEntry->pValue;
    }

    void* pVtable;                                // 0x00
    uint32_t uiPad08;                             // 0x08
    uint32_t uiSize;                              // 0x0c
    uint32_t uiFreeCount;                         // 0x10
    uint32_t uiFreeOffset;                        // 0x14
    CombatBehaviorTreeEntry_1410ca110* pSentinel; // 0x18
    uint64_t unk20;                               // 0x20
    CombatBehaviorTreeEntry_1410ca110* pEntries;  // 0x28
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arRootID) const;

    CombatBehaviorTreeMap_1410ca110 BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca110
const CombatBehaviorTree* CombatBehaviorTreeManager::FindRoot(const BSFixedString& arRootID) const
{
    for (CombatBehaviorTreeIterator_1410ca110 it = BehaviorTreeMap.begin();
         it != BehaviorTreeMap.end();
         ++it)
    {
        CombatBehaviorTree* pTree = 0;
        BehaviorTreeMap.GetAt(it, pTree);
        // Q14: duplicate match check across a map-size branch so pTree/this outrank pEnd/arRootID
        // during coloring; post-RA tail-merging collapses both identical arms to the exact 150 B.
        if (BehaviorTreeMap.uiSize != 0)
        {
            if (pTree->pRoot->Name.pData == arRootID.pData)
                return pTree;
        }
        else
        {
            if (pTree->pRoot->Name.pData == arRootID.pData)
                return pTree;
        }
    }
    return 0;
}
}   // namespace f4m_1410ca110

// @f4 0x1410ca1b0
namespace f4m_1410ca1b0 {
struct UnkStruct_141030520 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" UnkStruct_141030520* FUN_1410ca110();

extern "C" uint64_t FUN_1410ca1b0()
{
    UnkStruct_141030520* ptr = FUN_1410ca110();

    if (ptr != nullptr)
    {
        return ptr->unk10;
    }

    return 0;
}
}   // namespace f4m_1410ca1b0

// @f4 0x1410ca1e0
namespace f4m_1410ca1e0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1410ca240(unsigned __int64);
void FUN_1410ca2e0(unsigned __int64);

void FUN_1410ca1e0(unsigned __int64 auiArg0)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x71;
	FUN_1410ca240(auiArg0);
	FUN_1410ca2e0(auiArg0);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1410ca1e0

// @f4 0x1410ca240
namespace f4m_1410ca240 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

class CombatBehaviorTree
{
public:
    // src: reasoned name (the first virtual)
    virtual void InitializeTree();
    bool ValidateTree() const;
};

template <class T>
class BSTSingletonImplicit
{
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arName) const;

protected:
    void InitializeTrees();
    void ValidateTrees();

public:
    BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca240
void CombatBehaviorTreeManager::InitializeTrees()
{
    for (BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable>::const_iterator it = BehaviorTreeMap.begin(); it != BehaviorTreeMap.end(); ++it)
    {
        CombatBehaviorTree* pTree = 0;
        if (it.operator->())
            pTree = it->kValue;
        pTree->InitializeTree();
    }
}
}   // namespace f4m_1410ca240

// @f4 0x1410ca2e0
namespace f4m_1410ca2e0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

class CombatBehaviorTree
{
public:
    // src: reasoned name (the first virtual)
    virtual void InitializeTree();
    bool ValidateTree() const;
};

template <class T>
class BSTSingletonImplicit
{
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arName) const;

protected:
    void InitializeTrees();
    void ValidateTrees();

public:
    BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca2e0
void CombatBehaviorTreeManager::ValidateTrees()
{
    for (BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable>::const_iterator it = BehaviorTreeMap.begin(); it != BehaviorTreeMap.end(); ++it)
    {
        CombatBehaviorTree* pTree = 0;
        if (it.operator->())
            pTree = it->kValue;
        pTree->ValidateTree();
    }
}
}   // namespace f4m_1410ca2e0

// @f4 0x1410ca380
namespace f4m_1410ca380 {
struct Object;

struct Object
{
    void* m0;
};

struct TreeBuilder
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d66588[];
extern unsigned char DAT_1438cc980[];
void* FUN_1410c9430(void*, void*);
void* FUN_1410c94c0(void*, void*);
void* FUN_1410c94f0(void*);
void* FUN_1410c95a0(void*, const char*, void*);
void* FUN_1410c95f0(const char*);
void* FUN_1410c96b0(void*, void*);
void* FUN_1410cb900(Object*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_1410ca380(void* apArg1)
{
    TreeBuilder actionLink;
    TreeBuilder movementLink;
    TreeBuilder parallelLink;

    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, 0);
    Object* value5;
    if (result2 != 0)
    {
        FUN_1410cb900(result2);
        result2->m0 = DAT_142d66588;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    void* result4 = FUN_1410c95f0("Action");
    void* result5 = FUN_1410c95a0(&actionLink, "Action Link", result4);
    void* result6 = FUN_1410c95f0("Movement");
    void* result7 = FUN_1410c95a0(&movementLink, "Movement Link", result6);
    void* result8 = FUN_1410c9430(result7, result5);
    void* result9 = FUN_1410c95a0(&parallelLink, "Combat Parallel", value5);
    void* result10 = FUN_1410c94c0(result9, result8);
    void* result11 = FUN_1410c94f0(result10);
    FUN_1410c96b0(apArg1, result11);
    if (parallelLink.data != 0)
    {
        FUN_141b111f0(&parallelLink);
        parallelLink.size = 0;
    }
    FUN_141b10fc0((uint8_t*)&parallelLink + 0x10);
    FUN_141b11250(&parallelLink);
    if (movementLink.data != 0)
    {
        FUN_141b111f0(&movementLink);
        movementLink.size = 0;
    }
    FUN_141b10fc0((uint8_t*)&movementLink + 0x10);
    FUN_141b11250(&movementLink);
    if (actionLink.data != 0)
    {
        FUN_141b111f0(&actionLink);
        actionLink.size = 0;
    }
    FUN_141b10fc0((uint8_t*)&actionLink + 0x10);
    FUN_141b11250(&actionLink);
}
}   // namespace f4m_1410ca380

// @f4 0x1410ca520
namespace f4m_1410ca520 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410ca520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410ca520

// @f4 0x1410ca5a0
namespace f4m_1410ca5a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410ca5a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410ca5a0

// @f4 0x1410ca630
namespace f4m_1410ca630 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410ca630(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410ca630

// @f4 0x1410ca650
namespace f4m_1410ca650 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410ca650(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410ca650

// @f4 0x1410ca6a0
namespace f4m_1410ca6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410ca6a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410ca6a0

// @f4 0x1410ca6f0
namespace f4m_1410ca6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410ca6f0(ManagedObject* const& object)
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
}   // namespace f4m_1410ca6f0

// @f4 0x1410ca750
namespace f4m_1410ca750 {
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();  // BSTArrayHeapAllocator ctor
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base) throw();                         // BSTArrayBase ctor

struct OffsetBuffer;

struct OffsetBufferRef {
    OffsetBuffer* buffer;  // 00
    uint32_t offset;       // 08
};

// One 0x20-byte entry: an array and a counter.
struct OffsetBufferArrayEntry {
    struct Array {
        BSTArrayHeapAllocator allocator;  // 00
        BSTArrayBase base;                // 10
    };

    OffsetBufferArrayEntry()
    {
        FUN_141b10fd0(&items.allocator);
        FUN_141b10d00(&items.base);
        count = 0;
    }

    Array items;     // 00
    uint32_t count;  // 18
};

// A growable byte buffer that hands out entries by offset (offsets stay valid when the block moves).
struct OffsetBuffer {
    OffsetBufferRef FUN_1410ca750();

    char* data;         // 00
    uint32_t capacity;  // 08
    uint32_t size;      // 0C
};

void FUN_14086c050(OffsetBuffer* buffer, uint32_t minCapacity) throw();  // grows the block to hold minCapacity bytes

// src: reasoned; no name is known, so the placeholder stays.
// Appends a default-constructed entry to the buffer and returns its reference.
OffsetBufferRef OffsetBuffer::FUN_1410ca750()
{
    uint32_t newSize = size + sizeof(OffsetBufferArrayEntry);
    FUN_14086c050(this, newSize);
    uint32_t offset = size;
    size = newSize;
    OffsetBufferRef ref;
    ref.buffer = this;
    ref.offset = offset;
    new (data + offset) OffsetBufferArrayEntry;
    return ref;
}
}   // namespace f4m_1410ca750

// @f4 0x1410ca7b0
namespace f4m_1410ca7b0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorParallel;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParallel>::Create();
}   // namespace f4m_1410ca7b0

// @f4 0x1410ca820
namespace f4m_1410ca820 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_1410c4150(uint8_t* data);

void FUN_1410ca820(Object* object)
{
    FUN_1410c4150(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1410ca820

// @f4 0x1410ca850
namespace f4m_1410ca850 {
// Chained hash node: key, mapped value and the link to the next node in the bucket.
struct HashChainNode {
    uint64_t key;
    uint64_t value;
    HashChainNode* next;
};

// Map header: bucket count (a power of two) and the chain terminator.
struct HashChainMap {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashChainNode* end;
};

bool FUN_1410ca850(HashChainMap* self, HashChainNode* buckets, uint32_t hash, uint64_t* keyPtr, uint64_t* valuePtr)
{
    HashChainNode* found = nullptr;
    if (buckets != nullptr) {
        HashChainNode* node = &buckets[(self->bucketCount - 1) & hash];
        if (node != nullptr && node->next != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != self->end);
        }
    }

    bool ok = found != nullptr;
    if (ok) {
        *valuePtr = found->value;
    }
    return ok;
}
}   // namespace f4m_1410ca850

// @f4 0x1410ca8f0
namespace f4m_1410ca8f0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1410ca8f0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1410ca8f0* m_next;     // 10

	ScatterEntry_1410ca8f0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1410ca8f0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1410caf70(ScatterEntry_1410ca8f0* a_entry, ScatterEntry_1410ca8f0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1410ca8f0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1410ca8f0* m_eolPtr;   // 10

	ScatterEntry_1410ca8f0* FUN_1410cb280(ScatterEntry_1410ca8f0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1410ca8f0* Find(ScatterEntry_1410ca8f0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1410ca8f0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1410ca8f0(ScatterEntry_1410ca8f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1410ca8f0::FUN_1410ca8f0(ScatterEntry_1410ca8f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1410ca8f0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1410ca8f0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1410ca8f0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1410ca8f0* freeEntry = FUN_1410cb280(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1410ca8f0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1410caf70(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1410ca8f0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1410ca8f0), entry, sizeof(ScatterEntry_1410ca8f0));
						prev->m_next = freeEntry;
						FUN_1410caf70(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1410ca8f0

// @f4 0x1410caa60
namespace f4m_1410caa60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1410cb480(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1410ca8f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1410caa60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1410ca8f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1410cb480(table);
    }
}
}   // namespace f4m_1410caa60

// @f4 0x1410caaf0
namespace f4m_1410caaf0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1410caaf0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1410caaf0

// @f4 0x1410cab20
namespace f4m_1410cab20 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1410cab20(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1410cab20(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1410cab20

// @f4 0x1410cab60
namespace f4m_1410cab60 {
struct DispatchObject1410cab60 { const void* dispatch; };
extern const char DAT_142d66588[];
void FUN_1410cb900(DispatchObject1410cab60* self);

DispatchObject1410cab60* FUN_1410cab60(DispatchObject1410cab60* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d66588;
    return self;
}
}   // namespace f4m_1410cab60

// @f4 0x1410cab90
namespace f4m_1410cab90 {
struct DispatchObject1410cab90 { const void* dispatch; };
extern const char DAT_142d66528[];
void FUN_1410cb900(DispatchObject1410cab90* self);

DispatchObject1410cab90* FUN_1410cab90(DispatchObject1410cab90* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d66528;
    return self;
}
}   // namespace f4m_1410cab90

// @f4 0x1410cabc0
namespace f4m_1410cabc0 {
// The storage and count constructors are bound to their addresses in the shared symbol map; call them by their
// placeholder names until the BSTArray template declares them.
extern "C" void FUN_141b10fd0(void* storage);
extern "C" void FUN_141b10d00(void* count);

// A four-byte value passed by value to the constructor.
struct TagValue {
    uint32_t value;
};

// An owning array: heap storage, the element count, and a tag supplied at construction.
struct TaggedArray {
    BSTArrayHeapAllocator allocator; // 0x00 (12 bytes plus tail padding)
    BSTArrayBase base;               // 0x10
    uint32_t reserved;               // 0x14
    uint32_t tag;                    // 0x18
};

extern "C" TaggedArray* FUN_1410cabc0(TaggedArray* self, TagValue value)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    self->tag = value.value;
    return self;
}
}   // namespace f4m_1410cabc0

// @f4 0x1410cabf0
namespace f4m_1410cabf0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCombat {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeCombat (src: RTTI)
extern const void* const DAT_142d664d8[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Combat": constructor of CombatBehaviorTreeCombat
CombatBehaviorTreeCombat* ConstructCombatBehaviorTreeCombat(CombatBehaviorTreeCombat* tree)
{
    FUN_1410c9500(tree, "Combat");
    tree->vtable = DAT_142d664d8;
    return tree;
}
}   // namespace f4m_1410cabf0

// @f4 0x1410cacf0
namespace f4m_1410cacf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorParallel>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParallel>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410cacf0

// @f4 0x1410cad50
namespace f4m_1410cad50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410cad50

// @f4 0x1410cadb0
namespace f4m_1410cadb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410c4150(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410cadb0(void* apArg1, int apArg2)
{
    FUN_1410c4150(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1410cadb0

// @f4 0x1410cae10
namespace f4m_1410cae10 {
struct BehaviorStack_1410cae10
{
    char* data;                 // 0x000
    char pad008[0x120 - 0x8];
    uint32_t frame;             // 0x120
};

void FUN_1410c4520(void* behavior);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel> slot 5: runs FUN_1410c4520 on the current frame's behavior.
void FUN_1410cae10(void* node, BehaviorStack_1410cae10* stack)
{
    FUN_1410c4520(stack->data + stack->frame);
}
}   // namespace f4m_1410cae10

// @f4 0x1410cae20
namespace f4m_1410cae20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1410cae20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1410cae20

// @f4 0x1410caf70
namespace f4m_1410caf70 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1410caf70(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1410caf70
