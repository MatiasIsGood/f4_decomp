// src/f4staging/f4blk_142840000_8_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142848280
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_142848280 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x142848280 (the BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,
 // unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,
 // BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,
 // BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<<lambda_992ea5f00aaa6c4eeb0101bc7f108112> >
 // instantiation, written under FUN_142848280; the aFunctor parameter name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases and layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSGraphics
{
    class TriShape;
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters)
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
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the index operators with their parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (class, nested struct ShapeData and struct GeomData, the members used, at their offsets,
// and the size, 0xb0; the other ranges are gaps named by their offset)
class BSPackedCombinedGeomDataExtra
{
public:
    struct GeomData;
    struct ShapeData
    {
        GeomData* pGeomDataA;      // 00
        unsigned int uiPrims[3];   // 08
        unsigned int uiOffsets[3]; // 14
        unsigned int uiVerts;      // 20
    };

    uint8_t unknown000[0x78];
    BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator> ShapeDataA; // 78
    unsigned __int64 uiVertexDesc;                                                        // 90
    unsigned int uiTotalVerts;                                                            // 98
    unsigned int uiTotalPrims;                                                            // 9c
    float fExtraLeafAnimDatas[2];                                                         // a0
    bool bOwnShapeData;                                                                   // a8
};

// src: PDB 1.10.155 (namespace-scope class, the nested struct ShapeID and the nested class Builder with
// AddShape and its parameters, the size, 0x90)
class BSStaticTriShapeDB
{
public:
    struct ShapeID
    {
        unsigned int FileID; // 00
        unsigned int Offset; // 04
    };

    class Builder
    {
    public:
        bool AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes,
                      ShapeID& aOutID);

        uint8_t unknown000[0x90];
    };
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0xb8)
class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra
{
public:
    BSStaticTriShapeDB::ShapeID* pGeomDataIDA; // b0
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0xa8)
class BSPackedSharedGeometryBuilder : public BSStaticTriShapeDB::Builder
{
public:
    uint8_t unknown090[0x10];
    bool bAnyFailure; // a0
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of BSPackedSharedGeometryBuilder::Build, at namespace scope; its call operator runs inside
// the FUN_142848280 instance below.
// src: PDB 1.10.155 (the captured members and their kinds, the constructor with its parameters, the call
// operator with its parameters, the size, 0x20)
class lambda_ca936b5738360cb17933ef7de376444a
{
public:
    lambda_ca936b5738360cb17933ef7de376444a(BSPackedSharedGeometryBuilder* _This, bool& _Bsuccess,
                                             BSPackedCombinedSharedGeomDataExtra& _AExtra, unsigned int& _OffsetIndex)
        : __this(_This), bsuccess(_Bsuccess), aExtra(_AExtra), offsetIndex(_OffsetIndex)
    {
    }

    BSContainer::ForEachResult operator()(BSGraphics::TriShape* apShape,
                                          const BSPackedCombinedGeomDataExtra::ShapeData& arData) const
    {
        // Q14: the summed prims count, kept for the bytes (the PDB lists no such local)
        unsigned int aTotalPrims = arData.uiPrims[0] + arData.uiPrims[1] + arData.uiPrims[2];
        bsuccess = __this->AddShape(apShape, arData.uiVerts, aTotalPrims * 3,
                                     aExtra.pGeomDataIDA[offsetIndex]);
        ++offsetIndex;
        return bsuccess ? BSContainer::Continue : BSContainer::Stop;
    }

    BSPackedSharedGeometryBuilder* __this;                            // 00
    bool& bsuccess;                                                   // 08
    BSPackedCombinedSharedGeomDataExtra& aExtra;                      // 10
    unsigned int& offsetIndex;                                        // 18
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of BSPackedCombinedGeomDataExtra::ForEachSrcShape, at namespace scope; its call operator
// runs inside the FUN_142848280 instance below.
// src: PDB 1.10.155 (the captured members and their kinds, the constructor with its parameters, the call
// operator with its parameters, the size, 0x10)
class lambda_992ea5f00aaa6c4eeb0101bc7f108112
{
public:
    lambda_992ea5f00aaa6c4eeb0101bc7f108112(const BSPackedCombinedGeomDataExtra* _This,
                                            const lambda_ca936b5738360cb17933ef7de376444a& _AFunctor)
        : __this(_This), aFunctor(_AFunctor)
    {
    }

    BSContainer::ForEachResult operator()(BSGraphics::TriShape* apShape, unsigned int aShapeDataIndex) const
    {
        return aFunctor(apShape, __this->ShapeDataA[aShapeDataIndex]);
    }

    const BSPackedCombinedGeomDataExtra* __this;                       // 00
    const lambda_ca936b5738360cb17933ef7de376444a& aFunctor;           // 08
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

typedef BSTScatterTableEntry<BSGraphics::TriShape*, unsigned int, BSTScatterTableDefaultKVStorage> SrcShapeEntry;
typedef BSTScatterTableTraits<BSGraphics::TriShape*, unsigned int, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape*>,
                              BSTScatterTableHeapAllocator<SrcShapeEntry>, 8>
    SrcShapeTraits;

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
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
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
    // BSTScatterTableBase<...>::ForEachImpl over BSPackedCombinedGeomDataExtra::ForEachSrcShape's lambda
    // (src: PDB 1.10.155): the one instance this unit defines; it is written under its FUN_ name.
    void FUN_142848280(const lambda_992ea5f00aaa6c4eeb0101bc7f108112& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::FUN_142848280(const lambda_992ea5f00aaa6c4eeb0101bc7f108112& aFunctor) const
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

template void BSTScatterTableBase<SrcShapeTraits>::FUN_142848280(const lambda_992ea5f00aaa6c4eeb0101bc7f108112& aFunctor) const;
}   // namespace f4m_142848280
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
