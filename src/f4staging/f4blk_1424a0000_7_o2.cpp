// src/f4staging/f4blk_1424a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "BSNonReentrantSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1424a7570
namespace f4m_1424a7570 {
extern "C" bool FUN_1424a7570(void* self, uint32_t a2, uint8_t flag)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    void** obj;
    if (flag) {
        obj = reinterpret_cast<void**>(p + 0x100);
    } else {
        obj = reinterpret_cast<void**>(p + 0x2E00);
    }
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    fn(obj);
    return true;
}
}   // namespace f4m_1424a7570

// @f4 0x1424a75b0
namespace f4m_1424a75b0 {
extern "C" bool FUN_1424a75b0(void* self, uint32_t unused, bool flag)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    if (flag) {
        p += 0x100;
    } else {
        p += 0x2E00;
    }
    void** vtbl = *reinterpret_cast<void***>(p);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[1]);
    fn(p);
    return true;
}
}   // namespace f4m_1424a75b0

// @f4 0x1424a79b0
namespace f4m_1424a79b0 {
// Under the object's spin lock (+0xb0): an idle state (0) becomes 1 (clearing the following word), state 3
// becomes 2; the request counter (+0xb8) is bumped either way. Real names unknown.

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();   // BSSpinLock::Lock

// Holds a BSSpinLock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock1424a79b0
{
    BSAutoLock1424a79b0(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock1424a79b0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct StatefulObject1424a79b0
{
    void Request();

    char unk00[0x98];
    int32_t state;        // 98
    int32_t stateData;    // 9c
    char unka0[0xb0 - 0xa0];
    BSSpinLock lock;      // b0
    int32_t requests;     // b8
};

void StatefulObject1424a79b0::Request()
{
    BSAutoLock1424a79b0 locker(&lock);
    switch (state) {
    case 0:
        state = 1;
        stateData = 0;
        break;
    case 3:
        state = 2;
        break;
    }
    ++requests;
}
}   // namespace f4m_1424a79b0

// @f4 0x1424a7a40
namespace f4m_1424a7a40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1424a7a40
{
    explicit BSAutoLock_1424a7a40(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1424a7a40() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Worker_1424a7a40
{
    void FUN_1424a7a40() throw();
    void FUN_1424a79b0() throw();
    void FUN_1424a7260(void* arg) throw();

    char pad00[0x98];
    int state;              // 0x98
    char pad9c[0xb0 - 0x9c];
    BSSpinLock lock;        // 0xb0
};

struct Spinner_1424a7a40
{
    Spinner_1424a7a40() : count(0) {}
    void Yield()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

void Worker_1424a7a40::FUN_1424a7a40() throw()
{
    BSAutoLock_1424a7a40 guard(&lock);
    FUN_1424a79b0();
    Spinner_1424a7a40 spinner;
    while (state != 2)
    {
        FUN_1424a7260(0);
        spinner.Yield();
    }
}
}   // namespace f4m_1424a7a40

// @f4 0x1424a7b10
namespace f4m_1424a7b10 {
// Holds the spin lock for its scope.
struct BSAutoLock_1424a7b10
{
    explicit BSAutoLock_1424a7b10(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1424a7b10() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

void FUN_1424a7260(void* self, int arg) throw();

// Backs off while waiting: yields the time slice for the first 10000 spins, then sleeps 1 ms each time.
struct SpinWait_1424a7b10
{
    SpinWait_1424a7b10() throw() : spins(0) {}
    void Yield() throw()
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t spins;
};

struct Object_1424a7b10
{
    bool FUN_1424a7b10();

    char pad00[0x98];
    int state;         // 0x98
    char pad9c[0xb0 - 0x9c];
    BSSpinLock lock;            // 0xb0
    int refCount;               // 0xb8
};

bool Object_1424a7b10::FUN_1424a7b10()
{
    BSAutoLock_1424a7b10 guard(&lock);
    bool last = --refCount == 0;
    if (last)
    {
        switch (state)
        {
        case 1:
            state = 0;
            break;
        case 2:
            state = 3;
            break;
        }
        SpinWait_1424a7b10 wait;
        while (state != 0)
        {
            FUN_1424a7260(this, 0);
            wait.Yield();
        }
    }
    return last;
}
}   // namespace f4m_1424a7b10

// @f4 0x1424a7c30
namespace f4m_1424a7c30 {
extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void* hEvent);
__declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
}

class BSPathingRequest;

void FUN_141b109b0(BSReadWriteLock* self);   // LockForWrite
void FUN_141b10c00(BSReadWriteLock* self);   // UnlockWrite

template <class T>
struct BSAutoLockSpinPolicy {
    static void Lock(T& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange((long*)(&arLock.uiLock), 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    static void Unlock(T& arLock)
    {
        _mm_mfence();
        _InterlockedExchange((long*)(&arLock.uiLock), 0);
    }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { FUN_141b109b0(&arLock); }
    static void Unlock(T& arLock) { FUN_141b10c00(&arLock); }
};

class PathingTaskData
{
public:
    ~PathingTaskData();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    void Process();
    unsigned int uiRefCount;
    PathingTaskData* pNext;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement((long*)(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement((long*)(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement((long*)(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue,
        Stop
    };
}

namespace
{
    struct ClearDataMapFunctor
    {
        BSContainer::ForEachResult operator()(BSPathingRequest* apRequest, const BSTSmartPointer<PathingTaskData>& aspData);
    };
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 BSTHashMap<BSPathingRequest *,BSTSmartPointer<PathingTaskData>> (BSTScatterTableBase layout)
class RequestDataMap
{
public:
    typedef BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTScatterTableDefaultKVStorage> Entry;

    template <class Functor>
    __forceinline void KillTable(Functor& aFunctor, bool abFreeMemory)
    {
        Entry* entry = pTable;
        if (entry)
        {
            for (unsigned remaining = uiSize; remaining--; ++entry)
            {
                if (entry->pNext)
                {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->~Entry();
                }
            }
            if (abFreeMemory)
            {
                MemoryManager::Instance().Deallocate(pTable, false);
                uiSize = 0;
                pTable = 0;
            }
        }
        else
            uiSize = 0;
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    unsigned __int64 uiHashPad;   // +00
    unsigned int uiPad08;         // +08
    unsigned int uiSize;          // +0C
    unsigned int uiFree;          // +10
    unsigned int uiLastFree;      // +14
    Entry* pTerminator;           // +18
    unsigned __int64 uiAllocPad;  // +20
    Entry* pTable;                // +28
};

namespace
{
    struct PathManagerServer
    {
        // BSThread base (0x00-0x50)
        void* pThreadVtbl;              // 0x00
        void* pCSDebugInfo;             // 0x08 (CRITICAL_SECTION)
        long lCSLockCount;              // 0x10
        long lCSRecursionCount;         // 0x14
        void* hCSOwningThread;          // 0x18
        void* hCSLockSemaphore;         // 0x20
        unsigned __int64 uiCSSpinCount; // 0x28
        void* hThread;                  // 0x30
        void* hMainThread;              // 0x38
        unsigned int uiThreadID;        // 0x40
        unsigned int uiMainThreadID;    // 0x44
        bool bInitialized;              // 0x48
        PathingTaskData* pTaskHead;
        PathingTaskData** ppTaskTail;
        void* hWakeEvent;           // 0x60
        void* hCompletionEvent;     // 0x68
        BSNonReentrantSpinLock kTaskLock;
        bool bAttachOpen;           // 0x74

        void WaitForCompletion(bool abPoll)
        {
            if (abPoll)
            {
                BSTSmartPointer<PathingTaskData> spTask;
                bool bHasTask;
                do
                {
                    {
                        BSAutoLock<BSNonReentrantSpinLock, BSAutoLockSpinPolicy> kLocker(kTaskLock);
                        PathingTaskData* pTask = pTaskHead;
                        bHasTask = pTask != 0;
                        spTask = pTask;
                        if (bHasTask)
                        {
                            _InterlockedDecrement((long*)(&pTask->uiRefCount));
                            if (pTask->pNext)
                            {
                                pTaskHead = pTask->pNext;
                            }
                            else
                            {
                                pTaskHead = 0;
                                ppTaskTail = &pTaskHead;
                            }
                        }
                    }
                    if (bHasTask)
                        spTask->Process();
                } while (bHasTask);
            }
            else
            {
                WaitForSingleObjectEx(hCompletionEvent, 0xFFFFFFFF, 0);
            }
        }
        void OpenAttach()
        {
            if (!bAttachOpen)
            {
                ResetEvent(hCompletionEvent);
                bAttachOpen = true;
            }
        }
    };
}

// BSTArray<PathManagerMessage,BSTArrayHeapAllocator> (0x18)
struct PathManagerMessageArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256> (0x2D00, 128-byte aligned)
struct __declspec(align(128)) PathQueue
{
    void* pQueueVtbl;                   // 0x00
    BSSpinLock kQueueLock;              // 0x08
    char cQueueBuffer[0x2D00 - 0x20];   // 0x10, the static queue storage
    unsigned int uiNumEntries;          // 0x2CF0
    unsigned int uiPushIndex;           // 0x2CF4
    unsigned int uiPopIndex;            // 0x2CF8
};

class PathManagerImpl
{
public:
    enum PATH_MANAGER_STATE
    {
        RUNNING,
        PAUSE_REQUESTED,
        PAUSED
    };

    void CancelCurrentPathsAndPause() throw();

private:
    void ProcessTaskletMessages();

    PathManagerServer Server;                 // 0x00
    BSSpinLock TaskletsCompleteQueueLock;     // 0x78
    PathManagerMessageArray TaskletsCompleteQueue;// 0x80
    PATH_MANAGER_STATE eState;                // 0x98
    unsigned int iPauseRetryCount;            // 0x9C
    BSSpinLock TaskCountLock;                 // 0xA0
    unsigned int iCurrentTaskCount;           // 0xA8
    bool bCancelPaths;                        // 0xAC
    BSSpinLock UpdateSpinLock;                // 0xB0
    unsigned int uiRequestPauseCount;         // 0xB8
    PathQueue PathsToDraw;                    // 0x100
    PathQueue PathsToRemove;                  // 0x2E00
    BSReadWriteLock RequestDataMapLock;       // 0x5B00
    RequestDataMap RequestToTaskletDataMap;   // 0x5B08
};

// src: PC_PDB_2019 0x1424a7c30
void PathManagerImpl::CancelCurrentPathsAndPause() throw()
{
    BSAutoLock<BSSpinLock> kUpdateLock(UpdateSpinLock);

    Server.bAttachOpen = false;
    SetEvent(Server.hWakeEvent);
    bCancelPaths = true;
    Server.WaitForCompletion(false);
    ProcessTaskletMessages();

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kMapLock(RequestDataMapLock);
        ClearDataMapFunctor kFunctor;
        RequestToTaskletDataMap.KillTable(kFunctor, false);
    }

    ++uiRequestPauseCount;
    eState = PAUSE_REQUESTED;
    struct RetryBox { unsigned int v; } retryBox; retryBox.v = 0;
    TaskCountLock.Lock();
    while (iCurrentTaskCount > 0)
    {
        TaskCountLock.Unlock();
        if (retryBox.v < 10000)
        {
            ++retryBox.v;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
        BSSpinLock& rTaskLock = TaskCountLock;
        unsigned int uiThread = GetCurrentThreadId();
        if (rTaskLock.owningThread == uiThread)
        {
            _InterlockedIncrement((long*)(&rTaskLock.lockCount));
        }
        else
        {
            struct SpinBox { unsigned int v; } spinBox; spinBox.v = 0;
            while (_InterlockedCompareExchange((long*)(&rTaskLock.lockCount), 1, 0) != 0)
            {
                if (spinBox.v < 10000)
                {
                    ++spinBox.v;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
            rTaskLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    eState = PAUSED;
    TaskCountLock.Unlock();

    bCancelPaths = false;
    Server.OpenAttach();
}
}   // namespace f4m_1424a7c30

// @f4 0x1424a7f60
namespace f4m_1424a7f60 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1424a7f60 {
    uint8_t unk00[0x98];
    uint32_t val98;
    uint32_t unk9c;
    BSSpinLock lock;
    uint32_t count;
};

bool FUN_1424a7f60(Obj_1424a7f60* self) {
    LockGuard guard(&self->lock);
    bool empty = (self->val98 == 0);
    if (empty) {
        ++self->count;
    }
    return empty;
}
}   // namespace f4m_1424a7f60

// @f4 0x1424a7fe0
namespace f4m_1424a7fe0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1424a7fe0 {
    uint8_t unk00[0xa0];
    BSSpinLock lock;
    int32_t count;
};

void FUN_1424a7fe0(Obj_1424a7fe0* self) {
    LockGuard guard(&self->lock);
    --self->count;
}
}   // namespace f4m_1424a7fe0
