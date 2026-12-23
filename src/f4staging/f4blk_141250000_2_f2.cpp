// src/f4staging/f4blk_141250000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <float.h>
#include <stdlib.h>

// @f4 0x1412523e0
namespace f4m_1412523e0 {
// Private layouts: include/ does not define these classes yet.
struct NiPoint2
{
    float x;
    float y;
};

struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
};

class InputEvent
{
public:
    virtual ~InputEvent();                            // 0x00
    virtual bool HasIDCode() const;                   // 0x08
    virtual const BSFixedString* QUserEvent() const;  // 0x10
    int eDevice;             // 0x08
    int iDeviceID;           // 0x0c
    int eEventType;          // 0x10
    char pad_014[4];         // 0x14
    InputEvent* pNext;       // 0x18
    unsigned int uiTimeCode; // 0x20
    int eHandled;            // 0x24
};

class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent; // 0x28
    int iIDCode;                // 0x30
    bool bDisabled;             // 0x34
    char pad_035[3];            // 0x35
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;        // 0x38
    float fHeldDownSecs; // 0x3c
};

class TESCamera;

class TESCameraState
{
public:
    virtual ~TESCameraState();  // 0x00
    char pad_008[0x10];         // 0x08
    TESCamera* rCamera;         // 0x18
    unsigned int uiID;          // 0x20
    char pad_024[4];            // 0x24
};

class ThirdPersonState : public TESCameraState
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);  // src: PC_PDB_2019 0x1412523e0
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
    void* p3rdPersonCameraObj;             // 0xd0
    void* p3rdPersonFOVControl;            // 0xd8
    void* spAnimatedBone;                  // 0xe0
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

// PlayerControls::Data for the two flags this function reads.
struct PlayerControlsData
{
    char pad_000[0x8a];        // 0x00
    bool bTogglePOV;           // 0x8a
    bool bVanityModeEnabled;   // 0x8b
};

// The actor's state block at +0x130 (bits 21..24 are its knock state).
struct PlayerObject
{
    char pad_000[0x130];
    unsigned int uiKnockStateFlags;
};

extern BSFixedString DAT_145a59220;   // UserEvents::TogglePOVStr
extern unsigned int DAT_145a59228;    // its local static guard
extern PlayerControlsData* DAT_1459da218;  // PlayerControls::pinstanceS
extern PlayerObject* DAT_145aa4388;        // pPlayer.m_pObject
extern const NiPoint2 DAT_145c08fd8;       // NiPoint2::ZERO
extern float DAT_14379a858;                // fTogglePOVDelay
extern float DAT_1438047e0;                // f1st3rdSwitchDelay_G
extern float DAT_143805130;                // fMinCurrentZoom_G
extern float DAT_1438051c0;                // fMouseWheelZoomIncrement_G
extern unsigned char DAT_1438053a0;        // bReturnTo1stPersonFromVanity

void FUN_142bc3ae0();                      // dynamic atexit destructor for TogglePOVStr
void* FUN_141b41d40(void* apThis, const char* apString);  // BSFixedString::BSFixedString
BSFixedString* FUN_140b3b9e0();             // UserEvents::QZoomIn
BSFixedString* FUN_140b3ba40();             // UserEvents::QZoomOut
bool FUN_140f42a90(PlayerControlsData* pControls);  // PlayerControls::QAllowChangePOV
void FUN_14124a230(void* pCamera);         // PlayerCamera::Force1stPerson
void FUN_1412539b0(ThirdPersonState* apState);  // ThirdPersonState::Set1stPersonSittingValues

void ThirdPersonState::HandleEvent(const ButtonEvent* apEvent)
{
    if ((DAT_145a59228 & 1) == 0)
    {
        DAT_145a59228 |= 1;
        FUN_141b41d40(&DAT_145a59220, "TogglePOV");
        atexit(FUN_142bc3ae0);
    }

    if (apEvent->QUserEvent()->pData == DAT_145a59220.pData)
    {
        if (apEvent->fValue == 0.0f || apEvent->fHeldDownSecs != 0.0f)
        {
            if (this->bTogglePOVPressRegistered && apEvent->fValue == 0.0f)
            {
                if (apEvent->fHeldDownSecs >= DAT_14379a858 && DAT_1459da218->bVanityModeEnabled)
                {
                    if ((this->fZoomChange == 0.0f
                            && this->_StartTogglePOVFreeRot.x == this->FreeRotation.x
                            && this->_StartTogglePOVFreeRot.y == this->FreeRotation.y)
                        || (DAT_1438053a0 && apEvent->fHeldDownSecs > DAT_1438047e0))
                    {
                        if ((DAT_145aa4388->uiKnockStateFlags & 0x1E00000) == 0
                            && FUN_140f42a90(DAT_1459da218))
                        {
                            const NiPoint2 kMaxRotation = { FLT_MAX, FLT_MAX };
                            this->fSavedZoomOffset = this->fCurrentZoomOffset;
                            this->fTargetZoomOffset = DAT_143805130;
                            this->_StartTogglePOVFreeRot = kMaxRotation;
                            this->bZoomingInto1st = true;
                            this->fZoomChange = FLT_MAX;
                        }
                    }
                    if (!this->bFreeRotationEnabled)
                        this->FreeRotation = DAT_145c08fd8;
                }
            }
        }
        else
        {
            const NiPoint2 freeRotation = this->FreeRotation;
            this->fZoomChange = 0.0f;
            this->bTogglePOVPressRegistered = true;
            this->_StartTogglePOVFreeRot = freeRotation;
        }

        if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
            this->bTogglePOVPressRegistered = false;
    }
    else if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f)
    {
        const BSFixedString* pZoomIn = FUN_140b3b9e0();
        const BSFixedString* pZoomOut;
        if (apEvent->QUserEvent()->pData == pZoomIn->pData
            || (pZoomOut = FUN_140b3ba40(), apEvent->QUserEvent()->pData == pZoomOut->pData))
        {
            if (!DAT_1459da218->bTogglePOV
                && !this->bAnimatorMode
                && !this->bZoomingInto1st
                && FUN_140f42a90(DAT_1459da218))
            {
                const BSFixedString* pZoomInEvent = FUN_140b3b9e0();
                if (apEvent->QUserEvent()->pData != pZoomInEvent->pData
                    || DAT_143805130 < this->fCurrentZoomOffset
                    || (DAT_145aa4388->uiKnockStateFlags & 0x1E00000) != 0)
                {
                    const BSFixedString* pZoomInCheck = FUN_140b3b9e0();
                    this->fTargetZoomOffset += (apEvent->QUserEvent()->pData == pZoomInCheck->pData ? -1.0f : 1.0f)
                        * DAT_1438051c0;
                    if (this->fTargetZoomOffset > 1.0f)
                        this->fTargetZoomOffset = 1.0f;
                    else if (this->fTargetZoomOffset < DAT_143805130)
                        this->fTargetZoomOffset = DAT_143805130;
                }
                else
                {
                    TESCamera* rCamera = this->rCamera;
                    this->fSavedZoomOffset = DAT_143805130;
                    FUN_14124a230(rCamera);
                    FUN_1412539b0(this);
                }
            }
        }
    }
}
}   // namespace f4m_1412523e0
