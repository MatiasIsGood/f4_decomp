// src/f4staging/f4blk_142850000_b_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14285ba90
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14285ba90 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiRTTI;
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class TESObjectREFR;

extern NiRTTI DAT_145c0a280;

struct BSGraphicsState
{
    uint64_t uiRenderStateBlock[96];
    NiPoint3 kEyePos;
};

extern BSGraphicsState* DAT_146721b70;

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiMatrix3
{
public:
    __m128 m_aafEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    unsigned int m_uiFlags;
    TESObjectREFR* m_pkUserData;
    NiCollisionObject* m_spCollisionObject;
    float m_fFadeAmount;
    unsigned int m_uiLastUpdatedFrame;
};

class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    NiBound ModelBound;
    void* m_pvRendererData;
};

// src: PC_PDB_2019 0x14285ba90
class BSLight : public NiRefObject
{
public:
    bool BoundWithinLightRadius(const NiBound& apBound, NiLight* apLight, float afRadiusScale) const;

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    __m128 kGoboProjection[4];
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiLight* spLight;
};

// src: PC_PDB_2019 0x14285ba90
bool BSLight::BoundWithinLightRadius(const NiBound& apBound, NiLight* apLight, float afRadiusScale) const
{
    if (!apLight)
    {
        apLight = spLight;
    }

    if (apLight->GetRTTI() == &DAT_145c0a280)
    {
        return true;
    }

    NiPoint3 kLightDelta = apLight->m_kWorld.m_Translate;
    kLightDelta -= apBound.m_kCenter;
    kLightDelta -= DAT_146721b70->kEyePos;
    float fDist = sqrtf(kLightDelta.x * kLightDelta.x + kLightDelta.y * kLightDelta.y + kLightDelta.z * kLightDelta.z);
    return (fDist - apBound.m_fRadius * afRadiusScale) < apLight->m_kSpec.r;
}
}   // namespace f4m_14285ba90
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
