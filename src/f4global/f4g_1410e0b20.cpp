#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include <math.h>

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle DAT_1438cce04;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
  ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
  ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
  Actor *direct;
  ActorHandleCopy handle;
  ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class CombatAimController;
// The aim pointer assignment stays out of line and returns the destination.
extern void *FUN_140863df0(void *self, CombatAimController *apObject);
extern bool FUN_140daf800(Actor const *self);
// The actor fills the path pointer through the second argument.
extern bool FUN_140dae8e0(Actor const *self, void *aspRetPathingSolution);
extern const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &FUN_140dadbf0(Actor const *self);
extern unsigned char FUN_140df76c0(Actor const *self);
extern void *FUN_1400030d0(unsigned __int64 aSize);

template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T f) : Flags(f) {}
};

class CombatThreat : public NiRefObject {
public:
  unsigned pad10;
  unsigned hRef;
  NiPoint3 location;
  char pad24[0x24];
  float fStartTime;
  float fEndTime;
  unsigned char flags;
  void GetThreatHeading(NiPoint3 &arThreatHeading) const;
  bool CheckCollision(Actor *apActor, const NiPoint3 &arLocation, float afStartTime, float afEndTime) const;
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  CombatFlagsT<char> Flags;
  explicit Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};
class Capsule : public Shape {
public:
  NiPoint3 p0, p1;
  float r0, r1;
  Capsule();
};
template <class T> class SweptShape : public Shape {
public:
  T shape;
  NiPoint3 sweep;
  SweptShape();
};
void CreateMovingCapsule(Actor *apActor, const NiPoint3 &arVector, SweptShape<Capsule> &arMovingCapsule);
}
extern unsigned char DAT_145a5cfdc, DAT_145a5cfb8;
extern NiPoint3 DAT_145c08da0;
inline CombatMathUtilities::Capsule::Capsule() : Shape(DAT_145a5cfb8), p0(DAT_145c08da0), p1(DAT_145c08da0), r0(0), r1(0) {}
template <class T> inline CombatMathUtilities::SweptShape<T>::SweptShape() : Shape(DAT_145a5cfdc), sweep(DAT_145c08da0) {}

class CombatThreatMap {
public:
  float CalculateThreatScore(Actor *apActor, const CombatMathUtilities::Shape &arShape, float afStartTime,
                             float afEndTime, const CombatThreat *apIgnoreThreat) const;
};
extern CombatThreatMap *DAT_1458d3478;

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};
class BSUtilities {
public:
  static void RotateVector(const NiPoint3 &arVector, float afAngle, NiPoint3 &arRotatedVector, unsigned int auiAxis);
};

class ActionInput {
public:
  struct Data {
    int i;
    Data(int v) : i(v) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { ANIM_EVADE = 0x1e };
  CombatAnimation(Actor *apActor, ANIM aeAnim, ActionInput::Data aData);
  ~CombatAnimation();
  bool FindAnimation();
  bool Execute();
  bool GetLocationForDistance(float afDistance, float &arfTime, NiPoint3 &arLocation);
  char data[0x88];
};

struct CombatPathData {
  char pad[0x90];
  float fSpeed;
};
class CombatPath {
public:
  enum SPEED { SPEED_5 = 5 };
  enum DIRECTION { DIRECTION_2 = 2, DIRECTION_3 = 3 };
  virtual ~CombatPath();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void Start();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void SetSpeeds(float, float);
  virtual void v16();
  virtual CombatPathData *GetData();
  static float CalculateSpeed(Actor *apActor, SPEED aeSpeed, DIRECTION aeDirection);
  static float GetNormalizedSpeed(SPEED aeSpeed);
  void SetSpeed(float f) { GetData()->fSpeed = f; }
};
class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *apActor, const NiPoint3 &arDestination, float afRadius,
                                        CombatFlagsT<__int64> aParameters);
  static CombatPath *CreateAnimatedPath(Actor *apActor, const NiPoint3 &arDestination,
                                        CombatFlagsT<__int64> aParameters);
};
class CombatTargetLocation;
// NiPointer<CombatPath>::operator= is folded with the CombatTargetLocation instance at this address
extern void *FUN_140863fb0(void *self, CombatTargetLocation *apObject);

struct CombatState {
  char targetInformation[0x7c];
  float fThreatValue;
};
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  bool CheckStraightPath(NiPoint3 &arLocation, float afSpeed, float afMinDistance, CombatFlagsT<int> aFlags) const;
};
class CombatAimController {
public:
  enum PRIORITY { PRIORITY_1 = 1 };
  CombatAimController(CombatController *apController, PRIORITY aePriority);
  void SetAim(const NiPoint3 &arAimLocation);
  static void *operator new(size_t s) { return FUN_1400030d0(s); }
  char data[0x40];
};

struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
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
struct CombatBehaviorContextAvoidThreat {
  NiPointer<CombatThreat> spThreat;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x128];
  BehaviorCursor current;
  char pad[0x158 - 0x128 - sizeof(BehaviorCursor)];
  CombatBehaviorController *pController;
  BehaviorCursor GetCurrent() const { return current; }
  CombatBehaviorContextAvoidThreat *GetContext() const {
    BehaviorCursor cur = GetCurrent();
    BehaviorFrames *frames = cur.frames;
    BehaviorFrame *entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<CombatBehaviorContextAvoidThreat *>(frames->stack.pBuffer +
                                                                entries[cur.index].stackOffset);
  }
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

// the listing releases spcurrentPath through vtable slot 0 with edx = 1 (deleting destructor), count at +8
class BSPathingSolution {
public:
  virtual ~BSPathingSolution();
  volatile long refCount;
  char pad[0x4c];
  NiPoint3 destination;
};
template <class T> class SmartPtr {
public:
  T *pPtr;
  SmartPtr() : pPtr(0) {}
  ~SmartPtr() {
    T *p = pPtr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  SmartPtr &operator=(const SmartPtr &o) {
    T *old = pPtr;
    T *p = o.pPtr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pPtr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
};

class IMovementQuery {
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
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual const NiPoint3 *GetTarget();
};
class MovementControllerNPC {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual IMovementQuery *GetInterface(const BSFixedString &arName);
};
extern const BSFixedString DAT_1465948e0;

extern Setting DAT_143723220;
extern Setting DAT_143723268;
extern Setting DAT_143723238;
extern float DAT_1437231f8;
extern float DAT_1437231c8;
extern float DAT_1437232b8;
extern float DAT_143723210;
extern float DAT_1437231e0;
extern float DAT_143723288;
extern float DAT_1437232a0;
extern const float DAT_142d79a04;
extern float DAT_145ad8d58, DAT_145ac7a08;
extern const NiPoint3 DAT_1438487c0;
extern const int DAT_1437ced40[2];

class CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatPath> spPath;
  SmartPtr<BSPathingSolution> spInterruptedPath;
};
class CombatBehaviorEvadeThreat : public CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatAimController> spAimController;
  void Enter();
};

static inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline NiPoint3 MovementDelta(const NiPoint3 &goal, const NiPoint3 &start) {
  NiPoint3 delta;
  delta.y = goal.y - start.y;
  delta.x = goal.x - start.x;
  delta.z = goal.z - start.z;
  return delta;
}

