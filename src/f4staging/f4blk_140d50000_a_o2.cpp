// src/f4staging/f4blk_140d50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140d5a190
namespace f4m_140d5a190 {
struct Message_140d5e6d0;

struct EventTarget_140d5a190
{
    virtual void unk00();
    virtual bool unk08(void* event);
};

struct Object_140d5a190
{
    uint64_t unk00;
    uint64_t unk08;
    EventTarget_140d5a190* target;   
};

struct Event_140d5a190
{
    uint32_t type;       
    uint32_t unk04;
    void* payload;       
    uint8_t rest[0x80 - 0x10];
};

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

void FUN_142936d38(void* dest, int value, size_t count);
void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_140d60440(Message_140d5e6d0*);

void FUN_140d5a190(Object_140d5a190* source, void* payload)
{
    if (payload == 0)
        return;

    _InterlockedIncrement((long*)((uint8_t*)payload + 8));

    Event_140d5a190 event;
    FUN_142936d38(&event, 0, 0x80);
    event.type = 0x11;
    event.payload = payload;

    if (DAT_1437905d8 != 0)
    {
        uint32_t threadId = DAT_145ac64e8;
        if (threadId != GetCurrentThreadId())
        {
            DAT_145ac6528.Lock(0);
            EventTarget_140d5a190* target = source->target;
            bool handled = target->unk08(&event);
            DAT_145ac6528.Unlock();
            if (handled)
                return;
        }
    }

    FUN_140d60440((Message_140d5e6d0*)&event);
}
}   // namespace f4m_140d5a190

// @f4 0x140d5a350
namespace f4m_140d5a350 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    uint32_t uiLayer;
    uint8_t ucData[0x6c];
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
    void QueueHavokCollisionLayerChange(NiAVObject* __restrict ap3D, uint32_t auiLayer);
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

// Queues a change of the collision layer of an object's physics.
// src: PC_PDB_2019 0x140d5a350
void TaskQueueInterface::QueueHavokCollisionLayerChange(NiAVObject* __restrict ap3D, uint32_t auiLayer) {
    if (ap3D) {
        ap3D->IncRefCount();
        BSPackedTask task;
        task.eType = 0x20;
        task.p3D = ap3D;
        task.uiLayer = auiLayer;
        QueueTask(task);
    }
}
}   // namespace f4m_140d5a350

// @f4 0x140d5a430
namespace f4m_140d5a430 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class bhkNPCollisionObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    bhkNPCollisionObject* pColObj;
    uint32_t uiFilter;
    uint8_t ucData[0x6c];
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
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject* apColObj, uint32_t auiFilter);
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

// Queues a change of the collision filter of a physics object.
// src: PC_PDB_2019 0x140d5a430
void TaskQueueInterface::QueueHavokCollisionFilterChange(bhkNPCollisionObject* apColObj, uint32_t auiFilter) {
    if (apColObj) {
        apColObj->IncRefCount();
        BSPackedTask task;
        task.eType = 0x21;
        task.pColObj = apColObj;
        task.uiFilter = auiFilter;
        QueueTask(task);
    }
}
}   // namespace f4m_140d5a430

// @f4 0x140d5a510
namespace f4m_140d5a510 {
enum COL_LAYER {
    COL_LAYER_UNIDENTIFIED = 0
};

class NiAVObject {
public:
    void* vftable;
    volatile long m_uiRefCount;
};

struct BSPackedTask {
    uint32_t eType;
    uint32_t pad04;
    NiAVObject* pObject;
    COL_LAYER eLayer;
    uint32_t pad14;
    uint32_t uiGroup;
    uint64_t rest[12];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& aTask);
};

extern bool DAT_1437905d8;
extern volatile uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    static void TaskUnpackFunc(const BSPackedTask& aTask);
    void QueueHavokCollisionLayerGroupChange(NiAVObject* ap3D, COL_LAYER aeLayer, unsigned int aiGroup);
};

// src: PC_PDB_2019 0x140d5a510
void TaskQueueInterface::QueueHavokCollisionLayerGroupChange(NiAVObject* ap3D, COL_LAYER aeLayer, unsigned int aiGroup) {
    if (!ap3D) {
        return;
    }

    _InterlockedIncrement(&ap3D->m_uiRefCount);

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = 0x22;
    task.pObject = ap3D;
    task.eLayer = aeLayer;
    task.uiGroup = aiGroup;

    if (DAT_1437905d8) {
        uint32_t mainThread = DAT_145ac64e8;
        if (mainThread != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool queued = pActiveQueue->QueueTask(task);
            DAT_145ac6528.Unlock();
            if (queued) {
                return;
            }
        }
    }

    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5a510

// @f4 0x140d5a600
namespace f4m_140d5a600 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    float fScale;
    uint8_t ucData[0x6c];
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
    void QueueHavokScaleDynamicMass(NiAVObject* __restrict ap3D, float afScale);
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

// Queues a change of the dynamic mass scale of an object's physics.
// src: PC_PDB_2019 0x140d5a600
void TaskQueueInterface::QueueHavokScaleDynamicMass(NiAVObject* __restrict ap3D, float afScale) {
    if (ap3D) {
        ap3D->IncRefCount();
        BSPackedTask task;
        task.eType = 0x23;
        task.p3D = ap3D;
        task.fScale = afScale;
        QueueTask(task);
    }
}
}   // namespace f4m_140d5a600

