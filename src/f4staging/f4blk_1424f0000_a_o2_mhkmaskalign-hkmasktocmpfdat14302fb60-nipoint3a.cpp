// src/f4staging/f4blk_1424f0000_a_o2_mhkmaskalign-hkmasktocmpfdat14302fb60-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_14302fb60
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPointer_NiTexture.h"
#include "NiRefObject.h"

// @f4 0x1424faf60
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1424faf60 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_14302fb60

template <class T>
class NiPointer
{
public:
    T* m_pObject; // src: shared NiPointer specialization
};

// src: Havok handle representation and invalid body ID
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyId>
{
};

// src: Havok body transform at the start of the body
class hknpBody
{
public:
    hkTransformf m_transform;
};

// src: PC_PDB_2019
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
};

class BSNavmeshObstacleCoverData;
class BSNavmeshInfo;
class BSDynamicTriShape;

// src: PC_PDB_2019 0x1424faf60
class BSNavmeshObstacleData : public NiRefObject
{
public:
    bool CheckMoved() const;

private:
    NiPointer<bhkNPCollisionObject> pColObj;
    NiPointer<BSNavmeshObstacleCoverData> spCoverData;
    NiPoint3A Center;
    hkQuaternionf hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin;
    NiPoint3A OriginalMax;
    NiPoint3A BoxMin;
    NiPoint3A BoxMax;
    NiPoint3A aabbMin;
    NiPoint3A aabbMax;
    NiPoint3A Rotation;
    unsigned __int64 iLastUpdateTime;
    unsigned int SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> Navmeshes;
    NiPointer<BSDynamicTriShape> sp3DNode;
};

extern const float DAT_1438a5674; // src: PC_PDB_2019 fHk2BSScaleSC
extern const float DAT_142c5c8d8; // src: squared translation threshold in CheckMoved
extern const float DAT_1465947d8; // src: PC_PDB_2019 OBSTACLE_MIN_ANGLE_DELTA

// src: PC_PDB_2019 0x1424faf60
bool BSNavmeshObstacleData::CheckMoved() const
{
    bool moved = true;
    if (pColObj.m_pObject->GetBodyId().isValid())
    {
        const hkTransformf& transform = pColObj.m_pObject->GetBody()->m_transform;
        const hkVector4f& translation = transform.getTranslation();
        const NiPoint3 position = {
            translation.getComponent(0).getReal() * DAT_1438a5674,
            translation.getComponent(1).getReal() * DAT_1438a5674,
            translation.getComponent(2).getReal() * DAT_1438a5674
        };
        const __declspec(align(16)) NiPoint3A bodyCenter(position);

        const __m128 displacement = Center - bodyCenter;
        // Q14: Preserve the order of the three-component SIMD reduction.
        __m128 distance = _mm_mul_ps(displacement, displacement);
        __m128 yz = _mm_shuffle_ps(distance, distance, _MM_SHUFFLE(2, 1, 2, 1));
        distance = _mm_add_ss(distance, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        distance = _mm_add_ss(distance, yz);
        if (!(_mm_cvtss_f32(distance) >= DAT_142c5c8d8))
        {
            hkQuaternionf bodyQuat(transform.getRotation());
            hkQuaternionf hkdiffQuat;
            hkdiffQuat.setMulInverse(bodyQuat, hkRot);
            moved = hkdiffQuat.getAngle() > DAT_1465947d8;
        }
    }

    return moved;
}
}   // namespace f4m_1424faf60
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
