// src/f4staging/f4blk_140fe0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140fef110
namespace f4m_140fef110 {
extern volatile long DAT_145c08e70;

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) { }
    float x, y, z;
};

extern NiPoint3 DAT_145c08da0;

class AITimer
{
public:
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) { }
    float fStart;
    float fEnd;
};

class CombatAimController;

class CombatController
{
public:
    void AddAimController(CombatAimController* apController);
};

class __declspec(novtable) CombatAimControllerBase : public NiRefObject
{
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY { PRIORITY_0 };

    CombatAimController(CombatController* apCombatController, PRIORITY aePriority);
    virtual ~CombatAimController();

    CombatController* pCombatController;
    NiPoint3 AimLocation;
    unsigned int hTarget;
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x140fef110
CombatAimController::CombatAimController(CombatController* apCombatController, PRIORITY aePriority)
    : pCombatController(apCombatController), AimLocation(DAT_145c08da0), hTarget(0), ePriority(aePriority),
      eCurrentPriority(aePriority), uiOwnerID(0), Flags(0)
{
    if (pCombatController) {
        pCombatController->AddAimController(this);
    }
}
}   // namespace f4m_140fef110

// @f4 0x140fef1b0
namespace f4m_140fef1b0 {
extern volatile long DAT_145c08e70;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145ac7a08;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

struct Point3_140fef1b0 { float x, y, z; };
void FUN_1408a00c0(void* owner, void* self);

// src: RTTI (vtable ??_7CombatAimController@@6B@)
class CombatAimController : public NiRefObject
{
public:
    CombatAimController(void* owner, uint32_t time, const Point3_140fef1b0* target);
    virtual ~CombatAimController() throw();

    void* owner;           // 0x10
    float aim[3];          // 0x18
    uint32_t v24;
    uint32_t timeA;        // 0x28
    uint32_t timeB;        // 0x2c
    uint32_t v30[2];       // 0x30, flags at 0x34
    float limitA;          // 0x38
    float limitB;          // 0x3c
};

CombatAimController::CombatAimController(void* o, uint32_t time, const Point3_140fef1b0* target)
{
    owner = o;
    aim[0] = DAT_145c08da0;
    aim[1] = DAT_145c08da4;
    aim[2] = DAT_145c08da8;
    v24 = 0;
    timeA = time;
    timeB = time;
    v30[0] = v30[1] = 0;
    limitA = -3.402823466e+38f;
    limitB = -3.402823466e+38f;
    if (owner)
        FUN_1408a00c0(owner, this);
    aim[0] = target->x;
    aim[1] = target->y;
    aim[2] = target->z;
    limitA = DAT_145ac7a08;
    limitB = 0;
    v30[1] |= 1;
}
}   // namespace f4m_140fef1b0

// @f4 0x140fef920
namespace f4m_140fef920 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class NiPoint3;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority);
};
extern bool FUN_140023870(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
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
  CombatTargetPtr(const CombatTargetPtrProxy &);
  ~CombatTargetPtr() {
    if (held)
      held->handle.release();
  }
};
class CombatGroup {
public:
  float GetTargetLastKnownTime(Actor *apTarget) const;
};
struct TargetInfo {
  char infoData[0x22];
  bool bKnown;
  bool bSuspected;
  bool bSeen;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool IsTargetKnown(float afTime) const;
};
// src: PC_PDB_2019 0x140fef920
bool CombatAimController::IsTargetKnown(float afTime) const {
  bool known;
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && (!hTarget || (pCombatController && pCombatController->hTarget == hTarget))) {
    TargetInfo *info = pCombatController->pTargetInfo;
    known = !info->bSeen && (info->bKnown || !(pCombatController->pCombatGroup->GetTargetLastKnownTime(sptarget.pActor) >= afTime));
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    if (attacker && sptarget.ref && sptarget.pActor)
      known = attacker->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      known = true;
    if (held)
      held->handle.release();
  }
  return known;
}
}   // namespace f4m_140fef920

// @f4 0x140fefad0
namespace f4m_140fefad0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class NiPoint3;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority);
};
extern bool FUN_140023870(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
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
  CombatTargetPtr(const CombatTargetPtrProxy &);
  ~CombatTargetPtr() {
    if (held)
      held->handle.release();
  }
};
class CombatGroup {
public:
  float GetTargetLastSuspectedTime(Actor *apTarget) const;
};
struct TargetInfo {
  char infoData[0x23];
  bool bSuspected;
  bool bSeen;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool IsTargetSuspected(float afTime) const;
};
// src: PC_PDB_2019 0x140fefad0
bool CombatAimController::IsTargetSuspected(float afTime) const {
  bool suspected;
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && (!hTarget || (pCombatController && pCombatController->hTarget == hTarget))) {
    TargetInfo *info = pCombatController->pTargetInfo;
    suspected = !info->bSeen && (info->bSuspected || (afTime > 0.0f && !(pCombatController->pCombatGroup->GetTargetLastSuspectedTime(sptarget.pActor) >= afTime)));
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    if (attacker && sptarget.ref && sptarget.pActor)
      suspected = attacker->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      suspected = true;
    if (held)
      held->handle.release();
  }
  return suspected;
}
}   // namespace f4m_140fefad0
