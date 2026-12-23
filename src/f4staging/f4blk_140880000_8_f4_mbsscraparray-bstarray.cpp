// src/f4staging/f4blk_140880000_8_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x1408881d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1408881d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
};

class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  operator T *() const { return ptr; }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
  bool CanThrow(BGSEquipIndex aEquipIndex) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
extern const NiPoint3 DAT_1438487c0;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
class CombatGroup {
public:
  char state[0x18];
  unsigned uiTargetCount;
};
struct CombatController {
  char state[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct BehaviorCursor {
  BehaviorFrames *frames;
  unsigned index;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  BehaviorCursor current;
  char pad[0x158 - 0x128 - sizeof(BehaviorCursor)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() { return DAT_146a8c8f0->pController->pCombatController; }
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() {
    BehaviorCursor current = DAT_146a8c8f0->current;
    BehaviorFrames *frames = current.frames;
    BehaviorFrame *entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer + entries[current.index].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual bool CheckAim(float afArc);
  bool CheckRange();
  char state[0x78];
  NiPoint3 kTargetPoint;
  char aimState[0x18];
  float fAttackTime;
};

class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade> {
public:
  void *pad00;
  CombatProjectileAimController *pAimController;
  char pad10[0x10];
  BGSEquipIndex EquipIndex;
  float fThrowChance;
  bool CheckShouldThrow() const;
  bool StartThrow();
  bool CheckThrowAim(float afArc) {
    CombatProjectileAimController *paim = pAimController;
    return !paim || paim->CheckAim(afArc);
  }
};

struct TargetLocation {
  NiPointer<TESObjectREFR> spTarget;
  NiPoint3 kLocation;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline explicit BSTArray(unsigned auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  __forceinline ~BSTArray() { clear(); }
  __forceinline void clear() {
    if (this->QBuffer()) {
      T *element = static_cast<T *>(this->QBuffer());
      if (size) {
        size_t remaining = size;
        do {
          element->~T();
          ++element;
        } while (--remaining);
      }
      this->Deallocate();
      size = 0;
    }
  }
  T *begin() {
    T *p = static_cast<T *>(this->QBuffer());
    if (!size)
      p = 0;
    return p;
  }
  T *end() {
    if (!size)
      return 0;
    return static_cast<T *>(this->QBuffer()) + size;
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
template <class Array, class Functor> __forceinline void ForEach(Array &arArray, Functor aFunctor) {
  for (auto it = arArray.begin(), last = arArray.end(); it != last; ++it) {
    if (aFunctor(*it) == kStop)
      break;
  }
}
}

class Explosion {
public:
  static bool RunLOSPick(const Explosion *apExplosion, const NiPoint3A &arStart, TESObjectREFR *apTarget,
                         const NiPoint3A &arEnd, const NiPoint3A &arOffset, ObjectHandle ahIgnore);
};
class CombatUtilities {
public:
  static float CalculateDesiredAttackRange(Actor *apTarget, TESObjectREFR *apAttacker);
};

static inline bool IsBeyondRange(Actor *apTarget, Actor *apAttacker, float afRange) {
  return CombatUtilities::CalculateDesiredAttackRange(apTarget, apAttacker) > afRange;
}

struct CollectTargets {
  float &fattackTime;
  const NiPoint3 &kTargetPoint;
  CombatBehaviorContextGrenade *&pcontext;
  BSTArray<TargetLocation, BSScrapArrayAllocator> &targetLocationArray;
};
extern BSContainer::ForEachResult FUN_140889ff0(const CombatGroup *apGroup, const CollectTargets &arFunctor,
                                                Actor *apIgnoreTarget);

struct CountVisibleTargets {
  const NiPoint3 &kTargetPoint;
  unsigned &uivalidTargetCount;
  const unsigned &uirequiredTargetCount;
  __forceinline BSContainer::ForEachResult operator()(TargetLocation &arLocation) const {
    if (Explosion::RunLOSPick(0, kTargetPoint, arLocation.spTarget, arLocation.kLocation,
                              DAT_1438487c0, ObjectHandle(DAT_1438cce04.value)))
      ++uivalidTargetCount;
    return uivalidTargetCount >= uirequiredTargetCount ? BSContainer::kStop : BSContainer::kContinue;
  }
};

extern unsigned DAT_14371e698, DAT_14371e6b0;
extern float DAT_14371e680, DAT_14371e6c8, DAT_14371e4b8;
extern Actor *DAT_1459d6fd0;
extern BGSEquipIndex DAT_1436e000c;

class CombatBehaviorGrenadeThrowAtGroup {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1408881d0
void CombatBehaviorGrenadeThrowAtGroup::Enter() {
  bool bstarted = false;
  CombatGroup *pgroup = CurrentController()->pCombatGroup;
  CombatBehaviorContextGrenade *pcontext = CombatBehaviorContextGrenade::GetContext();
  if (pgroup->uiTargetCount >= DAT_14371e698 && !(DAT_14371e6c8 >= pcontext->fThrowChance)) {
    ActorRef spattacker(CurrentController()->Attacker());
    ActorRef sptarget(CurrentController()->Target());
    unsigned uirequiredTargetCount =
        sptarget.actor == DAT_1459d6fd0 || IsBeyondRange(sptarget.actor, spattacker.actor, DAT_14371e680) ? DAT_14371e6b0 : DAT_14371e698;
    if (pgroup->uiTargetCount >= uirequiredTargetCount && !spattacker.actor->IsStartingAttack(DAT_1436e000c) &&
        spattacker.actor->CanThrow(pcontext->EquipIndex) && pcontext->pAimController && pcontext->CheckShouldThrow() &&
        CurrentController()->pCombatState->bCanAttack &&
        (!pcontext->pAimController || pcontext->pAimController->CheckRange())) {
      const NiPoint3 &ktargetPoint = pcontext->pAimController->kTargetPoint;
      float fattackTime = pcontext->pAimController->fAttackTime;
      BSTArray<TargetLocation, BSScrapArrayAllocator> targetLocationArray(pgroup->uiTargetCount);
      CollectTargets collect = {fattackTime, ktargetPoint, pcontext, targetLocationArray};
      FUN_140889ff0(pgroup, collect, sptarget.actor);
      const unsigned uiothersRequired = uirequiredTargetCount - 1;
      if (targetLocationArray.size >= uiothersRequired) {
        unsigned uivalidTargetCount = 0;
        CountVisibleTargets count = {ktargetPoint, uivalidTargetCount, uiothersRequired};
        BSContainer::ForEach(targetLocationArray, count);
        if (uivalidTargetCount >= uiothersRequired &&
            pcontext->CheckThrowAim(DAT_14371e4b8))
          bstarted = pcontext->StartThrow();
      }
    }
  }
  if (!bstarted) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1408881d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
