// src/f4staging/f4blk_141b60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x141b6c090
namespace f4m_141b6c090 {
extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs);
    __declspec(dllimport) void LeaveCriticalSection(void* cs);
}

// The Win32 critical section embedded in a tasklet.
struct Win32CriticalSection {
    void* DebugInfo;
    int32_t LockCount;
    int32_t RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: RTTI (BSWin32TaskletManager, virtual slot 7)
struct BSWin32TaskletManager {
    void* vtablePtr;                    // 0x00
    uint64_t taskletData;               // 0x08
    uint64_t managerState;              // 0x10
    Win32CriticalSection lock;          // 0x18
    bool pendingFlag;                   // 0x40
    bool activeFlag;                    // 0x41

    bool FUN_141b6c090(BSWin32TaskletManager* tasklet);
};

bool BSWin32TaskletManager::FUN_141b6c090(BSWin32TaskletManager* tasklet)
{
    EnterCriticalSection(&tasklet->lock);
    bool consumed;
    if (tasklet->pendingFlag) {
        tasklet->activeFlag = false;
        consumed = true;
    } else {
        consumed = false;
    }
    LeaveCriticalSection(&tasklet->lock);
    return consumed;
}
}   // namespace f4m_141b6c090

// @f4 0x141b6c0e0
namespace f4m_141b6c0e0 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void FUN_141b6c0e0(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::FUN_141b6c0e0(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_141b6c0e0

// @f4 0x141b6c100
namespace f4m_141b6c100 {
// src: FNV BSConsoleFileCache priority-bucket insertion; target uses semaphore without extra counter increment.
struct Inner{unsigned field0;unsigned field4;unsigned field8;unsigned fieldc;unsigned field10;unsigned field14;unsigned field18;unsigned field1c;unsigned field20;unsigned field24;unsigned field28;unsigned field2c;unsigned field30;unsigned field34;unsigned field38;unsigned field3c;unsigned field40;unsigned priority;};
struct Item{void* field0;unsigned char state;Inner* inner;void* field18;Item* next;};
struct Queue{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;CRITICAL_SECTION lock;Item* heads[64];Item** tails[64];HANDLE semaphore;bool FUN_141b6c100(Item*);};
bool Queue::FUN_141b6c100(Item* item){Inner* initial=item->inner;bool result;if(initial){EnterCriticalSection(&lock);Inner* inner=item->inner;unsigned index=inner->priority;if(index>=64)index=63;if(!heads[index])tails[index]=&heads[index];*tails[index]=item;tails[index]=&item->next;item->next=0;item->state=0;LeaveCriticalSection(&lock);ReleaseSemaphore(semaphore,1,0);result=true;}else result=false;return result;}
}   // namespace f4m_141b6c100

// @f4 0x141b6c1d0
namespace f4m_141b6c1d0 {
class BSWin32TaskletData;
struct BSTaskletGroupData;

class BSWin32TaskletManager
{
public:
    uint8_t unk00[0x78];
    uint8_t bTerminated;
    uint8_t unk79[7];
    uint8_t QueueLock[0x28];
    BSWin32TaskletData* pQueueHead[0x40];
    uint8_t unk2a8[0x200];
    void* StartSemaphore;

    void ProcessQueue();

private:
    bool QueueTaskData(BSWin32TaskletData& taskData);
};

struct BSTaskletGroupData
{
    uint8_t unk00[0x10];
    void* semaphore;
    uint8_t lock[0x28];
    uint8_t unk40;
    uint8_t flag41;
    uint8_t flag42;
    uint8_t unk43[0x5];
    uint32_t limit48;
    uint32_t count4c;
};

class BSWin32TaskletData
{
public:
    virtual void unk00();
    virtual bool unk08();
    virtual void unk10();
    virtual void unk18();

    uint8_t m08;
    uint8_t pad09[7];
    BSTaskletGroupData* m10;
    uint8_t m18;
    uint8_t pad19[3];
    int32_t m1c;
    BSWin32TaskletData* m20;
};

// src: PC_PDB_2019 0x141b6c1d0
void BSWin32TaskletManager::ProcessQueue()
{
    if (bTerminated)
        return;

    uint8_t zero = 0;
    BSTaskletGroupData* nullGroup = 0;

    while (true)
    {
        BSTaskletGroupData* group = nullGroup;

        WaitForSingleObject(StartSemaphore, INFINITE);

        uint8_t proceed = (bTerminated == 0);
        if (proceed)
        {
            EnterCriticalSection((CRITICAL_SECTION*)&QueueLock);

            uint32_t index = static_cast<uint32_t>(zero);
            BSWin32TaskletData** slot = pQueueHead;
            BSWin32TaskletData* node;
            for (; index < 0x40; ++index, ++slot)
            {
                node = *slot;
                if (node)
                {
                    *slot = node->m20;
                    group = node->m10;
                    break;
                }
            }

            LeaveCriticalSection((CRITICAL_SECTION*)&QueueLock);

            if (node && group && proceed)
            {
                if (group->flag42 == zero)
                {
                    if (node->m18 == zero || node->unk08())
                    {
                        node->m18 = zero;
                        node->unk10();
                    }
                }

                if (node->m08 == zero || group->flag42 != zero)
                {
                    node->unk18();
                    node->m10 = 0;
                    _mm_mfence();
                    _InterlockedExchange((long*)&node->m1c, (long)zero);
                    EnterCriticalSection((CRITICAL_SECTION*)&group->lock);
                    ++group->count4c;
                    uint32_t count = group->count4c;
                    bool signal = (group->flag41 == zero && count == group->limit48);
                    LeaveCriticalSection((CRITICAL_SECTION*)&group->lock);
                    if (signal)
                        ReleaseSemaphore(group->semaphore, 1, 0);
                }
                else
                {
                    QueueTaskData(*node);
                }
            }
        }

        Sleep(1);
        if (bTerminated == zero)
            continue;
        break;
    }
}
}   // namespace f4m_141b6c1d0

// @f4 0x141b6c350
namespace f4m_141b6c350 {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);

struct Manager_141b6c350 {
    char unk00[0x2c];
    unsigned int count;   // 2c
    void* threads[1];     // 30
};

// src: Windows import (ResumeThread); resumes every worker thread. Name unknown.
void FUN_141b6c350(Manager_141b6c350* manager)
{
    for (unsigned int i = 0; i < manager->count; ++i) {
        ResumeThread(manager->threads[i]);
    }
}
}   // namespace f4m_141b6c350

// @f4 0x141b6c390
namespace f4m_141b6c390 {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long);

struct ThreadStarter_141b6c390 {
    char pad0[0x10];
    void* startEvent;           // 0x10
    volatile long pending;      // 0x18
    char pad1[0x2c - 0x1c];
    uint32_t count;             // 0x2c
    void* threads[1];           // 0x30
};

void FUN_141b6c390(ThreadStarter_141b6c390* self)
{
    if (WaitForSingleObject(self->startEvent, 0xffffffff) == 0)
        _InterlockedDecrement(&self->pending);
    for (uint32_t i = 0; i < self->count; ++i)
        ResumeThread(self->threads[i]);
    ExitThread(0);
}
}   // namespace f4m_141b6c390

