// src/f4staging/f4blk_1408b0000_f_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"

// @f4 0x1408bfe00
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408bfe00 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the handle and the output pointer by reference.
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
extern SettingT<GameSettingCollection> DAT_143720160;
// GetRadius and IsInCombatWithActor both take the actor as their first argument.
extern float FUN_140d864d0(const Actor *self);
extern bool FUN_140dff960(const Actor *self, Actor *apActor);

struct CombatPosition {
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
    return PositionIterator(it.pCurrent, it.pLimit);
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

extern unsigned DAT_145a5cfb8;
namespace CombatMathUtilities {
class Capsule {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 origin, direction;
  float lengthSquared, radius;
  Capsule()
      : type(0), category(static_cast<unsigned char>(DAT_145a5cfb8)), flags(0),
        lengthSquared(0), radius(0) {
    origin = NiPoint3::ZERO;
    direction = NiPoint3::ZERO;
  }
};
void CreateCapsule(Actor *, const NiPoint3 &, Capsule &, float);
} // namespace CombatMathUtilities
// CheckIntersection receives the two capsules by reference.
extern bool FUN_1408c53a0(const CombatMathUtilities::Capsule &,
                          const CombatMathUtilities::Capsule &);
class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
  PositionTable Map;
  mutable BSReadWriteLock Lock;

protected:
  bool CreateLOF(Actor *, const NiPoint3 &,
                 CombatMathUtilities::Capsule &) const;

public:
  bool CheckLOF(Actor *, const NiPoint3 &) const;
};

// src: PC_PDB_2019 0x1408bfe00
bool CombatPositionMap::CheckLOF(Actor *apActor,
                                     const NiPoint3 &arLocation) const {
  bool available = true;
  CombatPosition position;
  float actorRadius = FUN_140d864d0(apActor);
  position.Location = arLocation;
  position.fRadius = actorRadius + DAT_143720160.Float();
  CombatMathUtilities::Capsule actorCapsule, actorLOF;
  CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
  bool hasLOF = CreateLOF(apActor, arLocation, actorLOF);
  BSAutoReadLock guard(Lock);
  PositionIterator it = Map.begin();
  while (available && it != Map.end()) {
    PositionKey positionKey;
    CombatPosition reservedPosition;
    it.Get(positionKey, reservedPosition);
    it.Advance();
    ResolvedActor spreservedActor(positionKey.hActor);
    Actor *other = spreservedActor.actor;
    if (other && other != apActor && !FUN_140dff960(apActor, other)) {
      struct SphereOverlap {
        float distanceSquared;
        float combinedRadius;
      } overlap;
      float dx = reservedPosition.Location.x - position.Location.x;
      float dy = reservedPosition.Location.y - position.Location.y;
      float dz = reservedPosition.Location.z - position.Location.z;
      overlap.distanceSquared = dx * dx + dy * dy + dz * dz;
      overlap.combinedRadius = reservedPosition.fRadius + position.fRadius;
      if (!(overlap.distanceSquared >= overlap.combinedRadius * overlap.combinedRadius))
        available = false;
      else {
        CombatMathUtilities::Capsule reservedActorCapsule;
        CombatMathUtilities::CreateCapsule(other, reservedPosition.Location, reservedActorCapsule, 0.0f);
        if (hasLOF && FUN_1408c53a0(actorLOF, reservedActorCapsule))
          available = false;
        else {
          CombatMathUtilities::Capsule reservedActorLOF;
          if (CreateLOF(other, reservedPosition.Location, reservedActorLOF) &&
              FUN_1408c53a0(reservedActorLOF, actorCapsule))
            available = false;
        }
      }
    }
  }
  return available;
}
}   // namespace f4m_1408bfe00
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
