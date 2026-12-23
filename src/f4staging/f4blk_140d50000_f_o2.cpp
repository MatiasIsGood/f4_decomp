// src/f4staging/f4blk_140d50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <cstdint>
#include <cstring>

// @f4 0x140d5f120
namespace f4m_140d5f120 {
struct NiRefObject { void* vtbl; long refCount; };
struct TESObjectREFR;
struct NiAVObject;
struct BSPackedTask {
    unsigned int type;
    unsigned int pad4;
    unsigned int handle;
    unsigned int pad12;
    unsigned char flag;
    unsigned char pad1[7];
    NiRefObject* node;
    unsigned char rest[0x80 - 0x20];
};
struct TaskQueue {
    virtual void v0();
    virtual bool Push(const BSPackedTask& t);
};
struct TaskQueueInterface {
    void* pad0;
    void* pad8;
    TaskQueue* queue;
    void QueueRebuildBendableSpline(TESObjectREFR* ref, bool createPhysics, NiRefObject* child);
};

extern bool FUN_1403f4070(TESObjectREFR* r);
extern unsigned int* FUN_140411410(TESObjectREFR* r, unsigned int* tmp);
extern void FUN_140d60440(BSPackedTask* t);
extern bool DAT_1437905d8;
extern unsigned int DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface::QueueRebuildBendableSpline(TESObjectREFR* ref, bool createPhysics, NiRefObject* child)
{
    if (FUN_1403f4070(ref)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x76;
        unsigned int tmp;
        task.handle = *FUN_140411410(ref, &tmp);
        task.flag = createPhysics;
        task.node = child;
        if (child) _InterlockedIncrement(&child->refCount);
        if (DAT_1437905d8) {
          unsigned int owner = DAT_145ac64e8;
          if (owner != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->Push(task);
            DAT_145ac6528.Unlock();
            if (ok) return;
          }
        }
        FUN_140d60440(&task);
    }
}
}   // namespace f4m_140d5f120

// @f4 0x140d5f230
namespace f4m_140d5f230 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace Workshop {
bool IsWorkshopItem(const TESObjectREFR& arRef);
}

// One queued task: its type, then the type's arguments.
struct BSPackedTask {
    uint32_t eType;                        // +0x00
    uint32_t pad04;
    BSPointerHandle<TESObjectREFR> hRef;   // +0x08
    uint8_t data[0x80 - 0x0c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);
};

// The lock of the active queue, and the thread that runs the queued tasks.
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac64e8;
extern bool DAT_1437905d8;

class TaskQueueInterface {
public:
    void QueueRepairWorkshopObject(TESObjectREFR& arRef);
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // Whether the caller is the thread that runs the queued tasks.
    static bool IsTaskThread() {
        const uint32_t taskThread = DAT_145ac64e8;
        return taskThread == GetCurrentThreadId();
    }

    // Queues the task on the active queue when tasks are queued and the caller is not the task thread.
    bool QueueTask(const BSPackedTask& arTask) {
        bool bQueued = false;
        if (DAT_1437905d8 && !IsTaskThread()) {
            DAT_145ac6528.Lock();
            bQueued = pActiveQueue->QueueTask(arTask);
            DAT_145ac6528.Unlock();
        }
        return bQueued;
    }

    BSPackedTaskQueue* pQueue;            // +0x00
    BSPackedTaskQueue* pSecondaryQueue;   // +0x08
    BSPackedTaskQueue* pActiveQueue;      // +0x10
};

// Repairs a workshop object on the task thread (task type 0x7d), or right away when tasks are not queued.
// src: PC_PDB_2019 0x140d5f230
void TaskQueueInterface::QueueRepairWorkshopObject(TESObjectREFR& arRef) {
    if (Workshop::IsWorkshopItem(arRef)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.eType = 0x7d;
        task.hRef = arRef.GetHandle();
        if (!QueueTask(task)) {
            TaskUnpackFunc(task);
        }
    }
}
}   // namespace f4m_140d5f230

