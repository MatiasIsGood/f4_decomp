// src/f4staging/f4blk_140fe0000_d_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "NiPointer.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140fedea0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fedea0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BGSCameraPath;
class BGSCameraPathManager;

class BSTimer;
class PlayerCamera;
class TaskQueueInterface;
class VATSCameraContext;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class VATSCommand;

extern void FUN_1402bfcd0(VATSCommand *apPtr); // BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(const BSTSmartPointer &o) : pPtr(o.pPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }
  ~BSTSmartPointer() { FUN_1402bfcd0(pPtr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &o) {
    T *pNew = o.pPtr;
    if (pNew != pPtr) {
      T *pOld = pPtr;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pPtr = pNew;
      FUN_1402bfcd0(pOld);
    }
    return *this;
  }
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
  int eAction; // 0x4
  RefHandle hTarget;
  char commandData[0x120 - 0xc];
  unsigned char ucFlags0;
  unsigned char ucFlags1; // 0x121: bit 3 = the hit-frame flag, bit 4 = keeps the calculate flag
  unsigned char ucFlags2; // 0x122: bit 2 = synced animation
};
class NiAVObject : public NiRefObject {
public:
  char sceneData[0x90];
  NiPoint3 worldTranslate; // 0xa0
};

// The indirect call takes the reference and a first-person flag through slot 0x458.
struct RefSlots {
  char pad0[0x458];
  NiAVObject *(*Get3D)(TESObjectREFR *self, bool abFirstPerson);
};

class ImageSpaceModifierInstanceForm {
public:
  char pad[0x18];
  NiPointer<NiAVObject> spTarget; // 0x18
  void SetTarget(NiAVObject *apTarget) { spTarget = apTarget; }
};
class ImageSpaceModifierInstanceRB {
public:
  char pad[0x10];
  float fStrength; // 0x10
};

class Projectile;

class BGSCameraShot {
public:
  bool IsFirstPerson() const {
    unsigned int uiFlags = flags;
    return (uiFlags >> 3) & 1;
  }
  char shotHeader[0x60];
  int eCamAction; // 0x60
  char shotData[8];
  unsigned int flags; // 0x6c
  char timingData[8];
  float fTimeMultiplier; // 0x78
};

