// src/f4staging/f4blk_140180000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <emmintrin.h>

// @f4 0x14018c460
namespace f4m_14018c460 {
class IOTask {
public:
    uint8_t unk00[0x30];
    volatile long refCount;   // +0x30
};

class QueuedPromoteReferencesTask : public IOTask {};

struct Item_14018c460 {
    explicit Item_14018c460(QueuedPromoteReferencesTask* apTask) : object(apTask)
    {
        if (apTask) {
            _InterlockedIncrement(&apTask->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    QueuedPromoteReferencesTask* object;
};

class BGSDynamicPersistenceManager {
public:
    void QueueTask(QueuedPromoteReferencesTask* apTask);


    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase count;                // +0x10
    uint32_t pad14;
    BSSpinLock lock;                   // +0x18
    volatile uint32_t suspended;       // +0x20
};

class IOManager {
public:
    bool AddTask(IOTask* a_task);
};

extern IOManager* DAT_145fff088;

// src: PC_PDB_2019 0x14018c460
// Keeps a new reference to the task in the queue (under its lock), then hands it to the IO manager unless suspended.
void BGSDynamicPersistenceManager::QueueTask(QueuedPromoteReferencesTask* apTask)
{
    lock.Lock();
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
    if (index != 0xffffffff) {
        new (static_cast<Item_14018c460*>(allocator.data) + index) Item_14018c460(apTask);
    }
    lock.Unlock();
    if (!suspended) {
        DAT_145fff088->AddTask(apTask);
    }
}
}   // namespace f4m_14018c460

// @f4 0x14018c510
namespace f4m_14018c510 {
// FUN_14018c510: under the array's spin lock, removes the first element equal to the given
// pointer.

void FUN_1400244d0(BSSpinLock* a_lock, const char* a_unk) throw();

struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct LockedPointerArray
{
    void FUN_14018c510(void* a_item);
    void FUN_14018f1d0(uint32_t a_index, uint32_t a_count) throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad14;
    BSSpinLock lock;
};

void LockedPointerArray::FUN_14018c510(void* a_item)
{
    ScopedSpinLock guard(&lock);
    int found = -1;
    for (uint32_t i = 0; i < base.size && found == -1; ++i) {
        if (static_cast<void**>(allocator.data)[i] == a_item) {
            found = i;
        }
    }
    if (found != -1) {
        FUN_14018f1d0(found, 1);
    }
}
}   // namespace f4m_14018c510

// @f4 0x14018c890
namespace f4m_14018c890 {
// Reasoned: drops a reference (count at 0x20) and destroys the object with the last one.
struct FUN_14018c890_Object
{
    void FUN_14018c8b0(); // destroys
    void FUN_14018c890();

    uint8_t       unk00[0x20];
    volatile long refCount; // 0x20
};

void FUN_14018c890_Object::FUN_14018c890()
{
    if (_InterlockedDecrement(&refCount) == 0)
        FUN_14018c8b0();
}
}   // namespace f4m_14018c890

// @f4 0x14018c8b0
namespace f4m_14018c8b0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class IOTask
{
public:
    virtual void DeleteThis(uint32_t aFlags);
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    virtual void DeleteThis(uint32_t aFlags);
    char pad08[0x28];
    volatile long refCount;         // 0x30
    uint32_t state;                 // 0x34
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern IOManager* DAT_145fff088;

struct TaskArray_14018c8b0
{
    QueuedPromoteReferencesTask** data;     // 0x00
    uint32_t pad08[2];
    uint32_t size;                          // 0x10
};

class BGSDynamicPersistenceManager
{
public:
    void QueuePausedTasks();

    TaskArray_14018c8b0 TaskArray;          // 0x00
    BSSpinLock TaskArrayLock;               // 0x18
    volatile int iPauseCount;               // 0x20
};

// src: PC_PDB_2019 0x14018c8b0
void BGSDynamicPersistenceManager::QueuePausedTasks()
{
    TaskArrayLock.Lock(0);
    for (uint32_t i = 0; i < TaskArray.size; ++i)
    {
        QueuedPromoteReferencesTask* task = TaskArray.data[i];
        if (task)
            _InterlockedIncrement(&task->refCount);
        if (task->state == 0)
            DAT_145fff088->AddTask(task);
        if (AtomicDecrement(&task->refCount) == 0)
            task->DeleteThis(1);
    }
    TaskArrayLock.Unlock();
}
}   // namespace f4m_14018c8b0

// @f4 0x14018c970
namespace f4m_14018c970 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScrapPtrArray_14018c970 : BSScrapArrayAllocator {
    BSTArrayBase base;
};

struct Item_14018c970 {
    virtual void Release0(int deleteSelf);
    virtual void Release1();
    virtual void Start();
    virtual void Finish();
    char pad[0x28];
    volatile long refCount;
    uint32_t state;
};

struct Owner_14018c970 {
    char pad[0x18];
    BSSpinLock lock;
    volatile long refCount;
};

void FUN_14018c5b0(Owner_14018c970*) throw();
void FUN_14018c8b0(Owner_14018c970*) throw();
void FUN_14018d220(ScrapPtrArray_14018c970*, Owner_14018c970*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();

void FUN_14018c970(Owner_14018c970* self)
{
    FUN_14018c5b0(self);
    self->lock.Lock(0);
    ScrapPtrArray_14018c970 items;
    FUN_14018d220(&items, self);
    self->lock.Unlock();

    for (uint32_t i = 0; i < items.base.size; ++i) {
        Item_14018c970** data = (Item_14018c970**)items.data;
        Item_14018c970* item = data[i];
        if (item->state != 6) {
            item->Start();
            data[i]->Finish();
        }
    }
    if (AtomicDecrement(&self->refCount) == 0)
        FUN_14018c8b0(self);

    if (items.data) {
        Item_14018c970** p = (Item_14018c970**)items.data;
        uint32_t count = items.base.size;
        if (count) {
        for (uint64_t n = count; n; --n, ++p) {
            Item_14018c970* item = *p;
            if (item && AtomicDecrement(&item->refCount) == 0)
                item->Release0(1);
        }
        }
        items.Deallocate();
        items.base.size = 0;
    }
    FUN_141b10fc0(&items.base);
}
}   // namespace f4m_14018c970

// @f4 0x14018ca80
namespace f4m_14018ca80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern BSSpinLock DAT_1458d46d0;

struct GlobalLock_14018ca80
{
    GlobalLock_14018ca80();
};

// Locks the global spin lock DAT_1458d46d0 for this scope (re-entrant for the owning thread).
GlobalLock_14018ca80::GlobalLock_14018ca80()
{
    uint32_t thread = GetCurrentThreadId();
    if (DAT_1458d46d0.owningThread == thread)
    {
        _InterlockedIncrement((long*)&DAT_1458d46d0.lockCount);
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&DAT_1458d46d0.lockCount, 1, 0) != 0)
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
        DAT_1458d46d0.owningThread = thread;
        _mm_mfence();
    }
}
}   // namespace f4m_14018ca80

// @f4 0x14018cb20
namespace f4m_14018cb20 {
extern int DAT_1458d46d0;
extern int DAT_1458d46d4;

void FUN_14018cb20()
{
    int current = DAT_1458d46d4;
    int decremented = current - 1;

    if (decremented == 0) {
        DAT_1458d46d0 = decremented;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_1458d46d4, decremented, current);
    } else {
        _InterlockedDecrement((long*)&DAT_1458d46d4);
    }
}
}   // namespace f4m_14018cb20

// @f4 0x14018cb50
namespace f4m_14018cb50 {
void* FUN_14018cb50(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14018cb50

// @f4 0x14018cb60
namespace f4m_14018cb60 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14018cb60(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14018cb60

// @f4 0x14018cb90
namespace f4m_14018cb90 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14018cb90(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14018cb90

// @f4 0x14018cea0
namespace f4m_14018cea0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14018cea0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018cea0

// @f4 0x14018cf20
namespace f4m_14018cf20 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14018cf20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018cf20

// @f4 0x14018cfb0
namespace f4m_14018cfb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14018cfb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14018cfb0
