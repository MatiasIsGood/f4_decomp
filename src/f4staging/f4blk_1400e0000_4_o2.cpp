// src/f4staging/f4blk_1400e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <string.h>

// @f4 0x1400e41f0
namespace f4m_1400e41f0 {
extern "C" {
void* FUN_140411410(void* source, uint64_t* result);
void FUN_1400e5880(void* self, void* source, void* item, uint32_t flags);
}

// src: reasoned name
void ProcessFirstItem(void* self, void* source)
{
    if (source) {
        if (*reinterpret_cast<const uint32_t*>(
                static_cast<const uint8_t*>(source) + 0x28) > 0u) {
            uint64_t result;
            void* item = FUN_140411410(source, &result);
            FUN_1400e5880(self, source, item, 0);
        }
    }
}
}   // namespace f4m_1400e41f0

// @f4 0x1400e4680
namespace f4m_1400e4680 {
struct Record_1400e4680
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned short field108;
    unsigned char state;
};

// src: reasoned - tests whether the record's state byte equals one.
bool IsStateByteOne(const void*, const Record_1400e4680* record)
{
    return record->state == 1;
}
}   // namespace f4m_1400e4680

// @f4 0x1400e46a0
namespace f4m_1400e46a0 {
// addr: 0x1400e46a0
// src: public symbols PC_PDB_2019 0x1400e46a0 ModelLoader::UpdateQueuedReferencePriorities

class TESObjectCELL;

class BSReadWriteLock_1400e46a0
{
public:
    unsigned int m_owningThread;   // 0x00
    unsigned int m_count;          // 0x04
};

extern "C" void FUN_141b10930(BSReadWriteLock_1400e46a0* a1);
extern "C" void FUN_141b10bf0(BSReadWriteLock_1400e46a0* a1);

class BSAutoReadLock_1400e46a0
{
public:
    BSAutoReadLock_1400e46a0(BSReadWriteLock_1400e46a0& arLock) : m_lock(&arLock) { FUN_141b10930(m_lock); }
    ~BSAutoReadLock_1400e46a0() { if (m_lock) FUN_141b10bf0(m_lock); }
    BSReadWriteLock_1400e46a0* m_lock;
};

struct PriorityUpdater_1400e46a0
{
    PriorityUpdater_1400e46a0(TESObjectCELL* apCell) : apCriticalCell(apCell) {}
    TESObjectCELL* apCriticalCell;   // 0x00
};

struct ScatterTable_1400e46a0
{
    char m_data[0x28];
};

extern "C" void FUN_1400e7490(ScatterTable_1400e46a0* a1, PriorityUpdater_1400e46a0* a2);

struct ReferenceMap_1400e46a0
{
    char pad000[8];
    ScatterTable_1400e46a0 m_table;   // 0x08
    void ForEach(PriorityUpdater_1400e46a0& arFunctor) { FUN_1400e7490(&m_table, &arFunctor); }
};

class ModelLoader_1400e46a0
{
public:
    char pad000[8];
    ReferenceMap_1400e46a0 QueuedReferences;    // 0x08
    char pad038[0x30];
    BSReadWriteLock_1400e46a0 LockReferences;   // 0x68

    void FUN_1400e46a0(TESObjectCELL* apCriticalCell);
};

void ModelLoader_1400e46a0::FUN_1400e46a0(TESObjectCELL* apCriticalCell)
{
    BSAutoReadLock_1400e46a0 locker(LockReferences);
    PriorityUpdater_1400e46a0 updater(apCriticalCell);
    QueuedReferences.ForEach(updater);
}
}   // namespace f4m_1400e46a0

// @f4 0x1400e4700
namespace f4m_1400e4700 {
extern "C" {
__declspec(dllimport) unsigned long GetCurrentThreadId();
__declspec(dllimport) unsigned long WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
void FUN_141ca2240(void* worker);
}

// src: reasoned name
void SignalAndWaitForWorker(void* self)
{
    unsigned char* worker =
        *reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(self) + 0x1300);
    const uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);

    if (workerThreadId != GetCurrentThreadId()) {
        FUN_141ca2240(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xFFFFFFFFUL, 0);
    }
}
}   // namespace f4m_1400e4700

