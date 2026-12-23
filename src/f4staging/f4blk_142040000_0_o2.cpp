// src/f4staging/f4blk_142040000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x142040090
namespace f4m_142040090 {
extern "C" __declspec(dllimport) unsigned long __stdcall SuspendThread(void* hThread);

namespace Scaleform {

typedef int32_t SInt32;
typedef uint32_t UInt32;

template <class T>
class AtomicInt {
public:
    operator T() const { return Value; }
    T ExchangeAdd_Sync(T delta) { return _InterlockedExchangeAdd(&Value, delta); }

    volatile T Value;
};

class Waitable {
public:
    virtual ~Waitable();

    void* pHandlers;
    void* pHandlersLock;
};

class AcquireInterface {
public:
    virtual ~AcquireInterface();
};

class Thread : public Waitable, public AcquireInterface {
public:
    enum {
        SF_THREAD_STARTED = 0x01
    };

    bool Suspend();

    void* ThreadFunction;
    void* UserHandle;
    AtomicInt<unsigned long> ThreadFlags;
    AtomicInt<long> SuspendCount;
    size_t StackSize;
    int Processor;
    int Priority;
    void* ThreadHandle;
    void* IdValue;
    int ExitCode;
};

// src: PC_PDB_2019 0x142040090
bool Thread::Suspend() {
    if ((ThreadFlags & SF_THREAD_STARTED) == 0) {
        return 0;
    }
    if (::SuspendThread(ThreadHandle) != 0xFFFFFFFF) {
        SuspendCount.ExchangeAdd_Sync(1);
        return 1;
    }
    return 0;
}

} // namespace Scaleform
}   // namespace f4m_142040090

// @f4 0x142040200
namespace f4m_142040200 {
struct LockObject_142040200
{
    HANDLE handle;      
    uint32_t unk08;     
    uint32_t count;     
};

struct LockHolder_142040200
{
    void* unk00;                    
    LockObject_142040200* lock;     
};

bool FUN_142040200(LockHolder_142040200* holder)
{
    LockObject_142040200* lock = holder->lock;
    if (WaitForSingleObject(lock->handle, 0) != WAIT_OBJECT_0)
        return false;
    ++lock->count;
    return true;
}
}   // namespace f4m_142040200

// @f4 0x142040230
namespace f4m_142040230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class AcquireInterface
{
public:
    virtual void* unknown000(unsigned int) { return 0; }
    virtual bool unknown008() { return false; }
    virtual bool unknown010() { return false; }
    virtual bool unknown018() { return false; }
    virtual bool unknown020() { return false; }
    virtual void unknown028() { }
    virtual void unknown030(unsigned int) { }
};

class Mutex
{
public:
    uint8_t unknown000[0x18];
    AcquireInterface unknown018;
};

class Mutex_AreadyLockedAcquireInterface
{
public:
    uint8_t unknown000[8];
    Mutex* pMutex;
};

}

bool FUN_142040230(Scaleform::Mutex_AreadyLockedAcquireInterface* object)
{
    return object->pMutex->unknown018.unknown010();
}
}   // namespace f4m_142040230

// @f4 0x142040240
namespace f4m_142040240 {
// addr: 0x142040240
// src: reasoned

namespace Scaleform_142040240 {

struct VTable_142040240 {
    void* m_slots[2];
};

struct Base_142040240 {
    VTable_142040240* m_vptr;
    unsigned char m_pad[0x10];
};

}  // namespace Scaleform_142040240

using Scaleform_142040240::Base_142040240;

bool FUN_142040240(Base_142040240* self)
{
    Base_142040240* base = (Base_142040240*)((char*)self - 0x18);
    return ((bool (*)(Base_142040240*))base->m_vptr->m_slots[1])(base);
}
}   // namespace f4m_142040240

// @f4 0x142040250
namespace f4m_142040250 {
extern void FUN_142040310(uint64_t, uint64_t);

uint8_t FUN_142040250(int64_t argument1)
{
  FUN_142040310((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument1 + -0x18));
  return 1;
}
}   // namespace f4m_142040250

