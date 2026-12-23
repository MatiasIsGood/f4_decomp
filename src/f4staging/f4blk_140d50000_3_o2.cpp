// src/f4staging/f4blk_140d50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140d53350
namespace f4m_140d53350 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* DAT_145aa42a0;
extern const void* const DAT_142d3bf18[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b15980(void* thread) throw();
extern bool FUN_141b15a30(void* thread, uint32_t stackSize, const char* name) throw();

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* eventAttributes, int manualReset, int initialState, const char* name);

struct SavedContext_140d53350 {
    uint32_t saved;
};

struct InitGameDataThread_140d53350 {
    const void* const* vtable;
    char baseData[0x48];
    void* startEvent;
};

// addr: 0x140d53350
// src: RTTI InitGameDataThread, PC_PDB_2019 0x140d53350 InitGameDataThread::Start
void FUN_140d53350()
{
    SavedContext_140d53350 context;
    context.saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    InitGameDataThread_140d53350* thread = (InitGameDataThread_140d53350*)FUN_141b0efd0(DAT_1438cc980, sizeof(InitGameDataThread_140d53350), 0, false);
    if (thread) {
        FUN_141b15980(thread);
        thread->vtable = DAT_142d3bf18;
        thread->startEvent = CreateEventA(nullptr, 1, 0, nullptr);
    } else {
        thread = nullptr;
    }
    DAT_145aa42a0 = thread;
    FUN_141b15a30(thread, 0x20000, "InitGameDataThread");
    DAT_146a8c9c0 = context.saved;
}
}   // namespace f4m_140d53350

// @f4 0x140d53420
namespace f4m_140d53420 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

// VMInitThread (anonymous namespace) vtable.  src: RTTI
extern const void* DAT_142d3bef0[];

struct InitThread
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* event;
};

void FUN_141b15980(InitThread* thread);
void FUN_141b15a30(InitThread* thread, uint32_t stackSize, const char* name);

extern InitThread* DAT_145aa4280;

// Creates the VM initialisation thread and starts it.
void FUN_140d53420()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(InitThread), 0, false);
    InitThread* thread;
    if (memory)
    {
        thread = static_cast<InitThread*>(memory);
        FUN_141b15980(thread);
        thread->vtable = DAT_142d3bef0;
        thread->event = CreateEventA(0, 0, 0, 0);
    }
    else
    {
        thread = 0;
    }
    DAT_145aa4280 = thread;
    FUN_141b15a30(thread, 0x10000, "VMInitThread");
}
}   // namespace f4m_140d53420

// @f4 0x140d534e0
namespace f4m_140d534e0 {
struct IdArray_140d534e0
{
    uint8_t pad00[0x40];
    uint32_t* data;         // 0x40
    uint8_t pad48[8];
    uint32_t size;          // 0x50
};

extern IdArray_140d534e0* DAT_1458cee98;

class PlayerSleepWaitMovementControllerAdapter
{
public:
    // src: RTTI (nested functor vtable)
    struct SwitchToLoadedSetControllerFunctor
    {
        virtual bool operator()(const uint32_t* id);
    };
};

void FUN_140d534e0(void* unused)
{
    IdArray_140d534e0* array = DAT_1458cee98;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < array->size && keepGoing; ++i)
    {
        uint32_t id = array->data[i];
        keepGoing = functor(&id);
    }
}
}   // namespace f4m_140d534e0

// @f4 0x140d53540
namespace f4m_140d53540 {
extern const void* const DAT_142d3d3d8[];
extern void* DAT_1458cee98;

struct Functor_140d53540 {
    const void* const* vtable;   
};

void FUN_140f10c20(void* state, Functor_140d53540* functor);
void FUN_140f02db0(Functor_140d53540* functor);

void FUN_140d53540(void* unused)
{
    Functor_140d53540 functor;
    functor.vtable = DAT_142d3d3d8;
    FUN_140f10c20(DAT_1458cee98, &functor);
    functor.vtable = DAT_142d3d3d8;
    FUN_140f02db0(&functor);
}
}   // namespace f4m_140d53540

// @f4 0x140d53580
namespace f4m_140d53580 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Global_140d53580;
struct Manager_140d53580;
struct Queue_140d53580;

extern Global_140d53580 DAT_1461e0900;
extern Manager_140d53580* DAT_1458cf080;

void FUN_141d14cb0(Global_140d53580* global, int value);
void FUN_140d3eff0();
void FUN_141b5cbc0();
void FUN_140119e80(Manager_140d53580* manager, int value);
Queue_140d53580* FUN_140d52290();
void FUN_140d50f40(Queue_140d53580* queue, const uint32_t* value);

class InitGameDataThread_140d53580
{
public:
    uint32_t FUN_140d53580();
    void FUN_141b15b90(uint32_t value);

    char pad[0x50];
    void* doneEvent;        // 0x50
};

