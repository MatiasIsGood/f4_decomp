// src/f4staging/f4blk_140d50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x140d5d0c0
namespace f4m_140d5d0c0 {
// Game globals and helper routines used by this function.
extern "C" unsigned char DAT_1437905d8;
extern "C" uint32_t DAT_145ac64e8;
extern "C" uint32_t DAT_145ac6528;
extern "C" uint32_t DAT_145ac652c;
extern "C" void FUN_142936d38(void*, int, size_t);
extern "C" void FUN_1400244d0(void*, uint32_t);
extern "C" void FUN_140d60440(void*);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

typedef volatile long LockCounter;

// A script message passed to the sink; the engine zeroes the whole block first.
struct ScriptMessage {
    uint32_t kind;
    uint32_t unk04;
    void* source;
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

// The sink interface: the second virtual slot handles a message.
struct MessageSink {
    virtual void unk00();
    virtual bool handle(ScriptMessage* msg);
};

// The owner keeps its sink at offset 0x10.
struct MessageOwner {
    uint64_t unk00;
    uint64_t unk08;
    MessageSink* sink;
};

// Delivers a message, dispatching it directly when the calling thread already
// owns the processing lock and through the sink otherwise.
extern "C" void FUN_140d5d0c0(MessageOwner* self, void* source)
{
    ScriptMessage msg;
    FUN_142936d38(&msg, 0, sizeof(msg));
    msg.kind = 0x3f;
    msg.source = source;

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
}   // namespace f4m_140d5d0c0

// @f4 0x140d5d180
namespace f4m_140d5d180 {
struct Message_140d5e6d0;

struct Message_140d5d180
{
    uint32_t type;        
    uint32_t unk04;
    uint32_t arg0;        
    uint32_t unk0C;
    uint32_t arg1;        
    uint32_t unk14;
    uint8_t  rest[0x80 - 0x18];  
};

struct Dispatcher_140d5d180
{
    virtual bool unk00(Message_140d5d180* msg);
    virtual bool unk08(Message_140d5d180* msg);
};

struct Owner_140d5d180
{
    uint64_t unk00;
    uint64_t unk08;
    Dispatcher_140d5d180* dispatcher;   
};

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_140d60440(Message_140d5e6d0*);

void FUN_140d5d180(Owner_140d5d180* owner, uint32_t arg0, uint32_t arg1)
{
    Message_140d5d180 msg;
    memset(&msg, 0, 0x80);
    msg.type = 0x41;
    msg.arg0 = arg0;
    msg.arg1 = arg1;

    if (DAT_1437905d8 != 0)
    {
        uint32_t ownerThread = DAT_145ac64e8;
        if (ownerThread != GetCurrentThreadId())
        {
            DAT_145ac6528.Lock(0);
            bool handled = owner->dispatcher->unk08(&msg);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }

    FUN_140d60440((Message_140d5e6d0*)&msg);
}
}   // namespace f4m_140d5d180

// @f4 0x140d5d4b0
namespace f4m_140d5d4b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class BSTempEffect
{
public:
    void* vtbl;                         // 0x00
    volatile long refCount;             // 0x08
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    BSTempEffect* effect;               // 0x08
    char rest[0x80 - 0x10];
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
    void QueueAddTempEffect(BSTempEffect* apEffect);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// src: PC_PDB_2019 0x140d5d4b0
void TaskQueueInterface::QueueAddTempEffect(BSTempEffect* apEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x48;
    task.effect = apEffect;
    _InterlockedIncrement(&apEffect->refCount);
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
}   // namespace f4m_140d5d4b0

// @f4 0x140d5d6f0
namespace f4m_140d5d6f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Counted_140d5d6f0
{
    char pad00[0x28];
    volatile long refCount;
};

struct Request_140d5d6f0
{
    uint32_t type;
    uint32_t pad04;
    Counted_140d5d6f0* first;
    void* second;
    void* third;
    char rest[0x80 - 0x20];
};

void FUN_140d60440(Request_140d5d6f0* request) throw();

struct Handler_140d5d6f0
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5d6f0* request);
};

struct Owner_140d5d6f0
{
    char pad00[0x10];
    Handler_140d5d6f0* handler;

    void FUN_140d5d6f0(Counted_140d5d6f0* a);
};

void Owner_140d5d6f0::FUN_140d5d6f0(Counted_140d5d6f0* a)
{
    Request_140d5d6f0 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4a;
    request.first = a;
    if (a)
        _InterlockedIncrement(&a->refCount);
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
}   // namespace f4m_140d5d6f0

// @f4 0x140d5d7b0
namespace f4m_140d5d7b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Counted_140d5d7b0
{
    char pad00[0x28];
    volatile long refCount;
};

struct Request_140d5d7b0
{
    uint32_t type;
    uint32_t pad04;
    Counted_140d5d7b0* first;
    void* second;
    void* third;
    char rest[0x80 - 0x20];
};

void FUN_140d60440(Request_140d5d7b0* request) throw();

struct Handler_140d5d7b0
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5d7b0* request);
};

