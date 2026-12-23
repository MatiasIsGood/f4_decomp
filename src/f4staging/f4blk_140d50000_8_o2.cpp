// src/f4staging/f4blk_140d50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <windows.h>
#include "TESObjectREFR.h"
#include <stdarg.h>
#include <cstdint>
#include <cstring>
#include <intrin.h>

// @f4 0x140d58140
namespace f4m_140d58140 {
void FUN_140d57fa0(void*, float, int);

void FUN_140d58140(void* apArg1)
{
    FUN_140d57fa0(apArg1, 2e+03f, 0x80);
}
}   // namespace f4m_140d58140

// @f4 0x140d58160
namespace f4m_140d58160 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};

extern float DAT_143845850;
extern unsigned int DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

struct BSPackedTask {
  unsigned int data[32];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual bool GetNextTask(BSPackedTask &arTask);
  char pad8[0x10];
  void *pTaskBuffer;
  char pad20[8];
  void (*pUnpackFunc)(const BSPackedTask &arTask);
};

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  void ForceFlushQueues();
};

// src: PC_PDB_2019 0x140d58160
void TaskQueueInterface::ForceFlushQueues() {
  unsigned int uiEmptyCount;
  do {
    uiEmptyCount = 0;
    __int64 iStart = BSPrecisionTimer::GetTimer();
    unsigned int uiPass = 0;
    __int64 iMaxTicks = (__int64)(DAT_143845850 * 2000.0f);
    do {
      unsigned thread = GetCurrentThreadId();
      long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&DAT_145ac6528.lockCount));
      if (DAT_145ac6528.owningThread == thread) {
        _InterlockedIncrement(count);
      } else {
        SafeSleep backoff;
        while (_InterlockedCompareExchange(count, 1, 0)) {
          backoff.Wait();
        }
        DAT_145ac6528.owningThread = thread;
        _mm_mfence();
      }
      DAT_145ac64e8 = GetCurrentThreadId();
      BSPackedTaskQueue *pFlushQueue = pActiveQueue;
      pActiveQueue = pFlushQueue == pQueue ? pSecondaryQueue : pQueue;
      DAT_145ac6528.Unlock();
      if (!pFlushQueue->pTaskBuffer) {
        if (++uiEmptyCount >= 2)
          break;
      } else {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        bool bMore = true;
        while (bMore) {
          bMore = pFlushQueue->GetNextTask(task);
          if (bMore)
            pFlushQueue->pUnpackFunc(task);
        }
        uiEmptyCount = 1;
      }
    } while (++uiPass < 128 && BSPrecisionTimer::GetTimer() - iStart <= iMaxTicks);
    DAT_145ac64e8 = 0;
  } while (uiEmptyCount < 2);
}
}   // namespace f4m_140d58160

// @f4 0x140d58300
namespace f4m_140d58300 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};

class NiColor {
public:
    float r;
    float g;
    float b;
};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiNode* pNode;
    float fRed;
    uint32_t uiPad14;
    float fGreen;
    uint32_t uiPad1c;
    float fBlue;
    uint8_t ucData[0x5c];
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
    void QueueSkyEmittanceUpdate(NiNode* __restrict apNode, NiColor* __restrict apEmitColor);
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

// Queues the update of the sky's emittance color.
// src: PC_PDB_2019 0x140d58300
void TaskQueueInterface::QueueSkyEmittanceUpdate(NiNode* __restrict apNode, NiColor* __restrict apEmitColor) {
    BSPackedTask task;
    task.eType = 2;
    task.pNode = apNode;
    task.fRed = apEmitColor->r;
    task.fGreen = apEmitColor->g;
    task.fBlue = apEmitColor->b;
    QueueTask(task);
}
}   // namespace f4m_140d58300

// @f4 0x140d583f0
namespace f4m_140d583f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct SCRIPT_PARAMETER {
  const char *paramName;
  unsigned int paramType;
  bool optional;
};

struct SCRIPT_FUNCTION {
  const char *functionName;
  const char *shortName;
  unsigned int output;
  const char *helpString;
  bool referenceFunction;
  unsigned short paramCount;
  SCRIPT_PARAMETER *parameters;
  char rest[0x50 - 0x30];
};

extern SCRIPT_FUNCTION DAT_1436f6dd0[];
extern bool DAT_1437905d8;
extern unsigned int DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

union BSPackedTaskData {
  unsigned int uiValue;
  int iValue;
  float fValue;
  void *pValue;
  TESObjectREFR *pRef;
};

struct BSPackedTask {
  BSPackedTaskData data[16];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual bool QueueTask(const BSPackedTask &arTask);
};

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  static void TaskUnpackFunc(const BSPackedTask &arTask);
  void QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...);
};

