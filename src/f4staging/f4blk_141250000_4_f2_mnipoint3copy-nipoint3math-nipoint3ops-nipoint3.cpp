// src/f4staging/f4blk_141250000_4_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <math.h>
#include <float.h>

// @f4 0x1412548d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1412548d0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template <class T> class NiPointer { public: T* m_pObject; };
class NiAVObject;
class NiNode;
class bhkWorld;

class NiQuaternion { public: float w, x, y, z; };
class NiPoint2 { public: float x, y; };

class TESCamera;

class TESCameraState {
public:
    virtual ~TESCameraState();

    bool inputEventHandlingEnabled;   // 0x8
    uint32_t refCount;                // 0xc
    uint64_t uiUnk10;                 // 0x10
    TESCamera* camera;                // 0x18
    uint32_t stateID;                 // 0x20
    uint32_t uiUnk24;                 // 0x24
};

class ThirdPersonState : public TESCameraState {
protected:
    void SearchForClosestCollisionPoint(NiPoint3& arCasterOrigin, const NiPoint3& arTargetAngles, bhkWorld* apWorld, float& arClosestDistance, NiPoint3& arClosestPosition);

public:
    NiQuaternion Rotation;                  // 0x28
    NiQuaternion AnimationRotation;         // 0x38
    NiPoint3 Translation;                   // 0x48
    NiPoint3 PreCollisionTranslation;       // 0x54
    NiPoint3 TargetShoulderOffset;          // 0x60
    NiPoint3 CurrentShoulderOffset;         // 0x6c
    NiPoint3 AnimationTranslation;          // 0x78
    NiPoint3 LastTranslation;               // 0x84
    NiPoint3 RootOffset;                    // 0x90
    NiPoint3 SideOffsetCollisionBlend;      // 0x9c
    NiPoint3 NearestHit;                    // 0xa8
    NiPoint3 NearestHitDir;                 // 0xb4
    NiPoint2 FreeRotation;                  // 0xc0
    BSFixedString AnimatedBoneName;         // 0xc8
    NiAVObject* p3rdPersonCameraObj;        // 0xd0
    NiNode* p3rdPersonFOVControl;           // 0xd8
    NiPointer<NiAVObject> spAnimatedBone;   // 0xe0
    float fTargetZoomOffset;                // 0xe8
    float fCurrentZoomOffset;               // 0xec
    float fTargetYaw;                       // 0xf0
    float fCurrentYaw;                      // 0xf4
    float fCameraHeightAdjust;              // 0xf8
    float fSavedZoomOffset;                 // 0xfc
    float fPitchZoomOffset;                 // 0x100
    float fZoomChange;                      // 0x104
    NiPoint2 _StartTogglePOVFreeRot;        // 0x108
    float fCollisionRecoveryFactor;         // 0x110
    float fSavedCollisionPercent;           // 0x114
    float fAnimationBlend;                  // 0x118
    float fAnimationBlendDirection;         // 0x11c
    float fSearchDistanceBlend;             // 0x120
    float fSearchLastCameraYaw;             // 0x124
    bool bFreeRotationEnabled;              // 0x128
    bool bZoomingInto1st;                   // 0x129
    bool bShow3rdPersonModel;               // 0x12a
    bool bPreserveRotation;                 // 0x12b
    bool bAnimatorMode;                     // 0x12c
    bool bApplyOffsets;                     // 0x12d
    bool bTogglePOVPressRegistered;         // 0x12e
    bool bWasUsingScreenSpaceLastFrame;     // 0x12f
    bool bIronSights;                       // 0x130
};

namespace CameraCaster {
    bool CastRay(bhkWorld* apWorld, const NiPoint3& arStart, NiPoint3& arEnd);
}

namespace BSRandom {
    float Float(float afMin, float afMax);
}

class BSNavmeshMath {
public:
    static float DistanceFromSegment(const NiPoint3& arPoint, const NiPoint3& arStart, const NiPoint3& arEnd, bool* apOnSegment, NiPoint3* apClosestPoint);
};

extern NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

// CalcCameraDistanceFromSearchHitPoint (same file, defined before its caller)
float FUN_1412556a0(const NiPoint3& arCasterOrigin, const NiPoint3& arCameraPos, const NiPoint3& arCameraDir, float afCameraDist, const NiPoint3& arHitPoint)
{
    NiPoint3 closestPoint = DAT_145c08da0;
    const float fDistFromSegment = BSNavmeshMath::DistanceFromSegment(arHitPoint, arCasterOrigin, arCameraPos, 0, &closestPoint);
    NiPoint3 hitDir = arHitPoint - arCasterOrigin;
    hitDir.Unitize();
    float fDot = hitDir.x * arCameraDir.x + hitDir.y * arCameraDir.y + hitDir.z * arCameraDir.z;
    const float fClosestDist = (closestPoint - arCasterOrigin).Length();
    if (fDot < 0.0f)
        fDot = 0.0f;
    float fExtra = 0.0f;
    if (fDistFromSegment >= 15.0f)
        fExtra = fDistFromSegment - 15.0f;
    return (fClosestDist - 15.0f) * fDot + (1.0f - fDot) * afCameraDist + fExtra * 1.7f;
}

