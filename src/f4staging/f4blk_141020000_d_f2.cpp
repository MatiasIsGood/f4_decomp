// src/f4staging/f4blk_141020000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x14102dac0
namespace f4m_14102dac0 {
class TESObjectREFR;
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;

extern const NiPoint3 DAT_145c08da0;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation() throw() : pSpace(0) {
    Point.x = DAT_145c08da0.x;
    Point.y = DAT_145c08da0.y;
    Point.z = DAT_145c08da0.z;
  }
  float GetDistanceSquared(const BGSWorldLocation &) const throw();
};
class DoorTeleportData {
public:
  void GetTeleportWorldLocation(BGSWorldLocation &) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  DoorTeleportData *GetTeleport() const throw();
  BGSWorldLocation GetWorldLocation() const throw();
};
class CombatState {
public:
  bool CheckMovement(const BGSWorldLocation &) throw();
};
class CombatController {
public:
  char combatData[0x48];
  CombatState *pCombatState;
};
class TESRace {
public:
  char components[0x1a0];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class Actor : public TESObjectREFR {
public:
  char runtimeData[0x328 - 0x30];
  CombatController *pCombatController;
  char actorData[0x418 - 0x330];
  TESRace *pRace;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern int FUN_140db8920(const Actor *) throw();
class CombatUtilities {
public:
  static bool CanActorExistInSpace(Actor *, const BGSWorldLocation &) throw();
};
struct CombatSearchDoor {
  ObjectHandle hDoor, hLinkedDoor;
  unsigned char ucFailedAttempts;
  bool bInvestigated, bReserved;
};
extern unsigned DAT_1437240b0;
class CombatGroup {
public:
  char groupData[0xf8];
  struct DoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatSearchDoor &operator[](unsigned i) const {
      return static_cast<const CombatSearchDoor *>(data)[i];
    }
  } SearchTeleportDoors;
  TESObjectREFR *FindSearchDoor(Actor *, float) const;
};
// src: PC_PDB_2019 0x14102dac0
TESObjectREFR *CombatGroup::FindSearchDoor(Actor *apMember,
                                           float afMaxDistance) const {
  if (apMember->pRace->TestFlag(20))
    return 0;
  CombatController *controller = apMember->pCombatController;
  BGSWorldLocation memberWorldLoc = apMember->GetWorldLocation();
  float closest = afMaxDistance * afMaxDistance;
  TESObjectREFR *result = 0;
  bool highProcess = FUN_140db8920(apMember) == 0;
  for (unsigned i = 0; i < SearchTeleportDoors.size; ++i) {
    const CombatSearchDoor &door = SearchTeleportDoors[i];
    NiPointer<TESObjectREFR> spdoor;
    RefHandles::GetSmartPointer(door.hDoor, spdoor);
    NiPointer<TESObjectREFR> splinkedDoor;
    RefHandles::GetSmartPointer(door.hLinkedDoor, splinkedDoor);
    bool haveDoors = spdoor.ptr && splinkedDoor.ptr;
    if (!haveDoors)
      continue;
    if (door.ucFailedAttempts <= DAT_1437240b0 && !door.bReserved &&
        !door.bInvestigated) {
      DoorTeleportData *teleport = spdoor->GetTeleport();
      if (teleport) {
        bool canSearch = highProcess;
        if (!canSearch) {
          BGSWorldLocation teleportWorldLoc;
          teleport->GetTeleportWorldLocation(teleportWorldLoc);
          canSearch =
              CombatUtilities::CanActorExistInSpace(apMember, teleportWorldLoc);
        }
        if (canSearch) {
          BGSWorldLocation doorWorldLoc = spdoor->GetWorldLocation();
          bool reachable =
              !controller ||
              controller->pCombatState->CheckMovement(doorWorldLoc);
          if (reachable) {
            float distance = memberWorldLoc.GetDistanceSquared(doorWorldLoc);
            if (distance < closest) {
              result = spdoor.ptr;
              closest = distance;
            } else {
              continue;
            }
          }
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_14102dac0
