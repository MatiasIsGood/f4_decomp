// src/f4staging/f4blk_140ca0000_3_f5_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <float.h>
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140ca32e0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140ca32e0 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class BGSScene;
class DialogueItem;
class DialogueResponse;
class TESIdleForm;
class TESTopicInfo;

// Scene calls use the primary reference table immediately after the form slots.
template <class Base> class DialogueMethods : public Base {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual bool IsTalking() const;
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *apScene);
  virtual bool UpdateInDialogue(DialogueResponse *response, bool force);
  bool IsInScene(const BGSScene *scene) const { return GetCurrentScene() == scene; }
  Actor *AsActor() {
    return this->cFormType == 0x41 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(this)) : 0;
  }
};

extern void FUN_140e3b290(AIProcess *self, bool abTalking);
extern DialogueItem *FUN_140e3ab30(AIProcess *self);
extern DialogueResponse *FUN_140ca0c20(const DialogueItem *self);
extern bool FUN_140e35d80(const AIProcess *self);
// The caller tests the low byte of the result before setting the idle flag.
extern bool FUN_140e35e50(const AIProcess *self);
extern void FUN_140e35d50(AIProcess *self, bool abNew);
// The default action is passed as an integer in the third argument.
extern bool FUN_140e35510(AIProcess *self, Actor &arActor, int aeDefaultAction, TESIdleForm *apIdle,
                          bool abTestConditions, TESObjectREFR *apTargetOverride);

class DialogueResponse {
public:
  char pad[0x20];
  void *pSound;
};

class PlayerCharacter : public DialogueMethods<Actor> {
public:
  static PlayerCharacter *GetSingleton();
};
extern PlayerCharacter *DAT_145aa4388;
// The dialogue input is passed as the integer value four.
extern void FUN_140eb8c50(PlayerCharacter *self, int aeInput);
extern bool FUN_140daa4c0(Actor *self, Actor *apTarget, int aePriority);

// This entry follows the parent scene recursively and tests its dialogue flag.
// It receives only the scene pointer.
extern bool FUN_1402c21f0(const BGSScene *self);
extern bool FUN_14058f6f0(BGSScene *self);
extern void FUN_14058ed90(BGSScene *self, bool abFlag);
class BGSScene {
public:
  char pad00[0x28];
  unsigned sceneFlags;
  char pad2c[0xb0 - 0x2c];
  BGSScene *pParent;
  unsigned flags;
  __forceinline bool IsPlayerDialogue() const {
    if (pParent)
      return FUN_1402c21f0(pParent);
    return (flags >> 5) & 1;
  }
  __forceinline bool IsInterruptible() const {
    if (pParent)
      return (pParent->flags >> 6) & 1;
    return (flags >> 6) & 1;
  }
  bool TestFlag(unsigned bit) const { return (sceneFlags >> bit) & 1; }
};

inline PlayerCharacter *PlayerCharacter::GetSingleton() { return DAT_145aa4388; }

class RefPtr : public NiPointer<TESObjectREFR> {
public:
  explicit RefPtr(RefHandle &h) { FUN_14000ab60(h, *this); }
  explicit RefPtr(const RefHandle &h) { FUN_14000ac90(h, *this); }
  DialogueMethods<TESObjectREFR> *operator->() const {
    return static_cast<DialogueMethods<TESObjectREFR> *>(m_pObject);
  }
};

class NiAVObject;
struct ViewCasterData {
  RefHandle hActivatePickRef, hMagnetismRef, hTelekinesisPickRef, hDialoguePickRef;
  NiAVObject *pAVObject, *pShapeCastAVObject;
  unsigned uiCollisionGroup;
};
class ViewCasterBase {
public:
  ViewCasterData FUN_1409ddfa0() const;
  RefHandle FUN_1409dddf0() const;
};
extern ViewCasterBase *DAT_1458e2b30;

class PipboyManager {
public:
  char pad[0x1a8];
  unsigned uiState;
  char pad1ac[0x1c6 - 0x1ac];
  bool bTransitionIn, bTransitionOut;
};
extern PipboyManager *DAT_1459d9dd0;
extern bool FUN_140c1ffd0(const PipboyManager *self);

class PlayerCamera;
extern PlayerCamera *DAT_1458ceb28;
extern bool FUN_14124e7f0(const PlayerCamera *self, unsigned int auiState);
extern const BSFixedString &FUN_14204af50();
class UI {
public:
  bool FUN_142042160(const BSFixedString &aMenuName);
};
extern UI *DAT_1458d0898;
static inline UI *GetUI() { return DAT_1458d0898; }
extern void FUN_1412b9ca0();
extern void FUN_1412b9da0(bool aFlag);
extern void FUN_1412ba0f0();
extern void FUN_1412ba200();

