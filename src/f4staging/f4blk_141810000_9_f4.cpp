// src/f4staging/f4blk_141810000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141819bb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141819bb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct VertexNode_141819bb0 {
    VertexNode_141819bb0* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct Inner_141819bb0 {
    char pad[0x30];
    VertexNode_141819bb0* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;
};

struct Obj_141819bb0 {
    char pad[0x10];
    Inner_141819bb0* m_inner;

    void FUN_141819bb0(const hkVector4f& dir, hkVector4f& out);
};

void Obj_141819bb0::FUN_141819bb0(const hkVector4f& dir, hkVector4f& out) {
    Inner_141819bb0* inner = m_inner;
    if (inner->m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(inner->m_numVerts);
        for (VertexNode_141819bb0* n = inner->m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, inner->m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(inner->m_transposed, dir, out);
}
}   // namespace f4m_141819bb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