uint32_t InitGameDataThread_140d53580::FUN_140d53580()
{
    FUN_141d14cb0(&DAT_1461e0900, 0);
    FUN_141b15b90(2);
    FUN_140d3eff0();
    FUN_141b5cbc0();
    FUN_140119e80(DAT_1458cf080, -1);
    SetEvent(doneEvent);
    uint32_t message = 2;
    FUN_140d50f40(FUN_140d52290(), &message);
    return 0;
}
}   // namespace f4m_140d53580

// @f4 0x140d535f0
namespace f4m_140d535f0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;      // memory manager
extern int DAT_1438cce00;       // memory manager init state
extern void* DAT_1458d3308;
extern char DAT_145abd8f0;

struct ScopedMemoryContext_140d535f0
{
    explicit ScopedMemoryContext_140d535f0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d535f0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0e360(void* manager, uint32_t arg) throw();
void* FUN_141370d60(void* source) throw();

class InitThread_140d535f0
{
public:
    uint32_t FUN_140d535f0();

    char pad00[0x50];
    void* event;        // 0x50
};

void FUN_141b15b90(InitThread_140d535f0* thread, uint32_t arg) throw();

// Thread body: sets up the shared state under memory context 0x12, then signals the event.
uint32_t InitThread_140d535f0::FUN_140d535f0()
{
    FUN_141b15b90(this, 3);
    ScopedMemoryContext_140d535f0 scope(0x12);
    if (!DAT_1458d3308)
        DAT_1458d3308 = FUN_141370d60(&DAT_145abd8f0);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0e360(&DAT_1438cc980, 0);
    SetEvent(event);
    return 0;
}
}   // namespace f4m_140d535f0

// @f4 0x140d536c0
namespace f4m_140d536c0 {
struct BSPackedTask
{
    char pTaskDataA[128];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
    virtual bool PushInternal(const T& aMessage);
    virtual bool PopInternal(T& aMessage);

    unsigned int uiLock;    // 0x08
};

// src: PC_PDB_2019 0x140d536c0
template <>
bool BSTCommonMessageQueue<BSPackedTask>::TryPop(BSPackedTask& aMessage)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = PopInternal(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140d536c0

// @f4 0x140d53720
namespace f4m_140d53720 {
struct BSPackedTask;

// BSTCommonMessageQueue<BSPackedTask>: try-lock wrapper around the queue's locked pop (slot 5).
struct MessageQueue_140d53720
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool DoTryPop(BSPackedTask& task);

    long lock;      // 0x08

    bool FUN_140d53720(BSPackedTask& task);
};

bool MessageQueue_140d53720::FUN_140d53720(BSPackedTask& task)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = DoTryPop(task);
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140d53720

// @f4 0x140d53790
namespace f4m_140d53790 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d52cf0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d53790(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d53790(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140d52cf0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53790

// @f4 0x140d53930
namespace f4m_140d53930 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d52d50(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d53930(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d53930(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140d52d50(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53930

// @f4 0x140d53ad0
namespace f4m_140d53ad0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ad90c0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d53ad0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d53ad0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140ad90c0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53ad0

// @f4 0x140d53cc0
namespace f4m_140d53cc0 {
extern char* DAT_145aa4280;
extern void* DAT_142c172a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d53cc0(char* arg0, uint32_t arg1)
{
    char* value1 = DAT_145aa4280;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t value3 = arg1 | 0xffffffff;
        reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(DAT_142c172a0)(value2, value3, 0);
        char* value5 = DAT_145aa4280;
        if (value5 != 0) {
            char* value6 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
        }
        DAT_145aa4280 = 0;
    }
    return true;
}
}   // namespace f4m_140d53cc0

// @f4 0x140d53d10
namespace f4m_140d53d10 {
struct tagPOINT {
    long x;
    long y;
};

struct tagMSG {
    void* hwnd;
    unsigned int message;
    uint64_t wParam;
    int64_t lParam;
    unsigned long time;
    tagPOINT pt;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* message, void* hwnd, unsigned int filterMin, unsigned int filterMax, unsigned int removeMessage);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* message);
extern "C" __declspec(dllimport) int64_t __stdcall DispatchMessageA(const tagMSG* message);

// A worker whose completion event is waited on while the message pump keeps running.
class BackgroundTask {
public:
    virtual ~BackgroundTask();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* doneEvent;   // 0x50
};

extern BackgroundTask* DAT_145aa42a0;
extern bool DAT_14378e3ac;

// Waits for the background task to finish, pumping window messages meanwhile, then deletes it.
bool FUN_140d53d10()
{
    if (DAT_145aa42a0) {
        while (DAT_145aa42a0 && WaitForSingleObject(DAT_145aa42a0->doneEvent, 0) != 0) {
            Sleep(0);
            tagMSG message;
            memset(&message, 0, sizeof(message));
            DAT_14378e3ac = false;
            while (PeekMessageA(&message, 0, 0, 0, 1)) {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
            DAT_14378e3ac = true;
        }
        delete DAT_145aa42a0;
        DAT_145aa42a0 = 0;
    }
    return true;
}
}   // namespace f4m_140d53d10

// @f4 0x140d53eb0
namespace f4m_140d53eb0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140d53eb0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140d53eb0
