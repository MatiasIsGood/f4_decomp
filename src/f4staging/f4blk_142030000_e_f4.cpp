// src/f4staging/f4blk_142030000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x14203e000
namespace f4m_14203e000 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Temporary (Kernel/SF_Threads.h:522).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203e000
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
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
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync    O_FullSync;
    inline static O_T   ExchangeAdd_Sync(volatile O_T* p, O_T val)             { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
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
    inline static C     ExchangeAdd_Sync(volatile C* p, C val)          { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_Sync(T val)            { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    inline T operator ++ (int)   { return ExchangeAdd_Sync((T)1); }
};
class Lock
{
public:
    ~Lock();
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
    __forceinline const Ptr<C>& operator = (C *psrc)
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() ;
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    class   HandlerStruct
    {
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;
        AtomicInt<SInt32>       RefCount;
        HandlerArrayType        Handlers;
        Lock                    HandlersLock;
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
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
};
class WaitCondition
{
public:
     void    NotifyAll();
};
class Event : public Waitable, public AcquireInterface
{
    bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;
public:
     void  SetEvent();
};
}
namespace Scaleform {
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
void    Event::SetEvent()
{
    StateMutex.DoLock();
    State       = 1;
    Temporary   = 0;
    StateWaitCondition.NotifyAll();
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    StateMutex.Unlock();
    handlers.CallWaitHandlers();
}
}
}   // namespace f4m_14203e000

// @f4 0x14203e0d0
namespace f4m_14203e0d0 {
namespace Scaleform
{

// Wait never returns for this delay value.
const unsigned SF_WAIT_INFINITE = 0xffffffff;

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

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

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// Millisecond clock, used to bound a timed wait.
class Timer
{
public:
    static unsigned GetTicksMs();
};

class MutexImpl;

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitConditionImpl;

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    // Wait on a condition: returns 1 if the condition was signaled
    bool Wait(Mutex* pmutex, unsigned delay = SF_WAIT_INFINITE);
    void Notify();
    void NotifyAll();
};

// A semaphore can be acquired by more than one thread at a time.
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    // Semaphore value, its mutex and the wait condition
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;

public:
    // Constructor/destructor
    Semaphore(int maxValue = 1, bool multiWait = 0);
    ~Semaphore();

    // Get current value and max
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const;

    // Obtains multiple value of a semaphore.
    // Returns 0 if query failed (count > max value error or timeout)
    // Delay is specified in milliseconds (1/1000 of a second).
    bool ObtainSemaphore(int count = 1, unsigned delay = SF_WAIT_INFINITE)
    {
        if (count > MaxValue)
            return 0;

        Mutex::Locker  lock(&ValueMutex);

        // If value in range, done
        if ((Value + count) <= MaxValue)
        {
            Value += count;
            return 1;
        }

        // If delay == 0, return immediately
        if (delay == 0)
            return 0;

        // If infinite wait, special loop
        if (delay == SF_WAIT_INFINITE)
        {
            while ((Value + count) > MaxValue)
                ValueWaitCondition.Wait(&ValueMutex);
            Value += count;
            return 1;
        }

        // More complicated version of wait needs to take time into account
        unsigned    adjustedDelay = delay;
        unsigned    dt = Timer::GetTicksMs();

        while(ValueWaitCondition.Wait(&ValueMutex, adjustedDelay))
        {
            // If value in range, done
            if ((Value + count) <= MaxValue)
            {
                Value += count;
                return 1;
            }

            unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
            // If time has passed, fail
            if (delta >= delay)
                break;
            adjustedDelay = delay - delta;
        }

        // Time-out occurred
        return 0;
    }

    // Release semaphore values
    // Returns success code
    bool ReleaseSemaphore(int count = 1);

    // Waitable implementation
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e0d0
bool Semaphore::TryAcquire()
{
    return ObtainSemaphore(1, 0);
}

}
}   // namespace f4m_14203e0d0

