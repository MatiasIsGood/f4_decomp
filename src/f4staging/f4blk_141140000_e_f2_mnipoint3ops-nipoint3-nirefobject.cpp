// src/f4staging/f4blk_141140000_e_f2_mnipoint3ops-nipoint3-nirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14114ebf0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_14114ebf0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS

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
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
  }
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x)));
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char referenceState[0xd0 - 0x30];
  NiPoint3A Location;
};
class Actor : public TESObjectREFR {};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) throw() {
    this->iBits = aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) ||
          (rEntry.uiState & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange;
};
class CombatState;
class CombatController {
public:
  bool ChooseBestMovementDirection(const NiPoint3 &arDirection1,
                                   const NiPoint3 &arDirection2,
                                   float afDirectionWeight) const;
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x40];
  void *pActiveAimController;
  char controllerState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() throw() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class __declspec(novtable) CombatObject : public NiRefObject {
public:
  CombatObject() {
    m_uiRefCount = 0;
    _InterlockedIncrement(reinterpret_cast<long *>(&ms_uiObjects));
  }
};
class __declspec(novtable) CombatPathController : public CombatObject {
public:
  CombatPathController() : spNextController(0) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  CombatPathController *spNextController;
};
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  void AddPathController(CombatPathController *);
};
template <class T> class CombatFlagsT {
public:
  template <class F> CombatFlagsT(const F &f) : Flags(f.Flags) {}

  T Flags;
};

struct CombatPathFlag {
  __int64 Flags;
  CombatPathFlag(__int64 f) : Flags(f) {}
};
class DiveBombPathController : public CombatPathController {
public:
  virtual ~DiveBombPathController();
  DiveBombPathController(ActorHandle target) throw() : hTarget(target) {}
  ActorHandle hTarget;
};
class CombatUtilities {
public:
  static void CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
};
namespace BSRandom {
float Float(float, float);
}
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *, const NiPoint3 &, float,
                                CombatFlagsT<__int64>);
};
extern const float DAT_142c4b190, DAT_142c48d60;
extern float DAT_14371cc10, DAT_1437219b0;
extern const NiPoint3 DAT_1438487c0;
inline NiPoint3 UnitVector(const NiPoint3 &direction) {
  float length = sqrtf(direction.x * direction.x + direction.y * direction.y +
                       direction.z * direction.z);
  if (length > DAT_142c4b190) {
    float recip = DAT_142c48d60 / length;
    return direction * recip;
  }
  return NiPoint3(0, 0, 0);
}
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                  a.x * b.y - a.y * b.x);
}
class CombatBehaviorDiveBomb {
public:
  NiPointer<CombatPath> spPath;
  void Enter() throw();
};
// src: PC_PDB_2019 0x14114ebf0
void CombatBehaviorDiveBomb::Enter() throw() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  controller = CurrentController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  NiPoint3 targetLocation;
  CombatUtilities::CalculateAnticipatedLocation(sptarget.actor, DAT_14371cc10,
                                                targetLocation);

  NiPoint3 unit =
      UnitVector(spattacker.actor->Location - NiPoint3A(targetLocation));
  NiPoint3 side = Cross(unit, DAT_1438487c0);
  float range = CurrentController()->pCombatInventory->fOptimalMinRange;
  float spread = range * DAT_1437219b0;
  targetLocation += side * BSRandom::Float(-spread, spread);
  spPath = CombatPathUtilities::CreatePath(spattacker.actor, targetLocation,
                                           range - spread, CombatPathFlag(5));
  spPath->AddPathController(
      new DiveBombPathController(ActorHandle(CurrentController()->hTarget)));
  spPath->Start();
}
}   // namespace f4m_14114ebf0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
