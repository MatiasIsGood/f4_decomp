// src/f4staging/f4blk_141000000_9_f5_mbstarray-bsuntypedpointerhandle-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1410090e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410090e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class CombatBehaviorController;
class CombatInventory;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle DAT_1438cce04;
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};
class ActorStance {
public:
  unsigned char eStance;
  unsigned char eState;
  unsigned char eSide;
  ActorStance(unsigned char aeStance, unsigned char aeState, unsigned char aeSide)
      : eStance(aeStance), eState(aeState), eSide(aeSide) {}
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
  void Deallocate();
  void *GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
class StanceHeightStorage : public BSTSmallArrayHeapAllocator<24> {
protected:
  BSTSmallArrayHeapAllocatorCore &GetAllocator() {
    return *reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(ExtendedBuffer);
  }
  StanceHeightStorage() {
    GetAllocator().uiAllocSize = 0;
    GetAllocator().uiUsingInternalBuffer = 1;
  }
};
template <> class BSTSmallArray<float, 6> : public StanceHeightStorage, public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (GetAllocator().GetBuffer()) {
      GetAllocator().Deallocate();
      size = 0;
    }
  }
  float &operator[](unsigned index) { return static_cast<float *>(GetAllocator().GetBuffer())[index]; }
};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
  BGSWorldLocation() : Point(NiPoint3::ZERO), pSpace(0) {}
};
// The actor supplies the flight test through its primary virtual table.
struct ActorMethods {
  void *other[90];
  bool (*IsFlying)(const Actor *);
};
// These direct calls pass the actor in the first argument register.
extern float FUN_140d86660(const Actor *self);
extern float FUN_140d86590(const Actor *self);
extern bool FUN_140e04140(const Actor *self);
// The member call takes the actor first and the result address second.
extern void FUN_140dfff60(const Actor *self, BGSEquipIndex &equipIndex);
extern float FUN_140e04a80(const Actor *self, BGSEquipIndex aEquipIndex, const ActorStance &arStance);
extern float FUN_140e04b60(const Actor *self, BGSEquipIndex aEquipIndex, const ActorStance &arStance);
enum ACTOR_STANCE_LOCATION { kStanceOrigin = 0 };
extern bool FUN_140e04ce0(const Actor *self, ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance &arStance,
                          NiPoint3 &arStanceLocationOffset);
extern void FUN_140d86c70(const Actor *self, BSTSmallArray<float, 6> &arHeightArray);
extern float FUN_140d86820(const Actor *self);
class CombatPath {
public:
  enum SPEED { kSpeedRun = 5 };
  static float CalculateSpeed(Actor *apActor, SPEED aeSpeed);
};
class BSNavmeshCoverEdge {
public:
  static unsigned char GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown);
};
class CombatAimController : public NiRefObject {
public:
  char aimData[0x34 - 0x10];
  unsigned int uiFlags;
  void ClearAim();
};
class CombatAimControllerOwner {
public:
  struct Methods {
    void *other[15];
    CombatAimController *(*GetAimController)(CombatAimControllerOwner *);
  } *methods;
  CombatAimController *GetAimController() { return methods->GetAimController(this); }
};
class CombatGroup {
public:
  void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator> &arLastSeenLocationArray, float afMaxTime,
                                        Actor *apIgnoreActor) const;
  bool GetTargetLastVisibleLocation(Actor *apTarget, BGSWorldLocation &arLastVisibleLocation, float afMaxTime) const;
};
class CombatState {
public:
  char stateData[0x21];
  bool bInCover;
  bool bTargetVisible;
  bool bLeavingCover;
  char targetData[0x3c - 0x24];
  NiPoint3 TargetLastKnownAimLocation;
  AITimeStamp TargetLastKnownAimTime;
  bool GetTargetLastSuspectedLocation(NiPoint3 &arLastSuspectedLocation) const;
  bool IsInCover() const { return bInCover && !bLeavingCover; }
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0xb0 - 0x70];
  CombatAimControllerOwner *pAimControllerOwner;
  char cacheState[0x178 - 0xb8];
  Actor *spCachedAttacker, *spCachedTarget;
};
enum ACTOR_LOS_LOCATION { kTargetAim = 2 };
class CombatUtilities {
public:
  static NiPoint3 GetTargetAttackOffset(TESObjectREFR *apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT() : Flags(0) {}
  bool IsSet(T aFlag) const { return (Flags & aFlag) != 0; }
  void Set(T aFlag, bool abSet) {
    if (abSet)
      Flags |= aFlag;
    else
      Flags &= ~aFlag;
  }
};
class CombatRange {
public:
  float fMin, fMax;
  CombatRange() : fMin(0.0f), fMax(0.0f) {}
};
inline float NiMax(float a, float b) { return a > b ? a : b; }
inline float NiAbs(float a) { return fabsf(a); }
extern const float DAT_142c48d68;
extern float DAT_145ac7a08;
extern float DAT_1437203f0;
extern float DAT_143720408;
extern float DAT_143720390;
extern float DAT_1437203c0;
extern float DAT_1437203d8;
extern unsigned char DAT_1465947c0;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    const ActorHandle &selected = ptr ? DAT_1438cce04 : h;
    handle.iBits = selected.iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};