// @f4 0x142040270
namespace f4m_142040270 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{

struct Mutex;

class Mutex_AreadyLockedAcquireInterface
{
public:
    virtual void unknown000();
    virtual bool unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual bool unknown020();
    virtual void unknown028();
    virtual void unknown030();
    Mutex* pMutex;
};

struct Mutex
{
    uint8_t unknown000[0x18];
    Mutex_AreadyLockedAcquireInterface acquireInterface;
};

}

bool FUN_142040270(Scaleform::Mutex_AreadyLockedAcquireInterface* object)
{
    Scaleform::Mutex* mutex = object->pMutex;
    return mutex->acquireInterface.unknown020();
}
}   // namespace f4m_142040270

// @f4 0x142040280
namespace f4m_142040280 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142040280()
{
    return true;
}
}   // namespace f4m_142040280

// @f4 0x142040290
namespace f4m_142040290 {
struct VTable_142040290 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Inner_142040290 {
    void* unk00;
    void* unk08;
    void* unk10;
    VTable_142040290* vtable;   
};

struct Outer_142040290 {
    void* unk00;
    Inner_142040290* inner;   
};

void FUN_142040290(Outer_142040290* self)
{
    Inner_142040290* inner = self->inner;
    VTable_142040290* vtable = inner->vtable;
    typedef void (*VirtualMethod_142040290)(VTable_142040290**);
    reinterpret_cast<VirtualMethod_142040290>(vtable->unk18)(&inner->vtable);
}
}   // namespace f4m_142040290

// @f4 0x1420402a0
namespace f4m_1420402a0 {
struct LockObject_1420402a0
{
    HANDLE handle;      
    uint32_t unk08;     
    uint32_t count;     
};

struct Owner_1420402a0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    LockObject_1420402a0* lock;     
};

bool FUN_1420402a0(Owner_1420402a0* owner)
{
    LockObject_1420402a0* lock = owner->lock;
    if (WaitForSingleObject(lock->handle, 0) != WAIT_OBJECT_0)
        return false;
    ++lock->count;
    return true;
}
}   // namespace f4m_1420402a0

// @f4 0x1420402d0
namespace f4m_1420402d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
namespace Scaleform {
class MutexImpl {
public:
    bool TryLock();
    void* hMutexOrSemaphore;   // 00
    bool Recursive;            // 08
    unsigned LockCount;        // 0c
};
}

// src: PC_PDB_2019 0x1420402d0
bool Scaleform::MutexImpl::TryLock() {
    if (WaitForSingleObject(hMutexOrSemaphore, 0) != 0)
        return false;
    LockCount++;
    return true;
}
}   // namespace f4m_1420402d0

// @f4 0x142040300
namespace f4m_142040300 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_142040310(void*, void*);

void FUN_142040300(Object* apArg1)
{
    FUN_142040310(apArg1->m20, apArg1);
}
}   // namespace f4m_142040300

// @f4 0x142040390
namespace f4m_142040390 {
// src: PC_PDB_2019 0x142040390
extern "C" const unsigned char DAT_142eb9b60[256];

namespace Scaleform { namespace Alg {

unsigned char UpperBit(unsigned __int64 val)
{
    if (val & 0xFFFFFFFF00000000ULL)
    {
        if (val & 0xFFFF000000000000ULL)
        {
            return (val & 0xFF00000000000000ULL) ?
                DAT_142eb9b60[(val >> 56)] + 56 :
                DAT_142eb9b60[(val >> 48) & 0xFF] + 48;
        }
        return (val & 0xFF0000000000ULL) ?
            DAT_142eb9b60[(val >> 40) & 0xFF] + 40 :
            DAT_142eb9b60[(val >> 32) & 0xFF] + 32;
    }
    else
    {
        if (val & 0xFFFF0000ULL)
        {
            return (val & 0xFF000000ULL) ?
                DAT_142eb9b60[(val >> 24)] + 24 :
                DAT_142eb9b60[(val >> 16) & 0xFF] + 16;
        }
        return (val & 0xFF00ULL) ?
            DAT_142eb9b60[(val >> 8) & 0xFF] + 8 :
            DAT_142eb9b60[(val) & 0xFF];
    }
}

}}
}   // namespace f4m_142040390

// @f4 0x142040470
namespace f4m_142040470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142040480(void*);

void FUN_142040470(Object* apArg1)
{
    FUN_142040480(apArg1->m0);
}
}   // namespace f4m_142040470

