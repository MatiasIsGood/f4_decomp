// src/f4staging/f4blk_1405f0000_b_f4_mbsspinlock-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "NiPointer.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1405fb4a0
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405fb4a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

// The copy constructor takes the destination first and returns it in the result register.
extern BSPathingLocation *FUN_142488de0(BSPathingLocation *destination, const BSPathingLocation &source);
// The destructor receives the location whose cell reference must be released.
extern void FUN_1424891c0(BSPathingLocation *location);

// Every conditional return owns a cell and is destroyed after the copy.
struct OwnedLocation : BSPathingLocation {
  OwnedLocation(const OwnedLocation &source) { FUN_142488de0(this, source); }
  ~OwnedLocation() { FUN_1424891c0(this); }
};
static_assert(sizeof(OwnedLocation) == sizeof(BSPathingLocation), "location return buffer");
// The fallback copy takes the destination in the return buffer and returns its address.
extern OwnedLocation FUN_142488de0(const BSPathingLocation &);

class Pathing {
public:
  // Both overloads return a location in the second argument and transfer its cell reference.
  OwnedLocation FUN_140768570(const Actor *);
  OwnedLocation FUN_140768620(const TESObjectREFR *);
};
extern Actor *DAT_145aa4388;
extern Pathing *DAT_1458cd038;
extern TESObjectREFR *FUN_1403f7410(const TESObjectREFR *);
// The actor and the handle return buffer are the first two arguments.
extern ActorHandle *FUN_140d89690(Actor *, ActorHandle *);

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);

template <class T, template <class> class RefCount> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  BSTSmartPointer(T *ptr) : pPtr(ptr) {
    if (ptr)
      ptr->IncRef();
  }
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount> &other) : pPtr(other.pPtr) {
    if (pPtr)
      pPtr->IncRef();
  }
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRef();
  }
  BSTSmartPointer &operator=(T *ptr) {
    T *old = pPtr;
    if (ptr != old) {
      if (ptr)
        ptr->IncRef();
      pPtr = ptr;
      if (old)
        old->DecRef();
    }
    return *this;
  }
};

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
  // The first virtual slot deletes the object when the last reference drops.
  virtual void *Destroy(unsigned deallocate);
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      Destroy(1);
  }
};
struct ActorLockData {
  const class TESActorBase *pActorBase;
  class TESKey *pKey1;
  class TESKey *pKey2;
  class TESKey **pOtherKeysA;
  unsigned char cOtherKeyCount;
  bool bHasLockPick, bIsAlarmed, bIsGuard;
};
class PathingLockData : public BSPathingLockData {
public:
  ActorHandle hActor;
  ActorLockData LockData;
  bool bRespectMinUse;
  PathingLockData(const unsigned *, bool);
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};

class BSActorPathingMessageQueue;
extern void *FUN_14000da30(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessage;
// The first word selects inline storage before the array count is constructed.
struct MessageAllocator : BSTSmallArrayHeapAllocator<24> {
  MessageAllocator() {
    const unsigned inlineFlag = 0x80000000u;
    memcpy(ExtendedBuffer, &inlineFlag, sizeof(inlineFlag));
  }
};
struct MessageQueueRefCount : BSIntrusiveRefCounted {
  MessageQueueRefCount() { uiRefCount = 0; }
};
class BSActorPathingMessageQueue : public MessageQueueRefCount {
public:
  BSTArray<BSActorPathingMessage, MessageAllocator> MessagesA;
  BSSpinLock MessagesALock;
  BSActorPathingMessageQueue() {}
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      FUN_14000da30(this, 1);
  }
};
struct BSPathingStart {
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char client = Location.uiClientData;
    FUN_1424891f0(&Location, loc);
    Location.uiClientData = client;
  }
  BSPathingLocation Location;
  float Tangent;
};
struct BSPathingGoal {
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char client = Location.uiClientData;
    FUN_1424891f0(&Location, loc);
    Location.uiClientData = client;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  // The first virtual slot deletes the object when the last reference drops.
  virtual void *Destroy(unsigned deallocate);
  BSPathingStart Start;
  BSPathingGoal Goal;
  unsigned char RestrictionsAndSearchParameters[0x28];
  unsigned char ActorAttributeValues[0x18];
  unsigned uiData;
  unsigned char remainingRequestState[0x140 - 0xdc];
  void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &);
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      Destroy(1);
  }
};
class QuestPathingRequest : public BSPathingRequest {
public:
  unsigned char TelPath[0x50];
  QuestPathingRequest();
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
  void SetStraightLinePath(bool);
  void SetFallbackStartAndEnd(BSPathingLocation &, BSPathingLocation &);
};