// @f4 0x1400e4750
namespace f4m_1400e4750 {
uint64_t FUN_141ca2240(uint64_t);

uint32_t FUN_1400e4750(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1300);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    if (value2 == callResult1) {
        return callResult1;
    }
    FUN_141ca2240(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x1380);
    const uint32_t callResult3 = static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value5)));
    return callResult3;
}
}   // namespace f4m_1400e4750

// @f4 0x1400e47b0
namespace f4m_1400e47b0 {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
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
};

void FUN_141ca2690(void*, void*);

bool FUN_1400e47b0(ModelLoader* apThis)
{
    void* dummy;
    void** taskSlot = &dummy + 1;
    *taskSlot = 0;
    FUN_141ca2690(&apThis->m80, taskSlot);
    if (*taskSlot != 0)
    {
        void* value2 = *taskSlot;
        Object2* cur = (Object2*)value2;
        do
        {
            cur->vf6();
            FUN_141ca2690(&apThis->m80, taskSlot);
            cur = (Object2*)*taskSlot;
        } while (cur != 0);
    }
    return true;
}
}   // namespace f4m_1400e47b0

// @f4 0x1400e4b20
namespace f4m_1400e4b20 {
extern __declspec(thread) uint32_t DAT_146a8c6d4;
// src: reasoned — replaces a thread-local state value and returns its previous
// value.
uint32_t ExchangeThreadStateValue(void *context, uint32_t value) {
  (void)context;
  uint32_t previous = DAT_146a8c6d4;
  DAT_146a8c6d4 = value;
  return previous;
}
}   // namespace f4m_1400e4b20

// @f4 0x1400e4b50
namespace f4m_1400e4b50 {
// Does nothing (an empty override or callback).
void FUN_1400e4b50()
{
}
}   // namespace f4m_1400e4b50

// @f4 0x1400e4b60
namespace f4m_1400e4b60 {
// Spin lock: owning thread id, then the recursion count.
struct SpinLock
{
    void FUN_141b10930();  // lock
    void FUN_141b10bf0();  // unlock

    uint32_t      owningThread;  // 00
    volatile long lockCount;     // 04
};

// Holds a SpinLock for the lifetime of the scope.
struct SpinLockGuard
{
    explicit SpinLockGuard(SpinLock* held) : lock(held) { lock->FUN_141b10930(); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    SpinLock* lock;
};

// Task counters read for the loading progress line.
struct TaskCounters
{
    uint8_t  unk0000[0x135c];
    volatile uint32_t unk135c;  // 135C: tasks in post processing
    uint8_t  unk1360[0x28];
    volatile uint32_t unk1388;  // 1388
    uint8_t  unk138c[0xa4];
    volatile uint32_t unk1430;  // 1430: tasks queued
};

// The main window (only its handle is used here).
struct MainWindow
{
    void* unk00[6];
    void* handle;  // 30
};

struct ReferenceLoader
{
    void FUN_1400e4b60();

    uint8_t       unk00[0x14];
    uint32_t      unk14;    // 14: references queued
    uint32_t      unk18;    // 18: references finished
    uint8_t       unk1c[0x4c];
    SpinLock      lock;     // 68
    uint8_t       unk70[0x1290];
    TaskCounters* unk1300;  // 1300: background processing counters
};

extern bool            DAT_1461e0940;  // set while the progress title must be left alone
extern TaskCounters*   DAT_145fff088;
extern bool            DAT_1458d0840;  // the window title currently shows loading progress
extern MainWindow*     DAT_145aa4278;
extern const char*     DAT_14378e400;  // the application's normal window title ("Fallout4")
__declspec(dllimport) int DAT_142c18120(void* window, const char* text);  // sets a window's title text

int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);  // formats into buffer

// Shows how much loading work is outstanding in the main window's title, and restores the normal
// title once everything is done.
void ReferenceLoader::FUN_1400e4b60()
{
    if (DAT_1461e0940) {
        return;
    }

    uint32_t references;
    {
        SpinLockGuard guard(&lock);
        references = unk14 - unk18;
    }

    TaskCounters* counters = unk1300;
    uint32_t background = counters->unk1388 + counters->unk135c;
    uint32_t tasks = DAT_145fff088->unk1430;
    uint32_t postProcessing = DAT_145fff088->unk135c;
    if (tasks == 0 && background == 0 && references == 0 && postProcessing == 0) {
        if (DAT_1458d0840) {
            DAT_1458d0840 = false;
            DAT_142c18120(DAT_145aa4278->handle, DAT_14378e400);
        }
    } else {
        char title[260];
        FUN_1400431d0(title, sizeof(title),
                      "Loading %u references( %u background processing ) and %u tasks( %u post processing )",
                      references, background, tasks, postProcessing);
        DAT_1458d0840 = true;
    }
}
}   // namespace f4m_1400e4b60