// src: PC_PDB_2019 0x140d583f0
void TaskQueueInterface::QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...) {
  BSPackedTask task;
  memset(&task, 0, sizeof(task));
  task.data[0].uiValue = 0x1b;
  task.data[1].uiValue = aeFunc;
  task.data[2].pRef = apRefObject;
  if (apRefObject)
    _InterlockedIncrement(&apRefObject->m_uiRefCount);
  va_list argList;
  va_start(argList, apRefObject);
  int iSlot = 3;
  int iCount = DAT_1436f6dd0[aeFunc - 0x1000].paramCount;
  for (int i = 0; i < iCount; ++i) {
    if (iSlot < 16) {
      switch (DAT_1436f6dd0[aeFunc - 0x1000].parameters[i].paramType) {
      case 1:
      case 8:
        task.data[iSlot++].iValue = va_arg(argList, int);
        break;
      case 2:
        task.data[iSlot++].fValue = (float)va_arg(argList, double);
        break;
      case 4:
      case 6: {
        TESObjectREFR *pRef = va_arg(argList, TESObjectREFR *);
        task.data[iSlot].pRef = pRef;
        if (pRef)
          _InterlockedIncrement(&pRef->m_uiRefCount);
        ++iSlot;
        break;
      }
      }
    }
  }
  va_end(argList);
  if (DAT_1437905d8) {
    unsigned int uiMainThread = DAT_145ac64e8;
    if (uiMainThread != GetCurrentThreadId()) {
    unsigned thread = GetCurrentThreadId();
    long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&DAT_145ac6528.lockCount));
    if (DAT_145ac6528.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SafeSleep backoff;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        backoff.Wait();
      }
      DAT_145ac6528.owningThread = thread;
      _mm_mfence();
    }
    bool bQueued = pActiveQueue->QueueTask(task);
    DAT_145ac6528.Unlock();
    if (bQueued)
      return;
    }
  }
  TaskUnpackFunc(task);
}
}   // namespace f4m_140d583f0

// @f4 0x140d585d0
namespace f4m_140d585d0 {
// src: PC_PDB_2019 0x140d585d0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct RefStub {
    uint8_t u0[0x28];
    uint32_t formFlags;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    void* weapon;
    uint32_t refHandle;
    uint32_t u14;
    BGSEquipIndex equipIdx;
    uint32_t u1C;
    void* ammo;
    uint8_t u28[0x80 - 0x28];
};
}  // namespace

extern "C" {
extern uint32_t DAT_1438cce04;
extern bool DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
void FUN_14000a8a0(uint32_t* out, RefStub* ref);
void FUN_140d60440(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueWeaponFire(void* apWeapon, RefStub* apRefObject, BGSEquipIndex aEquipIndex, void* apAmmo);
};

void TaskQueueInterface::QueueWeaponFire(void* apWeapon, RefStub* apRefObject, BGSEquipIndex aEquipIndex, void* apAmmo) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x1C;
    task.weapon = apWeapon;
    uint32_t handle;
    if (apRefObject && (apRefObject->formFlags & 0x3FFu) == 0) {
        handle = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&handle, apRefObject);
    }
    task.refHandle = handle;
    task.ammo = apAmmo;
    task.equipIdx = aEquipIndex;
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
}   // namespace f4m_140d585d0

// @f4 0x140d589f0
namespace f4m_140d589f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;       // its lock count

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Object_140d589f0
{
    char pad00[8];
    volatile long refCount;
};

struct Request_140d589f0
{
    uint32_t type;
    uint32_t pad04;
    Object_140d589f0* first;
    Object_140d589f0* second;
    uint8_t flagA;
    char pad19[7];
    uint8_t flagB;
    char rest[0x80 - 0x21];
};

void FUN_140d60440(Request_140d589f0* request) throw();
struct Handler_140d589f0
{
    virtual void Unk00();
    virtual bool Handle(Request_140d589f0* request);
};

struct Owner_140d589f0
{
    char pad00[0x10];
    Handler_140d589f0* handler;

    void FUN_140d589f0(Object_140d589f0* a, Object_140d589f0* b, uint8_t flagA, uint8_t flagB);
};

void Owner_140d589f0::FUN_140d589f0(Object_140d589f0* a, Object_140d589f0* b, uint8_t flagA, uint8_t flagB)
{
    Request_140d589f0 request;
    memset(&request, 0, sizeof(request));
    request.type = 3;
    request.first = a;
    request.second = b;
    request.flagB = flagB;
    request.flagA = flagA;
    _InterlockedIncrement(&a->refCount);
    _InterlockedIncrement(&b->refCount);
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
}   // namespace f4m_140d589f0

