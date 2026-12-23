// src/f4staging/f4blk_141ca0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTEventSource.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141ca40a0
namespace f4m_141ca40a0 {
extern "C" void FUN_141ca6d30(void* self, void* arg);
extern "C" bool FUN_141ca2280(void* self);
extern "C" uint8_t DAT_145fff080;

struct Cls_141ca40a0 {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    void* ptr13c0;
    uint8_t unk13c8[0x48];
    void (*fn1410)();
    uint8_t unk1418[0x20];
    uint8_t flag1438;
};

extern "C" void FUN_141ca40a0(Cls_141ca40a0* self)
{
    uint32_t local = 2;
    FUN_141ca6d30(&self->unk08, &local);
    DAT_145fff080 = 0;
    if (!FUN_141ca2280(self->ptr13c0)) {
        void (*fn)() = self->fn1410;
        if (fn != nullptr) {
            fn();
        }
        self->flag1438 = 1;
    }
}
}   // namespace f4m_141ca40a0

// @f4 0x141ca4100
namespace f4m_141ca4100 {
extern "C" bool FUN_141ca2380(void* self);
extern "C" void FUN_141ca6d30(void* self, void* arg);

struct Cls_141ca4100 {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    void* ptr13c0;
    uint8_t unk13c8[0x50];
    void (*fn1418)();
    uint8_t unk1420[0x18];
    uint8_t flag1438;
};

extern "C" void FUN_141ca4100(Cls_141ca4100* self)
{
    if (FUN_141ca2380(self->ptr13c0)) {
        if (self->fn1418 != nullptr) {
            self->fn1418();
        }
        self->flag1438 = 0;
    }
    uint32_t local = 3;
    FUN_141ca6d30(&self->unk08[0], &local);
}
}   // namespace f4m_141ca4100

// @f4 0x141ca4150
namespace f4m_141ca4150 {
struct Obj {
    char m_pad[0x1420];
    int m_value;
};

int FUN_141ca4150(Obj* self) { return self->m_value; }
}   // namespace f4m_141ca4150

// @f4 0x141ca4160
namespace f4m_141ca4160 {
// src: PC_PDB_2019 0x141ca4160 (BSMain/IOManager.cpp)
class IOManager
{
public:
    virtual ~IOManager();
    unsigned int GetCumulativeBucketCount(unsigned int aiBucket) const;

private:
    char padAfterVtable[0x13c8 - 0x8];
    volatile int* pBucketCounts;
};

// src: PC_PDB_2019 0x141ca4160
unsigned int IOManager::GetCumulativeBucketCount(unsigned int aiBucket) const
{
    unsigned int uiTotal = 0;
    for (unsigned int i = 0; i <= aiBucket; ++i)
    {
        uiTotal += pBucketCounts[i];
    }
    return uiTotal;
}
}   // namespace f4m_141ca4160

// @f4 0x141ca4190
namespace f4m_141ca4190 {
struct Object;

struct Object
{
    uint8_t pad0[0x1380];
    unsigned char m1380; // +0x1380
};

void FUN_141ca5160(void*);

void FUN_141ca4190(Object* apArg1)
{
    FUN_141ca5160(&apArg1->m1380);
}
}   // namespace f4m_141ca4190

// @f4 0x141ca41b0
namespace f4m_141ca41b0 {
struct Object_141ca41b0 {
    char unk0000[0x1380];
    void* buffer;        // 1380
    char unk1388[8];
    unsigned int count;  // 1390
};

// src: reasoned; clears the count when there is a buffer. Name unknown.
void FUN_141ca41b0(Object_141ca41b0* object)
{
    if (object->buffer) {
        object->count = 0;
    }
}
}   // namespace f4m_141ca41b0

// @f4 0x141ca41d0
namespace f4m_141ca41d0 {
struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventCode
{
    uint32_t value;
};

struct EventOwner
{
    void* vtable;
    EventSource events;
};

void FUN_141ca6d30(EventSource* source, const EventCode& event);

void FUN_141ca41d0(EventOwner* owner, EventCode event)
{
    FUN_141ca6d30(&owner->events, event);
}
}   // namespace f4m_141ca41d0

