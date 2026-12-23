// src/f4staging/f4blk_140ff0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140ff1da0
namespace f4m_140ff1da0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void destroyNow() throw() { destroy(); }
  void release() throw() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroyNow();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class Actor;
struct ActorSource {
  Actor *direct;
  unsigned handle;
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
  ~CombatTargetPtr() throw() {
    if (held)
      held->handle.release();
  }
};
struct CombatFlags {
  unsigned bits;
  bool test(unsigned bit) const throw() { return ((bits >> bit) & 1) != 0; }
  void set(unsigned bit, bool value) throw() {
    if (value)
      bits |= 1u << bit;
    else
      bits &= ~(1u << bit);
  }
};
extern float DAT_145ac7a08;
struct AITimeStamp {
  float fTime;
};
class CombatAimController {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  void *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  CombatFlags Flags;
  struct Timer {
    float startTime, targetTime;
    void Start(float time) throw() {
      startTime = DAT_145ac7a08;
      targetTime = time;
    }
  } UpdateTimer;
  bool CheckAimNoThrow(float f) throw() { return CheckAim(f); }
  CombatTargetPtrProxy GetTarget() const throw();
  bool HasTargetLOS(float afTime) const throw();
  bool IsTargetSuspected(float afTime) const throw();
  bool IsTargetObstructed() const throw();
  float GetTargetDistanceSquared() const throw();
};
float MapRangeClamped(float, float, float, float, float) throw();
extern float DAT_1437225f8, DAT_143722598, DAT_1437225b0, DAT_1437225c8,
    DAT_1437225e0, DAT_143722448, DAT_145ad7214;
extern const float DAT_142c4b1f4;
class CombatProjectileAimController : public CombatAimController {
public:
  virtual void Update();
  char projData[0xc0 - 0x40];
  AITimeStamp fBlockedTimeStamp;

protected:
  void CalculateAimLocation() throw();
  void CalculateSuppressiveFireLocation() throw();
};
// src: PC_PDB_2019 0x140ff1da0
void CombatProjectileAimController::Update() {
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && (!Flags.test(6) || Flags.test(10))) {
    Flags.set(0, false);
    bool bLOS = HasTargetLOS(Flags.test(12) ? 0.0f : DAT_1437225f8);
    if (!Flags.test(13) && (bLOS || !Flags.test(12))) {
      CalculateAimLocation();
      eCurrentPriority =
          (bLOS || (IsTargetSuspected(0.0f) && !IsTargetObstructed()))
              ? ePriority
              : 0;
    } else
      CalculateSuppressiveFireLocation();
  }
  float fTime = 0.0f;
  if (!Flags.test(6))
    fTime = MapRangeClamped(GetTargetDistanceSquared(),
                          DAT_143722598 * DAT_143722598,
                          DAT_1437225b0 * DAT_1437225b0, DAT_1437225c8,
                          DAT_1437225e0);
  UpdateTimer.Start(fTime);
  if (!Flags.test(5) && !Flags.test(13)) {
    float fStamp = fBlockedTimeStamp.fTime;
    if (fStamp > DAT_142c4b1f4 && DAT_145ac7a08 - fStamp >= DAT_143722448 &&
        !CheckAimNoThrow(DAT_145ad7214))
      Flags.set(5, true);
  }
}
}   // namespace f4m_140ff1da0
