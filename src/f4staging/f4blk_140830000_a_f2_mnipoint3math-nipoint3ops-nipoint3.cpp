// src/f4staging/f4blk_140830000_a_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14083ac20
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14083ac20 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

inline NiPoint3 Cross(const NiPoint3& arA, const NiPoint3& arB)
{
    return NiPoint3(arA.y * arB.z - arA.z * arB.y, arA.z * arB.x - arA.x * arB.z, arA.x * arB.y - arA.y * arB.x);
}

inline NiPoint3 UnitCross(const NiPoint3& arA, const NiPoint3& arB)
{
    NiPoint3 kResult = Cross(arA, arB);
    kResult.UnitizeGetLength();
    return kResult;
}

extern const NiPoint3 DAT_1438487c0;   // world up

struct NiPoint4 {
    NiPoint4() {}
    explicit NiPoint4(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z), w(0.0f) {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const NiPoint3& arRight, const NiPoint3& arDirection, const NiPoint3& arUp)
    {
        entry[0] = NiPoint4(arRight);
        entry[1] = NiPoint4(arDirection);
        entry[2] = NiPoint4(arUp);
    }

    void FromEulerAnglesZXY(float afZ, float afX, float afY);

    NiMatrix3 operator*(const NiMatrix3& arMat) const
    {
        NiMatrix3 result;
        __m128 axis0 = entry[0].Packed();
        __m128 axis1 = entry[1].Packed();
        __m128 axis2 = entry[2].Packed();
        __m128 row0 = arMat.entry[0].Packed();
        __m128 row1 = arMat.entry[1].Packed();
        __m128 x0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0);
        __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0);
        __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1);
        __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1);
        __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2);
        __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2);
        // Q14: row 0 starts as its x term in the product and is read back; adding x0 directly gives the same values,
        // but the game's schedule copies row0 for the x term before the y term only with this form
        _mm_store_ps(&result.entry[0].x, x0);
        __m128 sum0 = _mm_add_ps(y0, _mm_load_ps(&result.entry[0].x));
        __m128 sum1 = _mm_add_ps(y1, x1);
        __m128 out0 = _mm_add_ps(sum0, z0);
        _mm_store_ps(&result.entry[0].x, out0);
        __m128 out1 = _mm_add_ps(sum1, z1);
        _mm_store_ps(&result.entry[1].x, out1);
        __m128 row2 = arMat.entry[2].Packed();
        __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0);
        __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1);
        __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2);
        __m128 sum2 = _mm_add_ps(y2, x2);
        __m128 out2 = _mm_add_ps(sum2, z2);
        _mm_store_ps(&result.entry[2].x, out2);
        return result;
    }

    NiPoint4 entry[3];   // 0x0
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};


class BGSCameraShot {
public:
    NiPoint3 GetTargetPos();
};

class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

extern const NiPoint3 DAT_145c08da0;
class NiAVObject;
class NiNode;
class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
template <class T> class BSSimpleList;

struct NiPoint2 {
    float x;
    float y;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint32_t uiId;      // 0x20
    uint32_t uiUnk24;   // 0x24
};

