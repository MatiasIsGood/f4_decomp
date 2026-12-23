// src/f4staging/f4blk_1416a0000_e_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x1416ae1d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1416ae1d0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& arRot) const;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct AnimationBoneTransform
{
    NiQuaternion Rotation;
    NiPoint3 Translation;
};

class NiObject : public NiRefObject
{
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
};

namespace AnimationStanceDataUtils
{
// src: PC_PDB_2019 0x1416ae1d0
void TransformData(const AnimationBoneTransform& arInput, const NiAVObject* apSkeleton,
                   const NiPoint3& arOffset, NiPoint3& arOutput)
{
    if (NiPoint3::ZERO == arOffset)
    {
        const float scale = apSkeleton ? apSkeleton->m_kLocal.m_fScale : 1.0f;
        arOutput = arInput.Translation * scale;
    }
    else
    {
        NiMatrix3 rotation;
        arInput.Rotation.ToRotation(rotation);
        const float scale = apSkeleton ? apSkeleton->m_kLocal.m_fScale : 1.0f;
        NiPoint3 transformedOffset = rotation * arOffset;
        NiPoint3 scaledTranslation = arInput.Translation * scale;  // Q14: Keep a separate accumulator for X and Y.
        scaledTranslation.x += transformedOffset.x;  // Q14: Accumulate into the scaled X component for register allocation.
        scaledTranslation.y += transformedOffset.y;  // Q14: Accumulate into the scaled Y component for register allocation.
        transformedOffset.z += scaledTranslation.z;  // Q14: Accumulate into the rotated Z component for register allocation.
        arOutput = NiPoint3(scaledTranslation.x, scaledTranslation.y, transformedOffset.z);  // Q14: Combine the separately accumulated components.
    }
}
}
}   // namespace f4m_1416ae1d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
