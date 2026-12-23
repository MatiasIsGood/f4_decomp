// src/f4staging/f4blk_141020000_9_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <float.h>

// @f4 0x141029300
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141029300 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
class CombatController;
class TESForm;
class BGSWorldLocation {
public:
  NiPoint3 Location;
  TESForm *pSpace;
  BGSWorldLocation(const NiPoint3 &p, TESForm *space)
      : Location(p), pSpace(space) {}
};
class Actor;
class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {};
template <class T, class U = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  explicit BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &h) : value(h.value) {}
};
typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> RefHandle;
class Actor {
public:
  char refState[0xd0];
  NiPoint3 position;
  char actorState[0x328 - 0xdc];
  CombatController *pCombatController;
  CombatController *GetCombatController() const { return pCombatController; }
  ActorHandle FUN_140d89690() throw();
  BGSWorldLocation FUN_14040bcb0() const throw();
};
extern float DAT_145ac7a08;
class CombatTarget {
public:
  char targetState[12];
  unsigned flags;
  int DetectionLevel;
  float fStealthPoints;
  BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation,
      LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
  float fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp,
      fLastAttackTimeStamp;
  void setAttack(const BGSWorldLocation &location) {
    fLastAttackTimeStamp = DAT_145ac7a08;
    LastAttackLocation = location;
  }
};
class BSReadWriteLock;
extern void FUN_141b10930(BSReadWriteLock *) throw();
extern void FUN_141b10bf0(BSReadWriteLock *) throw();
extern void FUN_141b109b0(BSReadWriteLock *) throw();
extern void FUN_141b10c00(BSReadWriteLock *) throw();
class BSReadWriteLock {
public:
  unsigned owner, count;
};
class ReadGuard {
public:
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock *p) : lock(p) { FUN_141b10930(p); }
  ~ReadGuard() throw() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
class WriteGuard {
public:
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *p) : lock(p) { FUN_141b109b0(p); }
  ~WriteGuard() throw() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class CombatBlackboard;
extern char DAT_145ad76d8;
extern void *FUN_1410369d0(const CombatBlackboard *, const void *) throw();
extern bool FUN_14103b950(void *, const ActorHandle &) throw();
extern void *FUN_141036af0(CombatBlackboard *, const void *) throw();
extern bool FUN_14103c880(void *, const ActorHandle &,
                          const ActorHandle &) throw();
class CombatBlackboard {
public:
  char data[0x40];
  BSReadWriteLock lock;
  __forceinline bool recorded(const ActorHandle &h) {
    ReadGuard guard(&lock);
    void *set = FUN_1410369d0(this, &DAT_145ad76d8);
    return set && FUN_14103b950(set, h);
  }
  __forceinline void record(const ActorHandle &h) {
    WriteGuard guard(&lock);
    char *set = (char *)FUN_141036af0(this, &DAT_145ad76d8);
    FUN_14103c880(set + 8, h, h);
  }
};
class CombatGroup;
extern CombatTarget *FUN_14102b6d0(CombatGroup *, ActorHandle) throw();
extern TESForm *FUN_14040f1d0(const Actor *) throw();
extern NiPoint3 FUN_141031a00(const Actor &, const CombatTarget &,
                              const NiPoint3 &, bool) throw();
extern void FUN_14102d720(CombatGroup *, Actor *, const BGSWorldLocation &, int,
                          float, float) throw();
class CombatDialogueManager;
class TESTopicInfo;
extern TESTopicInfo *FUN_1410231b0(const CombatDialogueManager *, Actor *,
                                   Actor *, int, int, bool, float) throw();
extern bool FUN_1410b1cf0(Actor &, Actor &) throw();
extern bool FUN_141022f20(const CombatDialogueManager *, Actor *, Actor *, int,
                          int, TESTopicInfo *, float) throw();
extern float FUN_141b12e50(float, float) throw();
extern float DAT_145ac7a08, DAT_143723630, DAT_143723db0, DAT_14371d108,
    DAT_14371d120, DAT_14371d198, DAT_14371d180, DAT_14371d168, DAT_14371d150;
extern unsigned DAT_14371d138;
extern CombatDialogueManager *DAT_145a5c978;
extern Actor *DAT_145aa4388;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool) throw();
class CombatViewController {
public:
  enum PRIORITY { GlancePriority = 4 };
};
class CombatViewControllerGlance {
public:
  char state[0x40];
  static __forceinline void *operator new(size_t n) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, n, 0, false);
  }
  CombatViewControllerGlance *FUN_1409bc4a0(CombatController *, int, RefHandle,
                                            float, float) throw();
};
extern void FUN_1408a1020(CombatController *,
                          CombatViewControllerGlance *) throw();
