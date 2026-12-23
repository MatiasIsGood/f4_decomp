#define NIPOINT3A_SPECIAL_MEMBERS
#include "NiMatrix3.h"
#include <float.h>
#include "Actor.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *obj) {
    T *old = m_pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : m_pObject(0) {}
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AIProcess;
class Actor;
class BGSLocation;
class Calendar;
class CombatGroup;
class PlayerCharacter;
class ProcessLists;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class bhkCharacterController;
struct PositionPlayerEvent;
extern bool FUN_140d87240(Actor const *self);
extern void FUN_140d8a3b0(Actor *self, bool abFlag, bool abWorkShopCommandMode);
extern bool FUN_140db80d0(Actor *self, bool abTF);
extern class bhkCharacterController *FUN_140d73a00(Actor const *self);
extern bool FUN_140e0efa0(Actor *self);
extern void FUN_140e0eaa0(Actor *self, bool abInstant, bool abMoveActor, bool abUpdate3d);
extern float FUN_140d97b30(Actor const *self);
extern class BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern void FUN_1400fb180(TES *self, class BGSLocation *apLoadLocation, bool aLoadingToInterior,
                          bool aSimpleView);
extern void FUN_140eec1f0(BSTEventSource<PositionPlayerEvent> *self,
                          struct PositionPlayerEvent const &arEvent);
extern void FUN_140d1d850(Calendar *self, float afSeconds);
extern void FUN_140e147e0(Actor *self, float afDelta);
extern void FUN_140f05520(ProcessLists *self);
extern void FUN_140f0c0d0(ProcessLists *self, float afTimeDelta, bool abOnlyPackages);
extern void FUN_140f05030(ProcessLists const *self, float afDelta);
// The update passes the combined level flags as a 32-bit mask.
extern void FUN_140f049a0(ProcessLists *self, float afSecondsPassed, bool abSleeping, int aeFlags);
extern void FUN_140f03c70(ProcessLists *self);
extern void FUN_140df6270(Actor *self, float afSecondsElapsed);
extern void FUN_140df6370(Actor *self, float afSecondsElapsed);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern bool FUN_14047f770(TESObjectREFR const *self, class Actor const *apTestOwner,
                          bool abUseFaction, bool abRequiresOwner);

extern bool FUN_1404931d0(TESWorldSpace const *self);
extern bool FUN_1403b5780(TESObjectCELL const *self);
extern bool FUN_140e0f2c0(Actor const *self, NiPointer<Actor> &arspMount);
extern void FUN_1403b6420(TESObjectCELL *self, class TESObjectREFR *apRef);
// Dismount receives the integer exit mode 2.
extern bool FUN_140e0f600(Actor *self, int aeExitType);
extern void FUN_140d6ddb0(class Actor &arActor);
extern bool FUN_140f925f0(class Actor &arActor, bool abUpdate3d);
extern void FUN_140ebc6c0(PlayerCharacter *self, class NiPoint3 const &aPos,
                          class NiPoint3 const &aAngle, class TESObjectCELL *apCell,
                          bool abResetWeather);
extern void FUN_140ebd140(PlayerCharacter *self, class NiPoint3 const &aPos,
                          class NiPoint3 const &aAngle, class TESWorldSpace *apWorld,
                          bool abResetWeather);
extern void FUN_1400fde60(TES *self, bool abAllow);
extern void FUN_140f09e60(ProcessLists *self, class TESObjectREFR *apMarker,
                          bool abCommandedUseHorseMarker, class TESObjectREFR *apHorseMarker);
extern bool FUN_140db5ec0(Actor *self, class Actor *apMount);
extern void FUN_140d77c50(Actor *self, class NiPoint3 const &arPos, float fHeading, float fPitch,
                          class TESObjectCELL *apInterior, class TESWorldSpace *apWorld,
                          bool abUpdateData, bool abFromMount,
                          bool abIgnorePlayerFollowerWarpRestrictions);
extern void FUN_140f0edf0(ProcessLists *self);
extern void FUN_140f05220(ProcessLists *self);
extern void FUN_140efbe80(PlayerCharacter *self);
extern void FUN_140e46a30(AIProcess *self);
extern bool FUN_141025f90(CombatGroup const *self, class Actor *apActor);
extern void FUN_141025f10(CombatGroup *self, class Actor *apActor);

