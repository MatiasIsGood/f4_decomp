// src/f4staging/f4blk_142030000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14203e0b0
namespace f4m_14203e0b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203e0b0()
{
    return true;
}
}   // namespace f4m_14203e0b0

// @f4 0x14203e0c0
namespace f4m_14203e0c0 {
// Scaleform::Event::TryAcquire  // src: PC_PDB_2019 0x14203e0c0
// Event inherits from Waitable (offset 0) and AcquireInterface (offset 24).
// This function dispatches to the AcquireInterface base's TryAcquire virtual.
bool __fastcall FUN_14203e0c0(void* thisPtr)
{
    void* vtbl = *(void**)((char*)thisPtr - 24);
    return ((bool(*)(void*))((void**)vtbl)[1])((char*)thisPtr - 24);
}
}   // namespace f4m_14203e0c0

// @f4 0x14203e1b0
namespace f4m_14203e1b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203e1b0()
{
    return true;
}
}   // namespace f4m_14203e1b0

// @f4 0x14203e1c0
namespace f4m_14203e1c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203e1c0()
{
    return true;
}
}   // namespace f4m_14203e1c0

// @f4 0x14203e290
namespace f4m_14203e290 {
// src: PC_PDB_2019 0x14203e290
// Scaleform::SemaphoreWaitableIncrement::TryAcquireCancel

namespace Scaleform {

class Semaphore
{
public:
    bool ReleaseSemaphore(int count);
};

class SemaphoreWaitableIncrement
{
public:
    virtual void reservedSlot();
    virtual bool TryAcquireCancel();

private:
    Semaphore* m_pSemaphore;    // 0x08
    int m_count;                // 0x10
};

bool SemaphoreWaitableIncrement::TryAcquireCancel()
{
    if (!m_pSemaphore)
        return false;
    return m_pSemaphore->ReleaseSemaphore(m_count);
}

} // namespace Scaleform
}   // namespace f4m_14203e290

// @f4 0x14203e2b0
namespace f4m_14203e2b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203e2b0()
{
    return true;
}
}   // namespace f4m_14203e2b0

// @f4 0x14203e2c0
namespace f4m_14203e2c0 {
namespace Scaleform
{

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
    bool IsLockedByAnotherThread();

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

    bool Wait(Mutex* pmutex, unsigned delay);
    void Notify();
    void NotifyAll();
};

// An event is signaled once it is set; the wait condition is notified under
// the state mutex.
class Event : public Waitable, public AcquireInterface
{
    // Event state, its mutex and the wait condition
    volatile bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;

public:
    Event(bool setInitially = 0, bool multiWait = 0);
    ~Event();

    bool Wait(unsigned delay);
    void SetEvent();
    void ResetEvent();
    void PulseEvent();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e2c0
bool Event::TryAcquireCommit()
{
    Mutex::Locker lock(&StateMutex);
    if (Temporary)
    {
        Temporary   = 0;
        State       = 0;
    }
    return 1;
}

}
}   // namespace f4m_14203e2c0

// @f4 0x14203e300
namespace f4m_14203e300 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14203e300()
{
    return true;
}
}   // namespace f4m_14203e300

// @f4 0x14203e310
namespace f4m_14203e310 {
namespace Scaleform
{
    class Semaphore;
    class HandlerArray;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Waitable : public RefCountImplCore
    {
    public:
        HandlerArray* pHandlers;
    };

    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
        virtual bool TryAcquireCommit();
        virtual bool TryAcquireCancel();
    };

    class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
    {
    public:
        virtual bool TryAcquireCommit();

        Semaphore* pSemaphore;
        int        Count;
    };

    // src: PC_PDB_2019 0x14203e310
    bool SemaphoreWaitableIncrement::TryAcquireCommit()
    {
        return pSemaphore ? true : false;
    }
}
}   // namespace f4m_14203e310

// @f4 0x14203e660
namespace f4m_14203e660 {
struct Inner_14203e660
{
    virtual void unk00();
    virtual bool unk08();
};

struct Outer_14203e660
{
    Inner_14203e660* inner;   
    void* other;              
};

void FUN_14203d8f0(void* other);

void FUN_14203e660(Outer_14203e660* self)
{
    if (self->inner->unk08())
        FUN_14203d8f0(self->other);
}
}   // namespace f4m_14203e660