class BGSEquipIndex {
public:
  unsigned int uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;

class TESObjectWEAP {
public:
  struct InstanceData {
    virtual ~InstanceData();
    volatile long refCount;
    char pad[0x110 - 0xc];
    unsigned int flags;
  };
  char pad[0x2a8];
  unsigned int flags;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstance;
  bool TestFlag(unsigned int auiBit) const {
    if (pInstance)
      return (pInstance->flags >> auiBit) & 1;
    return (pObject->flags >> auiBit) & 1;
  }
  ~BGSObjectInstanceT() {
    typename T::InstanceData *p = pInstance;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
// The call takes the player in rcx and the returned instance in rdx.
class PlayerCharacter : public Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex aEquipIndex) const;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

class BGSCameraPath : public TESForm {
public:
  char pathData[8];
  BSSimpleList<BGSCameraShot *> cameraShots;
  unsigned char flags;
};

extern void FUN_140fed8a0(VATSCameraContext *self, const NiPointer<Actor> &aspVATSAttacker,
                          const NiPointer<TESObjectREFR> &aspVATSTarget,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          VATSCommandPtr aspCommand); // SetCameraTimes
extern void FUN_140febbd0(VATSCameraContext *self);   // ClearContext
extern bool FUN_1404a34c0(const BGSCameraShot *self); // BGSCameraShot::IsInitialized
extern BGSCameraPath *FUN_1404a21f0(BGSCameraPathManager *self, TESObjectREFR *apActionRef,
                                    TESObjectREFR *apTargetRef, float &afMaxTime);
extern void FUN_1404a55e0(); // BGSCameraShot::ResetPath
// The attack state and action enums each occupy a 32-bit argument register.
extern void FUN_140fee850(VATSCameraContext *self, const VATSCommand &arCommand, int aeAttackerState,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          const NiPointer<Projectile> &aspLastProjectile); // UpdateCurrentCameraAction
extern bool FUN_140699530(int aeAction);                                   // ActionPoints::IsMeleeAttackAction
extern bool FUN_140fe75a0(const NiPointer<Actor> &arVATSAttacker, const NiPointer<TESObjectREFR> &arVATSTarget,
                          float &arHitFrameSec, bool abSyncedAnim,
                          bool abAutomaticMelee); // GetTimeUntilImpactFrameSec
extern void FUN_14124a230(PlayerCamera *self);    // PlayerCamera::Force1stPerson
extern const BSFixedString &FUN_14204c1b0();      // InterfaceStrings::QScopeMenu
// The message type is passed as a 32-bit enum in edx.
extern void FUN_14204f590(const BSFixedString &arMenuName, int aeType, unsigned int auiData); // SendUIMessage
extern void FUN_140d5e030(TaskQueueInterface *self, bool abFirstPerson, bool abCull); // QueueCullPlayerGeometry
extern void FUN_1404a3510(BGSCameraShot *self);                                       // BGSCameraShot::FreeCamera
extern void FUN_14124ab10(PlayerCamera *self); // PlayerCamera::ForceVATSMode
extern void FUN_140fec3b0(VATSCameraContext *self, const VATSCommand &arCommand,
                          const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspVATSTarget,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          const NiPointer<Projectile> &aspLastProjectile);                // InitializeCamera
extern bool FUN_141249d70(PlayerCamera *self, NiPoint3 &arPosition, bool abAddPlayerPos); // GetCameraPosition
extern NiAVObject *FUN_1404a54a0(const BGSCameraShot *self); // BGSCameraShot::GetTargetNode
extern void FUN_1404a5600(bool abEnable);                    // SetEnableFOVChange
extern void FUN_1404a4050(BGSCameraShot *self, float afTime, NiPoint3 amidGroundPoint); // BGSCameraShot::Update
extern void FUN_1412be320(const char *apSoundNameA);                                    // UIUtils::PlayMenuSound
// The camera receives a pointer to a three-component point in rdx instead of three scalar angles.
extern void FUN_14124abb0(PlayerCamera *self, const NiPoint3 &arRotation);
extern void FUN_141b139a0(BSTimer *self, float afMult, bool abNow); // BSTimer::SetGlobalTimeMultiplier

extern SettingT<GameSettingCollection> fVATSCommandIntroTime;
extern SettingT<GameSettingCollection> fVATSCameraCutAwayDistance;
extern SettingT<GameSettingCollection> fVATSCameraDollyMin;
extern SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap;

extern float DAT_145b5b6d4;
extern NiPoint3 DAT_1438487e0;
extern BGSCameraPathManager *DAT_1459d9850;
extern PlayerCharacter *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern TaskQueueInterface *DAT_145ac64f0;
extern BSTimer DAT_145b5b6c0;

class VATSCameraContext {
public:
  void UpdateCamera(const VATSCommandPtr &aspCurrentCommand, const NiPointer<Actor> &aspVATSAttacker,
                    const NiPointer<TESObjectREFR> &aspVATSTarget, float afCurrentCommandTime,
                    float afPlaybackTime, const NiPointer<Projectile> &aspFirstProjectile,
                    const NiPointer<Projectile> &aspLastProjectile, BGSCameraPath *apNewPath);

