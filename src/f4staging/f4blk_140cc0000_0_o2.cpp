// src/f4staging/f4blk_140cc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x140cc0000
namespace f4m_140cc0000 {
extern "C" void FUN_140cbf270(void* a, void* b);

// Stores the incoming pointer in a stack local, then hands the pointer and its
// address to the free-list helper at the referenced offset.  // src: reasoned from call target
void FUN_140cc0000(char* p)
{
    char* local = p;
    FUN_140cbf270(p + 0x100600, &local);
}
}   // namespace f4m_140cc0000

// @f4 0x140cc0020
namespace f4m_140cc0020 {
extern "C" void FUN_140cbf270(void* target, void** pptr);

struct _140cc0020_Inner {
    uint8_t arr[0x100600];
    uint64_t target;
};

struct _140cc0020_Obj {
    uint8_t pad00[0x100];
    _140cc0020_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140cc0020(_140cc0020_Obj* self, bool all) {
    if (all) {
        _140cc0020_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            FUN_140cbf270(&p->target, &ptr);
        }
    } else {
        _140cc0020_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_140cbf270(&p->target, &ptr);
    }
}
}   // namespace f4m_140cc0020

// @f4 0x140cc00b0
namespace f4m_140cc00b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd88;
extern SingletonSource DAT_145a6bdc0;
Singleton* FUN_140cbf610(SingletonSource* source);

// Creates the global object on first use.
void FUN_140cc00b0()
{
    if (!DAT_145a6bd88)
        DAT_145a6bd88 = FUN_140cbf610(&DAT_145a6bdc0);
}
}   // namespace f4m_140cc00b0

// @f4 0x140cc00e0
namespace f4m_140cc00e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd88;
extern SingletonSource DAT_145a6bdc0;
Singleton* FUN_140cbf610(SingletonSource* source);

// Creates the global object on first use.
void FUN_140cc00e0()
{
    if (!DAT_145a6bd88)
        DAT_145a6bd88 = FUN_140cbf610(&DAT_145a6bdc0);
}
}   // namespace f4m_140cc00e0

// @f4 0x140cc0170
namespace f4m_140cc0170 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a6bd88;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140cc0170() {
    if (DAT_145a6bd88) {
        DAT_145a6bd88->Destroy(false);
        DAT_145a6bd88 = nullptr;
    }
}
}   // namespace f4m_140cc0170

// @f4 0x140cc01a0
namespace f4m_140cc01a0 {
// JobListManager::ServingThread: the singleton object (destroyed through its virtual destructor).
class JobListManager_ServingThread {
public:
    virtual ~JobListManager_ServingThread();
};

extern JobListManager_ServingThread* g_145a6bd88;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>
struct JobListManager_ServingThreadSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void JobListManager_ServingThreadSDMBase::KillSDM()
{
    if (g_145a6bd88) {
        g_145a6bd88->~JobListManager_ServingThread();
        g_145a6bd88 = nullptr;
    }
}
}   // namespace f4m_140cc01a0