// @f4 0x14203e6d0
namespace f4m_14203e6d0 {
namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SPInt;

    class Thread;

    template <class T, int StatId>
    struct AllocatorGH
    {
    };

    class ThreadList
    {
    public:
        // Hashes a thread pointer by folding its high bits into the low ones.
        struct ThreadHashOp
        {
            UPInt operator()(const Thread* thread) const
            {
                UPInt bits = reinterpret_cast<UPInt>(thread);
                return (bits >> 6) ^ bits;
            }
        };
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        UPInt GetCachedHash(UPInt) const { return HashValue; }
        void Clear() { NextInChain = -2; }
        void CopyFrom(const HashsetCachedEntry& other)
        {
            NextInChain = other.NextInChain;
            HashValue = other.HashValue;
            Value = other.Value;
        }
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

        TableType* pTable;

        Entry& E(UPInt index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

        template <class K>
        void RemoveAlt(const K& key);
    };

    typedef HashSetBase<Thread*, ThreadList::ThreadHashOp, ThreadList::ThreadHashOp, AllocatorGH<Thread*, 2>,
                        HashsetCachedEntry<Thread*, ThreadList::ThreadHashOp> >
        ThreadHashSet;

    // Removes the entry holding key from its collision chain, keeping the chain head at its natural slot.
    // src: PC_PDB_2019 0x14203e6d0
    template <>
    template <>
    void ThreadHashSet::RemoveAlt<Thread*>(Thread* const& key)
    {
        if (pTable == 0)
            return;

        UPInt hashValue = ThreadList::ThreadHashOp()(key);
        SPInt index = hashValue & pTable->SizeMask;

        HashsetCachedEntry<Thread*, ThreadList::ThreadHashOp>* e = &E(index);

        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != static_cast<UPInt>(index))
            return;

        SPInt naturalIndex = index;
        SPInt prevIndex = -1;

        while (e->GetCachedHash(pTable->SizeMask) != static_cast<UPInt>(naturalIndex) || !(e->Value == key))
        {
            prevIndex = index;
            index = e->NextInChain;
            if (index == -1)
                return;
            e = &E(index);
        }

        if (naturalIndex == index)
        {
            if (!e->IsEndOfChain())
            {
                HashsetCachedEntry<Thread*, ThreadList::ThreadHashOp>* next = &E(e->NextInChain);
                e->Clear();
                e->CopyFrom(*next);
                e = next;
            }
        }
        else
        {
            E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        pTable->EntryCount--;
    }
}
}   // namespace f4m_14203e6d0

