// src/f4staging/f4blk_140fe0000_0_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140fe0780
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fe0780 {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      T *next = rhs.m_pObject;
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char refData[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char orientation[16];
  NiPoint3 Location;
};
class BGSEquipIndex;
class TESObjectWEAP;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->uiRefCount))
      delete old;
  }
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  char actorState[0x43c - 0xe0];
  unsigned uiFlags;
  struct Methods {
    void *refMethods[176];
    void (*Disable)(Actor *);
    void *actorMethods[74];
    void (*StopCombat)(Actor *);
  };
  Methods &GetMethods() { return **reinterpret_cast<Methods **>(this); }
};
class BGSEquipIndex {
public:
  unsigned index;
};
class NiAVObject : public NiRefObject {};
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPointer;
  T *operator->() const { return pPointer; }
};
class VATSCommand {
public:
  unsigned refCount;
  int eAction;
  ObjectRefHandle hTarget;
  int eLimb;
  NiPointer<NiAVObject> spAimAtObj;
  char commandData[0x10c - 0x18];
  float fMinActionTime;
  char shotData[0x120 - 0x110];
  unsigned char ucFireShots, executionFlags;
  unsigned char flags;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class VATSCameraContext;
class VATS {
public:
  enum VATS_MODE_ENUM { Inactive, Playback };
  void SetMode(VATS_MODE_ENUM aeMode);
  static void
  SetupSightedCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &aspSightCommand,
                      ObjectRefHandle ahTarget, const NiPointer<NiAVObject> &aspAimObj);
  void *weaponFiredSink, *projectileBeginSink, *hitSink, *deathSink;
  char singletonState[8];
  BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;
  VATS_MODE_ENUM eMode;
  VATSCameraContext *rCameraContext;
  float fCastingAfterKillDelay;
  NiPointer<TESObjectREFR> spFirstProjectile, spLastProjectile;
  float fFakeShotCounter;
  void *pMeleeAttack, *spVATSLight;
  int iKillCount;
  float fMagicTimeSlowdown, fPlayerMagicTimeSlowdown;
  NiPointer<TESObjectREFR> spVATSTarget;
  NiPointer<Actor> spVATSAttacker, spStranger;
  NiPointer<TESObjectREFR> spPredictionProjectile;
  BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand, spSightedCommand;
  float fVATSPlaybackTimer, fVATSCommandTimer;
  bool bProjectileNearTarget, bApplyCritical, bFirstAttackExecuted, bFirstAttackFired, bReadyForShutdown,
      bWantsStranger;
  BSSpinLock kSpinLock;
};
class BGSKeyword;
class BGSPerk;
class BGSSoundCategorySnapshot;
class BSTimer;
class HUDModeType;
class PlayerCamera;
class PlayerControls;
class TESWorldSpace;
extern void FUN_140fedaa0(VATSCameraContext *self);
extern void FUN_1404a55c0();
extern class HUDModeType const &FUN_140a507a0();
extern void FUN_140ae1ff0(class HUDModeType const &arHUDMode);
extern void FUN_140f435a0(PlayerControls *self);
extern void FUN_14034a970(void *apSink);
extern void FUN_140fc9720(void *self, void *arSink);
extern void FUN_1404356e0(void *apSink);
extern void FUN_140436010(void *apSink);
extern unsigned char FUN_140da6600(Actor *self, class BGSPerk const *apPerk);
extern bool FUN_140699520(int aeAction);
extern float FUN_141b12ec0();
extern void FUN_14040da90(TESObjectREFR *self, bool aResetInventory);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern void FUN_140d77c50(Actor *self, NiPoint3 const &arPos, float fHeading, float fPitch,
                          class TESObjectCELL *apInterior, class TESWorldSpace *apWorld, bool abUpdateData,
                          bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
extern void FUN_140e10e30(Actor *self, float afAlpha);
extern unsigned int FUN_140d8ea40(Actor const *self, class BGSEquipIndex aEquipIndex);
extern bool FUN_140fec8a0(void *self, unsigned int aiIndex, void *aValue);
extern void FUN_140fe3de0(VATS *self);
extern void FUN_140e96760();
extern void FUN_140481020(TESObjectREFR *self, class TESObjectREFR *apRef, class BGSKeyword *apKeyword);
extern bool FUN_1403ee090(TESObjectREFR *self, TESForm *apLocationForm, bool abAllowUnloadedMove);
extern void FUN_140c8dcc0(class BGSSoundCategorySnapshot const *apSnapshot);
extern void FUN_141b139a0(BSTimer *self, float afMult, bool abNow);
extern void FUN_140febd60(VATSCameraContext *self);
extern void FUN_140f43620(PlayerControls *self);
extern void FUN_140ae2030(class HUDModeType const &arHUDMode);
extern bool FUN_140e04f60(Actor *self, unsigned int auiAction, class TESObjectREFR *apTarget);
extern void FUN_14034a990(void *apSink);
extern void FUN_140fc9730(void *self, void *arSink);
extern void FUN_140435710(void *apSink);
extern void FUN_140436040(void *apSink);
extern void FUN_14124ab50(PlayerCamera *self);
extern BSFixedString const &FUN_14204c1b0();
extern void FUN_14204f590(BSFixedString const &arMenuName, int aeType, unsigned int auiData);
extern void *FUN_140fe72b0();
extern void FUN_140fec9f0(void *self, void *arEvent);

extern Actor *DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern BGSPerk *DAT_1459dc558;
extern BGSSoundCategorySnapshot *DAT_1459dc590;
extern BSTimer DAT_145b5b6c0;
extern PlayerControls *DAT_1459da218;
extern void *DAT_1458d32f0;
extern PlayerCamera *DAT_1458ceb28;
extern BGSEquipIndex DAT_1458e2998;
extern float DAT_1437b3258;
extern bool DAT_1437b3168;
class TESGlobal : public TESForm {
public:
  char globalData[0x30 - sizeof(TESForm)];
  float value;
};
extern TESGlobal *DAT_1459dbc00;
struct ModeChange {
  VATS::VATS_MODE_ENUM oldMode, newMode;
};

extern const float DAT_1437b32d0;

// @f4-second-body 0x140fe04d0
void VATS::SetupSightedCommand(
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &aspSightCommand,
    ObjectRefHandle ahTarget, const NiPointer<NiAVObject> &aspAimObj) {
  VATSCommand *command = aspSightCommand.pPointer;
  const ObjectRefHandle &target = ObjectRefHandle(ahTarget);
  DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
  command->eAction = 11;
  command->hTarget = target;
  unsigned char &executionFlags = command->executionFlags;
  executionFlags &= ~16;
  command->ucFireShots = 1;
  aspSightCommand->executionFlags |= 8;
  aspSightCommand->fMinActionTime = DAT_1437b32d0;
  aspSightCommand->spAimAtObj = aspAimObj.m_pObject;
}

// src: PC_PDB_2019 0x140fe0780
void VATS::SetMode(VATS_MODE_ENUM aeMode) {
  BSAutoLock<BSSpinLock> guard(kSpinLock);
  if (aeMode == eMode)
    return;
  switch (aeMode) {
  case Playback: {
    spVATSAttacker = DAT_145aa4388;
    iKillCount = 0;
    fVATSPlaybackTimer = fVATSCommandTimer = 0;
    fCastingAfterKillDelay = DAT_1437b3258;
    bProjectileNearTarget = false;
    bApplyCritical = false;
    bFirstAttackExecuted = false;
    bFirstAttackFired = false;
    bReadyForShutdown = false;
    bWantsStranger = false;
    FUN_140fedaa0(rCameraContext);
    FUN_1404a55c0();
    FUN_140ae1ff0(FUN_140a507a0());
    FUN_140f435a0(DAT_1459da218);
    FUN_14034a970(this);
    FUN_140fc9720(DAT_1458d32f0, &projectileBeginSink);
    FUN_1404356e0(&deathSink);
    if (!DAT_1437b3168)
      FUN_140436010(&hitSink);
    if (FUN_140da6600(DAT_145aa4388, DAT_1459dc558) && CommandsA.size &&
        FUN_140699520(CommandsA[0]->eAction) && DAT_1459dbc00) {
      const float chance = DAT_1459dbc00->value;
      if (!(FUN_141b12ec0() > chance) && spStranger) {
        bWantsStranger = true;
        FUN_14040da90(spStranger, true);
        Actor *player = DAT_145aa4388;
        Actor *stranger = spStranger;
        TESObjectCELL *cell = player->pParentCell;
        TESWorldSpace *world = FUN_14040f290(player);
        FUN_140d77c50(stranger, player->Location, 0, 0, cell, world, true, false, false);
        spStranger->uiFlags |= 0x20000;
        FUN_140e10e30(spStranger, 0);
        spStranger->GetMethods().StopCombat(spStranger);
      }
    }
    if (CommandsA.size && FUN_140d8ea40(DAT_145aa4388, DAT_1458e2998) && CommandsA[0]->eAction == 4 &&
        !(CommandsA[0]->flags & 1)) {
      NiPointer<NiAVObject> spaimAtObj;
      ObjectRefHandle target;
      for (unsigned i = 0; i < CommandsA.size && target.iBits == DAT_1438cce04; ++i) {
        target = CommandsA[i]->hTarget;
        spaimAtObj = CommandsA[i]->spAimAtObj;
      }
      SetupSightedCommand(spSightedCommand, target, spaimAtObj);
      FUN_140fec8a0(&CommandsA, 0, &spSightedCommand);
    }
    break;
  }
  case Inactive:
    FUN_140fe3de0(this);
    if (spStranger) {
      if (bWantsStranger)
        FUN_140e96760();
      FUN_140481020(spStranger, 0, 0);
      FUN_1403ee090(spStranger, 0, false);
      spStranger->GetMethods().Disable(spStranger);
    }
    if (DAT_1459dc590)
      FUN_140c8dcc0(DAT_1459dc590);
    FUN_141b139a0(&DAT_145b5b6c0, 1, false);
    spVATSTarget = 0;
    FUN_140febd60(rCameraContext);
    fCastingAfterKillDelay = 0;
    spFirstProjectile = 0;
    spLastProjectile = 0;
    FUN_140f43620(DAT_1459da218);
    FUN_140ae2030(FUN_140a507a0());
    FUN_140e04f60(DAT_145aa4388, 39, 0);
    FUN_14034a990(this);
    FUN_140fc9730(DAT_1458d32f0, &projectileBeginSink);
    FUN_140435710(&deathSink);
    if (!DAT_1437b3168)
      FUN_140436040(&hitSink);
    FUN_14124ab50(DAT_1458ceb28);
    FUN_14204f590(FUN_14204c1b0(), 3, 3);
    break;
  }
  ModeChange event = {eMode, aeMode};
  eMode = aeMode;
  FUN_140fec9f0(FUN_140fe72b0(), &event);
  if (aeMode == Inactive)
    spVATSAttacker = 0;
}
}   // namespace f4m_140fe0780
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
