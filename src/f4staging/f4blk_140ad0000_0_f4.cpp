// src/f4staging/f4blk_140ad0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include <intrin.h>

// @f4 0x140ad0440
namespace f4m_140ad0440 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// An input context (values not needed here).  src: PC_PDB_2019 UserEvents::INPUT_CONTEXT_ID
namespace UserEvents {
enum INPUT_CONTEXT_ID {
};
}

// What the activation rollover shows.  src: PC_PDB_2019 ShowRolloverParameters (layout); f4decomp_symbols.json (copy constructor)
class ShowRolloverParameters {
public:
    ShowRolloverParameters(const ShowRolloverParameters& aOther);

    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;
};

// An optional value in aligned storage.  src: PC_PDB_2019 BSTOptional<ShowRolloverParameters> (layout);
// f4decomp_symbols.json (BSTOptional::Create, BSTOptional::DestructValue)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : hasValue(false) { Create(aValue); }
    ~BSTOptional() { DestructValue(); }

    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }

private:
    void Create(const T& aValue)
    {
        new (&AlignedBuffer) T(aValue);
        hasValue = true;
    }
    void DestructValue()
    {
        if (hasValue) {
            Value().~T();
        }
    }

public:
    std::_Align_type<double, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<ShowRolloverParameters>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent when the activation rollover changes.  src: PC_PDB_2019 HUDRolloverStateEvent
class HUDRolloverStateEvent : public BSTValueEvent<ShowRolloverParameters> {
public:
    HUDRolloverStateEvent() {}
    HUDRolloverStateEvent(const ShowRolloverParameters& aValue) : BSTValueEvent<ShowRolloverParameters>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the activation rollover's value.  src: PC_PDB_2019 (BSTValueEventSource<HUDRolloverStateEvent>)
class Unknown140ad0440ValueEventSource : public BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140ad0440
    BSEventNotifyControl FUN_140ad0440(const BSTValueRequestEvent<HUDRolloverStateEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >*);

    BSTOptional<ShowRolloverParameters> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140ad0440
BSEventNotifyControl Unknown140ad0440ValueEventSource::FUN_140ad0440(const BSTValueRequestEvent<HUDRolloverStateEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    BSTEventSink<HUDRolloverStateEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.hasValue) {
        rSink.ProcessEvent(HUDRolloverStateEvent(OptionalValue.Value()), nullptr);
    } else {
        rSink.ProcessEvent(HUDRolloverStateEvent(), nullptr);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140ad0440

// @f4 0x140ad0530
namespace f4m_140ad0530 {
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
class PlayerActivatePickRefEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerActivatePickRefEvent> {
    typedef uint32_t Type;  // BSPointerHandle<TESObjectREFR>: its 32-bit handle value  // src: reasoned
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
BSEventNotifyControl BSTValueEventSource<PlayerActivatePickRefEvent>::ProcessEvent(const BSTValueRequestEvent<PlayerActivatePickRefEvent>& event, BSTEventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<PlayerActivatePickRefEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<PlayerActivatePickRefEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<PlayerActivatePickRefEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140ad0530

// @f4 0x140ad05d0
namespace f4m_140ad05d0 {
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
class PlayerCrosshairModeEvent;
// src: modding community (Buffout 4 PDB)
enum CrosshairMode {
};
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerCrosshairModeEvent> {
    typedef CrosshairMode Type;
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
BSEventNotifyControl BSTValueEventSource<PlayerCrosshairModeEvent>::ProcessEvent(const BSTValueRequestEvent<PlayerCrosshairModeEvent>& event, BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<PlayerCrosshairModeEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<PlayerCrosshairModeEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<PlayerCrosshairModeEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140ad05d0