// @f4 0x141ca4230
namespace f4m_141ca4230 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4230 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4230
unsigned __int64 IOManager::GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey)
{
    unsigned __int64 uiResultKey = 0x7ffffffffffffffULL;
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = uiResultKey;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aMinKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aMinKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aMinKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aMinKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    if (pBest)
        uiResultKey = pBest->iKey;
    _mm_mfence();
    Ctrl.Decrement();
    return uiResultKey;
}
}   // namespace f4m_141ca4230

// @f4 0x141ca4340
namespace f4m_141ca4340 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4340 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4340
void IOManager::GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = 0x7ffffffffffffffULL;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aiKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aiKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aiKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aiKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    _mm_mfence();
    Ctrl.Decrement();
}
}   // namespace f4m_141ca4340

// @f4 0x141ca4470
namespace f4m_141ca4470 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* DAT_145fff088;

struct FUN_141ca4470_Struct {
    uint8_t unk00[0x40];
    uint32_t threadId;
    uint8_t unk44[0x44];
    void* event;
};

extern "C" void FUN_141ca4470()
{
    FUN_141ca4470_Struct* obj = *reinterpret_cast<FUN_141ca4470_Struct**>(
        reinterpret_cast<uint8_t*>(DAT_145fff088) + 0x13C0);
    if (GetCurrentThreadId() != obj->threadId) {
        SetEvent(obj->event);
    }
}
}   // namespace f4m_141ca4470

// @f4 0x141ca44b0
namespace f4m_141ca44b0 {
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* semaphore;
    uintptr_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

struct LockScope
{
    CriticalSection* section;

    void Enter(CriticalSection* lock)
    {
        section = lock;
        EnterCriticalSection(section);
    }

    void Leave()
    {
        if (section)
            LeaveCriticalSection(section);
    }
};

struct PendingEntry
{
    const void* dispatch;
    volatile long references;
    PendingEntry* previous;
    PendingEntry* next;
};

struct PendingRegistry
{
    std::aligned_storage<0x1398, 8>::type registryState;
    CriticalSection lock;
    std::aligned_storage<0x20, 8>::type queueState;
    PendingEntry* head;
};

void FUN_141ca44b0(PendingRegistry* registry, PendingEntry* entry)
{
    LockScope scope;
    scope.Enter(&registry->lock);
    _InterlockedIncrement(&entry->references);
    if (registry->head)
    {
        entry->next = registry->head;
        entry->previous = registry->head->next;
        registry->head->previous->next = entry;
        registry->head->previous = entry;
    }
    else
    {
        registry->head = entry;
        entry->previous = entry;
        entry->next = entry;
    }
    scope.Leave();
}
}   // namespace f4m_141ca44b0

// @f4 0x141ca45c0
namespace f4m_141ca45c0 {
// Does nothing (an empty override or callback).
void FUN_141ca45c0()
{
}
}   // namespace f4m_141ca45c0

