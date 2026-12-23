// src/f4staging/f4blk_1424a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <limits.h>
#include <new>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1424a6420
namespace f4m_1424a6420 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
class BSPathingLocation {
public:
  char location[48];
  BSPathingLocation();
  bool IsCloseTo(const BSPathingLocation &, float) const;
  BSPathingLocation &operator=(const BSPathingLocation &);
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
template <class T, class A = BSTArrayHeapAllocator> class BSTArray {
public:
  A allocator;
  BSTArrayBase count;
  BSTArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
  T &operator[](unsigned i) const {
    return static_cast<T *>(allocator.data)[i];
  }
  void add(T p) {
    BSTArrayAllocatorFunctor<A> fun(&allocator);
    unsigned i = count.AddUninitialized(fun, allocator.capacity, sizeof(T));
    if (i != UINT_MAX) {
      T *slot = static_cast<T *>(allocator.data) + i;
      if (slot)
        *slot = p;
    }
  }
};
class BSPathingNode;
class BSScrapArrayAllocator;
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
struct BSRayCastPathRequest {
  int eType;
  BSPathingRequest *spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  BSTArray<class BSNavmeshEdgeLocation> Edges;
  BSRayCastPathRequest() : spInitialPathRequest(0) {}
};
enum RAYCASTPATH_RESULT { Pending, Success, Failure };
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  BSTArray<BSPathingNode> Nodes;
};
extern bool FUN_1424a8a30(void *, void *);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
template <class T> inline T *allocatePathObject() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  void *p = FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                          sizeof(T), 0, false);
  return p ? new (p) T : 0;
}
class PathingTaskData {
public:
  unsigned refCount;
  BSPathingRequest *spRequest;
  void *spSolution, *pPathBuilder, *pNext;
  BSSpinLock RayCastLock;
  BSTArray<BSRayCastPathRequest *> RayCastRequests;
  BSTArray<BSRayCastPath *> RayCastPaths;
  void *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding;
  RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation &,
                                    const BSPathingLocation &,
                                    BSScrapArray<BSPathingNode> &);
};
// src: PC_PDB_2019 0x1424a6420
RAYCASTPATH_RESULT
PathingTaskData::GetRayCastPath(const BSPathingLocation &aStartLocation,
                                const BSPathingLocation &aGoalLocation,
                                BSScrapArray<BSPathingNode> &aRetPath) {
  MemoryContext mem(74);
  RayCastLock.Lock();
  for (unsigned i = 0; i < RayCastPaths.count.size; ++i) {
    if (RayCastPaths[i]->eType == 2 &&
        RayCastRequests[i]->StartLocation.IsCloseTo(aStartLocation, 0.1f) &&
        RayCastRequests[i]->GoalLocation.IsCloseTo(aGoalLocation, 0.1f)) {
      BSRayCastPath *p = RayCastPaths[i];
      RAYCASTPATH_RESULT result = p->eResult;
      switch (result) {
      case Pending:
        bYielding = true;
        break;
      case Success:
        FUN_1424a8a30(&p->Nodes, &aRetPath);
        break;
      case Failure:
        break;
      default:
        result = Failure;
        break;
      }
      RayCastLock.Unlock();
      return result;
    }
  }
  BSRayCastPathRequest *req = allocatePathObject<BSRayCastPathRequest>();
  BSPathingRequest *next = spRequest, *old = req->spInitialPathRequest;
  if (next != old) {
    if (next)
      _InterlockedIncrement(&next->refs);
    req->spInitialPathRequest = next;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
  req->StartLocation = aStartLocation;
  req->GoalLocation = aGoalLocation;
  req->eType = 2;
  BSRayCastPath *path = allocatePathObject<BSRayCastPath>();
  path->eType = req->eType;
  path->eResult = Pending;
  RayCastRequests.add(req);
  RayCastPaths.add(path);
  RayCastLock.Unlock();
  bWaitingForRayCasts = true;
  return Pending;
}
}   // namespace f4m_1424a6420

