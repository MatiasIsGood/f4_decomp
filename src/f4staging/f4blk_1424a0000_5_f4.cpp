// src/f4staging/f4blk_1424a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>

// @f4 0x1424a5090
namespace f4m_1424a5090 {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::RequestPause  // src: modding community (Buffout 4 PDB)
    void FUN_1424a79b0();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void RequestPause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::RequestPause()
{
    MemoryContextScope context(74);
    impl->FUN_1424a79b0();
}
}   // namespace f4m_1424a5090

// @f4 0x1424a50e0
namespace f4m_1424a50e0 {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::Pause  // src: modding community (Buffout 4 PDB)
    void FUN_1424a7a40();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void Pause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::Pause()
{
    MemoryContextScope context(74);
    impl->FUN_1424a7a40();
}
}   // namespace f4m_1424a50e0

// @f4 0x1424a5150
namespace f4m_1424a5150 {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::Resume  // src: modding community (Buffout 4 PDB)
    void FUN_1424a7b10();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void Resume();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::Resume()
{
    MemoryContextScope context(74);
    impl->FUN_1424a7b10();
}
}   // namespace f4m_1424a5150

// @f4 0x1424a51c0
namespace f4m_1424a51c0 {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::CancelCurrentPathsAndPause  // src: modding community (Buffout 4 PDB)
    void FUN_1424a7c30();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void CancelCurrentPathsAndPause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::CancelCurrentPathsAndPause()
{
    MemoryContextScope context(74);
    impl->FUN_1424a7c30();
}
}   // namespace f4m_1424a51c0

// @f4 0x1424a5210
namespace f4m_1424a5210 {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::CompleteAllBackgroundPaths  // src: modding community (Buffout 4 PDB)
    void FUN_1424a7ec0();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void CompleteAllBackgroundPaths();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::CompleteAllBackgroundPaths()
{
    MemoryContextScope context(74);
    impl->FUN_1424a7ec0();
}
}   // namespace f4m_1424a5210

// @f4 0x1424a5820
namespace f4m_1424a5820 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 74; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
};

class BSPathingSolution {
public:
    long uiRefCount;
    unsigned char pathData[0xb0 - sizeof(long)];
    BSPathingSolution();
    ~BSPathingSolution();
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer(T *p) : pPtr(p) {
        if (p) _InterlockedIncrement(&p->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->uiRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->uiRefCount))
            delete pPtr;
    }
    const BSTSmartPointer &operator=(T *);
};
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;

class BSPathing {
public:
    bool BuildPath(const RequestPtr &, const SolutionPtr &);
};
extern BSPathing *DAT_1458ceb18;

enum PathResult { PathFound, PathFailed };
class BSActorPathingMessage {
public:
    PathResult msgType;
    RequestPtr spRequest;
    SolutionPtr spSolution;
    BSActorPathingMessage(PathResult type, const RequestPtr &request, const SolutionPtr &solution)
        : msgType(type), spRequest(request), spSolution(solution) {}
};

class BSActorPathingMessageQueue {
    typedef BSTSmallArrayHeapAllocator<24> Storage;
    // The high bit selects storage inside the array for a single message.
    struct MessageBuffer {
        unsigned capacity;
        union {
            BSActorPathingMessage *heap;
            unsigned char local[24];
        };
    };
    long uiRefCount;
    BSTArray<BSActorPathingMessage, Storage> messages;
    BSSpinLock lock;
public:
    __forceinline void Push(const BSActorPathingMessage &message) {
        BSAutoLock<BSSpinLock> guard(lock);
        Append(messages, message);
    }
    static __forceinline void Append(
        BSTArray<BSActorPathingMessage, Storage> &queue,
        const BSActorPathingMessage &message) {
        MessageBuffer &buffer = *reinterpret_cast<MessageBuffer *>(queue.ExtendedBuffer);
        BSTArrayAllocatorFunctor<Storage> allocator(&queue);
        unsigned index = queue.AddUninitialized(
            allocator, buffer.capacity & 0x7fffffff, sizeof(BSActorPathingMessage));
        if (index != ~0u) {
            BSActorPathingMessage *data = buffer.capacity & 0x80000000 ?
                reinterpret_cast<BSActorPathingMessage *>(buffer.local) : buffer.heap;
            new (data + index) BSActorPathingMessage(message);
        }
    }
};

