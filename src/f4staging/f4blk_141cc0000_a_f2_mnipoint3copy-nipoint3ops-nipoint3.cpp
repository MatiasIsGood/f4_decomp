// src/f4staging/f4blk_141cc0000_a_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include <math.h>
#include <string.h>

// @f4 0x141cca980
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cca980 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiRTTI;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
};

class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    float DistanceTo(const NiPoint3 &point) const {
        return m_kNormal.Dot(point) - m_fConstant;
    }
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
    bool WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection);
    bool WithinFrustumDistFirst(const NiFrustumPlanes &aPlanes, const NiPoint3 &aViewPos);
};

extern void FUN_141baad10(NiPlane &plane, const NiPoint3 &a, const NiPoint3 &b, const NiPoint3 &c);
extern const NiRTTI DAT_146098dc0;
extern bool DAT_14384e700;
extern float DAT_14384e6e8;

// src: PC_PDB_2019 0x141cca980
bool BSOcclusionPlane::WithinFrustumDistFirst(const NiFrustumPlanes &aPlanes, const NiPoint3 &aViewPos) {
    UpdateVertices();
    NiPoint3 kPoints[4];
    memcpy_s(kPoints, sizeof(kPoints), kCachedVertices, sizeof(kCachedVertices));
    NiPlane koccplane;
    FUN_141baad10(koccplane, kPoints[0], kPoints[1], kPoints[2]);
    float distance = koccplane.DistanceTo(aViewPos);
    if (this && GetRTTI() == &DAT_146098dc0 && DAT_14384e700) {
        NiPoint3 delta = kCenter - aViewPos;
        if (delta.Dot(delta) > kHalfExtents.SqrLength() * DAT_14384e6e8)
            return false;
    }

    NiPoint3 kintersect = aViewPos + koccplane.m_kNormal * -distance;
    const NiPlane &clip = aPlanes.m_akCullingPlanes[0];
    float clipDistance = clip.DistanceTo(aViewPos);
    distance += clipDistance;
    if (distance >= -5.0f && distance < 5.0f) {
        const NiPoint2 &extents = kHalfExtents;
        NiPoint3 offset;
        offset.x = kintersect.x - kCenter.x;
        offset.y = kintersect.y - kCenter.y;
        offset.z = kintersect.z - kCenter.z;
        NiPoint3 axis;
        axis.x = kRotation.m_pEntry[0].v.y;
        axis.y = kRotation.m_pEntry[1].v.y;
        axis.z = kRotation.m_pEntry[2].v.y;
        float horizontalDistance = axis.Dot(offset);
        axis.x = kRotation.m_pEntry[0].v.z;
        axis.y = kRotation.m_pEntry[1].v.z;
        axis.z = kRotation.m_pEntry[2].v.z;
        if (fabsf(horizontalDistance) <= extents.x && fabsf(axis.Dot(offset)) <= extents.y)
            return GetRTTI() == &DAT_146098dc0;
    }
    return WithinFrustum(aPlanes, clip.DistanceTo(kintersect) > clipDistance, kintersect);
}
}   // namespace f4m_141cca980
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
