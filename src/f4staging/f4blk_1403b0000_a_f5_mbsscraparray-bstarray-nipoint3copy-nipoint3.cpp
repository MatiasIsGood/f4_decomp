// src/f4staging/f4blk_1403b0000_a_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <new>
#include <stdlib.h>

// @f4 0x1403ba3c0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403ba3c0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class DoorTeleportData;
class TESWorldSpace;
typedef bool (*ReferenceVisitor)(TESObjectREFR *, __int64);

class TESObjectCELL {
public:
  char cellData[0xc0];
  BSSpinLock kSpinLock;

private:
  void CellRefLockEnter();

public:
  static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL *,
                                                     const NiPoint3 &, float,
                                                     const NiPoint3 &, float,
                                                     ReferenceVisitor, __int64);
};
extern float FUN_14040f560(const TESObjectREFR *, const NiPoint3 &);
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *);
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition();
  TESObjectCELL *GetTeleportCell();
};
class TESWorldSpace {
public:
  void EnumReferencesCloseToPoint(const NiPoint3 &, float, const NiPoint3 &,
                                  float, ReferenceVisitor, __int64);
};
struct VisitedCells {
  struct Node {
    Node *next, *prev;
    TESObjectCELL *cell;
  };
  Node *head, *tail;
  unsigned count;
  VisitedCells() {
    count = 0;
    head = 0;
    tail = 0;
  }
  __forceinline void clear() {
    Node *node = head;
    while (node) {
      Node *old = node;
      node = node->next;
      old->cell = 0;
      MemoryManager::Instance().Deallocate(old, false);
    }
    count = 0;
    head = 0;
    tail = 0;
  }
  ~VisitedCells() { clear(); }
  __forceinline void append(TESObjectCELL *cell) {
    Node *node = static_cast<Node *>(
        MemoryManager::Instance().Allocate(sizeof(Node), 0, false));
    node->cell = cell;
    node->next = 0;
    node->prev = tail;
    if (tail)
      tail->next = node;
    else
      head = node;
    ++count;
    tail = node;
  }
};
struct TeleportDoors : BSScrapArrayAllocator, BSTArrayBase {
  ~TeleportDoors() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct BuildTeleportDoorsA {
  const NiPoint3 &origin, &destination;
  float originRadius, destinationRadius;
  float &bestRadius;
  TESWorldSpace *bestWorld;
  NiPoint3 &bestPosition;
  ReferenceVisitor visit;
  __int64 userData;
  bool stopped;
  TeleportDoors &doors;
  VisitedCells &visited;
};
extern int FUN_1403cff60(TESObjectCELL *, BuildTeleportDoorsA &);
extern VisitedCells DAT_1459d6d98;
extern NiPoint3 DAT_1459d6db8;
extern unsigned DAT_1459d6db0;
extern void FUN_142b69460();
extern unsigned DAT_1459d6dd0;
extern TESWorldSpace *DAT_1459d6dc8;
extern float DAT_1436e9dc4;

bool TESObjectCELL::EnumReferencesCloseToPointFromInterior(
    TESObjectCELL *cell, const NiPoint3 &origin, float originRadius,
    const NiPoint3 &destination, float destinationRadius,
    ReferenceVisitor visit, __int64 userData) {
  if (cell)
    cell->CellRefLockEnter();
  if (!(DAT_1459d6db0 & 1)) {
    DAT_1459d6db0 |= 1;
    new (&DAT_1459d6d98) VisitedCells;
    atexit(FUN_142b69460);
  }
  if (!(DAT_1459d6db0 & 2)) {
    DAT_1459d6db0 |= 2;
    new (&DAT_1459d6db8) NiPoint3;
  }
  bool stopped = false;
  if (DAT_1459d6dd0 == 0) {
    DAT_1459d6dc8 = 0;
    DAT_1436e9dc4 = FLT_MAX;
    DAT_1459d6db8 = NiPoint3::ZERO;
  }
  if (cell && visit) {
    ++DAT_1459d6dd0;
    DAT_1459d6d98.append(cell);
    TeleportDoors doors;
    BuildTeleportDoorsA build = {
        origin,        destination,   originRadius,  destinationRadius,
        DAT_1436e9dc4, DAT_1459d6dc8, DAT_1459d6db8, visit,
        userData,      false,         doors,         DAT_1459d6d98};
    FUN_1403cff60(cell, build);
    stopped = build.stopped;
    DAT_1459d6dc8 = build.bestWorld;
    for (unsigned i = 0; i < doors.size && !stopped; ++i) {
      TESObjectREFR *door = static_cast<TESObjectREFR **>(doors.data)[i];
      if (!door)
        continue;
      door->IncRefCount();
      float remaining = FLT_MAX;
      if (originRadius != FLT_MAX) {
        float distance = originRadius - FUN_14040f560(door, origin);
        if (distance < remaining)
          remaining = distance;
      }
      if (destinationRadius != FLT_MAX && destinationRadius != originRadius) {
        float distance = destinationRadius - FUN_14040f560(door, destination);
        if (distance < remaining)
          remaining = distance;
      }
      DoorTeleportData *teleport = FUN_14047fc20(door);
      const NiPoint3 &arrival = teleport->GetTeleportPosition();
      if (!EnumReferencesCloseToPointFromInterior(
              teleport->GetTeleportCell(), arrival, remaining, destination,
              FLT_MAX, visit, userData))
        stopped = true;
      door->DecRefCount();
    }
    --DAT_1459d6dd0;
  }
  if (!DAT_1459d6dd0) {
    DAT_1459d6d98.clear();
    if (!stopped && DAT_1459d6dc8) {
      DAT_1459d6dc8->EnumReferencesCloseToPoint(
          DAT_1459d6db8, DAT_1436e9dc4, destination, FLT_MAX, visit, userData);
      stopped = true;
    }
  }
  if (cell)
    cell->kSpinLock.Unlock();
  return !stopped;
}
}   // namespace f4m_1403ba3c0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
