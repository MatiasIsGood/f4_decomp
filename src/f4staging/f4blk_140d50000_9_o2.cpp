// src/f4staging/f4blk_140d50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <string.h>
#include "Actor.h"

// @f4 0x140d59100
namespace f4m_140d59100 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class ActiveEffect;

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    ActiveEffect* pTarget;
    uint8_t ucData[0x70];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool DAT_1437905d8;
// The id of the thread that runs the queued tasks.
extern uint32_t DAT_145ac64e8;
// Guards the active queue.
extern BSSpinLock DAT_145ac6528;

class TaskQueueInterface {
public:
    void QueueMHEInstantiateHitEffects(ActiveEffect* __restrict apTarget);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (DAT_1437905d8 && !IsCurrentThread(DAT_145ac64e8)) {
        DAT_145ac6528.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        DAT_145ac6528.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the creation of the hit effects of a magic effect.
// src: PC_PDB_2019 0x140d59100
void TaskQueueInterface::QueueMHEInstantiateHitEffects(ActiveEffect* __restrict apTarget) {
    if (apTarget) {
        BSPackedTask task;
        task.eType = 0xf;
        task.pTarget = apTarget;
        QueueTask(task);
    }
}
}   // namespace f4m_140d59100

// @f4 0x140d591d0
namespace f4m_140d591d0 {
struct Message_140d5e6d0;

struct Event_140d591d0
{
    uint32_t type;      
    uint32_t unk04;
    void* payload;      
    uint8_t unk10[0x70];
};

struct Handler_140d591d0
{
    uint64_t unk00;
    uint64_t unk08;
    void* target;       
};

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_142936d38(void* dest, int value, size_t size);
void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_140d60440(Message_140d5e6d0*);

void FUN_140d591d0(Handler_140d591d0* handler, void* payload)
{
    if (payload == 0)
        return;

    Event_140d591d0 event;
    FUN_142936d38(&event, 0, 0x80);
    event.type = 0x3b;
    event.payload = payload;

    if (DAT_1437905d8 != 0)
    {
        uint32_t threadId = DAT_145ac64e8;
        if (threadId != GetCurrentThreadId())
        {
            DAT_145ac6528.Lock(0);
            void* target = handler->target;
            bool handled = (*(bool (__fastcall**)(void*, Event_140d591d0*))(*(uint64_t*)target + 8))(target, &event);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }

    FUN_140d60440((Message_140d5e6d0*)&event);
}
}   // namespace f4m_140d591d0

// @f4 0x140d592a0
namespace f4m_140d592a0 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
// The common head of every form.
class TESForm {
public:
    virtual ~TESForm();