// @f4 0x14203e130
#pragma push_macro("SF_WAIT_INFINITE")
namespace f4m_14203e130 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Threads.h:574).
// src: PC_PDB_2019 0x14203e130
// Note: SF_WAIT_INFINITE is the library's own #define, copied unmodified from Src/Kernel/SF_Threads.h:42.
// Note: Semaphore::ObtainSemaphore is the library's unmodified text, Src/Kernel/SF_Threads.cpp:681-730 (kept as the second body).
#define SF_WAIT_INFINITE       0xFFFFFFFF
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
class Timer
{
public:
    static UInt32  __stdcall GetTicksMs();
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    TryAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
public:
     void  DoLock();
     void  Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};
class WaitCondition
{
public:
     bool    Wait(Mutex *pmutex, unsigned delay = 0xFFFFFFFF);
};
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;
public:
     bool  ObtainSemaphore(int count = 1, unsigned delay = 0xFFFFFFFF);
};
}
namespace Scaleform {
bool        Semaphore::ObtainSemaphore(int count, unsigned delay)
{
    if (count > MaxValue)
        return 0;

    Mutex::Locker  lock(&ValueMutex);
    
    // If value in range, done
    if ((Value + count) <= MaxValue)
    {
        Value += count;
        return 1;
    }

    // If delay == 0, return immediately
    if (delay == 0)
        return 0;

    // If infinite wait, special loop
    if (delay == SF_WAIT_INFINITE)
    {
        while ((Value + count) > MaxValue)
            ValueWaitCondition.Wait(&ValueMutex);
        Value += count;
        return 1;
    }
    
    // More complicated version of wait needs to take time into account
    unsigned    adjustedDelay = delay;
    UInt32      dt = Timer::GetTicksMs();
    
    while(ValueWaitCondition.Wait(&ValueMutex, adjustedDelay))
    {
        // If value in range, done
        if ((Value + count) <= MaxValue)
        {
            Value += count;
            return 1;
        }

        unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
        // If time has passed, fail
        if (delta >= delay)
            break;
        adjustedDelay = delay - delta;      
    }
    
    // Time-out occurred
    return 0;
}
class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
{
    Semaphore*  pSemaphore;
    int         Count;
public:
    virtual bool                TryAcquire();
};
bool        SemaphoreWaitableIncrement::TryAcquire()
{
    if (!pSemaphore) return 0;
    return pSemaphore->ObtainSemaphore(Count, 0);
}
}
}   // namespace f4m_14203e130
#pragma pop_macro("SF_WAIT_INFINITE")