struct Owner_140d5d7b0
{
    char pad00[0x10];
    Handler_140d5d7b0* handler;

    void FUN_140d5d7b0(Counted_140d5d7b0* a, void* b, void* c);
};

void Owner_140d5d7b0::FUN_140d5d7b0(Counted_140d5d7b0* a, void* b, void* c)
{
    Request_140d5d7b0 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4c;
    request.first = a;
    request.second = b;
    request.third = c;
    if (a)
        _InterlockedIncrement(&a->refCount);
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
}   // namespace f4m_140d5d7b0

// @f4 0x140d5d8a0
namespace f4m_140d5d8a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request_140d5d8a0
{
    uint32_t type;
    uint32_t pad04;
    uint32_t value;         // 0x08
    char rest[0x80 - 0x0c];
};

void FUN_140d60440(Request_140d5d8a0* request) throw();

struct Handler_140d5d8a0
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5d8a0* request);
};

struct Owner_140d5d8a0
{
    char pad00[0x10];
    Handler_140d5d8a0* handler;

    void FUN_140d5d8a0(uint32_t value);
};

void Owner_140d5d8a0::FUN_140d5d8a0(uint32_t value)
{
    Request_140d5d8a0 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4f;
    request.value = value;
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
}   // namespace f4m_140d5d8a0

// @f4 0x140d5da50
namespace f4m_140d5da50 {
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

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refrHandle;
    unsigned int unk0C;
    void* perk;
    int flag1;
    unsigned int unk1C;
    int flag2;
    unsigned char unk24[0x5C];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueApplyPerk(TESObjectREFR* refr, void* perk, bool flag1, bool flag2);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5da50
void TaskQueueInterface::QueueApplyPerk(TESObjectREFR* refr, void* perk, bool flag1, bool flag2) {
    if (!refr || !perk) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x57;
    task.refrHandle = refr->GetHandle();
    task.perk = perk;
    task.flag1 = flag1;
    task.flag2 = flag2;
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
}   // namespace f4m_140d5da50

// @f4 0x140d5db60
namespace f4m_140d5db60 {
struct Message_140d5e6d0;

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_140d60440(Message_140d5e6d0*);

struct RefCounted_140d5db60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    long refCount;              
};

struct Message_140d5db60 {
    uint32_t type;              
    uint32_t unk04;
    RefCounted_140d5db60* payload; 
    uint8_t unk10[0x70];
};

struct Dispatcher_140d5db60 {
    uint64_t unk00;
    uint64_t unk08;
    void* target;               
};

void FUN_140d5db60(Dispatcher_140d5db60* dispatcher, RefCounted_140d5db60* payload)
{
    Message_140d5db60 message;
    memset(&message, 0, 0x80);
    message.type = 0x51;
    message.payload = payload;
    if (payload != 0)
        _InterlockedIncrement(&payload->refCount);

    if (DAT_1437905d8 != 0) {
        uint32_t threadId = DAT_145ac64e8;
        if (threadId != GetCurrentThreadId()) {
            DAT_145ac6528.Lock(0);
            void* target = dispatcher->target;
            bool handled = (*(bool (__fastcall**)(void*, Message_140d5db60*))(*(uint64_t*)target + 8))(target, &message);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }
    FUN_140d60440((Message_140d5e6d0*)&message);
}
}   // namespace f4m_140d5db60

// @f4 0x140d5dc20
namespace f4m_140d5dc20 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request_140d5dc20
{
    uint32_t type;
    uint32_t pad04;
    uint32_t id;
    uint32_t pad0c;
    uint8_t flag;
    char rest[0x80 - 0x11];
};

void FUN_140d60440(Request_140d5dc20* request) throw();

struct Handler_140d5dc20
{
    virtual void Unk00();
    virtual bool Handle(Request_140d5dc20* request);
};

struct Owner_140d5dc20
{
    char pad00[0x10];
    Handler_140d5dc20* handler;

    void FUN_140d5dc20(const uint32_t* id, uint8_t flag);
};

void Owner_140d5dc20::FUN_140d5dc20(const uint32_t* id, uint8_t flag)
{
    Request_140d5dc20 request;
    memset(&request, 0, sizeof(request));
    request.type = 0x52;
    request.id = *id;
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
}   // namespace f4m_140d5dc20
