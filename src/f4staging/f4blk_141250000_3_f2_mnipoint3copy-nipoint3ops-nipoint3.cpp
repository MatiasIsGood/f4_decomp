// src/f4staging/f4blk_141250000_3_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x1412531f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1412531f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

template <class T> class NiPointer { public: T* m_pObject; };
class NiAVObject;
class NiNode;
class NiCamera;
class BSCameraFOVControl;

class NiQuaternion { public: float w, x, y, z; };
class NiPoint2 { public: float x, y; };

class TESCamera {
public:
    virtual ~TESCamera();
};

class PlayerCamera : public TESCamera {
public:
    void Force1stPerson();
};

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
    void UpdateOffsets();
    void Set1stPersonSittingValues();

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
    NiNode* p3rdPersonCameraObj;            // 0xd0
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

class VATS {
public:
    float GetPlayerUpdateMult() const;
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class TESObjectREFR;

class AIProcess {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370() const;   // AIProcess::GetOccupiedFurniture
};

class TESObjectREFR {
public:
    void SetAngleOnReferenceZ(float afAngle);
};

class PlayerCharacter : public TESObjectREFR {
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

extern float DAT_145b5b6d0;              // frame time
extern VATS* DAT_1458e2a30;
extern PlayerControls* DAT_1459da218;
extern PlayerCharacter* DAT_145aa4388;
extern float DAT_143805400;              // iron sights speed
extern float DAT_1438051d8;              // zoom speed
extern float DAT_1438052c8;              // shoulder offset speed
extern float DAT_143805130;              // zoom into 1st threshold
extern float DAT_142c5b750;              // PI
extern float DAT_143805370;              // yaw speed
extern float DAT_1438050b0;              // 2PI
extern float DAT_143805388;
extern float DAT_1438050b4;

// src: PC_PDB_2019 0x1412531f0
void ThirdPersonState::UpdateOffsets()
{
    if (fCurrentZoomOffset != fTargetZoomOffset) {
        const float fSpeed = bIronSights ? DAT_143805400 : DAT_1438051d8;
        const float fFrameTime = DAT_145b5b6d0;
        const float fStep = fFrameTime * fSpeed * DAT_1458e2a30->GetPlayerUpdateMult();
        if (fabsf(fStep) > fabsf(fTargetZoomOffset - fCurrentZoomOffset))
            fCurrentZoomOffset = fTargetZoomOffset;
        else if (fTargetZoomOffset < fCurrentZoomOffset)
            fCurrentZoomOffset -= fStep;
        else
            fCurrentZoomOffset += fStep;
    }

    if (fCurrentYaw != fTargetYaw) {
        const float fPI = DAT_142c5b750;
        const float fStep = DAT_143805370 * DAT_145b5b6d0;
        const float f2PI = DAT_1438050b0;
        if (fCurrentYaw - fTargetYaw > fPI)
            fTargetYaw += f2PI;
        else if (fTargetYaw - fCurrentYaw > fPI)
            fTargetYaw -= f2PI;

        if (fabsf(fStep) > fabsf(fTargetYaw - fCurrentYaw))
            fCurrentYaw = fTargetYaw;
        else if (fTargetYaw < fCurrentYaw)
            fCurrentYaw -= fStep;
        else
            fCurrentYaw += fStep;

        const float fMax = DAT_1438050b4 * DAT_143805388;
        if (fabsf(fTargetYaw - fCurrentYaw) > fMax) {
            if (fTargetYaw < fCurrentYaw)
                fCurrentYaw = fTargetYaw + fMax;
            else if (fTargetYaw > fCurrentYaw)
                fCurrentYaw = fTargetYaw - fMax;
        }

        if (f2PI >= 0.0f) {
            if (fCurrentYaw > f2PI)
                fCurrentYaw = fmodf(fCurrentYaw, f2PI);
            else if (fCurrentYaw < 0.0f)
                fCurrentYaw = fmodf(fCurrentYaw, f2PI) + f2PI;
        }
    }

    if (CurrentShoulderOffset != TargetShoulderOffset) {
        float fSpeed = bIronSights ? DAT_143805400 : DAT_1438052c8;
        NiPoint3 kStep = (TargetShoulderOffset - CurrentShoulderOffset) * fSpeed * DAT_145b5b6d0;
        NiPoint3 kDiff = TargetShoulderOffset - CurrentShoulderOffset;
        if (kStep.x * kStep.x + kStep.y * kStep.y + kStep.z * kStep.z > kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z)
            CurrentShoulderOffset = TargetShoulderOffset;
        else
            CurrentShoulderOffset += kStep;
    }

    if (bZoomingInto1st && fCurrentZoomOffset <= DAT_143805130) {
        if (DAT_1459da218->QAllowChangePOV()) {
            AIProcess* pProcess = DAT_145aa4388->pCurrentProcess;
            if (pProcess && !pProcess->FUN_140e75370().iBits) {
                if (bFreeRotationEnabled)
                    DAT_145aa4388->SetAngleOnReferenceZ(FreeRotation.x);
                else
                    DAT_145aa4388->SetAngleOnReferenceZ(fCurrentYaw);
            }
            static_cast<PlayerCamera*>(camera)->Force1stPerson();
            Set1stPersonSittingValues();
        } else {
            bZoomingInto1st = false;
        }
    }
}
}   // namespace f4m_1412531f0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