// @f4 0x142040480
namespace f4m_142040480 {
namespace Scaleform {

class Lock
{
public:
    CRITICAL_SECTION cs;

    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
};

class MutexImpl
{
public:
    HANDLE            hHandle;     // a mutex when Recursive, else a semaphore
    bool              Recursive;
    volatile unsigned LockCount;

    void DoLock()
    {
        if (WaitForSingleObject(hHandle, INFINITE) != WAIT_OBJECT_0)
            return;
        LockCount++;
    }
};

class Waitable
{
public:
    virtual ~Waitable();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown

    void CallWaitHandlers();
};

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

class Mutex : public Waitable, public AcquireInterface
{
public:
    MutexImpl* pImpl;

    void DoLock() { pImpl->DoLock(); }
};

class WaitConditionImpl
{
public:
    struct EventPoolEntry
    {
        HANDLE          hEvent;
        EventPoolEntry* pNext;
        EventPoolEntry* pPrev;
    };

    Lock            WaitQueueLoc;
    EventPoolEntry* pFreeEventList;
    EventPoolEntry* pQueueHead;
    EventPoolEntry* pQueueTail;

    bool Wait(Mutex* pmutex, unsigned int delay);

private:
    EventPoolEntry* GetNewEvent();

    void ReleaseEvent(EventPoolEntry* pevent)   // reasoned name: undoes GetNewEvent
    {
        ResetEvent(pevent->hEvent);
        pevent->pNext = pFreeEventList;
        pevent->pPrev = 0;
        pFreeEventList = pevent;
    }
};

// src: PC_PDB_2019 0x142040480
bool WaitConditionImpl::Wait(Mutex* pmutex, unsigned int delay)
{
    bool result = false;
    unsigned lockCount = pmutex->pImpl->LockCount;

    if (lockCount == 0)
        return false;

    WaitQueueLoc.DoLock();
    EventPoolEntry* pentry = GetNewEvent();

    // Append the event to the end of the wait queue.
    if (pQueueTail)
    {
        pentry->pPrev = pQueueTail;
        pQueueTail->pNext = pentry;
        pentry->pNext = 0;
    }
    else
    {
        pentry->pPrev = 0;
        pentry->pNext = 0;
        pQueueHead = pentry;
    }
    pQueueTail = pentry;
    WaitQueueLoc.Unlock();

    // Fully release the mutex so others can take it while we wait.
    MutexImpl* pimpl = pmutex->pImpl;
    pimpl->LockCount = 0;
    if (pimpl->Recursive)
    {
        for (unsigned i = 0; i < lockCount; i++)
            ReleaseMutex(pmutex->pImpl->hHandle);
    }
    else
    {
        ReleaseSemaphore(pmutex->pImpl->hHandle, 1, 0);
    }
    pmutex->CallWaitHandlers();

    DWORD waitResult = WaitForSingleObject(pentry->hEvent, (delay == INFINITE) ? INFINITE : delay);

    WaitQueueLoc.DoLock();
    if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_ABANDONED)
    {
        result = true;
    }
    else
    {
        // Timed out: take the event out of the queue if it is still there.
        EventPoolEntry* p = pQueueHead;
        while (p)
        {
            if (p == pentry)
            {
                if (pentry->pPrev)
                    pentry->pPrev->pNext = pentry->pNext;
                else
                    pQueueHead = pentry->pNext;
                if (pentry->pNext)
                    pentry->pNext->pPrev = pentry->pPrev;
                else
                    pQueueTail = pentry->pPrev;
                break;
            }
            p = p->pNext;
        }
    }
    ReleaseEvent(pentry);
    WaitQueueLoc.Unlock();

    // Take the mutex back as many times as it was held.
    for (unsigned i = 0; i < lockCount; i++)
        pmutex->DoLock();

    return result;
}

}
}   // namespace f4m_142040480

// @f4 0x142040640
namespace f4m_142040640 {
namespace Scaleform {

class Thread;
class Mutex;

class MutexImpl {
public:
    void* hMutexOrSemaphore;   // 0x00
    int Recursive;             // 0x08
    volatile unsigned int LockCount;    // 0x0c