    uint8_t ucFormData[0x18];
};

// A placed reference: a form that is also reference counted.
class TESObjectREFR : public TESForm, public NiRefObject {};

class ActorValueInfo;

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pObject;
    float fDamage;
    uint32_t uiPad14;
    const ActorValueInfo* pResistance;
    bool bSelfDamage;
    uint8_t ucData[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool DAT_1437905d8;
// The id of the thread that runs the queued tasks.
extern uint32_t DAT_145ac64e8;
// Guards the active queue.
extern BSSpinLock DAT_145ac6528;

class TaskQueueInterface {
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apObject, float afDamage,
                                       const ActorValueInfo* apResistance, bool abSelfDamage);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (DAT_1437905d8 && !IsCurrentThread(DAT_145ac64e8)) {
        DAT_145ac6528.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        DAT_145ac6528.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the update of a destructible reference after it took damage.
// src: PC_PDB_2019 0x140d592a0
void TaskQueueInterface::QueueUpdateDestructibleObject(TESObjectREFR* __restrict apObject, float afDamage,
                                                       const ActorValueInfo* apResistance, bool abSelfDamage) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 7;
        task.pObject = apObject;
        task.fDamage = afDamage;
        task.pResistance = apResistance;
        task.bSelfDamage = abSelfDamage;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace f4m_140d592a0

// @f4 0x140d593a0
namespace f4m_140d593a0 {
extern "C" unsigned char DAT_1437905d8;
extern "C" uint32_t DAT_145ac64e8;
extern "C" uint32_t DAT_145ac6528;
extern "C" uint32_t DAT_145ac652c;
extern "C" void FUN_1400244d0(void*, uint32_t);
extern "C" void FUN_140d60440(void*);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

typedef volatile long LockCounter;

// A message block posted to a sink; the engine clears the whole 128-byte block.
struct Message {
    uint32_t kind;
    uint32_t unk04;
    void* source;
    uint8_t flag;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// Reference-counted source object; the counter lives at offset 0x28.
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refs;
};

// The sink interface: the second virtual slot handles a message.
struct MessageSink {
    virtual void unk00();
    virtual bool handle(Message* msg);
};

// The owner keeps its sink at offset 0x10.
struct MessageOwner {
    uint64_t unk00;
    uint64_t unk08;
    MessageSink* sink;
};

// Posts a message for a source object, retaining the source.  When the calling
// thread already owns the processing lock the message is dispatched directly.
extern "C" void FUN_140d593a0(MessageOwner* self, Source* source, bool flag)
{
    if (!source)
        return;

    Message msg;
    memset(&msg, 0, sizeof(msg));
    msg.kind = 0x31;
    msg.source = source;
    msg.flag = flag;
    _InterlockedIncrement(&source->refs);

    bool handled = false;
    if (DAT_1437905d8) {
        uint32_t ownerThread = DAT_145ac64e8;
        if (ownerThread != GetCurrentThreadId()) {
            FUN_1400244d0(&DAT_145ac6528, 0);
            handled = self->sink->handle(&msg);
            uint32_t count = DAT_145ac652c;
            uint32_t next = count - 1;
            if (next == 0) {
                DAT_145ac6528 = next;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<LockCounter*>(&DAT_145ac652c),
                                            static_cast<long>(next), static_cast<long>(count));
            } else {
                _InterlockedDecrement(reinterpret_cast<LockCounter*>(&DAT_145ac652c));
            }
        }
    }
    if (!handled)
        FUN_140d60440(&msg);
}
}   // namespace f4m_140d593a0

// @f4 0x140d59600
namespace f4m_140d59600 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request_140d59600
{
    uint32_t type;
    uint32_t pad04;
    uint32_t first;
    uint32_t pad0c;
    uint32_t second;
    uint32_t pad14;
    uint8_t flag;
    char rest[0x80 - 0x19];
};

void FUN_140d60440(Request_140d59600* request) throw();

struct Handler_140d59600
{
    virtual void Unk00();
    virtual bool Handle(Request_140d59600* request);
};

struct Owner_140d59600
{
    char pad00[0x10];
    Handler_140d59600* handler;

    void FUN_140d59600();
};

void Owner_140d59600::FUN_140d59600()
{
    Request_140d59600 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4b;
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
}   // namespace f4m_140d59600

// @f4 0x140d596c0
namespace f4m_140d596c0 {
// addr: 0x140d596c0
// src: PC_PDB_2019 0x140d596c0
// src: public symbol name, PC_PDB_2019 0x140d596c0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern uint32_t DAT_1438cce04;
extern unsigned char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

struct Actor_140d596c0 {
    unsigned char beforeHandle[0x28];
    uint32_t handle;
};

struct BGSEquipIndex_140d596c0 {
    uint32_t uiIndex;
};

struct ActorHandle_140d596c0 {
    uint32_t value;
    ActorHandle_140d596c0() {}
    explicit ActorHandle_140d596c0(uint32_t v) : value(v) {}
};

struct HandleManagerInterface_140d596c0 {
    // BSPointerHandleManagerInterface<Actor>::CreateHandle
    static ActorHandle_140d596c0 FUN_1400229c0(Actor_140d596c0* apObject);
};

struct BSPackedTask_140d596c0 {
    uint32_t taskType;
    uint32_t reserved0;
    uint32_t actorHandle;
    uint32_t reserved1;
    BGSEquipIndex_140d596c0 equipIndex;
    uint32_t reserved2;
    bool inCombatAttack;
    unsigned char reserved3[0x67];
};

struct BSPackedTaskQueue_140d596c0 {
    virtual void UnpackTask(BSPackedTask_140d596c0& task);
    virtual bool Push(const BSPackedTask_140d596c0& task);
};

struct TaskQueueInterface_140d596c0 {
    BSPackedTaskQueue_140d596c0* pQueue;
    BSPackedTaskQueue_140d596c0* pSecondaryQueue;
    BSPackedTaskQueue_140d596c0* pActiveQueue;

    // TaskQueueInterface::TaskUnpackFunc
    static void FUN_140d60440(const BSPackedTask_140d596c0& task);

    void FUN_140d596c0(Actor_140d596c0* apActor, BGSEquipIndex_140d596c0 aEquipIndex, bool abInCombatAttack);
};

static ActorHandle_140d596c0 GetHandle_140d596c0(Actor_140d596c0* a)
{
    if ((a->handle & 0x3ff) == 0)
        return ActorHandle_140d596c0(DAT_1438cce04);
    return HandleManagerInterface_140d596c0::FUN_1400229c0(a);
}

void TaskQueueInterface_140d596c0::FUN_140d596c0(Actor_140d596c0* apActor, BGSEquipIndex_140d596c0 aEquipIndex, bool abInCombatAttack)
{
    if (!apActor)
        return;

    BSPackedTask_140d596c0 task;
    memset(&task, 0, sizeof(task));
    task.taskType = 9;
    task.actorHandle = GetHandle_140d596c0(apActor).value;
    task.equipIndex = aEquipIndex;
    task.inCombatAttack = abInCombatAttack;

    bool pushed = false;
    if (DAT_1437905d8) {
        const uint32_t ownerThreadId = DAT_145ac64e8;
        if (ownerThreadId != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            pushed = pActiveQueue->Push(task);
            DAT_145ac6528.Unlock();
        }
    }
    if (!pushed)
        FUN_140d60440(task);
}
}   // namespace f4m_140d596c0

// @f4 0x140d598b0
namespace f4m_140d598b0 {
extern "C" unsigned char DAT_1437905d8;
extern "C" uint32_t DAT_145ac64e8;
extern "C" BSSpinLock DAT_145ac6528;
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

class BSPackedTaskQueue {
public:
    virtual void slot0();
    virtual bool Push(const struct BSPackedTask& task);
};

struct BSPackedTask {
    uint32_t type;                      // +0x00
    uint32_t unk04;                     // +0x04
    Actor* pActor;                      // +0x08
    float fLocationZ;                   // +0x10
    uint32_t unk14;                     // +0x14
    float fMagnitude;                   // +0x18
    uint32_t unk1c;                     // +0x1c
    float fLocationX;                   // +0x20
    uint32_t unk24;                     // +0x24
    float fLocationY;                   // +0x28
    char reserved[0x80 - 0x2c];         // +0x2c, total 0x80 bytes
};

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;          // +0x00
    BSPackedTaskQueue* pSecondaryQueue; // +0x08
    BSPackedTaskQueue* pActiveQueue;    // +0x10

    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueActorKnockExplosion(Actor* __restrict apActor, float afLocationZ, float afMagnitude, float afLocationX, float afLocationY);
};

// src: PC_PDB_2019 0x140d598b0
void TaskQueueInterface::QueueActorKnockExplosion(Actor* __restrict apActor, float afLocationZ, float afMagnitude, float afLocationX, float afLocationY)
{
    if (!apActor)
        return;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 10;
    task.pActor = apActor;
    task.fLocationZ = afLocationZ;
    task.fLocationX = afLocationX;
    task.fLocationY = afLocationY;
    task.fMagnitude = afMagnitude;
    _InterlockedIncrement(&apActor->m_uiRefCount);

    bool queued = false;
    if (DAT_1437905d8) {
        uint32_t ownerThread = DAT_145ac64e8;
        if (ownerThread != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            queued = pActiveQueue->Push(task);
            DAT_145ac6528.Unlock();
        }
    }
    if (!queued)
        TaskUnpackFunc(task);
}
}   // namespace f4m_140d598b0

// @f4 0x140d59c60
namespace f4m_140d59c60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request_140d59c60
{
    uint32_t type;
    uint32_t pad04;
    uint32_t first;
    uint32_t pad0c;
    uint32_t second;
    uint32_t pad14;
    uint8_t flag;
    char rest[0x80 - 0x19];
};

void FUN_140d60440(Request_140d59c60* request) throw();
uint32_t* FUN_140411410(void* object, uint32_t* out);

struct Handler_140d59c60
{
    virtual void Unk00();
    virtual bool Handle(Request_140d59c60* request);
};

struct Owner_140d59c60
{
    char pad00[0x10];
    Handler_140d59c60* handler;

