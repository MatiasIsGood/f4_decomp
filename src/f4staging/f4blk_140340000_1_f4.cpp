// src/f4staging/f4blk_140340000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140341050
namespace f4m_140341050 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock_140341050
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock_140341050(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock_140341050()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* FUN_141cade40(void* memory);

struct Map_1401cd540_140341050
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* FUN_140341050(const void* key);
};

int FUN_141b969f0(Map_1401cd540_140341050* map, const void* key);
void FUN_1401cd450(Map_1401cd540_140341050* map, Entry_1401cd540* entry);
void FUN_141b96e80(Map_1401cd540_140341050* map);

Entry_1401cd540* Map_1401cd540_140341050::FUN_140341050(const void* key)
{
    BSAutoWriteLock_140341050 locker(&lock);
    Entry_1401cd540* result;
    int index = FUN_141b969f0(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)FUN_141cade40(memory) : 0;
        if (result) {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_140341050

// @f4 0x140341c30
namespace f4m_140341c30 {
// The constructor of ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 32 (0x20); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectDOOR;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140341c30 {
public:
    IFormFactory_140341c30(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140341c30();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140341c30* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140341c30 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140341c30(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140341c30

// @f4 0x140341c70
namespace f4m_140341c70 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AutoLoadDoorRolloverEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>* DAT_1458e3c58;

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<AutoLoadDoorRolloverEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<AutoLoadDoorRolloverEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_1458e3c58 = static_cast<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140341c70

// @f4 0x140341d20
namespace f4m_140341d20 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ClearQuickContainerEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ClearQuickContainerEvent>* DAT_1458e3c50;

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ClearQuickContainerEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ClearQuickContainerEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_1458e3c50 = static_cast<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140341d20
