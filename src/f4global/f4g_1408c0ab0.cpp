#include "Setting.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include <math.h>
#include <xmmintrin.h>

#include "NiPointer.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class ResolvedActor {
public:
  NiPointer<Actor> owner;
  Actor *actor;
  explicit ResolvedActor(ActorHandle handle) {
    FUN_140023740(handle, owner);
    actor = owner;
  }
};

extern const ActorHandle DAT_1438cce04;
class CombatState {
public:
  bool GetTargetLastVisibleLocation(NiPoint3 &arLastVisibleLocation) const;
};
class CombatController {
public:
  unsigned char pad_0000[0x48];
  CombatState *pState; // 0x48
};
struct PlayerCharacterView {
  unsigned char pad_0000[0x720];
  NiPoint3 LOFLocation; // 0x720
};
extern Actor *DAT_1459d6fd0;
extern PlayerCharacterView *DAT_145aa4388;
extern const float DAT_142c4b1a0;
extern float DAT_145a5cef8;
extern float DAT_145a5cefc;
extern float DAT_145a5cf00;
extern float DAT_145a5ced0;
extern float DAT_143756db0;
extern SettingT<GameSettingCollection> DAT_143720160;
extern SettingT<GameSettingCollection> DAT_143720178;
extern float FUN_140d86590(const Actor *self);
extern float FUN_140db6ec0(const Actor *self);
extern float FUN_140d864d0(const Actor *self);
extern bool FUN_140dff960(const Actor *self, Actor *apActor);

struct CombatPosition {
  void SetActorRadius(Actor *actor) {
    float radius = FUN_140d864d0(actor);
    fRadius = radius + DAT_143720160.Float();
  }
  float Radius() const { return fRadius; }
  NiPoint3 Location;
  float fRadius;
  void Copy(const CombatPosition &arOther) {
    Location.x = arOther.Location.x;
    Location.y = arOther.Location.y;
    Location.z = arOther.Location.z;
    fRadius = arOther.fRadius;
  }
};
struct PositionKey {
  ActorHandle hActor;
  unsigned int ePosition;
  PositionKey() : hActor(DAT_1438cce04), ePosition(0) {}
  PositionKey &operator=(const PositionKey &other) {
    if (&other != this)
      hActor = other.hActor;
    ePosition = other.ePosition;
    return *this;
  }
};
struct PositionEntry {
  PositionKey key;
  CombatPosition value;
  PositionEntry *pNext;
};
struct PositionIterator {
  PositionEntry *pCurrent, *pLimit;
  PositionIterator(PositionEntry *apFirst, PositionEntry *apEnd) : pCurrent(apFirst), pLimit(apEnd) {}
  ~PositionIterator() {}
  bool IsEmpty() const { return pCurrent < pLimit && !pCurrent->pNext; }
  void SkipEmpty() {
    while (IsEmpty())
      ++pCurrent;
  }
  void Get(PositionKey &arKey, CombatPosition &arValue) const {
    if (pCurrent) {
      arKey = pCurrent->key;
      arValue.Copy(pCurrent->value);
    }
  }
  void Advance() {
    do {
      ++pCurrent;
    } while (pCurrent < pLimit && !pCurrent->pNext);
  }
  bool operator!=(const PositionIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};
struct PositionTable {
  char allocatorAndPolicy[12];
  unsigned int uiCapacity;
  char allocationState[24];
  PositionEntry *pEntries;
  PositionIterator begin() const {
    PositionIterator it(0, 0);
    if (pEntries) {
      it.pCurrent = pEntries;
      it.pLimit = pEntries + uiCapacity;
      it.SkipEmpty();
    }
    return it;
  }
  PositionIterator end() const {
    PositionEntry *pFinish = pEntries ? pEntries + uiCapacity : 0;
    return PositionIterator(pFinish, pFinish);
  }
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &arLock);
  ~BSAutoReadLock();
};
inline BSAutoReadLock::BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) {
  arLock.LockForRead();
}
inline BSAutoReadLock::~BSAutoReadLock() {
  if (pLock)
    pLock->UnlockRead();
}