extern float DAT_145b5b6d0;
extern float DAT_14371b660;
static bool DAT_145a6bb81;
extern bool DAT_1437888f8;

struct MenuOpenCloseEvent;
struct PositionPlayerEvent;
class BSInputEnableLayer;
class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<PositionPlayerEvent> {
public:
  RefHandle hSpeaker;
  RefHandle hLastSpeaker;
  // This routine never takes ownership of the input layer.
  BSInputEnableLayer *pInputLayer;
  float fReLookTimer;
  float fNotInMenuTimer;
  float fRestartMenuOnFocus;
  float fMenuStart;
  float fButtonShowTimer;
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen;
  bool bShutMenu;
  bool bCanSkip;
  bool bShuttingDown;
  bool bMenuSlow;
  bool bDoneFOV;
  bool bLeaveMenuOpen;
  bool bShowhelpbutton;
  bool bNeedEnterDialogueAction;
  bool bAllowInput;
  bool b3rdPersonCameraReady;
  bool bSpeechChallengeAlwaysSucceed;
  bool bSpeechChallengeAlwaysFail;
  bool overSceneActor;
  bool bForceCameraRotationonStart;

  void UpdateSpeaker();
  void UpdateFocus(bool over);
  void FUN_140ca3c30(TESObjectREFR *apRef);
  void FUN_140ca2d00(bool abSkip);
  bool FUN_140ca2c40();
  bool FUN_140ca29a0(TESObjectREFR *apSpeaker, bool abForceGreet, TESTopicInfo *apGreetingInfo,
                     bool abSkipSpeakGreeting);
  void FUN_140ca3f50(TESObjectREFR *apRef, BGSScene *apCurrentScene, bool abShutMenu);
  Actor *GetSpeakerActor() {
    RefPtr spref(hSpeaker);
    return spref ? spref->AsActor() : 0;
  }
};
extern MenuTopicManager *DAT_1458ceb30;

__forceinline void MenuTopicManager::UpdateFocus(bool over) {
  FUN_1412b9da0(over);
  overSceneActor = over;
  DAT_1458ceb30->fRestartMenuOnFocus = FLT_MAX;
}

