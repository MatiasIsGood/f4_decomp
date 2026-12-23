// src/f4staging/f4blk_140fe0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140fee850
namespace f4m_140fee850 {
// src: PC_PDB_2019 0x140fee850

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_SWING = 3
};

namespace ActionPoints {
    enum Action {
        kAction_None = 0
    };
}

extern bool FUN_140699520(ActionPoints::Action aeAction);
extern bool FUN_140699530(ActionPoints::Action aeAction);
extern bool DAT_1437b3168;
extern int32_t DAT_143726990;

struct __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;

    NiPoint3A operator-(const NiPoint3A& arOther) const {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arOther.x)));
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual NiPoint3 GetBoundHalfExtents() const;
    virtual void vf4a8(); virtual void vf4b0(); virtual void vf4b8();
    virtual void vf4c0(); virtual void vf4c8(); virtual void vf4d0(); virtual void vf4d8();
    virtual void vf4e0(); virtual void vf4e8(); virtual void vf4f0(); virtual void vf4f8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0(); virtual void vf5b8();
    virtual void vf5c0(); virtual void vf5c8(); virtual void vf5d0(); virtual void vf5d8();
    virtual void vf5e0(); virtual void vf5e8(); virtual void vf5f0(); virtual void vf5f8();
    virtual bool IsDead(bool abNotEssential) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48;
    uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8;
    uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8;
    NiPoint3A position;
};

class Projectile : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }
    void Assign(TESObjectREFR* apNew) {
        TESObjectREFR* old = m_pObject;
        if (old != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->handleRef.uiRefCount);
            }
            m_pObject = apNew;
            if (old) {
                old->handleRef.DecRefCount();
            }
        }
    }

    TESObjectREFR* m_pObject;
};

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut) {
    const unsigned int handle = *apHandle;
    if (handle == 0) {
        arOut.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = DAT_1438cd030[index];
    TESObjectREFR* obj = entry.pObject
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.pObject) - 0x20)
        : 0;
    arOut.Assign(obj);
    if ((entry.uiFlags & 0x3e00000) == age && (entry.uiFlags & 0x4000000) != 0) {
        return arOut.m_pObject != 0;
    }
    arOut.Assign(0);
    return false;
}

class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;

class BGSCameraShot {
public:
    enum CAM_ACTION {
        kAction_Shoot = 0,
        kAction_Fly = 1,
        kAction_Hit = 2
    };

    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CAM_ACTION eAction;
};

class VATSCommand {
public:
    uint32_t uiRefCount;
    ActionPoints::Action eAction;
    unsigned int hTarget;
    int32_t eLimb;
    void* spAimAtObj;
    uint64_t unk18;
    uint64_t hitData[28];
    void* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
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
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(
        const VATSCommand& arCommand,
        ATTACK_STATE_ENUM aeAttackerState,
        const NiPointer<Projectile>& aspFirstProjectile,
        const NiPointer<Projectile>& aspLastProjectile);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    VATSCommand* spCameraCommand;
    VATSCommand* spPreviousCommand;
    float fCameraTimer;
    float fCameraMinTimer;
    float fDynamicCamCutTime;
    float fDynamicCamShotTimer;
    float fDynamicCamActionTime;
    float fDynamicCamIntroTime;
    float fDynamicCamOutroTime;
    float fNextHitFrameSec;
    bool bAdvanceCameraShot;
    bool bHasFollowCamera;
    bool bHasHitCamera;
    bool bDynamicCameraTimes;
    bool bCalculateHitFrame;
    bool bForce1stPerson;
    bool bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime;
    float fDollyPercentage;
    float fDollyTime;
    bool bDollyToNewPos;
    bool bPlayCameraZoomSounds;
};

void VATSCameraContext::UpdateCurrentCameraAction(
    const VATSCommand& arCommand,
    ATTACK_STATE_ENUM aeAttackerState,
    const NiPointer<Projectile>& aspFirstProjectile,
    const NiPointer<Projectile>& aspLastProjectile) {
    SmartPtr_14000ac90 spref;
    ResolveHandle_14000ac90(&arCommand.hTarget, spref);

    if (FUN_140699530(arCommand.eAction)) {
        if (eCameraAction == BGSCameraShot::kAction_Shoot) {
            if (aeAttackerState >= ATTACK_STATE_SWING || (spref.m_pObject && spref.m_pObject->IsDead(false))) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
            if (eCameraAction == BGSCameraShot::kAction_Hit && fCameraMinTimer == 0.0f) {
                bAdvanceCameraShot = true;
            }
        }
    } else if (DAT_1437b3168 && FUN_140699520(arCommand.eAction) && arCommand.bShotFired && arCommand.ucFireShots == 0) {
        eCameraAction = BGSCameraShot::kAction_Hit;
    } else if (bDynamicCameraTimes) {
        if (aspFirstProjectile.m_pObject && bHasFollowCamera) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        } else if (!arCommand.bShotFired) {
            eCameraAction = BGSCameraShot::kAction_Shoot;
        } else if (bHasHitCamera) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        }
    } else {
        if (aspFirstProjectile.m_pObject && eCameraAction == BGSCameraShot::kAction_Shoot) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        }
        if (!aspFirstProjectile.m_pObject && !aspLastProjectile.m_pObject) {
            if (eCameraAction == BGSCameraShot::kAction_Fly) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
        } else if (!aspFirstProjectile.m_pObject) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (aspLastProjectile.m_pObject && (!pCamera || pCamera->eAction == BGSCameraShot::kAction_Hit)) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (spref.m_pObject) {
            int32_t hitDist1 = DAT_143726990;
            float dist1 = (spref.m_pObject->position - aspFirstProjectile.m_pObject->position).Length();
            if (dist1 < static_cast<float>(hitDist1) + spref.m_pObject->GetBoundHalfExtents().y) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            } else if (aspLastProjectile.m_pObject) {
                int32_t hitDist2 = DAT_143726990;
                float dist2 = (spref.m_pObject->position - aspLastProjectile.m_pObject->position).Length();
                if (dist2 < static_cast<float>(hitDist2) + spref.m_pObject->GetBoundHalfExtents().y) {
                    eCameraAction = BGSCameraShot::kAction_Hit;
                }
            }
        }
    }

    spref.Release();
}
}   // namespace f4m_140fee850