// @f4 0x141ca45d0
namespace f4m_141ca45d0 {
void FUN_141b6d380(void* target, uint32_t index);

struct Entry_FUN_141ca45d0 {
    void* target;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryIterator_FUN_141ca45d0 {
    EntryIterator_FUN_141ca45d0(Entry_FUN_141ca45d0* entry) : entry(entry) {}
    bool operator!=(const EntryIterator_FUN_141ca45d0& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    Entry_FUN_141ca45d0* operator->() const { return entry; }

    Entry_FUN_141ca45d0* entry;
};

struct EntryArray_FUN_141ca45d0 : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator_FUN_141ca45d0 begin() { return size == 0 ? 0 : (Entry_FUN_141ca45d0*)data; }
    EntryIterator_FUN_141ca45d0 end() { return size == 0 ? 0 : (Entry_FUN_141ca45d0*)data + size; }
};

struct Owner_FUN_141ca45d0 {
    uint8_t unk0000[0x1380];
    EntryArray_FUN_141ca45d0 entries;  // +0x1380
};

void FUN_141ca45d0(Owner_FUN_141ca45d0* owner)
{
    EntryIterator_FUN_141ca45d0 it = owner->entries.begin();
    EntryIterator_FUN_141ca45d0 last = owner->entries.end();
    for (; it != last; ++it) {
        void* target = it->target;
        for (uint32_t i = 0; i < 8; ++i) {
            FUN_141b6d380(target, i);
        }
    }
}
}   // namespace f4m_141ca45d0

// @f4 0x141ca4660
namespace f4m_141ca4660 {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6d580
    class IEntryDB
    {
    public:
        bool LoadIfSameOrBetter(unsigned int priority, bool loaded);
        void FlushPostFlushNotify(unsigned int priority); // src: PC_PDB_2019 0x141b6d380
    };
}

// src: PC_PDB_2019 0x141ca4660
enum BSTaskManagerWaitAction : int;
struct BSTaskManagerTaskCycleComleteEvent;

// src: reasoned from the event source base sizes and listener arrays
template <class Event>
class BSTEventSource
{
    struct SinkList : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkList sinks;
    SinkList pendingRegisters;
    SinkList pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x141ca4660
class IOManager : public BSTEventSource<BSTaskManagerWaitAction>,
                  public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    virtual ~IOManager();

private:
    // src: reasoned from resource loading and notification use
    struct DBEntry
    {
        BSResource::IEntryDB* database;
        unsigned int flushInterval;
        unsigned int minimumBucket;
        unsigned int loadsUntilFlush;
        bool loaded;
    };

    // src: PC_PDB_2019 0x141ca4660 (queue storage bounded by the resource array)
    typedef std::aligned_storage<4736, 8>::type ProcessQueue;
    struct ResourceArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        DBEntry* begin()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data);
        }

        DBEntry* end()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data) + size;
        }
    };

    __declspec(align(128)) ProcessQueue PostProcessQueue;
    ResourceArray ResourceDBA;

    bool OnProcessResources(unsigned __int64 aiKey);
};

// src: PC_PDB_2019 0x141ca4660
bool IOManager::OnProcessResources(unsigned __int64 aiKey)
{
    const uint8_t keyPriority = static_cast<uint8_t>(aiKey >> 56);
    const unsigned int priority = keyPriority < 7 ? keyPriority : 7;

    const unsigned int bucket = static_cast<uint8_t>(aiKey >> 48);
    bool loaded = false;
    DBEntry* entry = ResourceDBA.begin();
    DBEntry* const end = ResourceDBA.end();
    for (; entry != end; ++entry)
    {
        if (loaded)
            break;

        if (bucket >= entry->minimumBucket)
        {
            // Q14: Keep the assignment in the condition to preserve both counter reset paths.
            if ((loaded = entry->loaded = entry->database->LoadIfSameOrBetter(priority, entry->loaded)))
            {
                if (--entry->loadsUntilFlush == 0)
                {
                    unsigned int level = 0;
                    do
                    {
                        entry->database->FlushPostFlushNotify(level);
                    } while (++level < 8);
                    entry->loadsUntilFlush = entry->flushInterval;
                }
            }
            else
            {
                entry->loadsUntilFlush = entry->flushInterval;
            }
        }
    }
    return loaded;
}
}   // namespace f4m_141ca4660