static inline void Subtract(NiPoint3A &arResult, const NiPoint3A &arA, const NiPoint3 &arB) {
  __declspec(align(16)) NiPoint3A b;
  static_cast<NiPoint3 &>(b) = arB;
  _mm_store_ps(&arResult.x, _mm_sub_ps(_mm_load_ps(&arA.x), _mm_load_ps(&b.x)));
}
static inline float Dot2(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y;
}
static inline float CrossXYDot(const NiPoint3 &a, const NiPoint3 &b, const NiPoint3 &v) {
  NiPoint3 c = a.Cross(b);
  return c.x * v.x + c.y * v.y;
}
static inline float NormalizeAngle(float afAngle) {
  float fAngle = fmodf(afAngle, DAT_145a5cefc);
  if (fAngle < 0.0f)
    fAngle += DAT_145a5cefc;
  return fAngle;
}
static inline bool IsVertical(const NiPoint3 &v) {
  return v.x == 0.0f && v.y == 0.0f;
}
static inline float VectorAngle(const NiPoint3 &arVector, float afDefault) {
  if (IsVertical(arVector))
    return afDefault;
  return arVector.GetZAngleFromVector();
}
static inline float AngleDifference(float afAngle, float afBase, float &arfSign) {
  float fDiff = afAngle - afBase;
  arfSign = 0.0f;
  if (fDiff != 0.0f) {
    arfSign = 1.0f;
    if (fDiff < 0.0f) {
      if (fDiff > -3.1415927f) {
        fDiff = -fDiff;
        arfSign = -1.0f;
      } else
        fDiff += DAT_143756db0;
    } else if (fDiff > 3.1415927f) {
      arfSign = -1.0f;
      fDiff = DAT_143756db0 - fDiff;
    }
  }
  return fabsf(fDiff);
}

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
public:
  PositionTable Map;
  mutable BSReadWriteLock Lock;
  void CalculateUnreservedArc(Actor *apActor, const NiPoint3 &arTargetLocation, float afDistance,
                              float &arfLeftAngle, float &arfRightAngle) const;
};

