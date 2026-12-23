// src/f4staging/f4blk_140f00000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140f09ad0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f09ad0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
    m_pObject = rhs.m_pObject;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }

  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
class Actor;
class DoorTeleportData;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  DoorTeleportData *GetTeleport() const;
  float GetDistanceSqFromPoint(const NiPoint3 &) const;
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iPackFlags;
  } PackData;
  void SetWaiting(bool);
};
class AIProcess;
extern TESPackage *FUN_140e2a710(AIProcess *);
enum PROCESS_TYPE {
  ProcessHigh,
  ProcessMiddleHigh,
  ProcessMiddleLow,
  ProcessLow
};
class Actor : public TESObjectREFR {
public:
  char referenceAndActorState[0x2d0];
  AIProcess *pCurrentProcess;
  void WaitforPlayerAtJailMarker(TESObjectREFR *, bool);
  PROCESS_TYPE GetCurrentProcessType() const;
  bool IsWaiting();
};
class PlayerCharacter : public Actor {
public:
  bool IsActorFollowingPlayer(Actor *);
};
extern PlayerCharacter *DAT_145aa4388;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle() : handle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &rhs)
      : handle(rhs.handle) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int handle = aHandle.handle;
  if (handle) {
    const unsigned int iIndex = handle & 0x1fffff;
    const unsigned int iAge = handle & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.handle = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int handle = aHandle.handle;
  if (handle) {
    const unsigned int iIndex = handle & 0x1fffff;
    const unsigned int iAge = handle & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {

      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

class DoorTeleportData {
public:
  void *pTransitionCell;
  BSPointerHandle<TESObjectREFR> hLinkedDoor;
  const NiPoint3 &GetTeleportPosition();
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *p) : pCurrent(p) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const {
    return pCurrent != arOther.pCurrent;
  }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *items() const { return static_cast<T *>(this->data); }
  BSTArrayIterator<T> begin() const {
    return BSTArrayIterator<T>(!size ? 0 : items());
  }
  BSTArrayIterator<T> end() const {
    return BSTArrayIterator<T>(!size ? 0 : items() + size);
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
  explicit BSScrapArray(unsigned reserve) {
    InitialReserve(Functor(this), reserve, sizeof(T));
  }
  ~BSScrapArray() {
    T *p = items();
    if (p) {
      if (size) {
        size_t left = size;
        do {
          p->~T();
          ++p;
        } while (--left);
      }
      Deallocate();
      size = 0;
    }
  }
  void Add(const T &value) {
    unsigned index;
    {
      Functor f(this);
      index = AddUninitialized(f, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (items() + index) T(value);
  }
  unsigned Find(const T &value) const {
    unsigned result = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && result == ~0u; ++i)
      if (items()[i] == value)
        result = static_cast<unsigned>(i);
    return result;
  }
};
class ProcessLists {
public:
  typedef BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> HandleArray;
  char processState[0x40];
  HandleArray HighActorHandleArray, LowActorHandleArray,
      MiddleHighActorHandleArray, MiddleLowActorHandleArray;
  HandleArray *AllProcessArrays[4];
  void MoveActorsToJailMarker(TESObjectREFR *apDoor,
                              TESObjectREFR *apMarkercheck, bool abSetWaiting);
};
// src: PC_PDB_2019 0x140f09ad0
void ProcessLists::MoveActorsToJailMarker(TESObjectREFR *apDoor,
                                          TESObjectREFR *apMarkercheck,
                                          bool abSetWaiting) {
  typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
  BSScrapArray<NiPointer<Actor>> actorsmoved(HighActorHandleArray.size);
  for (unsigned process = 0; process < 4; ++process) {
    HandleArray *list = AllProcessArrays[process];
    if (!list)
      continue;
    NiPointer<Actor> spfirst;
    ActorHandles::GetSmartPointer(
        static_cast<const BSPointerHandle<Actor> &>(list->items()[0]), spfirst);
    for (BSPointerHandle<Actor> hactor : *list) {
      NiPointer<Actor> spactor;
      ActorHandles::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor;
      if (!actor)
        continue;
      if (actorsmoved.Find(spactor) == ~0u &&
          DAT_145aa4388->IsActorFollowingPlayer(actor) && apDoor) {
        actor->WaitforPlayerAtJailMarker(apDoor, abSetWaiting);
        Actor *first = spfirst;
        if (!first ||
            actor->GetCurrentProcessType() != first->GetCurrentProcessType())
          --process;
        actorsmoved.Add(spactor);
      } else if (actor->IsWaiting()) {
        TESPackage *package = FUN_140e2a710(actor->pCurrentProcess);
        if (((package->PackData.iPackFlags >> 16) & 1) && apMarkercheck) {
          const BSPointerHandle<TESObjectREFR> handle =
              apMarkercheck->GetTeleport()->hLinkedDoor;
          NiPointer<TESObjectREFR> spinsideprison;
          BSPointerHandleManagerInterface<
              TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                             spinsideprison);
          TESObjectREFR *inside = spinsideprison;
          if (inside) {
            DoorTeleportData *teleport = inside->GetTeleport();
            if (teleport && !(actor->GetDistanceSqFromPoint(
                                  teleport->GetTeleportPosition()) >= 40000.0f))
              package->SetWaiting(false);
          }
        }
      }
    }
  }
}
}   // namespace f4m_140f09ad0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
