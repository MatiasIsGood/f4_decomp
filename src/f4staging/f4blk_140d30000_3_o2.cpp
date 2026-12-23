// src/f4staging/f4blk_140d30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140d33020
namespace f4m_140d33020 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d33020(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d33020

// @f4 0x140d33060
namespace f4m_140d33060 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d33060(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value1 != value2) {
        if (value1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value1;
        if (value2 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value2);
                (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d33060

// @f4 0x140d330b0
namespace f4m_140d330b0 {
void FUN_1400acad0(void*, void*, void*);

int FUN_140d330b0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1400acad0(apArg3, apArg2, apArg3);
    return 0;
}
}   // namespace f4m_140d330b0

// @f4 0x140d330d0
namespace f4m_140d330d0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d330d0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d330d0

// @f4 0x140d33140
namespace f4m_140d33140 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d33140(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value1 != value2) {
        if (value2 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x30)));
        }
        *reinterpret_cast<char**>(arg2) = value2;
        if (value1 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x30)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value1);
                (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d33140

// @f4 0x140d33180
namespace f4m_140d33180 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d33180(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace f4m_140d33180

// @f4 0x140d331a0
namespace f4m_140d331a0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d331a0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace f4m_140d331a0

// @f4 0x140d33390
namespace f4m_140d33390 {
extern __declspec(thread) int DAT_146a8c9c0;

struct TESBoundObject : TESForm
{
};

struct QueueWithOverflowTESBoundObject64
{
    bool Pop(TESBoundObject** item);
};

struct IGCQueue
{
    unsigned char pad[0x80];
    QueueWithOverflowTESBoundObject64 ItemQueue;
};

bool FUN_140d31480(void* queue, TESBoundObject** item);
void FUN_14010ec30(void* manager, TESForm* form);
extern void* DAT_1458cf080;

struct SavedMarker
{
    int value;
};

struct PoppedItem
{
    TESBoundObject* value;
};

// Real name: CleanupQueue<BaseObjectQueuePolicy,FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue  // src: PC_PDB_2019 0x140d33390
bool FUN_140d33390(IGCQueue* self)
{
    SavedMarker marker;
    marker.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;

    PoppedItem popped;
    if (FUN_140d31480(&self->ItemQueue, &popped.value))
    {
        TESBoundObject* savedItem = popped.value;
        FUN_14010ec30(DAT_1458cf080, savedItem);
        delete savedItem;
        DAT_146a8c9c0 = marker.value;
        return true;
    }
    DAT_146a8c9c0 = marker.value;
    return false;
}
}   // namespace f4m_140d33390

// @f4 0x140d33420
namespace f4m_140d33420 {
// Per-thread mode word at .tls offset 0x9c0.  src: reasoned name
extern "C" { extern __declspec(thread) int32_t DAT_146a8c9c0; }

// Runs the operation in the alternate mode.  src: reasoned name
bool FUN_140d2ccf0(void* self);

// Runs the operation with the mode word switched to 0x56.  src: reasoned name
bool FUN_140d33420(void* self)
{
    int32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    bool result = FUN_140d2ccf0(self);
    DAT_146a8c9c0 = saved;
    return result != 0;
}
}   // namespace f4m_140d33420

// @f4 0x140d334f0
namespace f4m_140d334f0 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationContextScope() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct CleanupQueue;
uint8_t FUN_140d2cdc0(CleanupQueue* queue) throw();

// A queue of resources waiting to be cleaned up.
struct CleanupQueue {
    bool FUN_140d334f0() throw();
};

// Processes the queue with the thread's allocation context set to 0x46; true when anything was done.
bool CleanupQueue::FUN_140d334f0() throw()
{
    AllocationContextScope scope(0x46);
    return FUN_140d2cdc0(this) != 0;
}
}   // namespace f4m_140d334f0

// @f4 0x140d33620
namespace f4m_140d33620 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct Queue_140d33620;
uint8_t FUN_140d32e40(Queue_140d33620* queue) throw();
uint8_t FUN_140d2cf00(Queue_140d33620* queue) throw();

struct Scope_140d33620
{
    uint32_t saved;
    Scope_140d33620(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~Scope_140d33620() throw() { DAT_146a8c9c0 = saved; }
};

uint8_t FUN_140d33620(Queue_140d33620* queue)
{
    Scope_140d33620 scope(0x56);
    uint8_t first = FUN_140d32e40(queue);
    uint8_t second = FUN_140d2cf00(queue);
    return second || first;
}
}   // namespace f4m_140d33620

// @f4 0x140d33840
namespace f4m_140d33840 {
// FUN_140d33840: 20 bytes.
// Forwarder: steps the incoming pointer 0x80 bytes forward to the subobject
// the callee works on. Always returns true.

struct Subobject140d33840;

void FUN_140d33b70(Subobject140d33840* object);

bool FUN_140d33840(Subobject140d33840* object)
{
    FUN_140d33b70(reinterpret_cast<Subobject140d33840*>(reinterpret_cast<char*>(object) + 0x80));
    return true;
}
}   // namespace f4m_140d33840

// @f4 0x140d33860
namespace f4m_140d33860 {
void FUN_140d33ec0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t FUN_140d33860(char* arg0)
{
    FUN_140d33ec0((arg0 + 0x80));
    return 1;
}
}   // namespace f4m_140d33860

// @f4 0x140d33880
namespace f4m_140d33880 {
// src: reasoned name

void FUN_140d33a00();

bool FUN_140d33880()
{
    FUN_140d33a00();
    return 1;
}
}   // namespace f4m_140d33880

// @f4 0x140d33890
namespace f4m_140d33890 {
// src: reasoned name

void FUN_140d33ac0();

bool FUN_140d33890()
{
    FUN_140d33ac0();
    return 1;
}
}   // namespace f4m_140d33890

// @f4 0x140d338a0
namespace f4m_140d338a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140d338a0
{
    explicit BSAutoLock_140d338a0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140d338a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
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

struct Node_140d338a0
{
    void* value;
};

struct Pool_140d338a0
{
    char data[8];
};

Node_140d338a0* FUN_140d307e0(void* pool) throw();
Node_140d338a0* FUN_140d34ea0(void* pool) throw();
void FUN_140d2bc60(void* list, Node_140d338a0* node) throw();

struct Owner_140d338a0
{
    void FUN_140d338a0(void** value) throw();

    char pad000[0x200];
    char list[0x600];           // 0x200
    char pool[0x600];           // 0x800
    BSSpinLock lock;            // 0xe00
    char overflow[8];           // 0xe08
};

void Owner_140d338a0::FUN_140d338a0(void** value) throw()
{
    Node_140d338a0* node = FUN_140d307e0(pool);
    if (node)
    {
        node->value = *value;
        FUN_140d2bc60(list, node);
        return;
    }
    BSAutoLock_140d338a0 guard(&lock);
    node = FUN_140d34ea0(overflow);
    if (node)
        node->value = *value;
}
}   // namespace f4m_140d338a0

// @f4 0x140d33ac0
namespace f4m_140d33ac0 {
// One pool slot.  src: reasoned name
struct Slot
{
    uint32_t m_uiValue;  // 0x00
};

// A pool of slots.  src: reasoned name
struct SlotPool
{
    uint8_t m_auUnk000[0x10];
};

// The queue the slots are pushed onto.  src: reasoned name
struct SlotQueue
{
    uint8_t m_auUnk000[0x10];
};

// The owner of the pools, the queue and the lock.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x100];
    SlotQueue m_kQueue;      // 0x100
    uint8_t m_auUnk110[0x5f0];
    SlotPool m_kPoolA;       // 0x700
    uint8_t m_auUnk710[0x5f0];
    BSSpinLock m_kLock;      // 0xd00
    SlotPool m_kPoolB;       // 0xd08
};

extern "C" Slot* FUN_140d30ab0(SlotPool* pPool);
extern "C" Slot* FUN_140d35050(SlotPool* pPool);
extern "C" void FUN_140d2bf70(SlotQueue* pQueue, Slot* pSlot);
extern "C" void FUN_1400244d0(BSSpinLock* pLock, uint32_t uiFlags);

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Pushes a value onto the queue, or stores it into a fresh pool slot.  src: reasoned name
void FUN_140d33ac0(Owner* pOwner, const uint32_t* puiValue)
{
    Slot* pSlot = FUN_140d30ab0(&pOwner->m_kPoolA);
    if (pSlot != NULL)
    {
        pSlot->m_uiValue = *puiValue;
        FUN_140d2bf70(&pOwner->m_kQueue, pSlot);
        return;
    }

    BSSpinLock* pLock = &pOwner->m_kLock;
    FUN_1400244d0(pLock, 0);
    Slot* pOther = FUN_140d35050(&pOwner->m_kPoolB);
    if (pOther != NULL)
        pOther->m_uiValue = *puiValue;
    if (pLock != NULL)
        Unlock(pLock);
}
}   // namespace f4m_140d33ac0

