// src/f4staging/f4blk_140010000_7_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140017e00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140017e00 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class MovementMessageUpdateRequestImmediate;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *);
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x140];
  BSTEventSource<MovementMessageUpdateRequestImmediate> immediateUpdates;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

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
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class NiNode : public NiRefObject {};
class BSPathingLocation {
public:
  char location[48];
  ~BSPathingLocation();
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
class MovementParameters {
public:
  virtual ~MovementParameters();
  long refCount;
};
class BSActorPathingMessageQueue;
extern void *FUN_14000da30(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount))
      FUN_14000da30(this, 1);
  }
};
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount)) {
      FUN_14249c4f0(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
};
template <>
inline BSTSmartPointer<BSActorPathingMessageQueue>::~BSTSmartPointer() {
  if (ptr)
    ptr->Release();
}
template <> inline BSTSmartPointer<BSPathingSolution>::~BSTSmartPointer() {
  if (ptr)
    ptr->Release();
}
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState() {}
};
template <class T, class Base> class BGSTypedItem : public Base {};
class BGSProcedureRangeExecState
    : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,
      public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
  virtual ~BGSProcedureRangeExecState() throw();
  virtual void RecycleChildren();
  class WaypointRecord;
  NiPointer<NiNode> spWaypointGeometry;
  BSPathingLocation CurrentTargetLocation;
  BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints,
      InvalidWaypoints;
  char CurrentWaypoint[20], WarpUtil[12];
  float fLastWaypointEvalTime;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
  BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
  int eState, eDestination;
  BSTSmartPointer<BSPathingSolution> spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  NiPointer<TESObjectREFR> spLeaderRef;
};

// src: PC_PDB_2019 0x140017e00
BGSProcedureRangeExecState::~BGSProcedureRangeExecState() throw() {
  NiPointer<Actor> spactor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hActor, spactor);
  Actor *actor = spactor.m_pObject;
  if (actor)
    actor->immediateUpdates.UnregisterSink(this);
  RecycleChildren();
}
}   // namespace f4m_140017e00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