struct CombatActorKilledEvent {
  Actor *pMember;
  Actor *pAttacker;
  CombatActorKilledEvent(Actor *member, Actor *attacker)
      : pMember(member), pAttacker(attacker) {}
};
extern void FUN_141037770(const CombatGroup *, const CombatActorKilledEvent &,
                          Actor *) throw();
struct MemberDistance {
  Actor *actor;
  float distanceSquared;
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
struct MemberArray : BSScrapArrayAllocator, BSTArrayBase {
  MemberDistance *items() { return (MemberDistance *)data; }
  MemberArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
  }
  ~MemberArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct CollectMembers {
  const BGSWorldLocation *location;
  const float *radius;
  MemberArray *members;
};
extern void FUN_141035d40(CombatGroup *, const CollectMembers &,
                          Actor *) throw();
class CombatGroup {
public:
  char groupData[0x78];
  CombatBlackboard *pCombatBlackboard;
  char groupStrength[0x18];
  unsigned uiSearchCount;
  __forceinline void collect(MemberArray &memberArray,
                             const BGSWorldLocation &center, float radius,
                             Actor *ignore) {
    if (memberArray.data)
      memberArray.size = 0;
    CollectMembers collector = {&center, &radius, &memberArray};
    FUN_141035d40(this, collector, ignore);
  }
  void NotifyMemberKilled(Actor *apMember, Actor *apAttacker);
};
// src: PC_PDB_2019 0x141029300
void CombatGroup::NotifyMemberKilled(Actor *apMember, Actor *apAttacker) {
  CombatBlackboard *board = pCombatBlackboard;
  if (board->recorded(apMember->FUN_140d89690()))
    return;
  if (apAttacker) {
    CombatTarget *target = FUN_14102b6d0(this, apAttacker->FUN_140d89690());
    if (target) {
      target->setAttack(BGSWorldLocation(
          FUN_141031a00(*apMember, *target, apAttacker->position, false),
          FUN_14040f1d0(apAttacker)));
      target->flags &= ~0x400000u;
      CombatTarget *apT[1] = {target};
      float fSP = apT[0]->fStealthPoints;
      target->fStealthPoints = !(fSP >= DAT_143723630) ? fSP : DAT_143723630;
      if (uiSearchCount > 0u)
        FUN_14102d720(this, apAttacker, target->LastAttackLocation, 3,
                      DAT_143723db0, -FLT_MAX);
    }
  }
  MemberArray memberArray;
  collect(memberArray, apMember->FUN_14040bcb0(), float(DAT_14371d108),
          DAT_145aa4388);
  if (memberArray.size) {
    Actor *speaker;
    TESTopicInfo *topic =
        FUN_1410231b0(DAT_145a5c978, memberArray.items()[0].actor, apMember, 3,
                      0x24, true, -1.0f);
    if (topic && FUN_1410b1cf0(*memberArray.items()[0].actor, *apMember) &&
        FUN_141022f20(DAT_145a5c978, memberArray.items()[0].actor, apMember, 3,
                      0x24, topic, -1.0f))
      speaker = memberArray.items()[0].actor;
    else
      speaker = 0;
    unsigned count =
        memberArray.size < DAT_14371d138 ? memberArray.size : DAT_14371d138;
    if (count) {
      size_t off = 0;
      for (unsigned i = 0; i < count; ++i, off += sizeof(MemberDistance)) {
        MemberDistance &item = *(MemberDistance *)((char *)memberArray.data + off);
      if (item.actor->GetCombatController() &&
          (item.actor == speaker ||
           item.distanceSquared < DAT_14371d120 * DAT_14371d120)) {
        CombatViewControllerGlance *memory = (CombatViewControllerGlance *)
            CombatViewControllerGlance::operator new(
                sizeof(CombatViewControllerGlance));
        CombatViewControllerGlance *glance;
        if (memory) {
          float duration = FUN_141b12e50(DAT_14371d180, DAT_14371d198);
          float delay = FUN_141b12e50(DAT_14371d150, DAT_14371d168);
          glance = memory->FUN_1409bc4a0(
              item.actor->GetCombatController(), 4,
              RefHandle(apMember->FUN_140d89690().value), delay, duration);
        } else
          glance = 0;
        FUN_1408a1020(item.actor->GetCombatController(), glance);
      }
    }
    }
  }
  FUN_141037770(this, CombatActorKilledEvent(apMember, apAttacker), apMember);
  pCombatBlackboard->record(apMember->FUN_140d89690());
}
}   // namespace f4m_141029300
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
