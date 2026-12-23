// src/f4staging/f4blk_1410e0000_1_f5_mbsuntypedpointerhandle-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "Setting.h"
#include <math.h>

// @f4 0x1410e1810
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410e1810 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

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

extern bool FUN_140daf800(Actor const *self);
extern bool FUN_140dae8e0(Actor const *self, void *aspRetPathingSolution);
extern void FUN_140daeda0(Actor *self, float afDeceleration);
extern float FUN_140d86590(Actor const *self);
extern unsigned char FUN_140df76c0(Actor const *self);

namespace BSRandom {
unsigned int UnsignedInt();
}

template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T f) : Flags(f) {}
};

class CombatObjectBase {
public:
  static unsigned int GenerateClassType(const char *apClassName);
};

class CombatObject : public NiRefObject {
public:
  virtual unsigned int GetClassType() const;
};

class CombatThreat : public CombatObject {
public:
  unsigned pad10;
  ObjectRefHandle hRef;
  NiPoint3 location;
  char pad24[0x0c];
  float fRadius;
  char pad34[0x14];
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
  float CalculateThreatScore(Actor *apActor, const NiPoint3 &arLocation, float afStartTime,
                             float afEndTime, const CombatThreat *apIgnoreThreat) const;
  float CalculateThreatScore(Actor *apActor, const CombatMathUtilities::Shape &arShape, float afStartTime,
                             float afEndTime, const CombatThreat *apIgnoreThreat) const;
};
extern CombatThreatMap *DAT_1458d3478;

class ActionInput {
public:
  struct Data {
    int i;
    Data(int v) : i(v) {}
  };
};

class CombatAnimation {
public:
  enum ANIM { ANIM_DODGE = 0x1f };
  CombatAnimation(Actor *apActor, ANIM aeAnim, ActionInput::Data aData);
  ~CombatAnimation();
  bool FindAnimation();
  bool Execute();
  bool GetLocationForDistance(float afDistance, float &arfTime, NiPoint3 &arLocation);
  char data[0x88];
};

class CombatPath : public NiRefObject {
public:
  enum SPEED { SPEED_5 = 5 };
  enum DIRECTION { DIRECTION_1 = 1, DIRECTION_2 = 2, DIRECTION_3 = 3 };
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
  static float CalculateSpeed(Actor *apActor, SPEED aeSpeed, DIRECTION aeDirection);
};

class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *apActor, const NiPoint3 &arDestination, float afRadius,
                                        CombatFlagsT<__int64> aParameters);
  static CombatPath *CreateAnimatedPath(Actor *apActor, const NiPoint3 &arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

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
  bool ChooseBestMovementDirection(const NiPoint3 &arDir1, const NiPoint3 &arDir2, float afWeight) const;
  void AddCombatObject(CombatObject *apObject);
};

class CombatAimController : public CombatObject {
public:
  enum PRIORITY { PRIORITY_1 = 1 };
  CombatAimController(CombatController *apController, PRIORITY aePriority);
  void SetAim(const NiPoint3 &arAimLocation);
  static void *operator new(size_t s) { return MemoryManager::Instance().Allocate(s, 0, false); }
  char data[0x40 - sizeof(CombatObject)];
};

class CombatViewController : public CombatObject {
public:
  enum PRIORITY { PRIORITY_4 = 4 };
  char viewState[0x20];
};

class CombatViewControllerGlance : public CombatViewController {
public:
  ObjectRefHandle hRef;
  AITimer Timer;
  static void *operator new(size_t s) { return MemoryManager::Instance().Allocate(s, 0, false); }
};
extern CombatViewControllerGlance *FUN_1409bc4a0(void *, CombatController *,
                                                 CombatViewController::PRIORITY, const ObjectRefHandle &,
                                                 float, float);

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

