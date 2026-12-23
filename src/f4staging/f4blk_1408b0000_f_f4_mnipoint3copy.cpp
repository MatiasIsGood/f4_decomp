// src/f4staging/f4blk_1408b0000_f_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"

// @f4 0x1408bfa20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1408bfa20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Both actor calls pass the receiver first.
extern float FUN_140d864d0(const Actor *);
extern bool FUN_140dff960(const Actor *, Actor *);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const ActorHandle DAT_1438cce04;
extern float DAT_143720168;

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    BSHandleRefObject *object = entry.spPointer;
    spSmartPointerOut = static_cast<Actor *>(object);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class CombatActorPtr {
public:
  explicit CombatActorPtr(ActorHandle hActor) {
    FUN_140023740(hActor, spHeld);
    pActor = spHeld;
  }
  Actor *Get() const { return pActor; }

private:
  NiPointer<Actor> spHeld;
  Actor *pActor;
};

struct CombatPosition {
  NiPoint3 location;
  float radius;
  void Copy(const CombatPosition &o) {
    location.x = o.location.x;
    location.y = o.location.y;
    location.z = o.location.z;
    radius = o.radius;
  }
};
struct PositionKey {
  ActorHandle actor;
  unsigned position;
  PositionKey() : actor(DAT_1438cce04), position(0) {}
};
struct PositionEntry {
  PositionKey key;
  CombatPosition value;
  PositionEntry *next;
};
struct PositionIterator {
  PositionEntry *current, *limit;
  PositionIterator(PositionEntry *first, PositionEntry *end) : current(first), limit(end) {}
  ~PositionIterator() {}
  bool IsEmpty() const { return current < limit && !current->next; }
  void SkipEmpty() {
    while (IsEmpty())
      ++current;
  }
  void Get(PositionKey &key, CombatPosition &value) const {
    if (current) {
      if (&current->key.actor != &key.actor)
        key.actor = current->key.actor;
      value.Copy(current->value);
    }
  }
  void Advance() {
    do {
      ++current;
    } while (current < limit && !current->next);
  }
  bool operator!=(const PositionIterator &other) const { return current != other.current; }
};
struct PositionTable {
  char allocatorAndPolicy[12];
  unsigned capacity;
  char allocationState[24];
  PositionEntry *entries;
  PositionIterator begin() const {
    PositionIterator it(0, 0);
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.SkipEmpty();
    }
    return it;
  }
  PositionIterator end() const {
    PositionEntry *finish = entries ? entries + capacity : 0;
    return PositionIterator(finish, finish);
  }
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { l.LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
  PositionTable Map;
  mutable BSReadWriteLock Lock;

  __forceinline void ScanPositions(bool &available, PositionEntry *first, PositionEntry *limit,
                                   Actor *queryingActor, const CombatPosition &position) const {
    PositionIterator it(first, limit);
    while (available && it != Map.end()) {
      PositionKey positionKey;
      CombatPosition reservedPosition;
      it.Get(positionKey, reservedPosition);
      it.Advance();
      CombatActorPtr spreservedActor(positionKey.actor);
      Actor *other = spreservedActor.Get();
      if (other && other != queryingActor && !FUN_140dff960(queryingActor, other)) {
        struct SphereOverlap {
          float distanceSquared;
          float combinedRadius;
        } overlap;
        float dx = reservedPosition.location.x - position.location.x;
        float dy = reservedPosition.location.y - position.location.y;
        float dz = reservedPosition.location.z - position.location.z;
        overlap.distanceSquared = dx * dx + dy * dy + dz * dz;
        overlap.combinedRadius = reservedPosition.radius + position.radius;
        if (overlap.distanceSquared < overlap.combinedRadius * overlap.combinedRadius)
          available = false;
      }
    }
  }

public:
  bool CheckPosition(Actor *, const NiPoint3 &) const;
};
// src: PC_PDB_2019 0x1408bfa20
bool CombatPositionMap::CheckPosition(Actor *apActor, const NiPoint3 &arLocation) const {
  bool available = true;
  CombatPosition position;
  float actorRadius = FUN_140d864d0(apActor);
  position.location = arLocation;
  position.radius = actorRadius + DAT_143720168;
  ReadGuard guard(Lock);
  PositionIterator it = Map.begin();
  ScanPositions(available, it.current, it.limit, apActor, position);
  return available;
}
}   // namespace f4m_1408bfa20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