// @f4 0x141b6c3f0
namespace f4m_141b6c3f0 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

void FUN_141b6c960(void* worker);
void FUN_141b6c1d0(void* worker);
void FUN_141b6c9b0(void* worker);

// src: Windows import (ExitThread); the worker thread body: start, run, finish, then exit with 0. Name unknown.
void FUN_141b6c3f0(void* worker)
{
    FUN_141b6c960(worker);
    FUN_141b6c1d0(worker);
    FUN_141b6c9b0(worker);
    ExitThread(0);
}
}   // namespace f4m_141b6c3f0

// @f4 0x141b6c420
namespace f4m_141b6c420 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* lpSemaphoreAttributes, long lInitialCount,
                                                                long lMaximumCount, const char* lpName);

class BSSemaphoreBase
{
public:
    explicit BSSemaphoreBase(void* pHandle) : m_pHandle(pHandle)
    {
    }

    void* m_pHandle;                                        // +0x00
};

class BSCountedSemaphore : public BSSemaphoreBase
{
public:
    BSCountedSemaphore(int aiCount, int aiMaxCount);

    volatile int iCount;                                    // +0x08
    int iMaxCount;                                          // +0x0C
};

// src: PC_PDB_2019 0x141b6c420
BSCountedSemaphore::BSCountedSemaphore(int aiCount, int aiMaxCount)
    : BSSemaphoreBase(CreateSemaphoreA(0, aiCount, aiMaxCount, 0))
    , iCount(aiCount)
    , iMaxCount(aiMaxCount)
{
}
}   // namespace f4m_141b6c420