class BSPathingSolution {
public:
  virtual ~BSPathingSolution();
  volatile long refCount;
};
template <class T> class SmartPtr {
public:
  T *pPtr;
  SmartPtr() : pPtr(0) {}
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
    return apObject;
  }
  static void Release(T *apObject) {
    if (apObject && !_InterlockedDecrement(&apObject->refCount))
      delete apObject;
  }
  ~SmartPtr() { Release(pPtr); }
  SmartPtr &operator=(const SmartPtr &o) {
    T *old = pPtr;
    if (o.pPtr != old) {
      pPtr = Acquire(o.pPtr);
      Release(old);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
};

extern float DAT_143723090;
extern float DAT_1437230a8;
extern float DAT_1437230c0;
extern float DAT_1437230d8;
extern float DAT_1437230f0;
extern Setting DAT_143723100;
extern float DAT_143723120;
extern float DAT_143723138;
extern float DAT_143723150;
extern float DAT_143723180;
extern const float DAT_142d79a04;
extern const float DAT_142c48d68;
extern float DAT_145ac7a08;
extern unsigned int DAT_145ad87a8, DAT_145ad87ac;
extern unsigned int DAT_145ad87b0, DAT_145ad87b4;

static const int DAT_1437ced48[2] = {1, 0};
static const CombatPath::DIRECTION DAT_1437ced50[3] = {
    CombatPath::DIRECTION_3, CombatPath::DIRECTION_2, CombatPath::DIRECTION_1};

static inline unsigned int GetCombatThreatLOFType() {
  if (!(DAT_145ad87b4 & 1)) {
    DAT_145ad87b4 |= 1;
    DAT_145ad87b0 = CombatObjectBase::GenerateClassType("CombatThreatLOF");
  }
  return DAT_145ad87b0;
}

static inline unsigned int GetCombatThreatProjectileType() {
  if (!(DAT_145ad87ac & 1)) {
    DAT_145ad87ac |= 1;
    DAT_145ad87a8 = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
  }
  return DAT_145ad87a8;
}

static inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Q14: thin inline wrappers keep threatHeading < NiPoint3::UNIT_Z < delta in c2's symbol-key table for Cross()
static inline float CalcShapeThreat(const CombatThreatMap *apMap, Actor *apActor,
                                    const CombatMathUtilities::Shape &arShape, float afStart, float afEnd,
                                    const CombatThreat *apIgnore) {
  return apMap->CalculateThreatScore(apActor, arShape, afStart, afEnd, apIgnore);
}
static inline float CalcDodgeSpeed(Actor *apActor, CombatPath::SPEED aeSpeed, CombatPath::DIRECTION aeDir) {
  return CombatPath::CalculateSpeed(apActor, aeSpeed, aeDir);
}
static inline bool CheckDodgeStraightPath(const CombatController *apController, NiPoint3 &arLoc,
                                          float afSpeed, float afMinDist) {
  return apController->CheckStraightPath(arLoc, afSpeed, afMinDist, 0);
}
static inline bool ChooseBestDir(const CombatController *apController, const NiPoint3 &arDir1,
                                 const NiPoint3 &arDir2, float afWeight) {
  return apController->ChooseBestMovementDirection(arDir1, arDir2, afWeight);
}
static inline float CalcPointThreat(const CombatThreatMap *apMap, Actor *apActor, const NiPoint3 &arLoc,
                                    float afStart, float afEnd, const CombatThreat *apIgnore) {
  return apMap->CalculateThreatScore(apActor, arLoc, afStart, afEnd, apIgnore);
}
static inline bool CheckThreatCollision(const CombatThreat *apThreat, Actor *apActor, const NiPoint3 &arLoc,
                                        float afStart, float afEnd) {
  return apThreat->CheckCollision(apActor, arLoc, afStart, afEnd);
}

// Q14: reading Z via const reference and evaluating Y, Z, X keeps location.x/y as lhs on X/Y,
// scaled.z as lhs on Z, and sets Color priority for xmm7/xmm8/xmm9
static inline float PointZ(const NiPoint3 &arPt) { return arPt.z; }
static inline NiPoint3 AddDodgeOffset(const NiPoint3 &arBase, const NiPoint3 &arDir, float afDist) {
  NiPoint3 kScaled = arDir * afDist;
  float fY = arBase.y + kScaled.y;
  float fZ = arBase.z + PointZ(kScaled);
  float fX = arBase.x + kScaled.x;
  return NiPoint3(fX, fY, fZ);
}

static inline float MaxFloat(float a, float b) { return a > b ? a : b; }

// Q14: local copies keep fStartTime loaded before fTargetTime
static inline void StartTimer(AITimer &arTimer, float afLength) {
  float fStart = DAT_145ac7a08;
  float fTarget = afLength;
  arTimer.fStartTime = fStart;
  arTimer.fTargetTime = fTarget;
}

class CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatPath> spPath;
  SmartPtr<BSPathingSolution> spInterruptedPath;
};