// src: PC_PDB_2019 0x140ca32e0
void MenuTopicManager::UpdateSpeaker() {
  RefPtr spspeaker(hSpeaker);
  Actor *pactor = GetSpeakerActor();
  if (!spspeaker)
    return;
  if ((!pactor || pactor->pCurrentProcess) && spspeaker->GetCurrentScene() &&
      spspeaker->GetCurrentScene()->IsPlayerDialogue()) {
    BGSScene *pscene = spspeaker->GetCurrentScene();
    const ViewCasterData currentVCData = DAT_1458e2b30->FUN_1409ddfa0();
    RefPtr spcurrentpickref(currentVCData.hDialoguePickRef);
    RefPtr sppickRef(currentVCData.hActivatePickRef);
    if (fButtonShowTimer > 0.0f)
      fButtonShowTimer -= DAT_145b5b6d0;
    else
      fButtonShowTimer = 0.0f;
    fMenuStart += DAT_145b5b6d0;
    if (sppickRef) {
      if (sppickRef->GetCurrentScene() && sppickRef->GetCurrentScene()->IsPlayerDialogue() &&
          !sppickRef->IsInScene(spspeaker->GetCurrentScene())) {
        if ((!PlayerCharacter::GetSingleton()->GetCurrentScene() && spcurrentpickref) ||
            DAT_145a6bb81 ||
            (!spcurrentpickref && sppickRef != spspeaker && sppickRef->GetCurrentScene() &&
             (!sppickRef->IsInScene(spspeaker->GetCurrentScene()) ||
              !PlayerCharacter::GetSingleton()->IsInScene(spspeaker->GetCurrentScene())))) {
          if (!sppickRef->IsTalking()) {
            Actor *ppickactor = sppickRef->AsActor();
            if (ppickactor && ppickactor->pCurrentProcess)
              FUN_140e3b290(ppickactor->pCurrentProcess, true);
            FUN_140ca3c30(sppickRef);
            spspeaker = sppickRef;
            FUN_140eb8c50(DAT_145aa4388, 4);
            if (sppickRef->GetCurrentScene() &&
                PlayerCharacter::GetSingleton()->GetCurrentScene() != sppickRef->GetCurrentScene())
              PlayerCharacter::GetSingleton()->SetCurrentScene(sppickRef->GetCurrentScene());
            bool waiting = PlayerCharacter::GetSingleton()->GetCurrentScene() &&
                           !FUN_14058f6f0(PlayerCharacter::GetSingleton()->GetCurrentScene());
            DAT_145a6bb81 = waiting;
            bShowhelpbutton = !waiting;
            bCanSkip = bShowhelpbutton;
          } else {
            FUN_140ca2d00(true);
            DAT_145a6bb81 = false;
          }
        }
      } else if (sppickRef->GetCurrentScene() &&
                 PlayerCharacter::GetSingleton()->GetCurrentScene() !=
                     sppickRef->GetCurrentScene()) {
        PlayerCharacter::GetSingleton()->SetCurrentScene(sppickRef->GetCurrentScene());
      }
    }
    if (spspeaker &&
        !((!bMenuOpen || FUN_140c1ffd0(DAT_1459d9dd0) || DAT_1459d9dd0->bTransitionIn ||
           DAT_1459d9dd0->bTransitionOut || DAT_1459d9dd0->uiState != 0) &&
          spspeaker->AsActor())) {
      bool boveractor = false;
      bool bknockedout = false;
      RefPtr spdialoguepickref(DAT_1458e2b30->FUN_1409dddf0());
      if (bNeedEnterDialogueAction && pactor) {
        bknockedout = DAT_1437888f8 && (pactor->nVisFlags & 1);
        DialogueItem *pgreeting = FUN_140e3ab30(pactor->pCurrentProcess);
        if (!pgreeting || !FUN_140ca0c20(pgreeting) || !FUN_140ca0c20(pgreeting)->pSound ||
            FUN_140e35d80(pactor->pCurrentProcess)) {
          if (!FUN_140e35e50(pactor->pCurrentProcess))
            FUN_140e35d50(pactor->pCurrentProcess, true);
          FUN_140e35510(pactor->pCurrentProcess, *pactor, 0x59, 0, true, 0);
        }
        bNeedEnterDialogueAction = false;
      }
      spspeaker->UpdateInDialogue(nullptr, false);
      if (FUN_14124e7f0(DAT_1458ceb28, 0xc) || spcurrentpickref || bknockedout)
        if (!DAT_1458ceb30->FUN_140ca2c40())
          boveractor = true;
      if (DAT_1458ceb30->fNotInMenuTimer <= 0.0f &&
          PlayerCharacter::GetSingleton()->GetCurrentScene() &&
          !PlayerCharacter::GetSingleton()->GetCurrentScene()->TestFlag(9) &&
          !GetUI()->FUN_142042160(FUN_14204af50())) {
        if (bMenuOpen) {
          FUN_1412b9ca0();
        } else {
          FUN_140ca29a0(spspeaker, false, 0, false);
          bNeedEnterDialogueAction = false;
          DAT_145a6bb81 = true;
        }
      }
      if (boveractor != overSceneActor) {
        if (static_cast<int>(PlayerCharacter::GetSingleton()->nWeaponState) >= 3 && boveractor) {
          float &timer = DAT_1458ceb30->fRestartMenuOnFocus;
          if (timer == FLT_MAX) {
            timer = DAT_14371b660;
          } else if (timer > 0.0f) {
            timer -= DAT_145b5b6d0;
          } else {
            UpdateFocus(boveractor);
          }
        } else {
          UpdateFocus(boveractor);
        }
      } else if (pscene && !PlayerCharacter::GetSingleton()->GetCurrentScene() && boveractor &&
                 pscene->IsInterruptible() && pscene->TestFlag(2) && !pscene->TestFlag(6)) {
        pscene->sceneFlags &= ~4u;
        PlayerCharacter::GetSingleton()->SetCurrentScene(pscene);
        bShowhelpbutton = true;
        bNeedEnterDialogueAction = true;
        FUN_14058ed90(pscene, false);
      }
      if (boveractor && !bNeedEnterDialogueAction && fButtonShowTimer <= 0.0f &&
          PlayerCharacter::GetSingleton()->GetCurrentScene() && bShowhelpbutton &&
          (FUN_14124e7f0(DAT_1458ceb28, 0xc) || !pactor ||
           FUN_140daa4c0(DAT_145aa4388, pactor, 3))) {
        if (!bAllowInput && FUN_14058f6f0(PlayerCharacter::GetSingleton()->GetCurrentScene())) {
          FUN_1412ba0f0();
          fMenuStart = 0.0f;
          bAllowInput = true;
        }
      } else {
        if (bAllowInput)
          FUN_1412ba200();
        bAllowInput = false;
      }
    }
  } else if (DAT_1458ceb30->bMenuOpen && !FUN_14124e7f0(DAT_1458ceb28, 0xc) &&
             PlayerCharacter::GetSingleton()->GetCurrentScene() &&
             !PlayerCharacter::GetSingleton()->GetCurrentScene()->IsPlayerDialogue()) {
    FUN_140ca3f50(spspeaker, spspeaker->GetCurrentScene(), true);
  }
}
}   // namespace f4m_140ca32e0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