// @f4 0x141b6c460
namespace f4m_141b6c460 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, long, long, const char*);

class BSTaskletManager {
public:
    void* vtable;
    bool bAvailable;
    bool bSignaled;
    uint8_t pada[0x6];
    void* InstanceSema;
    int32_t unk_18;
    int32_t unk_1c;
};

extern unsigned char DAT_142e132f8[];

BSTaskletManager* FUN_141b6c460(BSTaskletManager* apThis)
{
    apThis->vtable = DAT_142e132f8;
    apThis->bAvailable = false;
    apThis->bSignaled = false;
    void* sema = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    apThis->unk_1c = 1;
    apThis->InstanceSema = sema;
    (&apThis->unk_18)[0] = 0;
    return apThis;
}
}   // namespace f4m_141b6c460

// @f4 0x141b6c4c0
namespace f4m_141b6c4c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSTaskletManager;

void FUN_141b6c730(BSTaskletManager* object);  // BSTaskletManager's destructor

// src: RTTI (slot 0 of BSTaskletManager's vtable, .?AVBSTaskletManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletManager* object, unsigned int flags)
{
    FUN_141b6c730(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6c4c0

// @f4 0x141b6c520
namespace f4m_141b6c520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x78];
    unsigned char m80; // +0x80
    uint8_t pad81[0x427];
    void* m4a8; // +0x4a8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13358[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b6c730(void*);

void* FUN_141b6c520(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13358;
    CloseHandle(apArg1->m4a8);
    DeleteCriticalSection(&apArg1->m80);
    FUN_141b6c730(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b6c520

// @f4 0x141b6c5d0
namespace f4m_141b6c5d0 {
// src: FNV BSConsoleFileCache CompleteTask; target semaphore signaling after lock release.
struct Completion{void* field0;void* field8;HANDLE semaphore;CRITICAL_SECTION lock;unsigned char field40;bool pending;unsigned short field42;unsigned field44;unsigned count,completed;void FUN_141b6c5d0();};
void Completion::FUN_141b6c5d0(){EnterCriticalSection(&lock);++completed;bool done=!pending && completed==count;LeaveCriticalSection(&lock);if(done)ReleaseSemaphore(semaphore,1,0);}
}   // namespace f4m_141b6c5d0

// @f4 0x141b6c640
namespace f4m_141b6c640 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Semaphore_141b6c640 {
    void* handle;             // 00
    volatile long count;      // 08
};

// src: Windows import (WaitForSingleObject, INFINITE); takes one unit of the semaphore and counts it. Name unknown.
void FUN_141b6c640(Semaphore_141b6c640* semaphore)
{
    if (WaitForSingleObject(semaphore->handle, 0xffffffff) == 0) {
        _InterlockedDecrement(&semaphore->count);
    }
}
}   // namespace f4m_141b6c640

// @f4 0x141b6c670
namespace f4m_141b6c670 {
// src: PDB 1.10.155
struct BSSemaphoreBase
{
    void *hSemaphore;
};

// src: PDB 1.10.155
struct BSCountedSemaphore : BSSemaphoreBase
{
    volatile int iCount;
    int iMaxCount;
};

// src: PDB 1.10.155
class BSTaskletManager
{
public:
    void *__vftable;
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;

    static BSTaskletManager &QInstance();
};

// src: PDB 1.10.155
class BSTaskletManagerCallback
{
public:
    enum Phase
    {
        TMCB_STARTUP = 0,
        TMCB_EXIT = 1
    };

    BSTaskletManagerCallback(Phase aePhase);

    void *__vftable;
};

extern const void *const DAT_142e133b0[];   // the class vftable
extern unsigned char DAT_140000000[];       // the image base the callback arrays are addressed from
extern int DAT_145c05ed0;                   // src: PDB 1.10.155 BSTaskletManager::siNumStartup
extern int DAT_145c05ed4;                   // src: PDB 1.10.155 BSTaskletManager::siNumExit

// src: PC_PDB_2019 0x141b6c670
BSTaskletManagerCallback::BSTaskletManagerCallback(Phase aePhase)
{
    __vftable = (void *)DAT_142e133b0;

    if (aePhase != TMCB_STARTUP)
    {
        BSCountedSemaphore &rSema = BSTaskletManager::QInstance().InstanceSema;

        if (rSema.iCount == 0)
        {
            if (DAT_145c05ed4 < 16)
                *(BSTaskletManagerCallback **)(DAT_140000000 + 0x5c05f60 + DAT_145c05ed4++ * 8) = this;
        }
    }
    else
    {
        BSCountedSemaphore &rSema = BSTaskletManager::QInstance().InstanceSema;

        if (rSema.iCount == 0)
        {
            if (DAT_145c05ed0 < 16)
                *(BSTaskletManagerCallback **)(DAT_140000000 + 0x5c05ee0 + DAT_145c05ed0++ * 8) = this;
        }
    }
}
}   // namespace f4m_141b6c670

// @f4 0x141b6c730
namespace f4m_141b6c730 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle); // src: kernel32 import

extern void* DAT_142e132f8[]; // ??_7BSTaskletManager@@6B@

// src: RTTI
class BSTaskletManager
{
public:
    void FUN_141b6c730(); // destructor

    void**   vtable; // 0x00
    uint64_t unk08;
    void*    event;  // 0x10
};

void BSTaskletManager::FUN_141b6c730()
{
    vtable = DAT_142e132f8;
    CloseHandle(event);
}
}   // namespace f4m_141b6c730