// @f4 0x14203e1d0
namespace f4m_14203e1d0 {
// src: PC_PDB_2019 0x14203e1d0 (function name)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types)
// Written after the Scaleform GFx 4.3 source (Semaphore's acquire-interface override and the waitable's handler array).
// The library declares the smart pointer's operations forced inline (SF_INLINE); written as __forceinline.
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class Lock: the critical section, its destructor)
    class Lock
    {
    public:
        ~Lock();

        uint8_t cs[0x28];
    };

    // src: PDB 1.10.155 (class Mutex, size 0x28; the lock and unlock calls)
    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        uint8_t unknown000[0x28];
    };

    // src: PDB 1.10.155 (class WaitCondition: one implementation pointer)
    class WaitCondition
    {
    public:
        void Notify();
        void NotifyAll();

        void* pImpl;
    };

    // src: PDB 1.10.155 (class template Ptr)
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class AcquireInterface, the acquire virtuals)
    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
        virtual bool TryAcquireCommit();
        virtual bool TryAcquireCancel();
    };

    // src: PDB 1.10.155 (struct HandlerStruct, a handler and its user data)
    struct HandlerStruct
    {
        void (*Handler)(void*);
        void* pUserData;
    };

    // src: PDB 1.10.155 (class template Array, size 0x18: data, size and the policy's capacity)
    template <class T>
    class Array
    {
    public:
        ~Array()
        {
            if (Data)
                DAT_146577eb0->Free(Data);
        }

        T* Data;
        size_t Size;
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template NewOverrideBase: the class-wide delete goes to the global heap)
    template <int id>
    struct NewOverrideBase
    {
        static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    };

    // src: PDB 1.10.155 (class template AtomicValueBase and AtomicInt: the volatile value and the exchange-add the code uses)
    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        T ExchangeAdd_Sync(T val) { return _InterlockedExchangeAdd(&this->Value, val); }
        T ExchangeAdd_NoSync(T val) { return _InterlockedExchangeAdd(&this->Value, val); }
        T operator++(int) { return ExchangeAdd_Sync((T)1); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: the virtual destructor and the count)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class Waitable: the shared count from its base and the handler array pointer)
    class Waitable : public RefCountImplCore
    {
    public:
        // src: PDB 1.10.155 (struct HandlerArray, size 0x48)
        struct HandlerArray : public NewOverrideBase<2>
        {
            void AddRef() { RefCount++; }
            void Release();
            void CallWaitHandlers();

            AtomicInt<long> RefCount;
            Array<HandlerStruct> Handlers;
            Lock HandlersLock;
        };

        class CallableHandlers
        {
        public:
            void CallWaitHandlers()
            {
                if (pArray)
                    pArray->CallWaitHandlers();
            }

            Ptr<HandlerArray> pArray;
        };

        void GetCallableHandlers(CallableHandlers* ph)
        {
            if (pHandlers)
                ph->pArray = pHandlers;
        }

        virtual ~Waitable();
        virtual bool IsSignaled() const;
        virtual AcquireInterface* GetAcquireInterface();

        HandlerArray* pHandlers;
    };

    // src: PDB 1.10.155 (class Semaphore, size 0x58)
    class Semaphore : public Waitable, public AcquireInterface
    {
    public:
        bool ReleaseSemaphore(int count);
        virtual bool TryAcquireCancel();

        int MaxValue;
        volatile int Value;
        Mutex ValueMutex;
        WaitCondition ValueWaitCondition;
    };

    // src: PC_PDB_2019 0x14203dad0 (function name)
    // @f4-second-body 0x14203dad0
    bool Semaphore::ReleaseSemaphore(int count)
    {
        if (count == 0)
            return 1;

        ValueMutex.DoLock();

        if ((Value - count) >= 0)
            Value = Value - count;
        else
            Value = 0;

        if (count == 1)
            ValueWaitCondition.Notify();
        else
            ValueWaitCondition.NotifyAll();

        Waitable::CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        ValueMutex.Unlock();
        handlers.CallWaitHandlers();
        return 1;
    }

    // src: PC_PDB_2019 0x14203da70 (function name)
    // @f4-second-body 0x14203da70
    void Waitable::HandlerArray::Release()
    {
        if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
            delete this;
    }

    bool Semaphore::TryAcquireCancel()
    {
        return ReleaseSemaphore(1);
    }
}
}   // namespace f4m_14203e1d0

// @f4 0x14203e320
namespace f4m_14203e320 {
namespace Scaleform {

class Mutex {
public:
    char pad00[0x28];
    void DoLock();
    void Unlock();

    struct Locker {
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition {
public:
    bool Wait(Mutex* pmutex, unsigned int delay);
};

class Event_14203e320 {
public:
    char pad00[0x20];
    volatile bool State; // +0x20
    volatile bool Temporary; // +0x21
    char pad22[6];
    Mutex StateMutex; // +0x28
    WaitCondition StateWaitCondition; // +0x50