// @f4 0x14203e7b0
namespace f4m_14203e7b0 {
// src: PC_PDB_2019 0x14203e7b0

extern void FUN_1420407e0(void* self, void* out, unsigned long long newCap);

struct Bucket_14203e7b0 {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table_14203e7b0 {
    unsigned long long count;
    unsigned long long mask;
    Bucket_14203e7b0 buckets[1];
};

struct Hash_14203e7b0 {
    Table_14203e7b0* tab;
};

void fn_14203e7b0(Hash_14203e7b0* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table_14203e7b0* t = self->tab;
    if (!t) {
        FUN_1420407e0(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        FUN_1420407e0(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket_14203e7b0* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket_14203e7b0* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket_14203e7b0* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace f4m_14203e7b0

// @f4 0x14203e9b0
namespace f4m_14203e9b0 {
// Scaleform::Mutex::Mutex  // src: PC_PDB_2019 0x14203e9b0

extern "C" void FUN_14203b420(void* self, bool multiWait);  // Scaleform::Waitable::Waitable  // src: PDB 1.10.155

// The engine's global heap object (Scaleform::Memory::pGlobalHeap).
extern unsigned __int64 DAT_146577eb0;

// `vftable' of the Scaleform::Mutex / Scaleform::AcquireInterface subobject
extern const unsigned char DAT_142eae600[];
extern const unsigned char DAT_142eae618[];

// `vftable' of Scaleform::Mutex_AreadyLockedAcquireInterface
extern const unsigned char DAT_142eae6a8[];

extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void* mutexAttributes, int initialOwner, const char* name);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* semaphoreAttributes, long initialCount, long maximumCount, const char* name);

namespace Scaleform {

class Mutex;
class HandlerArray;

// The engine's global heap (Scaleform::Memory::pGlobalHeap); Alloc() is vtable slot 10 (offset 0x50).
class MemoryHeap
{
public:
    void** vtable;
};

// Two-stage resource acquisition interface.  // src: PDB 1.10.155
class AcquireInterface
{
public:
    AcquireInterface() {}
    // Q14: stands in for the `vftable' pointer the constructor of a class with virtual functions stores for its own class.
    explicit AcquireInterface(const void* vftable) : __vftable(vftable) {}
    const void* __vftable; // 0x00
};

// Acquisition interface of a mutex that the acquiring thread already holds.  // src: PDB 1.10.155
class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    Mutex_AreadyLockedAcquireInterface() : AcquireInterface(DAT_142eae6a8), pMutex(0) {}
    Mutex* pMutex; // 0x08
};

// Base of an object other threads wait on.  // src: PDB 1.10.155
class Waitable
{
public:
    const void* __vftable;  // 0x00
    volatile long RefCount; // 0x08
    int pad0C;              // 0x0C
    HandlerArray* pHandlers; // 0x10
};

// Win32 handle behind a mutex, with its always-taken acquisition interface.  // src: PDB 1.10.155
struct MutexImpl
{
    void* hMutexOrSemaphore;                                        // 0x00
    bool Recursive;                                                 // 0x08
    volatile unsigned int LockCount;                                // 0x0C
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquireInterface; // 0x10

    // Scaleform's heap allocation: the global heap's Alloc(size, 0); it hands out null when out of memory.
    void* operator new(size_t size)
    {
        MemoryHeap* heap = *(MemoryHeap**)&DAT_146577eb0;
        return ((void* (__fastcall*)(MemoryHeap*, size_t, void*))heap->vtable[10])(heap, size, 0);
    }

    MutexImpl(Mutex* pmutex, bool recursive)
    {
        Recursive = recursive;
        AreadyLockedAcquireInterface.pMutex = pmutex;
        LockCount = 0;
        if (Recursive)
            hMutexOrSemaphore = CreateMutexA(0, 0, 0);
        else
            hMutexOrSemaphore = CreateSemaphoreA(0, 1, 1, 0);
    }
};

// Recursive mutex or semaphore.  // src: PDB 1.10.155
class Mutex : public Waitable, public AcquireInterface
{
public:
    Mutex(bool recursive, bool multiWait);
private:
    MutexImpl* pImpl; // 0x20
};

Mutex::Mutex(bool recursive, bool multiWait)
{
    FUN_14203b420(this, multiWait);
    // Q14: the two `vftable' pointers the constructor stores (for Scaleform::Mutex and for its AcquireInterface base).
    this->Waitable::__vftable = DAT_142eae600;
    this->AcquireInterface::__vftable = DAT_142eae618;
    pImpl = new MutexImpl(this, recursive);
}

}
}   // namespace f4m_14203e9b0

// @f4 0x14203ea90
namespace f4m_14203ea90 {
// src: PC_PDB_2019 0x14203ea90 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eae6a8[];
extern "C" __declspec(dllimport) uint64_t __stdcall CreateMutexA(uint32_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) uint64_t __stdcall CreateSemaphoreA(uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t FUN_14203ea90(uint8_t* a0, uint64_t a1, uint8_t a2)
{
    uint64_t r0;
    uint64_t r1;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142eae6a8;
    ((uint8_t*)(a0 + 0x8))[0] = a2;
    *(uint64_t*)(a0 + 0x18) = a1;
    ((uint16_t*)((uint8_t*)(a0 + 0xc) + 2))[0] = (uint16_t)0x0; ((uint16_t*)(a0 + 0xc))[0] = (uint16_t)0x0;
    if ((*(uint8_t*)(a0 + 0x8) != (uint8_t)0x0)) {
        r0 = CreateMutexA(0, 0, 0);
        *(uint64_t*)(a0) = r0;
        return (uint64_t)a0;
    } else {
        r1 = CreateSemaphoreA(0, 1, 1, 0);
        *(uint64_t*)(a0) = r1;
        return (uint64_t)a0;
    }
}
}   // namespace f4m_14203ea90

// @f4 0x14203eb20
namespace f4m_14203eb20 {
extern "C" {
    extern uint8_t DAT_142eae640[];
    extern uint8_t DAT_142eae680[];
}

struct Object_14203eb20;

typedef void (*Callback_14203eb20)(Object_14203eb20*, uint32_t);

struct Object_14203eb20
{
    uint8_t* vptr;
    uint8_t unk08[0x10];
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile uint32_t unk30;
    volatile uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
};

struct Source_14203eb20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" void FUN_14203b420(Object_14203eb20* object, bool flag);

Object_14203eb20* FUN_14203eb20(Object_14203eb20* object, const Source_14203eb20* source)
{
    FUN_14203b420(object, true);
    object->vptr = DAT_142eae640;
    object->unk18 = DAT_142eae680;
    object->unk30;
    object->unk30;
    object->unk34;
    object->unk34;
    object->unk30 = 0;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;
    object->unk34 = 0;
    object->unk38 = source->unk10;
    object->unk40 = source->unk18;
    object->unk44 = source->unk20;
    object->unk20 = source->unk00;
    object->unk28 = source->unk08;
    uint32_t flags = source->unk1c;
    if (flags)
    {
        Callback_14203eb20 callback = *(Callback_14203eb20*)(object->vptr + 0x28);
        callback(object, flags);
    }
    return object;
}
}   // namespace f4m_14203eb20

// @f4 0x14203ec60
namespace f4m_14203ec60 {
extern uint8_t DAT_142eae640[];
extern uint8_t DAT_142eae680[];

void FUN_14203b420(void* object, bool immediate, int kind);

struct FunctionObject_14203ec60
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    const void* secondaryVtable;
    uint64_t unk20;
    uint64_t unk28;
    volatile uint32_t flags;
    volatile uint32_t suspendCount;
    void* source;
    int kind;
    int priority;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
};

FunctionObject_14203ec60* FUN_14203ec60(FunctionObject_14203ec60* object, void* source, int kind)
{
    FUN_14203b420(object, true, kind);
    object->vtable = DAT_142eae640;
    object->secondaryVtable = DAT_142eae680;
    object->flags;
    object->flags;
    object->suspendCount;
    object->suspendCount;
    object->flags = 0;
    object->unk48 = 0;
    object->unk50 = 0;
    (&object->unk58)[0] = 0;
    object->suspendCount = 0;
    object->unk20 = 0;
    object->unk28 = 0;
    object->source = source;
    object->kind = kind;
    object->priority = 3;
    return object;
}
}   // namespace f4m_14203ec60

// @f4 0x14203ece0
namespace f4m_14203ece0 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(void);
extern void FUN_14203e9b0(uint64_t, uint8_t, uint64_t);
extern void FUN_14203ed20(uint64_t);

uint64_t * FUN_14203ece0(uint64_t *argument1)
{
  uint32_t value1;

  *argument1 = 0;
  FUN_14203e9b0((uint64_t)(argument1 + 1), (uint8_t)(1), (uint64_t)(0));
  FUN_14203ed20((uint64_t)(argument1 + 6));
  value1 = GetCurrentThreadId();
  argument1[7] = (uint64_t)value1;
  return argument1;
}
}   // namespace f4m_14203ece0

// @f4 0x14203ed20
namespace f4m_14203ed20 {
struct Manager_14203f030;

struct Allocator_14203ed20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t alignment);
};

struct Object_14203ed20 {
    uint8_t unk00[0x28];
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern Manager_14203f030* DAT_146577eb0;

void FUN_14211e2e0(Object_14203ed20* object, int arg);

Object_14203ed20** FUN_14203ed20(Object_14203ed20** out)
{
    Object_14203ed20* object = (Object_14203ed20*)(*reinterpret_cast<Allocator_14203ed20**>(&DAT_146577eb0))->Allocate(0x40, 0);
    if (object != 0)
    {
        FUN_14211e2e0(object, 0);
        object->unk28 = 0;
        object->unk38 = 0;
        object->unk30 = 0;
        *out = object;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_14203ed20

// @f4 0x14203ed90
namespace f4m_14203ed90 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

void FUN_14211e2e0(void*, int);

void* FUN_14203ed90(Object* apArg1)
{
    FUN_14211e2e0(apArg1, 0);
    apArg1->m28 = 0;
    apArg1->m38 = 0;
    apArg1->m30 = 0;
    return apArg1;
}
}   // namespace f4m_14203ed90

// @f4 0x14203edc0
namespace f4m_14203edc0 {
struct Manager_14203f030;

class MemoryManager_14203edc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Slot_14203edc0 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t unk10;         
};

struct Table_14203edc0 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_14203edc0 slots[1];    
};

extern Manager_14203f030* DAT_146577eb0;

void FUN_14203edc0(Table_14203edc0** self)
{
    Table_14203edc0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_14203edc0& slot = (*self)->slots[index];
            if (slot.key != -2)
                slot.key = -2;
        }
        Table_14203edc0* block = *self;
        if (block)
            (*reinterpret_cast<MemoryManager_14203edc0**>(&DAT_146577eb0))->unk60(block);
        *self = 0;
    }
}
}   // namespace f4m_14203edc0