// @f4 0x140d5a6e0
namespace f4m_140d5a6e0 {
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

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pRef;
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
    void QueueHavokMove(TESObjectREFR* apRef);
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

// Queues the update of a reference's physics after it moved.
// src: PC_PDB_2019 0x140d5a6e0
void TaskQueueInterface::QueueHavokMove(TESObjectREFR* apRef) {
    if (apRef) {
        BSPackedTask task;
        task.eType = 0x28;
        task.pRef = apRef;
        apRef->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace f4m_140d5a6e0

// @f4 0x140d5a7b0
namespace f4m_140d5a7b0 {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class TESWaterForm;
class TESFileArray;

// src: PDB 1.10.155
class NiAVObject {
public:
    const void* vtable;
    long m_uiRefCount;
};

struct LOADED_REF_DATA {
    const void* HandleList;
    NiAVObject* m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
};

enum LOADED_DATA_FLAGS {
    LOADED_DATA_HAVOK_INITED = 1
};

struct TESObjectREFRVTable {
    const void* precedingSlots[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

struct ActorValueChangedEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    unsigned char cNotifying;
};

struct OBJ_REFR {
    struct __declspec(align(16)) Point {
        float x;
        float y;
        float z;
    };

    Point Angle;
    Point Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR {
public:
    const TESObjectREFRVTable* vtable;
    const TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    unsigned char cFormType;

    const void* handleRefVTable;
    long m_uiRefCount;
    const void* activeGraphEventSinkVTable;
    const void* animationGraphEventSinkVTable;
    const void* inventoryEventSinkVTable;
    const void* animationGraphManagerVTable;
    const void* keywordFormVTable;
    const void* actorValueOwnerVTable;
    ActorValueChangedEventSource actorValueChangedEvents;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
};

struct BSPackedTask {
    union PackedTaskVariantData {
        int iData;
        void* pData;
    };

    PackedTaskVariantData pTaskDataA[16];
};

class BSPackedTaskQueue {
public:
    class MessageQueue {
    public:
        virtual ~MessageQueue();
        virtual bool Push(const BSPackedTask& task);
    };

    MessageQueue Queue;
};

class TaskQueueInterface {
public:
    enum PACKED_TASK_TYPES {
        TASK_HAVOKDETACH = 41
    };

    void QueueHavokDetach(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& task);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

// src: PC_PDB_2019 0x140d5a7b0
void TaskQueueInterface::QueueHavokDetach(TESObjectREFR* apRef)
{
    if (!apRef) {
        return;
    }

    const bool havokInitialized = apRef->pLoadedData
        ? (apRef->pLoadedData->iFlags & LOADED_DATA_HAVOK_INITED) != 0
        : false;
    if (!havokInitialized) {
        return;
    }

    NiAVObject* node = apRef->vtable->Get3D(apRef);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.pTaskDataA[0].iData = TASK_HAVOKDETACH;
    task.pTaskDataA[1].pData = apRef;
    task.pTaskDataA[2].pData = node;
    _InterlockedIncrement(&apRef->m_uiRefCount);
    if (node) {
        _InterlockedIncrement(&node->m_uiRefCount);
    }
    bool queued = false;
    if (DAT_1437905d8) {
        uint32_t owner = DAT_145ac64e8;
        if (owner != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            queued = pActiveQueue->Queue.Push(task);
            DAT_145ac6528.Unlock();
        }
    }
    if (!queued) {
        TaskUnpackFunc(task);
    }
}
}   // namespace f4m_140d5a7b0

// @f4 0x140d5a9a0
namespace f4m_140d5a9a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class TESObjectREFR {
public:
    void IncRef() {
        _InterlockedIncrement((long*)((char*)this + 0x28));
    }
};

class NiAVObject {
public:
    void IncRef() {
        _InterlockedIncrement((long*)((char*)this + 8));
    }
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    int32_t i08;
    uint32_t pad0C;
    TESObjectREFR* ref1;
    TESObjectREFR* ref2;
    NiAVObject* obj1;
    NiAVObject* obj2;
    float p1x;
    uint32_t pad34;
    float p1y;
    uint32_t pad3C;
    float p1z;
    uint32_t pad44;
    float p2x;
    uint32_t pad4C;
    float p2y;
    uint32_t pad54;
    float p2z;
    uint32_t pad5C;
    uint32_t u60;
    uint32_t pad64;
    float f68;
    uint32_t pad6C;
    bool b70;
    uint8_t pad71, pad72, pad73;
    uint32_t pad74;
    uint64_t pad78;
};

class TaskQueue {
public:
    virtual ~TaskQueue();
    virtual bool QueueTask(const BSPackedTask& task);
};

extern bool DAT_1437905d8;
extern unsigned long DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

class TaskQueueInterface {
public:
    uint64_t m00, m08;
    TaskQueue* queue;

    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueHavokConstrainObjectsAndAdd(int32_t a, TESObjectREFR* r1, TESObjectREFR* r2, NiAVObject* o1, NiAVObject* o2, const NiPoint3& p1, const NiPoint3& p2, uint32_t u, float f, bool b);
};

void TaskQueueInterface::QueueHavokConstrainObjectsAndAdd(int32_t a, TESObjectREFR* r1, TESObjectREFR* r2, NiAVObject* o1, NiAVObject* o2, const NiPoint3& p1, const NiPoint3& p2, uint32_t u, float f, bool b) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x47;
    task.i08 = a;
    task.ref1 = r1;
    task.ref2 = r2;
    task.obj1 = o1;
    task.obj2 = o2;
    task.p1x = p1.x;
    task.p1y = p1.y;
    task.p1z = p1.z;
    task.p2x = p2.x;
    task.p2y = p2.y;
    task.p2z = p2.z;
    task.u60 = u;
    task.f68 = f;
    task.b70 = b;
    if (r1) r1->IncRef();
    if (r2) r2->IncRef();
    if (o1) o1->IncRef();
    if (o2) o2->IncRef();

    if (DAT_1437905d8) {
        unsigned long tid = DAT_145ac64e8;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->QueueTask(task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5a9a0

// @f4 0x140d5ac10
namespace f4m_140d5ac10 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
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
    void QueueKillHavok(NiAVObject* ap3D);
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

// Queues the removal of an object's physics.
// src: PC_PDB_2019 0x140d5ac10
void TaskQueueInterface::QueueKillHavok(NiAVObject* ap3D) {
    BSPackedTask task;
    task.eType = 0x58;
    task.p3D = ap3D;
    if (ap3D) {
        ap3D->IncRefCount();
    }
    QueueTask(task);
}
}   // namespace f4m_140d5ac10

// @f4 0x140d5adb0
namespace f4m_140d5adb0 {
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

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pRef;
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
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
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

// Queues the attachment of a reference's enchantment visuals.
// src: PC_PDB_2019 0x140d5adb0
void TaskQueueInterface::QueueAttachEnchantmentVisuals(TESObjectREFR* apRef) {
    BSPackedTask task;
    task.eType = 0x40;
    task.pRef = apRef;
    if (apRef) {
        apRef->IncRefCount();
    }
    QueueTask(task);
}
}   // namespace f4m_140d5adb0

// @f4 0x140d5af30
namespace f4m_140d5af30 {
// An object with an atomic reference count at +0x28.  src: reasoned (lock inc at +0x28)
struct HandleRefObject28 {
    char unk00[0x28];
    volatile long refCount;
};

// An object with an atomic reference count at +8.  src: reasoned (NiRefObject layout)
struct RefObject08 {
    void* vtable;
    volatile long refCount;
};

// A 16-byte value: a key and a reference-counted object.  src: reasoned (copied as two qwords)
struct EventTarget {
    uint64_t key;
    RefObject08* object;
};

// A 128-byte queued event.  src: reasoned (memset 0x80, type 0x12)
struct QueuedEvent {
    uint32_t type;
    HandleRefObject28* source;
    EventTarget target;
    uint32_t value;
    char unk24[0x80 - 0x24];
};

// Receives events directly when the queue lock is free.  src: reasoned (vtable slot 1 takes the event)
struct EventSink {
    virtual void Unk00();
    virtual bool Handle(QueuedEvent* event);
};

// The dispatcher: a sink at +0x10.  src: reasoned
struct EventDispatcher {
    char unk00[0x10];
    EventSink* sink;
};

extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d60440(QueuedEvent* event);

// Builds an event of type 0x12 and hands it to the sink, or queues it.  src: reasoned
void FUN_140d5af30(EventDispatcher* dispatcher, HandleRefObject28* source, const EventTarget& target, uint32_t value)
{
    QueuedEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x12;
    event.source = source;
    event.target.key = target.key;
    event.target.object = target.object;
    event.value = value;
    if (source)
        _InterlockedIncrement(&source->refCount);
    if (target.object)
        _InterlockedIncrement(&target.object->refCount);

    if (DAT_1437905d8) {
        uint32_t ownerThread = DAT_145ac64e8;
        if (ownerThread != GetCurrentThreadId()) {
            FUN_1400244d0(&DAT_145ac6528, 0);
            bool handled = dispatcher->sink->Handle(&event);
            uint32_t count = DAT_145ac6528.lockCount;
            uint32_t newCount = count - 1;
            if (newCount == 0) {
                DAT_145ac6528.owningThread = newCount;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&DAT_145ac6528.lockCount, newCount, count);
            } else {
                _InterlockedDecrement((long*)&DAT_145ac6528.lockCount);
            }
            if (handled)
                return;
        }
    }
    FUN_140d60440(&event);
}
}   // namespace f4m_140d5af30