    __forceinline void DoLock()
    {
        if (WaitForSingleObject(hMutexOrSemaphore, INFINITE) == WAIT_OBJECT_0)
            LockCount++;
    }
    void FUN_142040310(Mutex* pmutex) throw();   // MutexImpl::Unlock
};

class Mutex {
public:
    __int64 unk00[4];
    MutexImpl* pImpl;          // 0x20

    __forceinline void DoLock() { pImpl->DoLock(); }
    __forceinline void Unlock() { pImpl->FUN_142040310(this); }

    class Locker {
    public:
        Mutex* pMutex;
        __forceinline Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        __forceinline ~Locker() { pMutex->Unlock(); }
    };
};

// ThreadList::ThreadSet; add() only reads the key passed by reference (noalias)
class ThreadSet_t {
public:
    void* pTable;
    __declspec(noalias) void FUN_14203e7b0(void* pmemAddr, Thread* const& key, unsigned __int64 hashValue) throw();
};

// src: PC_PDB_2019 (layout)
class ThreadList {
public:
    ThreadSet_t ThreadSet;     // 0x00
    Mutex ThreadMutex;         // 0x08

    void addThread(Thread* pthread);
};

// src: PC_PDB_2019 0x142040640
void ThreadList::addThread(Thread* pthread)
{
    Mutex::Locker lock(&ThreadMutex);
    ThreadSet.FUN_14203e7b0(&ThreadSet, pthread, (reinterpret_cast<unsigned __int64>(pthread) >> 6) ^ reinterpret_cast<unsigned __int64>(pthread));
}

}
}   // namespace f4m_142040640

// @f4 0x1420406c0
namespace f4m_1420406c0 {
namespace Scaleform {

class Mutex;

class MutexImpl {
public:
    void* hMutex;
    bool Recursive;
    unsigned int LockCount;

    __forceinline void DoLock() {
        if (WaitForSingleObject(hMutex, 0xFFFFFFFF) == 0) {
            LockCount++;
        }
    }

    void Unlock(Mutex* pmutex);
};

class WaitConditionImpl {
public:
    bool Wait(Mutex* pmutex, unsigned int delay) throw();
};

class Mutex {
public:
    char pad[0x20];
    MutexImpl* pImpl;

    __forceinline void DoLock() {
        pImpl->DoLock();
    }

    __forceinline void Unlock() {
        pImpl->Unlock(this);
    }

    class Locker {
    public:
        Mutex* pMutex;
        __forceinline Locker(Mutex* pmutex) : pMutex(pmutex) {
            pMutex->DoLock();
        }
        __forceinline ~Locker() {
            pMutex->Unlock();
        }
    };
};

class WaitCondition {
public:
    WaitConditionImpl* pImpl;

    __forceinline bool Wait(Mutex* pmutex, unsigned int delay = 0xFFFFFFFF) {
        return pImpl->Wait(pmutex, delay);
    }
};

template <int N>
class NewOverrideBase {
};

typedef struct {
    size_t EntryCount;
    size_t SizeMask;
} TableType;

template <class T>
class HashSet {
public:
    TableType* pTable;

    __forceinline size_t GetSize() const {
        return pTable ? pTable->EntryCount : 0;
    }
};

class Thread;

class ThreadList : public NewOverrideBase<2> {
public:
    HashSet<Thread*> ThreadSet; // 0x00
    Mutex ThreadMutex;          // 0x08
    WaitCondition ThreadsEmpty; // 0x30
    void* RootThreadId;         // 0x38

private:
// src: PC_PDB_2019 0x1420406c0
    void finishAllThreads();
};

void ThreadList::finishAllThreads() {
    Mutex::Locker lock(&ThreadMutex);
    while (ThreadSet.GetSize()) {
        ThreadsEmpty.Wait(&ThreadMutex);
    }
}

} // namespace Scaleform
}   // namespace f4m_1420406c0

// @f4 0x1420407e0
namespace f4m_1420407e0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

class Thread {};
class ThreadList {
public:
    struct ThreadHashOp {
        __forceinline uint64_t operator()(Thread* const& p) const {
            uint64_t v = reinterpret_cast<uint64_t>(p);
            return (v >> 6) ^ v;
        }
    };
};