// @f4 0x140d33c20
namespace f4m_140d33c20 {
extern "C" bool FUN_140d2c760(void* self, void* a);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t a);
extern "C" void* FUN_140d350e0(void* self);

struct Cls_140d33c20 {
    uint8_t unk00[0xe00];
    BSSpinLock lock;
    uint8_t unk_e08[8];
};

struct RefCounted_140d33c20 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140d33c20(Cls_140d33c20* self, void** value)
{
    if (FUN_140d2c760(self, value)) {
        return;
    }
    BSSpinLock* lock = &self->lock;
    FUN_1400244d0(lock, 0);
    void* slot = FUN_140d350e0(&self->unk_e08);
    if (slot != nullptr) {
        *static_cast<void**>(slot) = *value;
        void* obj = *value;
        if (obj != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140d33c20*>(obj)->refCount);
        }
    }
    if (lock != nullptr) {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, static_cast<long>(next), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140d33c20

// @f4 0x140d33cb0
namespace f4m_140d33cb0 {
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::Push  // src: PDB 1.10.155

struct BipedAnimSmartPointer  // src: PDB 1.10.155
{
    long* pPtr;
};

struct LocklessItemQueue  // src: PDB 1.10.155
{
    char pad00[0x200];
    char Queued[0x600];  // +0x200 (absolute 0x200)
    char Free[0x600];    // +0x800 (absolute 0x800)
};

struct QueueWithOverflow  // src: PDB 1.10.155
{
    LocklessItemQueue ItemQueue;  // 0x000
    BSSpinLock OverflowLock;      // 0xe00
    char OverflowA[8];            // 0xe08
};

extern "C" BipedAnimSmartPointer* FUN_140d30c10(void* apFree);
extern "C" void FUN_1400acad0(BipedAnimSmartPointer* apDest, const BipedAnimSmartPointer* apItem);
extern "C" void FUN_140d2c0f0(void* apQueued, BipedAnimSmartPointer* apItem);
extern "C" void FUN_1400244d0(BSSpinLock* apLock, const char* apId);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" BipedAnimSmartPointer* FUN_140d35170(void* apArena);

void FUN_140d33cb0(QueueWithOverflow* apQueue, const BipedAnimSmartPointer* apItem)
{
    BipedAnimSmartPointer* slot = FUN_140d30c10(&apQueue->ItemQueue.Free);
    if (slot != nullptr)
    {
        FUN_1400acad0(slot, apItem);
        FUN_140d2c0f0(&apQueue->ItemQueue.Queued, slot);
        return;
    }

    BSSpinLock* lock = &apQueue->OverflowLock;
    FUN_1400244d0(lock, nullptr);

    BipedAnimSmartPointer* overflow = FUN_140d35170(&apQueue->OverflowA);
    if (overflow != nullptr)
    {
        overflow->pPtr = apItem->pPtr;
        if (apItem->pPtr != nullptr)
            _InterlockedIncrement(apItem->pPtr);
    }

    if (lock != nullptr)
    {
        long lockCount = lock->lockCount;
        long decremented = lockCount - 1;
        if (decremented == 0)
        {
            lock->owningThread = decremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, decremented, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140d33cb0

// @f4 0x140d33d80
namespace f4m_140d33d80 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool FUN_140d2c860(PointerQueue* queue) throw();
CountedPtr* FUN_140d35200(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void FUN_140d33d80(PointerQueue* queue, const CountedPtr* item)
{
    if (FUN_140d2c860(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = FUN_140d35200(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d33d80

// @f4 0x140d33e20
namespace f4m_140d33e20 {
struct Observer
{
    const void* dispatch;
    volatile long references;
};

struct ObserverPointer
{
    Observer* observer;

    ObserverPointer(const ObserverPointer& source) : observer(source.observer)
    {
        Observer* retained = source.observer;
        if (retained)
            _InterlockedIncrement(&retained->references);
        observer = retained;
    }
};

struct ObserverArray;
struct ObserverRegistry
{
    unsigned char registryState[0x680];
    BSSpinLock lock;
    void* observerArrayStorage;
};

bool FUN_140d2c980(ObserverRegistry* registry, const ObserverPointer& observer);
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);
ObserverPointer* FUN_140d35290(ObserverArray* array);

void FUN_140d33e20(ObserverRegistry* registry, const ObserverPointer& observer)
{
    if (!FUN_140d2c980(registry, observer))
    {
        BSSpinLock* lock = &registry->lock;
        FUN_1400244d0(lock, 0);
        ObserverArray* array = reinterpret_cast<ObserverArray*>(&registry->observerArrayStorage);
        ObserverPointer* added = FUN_140d35290(array);
        if (added)
        {
            added->ObserverPointer::ObserverPointer(observer);
        }

        if (lock)
        {
            long* lockCount = (long*)&lock->lockCount;
            const long count = lock->lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement(lockCount);
            }
        }
    }
}
}   // namespace f4m_140d33e20

// @f4 0x140d33ec0
namespace f4m_140d33ec0 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0x14400];
    BSSpinLock lock;
    PointerPool pool;
};

bool FUN_140d2c8f0(PointerQueue* queue) throw();
CountedPtr* FUN_140d35290(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void FUN_140d33ec0(PointerQueue* queue, const CountedPtr* item)
{
    if (FUN_140d2c8f0(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = FUN_140d35290(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d33ec0

// @f4 0x140d33f60
namespace f4m_140d33f60 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct Counted {
    char unknown000[0x8];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    Counted* object;
    static Counted* Acquire(Counted* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool FUN_140d2ca10(PointerQueue* queue) throw();
CountedPtr* FUN_140d35320(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void FUN_140d33f60(PointerQueue* queue, const CountedPtr* item)
{
    if (FUN_140d2ca10(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = FUN_140d35320(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*item);
}
}   // namespace f4m_140d33f60
