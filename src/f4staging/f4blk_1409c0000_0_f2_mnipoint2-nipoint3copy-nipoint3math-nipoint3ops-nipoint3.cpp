// src/f4staging/f4blk_1409c0000_0_f2_mnipoint2-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include <math.h>
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Setting.h"

// @f4 0x1409c0410
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409c0410 {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float DAT_143757e44, DAT_143757e3c, DAT_143757e40;
extern SettingT<GameSettingCollection> fEyeProjectionMult;
namespace {
// @f4-second-body 0x1409be800
void CalculateTargetTexCoordOffsets(const NiPoint3* apNormalizedRelativeToEye,
                                    const NiMatrix3** apEyeParentWorldMatrices, unsigned uiNumToCompute,
                                    NiPoint2* apTexCoords) {
    const unsigned count = uiNumToCompute;
    for (unsigned i = 0; i < count; ++i) {
        const NiMatrix3& parent = *apEyeParentWorldMatrices[i];
        const NiPoint3 up = NiPoint3(parent.m_pEntry[2].v.x, parent.m_pEntry[2].v.y, parent.m_pEntry[2].v.z);
        const float upDot = (apNormalizedRelativeToEye[i] * up);
        const NiPoint3 upOffset = apNormalizedRelativeToEye[i] - upDot * up;
        float horizontal = -upOffset.z;
        const NiPoint3 right =
            NiPoint3(parent.m_pEntry[0].v.x, parent.m_pEntry[0].v.y, parent.m_pEntry[0].v.z);
        float vertical = (apNormalizedRelativeToEye[i] - right * (apNormalizedRelativeToEye[i] * right)).x;
        if (horizontal >= DAT_143757e44)
            horizontal = DAT_143757e44;
        const float horizontalScale = fEyeProjectionMult.Float();
        apTexCoords[i].x = (-DAT_143757e44 > horizontal ? -DAT_143757e44 : horizontal) * horizontalScale;
        if (vertical >= DAT_143757e3c)
            vertical = DAT_143757e3c;
        const float verticalScale = fEyeProjectionMult.Float();
        apTexCoords[i].y = (DAT_143757e40 > vertical ? DAT_143757e40 : vertical) * verticalScale;
    }
}
} // namespace

static inline bool operator==(const NiPoint2& a, const NiPoint2& b) {
    return a.x == b.x && a.y == b.y;
}
static inline bool operator!=(const NiPoint2& a, const NiPoint2& b) {
    return a.x != b.x || a.y != b.y;
}

class BSFaceGenAnimationData {
  public:
    void SetLidsToFollowEyes(float afEyeUpDown);
};

extern NiPoint2 DAT_145c08fd8;     // NiPoint2::ZERO
extern unsigned int DAT_146721cc4; // which of the two texture offsets is current

class BSShaderMaterial : public BSIntrusiveRefCounted {
  public:
    virtual ~BSShaderMaterial();
    NiPoint2 kTexCoordOffset[2];
};

class NiProperty {
    unsigned char objectNET[0x28];
};
class BSShaderProperty : public NiProperty {
  public:
    const NiPoint2& GetTexCoordOffset() const { return pMaterial->kTexCoordOffset[DAT_146721cc4]; }

    void ApplyEyeOffset(const NiPoint2& arOffset, bool& reachedTarget, bool reached, float& eyeY) {
        BSShaderMaterial* material = pMaterial;
        if (pMaterial->kTexCoordOffset[0] == DAT_145c08fd8 &&
            pMaterial->kTexCoordOffset[1] == DAT_145c08fd8 && arOffset != DAT_145c08fd8)
            iLastRenderPassState = 0x7fffffff;
        eyeY = arOffset.y;
        reachedTarget = reached;
        material->kTexCoordOffset[0] = arOffset;
        pMaterial->kTexCoordOffset[1] = arOffset;
    }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    void *kRenderPassList, *kDebugRenderPassList, *pFadeNode, *pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSGeometry {
  public:
    unsigned char sceneObject[0x120];
    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];

    BSShaderProperty* GetShaderProperty() const {
        NiProperty* shader = spProperties[1];
        return static_cast<BSShaderProperty*>(shader);
    }
};

class NiAVObject;
class NiNode;
extern void FUN_1409be340(const NiPointer<BSGeometry>* apNodes, const NiPointer<NiNode>* pEyeRotationParents,
                          unsigned int uiNumNodes, NiPoint3* apEyeWorldTranslations,
                          const NiMatrix3** apEyeParentWorldMatrices);
extern void FUN_1409be500(const NiPointer<NiAVObject>* apTargets, const NiPoint3* apEyeTranslations,
                          const NiMatrix3** apEyeParentWorldMatrices, unsigned int uiNumTargets,
                          NiPoint3* apNormalized);
extern void FUN_1409bf0e0(float afTime, const bool* apHitTargetA, const NiPoint2* apCurrentTargetsA,
                          unsigned short* apCurrentStateA, float* apTransitionTimesA,
                          NiPoint2* apSaccadeTargetsA, NiPoint3* apWorldSaccadeTargetsA,
                          unsigned int auiNumToUpdate);

enum { kMaxEyes = 30 };

extern unsigned int DAT_145a5d3a0; // tracked eye count
extern BSSpinLock DAT_145a5d568;
extern NiPointer<BSGeometry> DAT_145a5d660[kMaxEyes]; // eye geometry
extern NiPointer<NiNode> DAT_145a5d750[kMaxEyes];     // eye rotation parents
extern NiPointer<NiAVObject> DAT_145a5d570[kMaxEyes]; // targets
extern unsigned short DAT_145a5d4a8[kMaxEyes];        // state
extern float DAT_145a5d4f0[kMaxEyes];                 // time at the limit
extern float DAT_145a5d430[kMaxEyes];                 // transition times
extern NiPoint2 DAT_145a5d840[kMaxEyes];              // saccade targets
extern NiPoint3 DAT_145a5d930[kMaxEyes];              // world saccade targets
extern BSFaceGenAnimationData* DAT_145a5daa0[kMaxEyes];

extern Setting DAT_1437330c0;
extern Setting DAT_143733048;
extern Setting DAT_143733060;
extern Setting DAT_143733078;
extern Setting DAT_143733108;
extern Setting DAT_143733120;
extern Setting DAT_1437331f8;
extern Setting DAT_143733210;
extern Setting DAT_143733228;
extern Setting DAT_143733240;
extern Setting DAT_143733258;

namespace EyeTrackingService {
void UpdateEyeTracking(float afTime);
}

// src: PC_PDB_2019 0x1409c0410
void EyeTrackingService::UpdateEyeTracking(float afTime) {
    if (afTime > 0.0f && DAT_145a5d3a0 > 0) {
        DAT_145a5d568.Lock(0);

        NiPoint3 pnormalizedEyeToTargetA[kMaxEyes];
        NiPoint3 peyeWorldTranslationsA[kMaxEyes];
        BSShaderProperty* pshaderPropertiesA[kMaxEyes];
        const NiMatrix3* peyeParentWorldMatricesA[kMaxEyes];
        float pYCoords[kMaxEyes];
        NiPoint2 pmaxAllowedDistancesA[kMaxEyes];
        bool preachedTargetA[kMaxEyes];
        NiPoint2 ptargetTexCoordsA[kMaxEyes];

        for (unsigned int i = 0; i < DAT_145a5d3a0; ++i)
            pshaderPropertiesA[i] = DAT_145a5d660[i]->GetShaderProperty();

        FUN_1409be340(DAT_145a5d660, DAT_145a5d750, DAT_145a5d3a0, peyeWorldTranslationsA,
                      peyeParentWorldMatricesA);
        FUN_1409be500(DAT_145a5d570, peyeWorldTranslationsA, peyeParentWorldMatricesA, DAT_145a5d3a0,
                      pnormalizedEyeToTargetA);
        CalculateTargetTexCoordOffsets(pnormalizedEyeToTargetA, peyeParentWorldMatricesA, DAT_145a5d3a0,
                                       ptargetTexCoordsA);
        unsigned int uiNum = DAT_145a5d3a0;

        NiPoint2 maxDistance(DAT_143733108.uValue.f * afTime, DAT_143733120.uValue.f * afTime);
        for (unsigned int i = 0; i < uiNum; ++i) {
            pmaxAllowedDistancesA[i] = maxDistance;
            unsigned short state = DAT_145a5d4a8[i];
            if (state & 0x300) {
                if ((state & 0x200) || fabsf(ptargetTexCoordsA[i].x) >= DAT_143733228.uValue.f ||
                    ptargetTexCoordsA[i].y >= DAT_1437331f8.uValue.f ||
                    ptargetTexCoordsA[i].y <= DAT_143733210.uValue.f) {
                    ptargetTexCoordsA[i].x = 0.0f;
                    ptargetTexCoordsA[i].y = DAT_1437330c0.uValue.f;
                }
            }
        }

        uiNum = DAT_145a5d3a0;
        for (unsigned int i = 0; i < uiNum; ++i) {
            NiPoint2 current = pshaderPropertiesA[i]->GetTexCoordOffset();
            float ftargetX = ptargetTexCoordsA[i].x;
            float ftargetY = ptargetTexCoordsA[i].y + DAT_1437330c0.uValue.f;
            NiPoint2 delta(ftargetX - current.x, ftargetY - current.y);
            float fabsX = fabsf(delta.x);
            float fabsY = fabsf(delta.y);
            if (fabsX <= pmaxAllowedDistancesA[i].x && fabsY <= pmaxAllowedDistancesA[i].y) {
                NiPoint2 target(ftargetX, ftargetY);
                pshaderPropertiesA[i]->ApplyEyeOffset(target, preachedTargetA[i], true, pYCoords[i]);
            } else {
                float fx = pmaxAllowedDistancesA[i].x / fabsX;
                float fy = pmaxAllowedDistancesA[i].y / fabsY;
                float fmaxNormal = fx < fy ? fx : fy;
                NiPoint2 clamped;
                clamped.y = fmaxNormal * delta.y + current.y;
                clamped.x = fmaxNormal * delta.x + current.x;
                pshaderPropertiesA[i]->ApplyEyeOffset(clamped, preachedTargetA[i], false, pYCoords[i]);
            }
        }

        uiNum = DAT_145a5d3a0;
        for (unsigned int i = 0; i < uiNum; ++i) {
            if (DAT_145a5daa0[i])
                DAT_145a5daa0[i]->SetLidsToFollowEyes(pYCoords[i]);
        }

        uiNum = DAT_145a5d3a0;
        for (unsigned int i = 0; i < uiNum; ++i) {
            if (preachedTargetA[i]) {
                unsigned short state = DAT_145a5d4a8[i];
                if (!(state & 0x200)) {
                    if (fabsf(ptargetTexCoordsA[i].x) == DAT_143733078.uValue.f ||
                        ptargetTexCoordsA[i].y == DAT_143733060.uValue.f ||
                        ptargetTexCoordsA[i].y == DAT_143733048.uValue.f) {
                        float ftime = afTime + DAT_145a5d4f0[i];
                        if (ftime >= DAT_143733240.uValue.f) {
                            DAT_145a5d4a8[i] = state | 0x200;
                            DAT_145a5d4f0[i] = 0.0f;
                        } else {
                            DAT_145a5d4f0[i] = ftime;
                        }
                    } else {
                        DAT_145a5d4f0[i] = 0.0f;
                    }
                } else if (ptargetTexCoordsA[i].x == 0.0f &&
                           ptargetTexCoordsA[i].y == DAT_1437330c0.uValue.f) {
                    float ftime = afTime + DAT_145a5d4f0[i];
                    if (ftime >= DAT_143733258.uValue.f) {
                        DAT_145a5d4a8[i] = state & 0xfdff;
                        DAT_145a5d4f0[i] = 0.0f;
                    } else {
                        DAT_145a5d4f0[i] = ftime;
                    }
                }
            } else {
                DAT_145a5d4f0[i] = 0.0f;
            }
        }

        FUN_1409bf0e0(afTime, preachedTargetA, ptargetTexCoordsA, DAT_145a5d4a8, DAT_145a5d430, DAT_145a5d840,
                      DAT_145a5d930, DAT_145a5d3a0);
        DAT_145a5d568.Unlock();
    }
}
}   // namespace f4m_1409c0410
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
