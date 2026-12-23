// src/f4staging/f4blk_140fe0000_c_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140fec3b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140fec3b0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
class BGSEquipIndex {
  public:
    unsigned uiIndex;
};
class NiAVObject {};
class NiNode : public NiAVObject {};
class BGSBodyPart {
  public:
    BSFixedString NodeName;
    BSFixedString TargetName;
};
template <class T> class NiPointer {
  public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BGSBodyPartData;
class BGSCameraShot;
class BGSCameraPath {
  public:
    bool GetZoomDefault();
};
class BGSSynchronizedAnimationManager;

// The camera path query returns a Boolean that guards the zoom timer update.
extern bool FUN_1404a0400(BGSCameraPath* self);
extern void FUN_1412be320(const char* apSoundName); // UIUtils::PlayMenuSound
extern NiNode* FUN_140e70ef0(AIProcess* self, const Actor& arActor, const BipedPtr& aspBiped,
                             BGSEquipIndex aEquipIndex);
extern BGSBodyPartData* FUN_140d6fdc0(const Actor* self); // Actor::GetBodyPartData
// The limb selector and action enum are both passed as 32-bit integers.
extern BGSBodyPart* FUN_14055f600(const BGSBodyPartData* self, int aType);
extern NiAVObject* FUN_141c93980(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph,
                                 bool abDefer);
extern bool FUN_140699530(int aeAction);           // ActionPoints::IsMeleeAttackAction
extern NiAVObject* FUN_140e78540(AIProcess* self); // AIProcess::GetTorsoNode
extern NiAVObject* FUN_1404a5480(const BGSCameraShot* self);
extern NiAVObject* FUN_1404a54a0(const BGSCameraShot* self);
template <class T> class BGSObjectInstanceT;
class TESObjectWEAP;
// Both member calls take their return slot after the object. The scene lookup takes a handle copy by address.
extern RefHandle* FUN_140811f00(const BGSSynchronizedAnimationManager* self, RefHandle* out, RefHandle* ahCompare);
// GetWeaponEquipIndex returns the address of the index read by GetWeaponBone.
extern BGSEquipIndex* FUN_140dffdd0(const Actor* self, BGSEquipIndex* out,
                                    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
class VATS {
  public:
    unsigned char pad_0000[0xc0];
    float fVATSPlaybackTimer;
};
extern VATS* DAT_1458e2a30;
extern float DAT_143726b88;

class TBO_InstanceData : public BSIntrusiveRefCounted {
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* p = spInstanceData;
        if (p) {
            long count = _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount));
            if (!count)
                delete p;
        }
    }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
// Construct an empty object instance for the equipment lookup.
extern void FUN_1402f7b50(BGSObjectInstance* self, TESForm* apObject, TBO_InstanceData* apData);

// TESObjectREFR virtual slots: 0x458 is Get3D(bool), 0x460 is Get3D(). Actor slot 0x510 returns the biped smart
// pointer.
struct RefSlots {
    unsigned char pad_0000[0x458];
    NiAVObject* (*Get3DFlag)(TESObjectREFR* self, bool abFirstPerson);
    NiAVObject* (*Get3D)(TESObjectREFR* self);
    unsigned char pad_0468[0x510 - 0x468];
    const BipedPtr& (*GetBiped)(Actor* self);
};
static inline const RefSlots* Slots(const TESObjectREFR* ref) {
    return *reinterpret_cast<const RefSlots* const*>(ref);
}

