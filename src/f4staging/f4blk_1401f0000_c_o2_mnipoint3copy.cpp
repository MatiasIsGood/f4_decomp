// src/f4staging/f4blk_1401f0000_c_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"
#include "TESObjectREFR.h"

// @f4 0x1401fc910
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1401fc910 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;
struct ReferenceBoundsMethods {
    void* beforeGet3D[140];
    NiAVObject* (*get3D)(const TESObjectREFR*);
    void* beforeBounds[6];
    // Both by-value point returns use caller storage in the second argument.
    NiPoint3* (*getBoundMin)(const TESObjectREFR*, NiPoint3*);
    NiPoint3* (*getBoundMax)(const TESObjectREFR*, NiPoint3*);
};
struct BodyBoundsVisitor {
    hkAabb& body;
    hkAabb& bounds;
};
extern float FUN_140408390(const TESObjectREFR*);
extern unsigned FUN_14022b1b0(NiAVObject*, const BodyBoundsVisitor&);
extern const __m128 DAT_142c66ab0, DAT_142c66aa0, DAT_143828570, DAT_1458e0a10;
extern float DAT_1458df638;
extern const __m128 DAT_142c49380;
extern const __m128i DAT_142c48f50;
static inline void SetMagPoint(hkVector4f &curPoint, hkVector4f &out, float x, float y) {
    curPoint(0) = x;
    curPoint(1) = y;
    out = curPoint;
}

// src: PC_PDB_2019 0x1401fc910
void BuildMagPoints(TESObjectREFR& arRefr, const NiPoint3& arCurLoc, const NiPoint3& arCurRot,
                    unsigned auiMagPointASize, hkVector4f* arMagPointA) {
    hkAabb aabb;
    aabb.m_min.m_quad = DAT_142c66ab0;
    aabb.m_max.m_quad = DAT_142c66aa0;
    const ReferenceBoundsMethods* const* methods = reinterpret_cast<const ReferenceBoundsMethods* const*>(&arRefr);
    if (FUN_140408390(&arRefr) > 0.0f) {
        NiPoint3 result;
        const NiPoint3& lo = *(*methods)->getBoundMin(&arRefr, &result);
        aabb.m_min(0) = DAT_1458df638 * lo.x;
        aabb.m_min(1) = DAT_1458df638 * lo.y;
        aabb.m_min(2) = DAT_1458df638 * lo.z;
        aabb.m_min(3) = 0.0f;
        const NiPoint3& hi = *(*methods)->getBoundMax(&arRefr, &result);
        aabb.m_max(0) = DAT_1458df638 * hi.x;
        aabb.m_max(1) = DAT_1458df638 * hi.y;
        aabb.m_max(2) = DAT_1458df638 * hi.z;
        aabb.m_max(3) = 0.0f;
    } else {
        hkAabb body;
        BodyBoundsVisitor transformBodyAABB = {body, aabb};
        FUN_14022b1b0((*methods)->get3D(&arRefr), transformBodyAABB);
    }
    hkVector4f mid;
    mid.m_quad = _mm_mul_ps(_mm_add_ps(aabb.m_max.m_quad, aabb.m_min.m_quad), DAT_143828570);
    const hkVector4f& lo = aabb.m_min;
    const hkVector4f& hi = aabb.m_max;
    hkVector4f curPoint;
    curPoint(2) = hi(2);
    SetMagPoint(curPoint, arMagPointA[0], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[1], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[2], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[3], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[4], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[5], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[6], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[7], lo(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[8], mid(0), mid(1));
    curPoint(2) = mid(2);
    SetMagPoint(curPoint, arMagPointA[9], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[10], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[11], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[12], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[13], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[14], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[15], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[16], lo(0), lo(1));
    curPoint(2) = lo(2);
    SetMagPoint(curPoint, arMagPointA[17], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[18], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[19], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[20], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[21], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[22], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[23], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[24], lo(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[25], mid(0), mid(1));
    NiTransform niTransf;
    niTransf.m_fScale = 1.0f;
    niTransf.m_Translate = arCurLoc;
    niTransf.m_Rotate.FromEulerAnglesZXY(arCurRot.z, arCurRot.x, arCurRot.y);
    hkTransformf hkTransf;
    hkTransf.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(niTransf.m_Rotate.m_pEntry[0].m_pt), DAT_142c49380);
    hkTransf.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(niTransf.m_Rotate.m_pEntry[1].m_pt), DAT_142c49380);
    hkTransf.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(niTransf.m_Rotate.m_pEntry[2].m_pt), DAT_142c49380);
    niTransf.m_fScale = 1.0f;
    __m128 scaled = _mm_mul_ps(_mm_load_ps(&niTransf.m_Translate.x), DAT_1458e0a10);
    _mm_store_si128(reinterpret_cast<__m128i*>(&hkTransf.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(scaled), DAT_142c48f50));
    for (unsigned i = 0; i < auiMagPointASize; ++i)
        arMagPointA[i].setTransformedPos(hkTransf, arMagPointA[i]);
}
}   // namespace f4m_1401fc910
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