typedef Thread* ValT;
typedef ThreadList::ThreadHashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420407e0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { DAT_146577eb0->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1420407e0

// @f4 0x142040910
namespace f4m_142040910 {
struct Manager_142040910 {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();
};

extern Manager_142040910* DAT_146577498;
extern bool DAT_1465774a0;

void FUN_14203f690();
void FUN_1421229f0();

void FUN_142040910()
{
    if (DAT_146577498 != 0) {
        FUN_14203f690();
        Manager_142040910* manager = DAT_146577498;
        bool result = manager->unk10();
        DAT_146577498 = 0;
        DAT_1465774a0 = !result;
        FUN_1421229f0();
    }
}
}   // namespace f4m_142040910

// @f4 0x142040960
namespace f4m_142040960 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern void* DAT_146577498;
void FUN_1421229e0(void*, void*);

void FUN_142040960(void* apArg1, Object* apArg2)
{
    if (DAT_146577498 == 0)
    {
        FUN_1421229e0(apArg1, apArg2);
        apArg2->vf1(apArg1);
        DAT_146577498 = apArg2;
    }
}
}   // namespace f4m_142040960

// @f4 0x1420409b0
namespace f4m_1420409b0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420409b0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1420409b0

// @f4 0x142040a00
namespace f4m_142040a00 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142040a00(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142040a00

// @f4 0x142040a60
namespace f4m_142040a60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eae710[];
void FUN_1420414c0(Object*);

void* FUN_142040a60(Object* apArg1)
{
    apArg1->m0 = DAT_142eae710;
    FUN_1420414c0(apArg1);
    return apArg1;
}
}   // namespace f4m_142040a60

// @f4 0x142040a90
namespace f4m_142040a90 {
extern void* DAT_142eae710;
extern void* DAT_146577eb0;

void FUN_14212f980(void* object);
void* FUN_14212a620(void* object, void* arg);
void FUN_14210ebf0(void* object);

struct Source_142040a90
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

struct Result_142040a90
{
    const void* const* vtable;  
    void* unk08;
    void* unk10;
};

Result_142040a90* FUN_142040a90(Result_142040a90* result, Source_142040a90* source)
{
    result->vtable = &DAT_142eae710;
    FUN_14212f980(result);

    void* manager = DAT_146577eb0;
    void* allocated = (*(void* (__fastcall**)(void*, int, int))(*(uint64_t*)manager + 0x50))(manager, 0x78, 0);

    if (allocated != 0)
        allocated = FUN_14212a620(allocated, source->unk08);

    result->unk08 = allocated;
    result->unk10 = source->unk10;

    if (result->unk10 != 0)
        FUN_14210ebf0(result->unk10);

    return result;
}
}   // namespace f4m_142040a90

// @f4 0x142040b00
namespace f4m_142040b00 {
extern void* DAT_142eae710;

void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);
void FUN_1420414c0(void* self, void* args);

struct RefPtr_142040b00
{
    void* ptr;
};

struct Args_142040b00
{
    int unk00;
    RefPtr_142040b00 first;
    RefPtr_142040b00 second;
};

void* FUN_142040b00(void* self, RefPtr_142040b00* a, RefPtr_142040b00* b)
{
    *(void**)self = &DAT_142eae710;

    Args_142040b00 args;
    args.unk00 = 0;

    void* firstPtr = a->ptr;
    if (firstPtr != 0)
        FUN_14210ebf0(firstPtr);

    void* secondPtr = b->ptr;
    void* savedFirst = a->ptr;
    args.first.ptr = savedFirst;

    if (secondPtr != 0)
        FUN_14210ebf0(secondPtr);

    void* savedSecond = b->ptr;
    args.second.ptr = savedSecond;

    FUN_1420414c0(self, &args);

    if (savedSecond != 0)
        FUN_14210ec90(savedSecond);
    if (savedFirst != 0)
        FUN_14210ec90(savedFirst);

    return self;
}
}   // namespace f4m_142040b00

// @f4 0x142040b90
namespace f4m_142040b90 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void FUN_14210ebf0(); /* AddRef */ };
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) {
        if (src.pObject)
            src.pObject->FUN_14210ebf0();
        pObject = src.pObject;
    }
    C* pObject;
};
namespace GFx {
class FileOpenerBase : public RefCountVImpl {};
class ZlibSupportBase : public RefCountVImpl {};
class Loader {
public:
    struct LoaderConfig {
        LoaderConfig(unsigned loadFlags, const Ptr<FileOpenerBase>& pfileOpener, const Ptr<ZlibSupportBase>& zlib);
        unsigned DefLoadFlags;              // 00
        Ptr<FileOpenerBase> pFileOpener;    // 08
        Ptr<ZlibSupportBase> pZLibSupport;  // 10
    };
};
}}

