// src/f4staging/f4blk_1408a0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1408a2910
namespace f4m_1408a2910 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm() throw();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESRace {
public:
  char raceData[0x1c8];
  float fAimAngleTolerance;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x418 - 0x30];
  TESRace *pRace;
  bool GetMaximumAimHeadingAngles(float &arfHeadingMaxLeft, float &arfHeadingMaxRight) const throw();
  float GetNormalizedAngleAcceleration() const throw();
  void SetLookAtTarget(float afAngleToleranceCCW, float afAngleToleranceCW, const NiPoint3 &arPoint, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration) throw();
  void ClearLookAtTarget() throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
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
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatAimController {
public:
  char aimState[0x18];
  NiPoint3 AimLocation;
  char aimData[0x34 - 0x24];
  unsigned uiFlags;
  float fLastUpdateTime;
  bool GetFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
extern float DAT_145ac7a08;
extern float DAT_14371c2f0;
extern float DAT_1437559f8;
extern float DAT_1437241d0;
extern float DAT_143724188;
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char controllerData[0xb8 - 0x70];
  CombatAimController *pCurrentAimController;
  char behaviorState[0x178 - 0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
  bool bFirstUpdate, bStopCombat, bStoppingCombat;

protected:
  void UpdateActiveAimController() throw();
  void UpdateAimLocation();
};

// src: PC_PDB_2019 0x1408a2910
void CombatController::UpdateAimLocation() {
  CombatAimController *pPrevious = pCurrentAimController;
  UpdateActiveAimController();
  if (pPrevious == pCurrentAimController &&
      (!pCurrentAimController || DAT_145ac7a08 != pCurrentAimController->fLastUpdateTime))
    return;
  ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  if (!spattacker.actor)
    return;
  if (pCurrentAimController && !pCurrentAimController->GetFlag(4)) {
    float faimToleranceCCW = 0.0f;
    float faimToleranceCW = 0.0f;
    if (!pCurrentAimController->GetFlag(7) ||
        !spattacker.actor->GetMaximumAimHeadingAngles(faimToleranceCCW, faimToleranceCW)) {
      float fTolerance = spattacker.actor->pRace->fAimAngleTolerance;
      if (!(fTolerance > DAT_14371c2f0))
        fTolerance = DAT_14371c2f0;
      fTolerance *= DAT_1437559f8;
      faimToleranceCW = fTolerance;
      faimToleranceCCW = fTolerance;
    }
    float fAccelerationMult = DAT_1437241d0;
    float fRotationSpeed = DAT_143724188;
    CombatAimController *pAim = pCurrentAimController;
    spattacker.actor->SetLookAtTarget(faimToleranceCCW, faimToleranceCW, pAim->AimLocation, fRotationSpeed,
                                      spattacker.actor->GetNormalizedAngleAcceleration() * fAccelerationMult);
  } else {
    spattacker.actor->ClearLookAtTarget();
  }
}
}   // namespace f4m_1408a2910