// src: PC_PDB_2019 0x1408c0ab0
void CombatPositionMap::CalculateUnreservedArc(Actor *apActor, const NiPoint3 &arTargetLocation, float afDistance,
                                               float &arfLeftAngle, float &arfRightAngle) const {
  float fMaxAngle = DAT_145a5cef8;
  arfRightAngle = fMaxAngle;
  arfLeftAngle = fMaxAngle;
  __declspec(align(16)) NiPoint3A actorTargetVecA;
  Subtract(actorTargetVecA, apActor->data.Location, arTargetLocation);
  NiPoint3 actorTargetVec(actorTargetVecA.x, actorTargetVecA.y, actorTargetVecA.z);
  float fActorAngle;
  if (IsVertical(actorTargetVec))
    fActorAngle = NormalizeAngle(FUN_140db6ec0(apActor) - DAT_145a5cf00);
  else
    fActorAngle = actorTargetVec.GetZAngleFromVector();
  actorTargetVec.Unitize();
  CombatPosition position;
  position.SetActorRadius(apActor);
  float fInvDistance = 1.0f / afDistance;
  float fInnerDistance = afDistance - position.Radius();
  float fOuterDistance = position.Radius() + afDistance;
  float fRadiusAngle = position.Radius() * fInvDistance + DAT_143720178.Float() * DAT_145a5ced0;
  float fWidthAngle =
      FUN_140d86590(apActor) * DAT_142c4b1a0 * fInvDistance + DAT_143720178.Float() * DAT_145a5ced0;
  BSAutoReadLock lock(Lock);
  PositionIterator it = Map.begin();
  Actor *pActor = apActor;
  while (it != Map.end()) {
    PositionKey positionKey;
    CombatPosition reservedPosition;
    it.Get(positionKey, reservedPosition);
    it.Advance();
    ResolvedActor spreservedActor(positionKey.hActor);
    Actor *pReservedActor = spreservedActor.actor;
    if (pReservedActor) {
      if (pReservedActor != pActor && !FUN_140dff960(pActor, pReservedActor)) {
        NiPoint3 reservedPositionTargetVec = reservedPosition.Location - arTargetLocation;
        float fDistanceSq = reservedPositionTargetVec.SqrXYLength();
        if (Dot2(reservedPositionTargetVec, actorTargetVec) > 0.0f) {
          float fReach = reservedPosition.fRadius + fOuterDistance;
          if (fDistanceSq < fReach * fReach) {
            NiPoint3 side = actorTargetVec.UnitCross(NiPoint3::UNIT_Z);
            __declspec(align(16)) NiPoint3A actorVec;
            Subtract(actorVec, pActor->data.Location, reservedPosition.Location);
            bool bRight = Dot2(actorVec, side) > 0.0f;
            float fSign = bRight ? 1.0f : -1.0f;
            float fReservedDistance = sqrtf(fDistanceSq);
            float fAngle = reservedPositionTargetVec.GetZAngleFromVector() +
                           reservedPosition.fRadius / fReservedDistance * fSign;
            float fPad =
                fReservedDistance < fInnerDistance - reservedPosition.fRadius ? fWidthAngle : fRadiusAngle;
            float fUnused;
            float fArc = AngleDifference(fAngle, fActorAngle, fUnused) - fPad;
            if (bRight) {
              if (fArc < arfRightAngle)
                arfRightAngle = fArc;
            } else if (fArc < arfLeftAngle)
              arfLeftAngle = fArc;
          }
        }
        NiPoint3 reservedLOFLocation;
        bool bHasLOF;
        if (pReservedActor == DAT_1459d6fd0 && static_cast<int>(pReservedActor->nWeaponState) >= 3) {
          reservedLOFLocation = DAT_145aa4388->LOFLocation;
          bHasLOF = true;
        } else
          bHasLOF = pReservedActor->pCombatController &&
                    pReservedActor->pCombatController->pState->GetTargetLastVisibleLocation(reservedLOFLocation);
        if (bHasLOF) {
          float fHalfWidth = FUN_140d86590(pReservedActor) * DAT_142c4b1a0;
          NiPoint3 lofTargetVec = reservedLOFLocation - arTargetLocation;
          float fInner = fInnerDistance - fHalfWidth;
          fInner *= fInner;
          if (fDistanceSq > fInner || lofTargetVec.Dot(lofTargetVec) > fInner) {
            NiPoint3 lofVec = reservedLOFLocation - reservedPosition.Location;
            float fLengthSq = lofVec.SqrXYLength();
            float fInvLengthSq = 1.0f / fLengthSq;
            NiPoint3 toTarget = -reservedPositionTargetVec;
            float fDot = Dot2(toTarget, lofVec);
            float fSegmentDistanceSq;
            if (fDot < 0.0f)
              fSegmentDistanceSq = (reservedPosition.Location - arTargetLocation).SqrXYLength();
            else if (fDot > fLengthSq)
              fSegmentDistanceSq = lofTargetVec.SqrXYLength();
            else
              fSegmentDistanceSq = reservedPositionTargetVec.SqrXYLength() - fDot * fDot * fInvLengthSq;
            float fReach = fHalfWidth + fOuterDistance;
            if (fSegmentDistanceSq < fReach * fReach) {
              NiPoint3 side = lofVec.UnitCross(NiPoint3::UNIT_Z);
              __declspec(align(16)) NiPoint3A actorVec;
              Subtract(actorVec, pActor->data.Location, reservedPosition.Location);
              bool bSide = Dot2(actorVec, side) > 0.0f;
              float fSign = bSide ? 1.0f : -1.0f;
              NiPoint3 offset;
              offset.x = side.x * fHalfWidth * fSign;
              offset.y = side.y * fHalfWidth * fSign;
              offset.z = side.z * fHalfWidth * fSign;
              NiPoint3 lofStart = reservedPosition.Location + offset;
              NiPoint3 startTargetVec = arTargetLocation - lofStart;
              bool bTargetSide = CrossXYDot(reservedPositionTargetVec, NiPoint3::UNIT_Z, lofVec) > 0.0f;
              bool bFar = bTargetSide == bSide;
              float fCircle = bFar ? fOuterDistance : fInnerDistance;
              float fB = Dot2(startTargetVec, lofVec);
              float fC = startTargetVec.SqrXYLength();
              float fDisc = (fB * fB * fInvLengthSq - fC + fCircle * fCircle) * fInvLengthSq;
              if (!(fDisc > 0.0f))
                fDisc = 0.0f;
              float fRoot = sqrtf(fDisc);
              fB *= fInvLengthSq;
              bool bToward = actorTargetVec.x * lofVec.x + actorTargetVec.y * lofVec.y > 0.0f;
              bool bLeft = bToward != bSide;
              if (bToward)
                fB += fRoot;
              else
                fB -= fRoot;
              NiPoint3 lofIntersectionVec = lofVec * fB;
              lofIntersectionVec = lofStart + lofIntersectionVec;
              lofIntersectionVec -= arTargetLocation;
              float fSide;
              float fArc = AngleDifference(VectorAngle(lofIntersectionVec, fActorAngle), fActorAngle, fSide);
              fArc =
                  (static_cast<int>(bLeft) == static_cast<int>(fSide < 0.0f) ? -1.0f : 1.0f) * fArc - fRadiusAngle;
              if (!bLeft) {
                if (fArc < arfRightAngle)
                  arfRightAngle = fArc;
              } else if (fArc < arfLeftAngle)
                arfLeftAngle = fArc;
            }
          }
        }
      }
    }
  }
}
