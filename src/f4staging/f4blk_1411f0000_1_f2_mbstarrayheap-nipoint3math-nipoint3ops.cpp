// src/f4staging/f4blk_1411f0000_1_f2_mbstarrayheap-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1411f10d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1411f10d0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
} // namespace BSContainer

class BSNavmeshInfo;

// src: PDB 1.10.155 (members, the size, 0x14)
struct StaticAvoidNode
{
    NiPoint3 Location;
    float fRadius;
    unsigned int uiFlags;
};

// src: PDB 1.10.155 (the captured members and their kinds, the call operator and its parameter)
struct lambda_e9f2ec19a750afb90d69d68b2b6cd245
{
    lambda_e9f2ec19a750afb90d69d68b2b6cd245(const NiPoint3 &location, float &radius)
        : arLocation(location), afRadius(radius)
    {
    }

    BSContainer::ForEachResult operator()(const StaticAvoidNode &arAvoidNode) const
    {
        const NiPoint3 kDiff = arLocation - arAvoidNode.Location;
        const float fSqrLength = kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z;
        if (fSqrLength < arAvoidNode.fRadius * arAvoidNode.fRadius &&
            sqrtf(fSqrLength) + arAvoidNode.fRadius > afRadius)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    const NiPoint3 &arLocation;
    float &afRadius;
};

// src: PDB 1.10.155 (class template, members, operator!=, operator* and operator++)
template <class T> class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator> friend class BSTArray;

  public:
    bool operator!=(const BSTArrayConstIterator &arOther) const
    {
        return pCurrent != arOther.pCurrent;
    }
    const T &operator*() const
    {
        return *pCurrent;
    }
    BSTArrayConstIterator &operator++()
    {
        ++pCurrent;
        return *this;
    }

  protected:
    BSTArrayConstIterator(const T *apItem) : pCurrent(apItem)
    {
    }

    const T *pCurrent;
};

// src: PDB 1.10.155 (class template over the array allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator> class BSTArray : protected TAllocator, public BSTArrayBase
{
  public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T *>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T *>(this->QBuffer()) + size);
    }

    template <class TFunctor> BSContainer::ForEachResult ForEach(const TFunctor &functor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            if (functor(*iter) == BSContainer::Stop)
            {
                result = BSContainer::Stop;
                break;
            }
        }
        return result;
    }
};

// src: PDB 1.10.155 (members, the size, 0x20)
struct StaticAvoidNodeArray
{
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    const BSNavmeshInfo &rNavmeshInfo;
};

// src: PDB 1.10.155 (the captured member and its kind, the call operator and its parameter)
struct lambda_a9339ce2bcea7d1e2378343965cdf82e
{
    lambda_a9339ce2bcea7d1e2378343965cdf82e(const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &functor)
        : arFunctor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const StaticAvoidNode &arAvoidNode) const
    {
        return arFunctor(arAvoidNode);
    }

    const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &arFunctor;
};

// src: PDB 1.10.155 (the captured members and their kinds, the call operator and its parameter)
struct lambda_e605f7e88eeafd74738f9b7dda47583c
{
    lambda_e605f7e88eeafd74738f9b7dda47583c(BSContainer::ForEachResult &result,
                                            const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &functor)
        : eresult(result), arFunctor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const BSNavmeshInfo *, StaticAvoidNodeArray *apAvoidNodeArray) const
    {
        eresult = apAvoidNodeArray->AvoidNodes.ForEach(lambda_a9339ce2bcea7d1e2378343965cdf82e(arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult &eresult;
    const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored> struct BSTScatterTableDefaultKVStorage
{
    const TLookup &QKey() const
    {
        return Key;
    }
    const TStored &QValue() const
    {
        return Value;
    }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup> struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry> struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup &QKey() const
    {
        return TStorage<TLookup, TStored>::QKey();
    }
    const TStored &QValue() const
    {
        return TStorage<TLookup, TStored>::QValue();
    }

    BSTScatterTableEntry *pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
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
template <class TTraits> class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
  public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType *pTerminator;
};

typedef BSTScatterTableEntry<const BSNavmeshInfo *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>
    AvoidNodeEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo *>,
                              BSTScatterTableHeapAllocator<AvoidNodeEntry>, 8>
    AvoidNodeTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
  public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the
    // increment)
    struct ConstIterator
    {
        ConstIterator(EntryType *apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pEnd = apTable + auiSize;
                pCurr = apTable;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType *apCurr, const EntryType *apEnd) : pCurr(apCurr), pEnd(apEnd)
        {
        }
        ConstIterator(const ConstIterator &arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd)
        {
        }
        bool IsEmptySlot() const
        {
            return pCurr < pEnd && pCurr->pNext == 0;
        }
        bool operator!=(const ConstIterator &arOther) const
        {
            return pCurr != arOther.pCurr;
        }
        const ConstIterator &operator++()
        {
            // Q14: Advance before testing each slot, including the first.
            while (++pCurr < pEnd && !pCurr->pNext)
            {
            }
            return *this;
        }

        EntryType *pCurr;
        const EntryType *pEnd;
    };

  protected:
    template <class TFunctor> void ForEachImpl(const TFunctor &aFunctor) const;

  public:
    EntryType *pTable;
};

// src: PC_PDB_2019 0x1411f10d0
template <>
template <>
void BSTScatterTableBase<AvoidNodeTraits>::ForEachImpl<lambda_e605f7e88eeafd74738f9b7dda47583c>(
    const lambda_e605f7e88eeafd74738f9b7dda47583c &aFunctor) const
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
}   // namespace f4m_1411f10d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