// @f4 0x1400e4c70
namespace f4m_1400e4c70 {
// Win32 imports.  src: reasoned name
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

// The per-thread save worker.  src: reasoned name
struct SaveWorker {
    char pad00[0x40];
    uint32_t threadId;         // +0x40
    char pad44[0x90 - 0x44];
    uint8_t active;            // +0x90
    char pad91[0x1380 - 0x91];
    void* wakeEvent;           // +0x1380
};

// The engine-wide save state.  src: reasoned name
struct SaveState {
    char pad00[0x13e8];
    uint64_t field13e8;        // +0x13e8
    uint64_t field13f0;        // +0x13f0
    uint64_t field13f8;        // +0x13f8
    uint64_t field1400;        // +0x1400
    uint64_t field1408;        // +0x1408
    uint64_t field1410;        // +0x1410
    uint64_t field1418;        // +0x1418
};

// The save context that owns the worker.  src: reasoned name
struct SaveContext {
    char pad00[0x1300];
    SaveWorker* worker;        // +0x1300
};

// src: reasoned name
extern "C" SaveState* DAT_145fff088;
extern "C" uint32_t DAT_1458d07b0;

extern "C" void FUN_1400e51e0(SaveContext* self);
extern "C" void FUN_141b15b20(SaveWorker* worker);
extern "C" void FUN_141ca2240(SaveWorker* worker);
extern "C" void FUN_141ca41b0(SaveState* state);

// Wakes the save worker and clears the pending save state.
void FUN_1400e4c70(SaveContext* self)
{
    FUN_1400e51e0(self);

    self->worker->active = 1;
    SaveWorker* worker = self->worker;
    uint32_t threadId = worker->threadId;
    if (threadId != GetCurrentThreadId()) {
        FUN_141ca2240(worker);
        SetEvent(worker->wakeEvent);
    }

    FUN_141b15b20(self->worker);

    if (DAT_145fff088 != NULL) {
        FUN_141ca41b0(DAT_145fff088);
        DAT_145fff088->field13f0 = 0;
        DAT_145fff088->field13f8 = 0;
        DAT_145fff088->field1400 = 0;
        DAT_145fff088->field1408 = 0;
        DAT_145fff088->field13e8 = 0;
        DAT_145fff088->field1410 = 0;
        DAT_145fff088->field1418 = 0;
    }

    DAT_1458d07b0 = 1;
}
}   // namespace f4m_1400e4c70

// @f4 0x1400e4d60
namespace f4m_1400e4d60 {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    void* m30; // +0x30
    uint8_t pad38[0x30];
    unsigned char m68; // +0x68
};

struct Object2
{
    int m0; // +0x0
};

extern __declspec(thread) unsigned char DAT_146a8c6d0;
void FUN_1400e7360(void*, void*, int, void*, void*);
void FUN_141b107a0(void*, int, int);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

void FUN_1400e4d60(ModelLoader* apThis, Object2* ahRef)
{
    int tmp;
    char tmp2;
    if (DAT_146a8c6d0 != 0)
    {
        FUN_141b109b0(&apThis->m68);
        FUN_141b107a0(&tmp, ahRef->m0, 0);
        FUN_1400e7360(&apThis->m10, apThis->m30, tmp, ahRef, &tmp2);
        if (&apThis->m68 != 0)
        {
            FUN_141b10c00(&apThis->m68);
        }
    }
}
}   // namespace f4m_1400e4d60