// Resolving a quest target takes a handle by value and passes a separate copy to the lookup.
struct TargetHandle : RefHandle {
  TargetHandle(const RefHandle &other) { iBits = other.iBits; }
  TargetHandle(const TargetHandle &other) { iBits = other.iBits; }
};
class TESQuestTarget {
public:
  struct REF_DATA {
    unsigned char _TeleportPath[0x50];
    RefHandle hReference;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;
    RefHandle GetReference(bool) const;
  };
};
class BSPathManager;
extern BSPathManager DAT_1458cd0a8;
extern unsigned DAT_1458cd0c8;
extern BSPathManager *FUN_1424a4830(BSPathManager *);
// The path manager registers a cleanup callback after initialization.
extern void DAT_142b51850();

class BSPathManager {
public:
  void *pImpl;
  unsigned char timers[17];
  bool bForceImmediate;
  static BSPathManager &Instance() {
    if (!(DAT_1458cd0c8 & 1)) {
      DAT_1458cd0c8 |= 1;
      FUN_1424a4830(&DAT_1458cd0a8);
      atexit(DAT_142b51850);
    }
    return DAT_1458cd0a8;
  }
  bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> &,
                 bool);
};
static_assert(sizeof(PathingLockData) == 0x48, "pathing lock data");
static_assert(sizeof(BSActorPathingMessageQueue) == 0x38, "message queue");
static_assert(sizeof(QuestPathingRequest) == 0x190, "quest pathing request");

static inline void ResolveTarget(TargetHandle handle, NiPointer<TESObjectREFR> &target) {
  const RefHandle copy = handle;
  FUN_14000ac90(copy, target);
}

// src: PC_PDB_2019 0x1405fb4a0
void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA *apRefData, bool abIgnoreLocks,
                               bool abUseStraightLinePath) {
  if (!apRefData || apRefData->spPathMessageQueue.pPtr)
    return;

  OwnedLocation playerLoc = DAT_1458cd038->FUN_140768570(DAT_145aa4388);
  const TESObjectREFR *marker = FUN_1403f7410(DAT_145aa4388);
  OwnedLocation playerMarkerRefLoc =
      marker ? DAT_1458cd038->FUN_140768620(marker) : FUN_142488de0(playerLoc);

  TargetHandle handle(apRefData->GetReference(true));
  NiPointer<TESObjectREFR> sptargetRef;
  ResolveTarget(handle, sptargetRef);
  Actor *targetActor = sptargetRef->cFormType == 0x41 ? static_cast<Actor *>(&*sptargetRef) : 0;
  OwnedLocation targetLoc = targetActor ? DAT_1458cd038->FUN_140768570(targetActor)
                                        : DAT_1458cd038->FUN_140768620(sptargetRef);
  marker = FUN_1403f7410(sptargetRef);
  OwnedLocation targetMarkerRefLoc =
      marker ? DAT_1458cd038->FUN_140768620(marker) : FUN_142488de0(targetLoc);

  ActorHandle playerHandle;
  BSTSmartPointer<PathingLockData, BSTSmartPointerIntrusiveRefCount> lockData =
      new PathingLockData(&FUN_140d89690(DAT_145aa4388, &playerHandle)->iBits, true);
  apRefData->spPathMessageQueue = new BSActorPathingMessageQueue;
  BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> request =
      new QuestPathingRequest();
  request->SetActorLockData(lockData);
  unsigned &flags = request->uiData;
  flags &= ~12u;
  flags |= abIgnoreLocks ? 4 : 12;
  request->SetStraightLinePath(abUseStraightLinePath);
  request->Start.SetLocation(playerLoc);
  request->Goal.SetLocation(targetLoc);
  request->SetFallbackStartAndEnd(playerMarkerRefLoc, targetMarkerRefLoc);
  BSPathManager::Instance().BuildPath(request, apRefData->spPathMessageQueue, true);
}
}   // namespace f4m_1405fb4a0
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
