// src/f4staging/f4blk_140dd0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140dd90a0
namespace f4m_140dd90a0 {
// FUN_140dd90a0: finds the holder for a key (FUN_1403f74d0) and, when there is one, hands the value to its table
// (FUN_140dd3960) under the global spin lock in DAT_1458d0658. The shared BSSpinLock (scoped lock and unlock after
// CommonLibF4's BSAutoLock); the holder and its table are private stand-ins in own words.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;

struct HolderTable
{
    void FUN_140dd3960(void* const& value);

    uint8_t unknown000[0x8];
};

struct Holder
{
    uint8_t unknown000[0x18];
    HolderTable table;
};

Holder* FUN_1403f74d0(void* key);

void FUN_140dd90a0(void* key, void* value)
{
    Holder* holder = FUN_1403f74d0(key);
    if (holder)
    {
        AutoLock guard(DAT_1458d0658);
        holder->table.FUN_140dd3960(value);
    }
}
}   // namespace f4m_140dd90a0

// @f4 0x140dd9110
namespace f4m_140dd9110 {
// FUN_140dd9110: finds the holder for a key (FUN_1403f74d0) and, when there is one, hands the value to its table
// (FUN_140dd3ea0) under the global spin lock in DAT_1458d0658. The shared BSSpinLock (scoped lock and unlock after
// CommonLibF4's BSAutoLock); the holder and its table are private stand-ins in own words.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;

struct HolderTable
{
    void FUN_140dd3ea0(void* const& value);

    uint8_t unknown000[0x8];
};

struct Holder
{
    uint8_t unknown000[0x18];
    HolderTable table;
};

Holder* FUN_1403f74d0(void* key);

void FUN_140dd9110(void* key, void* value)
{
    Holder* holder = FUN_1403f74d0(key);
    if (holder)
    {
        AutoLock guard(DAT_1458d0658);
        holder->table.FUN_140dd3ea0(value);
    }
}
}   // namespace f4m_140dd9110

