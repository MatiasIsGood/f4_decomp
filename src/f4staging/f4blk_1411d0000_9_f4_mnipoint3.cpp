// src/f4staging/f4blk_1411d0000_9_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1411d9e00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411d9e00 {
#define NIPOINT3_SPECIAL_MEMBERS

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};


class BSPathingLocation;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned GetSize() const { return size; }
};
class BSPathingNode;
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char virtualPathingNodeStorage[0x88 - sizeof(long)];
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float GetLastParameter() const {
    unsigned index = CurrentPathingNodes.GetSize() - 1;
    return float(index);
  }
  float ComputeTotalPathLength() const;
  float ComputeDistanceBetweenParameters(float, float) const;
  static __forceinline void Destroy(BSPathingSolution *solution) {
    FUN_14249c4f0(solution);
    MemoryManager::Instance().Deallocate(solution, false);
  }
};
class MovementControllerNPC;
class BSActorPathingMessageQueue;
extern void *FUN_14000da30(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  static void Destroy(BSActorPathingMessageQueue *queue) { FUN_14000da30(queue, 1); }
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned freeStorage);
  long refCount;
  static void Destroy(BSPathingRequest *request) { request->DestroyInPlace(1); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *object = 0) : pPtr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      T::Destroy(old);
  }
  T *operator->() const { return pPtr; }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = pPtr;
    T *object = rhs.pPtr;
    if (object != old) {
      if (object)
        _InterlockedIncrement(&object->refCount);
      pPtr = object;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        T::Destroy(old);
    }
    return *this;
  }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const;
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(BSPointerHandle<Actor> hActor) {
    ActorHandles::GetSmartPointer(hActor, spHeld);
    pActor = spHeld.pObject;
  }
  Actor *Get() const { return pActor; }
};
class IMovementQueryPathingState {
public:
  virtual ~IMovementQueryPathingState();
  virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
  virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution> &) const;
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual int IsRequestProcessing(const BSTSmartPointer<BSPathingRequest> &) const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Update();
  virtual void *QueryInterface(const void *);
};

extern char DAT_146594838;
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread, uiLock;
};
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
class CombatPath;
class CombatPathManager {
public:
  struct QueuedPathData {
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
  };
  struct Entry {
    const CombatPath *key;
    QueuedPathData value;
    Entry *next;
  };
  struct PathTable {
    uint64_t allocator;
    unsigned metadata, capacity;
    unsigned freeCount, lastFree;
    Entry *sentinel;
    uint64_t allocatorState;
    Entry *entries;
    bool GetAt(const CombatPath *const &apPath, QueuedPathData &pathData) const {
      Entry *entry = Find(apPath);
      bool found = entry != 0;
      if (found) {
        pathData = entry->value;
      }
      return found;
    }
    __forceinline Entry *Find(const CombatPath *path) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
      Entry *found = 0;
      if (entries) {
        Entry *entry = entries + (size_t(capacity - 1) & hash);
        if (entry && entry->next) {
          do {
            if (entry->key == path) {
              found = entry;
              break;
            }
            entry = entry->next;
          } while (entry && entry != sentinel);
        }
      }
      return found;
    }
  };
  uint64_t singletonStorage;
  PathTable PathMap;
  BSReadWriteLock Lock;
  bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingRequest> &,
               BSTSmartPointer<BSPathingSolution> &);
};

// @f4-second-body 0x1411ded10
inline bool CombatPathManager::GetPath(const CombatPath *apPath,
                                       BSTSmartPointer<BSPathingRequest> &arspRequest,
                                       BSTSmartPointer<BSPathingSolution> &arspPath) {
  bool result = false;
  QueuedPathData pathData;
  bool found;
  {
    BSReadLockGuard guard(Lock);
    found = PathMap.GetAt(apPath, pathData);
  }
  if (found) {
    arspRequest = pathData.spRequest;
    arspPath = pathData.spSolution;
    result = arspPath.pPtr != 0;
  }
  return result;
}

extern CombatPathManager *DAT_145a5c770;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void vf16();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual BSPathingRequest *GetRequest() const;
  BSPointerHandle<Actor> hActor;
  enum STATE { kQueuedPath = 8 };
  STATE eState;
};
class IMovementPathManager {
public:
  virtual ~IMovementPathManager();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual bool GetPathDistance(float &) const;
};
extern char DAT_1465948e0;
extern NiPoint3 DAT_145c08da0;
extern SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold;
extern void FUN_14249e350(BSPathingSolution *, const NiPoint3 &, float, float &, NiPoint3 &);
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
};

// src: PC_PDB_2019 0x1411d9e00
bool CombatPath::GetPathDistance(float &arfPathDistance) const {
  bool success = false;
  if (eState == kQueuedPath) {
    BSTSmartPointer<BSPathingSolution> sppath(0);
    bool found;
    {
      BSTSmartPointer<BSPathingRequest> sprequest(0);
      found = DAT_145a5c770->GetPath(this, sprequest, sppath);
    }
    if (found && sppath->CurrentPathingNodes.size) {
      arfPathDistance = sppath->ComputeTotalPathLength();
      success = true;
    }
  } else {
    CombatActorPtr spactor(hActor);
    BSTSmartPointer<BSPathingRequest> sprequest(GetRequest());
    if (spactor.Get()) {
      IMovementQueryPathingState *state = static_cast<IMovementQueryPathingState *>(
          spactor.Get()->QMovementControllerNPC()->QueryInterface(&DAT_146594838));
      if (state && state->IsRequestProcessing(sprequest) == 2) {
        BSTSmartPointer<BSPathingSolution> sppath(0);
        IMovementPathManager *manager = static_cast<IMovementPathManager *>(
            spactor.Get()->QMovementControllerNPC()->QueryInterface(&DAT_1465948e0));
        if (manager && manager->GetPathDistance(arfPathDistance)) {
          success = true;
        } else if (state->GetCurrentPath(sppath)) {
          NiPoint3 closestPoint(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
          float fclosestPathParameter = 0.0f;
          FUN_14249e350(sppath.pPtr, spactor.Get()->data.Location, 0.0f, fclosestPathParameter,
                        closestPoint);
          float threshold = fCombatPathingGetPathDistanceThreshold.uValue.f;
          float distanceSquared =
              CombatUtilities::CalculateDistanceSquared(spactor.Get(), closestPoint);
          if (!(distanceSquared >= threshold * threshold)) {
            arfPathDistance = sppath->ComputeDistanceBetweenParameters(fclosestPathParameter,
                                                                       sppath->GetLastParameter());
            success = true;
          }
        }
      }
    }
  }
  return success;
}
}   // namespace f4m_1411d9e00
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
