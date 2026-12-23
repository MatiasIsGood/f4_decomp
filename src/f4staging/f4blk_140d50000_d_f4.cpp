// src/f4staging/f4blk_140d50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140d5d000
namespace f4m_140d5d000 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    union {
        bool b;
        uint32_t u;
        void* p;
    } arg0;                  // +0x08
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
    void QueueTask_140d5d000(bool a_arg);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3e with its argument; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueTask_140d5d000(bool a_arg)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3e;
    task.arg0.b = a_arg;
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
}   // namespace f4m_140d5d000

// @f4 0x140d5d250
namespace f4m_140d5d250 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d250_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct RefObject_140d5d250_2 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d250_1* arg1;   // +0x08
    RefObject_140d5d250_2* arg2;   // +0x10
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
    void FUN_140d5d250(RefObject_140d5d250_1* a_arg1, RefObject_140d5d250_2* a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x42 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5d250(RefObject_140d5d250_1* a_arg1, RefObject_140d5d250_2* a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x42;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (a_arg2) {
        _InterlockedIncrement(&a_arg2->refCount);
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
}   // namespace f4m_140d5d250

// @f4 0x140d5d330
namespace f4m_140d5d330 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d330_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d330_1* arg1;   // +0x08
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
    void FUN_140d5d330(RefObject_140d5d330_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x43 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5d330(RefObject_140d5d330_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x43;
    task.arg1 = a_arg1;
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
}   // namespace f4m_140d5d330

// @f4 0x140d5d3f0
namespace f4m_140d5d3f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    bool arg1;   // +0x08
    uint8_t rest[0x77];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5d3f0(bool a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x45 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5d3f0(bool a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x45;
    task.arg1 = a_arg1;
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
}   // namespace f4m_140d5d3f0

// @f4 0x140d5d570
namespace f4m_140d5d570 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d570_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d570_1* arg1;   // +0x08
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
    void FUN_140d5d570(RefObject_140d5d570_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x49 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5d570(RefObject_140d5d570_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x49;
    task.arg1 = a_arg1;
    _InterlockedIncrement(&a_arg1->refCount);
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
}   // namespace f4m_140d5d570

// @f4 0x140d5d630
namespace f4m_140d5d630 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d630_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d630_1* arg1;   // +0x08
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
    void FUN_140d5d630(RefObject_140d5d630_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x4e with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5d630(RefObject_140d5d630_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4e;
    task.arg1 = a_arg1;
    _InterlockedIncrement(&a_arg1->refCount);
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
}   // namespace f4m_140d5d630

// @f4 0x140d5d960
namespace f4m_140d5d960 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    void* object;        // +0x08
    bool flag;           // +0x10
    uint8_t pad11[7];
    uint32_t handle;     // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void FUN_140d5d960(TESObjectREFR* a_ref, void* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x50 with the object, the flag and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5d960(TESObjectREFR* a_ref, void* a_object, bool a_flag)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x50;
    task.object = a_object;
    task.flag = a_flag;
    task.handle = a_ref->GetHandle().handle.handle;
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
}   // namespace f4m_140d5d960

// @f4 0x140d5dcf0
namespace f4m_140d5dcf0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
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
    void FUN_140d5dcf0(const uint32_t& a_arg1, const uint32_t& a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x53 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5dcf0(const uint32_t& a_arg1, const uint32_t& a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x53;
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
}   // namespace f4m_140d5dcf0

// @f4 0x140d5ddc0
namespace f4m_140d5ddc0 {
class HandleManager;
class Actor;
class Projectile;
class BGSAttackData;
class TESObjectWEAP;
class TBO_InstanceData;
class SpellItem;
class VATSCommand;
class TESAmmo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (slots 01 to b5 of the primary virtual table are not used here; each carries its
// slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c();
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5();
    // src: reasoned name (slot b6: the reference itself when it is a projectile, else null; Projectile and the
    // projectile classes derived from it return this, while TESObjectREFR, Actor, Explosion and Hazard return null)
    virtual Projectile* AsProjectile();
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
// Q14: the handle is taken by value, so the lookup reads a copy of it on the stack; taken by const reference, the
// address of the handle inside the caller's object goes to the lookup and the stack copy is missing.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spref);
    return spref;
}

extern "C" char DAT_1438cc980[];            // cbuffer: the storage of the heap
extern "C" unsigned int DAT_1438cce00;      // uiinitFence: 2 once the heap is set up

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 (DamageImpactData; 0x40 bytes at the start of HitData)
// src: modding-community layout (location, normal and velocity as 16-byte vectors, then the collision object)
class __declspec(align(16)) DamageImpactData
{
public:
    float fLocationX, fLocationY, fLocationZ, fLocationW;   // 00
    float fNormalX, fNormalY, fNormalZ, fNormalW;           // 10
    float fVelocityX, fVelocityY, fVelocityZ, fVelocityW;   // 20
    void* spCollisionObject;                                // 30  NiPointer<bhkNPCollisionObject>
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
// src: modding-community layout (the object, then its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                         // 00
    TBO_InstanceData* spInstanceData;   // 08  BSTSmartPointer<TBO_InstanceData>
};

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the members with their names; enum and smart pointer members are written
// as their plain value types)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbde80
    HitData(const HitData& arHitData);

    // Hit data is allocated from the game heap.
    void* operator new(size_t aSize) { return GetHeapManager().Allocate(aSize, 0, false); }

    DamageImpactData ImpactData;                       // 00
    BSPointerHandle<Actor> hAggressor;                 // 40
    BSPointerHandle<Actor> hTarget;                    // 44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // 48
    BGSAttackData* spAttackData;                       // 50  NiPointer<BGSAttackData>
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // 58
    SpellItem* pCriticalEffect;                        // 68
    SpellItem* pHitEffect;                             // 70
    VATSCommand* spVATSCommand;                        // 78  BSTSmartPointer<VATSCommand>
    const TESAmmo* pAmmo;                              // 80
    void* pDamageTypesA;                               // 88  BSTArray of damage types and their values
    float fHealthDamage;                               // 90
    float fTotalDamage;                                // 94
    float fPhysicalDamage;                             // 98
    float fTargetedLimbDamage;                         // 9c
    float fPercentBlocked;                             // a0
    float fResistedPhysicalDamage;                     // a4
    float fResistedTypedDamage;                        // a8
    int eStagger;                                      // ac  STAGGER_MAGNITUDE
    float fSneakAttackBonus;                           // b0
    float fBonusHealthDamageMult;                      // b4
    float fPushBack;                                   // b8
    float fReflectedDamage;                            // bc
    float fCriticalDamageMult;                         // c0
    unsigned int uiFlags;                              // c4
    unsigned int EquipIndex;                           // c8  BGSEquipIndex
    unsigned int uiMaterial;                           // cc
    int eDamageLimb;                                   // d0  BGSBodyPartDefs::LIMB_ENUM
};

static_assert(sizeof(HitData) == 0xe0, "HitData is 0xe0 bytes");

// src: PC_PDB_2019 (struct BSPackedTask)
// src: reasoned layout (0x80 bytes, as the clearing of a task shows: the task type at 00, then fifteen 8-byte
// argument slots)
struct BSPackedTask
{
    // src: reasoned name (task type 0x54, the force of a weapon kill)
    enum { kWeaponKillForce = 0x54 };

    union Argument
    {
        HitData* pHitData;
        bool bValue;
    };

    uint32_t eType;             // 00
    Argument Arguments[15];     // 08
};

static_assert(sizeof(BSPackedTask) == 0x80, "BSPackedTask is 0x80 bytes");

// src: PC_PDB_2019 (BSTMessageQueue<BSPackedTask>)
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    // src: PC_PDB_2019 0x140d51cd0 (BSTCommonMessageQueue<BSPackedTask>::Push, slot 1 of the queue tables)
    virtual bool Push(const T& arMessage);
};

// src: PC_PDB_2019 (BSPackedTaskQueue, the class of the three queues of TaskQueueInterface)
// src: reasoned layout (a message queue of packed tasks)
class BSPackedTaskQueue : public BSTMessageQueue<BSPackedTask>
{
};

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

extern "C" bool DAT_1437905d8;              // when clear, every task runs at once instead of being queued
extern "C" unsigned int DAT_145ac64e8;      // id of the thread on which tasks run at once instead of being queued
extern "C" BSSpinLock DAT_145ac6528;        // ActiveQueueLock: guards the active queue

// src: PC_PDB_2019 (TaskQueueInterface; 0x18 bytes)
class TaskQueueInterface
{
public:
    void QueueWeaponKillForce(const HitData& arHitData);

    // src: PC_PDB_2019 0x140d60440
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // src: reasoned name (puts a task on the active queue; the task runs at once instead when tasks are not
    // queued, on the thread with the stored id, or when the queue does not take it)
    void QueueTask(const BSPackedTask& arTask)
    {
        bool bQueued = false;
        if (DAT_1437905d8) {
            // Q14: the thread id is read into a local inside the flag test, before the call; compared in place it
            // is read after GetCurrentThreadId returns, and read into a local ahead of the flag test the register
            // that holds it is saved in the prologue instead of around the call.
            const unsigned int uiTaskThreadID = DAT_145ac64e8;
            if (uiTaskThreadID != GetCurrentThreadId()) {
                // Hold the lock of the active queue while the task is put on it.
                BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(DAT_145ac6528);
                bQueued = pActiveQueue->Push(arTask);
            }
        }
        if (!bQueued)
            TaskUnpackFunc(arTask);
    }

    BSPackedTaskQueue* pQueue;              // 00
    BSPackedTaskQueue* pSecondaryQueue;     // 08
    BSPackedTaskQueue* pActiveQueue;        // 10
};

// src: PC_PDB_2019 0x140d5ddc0
// Queues the force of a weapon kill: the task carries a copy of the hit and whether its source is a projectile.
void TaskQueueInterface::QueueWeaponKillForce(const HitData& arHitData)
{
    // Start from a cleared task of the weapon kill force type.
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = BSPackedTask::kWeaponKillForce;
    // The task keeps its own copy of the hit.
    task.Arguments[0].pHitData = new HitData(arHitData);
    // Look up the source of the hit and note whether it is a projectile.
    // Q14: the looked-up pointer is handed by value to a second holder that owns the release; one owning holder
    // handed straight to the lookup is re-read from the stack before the release and takes other saved registers.
    BSScopedHandleRef<TESObjectREFR> spsourceRef(LookupRefByHandle(arHitData.hSourceRef));
    task.Arguments[1].bValue = spsourceRef && spsourceRef->AsProjectile();
    QueueTask(task);
}
}   // namespace f4m_140d5ddc0

// @f4 0x140d5df60
namespace f4m_140d5df60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5df60_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5df60_1* arg1;   // +0x08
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
    void FUN_140d5df60(RefObject_140d5df60_1* a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x5a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::FUN_140d5df60(RefObject_140d5df60_1* a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5a;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    _InterlockedIncrement(&a_arg1->refCount);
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
}   // namespace f4m_140d5df60