// @f4 0x141b6c750
namespace f4m_141b6c750 {
struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020(void** value);
};

struct Object : ObjectBase
{
    uint8_t unknown008;
};

bool FUN_141b6c750(Object* object, void** result)
{
    if (object->unknown008 != 0)
    {
        void* value;
        bool success = object->unknown020(&value);
        *result = value;
        return success;
    }
    *result = NULL;
    return false;
}
}   // namespace f4m_141b6c750

// @f4 0x141b6c800
namespace f4m_141b6c800 {
class DispatchInterface141b6c800_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141b6c800_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141b6c800_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_141b6c800(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value181 == 0)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(value181);
        reinterpret_cast<DispatchInterface141b6c800_24*>(value181)->Invoke();
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value391 == 0)) {
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value391 + 0x8);
            if (!(value471 != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value391);
                reinterpret_cast<DispatchInterface141b6c800_3c*>(value391)->Invoke(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg3))));
            }
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface141b6c800_48*>(arg1)->Invoke(value661);
        *reinterpret_cast<uint64_t*>(arg2) = 0;
    }
}
}   // namespace f4m_141b6c800

// @f4 0x141b6c870
namespace f4m_141b6c870 {
class BSTaskletManagerCallback;

struct BSCountedSemaphore
{
    void* semaphore;
    // SignalInstanceAvailable updates this shared count with an interlocked increment.
    volatile long count;
    int maximumCount;
    long GetCount() const { return count; }
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    static BSTaskletManager& QInstance();
    static bool RegisterOnStartupCallback(BSTaskletManagerCallback* apCallback);

private:
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;
};

extern int DAT_145c05ed0;
extern BSTaskletManagerCallback* DAT_145c05ee0[16];

// src: PC_PDB_2019 0x141b6c870
bool BSTaskletManager::RegisterOnStartupCallback(BSTaskletManagerCallback* apCallback)
{
    if (QInstance().InstanceSema.GetCount() == 0 && DAT_145c05ed0 < 16)
    {
        DAT_145c05ee0[DAT_145c05ed0++] = apCallback;
        return true;
    }
    return false;
}
}   // namespace f4m_141b6c870