    bool Wait_14203e320(unsigned int delay);
};

bool Event_14203e320::Wait_14203e320(unsigned int delay) {
    Mutex::Locker lock(&StateMutex);
    if (delay != 0) {
        if (delay != 0xFFFFFFFFu) {
            if (!State) {
                StateWaitCondition.Wait(&StateMutex, delay);
            }
        } else {
            while (!State) {
                StateWaitCondition.Wait(&StateMutex, 0xFFFFFFFFu);
            }
        }
    }
    bool s = State;
    if (Temporary) {
        Temporary = false;
        State = false;
    }
    return s;
}

}
}   // namespace f4m_14203e320

// @f4 0x14203e3c0
namespace f4m_14203e3c0 {
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), RefCount (Kernel/SF_RefCount.h:70), State (Kernel/SF_Threads.h:521), Temporary (Kernel/SF_Threads.h:522).
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (Waitable::Wait, Event, Waitable)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Atomic.h:171,713
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:70
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.h:521-522
// src: PC_PDB_2019 0x14203e3c0

namespace Scaleform {

typedef size_t              UPInt;
typedef long                SInt32;
typedef unsigned long       UInt32;

struct AtomicOpsRawBase
{
    struct FullSync {};
};

struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T ExchangeAdd_NoSync(volatile T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};

template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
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
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T         T;
    typedef typename Ops::T*        PT;
public:
    inline static C ExchangeAdd_NoSync(volatile C* p, C val) { return (C)Ops::ExchangeAdd_NoSync((PT)p, (T)val); }
};

template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T Value;
};

template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T ExchangeAdd_NoSync(T val) { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
};

class Lock
{
public:
    ~Lock();
};

class Timer
{
public:
    static UInt32 __stdcall GetTicksMs();
};

enum StatBasicValues
{
    StatGroup_Default  = 0,
    StatGroup_Core     = 16,
    Stat_Mem           = StatGroup_Default + 1,
    Stat_Default_Mem   = Stat_Mem + 1,
    StatHeap_Start     = StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};

template<class T>
struct ListNode
{
};

class SysAllocBase
{
};

class SysAllocPaged : public SysAllocBase
{
};

struct AllocInfo
{
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc {};
    struct LimitHandler {};
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

class Memory
{
public:
    static MemoryHeap* DAT_146577eb0;
    static void __stdcall Free(void* p) { DAT_146577eb0->Free(p); }
};

template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void* p) { Scaleform::Memory::Free(p); }
};

class RefCountImplCore
{
protected:
    volatile int RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};

template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    static void Free(void* p)
    {
        if (p)
            Memory::Free(p);
    }
};

template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> {};

template<int MinCapacity = 0, int Granularity = 4, bool NeverShrink = false>
struct ArrayConstPolicy
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    ValueType* Data;
    UPInt      Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
};

template<class ArrayData>
class ArrayBase
{
protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayConstPolicy<> >
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};

class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }
};

class Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class HandlerStruct
    {
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;
        AtomicInt<SInt32> RefCount;
        HandlerArrayType  Handlers;
        Lock              HandlersLock;
        inline void Release();
    };
    HandlerArray* pHandlers;
public:
    inline Waitable(bool enable);
    inline virtual ~Waitable();
    bool AddWaitHandler(WaitHandler handler, void* pdata);
    bool RemoveWaitHandler(WaitHandler handler, void* pdata);
    bool Wait(unsigned delay = 0xFFFFFFFF);
    virtual bool IsSignaled() const;
};

class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl* pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
        {
            pMutex = pmutex;
            pMutex->DoLock();
        }
        ~Locker()
        {
            pMutex->Unlock();
        }
    };
};

class WaitCondition
{
public:
    WaitCondition();
    ~WaitCondition();
    bool Wait(Mutex* pmutex, unsigned delay = 0xFFFFFFFF);
};

class Event : public Waitable, public AcquireInterface
{
    volatile bool State;
    volatile bool Temporary;
    mutable Mutex StateMutex;
    WaitCondition StateWaitCondition;
public:
    inline Event(bool setInitially = 0, bool multiWait = 0);
    inline ~Event();
    inline bool Wait(unsigned delay = 0xFFFFFFFF);
};

