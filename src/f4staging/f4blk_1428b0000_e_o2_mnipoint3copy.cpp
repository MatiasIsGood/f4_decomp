// src/f4staging/f4blk_1428b0000_e_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x1428bec90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1428bec90 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiBound {
public:
    // Q14: Passes StaticBound.m_fRadius and m_kWorld.m_fScale as separate scalar arguments
    // so the radius load schedules before the center stores and the scale multiply stays after.
    void SetCenterAndScaledRadius(const NiPoint3& akCenter, float afRadius, float afScale)
    {
        m_kCenter = akCenter;
        m_fRadius = afRadius * afScale;
    }

    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiNode;

class NiAVObject : public NiObjectNET {
public:
    bool GetFixedBound() const { return ((m_uFlags >> 13) & 1) != 0; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    void* m_pkChildrenData;
    unsigned int m_uiChildrenCapacity;
    unsigned int m_uiChildrenSize;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSNiNode : public NiNode {
};

class BSOrderedNode : public BSNiNode {
protected:
    void UpdateOrderedBound();

public:
    NiBound StaticBound;
    bool bHasStaticBound;
};

// Q14: Inlined NiTransform::operator*(const NiPoint3&) using 16-byte aligned SIMD temporaries
// (shared NiPoint3A.h lacks align(16) and _mm_load_ps/_mm_store_ps operators, and NiTransform.h
// declares operator*(const NiPoint3&) out of line).
struct __declspec(align(16)) BSOrderedNode_AlignedPoint3 : public NiPoint3 {
    BSOrderedNode_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
    BSOrderedNode_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    BSOrderedNode_AlignedPoint3(const __m128& akVec) { _mm_store_ps(&x, akVec); }

    BSOrderedNode_AlignedPoint3 operator+(const BSOrderedNode_AlignedPoint3& akOther) const
    {
        return BSOrderedNode_AlignedPoint3(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&akOther.x)));
    }

    BSOrderedNode_AlignedPoint3 operator*(float afScale) const
    {
        return BSOrderedNode_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
    }

    unsigned char pad_000c[0x4];
};

static inline BSOrderedNode_AlignedPoint3 TransformPointToWorld(const NiTransform& akWorld, const NiPoint3& akPoint)
{
    return BSOrderedNode_AlignedPoint3(
               akWorld.m_Rotate.m_pEntry[0].v.x * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.x * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.x * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.y * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.y * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.y * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.z * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.z * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
               akWorld.m_fScale +
           BSOrderedNode_AlignedPoint3(akWorld.m_Translate);
}

// src: PC_PDB_2019 0x1428bec90
void BSOrderedNode::UpdateOrderedBound()
{
    if (!GetFixedBound() || !bHasStaticBound)
        return;

    m_kWorldBound.SetCenterAndScaledRadius(
        TransformPointToWorld(m_kWorld, StaticBound.m_kCenter),
        StaticBound.m_fRadius,
        m_kWorld.m_fScale);
}
}   // namespace f4m_1428bec90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
