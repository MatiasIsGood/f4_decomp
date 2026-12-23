// src/f4staging/f4blk_1424a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <windows.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x1424a4660
namespace f4m_1424a4660 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <uint32_t LocalBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[LocalBytes];
    };

    void* Data() {
        return (capacity & 0x80000000) ? static_cast<void*>(localData) : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t a_idx) {
        return static_cast<T*>(this->Data())[a_idx];
    }
    void Remove(uint32_t a_idx, uint32_t a_count);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* m_ptr;
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs);
};

class BSPathingSolution;

struct RefCountedObj {
    virtual ~RefCountedObj();
    long m_refCount;
};

template <class T>
class SmartPtr {
public:
    T* m_ptr;
    SmartPtr& operator=(const SmartPtr& a_rhs) {
        T* next = a_rhs.m_ptr;
        T* prev = m_ptr;
        if (next != prev) {
            if (next) {
                _InterlockedIncrement(&next->m_refCount);
            }
            m_ptr = next;
            if (prev && _InterlockedDecrement(&prev->m_refCount) == 0) {
                delete prev;
            }
        }
        return *this;
    }
};

class BSActorPathingMessage {
public:
    uint32_t m_unk00;
    uint32_t m_unk04;
    SmartPtr<RefCountedObj> m_unk08;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> m_solution;

    BSActorPathingMessage& operator=(const BSActorPathingMessage& a_rhs) {
        m_unk00 = a_rhs.m_unk00;
        m_unk08 = a_rhs.m_unk08;
        m_solution = a_rhs.m_solution;
        return *this;
    }
};

class Target_1424a4660 {
public:
    uint64_t m_unk00;
    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > m_messages;
    BSSpinLock m_lock;

    bool PopMessage(BSActorPathingMessage& a_out);
};

bool Target_1424a4660::PopMessage(BSActorPathingMessage& a_out) {
    LockGuard guard(&m_lock);
    bool has = (m_messages.size != 0);
    if (has) {
        a_out = m_messages[0];
        m_messages.Remove(0, 1);
    }
    return has;
}
}   // namespace f4m_1424a4660

// @f4 0x1424a48e0
namespace f4m_1424a48e0 {
// Sets the thread's memory context for the life of the object.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSThread::Initialize, SetThreadPriority)
class BSThread
{
public:
    enum StackSize
    {
        STACK_SIZE_64K = 0x10000,
    };

    bool Initialize(StackSize aeStackSize, const char* apName);
    void SetThreadPriority(int aiPriority);
};

// The pathing server thread (0x5b80 bytes). src: PC_PDB_2019 for the class name and its constructor; the PDB block
// gives no layout, so the members used here have reasoned names.
class PathManagerImpl : public BSThread
{
public:
    PathManagerImpl();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    // Forgets the request being served and the request counters.
    void ClearRequests()
    {
        pCurrentRequest = 0;
        uiRequestCount = 0;
        bStopping = false;
        uiProcessedCount = 0;
    }

    // Makes the thread wait for its wake event (if it is not waiting already) and clears its request state.
    // Q14: the state is cleared on both paths, as in the game (its compiler keeps one zero register for these
    // stores, which a single shared tail does not give)
    void WaitForRequests()
    {
        if (bWaiting)
        {
            ClearRequests();
            return;
        }
        ResetEvent(hWakeEvent);
        bWaiting = true;
        ClearRequests();
    }

    char unknown_0000[0x68];
    HANDLE hWakeEvent;              // 0x68
    char unknown_0070[4];
    bool bWaiting;                  // 0x74
    char unknown_0075[0x23];
    void* pCurrentRequest;          // 0x98
    char unknown_00a0[8];
    unsigned int uiRequestCount;    // 0xa8
    bool bStopping;                 // 0xac
    char unknown_00ad[0xb];
    unsigned int uiProcessedCount;  // 0xb8
    char unknown_00bc[0x5b80 - 0xbc];
};

// A timer pair the path manager owns (sizes from the PDB layout of BSPathManager).
struct BSPrecisionTimer { char unknown_0000[0x10]; };
struct BSPerformanceTimer { char unknown_0000[1]; };

// src: PC_PDB_2019 (BSPathManager)
class BSPathManager
{
public:
    bool Initialize();

    PathManagerImpl* pImpl;                // 0x00
    BSPrecisionTimer UpdateTimer;          // 0x08
    BSPerformanceTimer PerformanceTimer;   // 0x18
    bool bForceImmediate;                  // 0x19
};

// Creates the pathing server thread ("Pathing Server", lowest priority) and leaves it waiting with no request.
// src: PC_PDB_2019 0x1424a48e0
bool BSPathManager::Initialize()
{
    ScopedMemoryContext kContext(0x4a);
    PathManagerImpl* pNewImpl = new PathManagerImpl;
    pImpl = pNewImpl;
    pNewImpl->Initialize(BSThread::STACK_SIZE_64K, "Pathing Server");
    pNewImpl->SetThreadPriority(-1);
    pNewImpl->WaitForRequests();
    return true;
}
}   // namespace f4m_1424a48e0

// @f4 0x1424a4ab0
namespace f4m_1424a4ab0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern bool DAT_1438a3950, DAT_1438a3938;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 74; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template <class T, template <class> class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  explicit BSTSmartPointer(T *p) : pPtr(p) {
    if (pPtr)
      pPtr->AddRef();
  }
  BSTSmartPointer(const BSTSmartPointer &s) : pPtr(s.pPtr) {
    if (pPtr)
      pPtr->AddRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (pPtr != rhs.pPtr) {
      if (pPtr)
        pPtr->Release();
      T *p = rhs.pPtr;
      if (p)
        p->AddRef();
      pPtr = p;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->Release();
  }
};