// @f4 0x141ca4760
namespace f4m_141ca4760 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4760 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (apObject != pOldPtr)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (arPtr.m_pObject != pOldPtr)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TSortKey, class TAccess>
class BSTIntrusiveRBTree : protected TAccess
{
public:
    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4760
bool IOManager::ScheduleTask(IOTask* apTask)
{
    unsigned int uiCtrl = Ctrl.Get();
    IOTask* pcurr = apTask;
    BSSafeSleep sleeper;
    for (;;)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        unsigned int uiActual = Ctrl.CAS(uiExpected, uiExpected + 1);
        uiCtrl = uiActual;
        if (uiActual == uiExpected)
        {
            if (apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = _InterlockedExchangeAdd((long*)&Ctrl.Value, -1);
            --uiCtrl;
        }
        sleeper.Sleep();
    }

    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Insert(pSchedRoot, apTask, pcurr);
    bool bInserted = (apTask == pcurr);
    if (bInserted)
    {
        apTask->IncRefCount();
        if (!pSchedLowest || apTask->iKey < pSchedLowest->iKey)
        {
            pSchedLowest = apTask;
        }
        _mm_mfence();
    }
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiExpectedRelease;
    do
    {
        uiExpectedRelease = uiRelease;
        uiRelease = Ctrl.CAS(uiExpectedRelease, uiExpectedRelease - 0x80000000);
    }
    while (uiRelease != uiExpectedRelease);
    return bInserted;
}
}   // namespace f4m_141ca4760

// @f4 0x141ca4880
namespace f4m_141ca4880 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4880 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (apObject != pOldPtr)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (arPtr.m_pObject != pOldPtr)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};


// src: PC_PDB_2019 0x141ca4880
bool IOManager::UnscheduleTask(IOTask* apTask)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    while (true)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl == uiExpected)
        {
            if (!apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = Ctrl.Decrement();
        }
        sleeper.Sleep();
    }

    if (apTask == pSchedLowest)
    {
        pSchedLowest = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(apTask);
    }
    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Remove(apTask);
    apTask->ppRoot = 0;
    apTask->pLeft = 0;
    apTask->pRight = 0;
    apTask->DecRefCount();
    _mm_mfence();
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiActual = uiRelease;   // Q14: the value the last compare-and-swap returned, kept for the bytes (the PDB lists no such local)
    do
    {
        uiRelease = uiActual;
        uiActual = Ctrl.CAS(uiRelease, uiRelease - 0x80000000);
    } while (uiActual != uiRelease);
    return true;
}
}   // namespace f4m_141ca4880

// @f4 0x141ca49c0
namespace f4m_141ca49c0 {
class Job {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Run();
    uint64_t handle;
    uint8_t unk10[0x24];
    uint32_t state;
};

class JobManager_FUN_141ca49c0 {
public:
    void FUN_141ca49c0(Job* job);
    uint8_t unk00[0x13c8];
    int32_t* counters;
    uint8_t unk13d0[0x5c];
    int32_t total;
    int32_t pending;
};

bool FUN_141ca4880(JobManager_FUN_141ca49c0* manager, Job* job);

void JobManager_FUN_141ca49c0::FUN_141ca49c0(Job* job)
{
    job->state = 4;
    job->Run();
    job->state = 5;
    if (FUN_141ca4880(this, job)) {
        uint64_t key = job->handle;
        uint32_t index = (uint32_t)(key >> 0x38) * 5 + (uint8_t)(key >> 0x30);
        _InterlockedDecrement((long*)&counters[index]);
        _InterlockedDecrement((long*)&total);
        _InterlockedDecrement((long*)&pending);
    }
}
}   // namespace f4m_141ca49c0

// @f4 0x141ca4bd0
namespace f4m_141ca4bd0 {
enum IO_TASK_PRIORITY : unsigned char;
enum BS_TASK_STATE : int;

extern volatile long DAT_145fff090;

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    bool bPausable;
};

IOTask::IOTask(IO_TASK_PRIORITY aePriority, bool abPausable)

{
    iKey = 0;
    pLeft = nullptr;
    pRight = nullptr;
    ppRoot = nullptr;
    uiParentAndBlack = 0;
    eState = static_cast<BS_TASK_STATE>(0);
    iRefCount = 0;
    bPausable = abPausable;
    _InterlockedIncrement(&DAT_145fff090);
    iKey = (iKey & 0x00ffffffffffffffULL) + (static_cast<unsigned __int64>(aePriority) << 56);
}
}   // namespace f4m_141ca4bd0