// @f4 0x1424a6770
namespace f4m_1424a6770 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
class BSPathingLocation {
public:
  char location[48];
  BSPathingLocation();
  bool IsCloseTo(const BSPathingLocation &, float) const;
  BSPathingLocation &operator=(const BSPathingLocation &);
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
template <class T, class A = BSTArrayHeapAllocator> class BSTArray {
public:
  A allocator;
  BSTArrayBase count;
  BSTArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
  T &operator[](unsigned i) const {
    return static_cast<T *>(allocator.data)[i];
  }
  void add(T p) {
    BSTArrayAllocatorFunctor<A> fun(&allocator);
    unsigned i = count.AddUninitialized(fun, allocator.capacity, sizeof(T));
    if (i != UINT_MAX) {
      T *slot = static_cast<T *>(allocator.data) + i;
      if (slot)
        *slot = p;
    }
  }
};
class BSPathingNode;
class BSScrapArrayAllocator;
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
struct BSRayCastPathRequest {
  int eType;
  BSPathingRequest *spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  BSTArray<struct BSNavmeshEdgeLocation> Edges;
  BSRayCastPathRequest() : spInitialPathRequest(0) {}
};
enum RAYCASTPATH_RESULT : int { Pending, Success, Failure };
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  BSTArray<BSPathingNode> Nodes;
};
extern bool FUN_1411e9230(const void *, void *);
extern bool FUN_1424a8a30(void *, void *);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
template <class T> inline T *allocatePathObject() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  void *p = FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                          sizeof(T), 0, false);
  return p ? new (p) T : 0;
}
class PathingTaskData {
public:
  unsigned refCount;
  BSPathingRequest *spRequest;
  void *spSolution, *pPathBuilder, *pNext;
  BSSpinLock RayCastLock;
  BSTArray<BSRayCastPathRequest *> RayCastRequests;
  BSTArray<BSRayCastPath *> RayCastPaths;
  void *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding;
  RAYCASTPATH_RESULT
  GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation> &,
                          const BSPathingLocation &,
                          BSScrapArray<BSPathingNode> &, bool);
};
// src: PC_PDB_2019 0x1424a6770
RAYCASTPATH_RESULT
PathingTaskData::GetRayCastPathToNavmesh(
    const BSScrapArray<BSNavmeshEdgeLocation> &aEdges,
    const BSPathingLocation &aGoalLocation,
    BSScrapArray<BSPathingNode> &aRetPath, bool abStart) {
  MemoryContext mem(74);
  RayCastLock.Lock();
  for (unsigned i = 0; i < RayCastPaths.count.size; ++i) {
    if (RayCastPaths[i]->eType == (abStart ? 0 : 1) &&
        RayCastRequests[i]->GoalLocation.IsCloseTo(aGoalLocation, 0.1f)) {
      BSRayCastPath *p = RayCastPaths[i];
      RAYCASTPATH_RESULT result = p->eResult;
      switch (result) {
      case Pending:
        bYielding = true;
        break;
      case Success:
        FUN_1424a8a30(&p->Nodes, &aRetPath);
        break;
      case Failure:
        break;
      default:
        result = Failure;
        break;
      }
      RayCastLock.Unlock();
      return result;
    }
  }
  BSRayCastPathRequest *req = allocatePathObject<BSRayCastPathRequest>();
  BSPathingRequest *next = spRequest, *old = req->spInitialPathRequest;
  if (next != old) {
    if (next)
      _InterlockedIncrement(&next->refs);
    req->spInitialPathRequest = next;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
  req->GoalLocation = aGoalLocation;
  FUN_1411e9230(&aEdges, &req->Edges);
  req->eType = abStart ? 0 : 1;
  BSRayCastPath *path = allocatePathObject<BSRayCastPath>();
  path->eType = req->eType;
  path->eResult = Pending;
  RayCastRequests.add(req);
  RayCastPaths.add(path);
  RayCastLock.Unlock();
  bWaitingForRayCasts = true;
  return Pending;
}
}   // namespace f4m_1424a6770

// @f4 0x1424a6ef0
namespace f4m_1424a6ef0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
template <class T> struct UpdatePolicy : BSAutoLockDefaultPolicy<T> {
  static void Unlock(T &lock) {
    // Snapshot the recursion count once for both the test and the atomic release.
    struct LockState {
      unsigned count;
    } state = {lock.lockCount};
    const unsigned remaining = state.count - 1;
    if (!remaining) {
      lock.owningThread = remaining;
      _mm_mfence();
      _InterlockedCompareExchange((long *)&lock.lockCount, remaining, state.count);
    } else {
      _InterlockedDecrement((long *)&lock.lockCount);
    }
  }
};
template <class T> struct ReadPolicy {
  static void Lock(T &l) { l.LockForRead(); }
  static void Unlock(T &l) { l.UnlockRead(); }
};
template <class T> struct WritePolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};
struct BSPathingSearchParameters {
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool IsFlagSet(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class BSPathingRequest {
public:
  char requestData[0xb0];
  BSPathingSearchParameters SearchParameters;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      _InterlockedIncrement(&rhs.ptr->refCount);
  }
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = ptr;
    T *current = rhs.ptr;
    if (current != old) {
      if (current)
        _InterlockedIncrement(&current->refCount);
      ptr = current;
      if (old && !old->Release())
        delete old;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !old->Release())
      delete old;
  }
};
class BSActorPathingMessageQueue;
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue> QueuePtr;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {};
class PathingTaskData {
public:
  long refCount;
  long Release() { return _InterlockedDecrement(&refCount); }
  BSPathingRequest *spRequest;
  class BSPathingSolution *spSolution;
  struct IPathBuilder *pPathBuilder;
  PathingTaskData *pNext;
  BSSpinLock RayCastLock;
  PathArray<struct BSRayCastPathRequest *> RayCastRequests;
  PathArray<struct BSRayCastPath *> RayCastPaths;
  BSActorPathingMessageQueue *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding, bAttachFailed,
      bFirstOfJobBatch;
  PathingTaskData(const RequestPtr &, const QueuePtr &);
  ~PathingTaskData();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<PathingTaskData> TaskPtr;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
struct RequestTable;
struct TaskEntry {
  BSPathingRequest *key;
  TaskPtr value;
  TaskEntry *next;
  TaskEntry(BSPathingRequest *const &k, const TaskPtr &v, TaskEntry *n)
      : key(k), value(v), next(n) {}
};
struct NoOpPreviousValueFunctor {};
// Both table operations receive the kernel as their first argument.
extern TaskEntry *FUN_1424ab2e0(RequestTable *, TaskEntry *);
extern void FUN_1424aba10(RequestTable *);
struct RequestTable {
  unsigned policy, capacity, freeCount, lastFree;
  TaskEntry *sentinel;
  void *allocator;
  TaskEntry *entries;