  BGSCameraPath *pForceCameraPath;                        // 0x0
  BGSCameraPath *pCameraPath;                             // 0x8
  BSSimpleList<BGSCameraShot *> *pCameraList;             // 0x10
  BGSCameraShot *pCamera;                                 // 0x18
  ImageSpaceModifierInstanceForm *pImagespaceMod;         // 0x20
  ImageSpaceModifierInstanceRB *pTransitionImagespaceMod; // 0x28
  int eCameraAction;                                      // 0x30
  char alignment[4];
  VATSCommandPtr spCameraCommand;   // 0x38
  VATSCommandPtr spPreviousCommand; // 0x40
  float fCameraTimer;               // 0x48
  float fCameraMinTimer;            // 0x4c
  float fDynamicCamCutTime;         // 0x50
  float fDynamicCamShotTimer;       // 0x54
  float fDynamicCamActionTime;      // 0x58
  float fDynamicCamIntroTime;       // 0x5c
  float fDynamicCamOutroTime;       // 0x60
  float fNextHitFrameSec;           // 0x64
  bool bAdvanceCameraShot;          // 0x68
  bool bHasFollowCamera;            // 0x69
  bool bHasHitCamera;               // 0x6a
  bool bDynamicCameraTimes;         // 0x6b
  bool bCalculateHitFrame;          // 0x6c
  bool bForce1stPerson;             // 0x6d
  bool bCameraPathFinished;         // 0x6e
  char pad6f;
  NiPoint3 DollyStartingPos;  // 0x70
  float fDollyStartTime;      // 0x7c
  float fDollyPercentage;     // 0x80
  float fDollyTime;           // 0x84
  bool bDollyToNewPos;        // 0x88
  bool bPlayCameraZoomSounds; // 0x89
};

// src: PC_PDB_2019 0x140fedea0
void VATSCameraContext::UpdateCamera(const VATSCommandPtr &aspCurrentCommand,
                                     const NiPointer<Actor> &aspVATSAttacker,
                                     const NiPointer<TESObjectREFR> &aspVATSTarget, float afCurrentCommandTime,
                                     float afPlaybackTime, const NiPointer<Projectile> &aspFirstProjectile,
                                     const NiPointer<Projectile> &aspLastProjectile, BGSCameraPath *apNewPath) {
  if (spCameraCommand.pPtr != aspCurrentCommand.pPtr) {
    spPreviousCommand = spCameraCommand;
    spCameraCommand = aspCurrentCommand;
    if (spPreviousCommand.pPtr && (spPreviousCommand.pPtr->eAction == 0xb || spPreviousCommand.pPtr->eAction == 5))
      FUN_140fed8a0(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCurrentCommand);
    else
      FUN_140febbd0(this);
  }

  if (pCamera && FUN_1404a34c0(pCamera) && afCurrentCommandTime > fVATSCommandIntroTime.Float() &&
      aspCurrentCommand.pPtr->eAction != 0xb && aspCurrentCommand.pPtr->eAction != 5) {
    float fMin = fCameraMinTimer - DAT_145b5b6d4;
    if (fMin < 0.0f)
      fMin = 0.0f;
    fCameraMinTimer = fMin;
    float fTimer = fCameraTimer - DAT_145b5b6d4;
    if (fTimer < 0.0f)
      fTimer = 0.0f;
    fCameraTimer = fTimer;
    fDynamicCamShotTimer = DAT_145b5b6d4 + fDynamicCamShotTimer;
  }

  if (!pCameraList || apNewPath) {
    if (apNewPath)
      pCameraPath = apNewPath;
    else {
      float fcameraPathMaxTime = 0.0f;
      pCameraPath = pForceCameraPath ? pForceCameraPath
                                     : FUN_1404a21f0(DAT_1459d9850, aspVATSAttacker,
                                                     aspVATSTarget, fcameraPathMaxTime);
    }
    FUN_1404a55e0();
    pCameraList = pCameraPath ? &pCameraPath->cameraShots : 0;
    bCameraPathFinished = false;
    if (pCameraPath)
      bDynamicCameraTimes = (pCameraPath->flags >> 2) & 1;
    for (BSSimpleList<BGSCameraShot *> *pNode = pCameraList; pNode && pNode->m_item; pNode = pNode->m_pkNext) {
      bHasFollowCamera = bHasFollowCamera || pNode->m_item->eCamAction == 1;
      bHasHitCamera = bHasHitCamera || pNode->m_item->eCamAction == 2;
    }
    bAdvanceCameraShot = true;
  }

  FUN_140fee850(this, *aspCurrentCommand.pPtr, aspVATSAttacker->nMeleeAttackState, aspFirstProjectile,
                aspLastProjectile);

  BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->FUN_140dffd00(DAT_1458e2998);

  if (pCamera && FUN_140699530(spCameraCommand.pPtr->eAction)) {
    if (pCamera->eCamAction == 0 && (spCameraCommand.pPtr->ucFlags1 & 8) && !(fDynamicCamCutTime < 0.0f))
      fDynamicCamCutTime = -1.0f;
    if (bCalculateHitFrame) {
      bCalculateHitFrame = false;
      bool bAutomaticMelee = weapon.pObject && weapon.TestFlag(15);
      FUN_140fe75a0(aspVATSAttacker, aspVATSTarget, fNextHitFrameSec, (spCameraCommand.pPtr->ucFlags2 >> 2) & 1,
                    bAutomaticMelee);
      FUN_140fed8a0(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, spCameraCommand);
    }
  }

  if (pCamera) {
    if (bDynamicCameraTimes)
      bAdvanceCameraShot =
          bAdvanceCameraShot || (fDynamicCamCutTime >= 0.0f && fDynamicCamCutTime < fDynamicCamShotTimer);
    else
      bAdvanceCameraShot = bAdvanceCameraShot ||
                           (fCameraMinTimer <= 0.0f && eCameraAction > pCamera->eCamAction) ||
                           fCameraTimer <= 0.0f;
  }

  bool bScope = weapon.pObject && weapon.TestFlag(21);

  while (bAdvanceCameraShot) {
    BGSCameraShot *pOld = pCamera;
    BSSimpleList<BGSCameraShot *> *pNode = pCameraList;
    bAdvanceCameraShot = false;
    if (pOld) {
      while (pNode) {
        if (pNode->m_item == pOld) {
          pNode = pNode->m_pkNext;
          break;
        }
        pNode = pNode->m_pkNext;
      }
    }
    BGSCameraShot *pNext = pNode ? pNode->m_item : 0;
    if (pNext) {
      if (pOld)
        FUN_1404a3510(pOld);
      fDynamicCamCutTime = -1.0f;
      pCamera = pNext;
      fCameraTimer = 0.0f;
      fCameraMinTimer = 0.0f;
      fDynamicCamShotTimer = 0.0f;
      fDynamicCamActionTime = 0.0f;
      fDynamicCamIntroTime = 0.0f;
      fDynamicCamOutroTime = 0.0f;
    }
    bCameraPathFinished = pNext == 0;
    if (!bCameraPathFinished) {
      FUN_140fed8a0(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCurrentCommand);
      if (pCamera && (pCamera->IsFirstPerson() || bForce1stPerson)) {
        FUN_14124a230(DAT_1458ceb28);
        if (bScope) {
          FUN_14204f590(FUN_14204c1b0(), 1, 2);
          FUN_140d5e030(DAT_145ac64f0, true, true);
        }
      } else {
        FUN_14124ab10(DAT_1458ceb28);
        if (bScope)
          FUN_14204f590(FUN_14204c1b0(), 3, 3);
      }
      if (pCamera && !FUN_1404a34c0(pCamera)) {
        FUN_140fec3b0(this, *aspCurrentCommand.pPtr, aspVATSAttacker, aspVATSTarget, aspFirstProjectile,
                      aspLastProjectile);
        if (!FUN_1404a34c0(pCamera))
          bAdvanceCameraShot = true;
      }
    }
  }

  if (pCamera) {
    if (FUN_1404a34c0(pCamera)) {
      if (bDollyToNewPos && fDollyStartTime < 0.0f) {
        fDollyStartTime = afPlaybackTime;
        FUN_141249d70(DAT_1458ceb28, DollyStartingPos, true);
      }
      NiPoint3 cameraPos;
      FUN_141249d70(DAT_1458ceb28, cameraPos, true);
      NiPointer<NiAVObject> spTarget(FUN_1404a54a0(pCamera));
      if (spTarget) {
        if (!((spTarget->worldTranslate - cameraPos).Length() > fVATSCameraCutAwayDistance.Float()) &&
            aspCurrentCommand.pPtr->eAction != 9 && pCamera->eCamAction != 1) {
          FUN_1404a5600(false);
          FUN_14124a230(DAT_1458ceb28);
          NiPointer<TESObjectREFR> spcommandTarget;
          FUN_14000ab60(spCameraCommand.pPtr->hTarget, spcommandTarget);
          TESObjectREFR *pTarget = spcommandTarget;
          if (pImagespaceMod && pTarget) {
            NiAVObject *p3D = (*reinterpret_cast<RefSlots **>(pTarget))->Get3D(pTarget, false);
            pImagespaceMod->SetTarget(p3D);
          }
          if (bScope) {
            unsigned int uiGunState = DAT_145aa4388->nGunState;
            // Only states 6 and 8 display the scope.
            if (((uiGunState - 6u) & ~2u) == 0) {
              FUN_14204f590(FUN_14204c1b0(), 1, 2);
              FUN_140d5e030(DAT_145ac64f0, true, true);
            }
          }
        }
      }
      FUN_1404a4050(pCamera, afPlaybackTime, DAT_1438487e0);
      if (bDollyToNewPos && fDollyTime > 0.0f) {
        NiPoint3 diff = cameraPos - DollyStartingPos;
        if (diff.Length() > fVATSCameraDollyMin.Float() && eCameraAction != 0) {
          if (fDollyPercentage == 0.0f && !bPlayCameraZoomSounds)
            FUN_1412be320("UIVATSCameraIn");
          fDollyPercentage = (afPlaybackTime - fDollyStartTime) / fDollyTime;
          if (fDollyPercentage < 1.0f) {
            NiPoint3 newPos = diff * fDollyPercentage + DollyStartingPos;
            FUN_14124abb0(DAT_1458ceb28, newPos);
          } else
            bDollyToNewPos = false;
        } else
          bDollyToNewPos = false;
      }
      if (bDollyToNewPos)
        FUN_141b139a0(&DAT_145b5b6c0, 0.001f, false);
      else
        FUN_141b139a0(&DAT_145b5b6c0, pCamera->fTimeMultiplier, false);
      if (pTransitionImagespaceMod) {
        // Mirror the normalized playback time about the midpoint of the transition.
        afPlaybackTime = fDollyPercentage;
        if (afPlaybackTime > 0.5f)
          afPlaybackTime = 1.0f - afPlaybackTime;
        pTransitionImagespaceMod->fStrength = fVATSCamTransRBStrengthCap.Float() * afPlaybackTime;
      }
    } else
      FUN_141b139a0(&DAT_145b5b6c0, 1.0f, false);
  }

  if (!pCamera && !(aspCurrentCommand.pPtr->ucFlags1 & 0x10))
    aspCurrentCommand.pPtr->ucFlags0 = 0;
}
}   // namespace f4m_140fedea0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
