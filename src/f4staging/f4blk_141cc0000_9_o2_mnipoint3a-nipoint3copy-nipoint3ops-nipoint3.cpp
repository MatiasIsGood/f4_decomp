// src/f4staging/f4blk_141cc0000_9_o2_mnipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "NiRefObject.h"

// @f4 0x141cc9d20
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cc9d20 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiObject : public NiRefObject {};

class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};

class BSOcclusionShape : public NiObject {
public:
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    int kCullResult;
    bool bDirtyVertices;
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane *pLinkedPlanes[4];

    void UpdateVertices();
};

static inline __m128 packed(NiPoint3 p) {
    // The cached corners use only the three spatial components.
    __m128 value;
    value.m128_f32[0] = p.x;
    value.m128_f32[1] = p.y;
    value.m128_f32[2] = p.z;
    return value;
}

static inline NiPoint3A subtractOffset(const NiPoint3A &center, NiPoint3 offset) {
    return NiPoint3A(_mm_sub_ps(center, packed(offset)));
}

static inline NiPoint3A addOffset(const NiPoint3A &center, NiPoint3 offset) {
    return NiPoint3A(_mm_add_ps(center, packed(offset)));
}

static inline NiPoint3 rotateOffset(const NiMatrix3 &matrix, const NiPoint3 &point) {
    NiPoint3 result;
    const float xFromWidth = matrix.m_pEntry[0].v.x * point.x;
    result.x = xFromWidth + matrix.m_pEntry[1].v.x * point.y + matrix.m_pEntry[2].v.x * point.z;
    const float yFromWidth = matrix.m_pEntry[0].v.y * point.x;
    result.y = yFromWidth + matrix.m_pEntry[1].v.y * point.y + matrix.m_pEntry[2].v.y * point.z;
    const float zFromWidth = matrix.m_pEntry[0].v.z * point.x;
    result.z = zFromWidth + matrix.m_pEntry[1].v.z * point.y + matrix.m_pEntry[2].v.z * point.z;
    return result;
}

// src: PC_PDB_2019 0x141cc9d20
void BSOcclusionPlane::UpdateVertices() {
    if (bDirtyVertices) {
        NiPoint3 localWidth(kHalfExtents.x, 0.0f, 0.0f);
        NiPoint3 localHeight(0.0f, 0.0f, kHalfExtents.y);
        NiPoint3 width = rotateOffset(kRotation, localWidth);
        NiPoint3 height = rotateOffset(kRotation, localHeight);
        NiPoint3 sum = width + height;
        NiPoint3 difference = width - height;
        kCachedVertices[3] = subtractOffset(kCenter, difference);
        kCachedVertices[2] = subtractOffset(kCenter, sum);
        kCachedVertices[1] = addOffset(kCenter, difference);
        kCachedVertices[0] = addOffset(kCenter, sum);
        bDirtyVertices = false;
    }
}
}   // namespace f4m_141cc9d20
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