class CombatCoverSearchData {
public:
  ActorHandle hActor;
  CombatFlagsT<int> Flags;
  CombatRange OptimalRange;
  CombatRange MaximumRange;
  float fActorRadius;
  float fActorHighAttackOffset;
  float fActorLowAttackOffset;
  float fActorSpeed;
  unsigned char ucActorMinCoverHeight;
  unsigned char ucActorVeryLowCoverHeight;
  unsigned char ucActorLowCoverHeight;
  unsigned char ucActorLowNarrowCoverHeight;
  unsigned char ucActorMidCoverHeight;
  unsigned char ucActorHighCoverHeight;
  unsigned char ucActorStandCoverHeight;
  unsigned char ucActorCrouchCoverHeight;
  NiPoint3 ActorLocation;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAimLocation;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
  NiPointer<CombatAimController> spAimController;
  CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                        const CombatRange &arOptimalRange, const CombatRange &arMaximumRange);
  __forceinline float GetHorizontalAttackOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                                unsigned char aeStance) const {
    float foffset = FUN_140e04a80(apActor, aEquipIndex, ActorStance(aeStance, 1, 0));
    NiPoint3 stanceOffset(NiPoint3::ZERO);
    if (!(foffset > 0.0f)) {
      if (Flags.IsSet(4) && FUN_140e04ce0(apActor, kStanceOrigin, ActorStance(aeStance, 1, 0), stanceOffset))
        foffset = stanceOffset.x;
      if (!(foffset > 0.0f))
        foffset = -1.0f;
    }
    return foffset;
  }
  __forceinline float GetVerticalAttackOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                              unsigned char aeStance) const {
    float foffset = FUN_140e04b60(apActor, aEquipIndex, ActorStance(aeStance, 1, 0));
    NiPoint3 stanceOffset(NiPoint3::ZERO);
    if (foffset > 0.0f)
      return foffset;
    if (Flags.IsSet(4) && FUN_140e04ce0(apActor, kStanceOrigin, ActorStance(aeStance, 1, 0), stanceOffset))
      foffset = stanceOffset.z;
    return foffset > 0.0f ? foffset : -1.0f;
  }
};
// src: PC_PDB_2019 0x1410090e0
CombatCoverSearchData::CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                                             const CombatRange &arOptimalRange, const CombatRange &arMaximumRange)
    : ThreatAimLocation(NiPoint3::ZERO) {
  const ActorHandle hAttacker = apCombatController->hAttacker;
  ActorRef spattacker(ActorSource(apCombatController->spCachedAttacker, hAttacker));
  const ActorHandle hTarget = apCombatController->hTarget;
  ActorRef sptarget(ActorSource(apCombatController->spCachedTarget, hTarget));
  hActor.iBits = apCombatController->hAttacker.iBits;
  Flags = aFlags;
  fActorRadius = NiMax(FUN_140d86590(spattacker.actor) * 0.5f, FUN_140d86660(spattacker.actor));
  fActorSpeed = CombatPath::CalculateSpeed(spattacker.actor, CombatPath::kSpeedRun);
  OptimalRange = arOptimalRange;
  MaximumRange = arMaximumRange;
  Flags.Set(0x20000, apCombatController->pCombatState->IsInCover());
  bool bcanEnterCover = FUN_140e04140(spattacker.actor) && !aFlags.IsSet(0x100);
  Flags.Set(0x10000, bcanEnterCover);
  BGSEquipIndex equipIndex;
  FUN_140dfff60(spattacker.actor, equipIndex);
  fActorHighAttackOffset = bcanEnterCover ? GetHorizontalAttackOffset(spattacker.actor, equipIndex, 5) : DAT_142c48d68;
  fActorLowAttackOffset = bcanEnterCover ? GetHorizontalAttackOffset(spattacker.actor, equipIndex, 4) : DAT_142c48d68;
  float fmidHeight = bcanEnterCover ? GetVerticalAttackOffset(spattacker.actor, equipIndex, 3) : DAT_142c48d68;
  float fveryLowHeight = GetVerticalAttackOffset(spattacker.actor, equipIndex, 1);
  BSTSmallArray<float, 6> heightArray;
  FUN_140d86c70(spattacker.actor, heightArray);
  if ((*reinterpret_cast<ActorMethods *const *>(spattacker.actor))->IsFlying(spattacker.actor)) {
    float ffloatHeight = FUN_140d86820(spattacker.actor);
    if (ffloatHeight > 0.0f) {
      for (unsigned int i = 0; i < 6; ++i)
        heightArray[i] += ffloatHeight;
    }
  }
  bool buseCover = bcanEnterCover || Flags.IsSet(1);
  ucActorStandCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(heightArray[0], true, false);
  ucActorCrouchCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(heightArray[1], true, false);
  ucActorMinCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(DAT_1437203f0 * heightArray[1], true, false);
  ucActorVeryLowCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(fveryLowHeight, false, false);
  ucActorLowCoverHeight =
      buseCover ? BSNavmeshCoverEdge::GetCoverHeight(heightArray[3], true, false) : ucActorCrouchCoverHeight;
  ucActorLowNarrowCoverHeight = buseCover
                                    ? BSNavmeshCoverEdge::GetCoverHeight(DAT_143720408 * heightArray[3], true, false)
                                    : ucActorCrouchCoverHeight;
  unsigned char ucminMidHeight = ucActorLowCoverHeight + DAT_1465947c0;
  unsigned char ucmidHeight = BSNavmeshCoverEdge::GetCoverHeight(fmidHeight, false, false);
  ucActorMidCoverHeight = ucmidHeight > ucminMidHeight ? ucmidHeight : ucminMidHeight;
  ucActorHighCoverHeight =
      buseCover ? BSNavmeshCoverEdge::GetCoverHeight(heightArray[5], true, false) : ucActorStandCoverHeight;
  ActorLocation = spattacker.actor->data.Location;
  ThreatLocation = sptarget.actor->data.Location;
  apCombatController->pCombatGroup->BuildTargetLastSeenLocationArray(SecondaryThreatArray, DAT_143720390,
                                                                      sptarget.actor);
  if (!apCombatController->pCombatState->bTargetVisible) {
    apCombatController->pCombatState->GetTargetLastSuspectedLocation(ThreatLocation);
    OptimalRange.fMin = 0.0f;
    MaximumRange.fMin = 0.0f;
  }
  if (Flags.IsSet(1)) {
    if (apCombatController->pAimControllerOwner) {
      spAimController = apCombatController->pAimControllerOwner->GetAimController();
      CombatAimController *paimController = spAimController;
      paimController->uiFlags |= 2;
      paimController->ClearAim();
    }
    BGSWorldLocation targetLastVisibleWorldLocation;
    CombatState *pstate = apCombatController->pCombatState;
    if (pstate->bTargetVisible) {
      if (DAT_145ac7a08 - AITimeStamp(pstate->TargetLastKnownAimTime).fTimeStamp < DAT_1437203c0)
        ThreatAimLocation = pstate->TargetLastKnownAimLocation;
      else if (apCombatController->pCombatGroup->GetTargetLastVisibleLocation(
                   sptarget.actor, targetLastVisibleWorldLocation, DAT_1437203c0))
        ThreatAimLocation = targetLastVisibleWorldLocation.Point;
    }
    const float aimX = ThreatAimLocation.x;
    if (ThreatAimLocation == NiPoint3::ZERO || NiAbs(aimX - ThreatLocation.x) >= DAT_1437203d8 ||
        NiAbs(ThreatAimLocation.y - ThreatLocation.y) >= DAT_1437203d8)
      ThreatAimLocation = ThreatLocation + CombatUtilities::GetTargetAttackOffset(sptarget.actor, kTargetAim);
  }
}
}   // namespace f4m_1410090e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