inline Waitable::Waitable(bool enable)
    : RefCountBase<Waitable, Stat_Default_Mem>()
{
    pHandlers = enable ? new HandlerArray : 0;
}

inline Waitable::~Waitable()
{
    if (pHandlers)
        pHandlers->Release();
}

inline void Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}

struct Waitable_SingleWaitData
{
    Waitable* pWaitable;
    Event*    pEvent;
    Waitable_SingleWaitData(Waitable* pwaitable, Event* pevent)
        : pWaitable(pwaitable), pEvent(pevent)
    { }
};

void Waitable_SingleWaitHandler(void* hdata);

bool Waitable::Wait(unsigned delay)
{
    if (IsSignaled())
        return 1;
    if (delay == 0)
        return 0;

    Event                   event;
    Waitable_SingleWaitData waitData(this, &event);
    if (!AddWaitHandler(Waitable_SingleWaitHandler, &waitData))
        return 0;
    if (IsSignaled())
    {
        RemoveWaitHandler(Waitable_SingleWaitHandler, &waitData);
        return 1;
    }

    bool     result = 0;
    UInt32   dt = 0;
    unsigned adjustedDelay = delay;
    if (delay != 0xFFFFFFFF)
        dt = Timer::GetTicksMs();

    while (event.Wait(adjustedDelay))
    {
        if (IsSignaled())
        {
            result = 1;
            break;
        }
        if (delay != 0xFFFFFFFF)
        {
            unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
            if (delta >= delay)
                break;
            adjustedDelay = delay - delta;
        }
    }

    RemoveWaitHandler(Waitable_SingleWaitHandler, &waitData);
    return result;
}

inline Event::Event(bool setInitially, bool multiWait)
    : Waitable(multiWait)
{
    State     = setInitially;
    Temporary = 0;
}

inline Event::~Event()
{
}

inline bool Event::Wait(unsigned delay)
{
    Mutex::Locker lock(&StateMutex);
    switch (delay)
    {
        case 0:
            break;
        case 0xFFFFFFFF:
            while (!State)
                StateWaitCondition.Wait(&StateMutex);
            break;
        default:
            if (!State)
                StateWaitCondition.Wait(&StateMutex, delay);
            break;
    }
    bool state = State;
    if (Temporary)
    {
        Temporary = 0;
        State     = 0;
    }
    return state;
}

}
}   // namespace f4m_14203e3c0

// @f4 0x14203ebb0
namespace f4m_14203ebb0 {
// Scaleform::Thread vftables (Waitable part, AcquireInterface part)
extern const void* const DAT_142eae640[];
extern const void* const DAT_142eae680[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}

        T operator=(T val)
        {
            this->Value = val;
            return val;
        }
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Waitable : public RefCountImplCore
    {
    public:
        struct HandlerArray;

        Waitable(bool enable);

        HandlerArray* pHandlers;
    };

    // stand-in without virtuals: Thread stores its own AcquireInterface-part vftable here
    class AcquireInterface
    {
    public:
        AcquireInterface(const void* const* vtable) : vfptr(vtable) {}

        const void* const* vfptr;
    };

    // The game's Thread vftables (DAT_142eae640 / DAT_142eae680) have no symbol-map names,
    // so the ctor stores them by hand.
    class __declspec(novtable) Thread : public Waitable, public AcquireInterface
    {
    public:
        typedef int (*ThreadFn)(Thread* pthread, void* h);

        enum ThreadState
        {
            NotRunning = 0,
            Running = 1,
            Suspended = 2
        };

        enum ThreadPriority
        {
            CriticalPriority,
            HighestPriority,
            AboveNormalPriority,
            NormalPriority,
            BelowNormalPriority,
            LowestPriority,
            IdlePriority
        };