inline float CalcCameraDistanceFromSearchHitPoint(const NiPoint3& arCasterOrigin, const NiPoint3& arCameraPos, const NiPoint3& arCameraDir, float afCameraDist, const NiPoint3& arHitPoint)
{
    return FUN_1412556a0(arCasterOrigin, arCameraPos, arCameraDir, afCameraDist, arHitPoint);
}

extern float DAT_145b5b6d0;   // frame time

// keeps an angle inside [afMin, afMax]
inline float WrapAngle(float afAngle, float afMin, float afMax)
{
    if (afAngle > afMax)
        return fmodf(afAngle - afMin, afMax - afMin) + afMin;
    if (afAngle < afMin)
        return fmodf(afAngle - afMin, afMax - afMin) + afMax;
    return afAngle;
}

// src: PC_PDB_2019 0x1412548d0
void ThirdPersonState::SearchForClosestCollisionPoint(NiPoint3& arCasterOrigin, const NiPoint3& arTargetAngles, bhkWorld* apWorld, float& arClosestDistance, NiPoint3& arClosestPosition)
{
    NiPoint3 playerToCameraDir = Translation - arCasterOrigin;
    const float fCameraDist = playerToCameraDir.UnitizeGetLength();
    uint32_t uiNumHits = 0;
    float hitDistances[3];
    NiPoint3 hits[3];
    NiPoint3 dirs[3];
    if ((LastTranslation - playerToCameraDir).Length() > 0.01f) {
        LastTranslation = playerToCameraDir;
        const float fMinYaw = arTargetAngles.z - 0.3f;
        const float fMaxYaw = arTargetAngles.z + 3.7f;
        const float fMinPitch = arTargetAngles.x - 0.2f;
        const float fMaxPitch = arTargetAngles.x + 0.2f;
        const float fCastDist = fCameraDist + 8.0f;
        dirs[0] = NearestHitDir;
        for (uint32_t i = 1; i < 3; ++i) {
            const float fYaw = BSRandom::Float(fMinYaw, fMaxYaw);
            const float fPitch = BSRandom::Float(fMinPitch, fMaxPitch);
            const float fCosPitch = cosf(fPitch);
            dirs[i] = NiPoint3(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, sinf(fPitch));
        }
        for (uint32_t i = 0; i < 3; ++i) {
            NiPoint3 castPos = arCasterOrigin + dirs[i] * fCastDist;
            if (CameraCaster::CastRay(apWorld, arCasterOrigin, castPos))
                hits[uiNumHits++] = castPos;
        }
        for (uint32_t i = 0; i < uiNumHits; ++i)
            hitDistances[i] = CalcCameraDistanceFromSearchHitPoint(arCasterOrigin, Translation, playerToCameraDir, fCameraDist, hits[i]);
    }
    arClosestDistance = CalcCameraDistanceFromSearchHitPoint(arCasterOrigin, Translation, playerToCameraDir, fCameraDist, NearestHit);
    for (uint32_t i = 0; i < uiNumHits; ++i) {
        const float fHitDistance = hitDistances[i];
        if (fHitDistance < arClosestDistance) {
            arClosestDistance = fHitDistance;
            NearestHit = hits[i];
            NearestHitDir = dirs[i];
        }
    }

    float fYawDelta = fCurrentYaw - fSearchLastCameraYaw;
    fYawDelta = WrapAngle(fYawDelta, -3.1415927f, 3.1415927f);
    float fYawBlend = fabsf(fYawDelta) * 30.0f;
    if (fYawBlend > 1.0f)
        fYawBlend = 1.0f;
    else if (fYawBlend < 0.0f)
        fYawBlend = 0.0f;
    const float fBlendSpeed = ((1.0f - fYawBlend) * 120.0f + fYawBlend * 400.0f) * DAT_145b5b6d0;
    if (arClosestDistance < fSearchDistanceBlend) {
        const float fMin = fSearchDistanceBlend - fBlendSpeed;
        arClosestDistance = arClosestDistance < fMin ? fMin : arClosestDistance;
    } else {
        const float fMax = fSearchDistanceBlend + fBlendSpeed;
        arClosestDistance = arClosestDistance > fMax ? fMax : arClosestDistance;
    }
    if (arClosestDistance < fCameraDist)
        arClosestPosition = arCasterOrigin + playerToCameraDir * arClosestDistance;
    else
        arClosestDistance = FLT_MAX;
    fSearchLastCameraYaw = fCurrentYaw;
}
}   // namespace f4m_1412548d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