class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatAimController> spAimController;
  AITimer WaitTimer;
  AITimer CheckThreatTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1410e1810
void CombatBehaviorDodgeThreat::Enter() {
  CombatBehaviorContextAvoidThreat *context = DAT_146a8c8f0->GetContext();
  bool bSuccess;
  if (context->spThreat) {
    float fThreatScore = DAT_146a8c8f0->pController->pCombatController->pCombatState->fThreatValue;
    CombatController *state = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, ActorHandleCopy(state->hAttacker)));
    Actor *attacker = spattacker.actor;
    SmartPtr<BSPathingSolution> spcurrentPath;
    if (FUN_140daf800(attacker) &&
        (FUN_140dae8e0(attacker, &spcurrentPath),
         CalcPointThreat(DAT_1458d3478, attacker, attacker->data.Location, 0.0f, DAT_1437230c0, 0) <= 0.0f)) {
      float fStopDecel = DAT_1437230a8;
      FUN_140daeda0(attacker, fStopDecel);
      spInterruptedPath = spcurrentPath;
      bSuccess = true;
    } else {
      const NiPoint3 &location = attacker->data.Location;
      float fCheckTime = spcurrentPath != 0 ? DAT_1437230f0 : DAT_1437230d8;
      CombatThreat *threat = context->spThreat;
      if ((threat->flags & 1) != 0 || threat->fStartTime - DAT_145ac7a08 > fCheckTime ||
          threat->fEndTime - DAT_145ac7a08 < 0.0f ||
          !CheckThreatCollision(threat, attacker, location, 0.0f, fCheckTime)) {
        NiPoint3 threatHeading;
        context->spThreat->GetThreatHeading(threatHeading);
        NiPoint3 leftVector = Cross(threatHeading, NiPoint3::UNIT_Z);
        NiPoint3 delta = location - context->spThreat->location;
        delta.z = 0.0f;
        float fDistSq = delta.SqrXYLength();
        float fHeadingDot = delta.Dot(threatHeading);
        float fProj = fDistSq / fHeadingDot;
        float fSideSq = fProj * fProj - fDistSq;
        float fSideOffset = sqrtf(fSideSq > 0.0f ? fSideSq : 0.0f);
        float fSideSign = Cross(delta, NiPoint3::UNIT_Z).Dot(threatHeading);
        if (fSideSign < 0.0f)
          fSideOffset = -fSideOffset;

        float fActorWidth = FUN_140d86590(attacker);
        float fHalfWidth = fActorWidth * 0.5f;
        int bChooseRight;
        if (fabsf(fSideOffset) <= fHalfWidth)
          bChooseRight = ChooseBestDir(DAT_146a8c8f0->pController->pCombatController, leftVector, -leftVector, 0.5f);
        else
          bChooseRight = fSideOffset < 0.0f;
        int iSide = bChooseRight ? 1 : 0;

        unsigned int uiAnimFlags =
            static_cast<unsigned int>(context->spThreat->GetClassType() == GetCombatThreatLOFType()) << 8;
        float fThreatRadius = context->spThreat->fRadius;
        float fminDistanceArray[3] = {
            MaxFloat(fThreatRadius - fSideOffset + fActorWidth, fHalfWidth),
            MaxFloat(fThreatRadius + fSideOffset + fActorWidth, fHalfWidth),
            DAT_142c48d68};

        NiPoint3 dodgeLocationArray[3] = {
            location - leftVector * (fminDistanceArray[0] + DAT_143723100.Float()),
            AddDodgeOffset(location, leftVector, fminDistanceArray[1] + DAT_143723100.Float()),
            NiPoint3::ZERO};

        CombatAnimation dodgeAnimationArray[3] = {
            CombatAnimation(attacker, CombatAnimation::ANIM_DODGE, uiAnimFlags | 0),
            CombatAnimation(attacker, CombatAnimation::ANIM_DODGE, uiAnimFlags | 1),
            CombatAnimation(attacker, CombatAnimation::ANIM_DODGE, uiAnimFlags | 2)};

        bool bCrippled = FUN_140df76c0(attacker) != 0;
        int iBest = 3;
        float fBestScore = DAT_142c48d68;
        bool bBackFirst = BSRandom::UnsignedInt() < 0x7fffffffu;
        int edodgeDirectionArray[3] = {
            bBackFirst ? 2 : iSide,
            bBackFirst ? iSide : DAT_1437ced48[iSide],
            bBackFirst ? DAT_1437ced48[iSide] : 2};

        for (unsigned int i = 0; i < 3; ++i) {
          int iIndex = edodgeDirectionArray[i];
          float fdodgeAnimationTime = 0.0f;
          if (!bCrippled) {
            CombatAnimation &anim = dodgeAnimationArray[iIndex];
            if (anim.FindAnimation() &&
                anim.GetLocationForDistance(DAT_143723138, fdodgeAnimationTime, dodgeLocationArray[iIndex]))
              fminDistanceArray[iIndex] = -1.0f;
          }
          float fMinDistance = fminDistanceArray[iIndex];
          if (fMinDistance < DAT_142c48d68) {
            CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
            if (CheckDodgeStraightPath(controller, dodgeLocationArray[iIndex], fMinDistance, -1.0f) &&
                !CheckThreatCollision(context->spThreat, attacker, dodgeLocationArray[iIndex], 0.0f, DAT_1437230c0)) {
              NiPoint3 vec = dodgeLocationArray[iIndex] - location;
              float fTime;
              if (fMinDistance < 0.0f)
                fTime = fdodgeAnimationTime;
              else {
                float fMoveDist = vec.Length();
                float fDodgeSpeed = CalcDodgeSpeed(attacker, CombatPath::SPEED_5, DAT_1437ced50[iIndex]);
                fTime = fMoveDist / fDodgeSpeed;
              }
              CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> movingActorCapsule;
              CombatMathUtilities::CreateMovingCapsule(attacker, vec, movingActorCapsule);
              float fScore = CalcShapeThreat(DAT_1458d3478, attacker, movingActorCapsule, 0.0f, fTime,
                                             (context->spThreat->flags & 1) != 0 ? context->spThreat
                                                                                 : NiPointer<CombatThreat>(0));
              if (fScore < fBestScore && fScore <= DAT_143723120 * fThreatScore) {
                if (fTime < DAT_1437230c0)
                  fScore += CalcPointThreat(DAT_1458d3478, attacker, dodgeLocationArray[iIndex], 0.0f, DAT_1437230c0, 0);
                if (fScore < fBestScore && fScore <= DAT_143723120 * fThreatScore) {
                  fBestScore = fScore;
                  iBest = iIndex;
                  if (fScore <= 0.0f)
                    break;
                }
              }
            }
          }
        }

        if (iBest < 3) {
          if (fminDistanceArray[iBest] >= 0.0f) {
            spPath = CombatPathUtilities::CreateStraightPath(attacker, dodgeLocationArray[iBest], DAT_142d79a04, 5);
            float fAccel = DAT_143723090;
            float fDecel = DAT_1437230a8;
            spPath->SetSpeeds(fAccel, fDecel);
            spPath->Start();
          } else if (dodgeAnimationArray[iBest].Execute()) {
            spPath = CombatPathUtilities::CreateAnimatedPath(attacker, dodgeLocationArray[iBest], 0);
          }
          if (spPath) {
            spAimController = new CombatAimController(DAT_146a8c8f0->pController->pCombatController,
                                                      CombatAimController::PRIORITY_1);
            const NiPoint3 &aimTarget = context->spThreat->location;
            spAimController->SetAim(aimTarget);
            if (context->spThreat->GetClassType() == GetCombatThreatProjectileType()) {
              void *mem = CombatViewControllerGlance::operator new(sizeof(CombatViewControllerGlance));
              DAT_146a8c8f0->pController->pCombatController->AddCombatObject(
                  mem ? FUN_1409bc4a0(mem, DAT_146a8c8f0->pController->pCombatController,
                                      CombatViewController::PRIORITY_4,
                                      ObjectRefHandle(context->spThreat->hRef), 0.0f, DAT_143723180)
                      : 0);
            }
            spInterruptedPath = spcurrentPath;
            bSuccess = true;
          } else {
            bSuccess = false;
          }
        } else {
          bSuccess = false;
        }
      } else {
        bSuccess = false;
      }
    }
    float fWaitDuration = DAT_143723150;
    StartTimer(WaitTimer, fWaitDuration);
  } else {
    bSuccess = false;
  }
  if (!bSuccess) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1410e1810
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
