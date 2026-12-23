// src/f4staging/f4blk_1424a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSTArray.h"

// @f4 0x1424ac150
namespace f4m_1424ac150 {
typedef void *HANDLE;
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(HANDLE, unsigned long, int);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(HANDLE, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
class PathingTaskData;
extern void FUN_1424a53b0(PathingTaskData *);
extern void FUN_1424a5820(PathingTaskData *);
class PathingTaskData {
public:
  long references;
  char pathState[0x1c];
  PathingTaskData *pNext;
  char requestState[0x43];
  bool bYielding;
  void release() {
    if (!_InterlockedDecrement(&references)) {
      FUN_1424a53b0(this);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};
class TaskPointer {
public:
  PathingTaskData *ptr;
  TaskPointer() : ptr(0) {}
  ~TaskPointer() {
    if (ptr)
      ptr->release();
  }
  void assign(PathingTaskData *next) {
    if (next != ptr) {
      PathingTaskData *old = ptr;
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old)
        old->release();
    }
  }
};
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct AutoLock {
  Mutex *held;
  AutoLock(Mutex &m) : held(&m) { held->acquire(); }
  ~AutoLock() {
    if (held)
      held->release();
  }
};
namespace {
class PathManagerServer {
  char threadState[0x48];
  PathingTaskData *head;
  PathingTaskData **tail;
  HANDLE workReady, idle;
  QueueLock queueLock;
  bool paused;
  bool stopping;
  bool pop(TaskPointer &current) {
    PathingTaskData *item = head;
    bool found = item != 0;
    current.assign(item);
    if (found) {
      _InterlockedDecrement(&item->references);
      if (item->pNext)
        head = item->pNext;
      else {
        head = 0;
        tail = &head;
      }
    }
    return found;
  }

public:
  virtual unsigned ThreadProc();
};

// src: PC_PDB_2019 0x1424ac150
unsigned PathManagerServer::ThreadProc() {
  while (!stopping) {
    WaitForSingleObjectEx(workReady, ~0ul, 0);
    TaskPointer current;
    bool found;
    {
      AutoLock<QueueLock> guard(queueLock);
      found = pop(current);
    }
    while (!stopping && found) {
      FUN_1424a5820(current.ptr);
      if (current.ptr->bYielding) {
        AutoLock<QueueLock> guard(queueLock);
        _InterlockedIncrement(&current.ptr->references);
        current.ptr->pNext = 0;
        current.ptr->bYielding = false;
        *tail = current.ptr;
        tail = &current.ptr->pNext;
      }
      {
        AutoLock<QueueLock> guard(queueLock);
        found = pop(current);
      }
      if (found == true)
        Sleep(1);
    }
    if (!paused) {
      if (WaitForSingleObject(workReady, 0) == 0)
        SetEvent(workReady);
      else
        SetEvent(idle);
    }
  }
  SetEvent(idle);
  return 0;
}
} // namespace
}   // namespace f4m_1424ac150

// @f4 0x1424ac560
namespace f4m_1424ac560 {
// The spin-then-sleep wait of the engine's spin locks (as in the verified 0x1427af460, which locks this lock type).
// Q14: the counter in this object, not a plain local in Lock(): with a plain local the spin counter, the lock pointer
// and the task pointer rotate through rbx/rsi/rdi.
struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes; Lock/Unlock as in the verified 0x1427af460)
struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted {
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (BSTSmartPointer over an intrusive count)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        // Q14: the new pointer is compared first (cmp new, old), as in the verified 0x140f41740's operator=
        if (apObject != pPtr) {
            T* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (PathingTaskData : BSIntrusiveRefCounted; the queue link at +0x20)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    ~PathingTaskData();
    void Process();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned char unk04[0x1c];
    PathingTaskData* pNext;   // 0x20
};

// src: PC_PDB_2019 (BSEventFlag: an event handle)
class BSEventFlag {
public:
    void Wait() { WaitForSingleObjectEx(hEvent, INFINITE, FALSE); }

    HANDLE hEvent;
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::PathManagerServer : BSThread)
class PathManagerServer {
public:
    void WaitForCompletion(bool abPoll);

    unsigned char unk00[0x50];              // BSThread
    PathingTaskData* pHead;                 // 0x50
    PathingTaskData** ppTail;               // 0x58
    BSEventFlag HaveWork;                   // 0x60
    BSEventFlag WorkComplete;               // 0x68
    BSNonReentrantSpinLock QueueProtect;    // 0x70
};

// src: PC_PDB_2019 0x1424ac560
void PathManagerServer::WaitForCompletion(bool abPoll)
{
    if (abPoll) {
        BSTSmartPointer<PathingTaskData> spTask;
        for (;;) {
            bool bFound;
            {
                BSAutoLock<BSNonReentrantSpinLock> kLock(QueueProtect);
                PathingTaskData* pTask = pHead;
                bFound = pTask != 0;
                spTask = pTask;
                if (bFound) {
                    _InterlockedDecrement(&pTask->uiRefCount);   // the queue's reference
                    if (pTask->pNext) {
                        pHead = pTask->pNext;
                    } else {
                        pHead = 0;
                        ppTail = &pHead;
                    }
                }
            }
            if (!bFound)
                break;
            spTask->Process();
        }
    } else {
        WorkComplete.Wait();
    }
}
}
}   // namespace f4m_1424ac560

// @f4 0x1424aca20
namespace f4m_1424aca20 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

class BSNavmeshGrid;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

extern void FUN_14250c350(BSNavmeshGrid *self);
extern void FUN_140747940(unsigned short const &arg0, unsigned short const &arg1);
extern void FUN_1400b3790(unsigned int const &arg0, unsigned int const &arg1);
extern void FUN_1424b7ed0(class BSNavmesh *self);
extern void FUN_1424be460(void *table);
extern void FUN_141b0f450(MemoryManager *instance, unsigned *fence);
extern void FUN_141b0f2e0(MemoryManager *self, void *mem, bool aligned);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_141b11250(BSTArrayHeapAllocator *self);
extern void FUN_140034fd0(void *table);
extern void FUN_1400ab2d0(void *table);
extern void FUN_1424be530(void *table);
extern void FUN_1424bde90(void *array);
extern void FUN_1424be240(void *table);
extern void FUN_1424bdc50(void *array);
extern void FUN_1424bdd50(void *array);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x48; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};
class PathingCell {
public:
    virtual ~PathingCell();
    long refCount;
};

struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};
struct CellPtr {
    PathingCell *ptr;
    ~CellPtr() {
        PathingCell *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { FUN_140747940(e->key, e->value); }
    static void Destroy(void *table) { FUN_1424be240(table); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static void Destroy(void *table) { FUN_140034fd0(table); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { FUN_1400b3790(e->key, e->key); }
    static void Destroy(void *table) { FUN_1400ab2d0(table); } };
struct PrecutEntry { unsigned key; unsigned pad; PrecutEntry *next;
    static void Destroy(void *table) { FUN_1424be530(table); } };

template <class E> struct ScatterBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    ~ScatterBase() { E::Destroy(this); }
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
template <class E> struct ScatterTable {
    void *pad00;
    ScatterBase<E> table;
};

struct ObstacleEntry { unsigned short key; ObstacleEntry *next;
    static void Destroy(void *table) { FUN_1424be460(table); } };
struct ObstacleMap {
    void *pad00;
    ScatterBase<ObstacleEntry> table;
    static void operator delete(void *mem) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, mem, false);
    }
};

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavArray : ArrayData {
    ~NavArray() {
        this->Clear();
        FUN_141b10fc0(static_cast<BSTArrayBase *>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator *>(this));
    }
};
struct DoorPortalArray : ArrayData {
    __forceinline void Clear() {
        if (this->data) {
            DoorPortal *item = static_cast<DoorPortal *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~DoorPortal();
            this->Deallocate();
            this->size = 0;
        }
    }
    ~DoorPortalArray() { FUN_1424bdd50(this); }
};
struct ClosedDoorArray : ArrayData { ~ClosedDoorArray() { FUN_1424bdc50(this); } };
struct ObstacleArray : ArrayData { ~ObstacleArray() { FUN_1424bde90(this); } };

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavPOV;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    DoorPortalArray DoorPortals;
    ClosedDoorArray ClosedDoors;
    NavArray<NavCover> CoverArray;
    ScatterTable<ShortEntry> CoverMap;
    NavGrid MeshGrid;
    ObstacleArray Obstacles;
    ObstacleMap *pTriangleToObstacleMap;
    NavArray<NavPOV> ObstaclePOVs;
    ScatterTable<PrecutEntry> Precuts;
    ScatterTable<SetEntry> ActivePrecutsA;
    ScatterTable<IntEntry> PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    CellPtr spParentCell;
    void *pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424aca20
BSNavmesh::~BSNavmesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    DoorPortals.Clear();
    CoverArray.Clear();
    CoverMap.table.Clear();
    FUN_14250c350(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    if (pTriangleToObstacleMap)
        delete pTriangleToObstacleMap;
    ActivePrecutsA.table.Clear();
    DisabledLinksA.Clear();
    FUN_1424b7ed0(this);
}
}   // namespace f4m_1424aca20

// @f4 0x1424ace00
namespace f4m_1424ace00 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

class BSNavmesh;
class BSNavmeshGrid;

extern void FUN_14250c350(BSNavmeshGrid *self);
extern void FUN_140747940(unsigned short const &arg0, unsigned short const &arg1);
extern void FUN_1400362b0(unsigned int const &arg0, unsigned int const &arg1);
extern void FUN_1400b3790(unsigned int const &arg0, unsigned int const &arg1);
extern void FUN_1424b7ed0(BSNavmesh *self);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x48; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};

struct ObstaclePtr {
    NiRefObject *ptr;
    ~ObstaclePtr() {
        NiRefObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
};
struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { FUN_140747940(e->key, e->value); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static __forceinline void Visit(IntEntry *e) { FUN_1400362b0(e->key, e->value); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { FUN_1400b3790(e->key, e->key); } };

template <class E> struct ScatterTable {
    void *pad00;
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
typedef ScatterTable<ShortEntry> ShortMap;
typedef ScatterTable<IntEntry> IntMap;
typedef ScatterTable<SetEntry> IntSet;

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavRefArray : NavArray<T> {
    __forceinline void Clear() {
        if (this->data) {
            T *item = static_cast<T *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    void DoClearNavMesh();
    void *vtable;
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    NavRefArray<DoorPortal> DoorPortals;
    char ClosedDoors[24];
    NavArray<NavCover> CoverArray;
    ShortMap CoverMap;
    NavGrid MeshGrid;
    NavRefArray<ObstaclePtr> Obstacles;
    void *pTriangleToObstacleMap;
    char ObstaclePOVs[24];
    char Precuts[48];
    IntSet ActivePrecutsA;
    IntMap PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    void *spParentCell;
    void *pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424ace00
void BSNavmesh::DoClearNavMesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    FUN_14250c350(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    CoverArray.Clear();
    CoverMap.Clear();
    Obstacles.Clear();
    DoorPortals.Clear();
    PortalSwapsA.Clear();
    WaypointsA.Clear();
    ActivePrecutsA.Clear();
    DisabledLinksA.Clear();
    FUN_1424b7ed0(this);
}
}   // namespace f4m_1424ace00