// @f4 0x140dd9180
namespace f4m_140dd9180 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd2380(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd6690(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd9180(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd2380(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd6690(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd9180

// @f4 0x140dd9210
namespace f4m_140dd9210 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd41d0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd6830(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd9210(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd41d0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd6830(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd9210

// @f4 0x140dd92a0
namespace f4m_140dd92a0 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd4290(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd6770(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd92a0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd4290(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd6770(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd92a0

// @f4 0x140dd9330
namespace f4m_140dd9330 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd4410(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd6410(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd9330(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd4410(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd6410(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd9330

// @f4 0x140dd93c0
namespace f4m_140dd93c0 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd4510(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd6500(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd93c0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd4510(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd6500(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd93c0

// @f4 0x140dd9450
namespace f4m_140dd9450 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd4620(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd6380(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd9450(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd4620(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd6380(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd9450

// @f4 0x140dd94e0
namespace f4m_140dd94e0 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140dd46f0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140dd68d0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140dd94e0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140dd46f0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140dd68d0(manager, &pair);
        }
    }
}
}   // namespace f4m_140dd94e0

// @f4 0x140dd9750
namespace f4m_140dd9750 {
// Takes the owner's spin lock, forwards the argument to the member at 0x118, then releases the lock.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
void FUN_140dd4380(void* member, void* arg);

struct LockScope_140dd9750 {
    BSSpinLock* lock;
    explicit LockScope_140dd9750(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope_140dd9750()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

void FUN_140dd9750(char* self, void* arg)
{
    LockScope_140dd9750 guard((BSSpinLock*)(self + 0x130));
    FUN_140dd4380(self + 0x118, arg);
}
}   // namespace f4m_140dd9750

// @f4 0x140dd97d0
namespace f4m_140dd97d0 {
// src: PC_PDB_2019 0x140dd97d0

struct LockGuard_140dd97d0 {
    explicit LockGuard_140dd97d0(BSSpinLock* l) : target(l) {
        if (target) {
            target->Lock();
        }
    }
    ~LockGuard_140dd97d0() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Pair_140dd97d0 {
    uint8_t* m_tag;
    void*** m_ptr;
};

class Sub_140dd97d0 {
public:
    int32_t FUN_140dd2680(Pair_140dd97d0& pair);
};

class Host_140dd97d0 {
public:
    BSSpinLock* FUN_140e7ace0();
    Sub_140dd97d0* FUN_140e7ad00();
    int32_t Run_140dd97d0(void* arg);
};

int32_t Host_140dd97d0::Run_140dd97d0(void* arg) {
    void* val = arg;
    void** localPtr = &val;
    uint8_t tag = 0x2b;
    LockGuard_140dd97d0 guard(FUN_140e7ace0());
    Sub_140dd97d0* sub = FUN_140e7ad00();
    if (sub) {
        Pair_140dd97d0 p;
        p.m_tag = &tag;
        p.m_ptr = &localPtr;
        return sub->FUN_140dd2680(p);
    }
    return 1;
}
}   // namespace f4m_140dd97d0

// @f4 0x140dd9ee0
namespace f4m_140dd9ee0 {
template <class T0, class T1> class BSTArray;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace AnimationSystemUtils
{
template <class T>
struct SetGraphVariableFunctor
{
    const void* pName;
    T tValue;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

// A reference to an object that counts its own references.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BSAnimationGraphManager
{
public:
    // A sub manager reference whose low bit is a flag.
    class DependentManagerSmartPtr : public BSTSmartPointer<BSAnimationGraphManager>
    {
    public:
        DependentManagerSmartPtr(const DependentManagerSmartPtr& arOther)
            : BSTSmartPointer<BSAnimationGraphManager>(arOther.QManager())
        {
            uiBits() = arOther.uiBits();
        }
        ~DependentManagerSmartPtr() { pPtr = QManager(); }

        BSAnimationGraphManager* QManager() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(reinterpret_cast<const uintptr_t&>(pPtr) & ~(uintptr_t)1);
        }
        uintptr_t& uiBits() { return reinterpret_cast<uintptr_t&>(pPtr); }
        const uintptr_t& uiBits() const { return reinterpret_cast<const uintptr_t&>(pPtr); }
    };

    class SubManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        typedef BSTArrayIterator<DependentManagerSmartPtr> iterator;
        iterator begin() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data); }
        iterator end() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data + size); }
    };

    virtual void DeleteThis(unsigned int auiFlags);   // slot 0
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    void FUN_140dd9ee0(struct SetSubGraphFloatVariableFunctorFwd& arFunctor);

    volatile long iRefCount;                    // 0x08
    char cPad0C[0x58 - 0x0C];
    SubManagerArray spSubManagersA;             // 0x58
    char cPad70[0xC8 - 0x70];
    BSSpinLock slUpdateLock;                    // 0xC8
    BSSpinLock slDependentManagerLock;          // 0xD0
    unsigned int uiActiveGraph;                 // 0xD8
    unsigned int uiGenerateDepth;               // 0xDC
};

struct SetSubGraphFloatVariableFunctorFwd : public AnimationSystemUtils::SetGraphVariableFunctor<float>
{
    void operator()(BSAnimationGraphManager& arManager)
    {
        arManager.ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float> >(*this);
    }
};

struct Holder : BSTIteratorBase
{
    explicit Holder(BSAnimationGraphManager::DependentManagerSmartPtr* a) : p(a) {}
    BSAnimationGraphManager::DependentManagerSmartPtr* p;
};

// src: PC_PDB_2019 0x140dd9ee0
void BSAnimationGraphManager::FUN_140dd9ee0(SetSubGraphFloatVariableFunctorFwd& arFunctor)
{
    MemoryContextScope kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);
    for (SubManagerArray::iterator it = spSubManagersA.begin(), itEnd = spSubManagersA.end(); it != itEnd; ++it)
    {
        DependentManagerSmartPtr curr(*it);
        Holder h(&curr);
        if (curr.QManager())
            arFunctor(*curr.QManager());
    }
}
}   // namespace f4m_140dd9ee0
