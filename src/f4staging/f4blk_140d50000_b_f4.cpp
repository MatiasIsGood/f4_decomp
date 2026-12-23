// src/f4staging/f4blk_140d50000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140d5b420
namespace f4m_140d5b420 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct EventTarget {
    uint8_t unk000[0x28];
    volatile long refCount;
    uint8_t unk02c[0xde];
    uint8_t state;
};

struct TargetEvent {
    uint32_t type;
    uint32_t unk04;
    EventTarget* target;
    uint8_t unk10[0x70];
};

class EventHandler {
public:
    virtual void Unk00();
    virtual bool Handle(TargetEvent* event);
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_140d60440(TargetEvent* event);

struct EventDispatcher {
    void FUN_140d5b420(EventTarget* target);

    uint8_t unk00[0x10];
    EventHandler* handler;
};

// Sends a type-0x15 event for the target (handled directly when another thread owns the queue).
void EventDispatcher::FUN_140d5b420(EventTarget* target) {
    if (!target) {
        return;
    }
    TargetEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x15;
    event.target = target;
    _InterlockedIncrement(&target->refCount);
    if (target->state == 2) {
        target->state = 4;
    }
    uint32_t ownerThread;
    if (DAT_1437905d8 && (ownerThread = DAT_145ac64e8, ownerThread != GetCurrentThreadId())) {
        bool handled;
        {
            BSAutoLock guard(&DAT_145ac6528);
            handled = handler->Handle(&event);
        }
        if (handled) {
            return;
        }
    }
    FUN_140d60440(&event);
}
}   // namespace f4m_140d5b420

// @f4 0x140d5b5f0
namespace f4m_140d5b5f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class Ref_140d5b5f0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void* GetActor();   // +0x460

    uint8_t unk08[0x20];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5b5f0* object;   // +0x08
    uint32_t value;      // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5b5f0(Ref_140d5b5f0* a_object, uint32_t a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x86 for an actor reference; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5b5f0(Ref_140d5b5f0* a_object, uint32_t a_value)
{
    if (!a_object || !a_object->GetActor()) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x86;
    task.object = a_object;
    task.value = a_value;
    _InterlockedIncrement(&a_object->refCount);
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b5f0

// @f4 0x140d5b6e0
namespace f4m_140d5b6e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5b6e0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5b6e0* object;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5b6e0(Ref_140d5b6e0* a_object, bool a_first);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x17 (or 0x18) with the object; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5b6e0(Ref_140d5b6e0* a_object, bool a_first)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = a_first ? 0x17 : 0x18;
    task.object = a_object;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b6e0

// @f4 0x140d5b8a0
namespace f4m_140d5b8a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5b8a0_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5b8a0_1* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t pad11[0x7];
    bool arg3;   // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5b8a0(RefObject_140d5b8a0_1* a_arg1, bool a_arg2, bool a_arg3);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x1a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5b8a0(RefObject_140d5b8a0_1* a_arg1, bool a_arg2, bool a_arg3)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1a;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    task.arg3 = a_arg3;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b8a0

// @f4 0x140d5bbb0
namespace f4m_140d5bbb0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5bbb0(float a_value, const NiPoint3& a_point);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x24 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5bbb0(float a_value, const NiPoint3& a_point)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x24;
    task.arg1 = a_value;
    task.x = a_point.x;
    task.y = a_point.y;
    task.z = a_point.z;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5bbb0

// @f4 0x140d5bca0
namespace f4m_140d5bca0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5bca0(float a_value, const NiPoint3& a_point);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x25 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5bca0(float a_value, const NiPoint3& a_point)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x25;
    task.arg1 = a_value;
    task.x = a_point.x;
    task.y = a_point.y;
    task.z = a_point.z;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5bca0

// @f4 0x140d5bf40
namespace f4m_140d5bf40 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5bf40 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5bf40* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5bf40(Ref1_140d5bf40* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x2a with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5bf40(Ref1_140d5bf40* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2a;
    task.object = a_object;
    task.flag = a_flag;
    if (DAT_1437905d8) {
        const uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5bf40
