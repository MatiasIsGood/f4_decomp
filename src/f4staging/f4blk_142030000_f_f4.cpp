// src/f4staging/f4blk_142030000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14203f370
namespace f4m_14203f370 {
namespace Scaleform
{

typedef uintptr_t   UPInt;
// The thread identifier as the system hands it out.
typedef void*       ThreadId;

// The Windows SDK headers are not available here, so the kernel32 entry point
// used by the thread list is declared by hand.
extern "C"
{
    __declspec(dllimport) unsigned GetCurrentThreadId();
}

// Stat id of the default Scaleform allocation overrides.
enum { Stat_Default_Mem = 2 };

// The heap interface as the game build lays it out: the allocation entry of the
// vtable sits at offset 0x50.
class MemoryHeap
{
public:
    virtual         ~MemoryHeap();

    virtual void    CreateArena(unsigned arena, void* sysAlloc);
    virtual void    DestroyArena(unsigned arena);
    virtual bool    ArenaIsEmpty(unsigned arena);

    virtual MemoryHeap* CreateHeap(const char* name);

    virtual void    SetLimitHandler(void* handler);
    virtual void    SetLimit(UPInt newLimit);

    virtual void    AddRef();
    virtual void    Release();

    virtual void*   Alloc(UPInt size, const void* info);
    virtual void*   Alloc(UPInt size, UPInt align, const void* info);
    virtual void*   Realloc(void* oldPtr, UPInt newSize);
    virtual void    Free(void* ptr);
};

// The global heap the allocation overrides go through; unnamed in the symbol map.
extern "C" extern MemoryHeap* DAT_146577eb0;

// Allocation overrides shared by the Scaleform objects.
template <int StatId>
class NewOverrideBase
{
public:
    static void* operator new(size_t size)      { return DAT_146577eb0->Alloc(size, 0); }
    static void  operator delete(void* ptr)     { DAT_146577eb0->Free(ptr); }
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

// A waitable object can notify registered handlers when its wait is finished.
class Waitable : public RefCountBase
{
public:
    // Wait handler type
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array and lock are allocated in a separate ref-counted object
    // so that their lifetime can be extended past the waitable object.
    struct HandlerArray;

    // A pointer to handler array, only allocated if the 'enabled' flag was
    // passed in a constructor.
    HandlerArray*   pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class Mutex;
class MutexImpl;
class Thread;

// Mutual-exclusion lock that also serves as a waitable object.
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;

    // Internal mutex structures
    MutexImpl*  pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    // Locking functions
    void    DoLock();
    bool    TryLock();
    void    Unlock();
    bool    IsLockedByAnotherThread();

    // Locker class, used for automatic locking
    class Locker
    {
    public:
        Mutex*  pMutex;

        Locker(Mutex* pmutex)   { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()               { pMutex->Unlock(); }
    };

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class WaitConditionImpl;

// Condition variable bound to a mutex; waiting releases the mutex.
class WaitCondition : public NewOverrideBase<Stat_Default_Mem>
{
    WaitConditionImpl*  pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    void    Wait(Mutex* pm = 0);
    bool    WaitWithTimeout(unsigned milliseconds, Mutex* pm = 0);
    void    Notify();
};

// Set of hashable pointers; the buckets live in a block the set allocates, so
// an empty set is just a null bucket pointer.
template <class T, class HashOp>
class HashSet
{
    void*   pSlots;

public:
    HashSet()   { pSlots = 0; }
};

// Used to track all created threads.
class ThreadList : public NewOverrideBase<Stat_Default_Mem>
{
    // Hash the pointer itself; threads are aligned, so the low bits carry
    // no information.
    struct ThreadHashOp
    {
        UPInt operator() (const Thread* ptr)
            { return (reinterpret_cast<UPInt>(ptr) >> 6) ^ reinterpret_cast<UPInt>(ptr); }
    };

    HashSet<Thread*, ThreadHashOp>  ThreadSet;
    Mutex                           ThreadMutex;
    WaitCondition                   ThreadsEmpty;
    // Track the root thread that created us.
    ThreadId                        RootThreadId;

    void    addThread(Thread* pthread);
    void    removeThread(Thread* pthread);
    void    finishAllThreads();

public:
    ThreadList()
        { RootThreadId = reinterpret_cast<ThreadId>(GetCurrentThreadId()); }
    ~ThreadList() { }

    static void AddRunningThread(Thread* pthread);
};

// The list of running threads; only the root thread creates or waits on it.
// Unnamed in the symbol map.
extern "C" extern ThreadList* volatile DAT_146577490;

// src: PC_PDB_2019 0x14203f370
void ThreadList::AddRunningThread(Thread* pthread)
{
    // Non-atomic creation ok since only the root thread gets here.
    if (!DAT_146577490)
        DAT_146577490 = new ThreadList;

    DAT_146577490->addThread(pthread);
}

}
}   // namespace f4m_14203f370

// @f4 0x14203f720
namespace f4m_14203f720 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ThreadsWinAPI.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203f720

namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    typedef T ET;
    typedef InterlockTPtr InterlockETPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
    inline static bool  CompareAndSet_NoSync(T* p, T c, T val)  { return _InterlockedCompareExchange((InterlockETPtr)p, (ET)val, (ET)c) == (ET)c; }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync    O_FullSync;
    inline static O_T   ExchangeAdd_Sync(O_T* p, O_T val)             { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
    inline static bool  CompareAndSet_Sync(O_T* p, O_T c, O_T val)    { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::CompareAndSet_NoSync(p,c,val); }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_Sync(C* p, C val)          { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    inline static bool  CompareAndSet_Sync(C* p, C c, C val)   { C2T_union u,cu; u.c = val; cu.c = c; return Ops::CompareAndSet_Sync((PT)p, cu.t, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline bool  CompareAndSet_Sync(T c, T val)     { return Ops::CompareAndSet_Sync(&Value, c, val); }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_Sync(T val)            { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T operator ++ (int)   { return ExchangeAdd_Sync((T)1); }
    T operator &= (T arg)
    {
        T comp, newVal;
        do {
            comp   = this->Value;
            newVal = comp & arg;
        } while(!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
    T operator |= (T arg)
    {
        T comp, newVal;
        do {
            comp   = this->Value;
            newVal = comp | arg;
        } while(!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        AtomicInt<SInt32>       RefCount;
        void    AddRef()    { RefCount++; }
         void  Release();
         void  CallWaitHandlers();
    };
    HandlerArray*      pHandlers;
public:
    class  CallableHandlers
    {
        friend class Waitable;
        Ptr<HandlerArray>  pArray;
    public:
        inline void         CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };
    inline  void            GetCallableHandlers(CallableHandlers *ph) { if (pHandlers) ph->pArray = pHandlers; }
};
class Thread : public Waitable, public AcquireInterface
{
public:
    typedef int (*ThreadFn)(Thread *pthread, void* h);
    ThreadFn    ThreadFunction;
    void*       UserHandle;
protected:
    AtomicInt<UInt32>   ThreadFlags;
    void                FinishAndRelease();
};
}
namespace Scaleform {
void    Thread::FinishAndRelease()
{
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    ThreadFlags &= (UInt32)~(0x01);
    ThreadFlags |= 0x02;
    Release();
    handlers.CallWaitHandlers();
}
}
}   // namespace f4m_14203f720
