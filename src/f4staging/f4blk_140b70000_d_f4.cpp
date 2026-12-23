// src/f4staging/f4blk_140b70000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140b7d0c0
namespace f4m_140b7d0c0 {
// src: PC_PDB_2019 0x140b7d0c0
// Game/Interface/Menus/MultiActivateMenu.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? static_cast<void*>(acLocal) : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BGSEntryPointFunctionDataActivateChoice;

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser() {}
};

class ActivateChoiceListener : public IMultiActivateUser
{
public:
    virtual ~ActivateChoiceListener() {}

    BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4> ActivateChoiceListA;
    float SkipDefaultChoice;
};

// ActivateChoiceListener::`scalar deleting destructor'
void* FUN_140b7d0c0(ActivateChoiceListener* p, unsigned int uiFlags)
{
    p->ActivateChoiceListener::~ActivateChoiceListener();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140b7d0c0

// @f4 0x140b7d3e0
namespace f4m_140b7d3e0 {
// FUN_140b7d3e0: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { FUN_1400244d0(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void FUN_140b7d740(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* DAT_1458cec18;
extern uint8_t DAT_145a661f0[];          // the event source's storage
extern EventSource* DAT_145a66100;       // the event source, once created
EventSource* FUN_140ab3440(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!DAT_145a66100)
        DAT_145a66100 = FUN_140ab3440(DAT_145a661f0, &DAT_1458cec18->owner);
    return DAT_145a66100;
}

struct Notifier
{
    void FUN_140b7d3e0();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::FUN_140b7d3e0()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.FUN_140b7d740(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.FUN_140b7d740(&event);
    }
}
}   // namespace f4m_140b7d3e0

// @f4 0x140b7d530
namespace f4m_140b7d530 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820_140b7d530 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void FUN_140a00c10(Owner_140b30820_140b7d530* self);

struct Locker_140b30820_140b7d530 {
    Locker_140b30820_140b7d530(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140b30820_140b7d530()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_140b7d530(Owner_140b30820_140b7d530* self)
{
    Locker_140b30820_140b7d530 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    FUN_140a00c10(self);
}
}   // namespace f4m_140b7d530

// @f4 0x140b7d670
namespace f4m_140b7d670 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class MultiActivateMenu : public IMenu {
public:
    // MultiActivateMenu::MultiActivateMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    MultiActivateMenu* FUN_140b7b820(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pMultiActivateMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a MultiActivateMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<MultiActivateMenu, &g_pMultiActivateMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0xE0);  // sizeof(MultiActivateMenu)
    if (memory) {
        return static_cast<MultiActivateMenu*>(memory)->FUN_140b7b820(message);
    }
    return 0;
}
}   // namespace f4m_140b7d670

// @f4 0x140b7da40
namespace f4m_140b7da40 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10_140b7da40 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10_140b7da40() : valid(false) {}
    explicit ValueEvent_140b30f10_140b7da40(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10_140b7da40 {
    virtual ~ValueSink_140b30f10_140b7da40();
    virtual int ProcessEvent(const ValueEvent_140b30f10_140b7da40& event, void* source);
};

struct ValueSource_140b30f10_140b7da40 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10_140b7da40 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10_140b7da40(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope_140b30f10_140b7da40()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int FUN_140b7da40(ValueSource_140b30f10_140b7da40* self, ValueSink_140b30f10_140b7da40** sink)
{
    LockScope_140b30f10_140b7da40 guard(&self->lock);
    ValueSink_140b30f10_140b7da40* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10_140b7da40(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10_140b7da40(), 0);
    }
    return 0;
}
}   // namespace f4m_140b7da40

// @f4 0x140b7dae0
namespace f4m_140b7dae0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class MultiActivateUseRolloverEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<MultiActivateUseRolloverEvent> {
    typedef uint32_t Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<MultiActivateUseRolloverEvent>::ProcessEvent(const BSTValueRequestEvent<MultiActivateUseRolloverEvent>& event, BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<MultiActivateUseRolloverEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<MultiActivateUseRolloverEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<MultiActivateUseRolloverEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140b7dae0
