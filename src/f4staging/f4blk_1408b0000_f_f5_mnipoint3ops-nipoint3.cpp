// src/f4staging/f4blk_1408b0000_f_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

// @f4 0x1408bfc40
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408bfc40 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

class Actor;

template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(hNull.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return iBits != arHandle.iBits; }

    unsigned int iBits;
    static const BSUntypedPointerHandle<V0, V1> hNull;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T0, class T1>
struct BSTTuple
{
    BSTTuple() : First(), Second() {}
    BSTTuple(const T0& arFirst, const T1& arSecond) : First(arFirst), Second(arSecond) {}

    BSTTuple& operator=(const BSTTuple& rhs)
    {
        if (&rhs != this)
        {
            First = rhs.First;
            Second = rhs.Second;
        }
        return *this;
    }

    T0 First;
    T1 Second;
};

class CombatPosition
{
public:
    CombatPosition() {}
    CombatPosition(const NiPoint3& arLocation, float afRadius) : Location(arLocation), fRadius(afRadius) {}

    const NiPoint3& QLocation() const { return Location; }
    float QRadius() const { return fRadius; }

    bool CheckOverlap(const CombatPosition& arPosition) const
    {
        NiPoint3 kDiff = Location - arPosition.Location;
        float fDistSq = kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z;
        // Q14: reuse kDiff.z for the combined radius so the squared distance finishes in three scratch XMM registers without spilling xmm11
        kDiff.z = fRadius + arPosition.fRadius;
        return fDistSq < kDiff.z * kDiff.z;
    }

    NiPoint3 Location;
    float fRadius;
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry : protected BSTScatterTableDefaultKVStorage<TLookup, TStored>
{
    using BSTScatterTableDefaultKVStorage<TLookup, TStored>::Key;
    using BSTScatterTableDefaultKVStorage<TLookup, TStored>::Value;

    BSTScatterTableEntry* pNext;
};

template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        // Q14: non-trivial empty destructor produces the conditional temporary flag in short-circuit && loop tests
        ~ConstIterator() {}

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

    static bool IsEmptySlot(EntryType* apCurr, const EntryType* apEnd) { return apCurr < apEnd && apCurr->pNext == 0; }

    ConstIterator begin() const
    {
        EntryType* pCurr = 0;
        EntryType* pEnd = 0;
        if (pTable)
        {
            pCurr = pTable;
            pEnd = pTable + this->uiSize;
            // Q14: helper predicate keeps the initial skip loop un-inverted
            while (IsEmptySlot(pCurr, pEnd))
            {
                ++pCurr;
            }
        }
        return ConstIterator(pCurr, pEnd);
    }

    ConstIterator end() const
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(pEnd, pEnd);
    }

    EntryType* pTable;
};

template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage<TLookup, TStored>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    using TTraits::TableType::begin;
    using TTraits::TableType::end;

    void GetNext(ConstIterator& aWhere, typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        if (aWhere.pCurr)
        {
            aKey = aWhere.pCurr->Key;
            aValue = aWhere.pCurr->Value;
        }
        ++aWhere;
    }
};

template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    enum POSITION
    {
        PRIMARY = 0,
        SECONDARY = 1,
        POSITION_COUNT = 2
    };

    class Key : public BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, POSITION>
    {
    public:
        Key() {}
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return First; }
        POSITION QPosition() const { return Second; }
    };

    bool CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afActorRadius, const NiPoint3& arLocation) const;

    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable> Map;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1408bfc40
bool CombatPositionMap::CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afActorRadius, const NiPoint3& arLocation) const
{
    bool bResult = true;
    CombatPosition checkPosition(arLocation, fCombatPositionRadiusBuffer.Float() + afActorRadius);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable>::ConstIterator iter = Map.begin();
    while (bResult && iter != Map.end())
    {
        Key positionKey;
        CombatPosition reservedPosition;
        Map.GetNext(iter, positionKey, reservedPosition);
        if (positionKey.QActor() != ahActor)
        {
            if (reservedPosition.CheckOverlap(checkPosition))
            {
                bResult = false;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1408bfc40
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