// @f4 0x141b6c8c0
namespace f4m_141b6c8c0 {
class BSTaskletManagerCallback;

struct BSCountedSemaphore
{
    void* semaphore;
    // SignalInstanceAvailable updates this shared count with an interlocked increment.
    volatile long count;
    int maximumCount;
    long GetCount() const { return count; }
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    static BSTaskletManager& QInstance();
    static bool RegisterOnExitCallback(BSTaskletManagerCallback* apCallback);

private:
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;
};

extern int DAT_145c05ed4;
extern BSTaskletManagerCallback* DAT_145c05f60[16];

// src: PC_PDB_2019 0x141b6c8c0
bool BSTaskletManager::RegisterOnExitCallback(BSTaskletManagerCallback* apCallback)
{
    if (QInstance().InstanceSema.GetCount() == 0 && DAT_145c05ed4 < 16)
    {
        DAT_145c05f60[DAT_145c05ed4++] = apCallback;
        return true;
    }
    return false;
}
}   // namespace f4m_141b6c8c0

// @f4 0x141b6c910
namespace f4m_141b6c910 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(
    void* hSemaphore, long releaseCount, long* previousCount);

// src: PDB 1.10.155
struct BSSemaphoreBase
{
    void* hSemaphore;
};

struct BSCountedSemaphore : BSSemaphoreBase
{
    volatile long iCount;
    long iMaxCount;
};

struct BSTaskletGroupData;
struct BSTaskletData;

struct BSTaskletManager;
struct BSTaskletManager_vtbl
{
    void (__fastcall* dtr_BSTaskletManager)(BSTaskletManager*);
    void (__fastcall* SetTaskletThreadPriority)(BSTaskletManager*, unsigned int, int);
    void (__fastcall* ShutdownAllTasks)(BSTaskletManager*);
    bool (__fastcall* IsTaskletThread)(BSTaskletManager*, unsigned int);
    bool (__fastcall* CreateTaskGroupData)(BSTaskletManager*, BSTaskletGroupData**);
    bool (__fastcall* OpenTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    bool (__fastcall* AttachTaskData)(BSTaskletManager*, BSTaskletGroupData*, BSTaskletData*, bool);
    bool (__fastcall* CloseTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    void (__fastcall* DestroyTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    void (__fastcall* InstanceAvailable)(BSTaskletManager*);
};

struct BSTaskletManager
{
    BSTaskletManager_vtbl* __vftable;
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;

    void SignalInstanceAvailable();
};

// BSTaskletManager::SignalInstanceAvailable  // src: PDB 1.10.155
void BSTaskletManager::SignalInstanceAvailable()
{
    if (ReleaseSemaphore(InstanceSema.hSemaphore, 1, nullptr))
        _InterlockedIncrement(&InstanceSema.iCount);
    BSTaskletManager_vtbl* vtbl = __vftable;
    bSignaled = true;
    vtbl->InstanceAvailable(this);
}
}   // namespace f4m_141b6c910

// @f4 0x141b6c950
namespace f4m_141b6c950 {
class BSTaskletManager;

void FUN_141b6c950(BSTaskletManager*)
{
}
}   // namespace f4m_141b6c950

// @f4 0x141b6c960
namespace f4m_141b6c960 {
// Calls virtual slot 1 on each non-null entry of a global table
struct FUN_141b6c960_Entry {
    virtual void Slot0();
    virtual void Slot1();
};

extern int DAT_145c05ed0;
extern FUN_141b6c960_Entry* DAT_145c05ee0[];

void FUN_141b6c960() {
    for (int i = 0; i < DAT_145c05ed0; ++i) {
        FUN_141b6c960_Entry* e = DAT_145c05ee0[i];
        if (e) {
            e->Slot1();
        }
    }
}
}   // namespace f4m_141b6c960

// @f4 0x141b6c9b0
namespace f4m_141b6c9b0 {
extern "C" int DAT_145c05ed4;
extern "C" void* DAT_145c05f60;

struct Cls_141b6c9b0 {
    virtual void vfunc0();
    virtual void vfunc8();
};

extern "C" void FUN_141b6c9b0()
{
    int count = DAT_145c05ed4;
    int i = 0;
    if (count > 0) {
        void** slot = &DAT_145c05f60;
        do {
            Cls_141b6c9b0* obj = static_cast<Cls_141b6c9b0*>(*slot);
            if (obj != nullptr) {
                obj->vfunc8();
                count = DAT_145c05ed4;
            }
            ++i;
            ++slot;
        } while (i < count);
    }
}
}   // namespace f4m_141b6c9b0

// @f4 0x141b6ca00
namespace f4m_141b6ca00 {
class BSTaskletManager;

void FUN_141b6ca00(BSTaskletManager*)
{
}
}   // namespace f4m_141b6ca00

// @f4 0x141b6ca10
namespace f4m_141b6ca10 {
// The destructor of BSTaskletGroupData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData();
};

BSTaskletGroupData::~BSTaskletGroupData()
{
}
}   // namespace f4m_141b6ca10

// @f4 0x141b6ca30
namespace f4m_141b6ca30 {
class BSTaskletGroupData;

void FUN_141b6ca30(BSTaskletGroupData*)
{
}
}   // namespace f4m_141b6ca30

// @f4 0x141b6ca40
namespace f4m_141b6ca40 {
// src: RTTI
class BSTasklet
{
public:
    BSTasklet() {}
    virtual ~BSTasklet();