// @f4 0x140cc01d0
namespace f4m_140cc01d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_140cc01d0(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_140cc01d0

// @f4 0x140cc0490
namespace f4m_140cc0490 {
extern "C" {
extern char FUN_1437892a8;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_141c9cbe0(void* entry, void* data);
void __fastcall FUN_141c9cb60(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_1400541c0(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140cc0490 {
    volatile long v;
    explicit VolInt_140cc0490(long x) : v(x) {}
};

struct Entry_140cc0490 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140cc0490 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140cc0490 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140cc0490 {
    uint8_t pad00[0x80];
    VolInt_140cc0490 kLock;
    uint32_t pad84;
    Entry_140cc0490** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x100564];
    Queue_140cc0490 aQueues[0x20];

    void ReleaseEntry(Entry_140cc0490* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140cc0490
void EntryDBBase_140cc0490::ReleaseEntry(Entry_140cc0490* apEntry, uint32_t auiSlot) {
    VolInt_140cc0490 desired((long)0x80000000);
    VolInt_140cc0490 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_141c9cbe0(apEntry, apEntry->kData)) {
            VolInt_140cc0490 des2((long)0x70000000);
            VolInt_140cc0490 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140cc0490** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140cc0490* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140cc0490*>(&FUN_1437892a8);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140cc0490 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_141c9cb60(apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
        }
    } else {
        FUN_1400541c0(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140cc0490

// @f4 0x140cc0640
namespace f4m_140cc0640 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread_140cc0640;
void FUN_141b50500(Thread_140cc0640* thread, void* a, void* b); // signal

struct Thread_140cc0640
{
    void FUN_140cc0640(); // stop and wait

    void*  unk00;
    void*  handle;               // 0x08
    void (**onStopped)(void*);   // 0x10
};

void Thread_140cc0640::FUN_140cc0640()
{
    FUN_141b50500(this, NULL, NULL);
    WaitForSingleObjectEx(handle, 0xffffffff, 0);
    if (onStopped)
    {
        (*onStopped)(NULL);
    }
}
}   // namespace f4m_140cc0640

// @f4 0x140cc06a0
namespace f4m_140cc06a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140cc06a0()
{
}
}   // namespace f4m_140cc06a0

// @f4 0x140cc06d0
namespace f4m_140cc06d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A worker thread with start/stop events.
struct Worker_140cc06d0
{
    void FUN_140cc06d0(); // stop

    uint8_t       unk00[0x58];
    void*         stopEvent;  // 0x58
    void*         doneEvent;  // 0x60
    uint8_t       unk68[4];
    bool          stopping;   // 0x6c
    bool          unk6D;
    volatile bool running;    // 0x6e
};

void Worker_140cc06d0::FUN_140cc06d0()
{
    WaitForSingleObjectEx(doneEvent, 0xffffffff, 0);
    stopping = true;
    SetEvent(stopEvent);
    while (running)
    {
        Sleep(0);
    }
}
}   // namespace f4m_140cc06d0

// @f4 0x140cc0720
namespace f4m_140cc0720 {
typedef void* HANDLE;
typedef unsigned long DWORD;

extern "C"
{
    __declspec(dllimport) HANDLE CreateEventA(void* security, int manualReset, int initialState, const char* name);
    __declspec(dllimport) DWORD WaitForSingleObjectEx(HANDLE event, DWORD timeout, int alertable);
    __declspec(dllimport) int ResetEvent(HANDLE event);
    __declspec(dllimport) int SetEvent(HANDLE event);
    __declspec(dllimport) int CloseHandle(HANDLE handle);
}

const DWORD infiniteWait = ~0ul;

struct ThreadContext;
extern ThreadContext DAT_1461e0900;

struct EventWorker
{
    enum Command
    {
        ProcessQueued = 1,
        FlushQueued = 2
    };

    std::aligned_storage<0x58, 8>::type workerState;
    HANDLE workReady;
    HANDLE workComplete;
    Command command;
    volatile bool stopRequested;
    bool wakeRequested;
    volatile bool running;
};

void FUN_141b48680(HANDLE* threadEvent);
void FUN_141d14cb0(ThreadContext* context, void* threadState);
void FUN_140cbd190(EventWorker* worker);
void FUN_140cbfe30(EventWorker* worker);
void FUN_141b48530(DWORD timeout);

DWORD FUN_140cc0720(EventWorker* worker)
{
    HANDLE threadEvent = CreateEventA(0, 0, 0, 0);
    FUN_141b48680(&threadEvent);
    FUN_141d14cb0(&DAT_1461e0900, 0);

    worker->running = true;
    while (!worker->stopRequested)
    {
        WaitForSingleObjectEx(worker->workReady, infiniteWait, 0);
        ResetEvent(worker->workComplete);
        switch (worker->command)
        {
        case EventWorker::ProcessQueued:
            FUN_140cbd190(worker);
            break;
        case EventWorker::FlushQueued:
            FUN_140cbfe30(worker);
            break;
        }
        SetEvent(worker->workComplete);
    }
    FUN_141b48530(infiniteWait);
    worker->running = false;
    CloseHandle(threadEvent);
    return 0;
}
}   // namespace f4m_140cc0720

// @f4 0x140cc0850
namespace f4m_140cc0850 {
void FUN_141b50520(char*);
extern void* DAT_142c172a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cc0850(char* arg0, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint32_t value2 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(DAT_142c172a0)(value1, value2, 0);
    FUN_141b50520(arg0);
}
}   // namespace f4m_140cc0850

// @f4 0x140cc0890
namespace f4m_140cc0890 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b50370(char*);
extern void* DAT_142c17508;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cc0890(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value2);
        FUN_141b50370(value1);
        int value5 = DAT_1438cce00;
        if (value5 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
}
}   // namespace f4m_140cc0890

// @f4 0x140cc0970
namespace f4m_140cc0970 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b50370(char*);
extern void* DAT_142c17508;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cc0970(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (value1 != 0) {
            char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
            reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value2);
            FUN_141b50370(value1);
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
    }
}
}   // namespace f4m_140cc0970

// @f4 0x140cc0a60
namespace f4m_140cc0a60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140cc0a60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cc0a60

// @f4 0x140cc0ab0
namespace f4m_140cc0ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cc0ab0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc0ab0

// @f4 0x140cc0b00
namespace f4m_140cc0b00 {
// Thread-local state word used while the object registrations run.
extern __declspec(thread) int DAT_146a8c9c0;

extern void FUN_140d3e560(void* object);
extern void FUN_1404367a0(void* object);

extern char DAT_1437896d8[];
extern char DAT_1437896c8[];

// FUN_140cc0b00: registers two static objects with thread-local bookkeeping
// while the thread-local state word is marked busy (0x2f).
void FUN_140cc0b00()
{
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x2f;
    FUN_140d3e560(DAT_1437896d8);
    FUN_1404367a0(DAT_1437896c8);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140cc0b00

// @f4 0x140cc0b60
namespace f4m_140cc0b60 {
extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_1437896c8[];
extern unsigned char DAT_1437896d0[];
void FUN_1401f3ec0(void*);
void FUN_1404367d0(void*);
void FUN_140cc0bc0(unsigned char);

void FUN_140cc0b60()
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x2f;
    FUN_1401f3ec0(DAT_1437896d0);
    FUN_1404367d0(DAT_1437896c8);
    FUN_140cc0bc0(1);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_140cc0b60

// @f4 0x140cc0e80
namespace f4m_140cc0e80 {
struct Local18;
struct Local10;

struct Local18
{
	void* p0;
};

struct Local10
{
	void* p0;
};

extern unsigned int DAT_14378969c;
extern unsigned int DAT_1437896a0;
extern char DAT_143789698[];
void FUN_140d09c70(unsigned __int64, unsigned int);
void FUN_140ccb050(void*, void*);

void FUN_140cc0e80(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	Local18 kLocal18;
	FUN_140d09c70(auiArg0, DAT_14378969c - DAT_1437896a0);
	kLocal10.p0 = &auiArg0;
	kLocal18.p0 = &kLocal10;
	FUN_140ccb050(DAT_143789698, &kLocal18);
}
}   // namespace f4m_140cc0e80