// src: PC_PDB_2019 0x1410e0b20
void CombatBehaviorEvadeThreat::Enter() {
  CombatBehaviorContextAvoidThreat *context = DAT_146a8c8f0->GetContext();
  if (context->spThreat) {
    float fThreatScore = DAT_146a8c8f0->pController->pCombatController->pCombatState->fThreatValue;
    CombatController *state = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, ActorHandleCopy(state->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (FUN_140daf800(attacker)) {
      SmartPtr<BSPathingSolution> spcurrentPath;
      FUN_140dae8e0(attacker, &spcurrentPath);
      IMovementQuery *query =
          FUN_140dadbf0(attacker).pPtr->GetInterface(DAT_1465948e0);
      if (query) {
        const NiPoint3 *target = query->GetTarget();
        if (target) {
          float fDistance = DAT_1437231f8;
          if (CombatUtilities::CalculateDistanceSquared(attacker, spcurrentPath->destination) >
              fDistance * fDistance) {
            NiPoint3 threatHeading;
            context->spThreat->GetThreatHeading(threatHeading);
            NiPoint3 movementVector = MovementDelta(*target, attacker->data.Location);
            float fLength = movementVector.Length();
            if (fLength > 1e-06f) {
              float fRecip = 1.0f / fLength;
              movementVector = movementVector * fRecip;
            } else {
              movementVector.x = 0.0f;
              movementVector.y = 0.0f;
              movementVector.z = 0.0f;
            }
            float fDot = threatHeading.Dot(movementVector);
            if (fabsf(fDot) > cosf(DAT_143723268.Float() * DAT_145ad8d58)) {
              bool bTowards = fDot > 0.0f;
              CombatThreat *threat = context->spThreat;
              if ((threat->flags & 1) || threat->fStartTime - DAT_145ac7a08 > DAT_1437231c8 ||
                  threat->fEndTime - DAT_145ac7a08 < 0.0f ||
                  !threat->CheckCollision(attacker, attacker->data.Location, 0.0f, DAT_1437231c8)) {
                int iSide = Cross(threatHeading, DAT_1438487c0).Dot(attacker->data.Location - context->spThreat->location) > 0.0f;
                int iBest = 2;
                NiPoint3 leftMovementVector;
                BSUtilities::RotateVector(movementVector, -(DAT_143723268.Float() * DAT_145ad8d58), leftMovementVector, 2);
                NiPoint3 rightMovementVector;
                BSUtilities::RotateVector(movementVector, DAT_143723268.Float() * DAT_145ad8d58, rightMovementVector, 2);
                const NiPoint3 &location = attacker->data.Location;
                NiPoint3 evadeLocationArray[2] = {DAT_143723220.Float() * leftMovementVector + location,
                                                  DAT_143723220.Float() * rightMovementVector + location};
                float fminDistanceArray[2] = {DAT_143723238.Float() * DAT_143723220.Float(),
                                              DAT_143723238.Float() * DAT_143723220.Float()};
                CombatAnimation evadeAnimationArray[2] = {
                    CombatAnimation(attacker, CombatAnimation::ANIM_EVADE, 0),
                    CombatAnimation(attacker, CombatAnimation::ANIM_EVADE, 1)};
                bool bCrippled = FUN_140df76c0(attacker) != 0;
                float fBestScore = 3.402823466e+38f;
                for (unsigned i = 0; i < 2; ++i) {
                  int iIndex = !i ? iSide : DAT_1437ced40[iSide];
                  float fevadeAnimationTime = 0.0f;
                  if (!bTowards && !bCrippled) {
                    CombatAnimation &anim = evadeAnimationArray[iIndex];
                    if (anim.FindAnimation() &&
                        anim.GetLocationForDistance(DAT_1437232b8, fevadeAnimationTime, evadeLocationArray[iIndex]))
                      fminDistanceArray[iIndex] = -1.0f;
                  }
                  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
                  float fMinDistance = fminDistanceArray[iIndex];
                  if (controller->CheckStraightPath(
                          evadeLocationArray[iIndex], fMinDistance, -1.0f, 0) &&
                      !context->spThreat->CheckCollision(attacker, evadeLocationArray[iIndex], 0.0f, DAT_143723210)) {
                    NiPoint3 vec = evadeLocationArray[iIndex] - attacker->data.Location;
                    float fTime;
                    if (fMinDistance < 0.0f)
                      fTime = fevadeAnimationTime;
                    else
                      fTime = vec.Length() /
                              CombatPath::CalculateSpeed(attacker, CombatPath::SPEED_5,
                                                         iIndex == 1 ? CombatPath::DIRECTION_2 : CombatPath::DIRECTION_3);
                    CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> movingActorCapsule;
                    CombatMathUtilities::CreateMovingCapsule(attacker, vec, movingActorCapsule);
                    float fScore = DAT_1458d3478->CalculateThreatScore(
                        attacker, movingActorCapsule, 0.0f, fTime,
                        (context->spThreat->flags & 1) ? context->spThreat : NiPointer<CombatThreat>(0));
                    if (fScore < fBestScore && fScore <= DAT_1437231e0 * fThreatScore) {
                      fBestScore = fScore;
                      iBest = iIndex;
                      if (fScore <= 0.0f)
                        break;
                    }
                  }
                }
                if (iBest < 2) {
                  if (fminDistanceArray[iBest] >= 0.0f) {
                    FUN_140863fb0(&spPath,
                                  reinterpret_cast<CombatTargetLocation *>(CombatPathUtilities::CreateStraightPath(
                                      attacker, evadeLocationArray[iBest], DAT_142d79a04, 5)));
                    spPath->SetSpeeds(DAT_143723288, DAT_1437232a0);
                    spPath->SetSpeed(CombatPath::GetNormalizedSpeed(CombatPath::SPEED_5));
                    spPath->Start();
                  } else if (evadeAnimationArray[iBest].Execute()) {
                    FUN_140863fb0(&spPath,
                                  reinterpret_cast<CombatTargetLocation *>(CombatPathUtilities::CreateAnimatedPath(
                                      attacker, evadeLocationArray[iBest], 0)));
                  }
                  if (spPath) {
                    FUN_140863df0(&spAimController, new CombatAimController(DAT_146a8c8f0->pController->pCombatController,
                                                              CombatAimController::PRIORITY_1));
                    spAimController->SetAim(context->spThreat->location);
                    spInterruptedPath = spcurrentPath;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