  static unsigned Hash(BSPathingRequest *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(key), 0);
    return hash;
  }
  __forceinline TaskEntry *Find(BSPathingRequest *key) const {
    unsigned hash = Hash(key);
    TaskEntry *found = 0;
    if (entries) {
      TaskEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  void SetAt(BSPathingRequest *const &key, const TaskPtr &value);
};
// SetAt passes the kernel first and the storage pointer second.
// @f4-second-body 0x1424a9180
bool FUN_1424a9180(RequestTable *self, TaskEntry *apTable, unsigned auiHashValue,
                   BSPathingRequest *const &aKey, const TaskPtr &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    TaskEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) TaskEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      TaskEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        TaskEntry *available = FUN_1424ab2e0(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          TaskEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) TaskEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(TaskEntry), slot, sizeof(TaskEntry));
            head->next = available;
            new (slot) TaskEntry(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
__forceinline void RequestTable::SetAt(BSPathingRequest *const &key, const TaskPtr &value) {
  unsigned hash = Hash(key);
  NoOpPreviousValueFunctor previous;
  while (!FUN_1424a9180(this, entries, hash, key, value, previous))
    FUN_1424aba10(this);
}
struct PathManagerServer {
  char workerState[0x58];
  PathingTaskData **tail;
  void *wakeEvent;
  void *pausedEvent;
  volatile long queueLock;
  bool active;
  void Attach(PathingTaskData *task) {
    bool locked = false;
    if (active)
      locked = _InterlockedCompareExchange(&queueLock, 1, 0) == 0;
    if (locked) {
      _mm_mfence();
      _InterlockedIncrement(&task->refCount);
      task->pNext = 0;
      task->bYielding = false;
      *tail = task;
      tail = &task->pNext;
      task->bAttachFailed = false;
      _mm_mfence();
      _InterlockedExchange(&queueLock, 0);
      SetEvent(wakeEvent);
    } else
      task->bAttachFailed = true;
  }
};
extern Setting DAT_1438a3960;
class PathManagerImpl {
  PathManagerServer Server;
  BSSpinLock TaskletsCompleteQueueLock;
  PathArray<struct PathManagerMessage> TaskletsCompleteQueue;
  unsigned eState, iPauseRetryCount;
  BSSpinLock TaskCountLock;
  unsigned iCurrentTaskCount;
  bool bCancelPaths;
  BSSpinLock UpdateSpinLock;
  unsigned uiRequestPauseCount;
  char queueAlignment[0x100 - 0xbc];
  char PathsToDraw[0x2d00];
  char PathsToRemove[0x2d00];
  BSReadWriteLock RequestDataMapLock;
  struct RequestMap {
    struct HashPolicy {
    } policy;
    RequestTable kernel;
  } RequestToTaskletDataMap;
  void ProcessTaskletMessages();

public:
  bool BuildPath(const RequestPtr &, const QueuePtr &);
};

// src: PC_PDB_2019 0x1424a6ef0
bool PathManagerImpl::BuildPath(const RequestPtr &aspRequest,
                                const QueuePtr &aspMessageQueue) {
  RequestTable &map = RequestToTaskletDataMap.kernel;
  if (map.capacity - map.freeCount >= DAT_1438a3960.uValue.u &&
      !aspRequest.ptr->SearchParameters.IsFlagSet(6))
    return false;
  struct BuildResult {
    bool accepted;
  } result = {true};
  TaskPtr sptaskData(new PathingTaskData(aspRequest, aspMessageQueue));
  BSPathingRequest *prequest = aspRequest.ptr;
  bool exists;
  {
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(RequestDataMapLock);
    exists = map.Find(prequest) != nullptr;
  }
  if (exists) {
    {
      BSAutoLock<BSSpinLock, UpdatePolicy> update(UpdateSpinLock);
      ProcessTaskletMessages();
    }
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(RequestDataMapLock);
    result.accepted = map.Find(prequest) == 0;
  }
  if (result.accepted) {
    {
      BSAutoLock<BSReadWriteLock, WritePolicy> write(RequestDataMapLock);
      map.SetAt(prequest, sptaskData);
    }
    Server.Attach(sptaskData.ptr);
  }
  return result.accepted;
}
}   // namespace f4m_1424a6ef0
