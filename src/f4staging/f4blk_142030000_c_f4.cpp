// src/f4staging/f4blk_142030000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x14203c470
namespace f4m_14203c470 {
// The engine heap (Scaleform::Memory::pGlobalHeap); its Free() is vtable slot 12 (offset 0x60).
extern unsigned __int64 DAT_146577eb0;

struct GlobalHeap {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Free(void* block) {}
};

namespace Scaleform {

// Smart pointer that keeps a reference on the object it holds.  // src: PDB 1.10.155 Scaleform::Ptr
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(T* pobj) : pObject(pobj) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(T* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; return *this; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    T* pObject;
};

// Two-stage resource acquisition interface.  // src: PDB 1.10.155
class AcquireInterface {
public:
    virtual ~AcquireInterface() { }
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// Platform critical section.  // src: PDB 1.10.155
class Lock {
public:
    ~Lock();
private:
    unsigned __int64 criticalSection[0x05];
};

// Mutex of a waitable object.  // src: PDB 1.10.155
class Mutex {
public:
    void DoLock();
    void Unlock();
private:
    unsigned __int64 impl[0x05];
};

// Condition variable of a waitable object.  // src: PDB 1.10.155
class WaitCondition {
public:
    void NotifyAll();
private:
    unsigned __int64 impl[0x01];
};

// Base of an object other threads wait on.  // src: PDB 1.10.155
class Waitable {
public:
    struct HandlerStruct {
        void* pHandler;
        void* pUserData;
    };

    // Ref-counted list of wait handlers; outlives the waitable object.
    // src: PDB 1.10.155 Scaleform::Waitable::HandlerArray
    struct HandlerArray {
        volatile long RefCount;      // 0x00
        HandlerStruct* pHandlerList; // 0x08
        unsigned __int64 Size;       // 0x10
        unsigned __int64 Capacity;   // 0x18
        Lock HandlersLock;           // 0x20

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void CallWaitHandlers();

        // Drops a reference; the last one destroys the list and frees it.
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                this->~HandlerArray();
                if (pHandlerList != 0)
                    ((GlobalHeap*)DAT_146577eb0)->Free(pHandlerList);
                ((GlobalHeap*)DAT_146577eb0)->Free(this);
            }
        }
    };

    // Handle used to reach the handlers once the object may already be gone.
    class CallableHandlers {
        friend class Waitable;
        Ptr<HandlerArray> pArray;
    public:
        CallableHandlers() { }
        void CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };
public:
    virtual ~Waitable();
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
    void CallWaitHandlers();
    void GetCallableHandlers(CallableHandlers* ph) { if (pHandlers) ph->pArray = pHandlers; }
private:
    volatile long RefCount;       // 0x08
    unsigned char pad0C[0x04];    // 0x0C
    HandlerArray* pHandlers;      // 0x10
};

// Event whose wait state lasts until the next waiter is released.  // src: PDB 1.10.155
class Event : public Waitable, public AcquireInterface {
    volatile bool State;              // 0x20
    volatile bool Temporary;          // 0x21
    Mutex StateMutex;                 // 0x28
    WaitCondition StateWaitCondition; // 0x50
public:
    // Sets the event for one release and wakes the waiting threads.
    void PulseEvent()
    {
        StateMutex.DoLock();
        State = 1;
        Temporary = 1;
        StateWaitCondition.NotifyAll();

        // Must AddRef the handlers before unlocking.
        CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        StateMutex.Unlock();
        handlers.CallWaitHandlers();
    }
};

// Work item a multi-object wait runs from.  // src: PDB 1.10.155 SF_Threads.cpp
struct AcquireInterface_AcquireDesc {
    Waitable** pWaitList;            // 0x00
    unsigned WaitCount;              // 0x08
    unsigned char pad0C[0x04];       // 0x0C
    Event* pEvent;                   // 0x10
    AcquireInterface** pAcquireList; // 0x18
};

// Wakes the waiters of a multi-object wait once every object can be acquired.
// src: PC_PDB_2019 0x14203c470
void AcquireInterface_MultipleWaitHandler(void* pdata)
{
    AcquireInterface_AcquireDesc* pdesc = (AcquireInterface_AcquireDesc*)pdata;

    // If at least a single object cannot be acquired, fail
    for (unsigned i = 0; i < pdesc->WaitCount; i++)
        if (!pdesc->pAcquireList[i]->CanAcquire())
            return;
    // All resources can be acquired, signal the event
    pdesc->pEvent->PulseEvent();
}

}
}   // namespace f4m_14203c470

// @f4 0x14203c550
namespace f4m_14203c550 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Temporary (Kernel/SF_Threads.h:522).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203c550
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
     virtual bool    CanAcquire();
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
     virtual bool  IsSignaled() const;
     virtual AcquireInterface* GetAcquireInterface();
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
     void  PulseEvent();
};
}
namespace Scaleform {
// @f4-second-body 0x14203da70
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
struct AcquireInterface_AcquireDesc
{
    Waitable**              pWaitList;
    unsigned                WaitCount;
    Event*                  pEvent;
};
void AcquireInterface_OneOfMultipleWaitHandler(void* pdata)
{
    AcquireInterface_AcquireDesc* pdesc = (AcquireInterface_AcquireDesc*)pdata;
    for(unsigned i=0; i<pdesc->WaitCount; i++)
        if (pdesc->pWaitList[i]->GetAcquireInterface()->CanAcquire())
        {
            pdesc->pEvent->PulseEvent();
            break;
        }
}
// @f4-second-body 0x14203d8f0
void    Event::PulseEvent()
{
    StateMutex.DoLock();
    State       = 1;
    Temporary   = 1;
    StateWaitCondition.NotifyAll();
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    StateMutex.Unlock();
    handlers.CallWaitHandlers();
}
}
}   // namespace f4m_14203c550
