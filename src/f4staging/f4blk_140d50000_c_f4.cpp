// src/f4staging/f4blk_140d50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140d5c020
namespace f4m_140d5c020 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5c020 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct Ref2_140d5c020 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5c020* object;   // +0x08
    Ref2_140d5c020* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5c020(Ref1_140d5c020* a_object, Ref2_140d5c020* a_other);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x2b with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::FUN_140d5c020(Ref1_140d5c020* a_object, Ref2_140d5c020* a_other)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    if (a_other) {
        _InterlockedIncrement(&a_other->refCount);
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2b;
    task.object = a_object;
    task.other = a_other;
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
}   // namespace f4m_140d5c020

// @f4 0x140d5c100
namespace f4m_140d5c100 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class ActiveEffect {
public:
    void ClearTarget();

    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    ActiveEffect* effect;   // +0x08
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
    void FUN_140d5c100(ActiveEffect* a_effect);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Holds a new reference to the effect, clears its target and packs task 0x2d with it; queues it unless on the owning
// thread, else runs it now.
void TaskQueueInterface::FUN_140d5c100(ActiveEffect* a_effect)
{
    if (!a_effect) {
        return;
    }
    _InterlockedIncrement(&a_effect->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2d;
    task.effect = a_effect;
    a_effect->ClearTarget();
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
}   // namespace f4m_140d5c100

// @f4 0x140d5c1d0
namespace f4m_140d5c1d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5c1d0(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x55 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5c1d0(const uint32_t& a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x55;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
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
}   // namespace f4m_140d5c1d0

// @f4 0x140d5c370
namespace f4m_140d5c370 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Target_140d5c370 {
    uint8_t unk000[0x1b0];
    void* loaded;   // +0x1b0
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;           // +0x08
    uint32_t pad0c;
    Target_140d5c370* target;  // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5c370(const uint32_t& a_id, Target_140d5c370* a_target);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x71 for a loaded target; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5c370(const uint32_t& a_id, Target_140d5c370* a_target)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    if (!a_target || !a_target->loaded) {
        return;
    }
    task.type = 0x71;
    task.id = a_id;
    task.target = a_target;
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
}   // namespace f4m_140d5c370

// @f4 0x140d5c450
namespace f4m_140d5c450 {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool DAT_1437905d8;
extern unsigned long DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

class BSExtraData;
class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

struct ReadLockGuard {
    BSReadWriteLock* target;
    explicit ReadLockGuard(BSReadWriteLock* l) : target(l) { target->LockForRead(); }
    ~ReadLockGuard() { if (target) target->UnlockRead(); }
};

struct ExtraDataHolder {
    unsigned char unk0[8];
    BaseExtraList extraList;
    unsigned char unk10[0x17];
    BSReadWriteLock lock;
};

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
    unsigned char unk0[0x100];
    ExtraDataHolder* extra;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool FUN_1403f4d70(TESObjectREFR* r);

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
    unsigned int unk0C;
    float f;
    unsigned char unk14[0x6C];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueNonActorMagicCasterUpdate(TESObjectREFR* refr, float f);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5c450
void TaskQueueInterface::QueueNonActorMagicCasterUpdate(TESObjectREFR* refr, float f) {
    BSExtraData* ed;
    {
        ExtraDataHolder* eh = refr->extra;
        ReadLockGuard guard(&eh->lock);
        ed = eh->extraList.GetExtraData(0x31);
    }
    if (!ed || !FUN_1403f4d70(refr)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x73;
    task.h = refr->GetHandle();
    task.f = f;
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
}   // namespace f4m_140d5c450

// @f4 0x140d5c6e0
namespace f4m_140d5c6e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5c6e0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5c6e0* object;   // +0x08
    uint32_t value;      // +0x10
    uint32_t pad14;
    bool first;          // +0x18
    uint8_t pad19[7];
    bool second;         // +0x20
    uint8_t rest[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5c6e0(Ref_140d5c6e0* a_object, uint32_t a_value, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x32 with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5c6e0(Ref_140d5c6e0* a_object, uint32_t a_value, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x32;
    task.object = a_object;
    task.value = a_value;
    task.second = a_second;
    task.first = a_first;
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
}   // namespace f4m_140d5c6e0

// @f4 0x140d5c7d0
namespace f4m_140d5c7d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted_140d5c7d0 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

class Source_140d5c7d0 {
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
    virtual Counted_140d5c7d0* GetCounted();   // +0x208

    uint8_t unk08[0x30];
    uint32_t value;      // +0x38
    uint8_t unk3c[0xf0 - 0x3c];
    void* second;        // +0xf0
    void* first;         // +0xf8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;      // +0x08
    uint32_t pad0c;
    void* first;         // +0x10
    void* second;        // +0x18
    Counted_140d5c7d0* counted;   // +0x20
    uint8_t rest[0x58];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5c7d0(Source_140d5c7d0* a_source);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x34 from the source (with a new reference to its counted object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5c7d0(Source_140d5c7d0* a_source)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x34;
    task.value = a_source->value;
    task.first = a_source->first;
    task.second = a_source->second;
    Counted_140d5c7d0* counted = a_source->GetCounted();
    if (counted) {
        _InterlockedIncrement(&counted->refCount);
    }
    task.counted = counted;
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
}   // namespace f4m_140d5c7d0

// @f4 0x140d5c8c0
namespace f4m_140d5c8c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint64_t arg1;   // +0x08
    bool arg2;   // +0x10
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
    void FUN_140d5c8c0(uint64_t a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x35 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5c8c0(uint64_t a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x35;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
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
}   // namespace f4m_140d5c8c0

// @f4 0x140d5c990
namespace f4m_140d5c990 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t DAT_1438cce04;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = DAT_1438cce04;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5c990(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x36 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5c990(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x36;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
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
}   // namespace f4m_140d5c990

// @f4 0x140d5ca80
namespace f4m_140d5ca80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t DAT_1438cce04;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = DAT_1438cce04;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5ca80(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x37 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5ca80(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x37;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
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
}   // namespace f4m_140d5ca80

// @f4 0x140d5cc60
namespace f4m_140d5cc60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t DAT_1438cce04;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = DAT_1438cce04;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    float value;       // +0x10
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
    void FUN_140d5cc60(Hazard* a_hazard, float a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x39 with the hazard's handle and the value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5cc60(Hazard* a_hazard, float a_value)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x39;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
    task.value = a_value;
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
}   // namespace f4m_140d5cc60

// @f4 0x140d5cd70
namespace f4m_140d5cd70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t DAT_1438cce04;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = DAT_1438cce04;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5cd70(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3a with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5cd70(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3a;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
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
}   // namespace f4m_140d5cd70

// @f4 0x140d5ce60
namespace f4m_140d5ce60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5ce60_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5ce60_1* arg1;   // +0x08
    uint32_t arg2;   // +0x10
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
    void FUN_140d5ce60(RefObject_140d5ce60_1* a_arg1, uint32_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3c with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5ce60(RefObject_140d5ce60_1* a_arg1, uint32_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3c;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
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
}   // namespace f4m_140d5ce60

// @f4 0x140d5cf30
namespace f4m_140d5cf30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    bool arg2;   // +0x10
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
    void FUN_140d5cf30(uint32_t a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3d with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5cf30(uint32_t a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3d;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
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
}   // namespace f4m_140d5cf30