struct __declspec(align(16)) TravelOffset : NiPoint3A {
  TravelOffset() {}
  TravelOffset(const TravelOffset &v) { _mm_store_ps(&x, _mm_load_ps(&v.x)); }
  TravelOffset &operator=(const TravelOffset &v) {
    _mm_store_ps(&x, _mm_load_ps(&v.x));
    return *this;
  }
};
static inline TravelOffset rotate(const NiMatrix3 &mat, const NiPoint3A &point) {
  __m128 v = _mm_load_ps(&point.x);
  TravelOffset result;
  _mm_store_ps(
      &result.x,
      _mm_add_ps(
          _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(mat.m_pEntry[0].m_pt)),
                     _mm_mul_ps(_mm_shuffle_ps(v, v, 85), _mm_load_ps(mat.m_pEntry[1].m_pt))),
          _mm_mul_ps(_mm_shuffle_ps(v, v, 170), _mm_load_ps(mat.m_pEntry[2].m_pt))));
  return result;
}
static inline TravelOffset operator+(const NiPoint3A &a, const NiPoint3A &b) {
  TravelOffset result;
  _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
  return result;
}
class TESObjectCELL {
public:
  char form[64];
  unsigned short sCellFlags;
};
extern unsigned DAT_1438cce04;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct ObjectHandle : RefHandle {
  ObjectHandle() { iBits = DAT_1438cce04; }
  ObjectHandle(const ObjectHandle &h) { iBits = h.iBits; }
};
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BGSLocation {
public:
  char locationData[124];
  ObjectHandle hHorseLocMarker;
  ObjectHandle getMarker() const { return hHorseLocMarker; }
};
// The death check and draw call use the primary table at slots 192 and 201.
struct RefMethods {
  void *refMethods[192];
  bool (*IsDead)(TESObjectREFR *, bool);
  void *actorMethods[8];
  void (*DrawWeaponMagicHands)(Actor *, bool);
};
struct EffectList {
  char entries[24];
  unsigned char iterators;
};
// MagicTarget slot 7 returns the list whose iterator count surrounds the visit.
struct EffectMethods {
  void *access[7];
  EffectList *(*getData)(MagicTarget *);
};
// ActorState slot 36 returns the state tested before the dismount check.
struct StateView;
struct StateMethods {
  void *methods[34];
  bool (*SetWeaponState)(StateView *, unsigned);
  void *getWeaponState;
  unsigned (*GetSitSleepState)(StateView *);
};
struct StateView {
  StateMethods *methods;
  unsigned GetSitSleepState() { return methods->GetSitSleepState(this); }
  void SetWeaponState(unsigned state) { methods->SetWeaponState(this, state); }
};
static inline StateView &stateOf(ActorState &state) { return reinterpret_cast<StateView &>(state); }
struct PLAYER_TARGET_LOC {
  char targetData[0x50];
  float fFastTravelDist;
};
struct PositionPlayerEvent {
  unsigned eType;
  bool bNoLoadScreen;
};
class PlayerCharacter : public Actor {
public:
  char eventSources[0x578 - 0x490];
  BSTEventSource<PositionPlayerEvent> positionPlayerEvents;
  char playerState[0xb1c - 0x5d0];
  ActorHandle hActorDoingPlayerCommand;
  char commandData[0xb6c - 0xb20];
  unsigned uiSleepSeconds;
  char travelData[0xbb4 - 0xb70];
  ActorHandle hLastRiddenMount;
  char playerData[0xdfc - 0xbb8];
  bool bInsideMemoryHUDMode : 1;
  bool bXPSyncedWithHUDNotification : 1;
  bool bTravelUseDoor : 1;
  bool bTransporting : 1;
  bool bOverAutoAimTarget : 1;
  bool bShowQuestItemsInInventory : 1;
  bool bHostileDetection : 1;
  bool bEscaping : 1;
  bool bForceQuestTargetRepath : 1;
  bool bSpeaking : 1;
  bool bIsSleeping : 1;
  EffectList *getEffects() {
    // The visit uses the secondary interface directly, with no null adjustment.
    struct EffectSource {
      TESObjectREFR reference;
      MagicTarget target;
    };
    MagicTarget &target = reinterpret_cast<EffectSource *>(this)->target;
    return (*reinterpret_cast<EffectMethods **>(&target))->getData(&target);
  }
  void FastTravel(TESObjectREFR *, PLAYER_TARGET_LOC &);
};
class bhkCharacterController {
public:
  char controllerData[0x304];
  unsigned eWantState;
};
class ProcessLists {
public:
  char scheduling[64];
  BSTArray<ActorHandle, BSTArrayHeapAllocator> actorList;
};
struct CombatGroups {
  char header[16];
  CombatGroup **groups;
  unsigned short capacity, count;
};
class BGSKeyword;
struct KeywordFilter {
  BGSKeyword **keyword;
  PlayerCharacter *player;
};
extern void FUN_140ecdba0(EffectList *, KeywordFilter *);
struct MoveToSafePoint {};
struct ActorVisit {
  const MoveToSafePoint *visitor;
};
extern void FUN_140ecddd0(BSTArray<ActorHandle, BSTArrayHeapAllocator> *, const ActorVisit &);
extern unsigned FUN_140ed0c90(CombatGroup *, void *, void *);
extern ActorValueInfo *DAT_1459dd940;
extern BGSKeyword *DAT_1459dae08;
extern PlayerCharacter *DAT_145aa4388;
extern TES *DAT_145aa4288;
extern Calendar *DAT_1458d0ac0;
extern ProcessLists *DAT_1458cee98;
extern CombatGroups *DAT_1459d9dc8;
extern float DAT_14372c3f0, DAT_1437959c0;
extern bool DAT_1436d47f8;

