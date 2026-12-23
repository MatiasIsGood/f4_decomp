// src/f4staging/f4blk_140740000_4_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140744120
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140744120 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiMatrix3 {
public:
    float entry[3][4];
    static void TransformVertices(const NiMatrix3&, const NiPoint3&, unsigned, const NiPoint3*, NiPoint3*);
};
class NiTransform { public: NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct BSNavmeshVertex { NiPoint3 location; };
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
template <class T, class Allocator> class BSTArray;

class BSTIteratorBase { public: ~BSTIteratorBase() {} };
template <class T> class BSTArrayIterator : public BSTIteratorBase {
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    T* pEntry;
};

template <> class BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<BSNavmeshVertex> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : (BSNavmeshVertex*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (BSNavmeshVertex*)data + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace {
struct Transformer {
    const NiTransform& kTransform;
    BSContainer::ForEachResult operator()(BSNavmeshVertex& arVertex)
    {
        NiPoint3 kScaled(arVertex.location.x, arVertex.location.y, arVertex.location.z); kScaled *= kTransform.scale;
        NiMatrix3::TransformVertices(kTransform.rotate, kTransform.translate, 1, &kScaled, &arVertex.location);
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140744120
template BSContainer::ForEachResult BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::ForEach<Transformer>(Transformer&);
}   // namespace f4m_140744120
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