// @f4 0x140d5f310
namespace f4m_140d5f310 {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool DAT_1437905d8;
extern unsigned long DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <typename T, typename U>
class BSPointerHandle {
public:
    U handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

namespace Workshop {
    bool IsWorkshopActi(const TESObjectREFR& r);
    bool IsWorkshopItem(const TESObjectREFR& r);
}

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h1;
    unsigned int unk0C;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h2;
    unsigned int unk14;
    bool flag;
    unsigned char unk19[0x67];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueProcessWorkshopSwitchEvent(TESObjectREFR* a1, TESObjectREFR* a2, bool flag);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5f310
void TaskQueueInterface::QueueProcessWorkshopSwitchEvent(TESObjectREFR* a1, TESObjectREFR* a2, bool flag) {
    if (!Workshop::IsWorkshopActi(*a1) || !Workshop::IsWorkshopItem(*a2)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7F;
    task.h1 = a1->GetHandle();
    task.h2 = a2->GetHandle();
    task.flag = flag;
    if (DAT_1437905d8) {
        unsigned long tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->Enqueue(task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5f310

// @f4 0x140d5f430
namespace f4m_140d5f430 {
struct TESObjectREFR;
struct BSPackedTask {
    unsigned int type;
    unsigned int pad4;
    unsigned int handleA;
    unsigned int pad12;
    unsigned int handleB;
    unsigned int pad20;
    unsigned char flagA;
    unsigned char pad25[7];
    unsigned char flagB;
    unsigned char rest[0x80 - 0x21];
};
struct TaskQueue {
    virtual void v0();
    virtual bool Push(const BSPackedTask& t);
};
struct TaskQueueInterface {
    void* pad0;
    void* pad8;
    TaskQueue* queue;
    void FUN_140d5f430(TESObjectREFR* a, TESObjectREFR* b, bool flagA, bool flagB);
};

extern bool FUN_1401f2ce0(TESObjectREFR* r);
extern bool FUN_1401f2e00(TESObjectREFR* r);
extern unsigned int* FUN_140411410(TESObjectREFR* r, unsigned int* tmp);
extern void FUN_140d60440(BSPackedTask* t);
extern bool DAT_1437905d8;
extern unsigned int DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface::FUN_140d5f430(TESObjectREFR* a, TESObjectREFR* b, bool flagA, bool flagB)
{
    if (FUN_1401f2ce0(a) && FUN_1401f2e00(b)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x80;
        unsigned int tmpA;
        unsigned int tmpB;
        task.handleA = *FUN_140411410(a, &tmpB);
        task.handleB = *FUN_140411410(b, &tmpA);
        task.flagA = flagA;
        task.flagB = flagB;
        if (DAT_1437905d8) {
          unsigned int owner = DAT_145ac64e8;
          if (owner != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->Push(task);
            DAT_145ac6528.Unlock();
            if (ok) return;
          }
        }
        FUN_140d60440(&task);
    }
}
}   // namespace f4m_140d5f430

// @f4 0x140d5f560
namespace f4m_140d5f560 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask
{
    uint32_t type;
    char pad04[0x7c];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueRefillSharedWorkshopContainer();
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// src: PC_PDB_2019 0x140d5f560
void TaskQueueInterface::QueueRefillSharedWorkshopContainer()
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x81;
    if (DAT_1437905d8)
    {
        uint32_t ownerThread = DAT_145ac64e8;
        if (ownerThread != GetCurrentThreadId())
        {
            DAT_145ac6528.Lock();
            bool handled = pActiveQueue->Process(task);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5f560

// @f4 0x140d5f620
namespace f4m_140d5f620 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        uint32_t lockCount = lock->lockCount;
        uint32_t remaining = lockCount - 1;
        if (remaining == 0) {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    BSSpinLock* lock;
};

union TaskArg140d5f620 {
    uint32_t u;
    void* p;
};

struct TaskMessage140d5f620 {
    uint32_t type;              // 00
    TaskArg140d5f620 args[15];  // 08
};

class TaskQueue140d5f620
{
public:
    virtual void Unk00() = 0;
    virtual bool Push(TaskMessage140d5f620* message) throw() = 0;
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_140d60440(TaskMessage140d5f620* message) throw();

inline bool IsMainThread()
{
    uint32_t mainThread = DAT_145ac64e8;
    return mainThread == GetCurrentThreadId();
}

class TaskPoster140d5f620
{
public:
    void QueueOrRunTask(uint32_t a, uint32_t b, uint32_t c, uint32_t d) throw();

    void* vtable;                // 00
    void* unk08;                 // 08
    TaskQueue140d5f620* queue;   // 10
};

// src: reasoned name (builds a task message and queues it from worker threads, otherwise runs it at once)
void TaskPoster140d5f620::QueueOrRunTask(uint32_t a, uint32_t b, uint32_t c, uint32_t d) throw()
{
    TaskMessage140d5f620 message;
    memset(&message, 0, sizeof(message));
    message.type = 0x77;
    message.args[0].u = a;
    message.args[1].u = b;
    message.args[2].u = c;
    message.args[3].u = d;
    if (DAT_1437905d8 && !IsMainThread()) {
        bool queued;
        {
            BSAutoLock guard(&DAT_145ac6528);
            queued = queue->Push(&message);
        }
        if (queued)
            return;
    }
    FUN_140d60440(&message);
}
}   // namespace f4m_140d5f620

// @f4 0x140d5f700
namespace f4m_140d5f700 {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool DAT_1437905d8;
extern unsigned long DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <typename T, typename U>
class BSPointerHandle {
public:
    U handle;
};

class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

struct RefInner {
    unsigned char unk0[8];
    long refCount;
};

struct Arg3Obj {
    unsigned char unk0[8];
    RefInner* inner;
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > h1;
    unsigned int unk0C;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > h2;
    unsigned int unk14;
    Arg3Obj* p1;
    void* p2;
    unsigned char unk28[0x58];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueAttackedBy(Actor* a1, Actor* a2, Arg3Obj* a3, void* a4);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5f700
void TaskQueueInterface::QueueAttackedBy(Actor* a1, Actor* a2, Arg3Obj* a3, void* a4) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x78;
    task.h1 = a1->GetActorHandle();
    task.h2 = a2->GetActorHandle();
    task.p1 = a3;
    task.p2 = a4;
    if (a3 && a3->inner) {
        _InterlockedIncrement(&a3->inner->refCount);
    }
    if (DAT_1437905d8) {
        unsigned long tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->Enqueue(task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5f700

// @f4 0x140d5fbc0
namespace f4m_140d5fbc0 {
// src: PC_PDB_2019 0x140d5fbc0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    char* payload;
    bool applyOffsets;
    uint8_t u11[0x80 - 0x11];
};
}  // namespace

extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
uint32_t FUN_141b42170(const void* bsFixedString);
void FUN_141b0f450(void* mem, uint32_t* state);
char* FUN_141b0efd0(void* mem, size_t size, uint32_t align, uint32_t zero);
const char* FUN_141b41fe0(const void* bsFixedString);
void FUN_140d60440(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueStartAnimatedCamera(const void* arPayload, bool abApplyOffsets);
};

void TaskQueueInterface::QueueStartAnimatedCamera(const void* arPayload, bool abApplyOffsets) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    size_t len = FUN_141b42170(arPayload) + 1;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    char* buf = FUN_141b0efd0(DAT_1438cc980, len, 0, 0);
    const char* src = FUN_141b41fe0(arPayload);
    char* dst = buf;
    char ch;
    do {
        ch = src[dst - buf];
        *dst++ = ch;
    } while (ch);
    task.type = 0x82;
    task.payload = buf;
    task.applyOffsets = abApplyOffsets;
    if (DAT_1437905d8) {
        uint32_t tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    FUN_140d60440(&task);
}
}   // namespace f4m_140d5fbc0

// @f4 0x140d5fcf0
namespace f4m_140d5fcf0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request_140d5fcf0
{
    uint32_t type;
    uint32_t pad04;
    uint32_t id;            // 0x08
    uint32_t pad0c;
    uint8_t flagA;          // 0x10
    char pad11[7];
    uint8_t flagB;          // 0x18
    char rest[0x80 - 0x19];
};

void FUN_140d60440(Request_140d5fcf0* request) throw();

struct Handler_140d5fcf0
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5fcf0* request);
};

struct Owner_140d5fcf0
{
    char pad00[0x10];
    Handler_140d5fcf0* handler;

    void FUN_140d5fcf0(const uint32_t* id, uint8_t flagA, uint8_t flagB);
};

void Owner_140d5fcf0::FUN_140d5fcf0(const uint32_t* id, uint8_t flagA, uint8_t flagB)
{
    Request_140d5fcf0 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x83;
    request.id = *id;
    request.flagA = flagA;
    request.flagB = flagB;
    if (DAT_1437905d8)
    {
    uint32_t owner = DAT_145ac64e8;
    if (owner != GetCurrentThreadId())
    {
        FUN_1400244d0(&DAT_145ac6528, 0);
        bool handled = handler->Handle(&request);
        uint32_t expected = DAT_145ac652c;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            DAT_145ac6528.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_145ac652c, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_145ac652c);
        }
        if (handled)
            return;
    }
    }
    FUN_140d60440(&request);
}
}   // namespace f4m_140d5fcf0

// @f4 0x140d5fdd0
namespace f4m_140d5fdd0 {
// The object that owns the receiver.  src: reasoned name
struct MessageTarget {
    uint8_t pad00[0x10];
    void* receiver; // +0x10
};

// A message handed to the engine's dispatcher: a type word, then the payload.
// src: reasoned name
struct EngineMessage {
    uint32_t type;  // +0x00
    uint32_t pad04;
    uint32_t value; // +0x08
    uint8_t pad0c[0x80 - 0x0c];
};

// Set while messages are moved to the owner thread.  src: reasoned name
extern "C" uint8_t DAT_1437905d8;

// The thread that owns the message queue.  src: reasoned name
extern "C" uint32_t DAT_145ac64e8;

// The queue's message lock.  src: reasoned name
extern "C" BSSpinLock DAT_145ac6528;

// Takes the lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);

// Processes a message on the calling thread.  src: reasoned name
extern "C" void FUN_140d60440(void* message);

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId();

typedef bool (*ReceiveFn)(void* receiver, void* message);

// Hands a message to the receiver on the owning thread, or processes it here
// when the queue is off or the caller already is the owning thread.
// src: reasoned name
void SendMessage(void* holder, uint32_t* payload)
{
    EngineMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x88;
    message.value = *payload;

    if (DAT_1437905d8 != 0) {
        uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            FUN_1400244d0(&DAT_145ac6528, 0);

            void* receiver = ((MessageTarget*)holder)->receiver;
            bool handled = ((ReceiveFn)(*(void***)receiver)[1])(receiver, &message);

            uint32_t count = DAT_145ac6528.lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                DAT_145ac6528.owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&DAT_145ac6528.lockCount,
                                            (long)remaining, (long)count);
            } else {
                _InterlockedDecrement((long*)&DAT_145ac6528.lockCount);
            }

            if (handled)
                return;
        }
    }

    FUN_140d60440(&message);
}
}   // namespace f4m_140d5fdd0

// @f4 0x140d5fe90
namespace f4m_140d5fe90 {
// The object that owns the receiver.  src: reasoned name
struct MessageTarget {
    uint8_t pad00[0x10];
    void* receiver; // +0x10
};

// A reference-counted engine object carried by a message.  src: reasoned name
struct RefObject {
    uint8_t pad00[0x28];
    volatile long refCount; // +0x28
};

// A message handed to the engine's dispatcher: a type word, then the payload.
// src: reasoned name
struct EngineMessage {
    uint32_t type;     // +0x00
    uint32_t pad04;
    RefObject* ref;    // +0x08
    uint8_t pad10[0x80 - 0x10];
};

// Set while messages are moved to the owner thread.  src: reasoned name
extern "C" uint8_t DAT_1437905d8;

// The thread that owns the message queue.  src: reasoned name
extern "C" uint32_t DAT_145ac64e8;

// The queue's message lock.  src: reasoned name
extern "C" BSSpinLock DAT_145ac6528;

// Takes the lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);

// Processes a message on the calling thread.  src: reasoned name
extern "C" void FUN_140d60440(void* message);

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId();

typedef bool (*ReceiveFn)(void* receiver, void* message);

// Hands a reference to the receiver on the owning thread, or processes it here
// when the queue is off or the caller already is the owning thread.
// src: reasoned name
void SendReference(void* holder, RefObject* ref)
{
    EngineMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x84;
    message.ref = ref;
    _InterlockedIncrement(&ref->refCount);

    if (DAT_1437905d8 != 0) {
        uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            FUN_1400244d0(&DAT_145ac6528, 0);

            void* receiver = ((MessageTarget*)holder)->receiver;
            bool handled = ((ReceiveFn)(*(void***)receiver)[1])(receiver, &message);

            uint32_t count = DAT_145ac6528.lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                DAT_145ac6528.owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&DAT_145ac6528.lockCount,
                                            (long)remaining, (long)count);
            } else {
                _InterlockedDecrement((long*)&DAT_145ac6528.lockCount);
            }

            if (handled)
                return;
        }
    }