// src: PC_PDB_2019 0x142040b90
Scaleform::GFx::Loader::LoaderConfig::LoaderConfig(unsigned loadFlags, const Ptr<FileOpenerBase>& pfileOpener, const Ptr<ZlibSupportBase>& zlib)
    : DefLoadFlags(loadFlags), pFileOpener(pfileOpener), pZLibSupport(zlib) {
}
}   // namespace f4m_142040b90

// @f4 0x142040c70
namespace f4m_142040c70 {
extern void FUN_142040960(uint64_t, uint64_t);

uint64_t FUN_142040c70(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_142040960((uint64_t)(argument2), (uint64_t)(argument3));
  return argument1;
}
}   // namespace f4m_142040c70

// @f4 0x142040c90
namespace f4m_142040c90 {
namespace Scaleform
{
    class SysAllocBase;

    namespace MemoryHeap
    {
        struct HeapDesc
        {
            unsigned int Flags;
            size_t MinAlign;
            size_t Granularity;
            size_t Reserve;
            size_t Threshold;
            size_t Limit;
            size_t HeapId;
            size_t Arena;
        };
    }

    class System
    {
    public:
        static void Init(const MemoryHeap::HeapDesc& rootHeapDesc, SysAllocBase* psysAlloc);
    };

    namespace GFx
    {
        class System : public Scaleform::System
        {
        public:
            System(Scaleform::SysAllocBase* psysAlloc);
        };
    }
}

// src: PC_PDB_2019 0x142040c90
Scaleform::GFx::System::System(Scaleform::SysAllocBase* psysAlloc)
{
    MemoryHeap::HeapDesc rootHeapDesc = { 0, 16, 0x4000, 0x4000, 0x40000, 0, 1, 0 };
    Scaleform::System::Init(rootHeapDesc, psysAlloc);
}
}   // namespace f4m_142040c90

// @f4 0x142040d40
namespace f4m_142040d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eae710[];
void FUN_14210ec90(void*);

void* FUN_142040d40(Object* apArg1)
{
    apArg1->m0 = DAT_142eae710;
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8);
    }
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    apArg1->m0 = DAT_142eae6e8;
    return DAT_142eae6e8;
}
}   // namespace f4m_142040d40

// @f4 0x142040d80
namespace f4m_142040d80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void FUN_14210ec90(void* object);

struct LoaderConfig
{
    uint8_t unknown000[0x08];
    void* unknown008;
    void* unknown010;
};

void FUN_142040d80(LoaderConfig* object)
{
    void* first = object->unknown010;
    if (first != NULL)
        FUN_14210ec90(first);
    void* second = object->unknown008;
    if (second != NULL)
        FUN_14210ec90(second);
}
}   // namespace f4m_142040d80

// @f4 0x142040df0
namespace f4m_142040df0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142040df0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142040df0

// @f4 0x142040ed0
namespace f4m_142040ed0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142040ed0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142040ed0

// @f4 0x142040f10
namespace f4m_142040f10 {
void FUN_14210ec90(void* object);
void FUN_140003110(void* object);

extern void* DAT_142eae710;
extern void* DAT_142eae6e8;

struct UnkObject_142040f10
{
    void* vftable;      
    void* unk08;        
    void* unk10;        
};

UnkObject_142040f10* FUN_142040f10(UnkObject_142040f10* object, int flags)
{
    object->vftable = &DAT_142eae710;

    if (object->unk08 != 0)
        FUN_14210ec90(object->unk08);

    if (object->unk10 != 0)
        FUN_14210ec90(object->unk10);

    object->vftable = &DAT_142eae6e8;

    if (flags & 1)
        FUN_140003110(object);

    return object;
}
}   // namespace f4m_142040f10

// @f4 0x142040f70
namespace f4m_142040f70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142040f70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142040f70

// @f4 0x142040fc0
namespace f4m_142040fc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142040fc0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142040fc0
