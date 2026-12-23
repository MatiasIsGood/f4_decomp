// src/f4staging/f4blk_140a50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x140a5c180
namespace f4m_140a5c180 {
struct ConditionBoyData_140a5c180 {
    uint32_t current;
    uint32_t total;
};

class ConditionBoyEvent {
public:
    ConditionBoyEvent() : hasValue(false) {}
    explicit ConditionBoyEvent(const ConditionBoyData_140a5c180& a_count) : count(a_count), hasValue(true) {}

    ConditionBoyData_140a5c180 count;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<ConditionBoyEvent>* DAT_145a64378;
extern uint8_t DAT_145a64b00[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<ConditionBoyEvent>* GetEventSource_140a5c180()
{
    if (!DAT_145a64378) {
        DAT_145a64378 = new (DAT_145a64b00) BSTGlobalEvent::EventSource<ConditionBoyEvent>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a64378->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    ConditionBoyData_140a5c180 value;   // +0x08
    bool hasValue;               // +0x10
    uint8_t pad11[3];
    BSSpinLock lock;             // +0x14
};

// src: PC_PDB_2019 0x140a5c180
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<ConditionBoyEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_140a5c180()->Notify(ConditionBoyEvent(value));
    } else {
        GetEventSource_140a5c180()->Notify(ConditionBoyEvent());
    }
}
}   // namespace f4m_140a5c180

// @f4 0x140a5c390
namespace f4m_140a5c390 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct SDMName;
SDMName* FUN_141b42770(SDMName* name, const SDMName& other);
void FUN_141b427e0(SDMName* name);

// Counted name string with its own copy and release.
struct SDMName
{
    void* data;

    SDMName(const SDMName& other) { FUN_141b42770(this, other); }
    ~SDMName() { FUN_141b427e0(this); }
};

struct KillSDMEventData
{
    SDMName name;
    BSFixedString text;

    KillSDMEventData(const SDMName& sourceName, const BSFixedString& sourceText) : name(sourceName), text(sourceText) {}
};

// Event payload that is either empty or holds the name and text.
struct KillSDMEvent
{
    union
    {
        uint64_t align;
        char storage[sizeof(KillSDMEventData)];
    };
    bool valid;

    KillSDMEvent() : valid(false) {}

    KillSDMEvent(const SDMName& name, const BSFixedString& text) : valid(false)
    {
        new (storage) KillSDMEventData(name, text);
        valid = true;
    }

    ~KillSDMEvent()
    {
        if (valid)
            reinterpret_cast<KillSDMEventData*>(storage)->~KillSDMEventData();
    }
};

struct KillSDMEventSource
{
    void FUN_140a5ef60(const KillSDMEvent* event);
};

struct KillSDMEventHolder
{
    const void* const* vtable;
    void* unk08;
    KillSDMEventSource source;
};

struct EventSourceOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern KillSDMEventHolder* DAT_145a64380;
extern KillSDMEventHolder DAT_145a64b70;
extern EventSourceOwner* DAT_1458cec18;
KillSDMEventHolder* FUN_140a577a0(KillSDMEventHolder* holder, uint64_t* owner);

inline KillSDMEventHolder* GetKillSDMEventHolder()
{
    if (!DAT_145a64380)
        DAT_145a64380 = FUN_140a577a0(&DAT_145a64b70, &DAT_1458cec18->unk10);
    return DAT_145a64380;
}

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }

    ~SpinLockGuard()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

struct SDMTracker
{
    uint64_t unk00;
    SDMName name;
    BSFixedString text;
    bool active;
    uint32_t unk1c;
    BSSpinLock lock;

    void FUN_140a5c390();
};

void SDMTracker::FUN_140a5c390()
{
    SpinLockGuard guard(&lock);
    if (active)
    {
        KillSDMEvent event(name, text);
        GetKillSDMEventHolder()->source.FUN_140a5ef60(&event);
    }
    else
    {
        KillSDMEvent event;
        GetKillSDMEventHolder()->source.FUN_140a5ef60(&event);
    }
}
}   // namespace f4m_140a5c390

// @f4 0x140a5c9c0
namespace f4m_140a5c9c0 {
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
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return FUN_141b41ed0(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { FUN_141b42770(other); }
    ~BSFixedStringCS() { FUN_141b427e0(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return FUN_141b42850(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& FUN_141b42850(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void FUN_141b42770(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void FUN_141b427e0();

    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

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
    void ClearValue();
    // BSTValueEventSource<SaveLoadMessageStringEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140a5c390();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<SaveLoadMessageStringEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    FUN_140a5c390();
}
}   // namespace f4m_140a5c9c0

// @f4 0x140a5cb00
namespace f4m_140a5cb00 {
// src: symbol map - BSFixedString (its copy constructor is in the map).
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

struct Name140a5cb00;
// Copy constructor of the first name's string type.
void FUN_141b42770(Name140a5cb00* name, const Name140a5cb00* source);

struct Name140a5cb00 {
    const char* data;
    Name140a5cb00(const Name140a5cb00& other) { FUN_141b42770(this, &other); }
};

// A pair of names.
struct NamePair140a5cb00 {
    Name140a5cb00 first;    // 00
    BSFixedString second;   // 08
    NamePair140a5cb00(const NamePair140a5cb00& other) : first(other.first), second(other.second) {}
};

// An optional pair: storage and a "set" flag.
struct OptionalPair140a5cb00 {
    NamePair140a5cb00 value;   // 00
    bool set;                  // 10
};

// Copy-construct the pair into the optional's storage and mark it set.
void FUN_140a5cb00(OptionalPair140a5cb00* optional, const NamePair140a5cb00* source)
{
    new (&optional->value) NamePair140a5cb00(*source);
    optional->set = true;
}
}   // namespace f4m_140a5cb00