class BSPathingCell : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingCell();
  // The cell test calls slot 10. Slots 1 through 9 are unused here.
  virtual void CellOperation1() = 0;
  virtual void CellOperation2() = 0;
  virtual void CellOperation3() = 0;
  virtual void CellOperation4() = 0;
  virtual void CellOperation5() = 0;
  virtual void CellOperation6() = 0;
  virtual void CellOperation7() = 0;
  virtual void CellOperation8() = 0;
  virtual void CellOperation9() = 0;
  virtual bool IsExterior() = 0;
  void AddRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      delete this;
  }
};

// GetCell returns a reference. Each caller retains the cell it reads.
extern const BSTSmartPointer<BSPathingCell> &FUN_142489a50(const BSPathingLocation *self);
struct CellRef {
  BSPathingCell *pPtr;
  explicit CellRef(const BSPathingLocation &location) : pPtr(FUN_142489a50(&location).pPtr) {
    if (pPtr)
      pPtr->AddRef();
  }
  ~CellRef() {
    if (pPtr)
      pPtr->Release();
  }
};

struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
};

struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};

struct BSPathingSearchParameters {
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool Test(unsigned char bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestState[4];
  BSPathingStart Start;
  BSPathingGoal Goal;
  char Restrictions[0x18];
  BSPathingSearchParameters SearchParameters;
  void AddRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      delete this;
  }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  char nodesAndGoal[172];
  BSPathingSolution();
  static void *
  operator new(size_t size) throw() { // Q14: Allocation can return null before construction.
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void AddRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release();
};

extern void FUN_14249c4f0(BSPathingSolution *);
inline void BSPathingSolution::Release() {
  if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount))) {
    FUN_14249c4f0(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
}
class BSActorPathingMessage {
public:
  unsigned type;
  BSTSmartPointer<BSPathingRequest> request;
  BSTSmartPointer<BSPathingSolution> solution;
  BSActorPathingMessage() : type(1) {}
};

extern char DAT_142c6ca70[];
class BSActorPathingMessageQueue {
public:
  bool Push(const BSActorPathingMessage &);
  char refState[8];
  struct Messages {
    unsigned capacity;
    union {
      char local[24];
      BSActorPathingMessage *heap;
    } storage;
    BSTArrayBase count;
    void Add(const BSActorPathingMessage &m) {
      struct {
        void *table;
        Messages *allocator;
      } functor = {DAT_142c6ca70, this};

      unsigned i =
          count.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                 capacity & 0x7fffffff, sizeof(m));
      if (i != ~0u) {
        BSActorPathingMessage *data = (capacity & 0x80000000u)
                                          ? reinterpret_cast<BSActorPathingMessage *>(storage.local)
                                          : storage.heap;
        new (data + i) BSActorPathingMessage(m);
      }
    }
  } MessagesA;
  BSSpinLock MessagesALock;
};

class PathManagerImpl {
public:
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue> &);
};

class BSPathing {
public:
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSPathingSolution> &);
};

extern BSPathing *DAT_1458ceb18;
struct PathingDefaults {
  char state[48];
  BSTSmartPointer<BSPathingSolution> failedSolution;
};

extern PathingDefaults *DAT_146593dc0;
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;
// The queued failure path calls the out-of-line assignment operator.
extern const SolutionPtr &FUN_14000d7d0(SolutionPtr *self, const SolutionPtr &aRhs);

struct BSPrecisionTimer {
  long long iStartTime, iTargetTime;
};

struct BSPerformanceTimer {};

class BSPathManager {
public:
  PathManagerImpl *pImpl;
  BSPrecisionTimer UpdateTimer;
  BSPerformanceTimer PerformanceTimer;
  bool bForceImmediate;
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue> &, bool);
};

// src: PC_PDB_2019 0x1424a4ab0
bool BSPathManager::BuildPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSActorPathingMessageQueue> &aspMessageQueue,
                              bool abQueueIfPossible) {
  MemoryContext context;
  bool success = true;
  if (DAT_1438a3950) {
    CellRef start(aspRequest.pPtr->Start.Location);
    BSPathingCell *goal = FUN_142489a50(&aspRequest.pPtr->Goal.Location).pPtr;
    if (goal)
      goal->AddRef();
    success = start.pPtr &&
              (start.pPtr->IsExterior() ||
               (!start.pPtr->IsExterior() && goal && goal->IsExterior()) || start.pPtr == goal);
    if (goal)
      goal->Release();
  }

  if (success) {
    if (DAT_1438a3938 && abQueueIfPossible && !bForceImmediate &&
        !aspRequest.pPtr->SearchParameters.Test(9)) {
      success = pImpl->BuildPath(aspRequest, aspMessageQueue);
      if (!success) {
        BSActorPathingMessage message;
        message.request = aspRequest;
        FUN_14000d7d0(&message.solution, DAT_146593dc0->failedSolution);
        aspMessageQueue.pPtr->Push(message);
      }
    } else {
      BSTSmartPointer<BSPathingSolution> spsolution(new BSPathingSolution);
      BSActorPathingMessage message;
      message.request = aspRequest;
      message.solution = spsolution;
      message.type = DAT_1458ceb18->BuildPath(aspRequest, spsolution) ? 0 : 1;
      {
        BSActorPathingMessageQueue *queue = aspMessageQueue.pPtr;
        BSAutoLock<BSSpinLock> guard(queue->MessagesALock);
        queue->MessagesA.Add(message);
      }
      success = true;
    }
  }
  return success;
}
}   // namespace f4m_1424a4ab0
