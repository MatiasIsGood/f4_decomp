// src/f4staging/f4blk_140fe0000_b_f5_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "NiPoint3A.h"
#include <float.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x140febdd0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140febdd0 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DAT_142c4a520;  // Infinity mask for the vector length.
extern BSFixedString DAT_1458d53c8; // Clip event name.

class BGSEquipIndex {
  public:
    unsigned int uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;

// VATS camera timing settings.
extern float DAT_143726a80;
extern float DAT_143726a98;
extern float DAT_143726ab0;
extern float DAT_143726ac8;
extern float DAT_143726ae0;
extern float DAT_1437b3288;

// Action codes travel as 32-bit enum values. The two predicates have separate entry points.
extern bool FUN_140699520(int aeAction);
extern bool FUN_140699530(int aeAction);

static inline __m128 Length(__m128 V) {
    __m128 vLengthSq = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    __m128 vResult = _mm_sqrt_ps(vLengthSq);
    vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DAT_142c4a520));
    return vResult;
}

class TBO_InstanceData : public BSIntrusiveRefCounted {
  public:
    virtual ~TBO_InstanceData();
};

class BGSProjectile;

class TESObjectWEAP {
  public:
    struct RangedData {
        BGSProjectile* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
    };
    struct InstanceData : public TBO_InstanceData {
        unsigned char pad_0010[0x98 - 0x10];
        RangedData* pRangedData;
        unsigned char pad_00a0[0xc8 - 0xa0];
        float fSpeed;
        unsigned char pad_00cc[0x110 - 0xcc];
        unsigned int uiFlags;
        bool IsBoltAction() const { return (uiFlags >> 22) & 1; }
    };
    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    unsigned char pad_0000[0x198];
    InstanceData WeaponData;
};

template <class T> class NiPointer {
  public:
    T* m_pObject;
};
template <class T, template <class> class Mgr> class BSTSmartPointer {
  public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
};

class NiAVObject {
  public:
    unsigned char pad_0000[0x70];
    NiTransform m_kWorld;
};

class Projectile : public TESObjectREFR {
  public:
    float GetSpeed() const;
};