// @f4 0x1400e4e00
namespace f4m_1400e4e00 {
struct BSReadWriteLock;
void FUN_141b10930(BSReadWriteLock* lock);   // BSReadWriteLock::LockRead
void FUN_141b10bf0(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockRead

// src: modding community (BSReadWriteLock: owning thread id, then the lock count)
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// src: reasoned name. Holds a read lock for its scope.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock() { if (lock) FUN_141b10bf0(lock); }
    BSReadWriteLock* lock;
};

// The two queue counters this check reads; the queue type is not identified.
struct WorkQueueCounters {
    int32_t GetQueuedTotal() const { return queuedCount + pendingCount; }

    char unknown[0x135c];
    volatile int32_t pendingCount;    // 135c
    char unknown2[0x1388 - 0x1360];
    volatile int32_t queuedCount;     // 1388
    char unknown3[0x1430 - 0x138c];
    volatile int32_t activeCount;      // 1430
};

extern WorkQueueCounters* DAT_145fff088;

struct WorkOwner {
    bool HasPendingWork();

    char unknown[0x14];
    uint32_t added;                    // 14
    uint32_t finished;                 // 18
    char unknown2[0x68 - 0x1c];
    BSReadWriteLock lock;              // 68
    char unknown3[0x1300 - 0x70];
    WorkQueueCounters* queue;          // 1300
};

// src: reasoned name. True while the owner, its queue or the global queue still has work outstanding.
bool WorkOwner::HasPendingWork()
{
    uint32_t outstanding;
    {
        BSAutoReadLock guard(&lock);
        outstanding = added - finished;
    }
    if (outstanding != 0 || queue->GetQueuedTotal() != 0 || DAT_145fff088->activeCount != 0 || DAT_145fff088->pendingCount != 0)
        return true;
    return false;
}
}   // namespace f4m_1400e4e00

// @f4 0x1400e4ea0
namespace f4m_1400e4ea0 {
struct ReadWriteLock;
void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);

struct ReadWriteLock
{
    uint32_t owner;
    uint32_t state;
};

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct SlotTable
{
    void* vtable;
    void* slots;
    uint32_t capacity;
    uint32_t slotCount;
    uint32_t freeCount;
    uint32_t firstFree;
    unsigned char tableState[0x48];
    ReadWriteLock lock;

    uint32_t FUN_1400e4ea0();
};

uint32_t SlotTable::FUN_1400e4ea0()
{
    ReadLockScope scope;
    scope.Enter(&lock);
    uint32_t usedCount = slotCount - freeCount;
    scope.Leave();
    return usedCount;
}
}   // namespace f4m_1400e4ea0

// @f4 0x1400e4ef0
namespace f4m_1400e4ef0 {
struct BSReadWriteLock_1400e4ef0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1400e4ef0
{
    explicit BSAutoWriteLock_1400e4ef0(BSReadWriteLock_1400e4ef0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1400e4ef0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1400e4ef0* lock;
};

struct Owner_1400e4ef0
{
    char pad00[0x44];
    int32_t total;                      // 0x44
    int32_t used;                       // 0x48
    char pad4c[0x68 - 0x4c];
    BSReadWriteLock_1400e4ef0 lock;     // 0x68

    int FUN_1400e4ef0();
};

int Owner_1400e4ef0::FUN_1400e4ef0()
{
    BSAutoWriteLock_1400e4ef0 guard(&lock);
    return total - used;
}
}   // namespace f4m_1400e4ef0

// @f4 0x1400e4f60
namespace f4m_1400e4f60 {
int FUN_141b4f240(const char* path, const char* name, int flag, int zero);

int FUN_1400e4f60(void* unused, const char* name)
{
    char path[260];
    strcpy_s(path, "Data\\Meshes\\");
    strcat_s(path, name);
    char* slash = strrchr(path, '\\');
    if (!slash)
        return 0;
    strcpy_s(slash, path + sizeof(path) - slash, "\\*.NIF");
    return FUN_141b4f240(path, name, 1, 0);
}
}   // namespace f4m_1400e4f60