// @f4 0x141ca4c30
namespace f4m_141ca4c30 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142e2e368;
extern "C" long DAT_145fff090;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_141ca4c30(Obj* self) { self->m_vt = &DAT_142e2e368; _InterlockedDecrement(&DAT_145fff090); }
}   // namespace f4m_141ca4c30

// @f4 0x141ca4c50
namespace f4m_141ca4c50 {
// FUN_141ca4c50: AttachDistant3DTask virtual slot 1. Copies the default
// name "Unnamed" into the caller's buffer and reports failure.
// The receiver (rcx) is unused by the original routine.
bool FUN_141ca4c50(void* receiver, char* dest, unsigned int count)
{
    (void)receiver;
    strncpy_s(dest, (size_t)count + 1, "Unnamed", (size_t)count);
    return false;
}
}   // namespace f4m_141ca4c50

// @f4 0x141ca4c80
namespace f4m_141ca4c80 {
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void FUN_141ca4c80(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}
}   // namespace f4m_141ca4c80

// @f4 0x141ca4c90
namespace f4m_141ca4c90 {
class AttachDistant3DTask;

void FUN_141ca4c90(AttachDistant3DTask*)
{
}
}   // namespace f4m_141ca4c90

// @f4 0x141ca4ca0
namespace f4m_141ca4ca0 {
class AddCellGrassTask;

bool FUN_141ca4ca0(const AddCellGrassTask*)
{
    return false;
}
}   // namespace f4m_141ca4ca0

// @f4 0x141ca4cb0
namespace f4m_141ca4cb0 {
class AudioLoadForPlaybackTask;

void FUN_141ca4cb0(AudioLoadForPlaybackTask*)
{
}
}   // namespace f4m_141ca4cb0

// @f4 0x141ca4cc0
namespace f4m_141ca4cc0 {
extern void* DAT_145fff088;
void FUN_141ca3340(void*, void*, int);

void FUN_141ca4cc0(void* apArg1, int apArg2)
{
    FUN_141ca3340(DAT_145fff088, apArg1, apArg2);
}
}   // namespace f4m_141ca4cc0

// @f4 0x141ca4ce0
namespace f4m_141ca4ce0 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class IOTask {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca4ce0
void IOTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141ca4ce0

// @f4 0x141ca4d30
namespace f4m_141ca4d30 {
class Task_141ca4d30 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
};

// src: reasoned; runs vtable slot 2 and returns true. Name unknown.
bool FUN_141ca4d30(Task_141ca4d30* task)
{
    task->Slot02();
    return true;
}
}   // namespace f4m_141ca4d30

// @f4 0x141ca4d50
namespace f4m_141ca4d50 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct B { unsigned int m8; B() : m8(0) {} };
// src: RTTI
struct IOSystemTask : B { virtual ~IOSystemTask(); char p10[4]; unsigned __int64 m10; unsigned __int64 m18; IOSystemTask(); };
// src: RTTI
IOSystemTask::IOSystemTask() : m10(0), m18(0) {}
}   // namespace f4m_141ca4d50

// @f4 0x141ca4d80
namespace f4m_141ca4d80 {
// The destructor of IOSystemTask: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IOSystemTask {
public:
    virtual ~IOSystemTask();
};

IOSystemTask::~IOSystemTask()
{
}
}   // namespace f4m_141ca4d80