template <class T> class BGSObjectInstanceT {
  public:
    T* pObject;
    BSTSmartPointer<typename T::InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
    ~BGSObjectInstanceT() {
        typename T::InstanceData* p = spInstanceData.pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
};

typedef BGSObjectInstanceT<TESObjectWEAP> CurrentWeapon;
// GetCurrentWeapon passes the actor first and its return storage second.
extern CurrentWeapon* FUN_140dffd00(const Actor* self, CurrentWeapon* result, BGSEquipIndex aEquipIndex);

class VATSCommand : public BSIntrusiveRefCounted {
  public:
    int eAction;
    unsigned char pad_0008[8];
    NiPointer<NiAVObject> spAimAtObj;
    unsigned char pad_0018[0x10c - 0x18];
    float fMinActionTime;
    unsigned char pad_0110[0x120 - 0x110];
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
};

class BGSCameraShot {
  public:
    enum CAM_ACTION : unsigned int;
    enum CAM_OBJECT : unsigned int;
    struct CAMERA_SHOT_DATA {
        CAM_ACTION eCameraAction;
        CAM_OBJECT eLocation;
        CAM_OBJECT eTarget;
        unsigned int iFlags;
        float fPlayerTimeMult;
        float fTargetTimeMult;
        float fGlobalTimeMult;
        float fMaxTime;
        float fMinTime;
    };
    unsigned char pad_0000[0x60];
    CAMERA_SHOT_DATA Data;
};

class BGSCameraPath;
class VATSCameraContext {
  public:
    void GetDynamicCameraTimes(float* apfIntroTime, float* apfDynamicTime, float* apfOutroTime,
                               const NiPointer<Actor>& aspVATSAttacker,
                               const NiPointer<TESObjectREFR>& aspVATSTarget,
                               const NiPointer<Projectile>& aspFirstProjectile,
                               const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);
    static float ScaleByPlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    class ImageSpaceModifierInstanceForm* pImagespaceMod;
    class ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;
    float fCameraTimer, fCameraMinTimer;
    float fDynamicCamCutTime, fDynamicCamShotTimer, fDynamicCamActionTime;
    float fDynamicCamIntroTime, fDynamicCamOutroTime;
    float fNextHitFrameSec;
};

// The clip lookup takes the actor handle by reference and writes two times.
extern bool FUN_140fe7450(const NiPointer<Actor>& arActor, const BSFixedString& arEventName, float& arEventTimeSec,
                          float& arCurrentClipTimeSec);

// GetBoltChargeTime receives the object first and instance data second.
// @f4-second-body 0x140359760
float FUN_140359760(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData) {
    float seconds;
    if (apData && apData->pRangedData)
        seconds = apData->pRangedData->fBoltChargeSeconds;
    else if (self->WeaponData.pRangedData)
        seconds = self->WeaponData.pRangedData->fBoltChargeSeconds;
    else
        seconds = 0.0f;
    return seconds / (apData ? apData->fSpeed : self->WeaponData.fSpeed);
}

extern const float DAT_142c7f024;
// GetFireTime receives the object first and instance data second.
// @f4-second-body 0x140663400
float FUN_140663400(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData) {
    float seconds = DAT_142c7f024;
    const TESObjectWEAP::RangedData* ranged = apData ? apData->pRangedData : 0;
    if (!ranged)
        ranged = self->WeaponData.pRangedData;
    if (ranged)
        seconds = ranged->fFireSeconds;
    return seconds / (apData ? apData->fSpeed : self->WeaponData.fSpeed);
}

class VATS {
  public:
    float GetPlayerUpdateMult() const;
};
extern VATS* DAT_1458e2a30;

// ScaleByInversePlayerMult uses the current multiplier only for synchronized animation.
// @f4-second-body 0x140fed800
float FUN_140fed800(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult) {
    float playerMult =
        abUseCurrentPlayerMult ? DAT_1458e2a30->GetPlayerUpdateMult() : arCameraShot.Data.fPlayerTimeMult;
    float scale = playerMult * arCameraShot.Data.fGlobalTimeMult;
    if (scale > 0.0f)
        afTime /= scale;
    return afTime;
}

// src: PC_PDB_2019 0x140febdd0
void VATSCameraContext::GetDynamicCameraTimes(
    float* apfIntroTime, float* apfDynamicTime, float* apfOutroTime, const NiPointer<Actor>& aspVATSAttacker,
    const NiPointer<TESObjectREFR>& aspVATSTarget, const NiPointer<Projectile>& aspFirstProjectile,
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand) {
    float introTime = 0.0f;
    float dynamicTime = 0.0f;
    float outroTime = 0.0f;
    if (pCamera && spCameraCommand && FUN_140699520(spCameraCommand->eAction) && aspVATSAttacker.m_pObject &&
        aspCommand.pPtr) {
        if (pCamera->Data.eCameraAction == 0) {
            if (FUN_140699530(spCameraCommand->eAction))
                introTime = DAT_143726a98;
            else if (spCameraCommand->bAttackChanceHit)
                introTime = DAT_143726ab0;
            else
                introTime = DAT_143726ac8;
            introTime += pCamera->Data.fMaxTime;
            if (introTime < 0.0f)
                introTime = 0.0f;
            if (spPreviousCommand && spPreviousCommand->eAction == 0xb) {
                introTime -= spPreviousCommand->fMinActionTime;
                if (introTime < 0.0f)
                    introTime = 0.0f;
            }
            CurrentWeapon weapon;
            FUN_140dffd00(aspVATSAttacker.m_pObject, &weapon, DAT_1458e2998);
            if (fNextHitFrameSec != FLT_MAX) {
                BSSimpleList<BGSCameraShot*>* pNode = pCameraList;
                if (pCamera) {
                    while (pNode) {
                        if (pNode->m_item == pCamera) {
                            pNode = pNode->m_pkNext;
                            break;
                        }
                        pNode = pNode->m_pkNext;
                    }
                }
                if (pNode && pNode->m_item) {
                    BGSCameraShot* pNext = pNode->m_item;
                    float shotTime = ScaleByPlayerMult(pNext->Data.fMaxTime, *pNext, aspCommand->bSyncedAnim);
                    shotTime = FUN_140fed800(shotTime + fNextHitFrameSec, *pCamera, aspCommand->bSyncedAnim);
                    if (shotTime < 0.0f)
                        shotTime = 0.0f;
                    introTime = shotTime - pNext->Data.fMaxTime;
                }
                fNextHitFrameSec = FLT_MAX;
            } else if (weapon.pObject) {
                TESObjectWEAP* pWeap = weapon.pObject;
                TESObjectWEAP::InstanceData* pInst = weapon.spInstanceData.pPtr;
                if (pInst ? pInst->IsBoltAction() : pWeap->WeaponData.IsBoltAction()) {
                    if (spPreviousCommand && FUN_140699520(spPreviousCommand->eAction)) {
                        float fcurrentFromClipData = -1.0f;
                        float funused;
                        if (FUN_140fe7450(aspVATSAttacker, DAT_1458d53c8, funused, fcurrentFromClipData)) {
                            float shotTime =
                                FUN_140359760(weapon.pObject, weapon.spInstanceData.pPtr) - fcurrentFromClipData;
                            float maxTime = DAT_143726a80 + introTime;
                            if (shotTime > maxTime)
                                shotTime = maxTime;
                            else if (shotTime < 0.0f)
                                shotTime = 0.0f;
                            shotTime = FUN_140fed800(shotTime, *pCamera, false);
                            if (!(introTime > shotTime))
                                introTime = shotTime;
                        }
                    }
                }
                dynamicTime = FUN_140663400(weapon.pObject, weapon.spInstanceData.pPtr);
                if (spCameraCommand->ucFireShots > 1) {
                    float shotsPerSecond = weapon.pObject->GetShotsPerSecond(weapon.spInstanceData.pPtr);
                    float shotInterval = shotsPerSecond > 0.0f ? 1.0f / shotsPerSecond : 0.0f;
                    dynamicTime = (float)(spCameraCommand->ucFireShots - 1) * shotInterval + dynamicTime;
                    dynamicTime += 0.1f;
                }
                dynamicTime = FUN_140fed800(dynamicTime, *pCamera, false);
                if (!(dynamicTime > DAT_1437b3288))
                    dynamicTime = DAT_1437b3288;
            }
        } else if (pCamera->Data.eCameraAction == 1) {
            if (aspFirstProjectile.m_pObject && aspVATSTarget.m_pObject && aspCommand->spAimAtObj.m_pObject) {
                float speed = aspFirstProjectile.m_pObject->GetSpeed();
                float timeScale = pCamera->Data.fGlobalTimeMult * pCamera->Data.fPlayerTimeMult;
                if (speed > 0.0f && timeScale > 0.0f) {
                    timeScale *= speed;
                    __declspec(align(16)) NiPoint3A targetPos(
                        aspCommand->spAimAtObj.m_pObject->m_kWorld.m_Translate);
                    __m128 vDelta =
                        _mm_sub_ps(aspFirstProjectile.m_pObject->data.Location, _mm_load_ps(&targetPos.x));
                    introTime = _mm_cvtss_f32(Length(vDelta)) / timeScale;
                }
                float maxTime = pCamera->Data.fMaxTime;
                if (maxTime > 0.0f && !(introTime < maxTime))
                    introTime = maxTime;
            }
        } else if (pCamera->Data.eCameraAction == 2) {
            introTime = DAT_143726ae0;
        }
        float remainingTime = pCamera->Data.fMinTime - introTime - dynamicTime;
        if (remainingTime >= 0.0f)
            outroTime = remainingTime;
    }
    if (apfIntroTime)
        *apfIntroTime = introTime;
    if (apfDynamicTime)
        *apfDynamicTime = dynamicTime;
    if (apfOutroTime)
        *apfOutroTime = outroTime;
}
}   // namespace f4m_140febdd0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
