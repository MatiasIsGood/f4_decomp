// src/f4staging/f4blk_141720000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14172faa0
namespace f4m_14172faa0 {
namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
};

class hkbStateMachine
{
public:
    struct TimeInterval
    {
        unsigned int uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C;
    };

    class TransitionInfo
    {
    public:
        TimeInterval unknown00, unknown10;
        void* pUnknown20;
        void* pUnknown28;
        int iEventID, iToStateID;
        unsigned int uiUnknown38, uiUnknown3C, uiUnknown40;
    };
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        void* pUnknown00;
        hkbBehaviorGraph* pBehavior;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        int iUnknown28, iUnknown2C;
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> machineInfoA;
        hkArray<int> unknown20;
        hkPointerMap<hkbStateMachine*, int> machineIndexMap;
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
};

class BSBehaviorGraphSwapSingleton
{
public:
    int GetInternalEventID(const hkbBehaviorGraph&, hkbBehaviorGraph&, int);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;  // pinstanceS

namespace
{
// src: PC_PDB_2019 0x14172faa0
void ValidateTransitionIndex(const hkbBehaviorGraph& arRootBehaviorC,
    hkbStateMachine& arStateMachineTemplate,
    const hkArray<hkbStateMachine::TransitionInfo>& arTransitionInfoAC,
    const BSFixedString& arEventNameC, int aToStateID,
    const BSTHashMap<BSFixedString, int>& arEventToID, short& arTransitionIndex)
{
    const hkbBehaviorGraph::GlobalTransitionData* transitionData = arRootBehaviorC.getGlobalTransitionData();
    if (!transitionData)
        return;
    hkRefPtr<const hkbBehaviorGraph::GlobalTransitionData> data = transitionData;
    int eventID;
    if (!arEventToID.GetAt(arEventNameC, eventID))
        return;

    int index = data->machineIndexMap.getWithDefault(&arStateMachineTemplate, -1);
    if (index >= 0 && index < data->machineInfoA.getSize())
    {
        hkbBehaviorGraph* behavior = data->machineInfoA[index].pBehavior;
        if (behavior)
            eventID = DAT_145a58600->GetInternalEventID(arRootBehaviorC, *behavior, eventID);
    }

    if (eventID == -1 || (arTransitionIndex >= 0 && arTransitionIndex < arTransitionInfoAC.getSize()
        && arTransitionInfoAC[arTransitionIndex].iEventID == eventID))
        return;

    bool found = false;
    for (unsigned short i = 0; i < arTransitionInfoAC.getSize() && !found; ++i)
    {
        if (arTransitionInfoAC[i].iEventID == eventID)
        {
            arTransitionIndex = i;
            found = aToStateID == arTransitionInfoAC[i].iToStateID;
        }
    }
}
}
}   // namespace f4m_14172faa0