// @f4 0x140d58ae0
namespace f4m_140d58ae0 {
extern "C" {
extern unsigned char DAT_1437905d8;
extern unsigned DAT_145ac64e8;
extern unsigned DAT_145ac6528;
extern unsigned DAT_145ac652c;
void FUN_142936d38(void*, int, int);
void FUN_1400244d0(BSSpinLock*, const char*);
void FUN_140d60440(void*);
extern __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
}

// NiAVObject ref-count header  // src: PDB 1.10.155
struct RefCountedObject
{
    void* vtable;
    long refCount;
};

// TaskQueueInterface  // src: PDB 1.10.155
struct TaskQueueInterface
{
    void* pQueue;
    void* pSecondaryQueue;
    void* pActiveQueue;
};

// BSPackedTask: 0x80 bytes; first TaskData holds an int type code, second holds a pointer.  // src: PDB 1.10.155
struct BSPackedTask
{
    union TaskData
    {
        int iData;
        void* pData;
    };
    TaskData data[16];
};

// TaskQueueInterface::QueueNodeDetach  // src: PDB 1.10.155
void FUN_140d58ae0(TaskQueueInterface* self, void* apObject)
{
    if (apObject != nullptr)
    {
        BSPackedTask arTask;
        FUN_142936d38(&arTask, 0, 0x80);
        arTask.data[0].iData = 4;
        arTask.data[1].pData = apObject;
        _InterlockedIncrement(&((RefCountedObject*)apObject)->refCount);

        if (!DAT_1437905d8)
            goto LABEL_8;
        unsigned int threadId = DAT_145ac64e8;
        if (threadId == GetCurrentThreadId())
            goto LABEL_8;

        BSSpinLock* lock = (BSSpinLock*)&DAT_145ac6528;
        FUN_1400244d0(lock, nullptr);

        void* queue = self->pActiveQueue;
        void** vtable = *(void***)queue;
        typedef bool (*PushFn)(void*, BSPackedTask*);
        bool pushed = ((PushFn)vtable[1])(queue, &arTask);

        unsigned int old = DAT_145ac652c;
        unsigned int next = old - 1;
        if (next == 0)
        {
            DAT_145ac6528 = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_145ac652c, (long)next, (long)old);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_145ac652c);
        }

        if (!pushed)
            goto LABEL_8;
        return;

    LABEL_8:
        FUN_140d60440(&arTask);
    }
}
}   // namespace f4m_140d58ae0

// @f4 0x140d58bb0
namespace f4m_140d58bb0 {
struct Message_140d5e6d0;

struct Msg_140d58bb0 {
	uint32_t type;        
	uint32_t unk04;
	void* payload;        
	uint32_t unk10;
	uint32_t unk14;
	uint8_t rest[0x80 - 0x18];
};

struct RefCounted_140d58bb0 {
	uint64_t unk00;
	long refCount;        
};

struct DispatchTarget_140d58bb0 {
	virtual void unk00();
	virtual bool unk08(Msg_140d58bb0* msg);
};

struct Dispatcher_140d58bb0 {
	uint64_t unk00;
	uint64_t unk08;
	DispatchTarget_140d58bb0* target;  
};

extern uint8_t DAT_1437905d8;
extern uint32_t DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;
extern uint32_t DAT_145ac652c;
void FUN_140d60440(Message_140d5e6d0*);

void FUN_140d58bb0(Dispatcher_140d58bb0* dispatcher, RefCounted_140d58bb0* payload)
{
	if (payload == 0)
		return;

	Msg_140d58bb0 msg;
	memset(&msg, 0, 0x80);
	msg.type = 0x33;
	msg.payload = payload;
	_InterlockedIncrement(&payload->refCount);

	if (DAT_1437905d8 != 0) {
		uint32_t ownerThread = DAT_145ac64e8;
		if (ownerThread != GetCurrentThreadId()) {
			DAT_145ac6528.Lock(0);
			bool handled = dispatcher->target->unk08(&msg);
			DAT_145ac6528.Unlock();
			if (handled)
				return;
		}
	}

	FUN_140d60440((Message_140d5e6d0*)&msg);
}
}   // namespace f4m_140d58bb0

// @f4 0x140d58c80
namespace f4m_140d58c80 {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class TESObjectREFR;

// The bits of a handle: an index into the handle table and an age.
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A typed handle to an object in the handle table.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    uint32_t uiPad04;
    BSUntypedPointerHandle<21, 5> hOwner;
    uint32_t uiPad0c;
    NiAVObject* pObject;
    bool bShouldRetarget3D;
    uint8_t ucData[0x67];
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
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* __restrict apObject,
                            bool abShouldRetarget3D);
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

// Queues the detachment of a biped object from its owner.
// src: PC_PDB_2019 0x140d58c80
void TaskQueueInterface::QueueBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* __restrict apObject,
                                            bool abShouldRetarget3D) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 0x2e;
        task.hOwner = ahOwner.hHandle;
        task.pObject = apObject;
        task.bShouldRetarget3D = abShouldRetarget3D;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace f4m_140d58c80

// @f4 0x140d58d70
namespace f4m_140d58d70 {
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
    NiAVObject* pObject;
    int32_t iIndex;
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
    void QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex);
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

// Queues the removal of an object from its shadow scene node.
// src: PC_PDB_2019 0x140d58d70
void TaskQueueInterface::QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 5;
        task.pObject = apObject;
        task.iIndex = aiIndex;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace f4m_140d58d70