// @f4 0x14203ee20
namespace f4m_14203ee20 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14203ee20(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14203ee20

// @f4 0x14203ee80
namespace f4m_14203ee80 {
extern "C" __declspec(dllimport) int CloseHandle(void *hObject);

extern const unsigned char DAT_142eae600[];
extern const unsigned char DAT_142eae618[];
extern const unsigned char DAT_142c54d40[];
extern unsigned __int64 DAT_146577eb0;

struct Scaleform__Waitable
{
    void *vftable;
};

struct Scaleform__AcquireInterface
{
    void *pVtbl;
};

struct Scaleform__MutexImpl
{
    void *hHandle;
    char pad_8[8];
    void *pVtbl;
};

struct GlobalHeap
{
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
    virtual void Free(void *block) {}
};

struct Scaleform__Mutex : Scaleform__Waitable
{
    char pad_8[16];
    Scaleform__AcquireInterface AcquireInterface;
    Scaleform__MutexImpl *pImpl;
};

void FUN_14203b790(Scaleform__Waitable *pThis);

void Scaleform__Mutex__dtor(Scaleform__Mutex *pThis) // src: PC_PDB_2019 0x14203ee80
{
    Scaleform__MutexImpl *pImpl = pThis->pImpl;
    pThis->vftable = (void *)DAT_142eae600;
    pThis->AcquireInterface.pVtbl = (void *)DAT_142eae618;
    if (pImpl != nullptr)
    {
        CloseHandle(pImpl->hHandle);
        pImpl->pVtbl = (void *)DAT_142c54d40;
        ((GlobalHeap *)DAT_146577eb0)->Free(pImpl);
    }
    pThis->AcquireInterface.pVtbl = (void *)DAT_142c54d40;
    FUN_14203b790((Scaleform__Waitable *)pThis);
}
}   // namespace f4m_14203ee80

// @f4 0x14203eef0
namespace f4m_14203eef0 {
extern uint8_t DAT_142c54d40[];
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

void FUN_14203eef0(uint64_t *argument1)
{
  CloseHandle((void *)(*argument1));
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142c54d40);
  return;
}
}   // namespace f4m_14203eef0

// @f4 0x14203ef30
namespace f4m_14203ef30 {
extern void* DAT_142eae640;
extern void* DAT_142eae680;
extern void* DAT_142c54d40;
extern void* DAT_142c17508;
void FUN_14203b790(void* object);

struct UnkObject_14203ef30 {
    void* vftable;        
    uint64_t unk08;       
    uint64_t unk10;       
    void* vftable18;      
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
    uint64_t unk40;       
    HANDLE handle;        
};

void FUN_14203ef30(UnkObject_14203ef30* object)
{
    object->vftable = &DAT_142eae640;
    object->vftable18 = &DAT_142eae680;

    HANDLE handle = object->handle;
    if (handle != 0) {
        ((void (__stdcall*)(HANDLE))DAT_142c17508)(handle);
        object->handle = 0;
    }

    object->handle = 0;
    object->vftable18 = &DAT_142c54d40;
    FUN_14203b790(object);
}
}   // namespace f4m_14203ef30