        struct CreateParams
        {
            CreateParams(ThreadFn func = 0, void* hand = 0, UPInt ssize = 128 * 1024, int proc = -1, ThreadState state = NotRunning, ThreadPriority prior = NormalPriority)
                : threadFunction(func), userHandle(hand), stackSize(ssize), processor(proc), initialState(state), priority(prior)
            {
            }

            ThreadFn threadFunction;
            void* userHandle;
            UPInt stackSize;
            int processor;
            ThreadState initialState;
            ThreadPriority priority;
        };

        Thread(ThreadFn threadFunction, void* userHandle = 0, UPInt stackSize = 128 * 1024, int processor = -1, ThreadState initialState = NotRunning);

        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual bool Start(ThreadState initialState = Running);

    private:
        void Init(const CreateParams& params);

    public:
        ThreadFn ThreadFunction;
        void* UserHandle;
        AtomicInt<unsigned long> ThreadFlags;
        AtomicInt<long> SuspendCount;
        UPInt StackSize;
        int Processor;
        ThreadPriority Priority;
        void* ThreadHandle;
        void* IdValue;
        int ExitCode;
    };

    inline void Thread::Init(const CreateParams& params)
    {
        ThreadFlags = 0;
        ThreadHandle = 0;
        IdValue = 0;
        ExitCode = 0;
        SuspendCount = 0;
        StackSize = params.stackSize;
        Processor = params.processor;
        Priority = params.priority;

        ThreadFunction = params.threadFunction;
        UserHandle = params.userHandle;
        if (params.initialState != NotRunning)
            Start(params.initialState);
    }

    // src: PC_PDB_2019 0x14203ebb0
    Thread::Thread(ThreadFn threadFunction, void* userHandle, UPInt stackSize, int processor, ThreadState initialState)
        : Waitable(1), AcquireInterface((*reinterpret_cast<const void* const**>(static_cast<Waitable*>(this)) = DAT_142eae640, DAT_142eae680))
    {
        CreateParams params(threadFunction, userHandle, stackSize, processor, initialState);
        Init(params);
    }
}
}   // namespace f4m_14203ebb0

// @f4 0x14203ef90
namespace f4m_14203ef90 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

class Thread;

class Mutex
{
public:
    virtual ~Mutex();
    char pad[0x20];
};

class WaitConditionImpl
{
public:
    ~WaitConditionImpl() throw();
    static void operator delete(void* p) { GlobalHeap::get().Free(p); }
    static void operator delete(void* p, size_t) { GlobalHeap::get().Free(p); }
    char pad[0x40];
};

class WaitCondition
{
public:
    ~WaitCondition() throw() { delete pImpl; }
    WaitConditionImpl* pImpl;
};

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedEntry {};

struct ThreadSetEntry
{
    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    Thread* value;                  // 0x10
};

struct ThreadSetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase() throw()
    {
        if (pTable)
        {
            for (uint64_t i = 0, n = pTable->sizeMask; i <= n; i++)
            {
                ThreadSetEntry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            GlobalHeap::Free(pTable);
            pTable = 0;
        }
    }
    ThreadSetEntry& E(uint64_t index) const { return *(ThreadSetEntry*)((char*)pTable + sizeof(ThreadSetTable) + index * sizeof(ThreadSetEntry)); }

    ThreadSetTable* pTable;
};

class ThreadList
{
public:
    struct ThreadHashOp {};
    ~ThreadList();

    HashSetBase<Thread*, ThreadHashOp, ThreadHashOp, AllocatorGH<Thread*, 2>, HashsetCachedEntry<Thread*, ThreadHashOp> > ThreadSet;   // 0x00
    Mutex ThreadMutex;              // 0x08
    WaitCondition ThreadsEmpty;     // 0x30
    void* RootThreadId;             // 0x38
};

// src: PC_PDB_2019 0x14203ef90
ThreadList::~ThreadList()
{
}

}
}   // namespace f4m_14203ef90
