// src/f4staging/f4blk_1408a0000_4_o2_mbstarrayheap-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1408a4de0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1408a4de0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1408a4de0 (the BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,
// BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllocator<
// BSTScatterTableEntry<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<
// <lambda_882714d8ed59076d6e645379e08219d5> > instantiation, written under FUN_1408a4de0; the aFunctor parameter name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases and layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSNavmeshInfo;
class CombatPathingRequest;

// src: PDB 1.10.155 (members, the size, 0x14)
struct StaticAvoidNode
{
    NiPoint3 Location;
    float fRadius;
    unsigned int uiFlags;
};

// src: PDB 1.10.155 (enumerators)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1,
        AVOID_NODE_SPHERE_ACTOR = 2,
        AVOID_NODE_SPHERE_TARGET = 3,
        AVOID_NODE_SPHERE_THREAT = 4,
        AVOID_NODE_SPHERE_OBSTACLE = 5
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;       // 00
    NiPoint3 Point2;       // 0c
    float fRadius;         // 18
    float fCost;           // 1c
    AVOID_NODE_TYPE eType; // 20
};

// src: PDB 1.10.155 (the size, 0x168)
class CombatPathingRequest
{
public:
    void AddAvoidNode(const BSPathingAvoidNode& arAvoidNode);

    uint8_t unknown000[0x168];
};

extern SettingT<GameSettingCollection> fCombatPathingObstacleAvoidNodeCost;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// It is the lambda of CombatController::SetupPathingRequest, at namespace scope; its call operator runs inside the
// FUN_1408a4de0 instance below.
// src: PDB 1.10.155 (the captured member and its kind, the call operator and its parameter)
class lambda_af896bd3fc35f658b9035dded5107d10
{
public:
    lambda_af896bd3fc35f658b9035dded5107d10(CombatPathingRequest*& apRequestArg) : apRequest(apRequestArg) {}

    BSContainer::ForEachResult operator()(const StaticAvoidNode& arAvoidNode) const
    {
        if (arAvoidNode.uiFlags & 1)
        {
            BSPathingAvoidNode avoidNode(arAvoidNode.Location, arAvoidNode.fRadius,
                                         fCombatPathingObstacleAvoidNodeCost.uValue.f,
                                         BSPathingAvoidNode::AVOID_NODE_SPHERE_OBSTACLE);
            apRequest->AddAvoidNode(avoidNode);
        }
        return BSContainer::Continue;
    }

    CombatPathingRequest*& apRequest;
};

// src: PDB 1.10.155 (class template, members, operator!=, operator* and operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (members, the size, 0x20)
struct StaticAvoidNodeArray
{
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    const BSNavmeshInfo& rNavmeshInfo;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// It is the lambda inside StaticAvoidNodeManager::ForEachAvoidNode's lambda, at namespace scope; its call operator
// runs inside the FUN_1408a4de0 instance below.
// src: PDB 1.10.155 (the captured member and its kind, the call operator and its parameter)
class lambda_67d7e98fb3348dfea6a72595baf21870
{
public:
    lambda_67d7e98fb3348dfea6a72595baf21870(const lambda_af896bd3fc35f658b9035dded5107d10& arFunctorArg)
        : arFunctor(arFunctorArg)
    {
    }

    BSContainer::ForEachResult operator()(const StaticAvoidNode& arAvoidNode) const { return arFunctor(arAvoidNode); }

    const lambda_af896bd3fc35f658b9035dded5107d10& arFunctor;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// It is the lambda of StaticAvoidNodeManager::ForEachAvoidNode, at namespace scope; its call operator runs inside
// the FUN_1408a4de0 instance below.
// src: PDB 1.10.155 (the captured members and their kinds, the call operator and its parameter)
class lambda_882714d8ed59076d6e645379e08219d5
{
public:
    lambda_882714d8ed59076d6e645379e08219d5(BSContainer::ForEachResult& eresultArg,
                                             const lambda_af896bd3fc35f658b9035dded5107d10& arFunctorArg)
        : eresult(eresultArg), arFunctor(arFunctorArg)
    {
    }

    BSContainer::ForEachResult operator()(const BSNavmeshInfo*, StaticAvoidNodeArray* apAvoidNodeArray) const
    {
        eresult = apAvoidNodeArray->AvoidNodes.ForEach(lambda_67d7e98fb3348dfea6a72595baf21870(arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_af896bd3fc35f658b9035dded5107d10& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage> AvoidNodeEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>,
                              BSTScatterTableHeapAllocator<AvoidNodeEntry>, 8>
    AvoidNodeTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther);
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over StaticAvoidNodeManager::ForEachAvoidNode's lambda (src: PDB 1.10.155):
    // the one instance this unit defines; it is written under its FUN_ name.
    void FUN_1408a4de0(const lambda_882714d8ed59076d6e645379e08219d5& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::FUN_1408a4de0(const lambda_882714d8ed59076d6e645379e08219d5& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<AvoidNodeTraits>::FUN_1408a4de0(const lambda_882714d8ed59076d6e645379e08219d5& aFunctor) const;
}   // namespace f4m_1408a4de0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