struct HitData {
    unsigned char pad_0000[0xc4];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class VATSCommand : public BSIntrusiveRefCounted {
  public:
    int eAction;
    RefHandle hTarget;
    int eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    unsigned char pad_0018[8];
    HitData hitData;
};
class BGSCameraShot {
  public:
    enum CAM_USER : int;
    bool IsInitialized() const;
    void InitCamera(TESObjectREFR* apAttackerRef, TESObjectREFR* apTargetRef, float afPlaybackTimer,
                    CAM_USER aeCamUser, float afTargetOffscreenBorder, float afTargetOffscreenSpring);
    void SetCameraLocation(NiAVObject* apLocation);
    void SetCameraTarget(NiAVObject* apTarget);
    unsigned char pad_0000[0x60];
    struct CAMERA_SHOT_DATA {
        int eCameraAction;
        int eLocation;
        int eTarget;
        unsigned iFlags;
        bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
        bool UseWeaponBone() const { return !TestFlag(2); }
        float fPlayerTimeMult, fTargetTimeMult, fGlobalTimeMult, fMaxTime, fMinTime;
    } Data;
};
class Projectile : public TESObjectREFR {
  public:
    void TurnOffParticles(bool abDetach);
    void TurnOffTracer();
    unsigned char pad_0110[0x260 - 0x110];
    unsigned __int64 uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class VATSCameraContext {
  public:
    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    unsigned char pad_0020[0x48 - 0x20];
    float fCameraTimer, fCameraMinTimer, fDynamicCamCutTime, fDynamicCamShotTimer, fDynamicCamActionTime;
    float fDynamicCamIntroTime, fDynamicCamOutroTime, fNextHitFrameSec;
    bool bAdvanceCameraShot, bHasFollowCamera, bHasHitCamera, bDynamicCameraTimes, bCalculateHitFrame;
    bool bForce1stPerson, bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime, fDollyPercentage, fDollyTime;
    bool bDollyToNewPos, bPlayCameraZoomSounds;

    void StartCameraImagespaceMod();
    void InitializeCamera(const VATSCommand& arCommand, const NiPointer<Actor>& aspVATSAttacker,
                          const NiPointer<TESObjectREFR>& aspVATSTarget,
                          const NiPointer<Projectile>& aspFirstProjectile,
                          const NiPointer<Projectile>& aspLastProjectile);
};

// src: PC_PDB_2019 0x140fec3b0
void VATSCameraContext::InitializeCamera(const VATSCommand& arCommand, const NiPointer<Actor>& aspVATSAttacker,
                                         const NiPointer<TESObjectREFR>& aspVATSTarget,
                                         const NiPointer<Projectile>& aspFirstProjectile,
                                         const NiPointer<Projectile>& aspLastProjectile) {
    if (!pCameraPath || !pCamera || pCamera->IsInitialized())
        return;
    int eLocation = pCamera->Data.eLocation;
    if (eLocation == 3) {
        RefHandle hlead;
        RefHandle hTarget = arCommand.hTarget;
        FUN_140811f00(DAT_1459d7608, &hlead, &hTarget);
        eLocation = hlead == arCommand.hTarget ? 2 : 0;
    }
    pCamera->InitCamera(aspVATSAttacker.m_pObject, aspVATSTarget.m_pObject, DAT_1458e2a30->fVATSPlaybackTimer,
                        static_cast<BGSCameraShot::CAM_USER>(1), 0.0f, 0.0f);
    DollyStartingPos = NiPoint3::ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    if (pCameraPath->GetZoomDefault()) {
        bDollyToNewPos = true;
        fDollyTime = DAT_143726b88;
    } else if (FUN_1404a0400(pCameraPath) && pCamera->Data.eCameraAction == 3) {
        bDollyToNewPos = true;
        float fTime = pCamera->Data.fMinTime;
        fDollyTime = fTime > 0.0f ? fTime : DAT_143726b88;
    }
    if (!bPlayCameraZoomSounds && pCamera->Data.eCameraAction == 2 &&
        (arCommand.hitData.TestFlag(3) || arCommand.hitData.TestFlag(4) || arCommand.hitData.TestFlag(5))) {
        bPlayCameraZoomSounds = true;
        FUN_1412be320("UIVATSCameraIn");
    } else if (bPlayCameraZoomSounds && pCamera->Data.eCameraAction != 2) {
        bPlayCameraZoomSounds = false;
        FUN_1412be320("UIVATSCameraOut");
    }

    Actor* pAttacker = aspVATSAttacker.m_pObject;
    NiAVObject* pRoot = Slots(pAttacker)->Get3DFlag(pAttacker, 0);
    NiAVObject *pWeaponBone = 0, *pTarget3D = 0, *pAim = 0;
    if (pCamera->Data.UseWeaponBone()) {
        BGSObjectInstanceT<TESObjectWEAP> kWeapon;
        FUN_1402f7b50(&kWeapon, 0, 0);
        AIProcess* pProcess = aspVATSAttacker->pCurrentProcess;
        Actor* pActor = aspVATSAttacker;
        BGSEquipIndex uiEquip;
        BGSEquipIndex* pIndex = FUN_140dffdd0(pActor, &uiEquip, kWeapon);
        const BipedPtr& biped = Slots(pActor)->GetBiped(pActor);
        pWeaponBone = FUN_140e70ef0(pProcess, *pActor, biped, *pIndex);
    }
    BGSBodyPartData* pPartData = FUN_140d6fdc0(aspVATSAttacker.m_pObject);
    if (pPartData) {
        BGSBodyPart* pPart = FUN_14055f600(pPartData, 0);
        if (pPart)
            pRoot = FUN_141c93980(pRoot, pPart->TargetName, true, true);
    }
    TESObjectREFR* pTarget = aspVATSTarget.m_pObject;
    if (pTarget) {
        Actor* pTargetActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        pTarget3D = Slots(pTarget)->Get3D(pTarget);
        if (pTargetActor && pTargetActor->pCurrentProcess) {
            AIProcess* pProc = pTargetActor->pCurrentProcess;
            if (FUN_140699530(arCommand.eAction) || !(pAim = arCommand.spAimAtObj.m_pObject))
                pAim = FUN_140e78540(pProc);
        }
    }
    switch (eLocation) {
    case 0:
        if (pWeaponBone)
            pCamera->SetCameraLocation(pWeaponBone);
        else
            pCamera->SetCameraLocation(pRoot);
        break;
    case 1:
        if (!FUN_1404a5480(pCamera)) {
            Projectile* pProj =
                aspFirstProjectile.m_pObject ? aspFirstProjectile.m_pObject : aspLastProjectile.m_pObject;
            if (pProj)
                pCamera->SetCameraLocation(Slots(pProj)->Get3D(pProj));
            else if (pWeaponBone)
                pCamera->SetCameraTarget(pWeaponBone);
            else
                pCamera->SetCameraTarget(pRoot);
        }
        break;
    case 2:
        if (pAim)
            pCamera->SetCameraLocation(pAim);
        else if (pTarget3D)
            pCamera->SetCameraLocation(pTarget3D);
        else if (pWeaponBone)
            pCamera->SetCameraLocation(pWeaponBone);
        else
            pCamera->SetCameraLocation(pRoot);
        break;
    }

    int eTarget = pCamera->Data.eTarget;
    if (eTarget == 3) {
        RefHandle hlead;
        RefHandle hTarget = arCommand.hTarget;
        FUN_140811f00(DAT_1459d7608, &hlead, &hTarget);
        eTarget = hlead == arCommand.hTarget ? 2 : 0;
    }
    switch (eTarget) {
    case 0:
        if (pWeaponBone)
            pCamera->SetCameraTarget(pWeaponBone);
        else
            pCamera->SetCameraTarget(pRoot);
        break;
    case 1:
        if (!FUN_1404a54a0(pCamera)) {
            const NiPointer<Projectile>& rProj =
                aspFirstProjectile.m_pObject ? aspFirstProjectile : aspLastProjectile;
            Projectile* pProj = rProj.m_pObject;
            if (pProj) {
                if (pProj->TestFlag(26))
                    pProj->TurnOffParticles(false);
                if (pCamera->Data.TestFlag(4))
                    pProj->TurnOffTracer();
                pCamera->SetCameraTarget(Slots(pProj)->Get3D(pProj));
            } else {
                if (pWeaponBone)
                    pCamera->SetCameraTarget(pWeaponBone);
                else
                    pCamera->SetCameraTarget(pRoot);
            }
        }
        break;
    case 2:
        if (pAim)
            pCamera->SetCameraTarget(pAim);
        else if (pTarget3D)
            pCamera->SetCameraTarget(pTarget3D);
        else if (pWeaponBone)
            pCamera->SetCameraTarget(pWeaponBone);
        else
            pCamera->SetCameraTarget(pRoot);
        break;
    }
    StartCameraImagespaceMod();
}
}   // namespace f4m_140fec3b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
