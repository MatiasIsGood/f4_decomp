// src/f4staging/f4blk_1410f0000_a_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1410fae00
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410fae00 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char rotation[0x10];
  NiPoint3 Location;
};
class Actor : public TESObjectREFR {};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage> class BSPointerHandle : public Storage {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h) : direct(p), handle(p ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.pObject;
    } else {
      actor = source.direct;
    }
  }
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T value) : flags(value) {}
};
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker;
  Actor *spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() { return DAT_146a8c8f0->pController->pCombatController; }
class CombatPath : public NiRefObject {
public:
  virtual void SaveGame(class BGSSaveGameBuffer *);
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Queue();
  virtual void Start();
  void DecRef() { NiRefObject::DecRefCount(); }
};
class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
};
class CombatBehaviorCircleDistant {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
extern bool FUN_140d89f00(const Actor *);
extern bool FUN_140dab700(const Actor *, const NiPoint3 &, float);
extern float FUN_141b12ec0();
extern float FUN_14123c2e0(Actor *, Actor *);
extern void FUN_141c945f0(const NiPoint3 &, float, NiPoint3 &, unsigned);
extern float FUN_140d864d0(const Actor *);
extern float FUN_1411dac30(Actor *, int, int);
extern float DAT_145ad8fe4, DAT_145ad8fc8, DAT_14371e980;
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x1410fae00
void CombatBehaviorCircleDistant::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
  controller = CurrentController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->GetTargetHandle()));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetLocation = target->Location;
  if (!FUN_140d89f00(attacker) && FUN_140dab700(attacker, targetLocation, DAT_145ad8fe4)) {
    const NiPoint3 attackerPosition(attacker->Location.x, attacker->Location.y, attacker->Location.z);
    NiPoint3 vec = attackerPosition - targetLocation;
    NiPoint3 newLocation(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
    bool left = !(FUN_141b12ec0() > 0.5f);
    float angle = FUN_14123c2e0(attacker, target) * DAT_145ad8fc8;
    for (unsigned attempt = 0; attempt < 2; left = !left, ++attempt) {
      FUN_141c945f0(vec, left ? -angle : angle, newLocation, 2);
      newLocation += targetLocation;
      float minimum = DAT_14371e980;
      float radius = FUN_140d864d0(attacker);
      if (!(radius > minimum))
        radius = minimum;
      controller = CurrentController();
      float speed = FUN_1411dac30(attacker, 2, left ? 2 : 3);
      if (controller->CheckStraightPath(newLocation, speed, radius, 1)) {
        spPath = CombatPathUtilities::CreateStraightPath(attacker, newLocation, -1.0f, 2);
        spPath.pObject->Start();
        break;
      }
    }
  }
  if (!spPath.pObject) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1410fae00
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