    FUN_140d60440(&message);
}
}   // namespace f4m_140d5fe90

// @f4 0x140d5ff50
namespace f4m_140d5ff50 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request_140d5ff50
{
    uint32_t type;
    uint32_t pad04;
    uint32_t id;            // 0x08
    uint32_t pad0c;
    void* target;           // 0x10
    uint8_t flagA;          // 0x18
    char pad19[7];
    uint8_t flagB;          // 0x20
    char rest[0x80 - 0x21];
};

void FUN_140d60440(Request_140d5ff50* request) throw();

struct Handler_140d5ff50
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5ff50* request);
};

struct Owner_140d5ff50
{
    char pad00[0x10];
    Handler_140d5ff50* handler;

    void FUN_140d5ff50(const uint32_t* id, void* target, uint8_t flagA, uint8_t flagB);
};

void Owner_140d5ff50::FUN_140d5ff50(const uint32_t* id, void* target, uint8_t flagA, uint8_t flagB)
{
    Request_140d5ff50 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x85;
    request.id = *id;
    request.target = target;
    request.flagA = flagA;
    request.flagB = flagB;
    if (DAT_1437905d8)
    {
    uint32_t owner = DAT_145ac64e8;
    if (owner != GetCurrentThreadId())
    {
        FUN_1400244d0(&DAT_145ac6528, 0);
        bool handled = handler->Handle(&request);
        uint32_t expected = DAT_145ac652c;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            DAT_145ac6528.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_145ac652c, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_145ac652c);
        }
        if (handled)
            return;
    }
    }
    FUN_140d60440(&request);
}
}   // namespace f4m_140d5ff50