    void FUN_141b6ca40();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSTasklet::FUN_141b6ca40()
{
    this->BSTasklet::BSTasklet();
}
}   // namespace f4m_141b6ca40

// @f4 0x141b6ca60
namespace f4m_141b6ca60 {
// src: RTTI
class BSTaskletData
{
public:
    BSTaskletData() {}
    virtual ~BSTaskletData();

    void FUN_141b6ca60();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSTaskletData::FUN_141b6ca60()
{
    this->BSTaskletData::BSTaskletData();
}
}   // namespace f4m_141b6ca60

// @f4 0x141b6ca80
namespace f4m_141b6ca80 {
class BSTaskletData;

bool FUN_141b6ca80(const BSTaskletData*)
{
    return true;
}
}   // namespace f4m_141b6ca80

// @f4 0x141b6ca90
namespace f4m_141b6ca90 {
class BSTaskletData;

void FUN_141b6ca90(BSTaskletData*)
{
}
}   // namespace f4m_141b6ca90

// @f4 0x141b6caa0
namespace f4m_141b6caa0 {
class BSTaskletData;

// src: RTTI (slot 3 of BSTaskletData's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141b6caa0(BSTaskletData* object)
{
}
}   // namespace f4m_141b6caa0

// @f4 0x141b6cab0
namespace f4m_141b6cab0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTasklet@@)
class BSTasklet {
public:
    virtual ~BSTasklet() {}
};

// src: RTTI (slot 0 of BSTasklet's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTasklet* object, unsigned int flags)
{
    object->BSTasklet::~BSTasklet();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cab0

// @f4 0x141b6cb00
namespace f4m_141b6cb00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletData@@)
class BSTaskletData {
public:
    virtual ~BSTaskletData() {}
};

// src: RTTI (slot 0 of BSTaskletData's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletData* object, unsigned int flags)
{
    object->BSTaskletData::~BSTaskletData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cb00

// @f4 0x141b6cb50
namespace f4m_141b6cb50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletGroupData@@)
class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData() {}
};

// src: RTTI (slot 0 of BSTaskletGroupData's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletGroupData* object, unsigned int flags)
{
    object->BSTaskletGroupData::~BSTaskletGroupData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cb50

// @f4 0x141b6cba0
namespace f4m_141b6cba0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletManagerCallback@@)
class BSTaskletManagerCallback {
public:
    virtual ~BSTaskletManagerCallback() {}
};

// src: RTTI (slot 0 of BSTaskletManagerCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletManagerCallback* object, unsigned int flags)
{
    object->BSTaskletManagerCallback::~BSTaskletManagerCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6cba0

// @f4 0x141b6cc70
namespace f4m_141b6cc70 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

struct Semaphore_141b6cc70 {
    void* handle;             // 00
    volatile long count;      // 08
};

// src: Windows import (ReleaseSemaphore); releases one unit of the semaphore and counts it. Name unknown.
void FUN_141b6cc70(Semaphore_141b6cc70* semaphore)
{
    if (ReleaseSemaphore(semaphore->handle, 1, 0)) {
        _InterlockedIncrement(&semaphore->count);
    }
}
}   // namespace f4m_141b6cc70

// @f4 0x141b6ccc0
namespace f4m_141b6ccc0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
    const char* name);

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// The tasklets of one group, and their semaphore.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSWin32TaskletGroupData {
public:
    BSWin32TaskletGroupData();

    virtual ~BSWin32TaskletGroupData();
    bool enabled;
    void* semaphore;
    BSCriticalSection section;
    bool running;
    bool paused;
    bool done;
    uint8_t unknown43;
    uint32_t count;
    uint32_t started;
    uint32_t finished;
};