class ThirdPersonState : public TESCameraState {
public:
    NiQuaternion Rotation;                 // 0x28
    NiQuaternion AnimationRotation;        // 0x38
    NiPoint3 Translation;                  // 0x48
    NiPoint3 PreCollisionTranslation;      // 0x54
    NiPoint3 TargetShoulderOffset;         // 0x60
    NiPoint3 CurrentShoulderOffset;        // 0x6c
    NiPoint3 AnimationTranslation;         // 0x78
    NiPoint3 LastTranslation;              // 0x84
    NiPoint3 RootOffset;                   // 0x90
    NiPoint3 SideOffsetCollisionBlend;     // 0x9c
    NiPoint3 NearestHit;                   // 0xa8
    NiPoint3 NearestHitDir;                // 0xb4
    NiPoint2 FreeRotation;                 // 0xc0
    BSFixedString AnimatedBoneName;        // 0xc8
    NiAVObject* p3rdPersonCameraObj;       // 0xd0
    NiNode* p3rdPersonFOVControl;          // 0xd8
    NiPointer<NiAVObject> spAnimatedBone;  // 0xe0
    float fTargetZoomOffset;               // 0xe8
    float fCurrentZoomOffset;              // 0xec
    float fTargetYaw;                      // 0xf0
    float fCurrentYaw;                     // 0xf4
    float fCameraHeightAdjust;             // 0xf8
    float fSavedZoomOffset;                // 0xfc
    float fPitchZoomOffset;                // 0x100
    float fZoomChange;                     // 0x104
    NiPoint2 _StartTogglePOVFreeRot;       // 0x108
    float fCollisionRecoveryFactor;        // 0x110
    float fSavedCollisionPercent;          // 0x114
    float fAnimationBlend;                 // 0x118
    float fAnimationBlendDirection;        // 0x11c
    float fSearchDistanceBlend;            // 0x120
    float fSearchLastCameraYaw;            // 0x124
    bool bFreeRotationEnabled;             // 0x128
    bool bZoomingInto1st;                  // 0x129
    bool bShow3rdPersonModel;              // 0x12a
    bool bPreserveRotation;                // 0x12b
    bool bAnimatorMode;                    // 0x12c
    bool bApplyOffsets;                    // 0x12d
    bool bTogglePOVPressRegistered;        // 0x12e
    bool bWasUsingScreenSpaceLastFrame;    // 0x12f
    bool bIronSights;                      // 0x130
};

class DialogueCameraState : public ThirdPersonState {
public:
    virtual void GetRotation(NiQuaternion& arRotation) const;

    float fCameraTimer;                    // 0x138
    float fCameraMinTimer;                 // 0x13c
    BSSimpleList<BGSCameraShot*>* pCameraList;   // 0x140
    BGSCameraShot* pCamera;                // 0x148
    BGSCameraShot* pLastCameraA[4];        // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;   // 0x170
    NiPointer<Actor> spDialoguePlayer;     // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;   // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;            // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;           // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;            // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;        // 0x1a0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;  // 0x1a8
    NiPointer<NiNode> spDialogueMidLookAt;                 // 0x1b0
    NiPointer<NiNode> spDialogueMidGround;                 // 0x1b8
    float fPlaybackTimer;                  // 0x1c0
    float fNextSceneTimer;                 // 0x1c4
    BGSCameraPath* pCameraPath;            // 0x1c8
    int eDialogueCameraAction;             // 0x1d0
    int eDialogueNewCameraAction;          // 0x1d4
    float fDialoguePathMaxTime;            // 0x1d8
    BGSCameraPath* pForceCameraPath;       // 0x1e0
    int eCameraZoom;                       // 0x1e8
    unsigned int uiShootActionsAvailable;  // 0x1ec
    unsigned int uiShootActionsPlayed;     // 0x1f0
    NiPoint3 CamRotation;                  // 0x1f4
    NiPoint3 CamTranslation;               // 0x200
    NiPoint3 PlayerStartingPos;            // 0x20c
};

// src: PC_PDB_2019 0x14083ac20
void DialogueCameraState::GetRotation(NiQuaternion& arRotation) const
{
    NiPoint3 kTarget = DAT_145c08da0;
    NiPoint3 kUp = DAT_1438487c0;
    const NiPoint3 kTranslation = CamTranslation;
    if (pCamera) {
        kTarget = pCamera->GetTargetPos();
    } else if (spDialogueTarget) {
        kTarget = spDialogueTarget->data.Location;
    } else if (spDialoguePlayer) {
        kTarget = spDialoguePlayer->GetLocationOnActor();
    }
    NiPoint3 kDirection(kTranslation.x - kTarget.x, kTranslation.y - kTarget.y, kTranslation.z - kTarget.z);
    kDirection.UnitizeGetLength();
    NiPoint3 kRight = UnitCross(kUp, kDirection);
    NiPoint3 kNormal = UnitCross(kDirection, kRight);
    NiMatrix3 dialogueCameraRot(kRight, -kDirection, kNormal);
    NiMatrix3 resultRot;
    resultRot.FromEulerAnglesZXY(CamRotation.z + FreeRotation.x, CamRotation.x + FreeRotation.y, CamRotation.y);
    dialogueCameraRot = dialogueCameraRot * resultRot;
    arRotation.FromRotation(dialogueCameraRot);
}
}   // namespace f4m_14083ac20
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
