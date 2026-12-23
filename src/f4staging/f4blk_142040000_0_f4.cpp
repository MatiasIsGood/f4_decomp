// src/f4staging/f4blk_142040000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x142040310
namespace f4m_142040310 {
namespace Scaleform
{

// 32-bit signed integer used by the atomic helpers.
typedef long SInt32;

// Stat id of the default Scaleform allocation overrides.
enum { Stat_Default_Mem = 2 };

// Allocation overrides shared by the Scaleform objects.
template <int StatId>
class NewOverrideBase
{
};

// System release calls of the synchronization objects.
extern "C"
{
    __declspec(dllimport) int ReleaseMutex(void* hMutex);
    __declspec(dllimport) int ReleaseSemaphore(void* hSemaphore, int releaseCount,
                                               int* pPreviousCount);
}

// Ref-counted pointer: AddRefs the assigned object, Releases the replaced one.
template <class C>
class Ptr
{
protected:
    C*  pObject;

public:
    Ptr() : pObject(0)
        { }
    ~Ptr()
        { if (pObject) pObject->Release(); }

    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }

    C& operator * () const      { return *pObject; }
    C* operator -> () const     { return pObject; }

    operator C* () const        { return pObject; }
};

// Atomic integer; its operations use lock-prefixed instructions.
template <class T>
class AtomicInt
{
public:
    volatile T  Value;

    T ExchangeAdd_Sync(T val)       { return _InterlockedExchangeAdd(&Value, val); }

    T operator ++ (int)             { return ExchangeAdd_Sync((T)1); }
};

class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Mutex;

// A waitable object can notify registered handlers when its wait is finished.
class Waitable : public RefCountBase
{
public:
    // Wait handler type
    typedef void (*WaitHandler)(void* pdata);

protected:
    class HandlerStruct
    {
    public:
        WaitHandler Handler;
        void*       pUserData;

        HandlerStruct()
            { Handler = 0; pUserData = 0; }
        HandlerStruct(WaitHandler h, void* pd)
            { Handler = h; pUserData = pd; }
    };

    // Handler array and lock are allocated in a separate ref-counted object
    // so that their lifetime can be extended past the waitable object in case
    // other threads are still executing wait handlers.
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        AtomicInt<SInt32>   RefCount;

        HandlerArray() { RefCount.Value = 1; }

        void    AddRef()    { RefCount++; }
        // Decrement ref count. This needs to be thread-safe, since
        // a different thread could have also decremented the ref count.
        void    Release();

        // Calls all of the installed handlers during a lock.
        void    CallWaitHandlers();
    };

    // A pointer to handler array, only allocated if the 'enabled' flag was
    // passed in a constructor.
    HandlerArray*   pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    // A handle used to access wait handlers after the waitable has been
    // signaled and thus can not be accessed directly.
    class CallableHandlers
    {
        friend class Waitable;
        Ptr<HandlerArray>   pArray;

    public:
        CallableHandlers() { }
        // Calls handlers in a handle.
        void    CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };

    inline void GetCallableHandlers(CallableHandlers* ph)
        { if (pHandlers) ph->pArray = pHandlers; }

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class WaitConditionImpl;

// Interface used internally in a mutex, for a thread that already owns it.
class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    // Mutex we belong to
    Mutex*  pMutex;

    Mutex_AreadyLockedAcquireInterface()
        { pMutex = 0; }

    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Interface - no implementation
    virtual void AddRef()                       { }
    virtual void Release(unsigned flags)        { (void)flags; }
};

// Internal mutex implementation structure.
class MutexImpl : public NewOverrideBase<Stat_Default_Mem>
{
    // System mutex or semaphore
    void*               hMutexOrSemaphore;
    bool                Recursive;
    volatile unsigned   LockCount;

    Mutex_AreadyLockedAcquireInterface  AreadyLockedAcquire;

    friend class WaitConditionImpl;

public:
    // Locking functions
    void    Unlock(Mutex* pmutex);
};

class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;

    // Internal mutex structures
    MutexImpl*  pImpl;

public:
    void    DoLock();
    bool    TryLock();
    void    Unlock();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x142040310
void MutexImpl::Unlock(Mutex* pmutex)
{
    unsigned lockCount;
    LockCount--;
    lockCount = LockCount;

    // At this point handlers, if any, MUST already be created and lazy
    // initialization for pHandlers can not be used. To address this, we allow
    // an optional handler enable flag to be passed in the constructor.
    Mutex::CallableHandlers handlers;
    pmutex->GetCallableHandlers(&handlers);

    // Release and notify waitable objects
    if ((Recursive ? ReleaseMutex(hMutexOrSemaphore) :
                     ReleaseSemaphore(hMutexOrSemaphore, 1, NULL)) != 0)
    {
        // Call wait handlers indirectly here in case the owner destroys the
        // mutex after finishing the wait on it.
        if (lockCount == 0)
            handlers.CallWaitHandlers();
    }
}

}
}   // namespace f4m_142040310

// @f4 0x142040730
namespace f4m_142040730 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable ? pTable->EntryCount : 0; }

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key);

        TableType* pTable;
    };

    class Mutex;
    class Thread;

    class MutexImpl
    {
    public:
        void DoLock()
        {
            if (::WaitForSingleObject(hMutexOrSemaphore, INFINITE) != WAIT_OBJECT_0)
                return;
            LockCount++;
        }
        void Unlock(Mutex* pmutex);

        HANDLE hMutexOrSemaphore;
        bool Recursive;
        unsigned LockCount;
    };

    // stand-in: only the implementation pointer is reached here
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock() { pImpl->DoLock(); }
        void Unlock() { pImpl->Unlock(this); }

        void* unk00[4];
        MutexImpl* pImpl;
    };

    class WaitConditionImpl
    {
    public:
        struct EventPoolEntry
        {
            HANDLE hEvent;
            EventPoolEntry* pNext;
            EventPoolEntry* pPrev;
        };

        void Notify()
        {
            ::EnterCriticalSection(&WaitQueueLoc);
            EventPoolEntry* pentry = pQueueHead;
            if (pentry)
            {
                if (pQueueHead->pNext)
                {
                    pQueueHead = pentry->pNext;
                    pQueueHead->pPrev = 0;
                }
                else
                {
                    pQueueHead = 0;
                    pQueueTail = 0;
                }
                ::SetEvent(pentry->hEvent);
            }
            ::LeaveCriticalSection(&WaitQueueLoc);
        }

        CRITICAL_SECTION WaitQueueLoc;
        char unk28[8];
        EventPoolEntry* pQueueHead;
        EventPoolEntry* pQueueTail;
    };

    class WaitCondition
    {
    public:
        void Notify() { pImpl->Notify(); }

        WaitConditionImpl* pImpl;
    };

    class ThreadList
    {
    public:
        struct ThreadHashOp
        {
            UPInt operator()(const Thread* ptr) const { return (UPInt)ptr; }
        };

    private:
        void removeThread(Thread* pthread);

        HashSetBase<Thread*, ThreadHashOp, ThreadHashOp, AllocatorGH<Thread*, 2>, HashsetCachedEntry<Thread*, ThreadHashOp> > ThreadSet;
        Mutex ThreadMutex;
        WaitCondition ThreadsEmpty;
    };

    // src: PC_PDB_2019 0x142040730
    void ThreadList::removeThread(Thread* pthread)
    {
        Mutex::Locker lock(&ThreadMutex);
        ThreadSet.RemoveAlt(pthread);
        if (ThreadSet.GetSize() == 0)
            ThreadsEmpty.Notify();
    }
}
}   // namespace f4m_142040730