// src: modding community (Buffout 4 PDB)
BSWin32TaskletGroupData::BSWin32TaskletGroupData() : enabled(true), semaphore(CreateSemaphoreA(0, 0, 1, 0)), running(false), paused(false), done(false), count(0), started(0), finished(0)
{
}
}   // namespace f4m_141b6ccc0

// @f4 0x141b6cd20
namespace f4m_141b6cd20 {
extern "C" void* DAT_142e13430;
extern "C" void* DAT_142e13438;
extern "C" void* DAT_142c17318;
extern "C" void* DAT_142c17508;
extern "C" void FUN_141b6ca10(void* self);

extern "C" void FUN_141b6cd20(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t flag = p[8];
    *reinterpret_cast<void**>(p) = &DAT_142e13430;
    if (flag == 0) {
        reinterpret_cast<void(*)(void*, void*)>(DAT_142e13438)(p, nullptr);
    }
    reinterpret_cast<void(*)(void*)>(DAT_142c17318)(p + 0x18);
    reinterpret_cast<void(*)(void*)>(DAT_142c17508)(*reinterpret_cast<void**>(p + 0x10));
    FUN_141b6ca10(self);
}
}   // namespace f4m_141b6cd20

// @f4 0x141b6cd70
namespace f4m_141b6cd70 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

class BSWin32TaskletManager;

// src: RTTI (.?AVBSWin32TaskletGroupData@@); fields from this function
struct BSWin32TaskletGroupDataView {
    uint8_t unk00[8];
    bool finished;           // 08
    uint8_t unk09[7];
    void* doneEvent;         // 10
    uint8_t unk18[0x28];
    bool running;            // 40
    uint8_t unk41[7];
    uint32_t submitted;      // 48
    uint32_t completed;      // 4C
};

BSWin32TaskletManager* FUN_141b6bd70();                                                       // the tasklet manager
void FUN_141b6bd80(BSWin32TaskletManager* manager, BSWin32TaskletGroupDataView* group, void* x);  // runs one queued tasklet

// src: RTTI (slot 1 of BSWin32TaskletGroupData's vtable); the function's name is not known. Waits for the group's
// tasklets (helping to run them, or blocking on the done event), then marks the group finished and idle.
void FUN_141b6cd70(BSWin32TaskletGroupDataView* group, bool help)
{
    if (group->completed != group->submitted) {
        if (help) {
            do {
                FUN_141b6bd80(FUN_141b6bd70(), group, 0);
            } while (group->completed != group->submitted);
        } else {
            WaitForSingleObject(group->doneEvent, 0xFFFFFFFF);
        }
    }
    group->finished = true;
    group->running = false;
}
}   // namespace f4m_141b6cd70

// @f4 0x141b6cde0
namespace f4m_141b6cde0 {
extern "C" void* FUN_141b158f0();
extern "C" void* FUN_141b6bd70();
extern "C" void FUN_141b6bd80(void* a, void* b, uint32_t c);
extern "C" float DAT_143845850;

struct Cls_141b6cde0 {
    uint8_t unk00[0x48];
    uint32_t unk48;
    uint32_t unk4c;
};

extern "C" void FUN_141b6cde0(Cls_141b6cde0* self, float arg)
{
    uint32_t eax = self->unk48;
    if (self->unk4c == eax) {
        return;
    }
    void* rdi = FUN_141b158f0();
    float f = DAT_143845850 * arg;
    int64_t rsi = static_cast<int64_t>(f);
    uint32_t edx = self->unk48;
    while (self->unk4c != edx) {
        void* rax = FUN_141b158f0();
        int64_t diff = static_cast<int64_t>(reinterpret_cast<uint8_t*>(rax) - reinterpret_cast<uint8_t*>(rdi));
        if (diff > rsi) {
            break;
        }
        void* r = FUN_141b6bd70();
        FUN_141b6bd80(r, self, 0);
        edx = self->unk48;
    }
}
}   // namespace f4m_141b6cde0