// @f4 0x141ca4da0
namespace f4m_141ca4da0 {
void* FUN_141ca4da0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141ca4da0

// @f4 0x141ca4db0
namespace f4m_141ca4db0 {
struct Ctx_141ca4db0;

struct Inner_141ca4db0
{
	char pad[0xc0];
	Ctx_141ca4db0* ctx;
};

struct Outer_141ca4db0
{
	Inner_141ca4db0* inner;
};

void FUN_141ca4a40(Ctx_141ca4db0* ctx);
void* FUN_141ca4230(Ctx_141ca4db0* ctx, int64_t* key, void* arg);
bool FUN_141ca4660(Ctx_141ca4db0* ctx, void* result);

void* FUN_141ca4db0(Outer_141ca4db0* self, int64_t* key, void* arg)
{
	void* result;
	do {
		FUN_141ca4a40(self->inner->ctx);
		result = FUN_141ca4230(self->inner->ctx, key, arg);
		if (*key != 0)
			break;
	} while (FUN_141ca4660(self->inner->ctx, result));
	return result;
}
}   // namespace f4m_141ca4db0

// @f4 0x141ca4e50
namespace f4m_141ca4e50 {
struct JobWorker {
    uint8_t unk00[0x40];
    DWORD threadId;
    uint8_t unk44[0x44];
    HANDLE wakeEvent;
};

struct JobManager {
    uint8_t unk0000[0x13c0];
    JobWorker* worker;
    volatile long* queueCounts;
    uint8_t unk13d0[0x5c];
    volatile long pending;
    volatile long total;
};

struct Job {
    uint64_t unk00;
    uint64_t key;
    uint8_t unk10[0x24];
    volatile long state;
};

bool FUN_141ca4760(JobManager* manager);

struct JobQueue {
    bool FUN_141ca4e50(Job* job);

    JobManager* manager;
};

// Moves the job from its current state to queued.
bool JobQueue::FUN_141ca4e50(Job* job) {
    long state = job->state;
    if (state != 6 && _InterlockedCompareExchange(&job->state, 2, state) == state) {
        if (FUN_141ca4760(manager)) {
    uint64_t key = job->key;
    _InterlockedIncrement(&manager->queueCounts[static_cast<uint8_t>(key >> 48) + static_cast<uint32_t>(key >> 56) * 5]);
    _InterlockedIncrement(&manager->pending);
    _InterlockedIncrement(&manager->total);
    job->state = 1;
    JobWorker* worker = manager->worker;
    if (GetCurrentThreadId() != worker->threadId) {
        SetEvent(worker->wakeEvent);
    }
    return true;
        }
        job->state = state;
    }
    return false;
}
}   // namespace f4m_141ca4e50

// @f4 0x141ca4f30
namespace f4m_141ca4f30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca4f30 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class lambda_15ebfcc2adbc6197d977024eab38e4a6;

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;
    friend class lambda_15ebfcc2adbc6197d977024eab38e4a6;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    __forceinline static IOTask* Iterate(IOTask* apNode)
    {
        IOTask* pResult = 0;
        IOTask* pCurr = apNode;
        if (apNode)
        {
            IOTask* pRight = apNode->pRight;
            if (pRight)
            {
                pResult = pRight;
                while (pResult->pLeft)
                {
                    pResult = pResult->pLeft;
                }
            }
            else
            {
                IOTask* pParent = reinterpret_cast<IOTask*>(apNode->uiParentAndBlack & ~1ULL);
                while (pParent && !pResult)
                {
                    if (pParent->pLeft == pCurr)
                    {
                        pResult = pParent;
                    }
                    else
                    {
                        pCurr = pParent;
                        pParent = reinterpret_cast<IOTask*>(pCurr->uiParentAndBlack & ~1ULL);
                    }
                }
            }
        }
        return pResult;
    }
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};



// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is IOManager::CancelAllTasks.
// src: PDB 1.10.155 (the closure type: its capture member and its call operator)
class lambda_15ebfcc2adbc6197d977024eab38e4a6
{
public:
    IOManager* __this;

    void operator()(NiPointer<IOTask>& arspPtr) const;
};

// src: PDB 1.10.155 0x141ca4f30
void lambda_15ebfcc2adbc6197d977024eab38e4a6::operator()(NiPointer<IOTask>& arspPtr) const
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = __this->Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = __this->Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    if (__this->pSchedLowest == arspPtr.m_pObject)
    {
        arspPtr = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(arspPtr.m_pObject);
    }
    else
    {
        arspPtr = __this->pSchedLowest;
    }
    _mm_mfence();
    __this->Ctrl.Decrement();
}
}   // namespace f4m_141ca4f30