class PathingTaskData;
typedef BSTSmartPointer<PathingTaskData> TaskPtr;
struct PathManagerMessage {
    TaskPtr task;
    PathResult type;
    PathManagerMessage(const TaskPtr &p, PathResult result) : task(p), type(result) {}
};
class PathManagerImpl {
    unsigned char Server[120];
    BSSpinLock TaskletsCompleteQueueLock;
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;
    unsigned eState, iPauseRetryCount;
    BSSpinLock TaskCountLock;
    unsigned iCurrentTaskCount;
public:
    bool bCancelPaths;
    bool TaskTryLock();
    void TaskUnlock();
    __forceinline void Push(const PathManagerMessage &message) {
        BSAutoLock<BSSpinLock> guard(TaskletsCompleteQueueLock);
        Append(TaskletsCompleteQueue, message);
    }
    static __forceinline void Append(
        BSTArray<PathManagerMessage, BSTArrayHeapAllocator> &queue,
        const PathManagerMessage &message) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&queue);
        unsigned index = queue.AddUninitialized(
            allocator, queue.capacity, sizeof(PathManagerMessage));
        if (index != ~0u)
            new (static_cast<PathManagerMessage *>(queue.data) + index) PathManagerMessage(message);
    }
};

class BSPathManager;
extern BSPathManager DAT_1458cd0a8;
extern unsigned DAT_1458cd0c8;
extern void DAT_142b51850();  // Registered at exit when the path manager initializes.
class BSPathManager {
public:
    PathManagerImpl *pImpl;
    unsigned __int64 updateStart, updateTarget;
    bool bPaused, bForceImmediate;
    static BSPathManager *QInstance();
    static __forceinline BSPathManager &Instance() {
        if (!(DAT_1458cd0c8 & 1)) {
            DAT_1458cd0c8 |= 1;
            DAT_1458cd0a8.updateStart = 0;
            DAT_1458cd0a8.updateTarget = 0;
            DAT_1458cd0a8.bForceImmediate = false;
            DAT_1458cd0a8.pImpl = 0;
            atexit(DAT_142b51850);
        }
        return DAT_1458cd0a8;
    }
};

class PathingTaskData {
public:
    long uiRefCount;
    RequestPtr spRequest;
    SolutionPtr spSolution;
    struct IPathBuilder *pPathBuilder;
    PathingTaskData *pNext;
    BSSpinLock RayCastLock;
    BSTArray<struct BSRayCastPathRequest *, BSTArrayHeapAllocator> RayCastRequests;
    BSTArray<struct BSRayCastPath *, BSTArrayHeapAllocator> RayCastPaths;
    BSActorPathingMessageQueue *spMessageQueue;
    bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding, bAttachFailed, bFirstOfJobBatch;
    ~PathingTaskData();
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
    __forceinline void Complete(PathResult type) {
        TaskPtr task(this);
        PathManagerMessage message(task, type);
        BSPathManager::QInstance()->pImpl->Push(message);
    }
    __forceinline void Report(PathResult type) {
        {
            BSActorPathingMessage message(type, spRequest, spSolution);
            spMessageQueue->Push(message);
        }
        Complete(type);
    }
    void Process();
};

// src: PC_PDB_2019 0x1424a5820
void PathingTaskData::Process() {
    MemoryContext context;
    BSPathManager::Instance();
    if (!bRunning && !BSPathManager::Instance().pImpl->TaskTryLock()) {
        if (BSPathManager::Instance().pImpl->bCancelPaths) {
            {
                BSActorPathingMessage message(PathFailed, spRequest, spSolution);
                spMessageQueue->Push(message);
            }
            Complete(PathFailed);
        } else {
            bYielding = true;
        }
    } else {
        bRunning = true;
        spSolution = new BSPathingSolution;
        bool success = DAT_1458ceb18->BuildPath(spRequest, spSolution);
        if (!bWaitingForRayCasts && !bWaitingForHavokPath) {
            if (success) {
                if (bYielding)
                    bYielding = false;
                Report(PathFound);
            } else {
                Report(PathFailed);
            }
            BSPathManager::Instance().pImpl->TaskUnlock();
            bRunning = false;
        }
    }
    BSPathManager::Instance();
}
}   // namespace f4m_1424a5820
