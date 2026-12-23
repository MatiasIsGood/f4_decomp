// src/f4staging/f4blk_142510000_9_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

// @f4 0x1425197c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1425197c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSPathingAvoidNode {
  public:
    enum AVOID_NODE_TYPE : int { AVOID_POINT = 0, AVOID_SEGMENT = 1 };
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

template <class T, class Allocator> class BSTArrayRefCounted : public BSTArray<T, Allocator> {
  public:
    unsigned int m_uiRefCount;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
  public:
    float ComputeCenter(const NiPoint3 &arStartPoint, NiPoint3 &arCenter) const;
};

static __forceinline NiPoint3 ClosestPoint(const BSPathingAvoidNode &rNode, const NiPoint3 &arStartPoint,
                                           const NiPoint3 &point) {
    if (rNode.eType != BSPathingAvoidNode::AVOID_SEGMENT)
        return point;
    NiPoint3 direction = rNode.Point2 - point;
    const float fDot = (arStartPoint - point).Dot(direction);
    if (fDot >= 0.0f) {
        if (fDot > direction.Dot(direction)) {
            return rNode.Point2;
        } else {
            const float fLength = direction.UnitizeGetLength();
            direction *= fDot;
            const float fInverse = 1.0f / fLength;
            NiPoint3 projected;
            projected = direction * fInverse + point;
            return projected;
        }
    }
    return point;
}

// src: PC_PDB_2019 0x1425197c0
float BSPathingAvoidNodeArray::ComputeCenter(const NiPoint3 &arStartPoint, NiPoint3 &arCenter) const {
    arCenter = NiPoint3::ZERO;
    float fTotalCost = 0.0f;
    float fTotalRadius = 0.0f;
    const unsigned int uiSize = size;
    if (uiSize) {
        for (unsigned int i = 0; i < uiSize; ++i) {
            const BSPathingAvoidNode &rNode = static_cast<const BSPathingAvoidNode *>(data)[i];
            const float &fCost = rNode.fCost;
            const float fWeight = fCost;
            NiPoint3 point = rNode.Point1;
            point = ClosestPoint(rNode, arStartPoint, point);
            NiPoint3 addend = point * fCost;
            arCenter += addend;
            fTotalCost += fWeight;
            fTotalRadius += rNode.fRadius;
        }
        const float fInverse = 1.0f / fTotalCost;
        arCenter *= fInverse;
    }
    return fTotalRadius;
}
}   // namespace f4m_1425197c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