// src: PC_PDB_2019 0x140e9ca70
void PlayerCharacter::FastTravel(TESObjectREFR *apRef, PLAYER_TARGET_LOC &arTargetLocationData) {
  BGSKeyword *premoveKeyword = 0;
  if ((!DAT_1459dd940 || GetActorValue(*DAT_1459dd940) == 0.0f) && FUN_140d87240(this))
    return;
  if (DAT_1459dae08) {
    premoveKeyword = DAT_1459dae08;
    KeywordFilter filter = {&premoveKeyword, this};
    EffectList *items = DAT_145aa4388->getEffects();
    if (items) {
      ++items->iterators;
      FUN_140ecdba0(items, &filter);
      --items->iterators;
    }
  }
  bTransporting = true;
  Actor *commandActor;
  {
    NiPointer<Actor> commanded;
    FUN_140023740(hActorDoingPlayerCommand, commanded);
    commandActor = commanded.m_pObject;
  }
  if (commandActor)
    FUN_140d8a3b0(commandActor, false, false);
  FUN_140db80d0(this, false);
  FUN_140d73a00(this)->eWantState = 0;
  if (stateOf(*this).GetSitSleepState() && !FUN_140e0efa0(this))
    FUN_140e0eaa0(this, true, true, true);
  if (arTargetLocationData.fFastTravelDist == FLT_MAX)
    arTargetLocationData.fFastTravelDist = 0;
  float speed = FUN_140d97b30(DAT_145aa4388);
  if (!(speed > 0))
    speed = 1;
  float elapsed = arTargetLocationData.fFastTravelDist / (speed * DAT_14372c3f0);
  bIsSleeping = false;
  uiSleepSeconds = static_cast<unsigned>(elapsed);
  FUN_1400fb180(DAT_145aa4288, FUN_14040eff0(apRef), false, false);
  PositionPlayerEvent before = {1, false};
  FUN_140eec1f0(&positionPlayerEvents, before);
  FUN_140d1d850(DAT_1458d0ac0, elapsed);
  FUN_140e147e0(DAT_145aa4388, elapsed);
  ProcessLists *lists = DAT_1458cee98;
  FUN_140f05520(lists);
  FUN_140f0c0d0(lists, elapsed, true);
  FUN_140f05030(lists, elapsed);
  FUN_140f049a0(lists, elapsed, true, 7);
  FUN_140f03c70(lists);
  FUN_140df6270(DAT_145aa4388, 2);
  FUN_140df6370(DAT_145aa4388, 2);
  uiSleepSeconds = 0;
  PositionPlayerEvent after = {2, false};
  FUN_140eec1f0(&positionPlayerEvents, after);
  TESWorldSpace *srcWorld = FUN_14040f290(this), *dstWorld = FUN_14040f290(apRef);
  NiPointer<Actor> splastridden;
  FUN_140023740(hLastRiddenMount, splastridden);
  if (splastridden.m_pObject &&
      (!FUN_14047f770(splastridden.m_pObject, DAT_145aa4388, true, false) ||
       (*reinterpret_cast<RefMethods **>(splastridden.m_pObject))
           ->IsDead(splastridden.m_pObject, false))) {
    hLastRiddenMount.iBits = DAT_1438cce04;
    Actor *previous = splastridden.m_pObject;
    splastridden.m_pObject = 0;
    if (previous)
      previous->DecRefCount();
  }
  BGSLocation *location = FUN_14040eff0(apRef);
  ObjectHandle marker(location ? location->getMarker() : ObjectHandle());
  NiPointer<TESObjectREFR> sphorseMarker;
  FUN_14000ac90(marker, sphorseMarker);
  bool sameWorld;
  if (srcWorld && dstWorld && srcWorld == dstWorld)
    sameWorld = true;
  else
    sameWorld = false;
  bool followers = false;
  NiPointer<Actor> spmount;
  if ((!dstWorld || !FUN_1404931d0(dstWorld)) &&
      (!apRef->pParentCell || !FUN_1403b5780(apRef->pParentCell))) {
    followers = true;
    if (FUN_140e0f2c0(this, spmount) && sameWorld && spmount.m_pObject->pParentCell) {
      FUN_1403b6420(spmount.m_pObject->pParentCell, spmount.m_pObject);
    } else if (spmount.m_pObject) {
      FUN_140e0f600(this, 2);
      // The draw transition calls slot 34. The shared declaration dispatches one slot later.
      stateOf(*this).SetWeaponState(4);
      (*reinterpret_cast<RefMethods **>(this))->DrawWeaponMagicHands(this, false);
      FUN_140d6ddb0(*this);
      FUN_140f925f0(*this, true);
    }
  }
  if (apRef->pParentCell && (apRef->pParentCell->sCellFlags & 1))
    FUN_140ebc6c0(this, apRef->data.Location, apRef->data.Angle, apRef->pParentCell, true);
  else
    FUN_140ebd140(this, apRef->data.Location, apRef->data.Angle, dstWorld, true);
  if (DAT_1436d47f8)
    FUN_1400fde60(DAT_145aa4288, false);
  if (followers) {
    if (FUN_14040eff0(apRef)) {
      ObjectHandle handle = FUN_14040eff0(apRef)->getMarker();
      NiPointer<TESObjectREFR> plocmarker;
      FUN_14000ac90(handle, plocmarker);
      FUN_140f09e60(DAT_1458cee98, apRef, true, plocmarker.m_pObject);
    } else
      FUN_140f09e60(DAT_1458cee98, apRef, false, 0);
    if ((spmount.m_pObject || splastridden.m_pObject) && srcWorld && dstWorld) {
      if (sameWorld) {
        if (splastridden.m_pObject && splastridden.m_pObject != spmount.m_pObject) {
          if (sphorseMarker.m_pObject)
            FUN_140db5ec0(this, splastridden.m_pObject);
          else {
            TravelOffset loc;
            loc.x = DAT_1437959c0;
            loc.y = loc.z = 0;
            NiMatrix3 mat;
            mat.FromEulerAnglesZYX(apRef->data.Angle.z, 0, 0);
            loc = apRef->data.Location + rotate(mat, loc);
            FUN_140d77c50(splastridden.m_pObject, loc, apRef->data.Angle.z, 0, apRef->pParentCell,
                          dstWorld, true, false, false);
          }
        }
        if (spmount.m_pObject)
          FUN_140d77c50(spmount.m_pObject, apRef->data.Location, apRef->data.Angle.z, 0,
                        apRef->pParentCell, dstWorld, true, false, false);
      } else
        FUN_140db5ec0(this, (splastridden.m_pObject ? splastridden : spmount).m_pObject);
    }
  }
  FUN_140f03c70(DAT_1458cee98);
  uiSleepSeconds = 0;
  // The actor loop receives a reference to an empty visitor.
  MoveToSafePoint visit = {};
  ActorVisit capture = {&visit};
  FUN_140ecddd0(&DAT_1458cee98->actorList, capture);
  if (DAT_1436d47f8)
    FUN_1400fde60(DAT_145aa4288, true);
  FUN_140f0edf0(DAT_1458cee98);
  bTransporting = false;
  FUN_140f05220(DAT_1458cee98);
  FUN_140efbe80(this);
  FUN_140e46a30(pCurrentProcess);
  CombatGroups *groups = DAT_1459d9dc8;
  Actor *player = DAT_145aa4388;
  for (unsigned i = 0; i < groups->count; ++i) {
    CombatGroup *group = groups->groups[i];
    if (group && FUN_141025f90(group, player)) {
      struct TargetFilter {
      } filter;
      if (FUN_140ed0c90(group, &filter, 0))
        FUN_141025f10(group, DAT_145aa4388);
    }
  }
  DAT_145aa4388->bTravelUseDoor = false;
}