    void FUN_140d59c60(void* a, void* b, uint8_t flag);
};

void Owner_140d59c60::FUN_140d59c60(void* a, void* b, uint8_t flag)
{
    Request_140d59c60 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x61;
    uint32_t tmpA;
    uint32_t tmpB;
    request.first = *FUN_140411410(a, &tmpA);
    request.second = *FUN_140411410(b, &tmpB);
    request.flag = flag;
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
}   // namespace f4m_140d59c60

// @f4 0x140d59f00
namespace f4m_140d59f00 {
struct Message_140d5e6d0;

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_140d60440(Message_140d5e6d0*);

struct Event_140d59f00 {
    uint32_t type;          
    uint32_t unk04;
    void* payload;          
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct RefTarget_140d59f00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    long refCount;          
};

struct Dispatcher_140d59f00 {
    virtual bool unk00(Event_140d59f00* event);
    virtual bool unk08(Event_140d59f00* event);
};

struct Owner_140d59f00 {
    uint64_t unk00;
    uint64_t unk08;
    Dispatcher_140d59f00* dispatcher;   
};

void FUN_140d59f00(Owner_140d59f00* owner, RefTarget_140d59f00* target)
{
    Event_140d59f00 event;
    memset(&event, 0, 0x80);
    event.type = 0xd;
    event.payload = target;
    _InterlockedIncrement(&target->refCount);

    if (DAT_1437905d8 != 0) {
        uint32_t threadId = DAT_145ac64e8;
        if (threadId != GetCurrentThreadId()) {
            DAT_145ac6528.Lock(0);
            Dispatcher_140d59f00* dispatcher = owner->dispatcher;
            bool handled = dispatcher->unk08(&event);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }
    FUN_140d60440((Message_140d5e6d0*)&event);
}
}   // namespace f4m_140d59f00

// @f4 0x140d59fc0
namespace f4m_140d59fc0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;        // ActiveQueueLock
extern uint32_t DAT_145ac652c;          // its lock count

class BSHandleRefObject
{
public:
    char pad00[0x28];
    volatile long refCount;             // 0x28
};

class TESObjectREFR : public BSHandleRefObject {};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* ref;                 // 0x08
    char rest[0x80 - 0x10];
};

class BSPackedTaskQueue
{
public:
    virtual void Dummy0();
    virtual bool Add(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueHavokInit(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

// src: PC_PDB_2019 0x140d59fc0
void TaskQueueInterface::QueueHavokInit(TESObjectREFR* apRef)
{
    if (apRef)
    {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x2c;
        task.ref = apRef;
        _InterlockedIncrement(&apRef->refCount);
        if (DAT_1437905d8)
        {
            uint32_t owner = DAT_145ac64e8;
            if (owner != GetCurrentThreadId())
            {
                DAT_145ac6528.Lock();
                bool queued = pActiveQueue->Add(task);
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
                if (queued)
                    return;
            }
        }
        TaskUnpackFunc(task);
    }
}
}   // namespace f4m_140d59fc0