// @f4 0x141b6ceb0
namespace f4m_141b6ceb0 {
struct Object2_141b6ceb0;

extern "C" uint8_t DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void* DAT_142e13430[];
extern "C" void (*DAT_142e13438)(Object2_141b6ceb0*, int);
extern "C" void (*DAT_142c17318)(CRITICAL_SECTION*);
extern "C" BOOL (*DAT_142c17508)(HANDLE);

extern "C" void FUN_141b0f450(void* allocator, int* lockState);
extern "C" void FUN_141b0f2e0(void* allocator, void* block, bool aligned);
extern "C" void FUN_141b6ca10(void* object);

struct Object2_141b6ceb0
{
    void* vftable;                     
    uint8_t flag;                      
    uint8_t unk09;                     
    uint16_t unk0a;                    
    uint32_t unk0c;                    
    HANDLE handle;                     
    CRITICAL_SECTION criticalSection;  
};

Object2_141b6ceb0* FUN_141b6ceb0(Object2_141b6ceb0* object, int flags)
{
    const bool initialized = object->flag != 0;
    object->vftable = DAT_142e13430;

    if (!initialized)
        DAT_142e13438(object, 0);

    DAT_142c17318(&object->criticalSection);
    DAT_142c17508(object->handle);
    FUN_141b6ca10(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_141b6ceb0

// @f4 0x141b6cf40
namespace f4m_141b6cf40 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct Tasklet_141b6cf40 {
    char unk00[0x18];
    char section[0x28];  // 18
    char unk40;          // 40
    bool flagA;          // 41
    bool flagB;          // 42
};

// src: Windows import (Enter/LeaveCriticalSection); under the lock, clears the first flag and sets the second. Name unknown.
void FUN_141b6cf40(Tasklet_141b6cf40* tasklet)
{
    EnterCriticalSection(tasklet->section);
    tasklet->flagA = false;
    tasklet->flagB = true;
    LeaveCriticalSection(tasklet->section);
}
}   // namespace f4m_141b6cf40

// @f4 0x141b6cfb0
namespace f4m_141b6cfb0 {
struct Object;
struct EntryBase;
struct Spill;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Spill
{
    volatile uint32_t m_value;
};

struct EntryBase
{
    int m0;
    int m4;
    int m8;
    volatile int mc;
    void* m10;
};

EntryBase* FUN_141b6cfb0(EntryBase* apThis, Object* arID)
{
    Spill auiInitialCtrl;
    int value = arID->m0;
    auiInitialCtrl.m_value = 1;
    apThis->m0 = value;
    apThis->m4 = arID->m4;
    apThis->m8 = arID->m8;
    apThis->mc = auiInitialCtrl.m_value;
    (void)apThis->mc;
    apThis->m10 = 0;
    return apThis;
}
}   // namespace f4m_141b6cfb0

// @f4 0x141b6cff0
namespace f4m_141b6cff0 {
struct AtomicValue_141b6cff0 {
    volatile uint32_t value;

    AtomicValue_141b6cff0(uint32_t v) : value(v) {}

    uint32_t operator=(const AtomicValue_141b6cff0& other)
    {
        value = other.value;
        return value;
    }
};

struct Record_141b6cff0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    AtomicValue_141b6cff0 index;
    uint64_t data;
};

Record_141b6cff0* FUN_141b6cff0(Record_141b6cff0* dest, const Record_141b6cff0* src, uint32_t index)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->index = AtomicValue_141b6cff0(index + 1);
    dest->data = 0;
    return dest;
}
}   // namespace f4m_141b6cff0
