// src/f4staging/f4blk_141260000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x14126e680
namespace f4m_14126e680 {
class NiColorA {
public:
    float r; // +0x00
    float g; // +0x04
    float b; // +0x08
    float a; // +0x0C
};

template <class T> class BSTOptional {
public:
    bool HasValue() const { return hasValue; }
    const T& GetValue() const { return value; }

    T value;       // +0x00
    bool hasValue; // +0x10
};

class FaderMenuDisplayState {
public:
    FaderMenuDisplayState() : hasColor(false) {}
    explicit FaderMenuDisplayState(const NiColorA& fadeColor) : color(fadeColor), hasColor(true) {}

    NiColorA color; // +0x00
    bool hasColor;  // +0x10
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};

template <class T> class BSTValueRequestEvent;

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSTGlobalEvent {
public:
    template <class T> class EventSource {
    public:
        explicit EventSource(void* sourceList);

        const void* const* vtable; // +0x00
        void* unk08;               // +0x08
        BSTEventSource<T> source;  // +0x10
    };

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* eventSources;        // +0x10
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<FaderMenuDisplayState>* DAT_145a64368;
extern char DAT_145a64a20[];

inline BSTGlobalEvent::EventSource<FaderMenuDisplayState>* GetFaderMenuDisplayStateSource()
{
    if (!DAT_145a64368) {
        DAT_145a64368 = new (DAT_145a64a20) BSTGlobalEvent::EventSource<FaderMenuDisplayState>(&DAT_1458cec18->eventSources);
    }
    return DAT_145a64368;
}

template <class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    void BroadcastEvent();

    BSTOptional<NiColorA> OptionalValue; // +0x08
    BSSpinLock DataLock;                 // +0x1C
};

// Sends the current fade state (or an empty one) to everyone listening for it.
template <> void BSTValueEventSource<FaderMenuDisplayState>::BroadcastEvent() // src: PC_PDB_2019 0x14126e680
{
    BSAutoLock<BSSpinLock> locker(DataLock);
    if (OptionalValue.HasValue()) {
        GetFaderMenuDisplayStateSource()->source.Notify(FaderMenuDisplayState(OptionalValue.GetValue()));
    } else {
        GetFaderMenuDisplayStateSource()->source.Notify(FaderMenuDisplayState());
    }
}
}   // namespace f4m_14126e680

// @f4 0x14126e7e0
namespace f4m_14126e7e0 {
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
class FaderMenuDisplayState;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// The fader menu's display state: four 32-bit values.  src: reasoned (16 bytes, copied as four dwords)
struct FaderMenuDisplayStateData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
template <>
struct BSTValueEventValue<FaderMenuDisplayState> {
    typedef FaderMenuDisplayStateData Type;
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
    void ClearValueIfHasValue();
    // BSTValueEventSource<FaderMenuDisplayState>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_14126e680();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<FaderMenuDisplayState>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.hasValue = false;
        FUN_14126e680();
    }
}
}   // namespace f4m_14126e7e0

// @f4 0x14126e840
namespace f4m_14126e840 {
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
class FaderMenu : public IMenu {
public:
    // FaderMenu::FaderMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    FaderMenu* FUN_14126d330(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pFaderMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a FaderMenu.  src: reasoned (the TMenuFactory shape; it constructs a FaderMenu)
template <>
IMenu* TMenuFactory<FaderMenu, &g_pFaderMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x128);  // sizeof(FaderMenu)
    if (memory) {
        return static_cast<FaderMenu*>(memory)->FUN_14126d330(message);
    }
    return 0;
}
}   // namespace f4m_14126e840

// @f4 0x14126ec00
namespace f4m_14126ec00 {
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
class FaderMenuDisplayState;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// The fader menu's display state: four 32-bit values.  src: reasoned (16 bytes, copied as four dwords)
struct FaderMenuDisplayStateData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
template <>
struct BSTValueEventValue<FaderMenuDisplayState> {
    typedef FaderMenuDisplayStateData Type;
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
BSEventNotifyControl BSTValueEventSource<FaderMenuDisplayState>::ProcessEvent(const BSTValueRequestEvent<FaderMenuDisplayState>& event, BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<FaderMenuDisplayState> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<FaderMenuDisplayState>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<FaderMenuDisplayState>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_14126ec00
